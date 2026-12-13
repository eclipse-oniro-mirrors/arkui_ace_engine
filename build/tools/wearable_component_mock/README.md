# Wearable Dynamic 组件静默 Mock 生成器

## 用途

在 Wearable 构建（`!is_arkui_x && ace_engine_feature_wearable`）中，为被裁剪的 Dynamic 组件生成静默 Mock：

- **基础 Mock**：`FolderStack`、`CalendarPicker`、`CalendarPickerDialog`。生成后嵌入二进制，引擎初始化时执行。
- **32 个高级组件**（`@ohos.arkui.advanced.*`）：每个组件一个独立 ABC，安装到 `/system/etc/abc/arkui/advanced/<组件名小写>.abc`，由原生 NAPI 加载器在首次使用时按需加载。

Mock 的行为约定：

- 不抛 JS 异常、不退出进程、不创建真实 UI、不执行事件回调；
- 每个被调用的 API 输出一条 `[UnsupportedOnWearable] <Component>.<api> is not supported on Wearable devices` 告警，日志不含入参；框架内部入口（`create`、`pop`、`initialRender` 与模块级函数调用）只输出 `[UnsupportedOnWearable] <Component> is not supported on Wearable devices`；
- 非 Wearable 构建不生成、不加载、不覆盖任何 Mock（GN 条件与 `ARKUI_WEARABLE` 宏双重约束）。

## 目录结构

```text
build/tools/wearable_component_mock/
├── components.json            # 声明清单：2 个全局组件 + 32 个 NAPI 模块（含各自的安装路径 output）
├── manifest_plan.js           # 清单与安装路径校验、产物命名
├── package.json / tsconfig.json
├── src/                       # 生成器（TypeScript，基于预置 typescript 解析声明 AST）
│   ├── main.ts                # 入口：读清单 → 生成 bootstrap / 逐模块载荷 / Wiki 注册表
│   ├── common/                # 声明解析工具
│   ├── declaration-node/      # d.ts / d.ets AST 组装
│   ├── generate/              # 代码生成：Mock 内容、逐模块载荷、Wiki 注册表
│   └── types/
└── test/
    ├── run_tests.js                     # Host 测试（23 项）
    └── test_wearable_preload_guard.py   # 预加载守卫与构建入口测试（9 项）
```

构建入口脚本：`build/tools/build_wearable_component_mock.py`（GN action 的 `script`）。

## 工作方式

### 产物

| 生成文件 | 编译/安装 | 说明 |
|---|---|---|
| `arkWearableComponentMock.js` | `arkWearableComponentMock.abc`，嵌入二进制 | 基础 Mock，预加载时执行；**不含任何高级组件实现** |
| `wearable_mock/js/<index>.js` | `out/<product>/arkui/ace_engine/<name>.abc`，安装到 `system/etc/abc/arkui/advanced/` | 每个高级组件一个 ABC，`default` 导出该模块对象 |
| `napi/ohos_arkui_advanced_<Component>.js` | 不安装 | 与对应载荷字节一致的 Wiki 风格 NAPI 文件 |
| `napi/index.js` | 不安装 | Wiki 风格注册表：显式 import 32 个 `mockXxx` 工厂 + `mockRequireNapiFun()` |

bootstrap 的内容包在 IIFE 中执行，只通过 `globalThis` 暴露被 Mock 的组件，不向全局泄漏内部声明。

### 懒加载语义

加载完全由原生 NAPI 加载器完成，bootstrap 不需要 `requireNapi` 包装器：

1. **从未使用任何高级组件**：不读取、不执行任何高级组件 ABC。
2. **首次使用某个高级组件**：请求名 `arkui.advanced.Chip` 由原生加载器推导为 `/system/etc/abc/arkui/advanced/chip.abc`（先尝试同名 `.so`，真实实现优先），读取并执行该 ABC，返回其 `default` 导出。
3. **使用其他高级组件**：各自按需加载自己的 ABC；同一组件的重复请求由原生模块缓存与运行时模块记录复用。

### 安装映射

每个 ABC 由 `ohos_abc` 编译并登记为可安装模块：`output_name` 取 `output` 的末段（如 `chip`），产物位于 `out/<product>/arkui/ace_engine/<name>.abc`，安装到 `system/etc/abc/arkui/advanced/<name>.abc`。`manifest_plan.js` 会校验每个模块的 `output` 必须等于 `arkui/advanced/<请求名末段小写>`，与原生加载器的路径推导规则一致。

## 使用方式

### 构建

Wearable 构建自动触发，规则位于 `frameworks/bridge/declarative_frontend/engine/jsi/BUILD.gn` 的 `!is_arkui_x && ace_engine_feature_wearable` 分支：

```bash
./build.sh --product-name rk3568 --build-target ace_engine --gn-args 'ace_engine_feature_wearable=true'
```

相关目标：

- `gen_ark_wearable_component_mock_js`：运行生成器（具名参数）；
- `gen_wearable_mock_<index>_abc`：`ohos_abc` 把每个模块载荷编译为独立 ABC 并登记安装；
- `gen_arkWearableComponentMock_abc`：编译嵌入二进制的 bootstrap。

### 手工运行生成器

```bash
# 需要先编译：tsc --project tsconfig.json（node_modules 指向预置 js-framework 依赖）
node dist/main.js \
  --component-manifest build/tools/wearable_component_mock/components.json \
  --output <dir>/arkWearableComponentMock.js \
  --depfile <dir>/gen.d \
  --source-root <OpenHarmony 根目录>
```

生成失败时会清理本次产物（bootstrap、`napi/index.js`、逐模块载荷及其 NAPI 副本），不会发布半成品。

### 新增或调整组件

- 在 `components.json` 追加声明路径；NAPI 模块必须带 `output`，且等于 `arkui/advanced/<模块名末段小写>`（例如 `arkui.advanced.ComposeListItem` 对应 `arkui/advanced/composelistitem`）。
- 全局组件（`@internal/component/ets/*.d.ts`）进入 bootstrap，不需要 `output`。

## 测试方式

### Host 测试（生成器与运行时语义，23 项）

```bash
# 在已编译的生成器目录中运行（需要 dist/ 与 node_modules）
OHOS_ROOT=<OpenHarmony 根目录> node build/tools/wearable_component_mock/test/run_tests.js
```

覆盖内容：清单范围、生成确定性、声明形态、NAPI 约定、32 个模块 132 个导出可执行、数组/继承/控制器/枚举语义、全局组件与 UIContext 的选择性、真实实现优先、**bootstrap 不含高级组件实现且未使用时不加载任何载荷**、**32 个模块各自通过首次使用时的载荷执行**、逐 Runtime 缓存、安装路径校验、敏感信息不入日志、范围外声明的通用性、失败生成清理残留产物。

可选：设置 `WEARABLE_MOCK_BOOTSTRAP=<构建产物中的 arkWearableComponentMock.js>`，让测试改用真实构建产物的 bootstrap。

### 预加载守卫与构建入口测试（9 项）

```bash
python3 -I build/tools/wearable_component_mock/test/test_wearable_preload_guard.py
```

覆盖内容：C++ 预加载失败传播、共享 Runtime 重试标记、`Finish()` 不挂载、构建入口缺少工具或参数非法时的诊断。

### 构建验证

```bash
./build.sh --product-name rk3568 --build-target ace_engine --gn-args 'ace_engine_feature_wearable=true'
```

检查项：

- 生成 `out/<product>/arkui/ace_engine/<name>.abc`（32 个）；
- 每个 `gen_wearable_mock_<index>_abc_module_info.json` 带 `part_name`/`subsystem_name`，`source` 指向真实存在的文件，`dest` 为 `system/etc/abc/arkui/advanced/<name>.abc`；
- bootstrap ABC 仍被嵌入 `abc_ark_wearable_component_mock.o`；
- 非 Wearable 配置的构建图中不含 `gen_ark_wearable_component_mock_js`。

### 设备验证（未在本仓库自动化）

1. 不使用任何高级组件：页面正常，且没有对 `system/etc/abc/arkui/advanced/*.abc` 的读取；
2. 首次使用某个高级组件：出现 `[UnsupportedOnWearable] ...` 告警，无异常、无真实 UI；
3. 使用其他高级组件：各自按需加载，告警照常输出。

## 约束

- 不修改公开 API/ABI/ANI/C API/syscap；
- 不直接修改 `**/generated/`；
- 日志不得包含账号、令牌、业务文本、Resource、回调内容或应用敏感路径；
- 非 Wearable 构建不生成、不加载、不覆盖 Mock。
