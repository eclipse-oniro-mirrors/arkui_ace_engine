# NAPI Context

> 文档版本：v1.0
> 更新时间：2026-12-15
> 来源：`docs/context_registry.json` 主题 `NAPI`

## 定位

ace_engine 的 NAPI 接口层位于 `interfaces/napi/`，是 ArkUI 对外暴露给应用（JS/ArkTS 侧）的 NAPI 绑定层。它与 C-API（`interfaces/native/node/`，native Modifier 体系）和 ANI（`interfaces/ets/ani/`）构成 ArkUI 的三路接口并行体系。NAPI 层负责将 native FrameNode/组件能力以 `napi_value` 形式暴露给 JS 运行时，并通过 `napi_unwrap`/`napi_unwrap_s` 等完成 JS 对象与 native 句柄的解包。

**源码仓**：NAPI 标准接口与实现位于独立仓 `<OH_ROOT>/foundation/arkui/napi`（`@ohos/napi`，含 `native_engine/`、`interfaces/kits/`、`module_manager/` 等）；ace_engine 内的 `interfaces/napi/kits/` 是 ArkUI 各组件的 NAPI 绑定层，基于 `foundation/arkui/napi` 仓提供的 NAPI 框架开发。SDK 声明位于 `<OH_ROOT>/interface/sdk-js/api/@ohos.*.d.ts`（如 `@ohos.router.d.ts`、`@ohos.mediaquery.d.ts` 等）。

## 快速路由

### 源码入口

| 关注点 | 稳定路径 | 说明 |
|--------|----------|------|
| NAPI 顶层 | `interfaces/napi/kits/` | NAPI kit 模块集合（animator/router/mediaquery/dialog/prompt/inspector 等） |
| 构建配置 | `interfaces/napi/kits/BUILD.gn` / `napi_lib.gni` | NAPI 模块构建与依赖声明 |
| Node NAPI | `interfaces/native/node/native_node_napi.cpp` | NAPI 与 C-API node 桥接（`napi_unwrap` 句柄解包入口） |
| Node NAPI 头文件 | `interfaces/native/native_node_napi.h` | Node NAPI 声明（注意：.h 在 `interfaces/native/` 顶层，不在 `node/` 子目录） |
| C-API node | `interfaces/native/node/node_model.cpp` / `node_extened.h` | C-API node 模型（NAPI 调用底层） |
| 配置管理 | `interfaces/native/node/config_manager.cpp` | C-API 运行时配置（`NativeNodeTreeScope` 等） |

### NAPI Kit 模块

| 模块 | 路径 | 说明 |
|------|------|------|
| animator | `interfaces/napi/kits/animator/` | 动画 |
| router | `interfaces/napi/kits/router/` | 路由（`js_router.cpp`） |
| mediaquery | `interfaces/napi/kits/mediaquery/` | 媒体查询（`js_media_query.cpp`） |
| dialog | `interfaces/napi/kits/dialog/` | 对话框 |
| prompt | `interfaces/napi/kits/prompt/` | 提示 |
| promptaction | `interfaces/napi/kits/promptaction/` | 提示动作 |
| inspector | `interfaces/napi/kits/inspector/` | Inspector |
| measure | `interfaces/napi/kits/measure/` | 测量 |
| drawabledescriptor | `interfaces/napi/kits/drawabledescriptor/` | DrawableDescriptor |
| componentutils | `interfaces/napi/kits/componentutils/` | 组件工具 |
| component_snapshot | `interfaces/napi/kits/component_snapshot/` | 组件截图 |
| focus_controller | `interfaces/napi/kits/focus_controller/` | 焦点控制 |
| overlay | `interfaces/napi/kits/overlay/` | 覆盖层 |
| observer | `interfaces/napi/kits/observer/` | 观察者 |
| configuration | `interfaces/napi/kits/configuration/` | 配置 |
| device | `interfaces/napi/kits/device/` | 设备 |
| display_sync | `interfaces/napi/kits/display_sync/` | 显示同步 |
| drag_controller | `interfaces/napi/kits/drag_controller/` | 拖拽控制 |
| font | `interfaces/napi/kits/font/` | 字体 |
| grid | `interfaces/napi/kits/grid/` | 栅格 |
| intelligence | `interfaces/napi/kits/intelligence/` | 智能特性 |
| luminance_sampler | `interfaces/napi/kits/luminance_sampler/` | 亮度采样 |
| performancemonitor | `interfaces/napi/kits/performancemonitor/` | 性能监控 |
| plugincomponent | `interfaces/napi/kits/plugincomponent/` | 插件组件 |
| color_sampler | `interfaces/napi/kits/color_sampler/` | 颜色采样 |
| text_menu_controller | `interfaces/napi/kits/text_menu_controller/` | 文本菜单控制 |
| ui_material | `interfaces/napi/kits/ui_material/` | UI 材质 |
| utils | `interfaces/napi/kits/utils/` | 工具 |
| container_utils | `interfaces/napi/kits/container_utils/` | 容器工具 |
| application_shortcut | `interfaces/napi/kits/application_shortcut/` | 应用快捷方式 |
| atomic_service_bar | `interfaces/napi/kits/atomic_service_bar/` | 原子化服务栏 |
| component_test | `interfaces/napi/kits/component_test/` | 组件测试 |
| smart_gesture_controller | `interfaces/napi/kits/smart_gesture_controller/` | 智能手势控制 |

### 关键句柄操作

| 操作 | 说明 |
|------|------|
| `napi_unwrap(env, value, ...)` | 从 napi_value 解包 native 句柄（常见于 NAPI kit 与 node 桥接） |
| `napi_unwrap_s` | 安全解包变体（带空值/类型校验） |
| `GetStringFromNapiValue(env, value, result)` | `native_node_napi.cpp` 中的字符串提取辅助 |

### 三路接口边界

| 接口 | 目录 | 形态 | 说明 |
|------|------|------|------|
| NAPI | `interfaces/napi/` | JS↔native | 应用 JS/ArkTS 调用 native 的 NAPI 绑定 |
| C-API（native） | `interfaces/native/node/` | C ABI | Modifier/Node C-API（`style_modifier.cpp`），跨语言 C ABI |
| ANI | `interfaces/ets/ani/` | ArkTS native | ArkTS 静态 native 接口（ani modifier/accessor） |

### 关键约束

- **公共 API/ABI 硬边界**：修改 `interfaces/napi/` 或 `interfaces/native/` 下公共签名/结构体布局/错误码属 ABI 风险变更，须用户确认（见 AGENTS.md §8 Hard Boundaries）。
- **线程安全**：`NativeNodeTreeScope`（`native_node_tree_scope.cpp`）管控同树并发，NAPI 回调可能来自非 UI 线程，须 PostTask 到 UI 线程。
- **Modifier 注册**：NAPI 侧的组件 Modifier 与 C-API `interfaces/native/node/<comp>_modifier.cpp`、静态 `frameworks/core/interfaces/native/implementation/common_method_modifier.cpp` 对应，三路保持一致。

## 常见问题定位

| 问题 | 优先查看 |
|------|----------|
| NAPI 句柄解包失败 | `napi_unwrap`/`napi_unwrap_s` 的类型校验与空值处理 |
| NAPI kit 模块缺失 | `interfaces/napi/kits/BUILD.gn`/`napi_lib.gni` 注册 |
| 三路接口不一致 | 对比 `interfaces/napi/`、`interfaces/native/node/`、`interfaces/ets/ani/` 同名组件实现 |
| ABI 破坏 | `interfaces/native/` 头文件签名变更需 diff 基线分支 |

## 相关主题

- [MediaQuery](mediaquery.md)
- [Router](router.md)
- [Named Router](named-router.md)
- [OH Platform Adapter](../architecture/oh-platform-adapter.md)
