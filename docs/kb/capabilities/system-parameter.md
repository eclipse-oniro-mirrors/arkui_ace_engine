# SystemParameter Context

> 文档版本：v1.0
> 更新时间：2026-12-15
> 来源：`docs/context_registry.json` 主题 `SystemParameter`

## 定位

ace_engine 通过系统参数（SystemParameter）读取/监听设备系统属性，用于主题切换、设备形态判定、调试开关、性能监控等场景。ace_engine 不直接调用 `SystemParameterGet`，而是封装在 `SystemProperties`（`adapter/ohos/osal/system_properties.cpp` / `adapter/preview/osal/system_properties.cpp`）中，由 `ui_content_impl`、`ace_container` 等在初始化与运行时触发读取和监听。

本文档用于快速定位 SystemParameter 相关源码与线程约束。

## 快速路由

### 源码入口

| 关注点 | 稳定路径 | 说明 |
|--------|----------|------|
| 系统属性读取（OHOS） | `adapter/ohos/osal/system_properties.cpp` | `ReadSystemParametersCallOnce`、`AddWatchSystemParameter`、`RemoveWatchSystemParameter` 及各类回调 |
| 系统属性读取（Preview） | `adapter/preview/osal/system_properties.cpp` | Preview 平台的系统属性适配（占位/默认值） |
| 初始化触发 | `adapter/ohos/entrance/ui_content_impl.cpp` | `AddWatchSystemParameter()` 在 UI 内容初始化各阶段调用 |
| 容器触发 | `adapter/ohos/entrance/ace_container.cpp` | 容器初始化时读取系统参数 |
| 能力入口 | `adapter/ohos/entrance/ace_ability.cpp` | Ability 初始化时读取系统参数 |

### 关键接口与回调

| 接口/回调 | 文件 | 说明 |
|-----------|------|------|
| `ReadSystemParametersCallOnce()` | `system_properties.cpp:1010` | 一次性读取全部系统参数（启动时） |
| `AddWatchSystemParameter(key, context, callback)` | `system_properties.cpp:1294` | 注册系统参数监听 |
| `RemoveWatchSystemParameter(key, context, callback)` | `system_properties.cpp:1304` | 注销监听 |
| `EnableSystemParameterTraceLayoutCallback` | `system_properties.cpp:1310` | 布局 trace 开关回调 |
| `EnableSystemParameterTraceInputEventCallback` | `system_properties.cpp:1317` | 输入事件 trace 开关回调 |
| `EnableSystemParameterSecurityDevelopermodeCallback` | `system_properties.cpp:1324` | 开发者模式安全回调 |
| `EnableSystemParameterDebugStatemgrCallback` | `system_properties.cpp:1332` | 状态管理调试回调 |
| `EnableSystemParameterPerformanceMonitorCallback` | `system_properties.cpp:1340` | 性能监控回调 |

### 线程约束

- `AddWatchSystemParameter` 注册的回调由系统参数服务在**IPC 线程**触发，非 UI 线程。
- 回调内若需更新 UI 状态（如主题切换、布局重算），必须通过 `PipelineContext::PostTask` 投递到 UI 线程，禁止在 IPC 回调中直接操作 UI 对象（见 AGENTS.md §8 Common Agent Pitfalls「Accessing UI objects from a non-UI thread」）。
- `ReadSystemParametersCallOnce` 在 `ui_content_impl.cpp` 的初始化阶段（约 line 1830/2415）调用，属同步读取，须确保不在 UI 渲染关键路径上阻塞。

### 与资源/主题框架的衔接

- 系统参数读取的主题/深浅色 key → 触发 `ThemeFramework`（`docs/kb/architecture/theme-framework.md`）与 `ResourceDynamicSwitching`（`docs/kb/architecture/resource-dynamic-switching.md`）的缓存重置。
- 设备形态 key → 影响 `SystemProperties` 的 `GetDeviceType` 等判定，进而影响布局断点与响应式布局。

## 常见问题定位

| 问题 | 优先查看 |
|------|----------|
| 主题切换不生效 | `AddWatchSystemParameter` 注册的 key 与回调是否触发，回调是否 PostTask 到 UI 线程 |
| IPC 线程崩溃 | 回调内是否直接访问 UI 对象 |
| Preview 下参数缺失 | `adapter/preview/osal/system_properties.cpp` 的占位实现 |
| 启动参数读取慢 | `ReadSystemParametersCallOnce` 调用时机与阻塞 |

## 相关主题

- [Resource Access](../architecture/resource-access.md)
- [Theme Framework](../architecture/theme-framework.md)
- [Resource Dynamic Switching](../architecture/resource-dynamic-switching.md)
- [OH Platform Adapter](../architecture/oh-platform-adapter.md)
