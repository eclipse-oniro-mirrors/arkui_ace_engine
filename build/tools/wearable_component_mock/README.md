# Wearable 组件静默 Mock 生成器

## 用途

在 Wearable 构建（`!is_arkui_x && ace_engine_feature_wearable`）中，为被裁剪的组件生成静默 Mock。

Dynamic（声明为 `.d.ts` / `.d.ets`）：

- **基础 Mock**：`FolderStack`、`CalendarPicker`、`CalendarPickerDialog`。生成后嵌入二进制，引擎初始化时执行。
- **32 个高级组件**（`@ohos.arkui.advanced.*`）：每个组件一个独立 ABC，安装到 `/system/etc/abc/arkui/advanced/<组件名小写>.abc`，由原生 NAPI 加载器在首次使用时按需加载。

Static（声明为 `.static.d.ets`）：

- **基础入口**：`FolderStack`、`CalendarPicker`。`arkoala_process` 完成后把 `arkui-preprocessed` 复制到 `$target_gen_dir/wearable_static_ng`，只把副本中 `FolderStackImpl`、`FolderStack`、`CalendarPickerImpl`、`CalendarPicker` 四个函数体替换为固定告警；入口直接返回，不创建 native peer，不执行属性或内容 Builder，不注册事件回调。共享的 `arkui-preprocessed` 不被改写。
- **32 个高级组件**（与 Dynamic 同一份 `components.json`）：由公开 `.static.d.ets` 经 TypeScript AST 生成同名实现，写入 `$target_gen_dir/wearable_static_generated`，再与 3 个保留模块（`Dialog`、`DialogV2`、`DatePickerComponent`）一起发布到 `$target_gen_dir/wearable_static_advanced`，编译进 `assembled_advanced_ets_abc`。

Mock 的行为约定：

- 不抛 JS 异常、不退出进程、不创建真实 UI、不执行事件回调；
- 告警固定为 `[UnsupportedOnWearable] <组件>[.<调用点>] is not supported on Wearable devices`，不含入参：Dynamic 基础组件只在入口 `create`、`pop` 和 `CalendarPickerDialog.show` 输出，通用属性和组件专有属性静默返回自身；Dynamic 高级模块的每个方法、Static 已导出声明的 public 方法和 getter 输出 `<对象>.<调用点>`；Dynamic 的 `initialRender`、模块级函数调用和 Static 应用无法调用的入口只输出组件名；
- Static 的告警统一用 `console.warn` 打印固定字符串；已导出声明的 public 方法和 getter 输出 `<对象>.<调用点>`，应用无法调用的入口（组件 struct 的 `build()`、未导出声明、private/protected 成员、inert adapter 类和 NG 的 `*Impl` 入口）只输出组件名；构造器只构造 inert 本地数据，不打印；
- 非 Wearable 构建不生成、不加载、不覆盖任何 Mock（GN 条件与 `ARKUI_WEARABLE` 宏双重约束）。

## 目录结构

```text
build/tools/wearable_component_mock/
├── components.json            # 声明清单：2 个全局组件 + 32 个 NAPI 模块（含各自的安装路径 output）
├── manifest_plan.js           # 清单与安装路径校验、产物命名
├── package.json / tsconfig.json
├── src/                       # 生成器（TypeScript，基于预置 typescript 解析声明 AST）
│   ├── main.ts                # Dynamic 入口：读清单 → 生成 bootstrap / 逐模块载荷 / Wiki 注册表
│   ├── static-main.ts         # Static 入口：读清单 → 生成 32 个同名 .ets + depfile
│   ├── common/                # 声明解析工具
│   ├── declaration-node/      # d.ts / d.ets AST 组装
│   ├── generate/              # 代码生成：Mock 内容、逐模块载荷、Wiki 注册表；static/ 为 Static 生成器（类型、上下文、导入、取值、输出、adapter）
│   └── types/
└── test/
    ├── run_tests.js                                  # Dynamic Host 测试（24 项）
    ├── test_wearable_preload_guard.py                # 预加载守卫与构建入口测试（9 项）
    ├── test_wearable_static_component_mock.py        # Static NG 副本与 staging 测试（14 项）
    ├── test_wearable_static_advanced_mock.py         # Static 高级生成、声明表面与 staging 测试（12 项）
    ├── wearable_static_advanced_runtime_test.js      # Static 生成结果的 Host 行为测试（32 个模块）
    └── wearable_static_generator_failure_test.js     # Static 生成写入失败的 fail-closed 测试
```

构建入口脚本：`build/tools/build_wearable_component_mock.py`（GN action 的 `script`，`--entry` 选择 `main.js` 或 `static-main.js`）；Static NG 副本与 staging：`build/tools/wearable_static_component_mock.py`。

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

### Static 产物

| 生成文件 | 编译/安装 | 说明 |
|---|---|---|
| `$target_gen_dir/wearable_static_ng/arkui-preprocessed/**` | `components_abc` | 只在副本中替换四个基础入口函数体，Wearable 的 `files`/`base_url`/`paths_values` 全部指向副本 |
| `$target_gen_dir/wearable_static_generated/@ohos.arkui.advanced.<Module>.ets` | staging 输入 | 由 `.static.d.ets` 生成的 32 个同名实现，保留导出、装饰器、继承、重载、枚举和字段类型 |
| `$target_gen_dir/wearable_static_advanced/@ohos.arkui.advanced.<Module>.ets` | `assembled_advanced_ets_abc` | 32 个生成模块 + 3 个保留模块；staging 校验集合，清理工具自有的 stale 文件 |

生成器对不支持的声明结构 fail closed（缺失、重复、无法解析、无法安全求值的类型）；任一模块或 depfile 写入失败时删除全部声明输出。NG 副本在工具自有的临时目录中转换后整体发布，失败时保留上一份完整输出并使 stamp 失效；输入中残留 `[UnsupportedOnWearable]` 或 `[WearableMock]` 标记时拒绝执行。

### 组件范围

Static 涉及的组件是 Dynamic 范围的子集（Static 34 项 = Dynamic 35 项去掉 `CalendarPickerDialog`，即 2 个基础组件加 32 个高级组件），不会超过 Dynamic 的范围；不在 Dynamic 范围内的模块本期不处理。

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

Static 生成器（`--entry static-main.js --output-dir <目录>`）：

```bash
python3 build/tools/build_wearable_component_mock.py \
  --node-home <OpenHarmony 根>/prebuilts/build-tools/common/nodejs/current \
  --node-modules <OpenHarmony 根>/prebuilts/build-tools/common/js-framework/node_modules \
  --generator-dir build/tools/wearable_component_mock \
  --component-manifest build/tools/wearable_component_mock/components.json \
  --output-dir out/host_checks/wearable_static_mock/generated \
  --depfile out/host_checks/wearable_static_mock/generated.d \
  --source-root <OpenHarmony 根> \
  --work-dir out/host_checks/wearable_static_mock/toolchain \
  --entry static-main.js
```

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

### Static Host 测试

```bash
# 先按上面的命令生成 out/host_checks/wearable_static_mock/generated
python3 -I build/tools/wearable_component_mock/test/test_wearable_static_component_mock.py -v
python3 -I build/tools/wearable_component_mock/test/test_wearable_static_advanced_mock.py -v
node build/tools/wearable_component_mock/test/wearable_static_advanced_runtime_test.js
WEARABLE_STATIC_GENERATOR_ENTRY=out/host_checks/wearable_static_mock/toolchain/dist/static-main.js \
WEARABLE_STATIC_MANIFEST=build/tools/wearable_component_mock/components.json \
OHOS_ROOT=<OpenHarmony 根> \
node build/tools/wearable_component_mock/test/wearable_static_generator_failure_test.js
```

覆盖内容：NG 副本只转换四个函数且源目录不变、排除入口（`CalendarPickerDialog`、`UIContext.show*Dialog`）保持原样、幂等/并行/失败回滚、symlink 与 stale 残留拒绝；32 个模块的生成确定性与声明表面一致、固定告警（每个函数/方法/getter 一条 `console.warn` 固定字符串）、不执行回调和 native 入口、敏感入参不入日志、staging 集合校验；模块或 depfile 写入失败时清理全部输出。

可选：设置 `WEARABLE_STATIC_MOCK_DIR=<生成目录>` 改用其他生成结果；`WEARABLE_TEST_NODE_HOME` 指定 Node 工具链。Host 行为测试是 TypeScript/CommonJS 内存转换后的 Node VM 验证，不等于 ArkTS 编译或 Wearable 运行。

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
- Static 转换只写目标输出目录，不回写共享的 `arkui-preprocessed`，也不直接修改 `**/generated/`；
- 非 Wearable 构建不生成、不加载、不覆盖 Mock。
