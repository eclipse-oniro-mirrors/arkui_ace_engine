# ViewContext Context

> 文档版本：v1.0
> 更新时间：2026-12-15
> 来源：`docs/context_registry.json` 主题 `ViewContext`

## 定位

ViewContext 是 ArkUI 组件级视图上下文模式，位于 `frameworks/core/components_ng/pattern/view_context/`。它为宿主组件提供**动画上下文开启/关闭**与 **bindSheet 弹窗的创建/更新/关闭**入口，是 `ViewAbstract`（`frameworks/core/components_ng/base/view_abstract.cpp`）在运行时调度弹窗与动画的桥接层。

ViewContext 采用**双实现架构**：
- **动态前端（NG）**：`ViewContextModel`（抽象基类）+ `ViewContextModelNG`（动态实现），通过 `GetInstance()` 单例获取，服务于 declarative_frontend 动态管线。
- **静态前端（Sta）**：`ViewContextModelStatic`（静态实现），以 `FrameNode*` 为参数的静态方法形式提供 `OpenAnimation`/`CloseAnimation`，服务于 arkts_frontend 静态管线。

本文档用于快速定位 ViewContext 相关源码与测试落点。具体行为以源码实现为准。

## 快速路由

### 源码入口

| 关注点 | 稳定路径 | 说明 |
|--------|----------|------|
| 抽象基类 | `frameworks/core/components_ng/pattern/view_context/view_context_model.h` | `ViewContextModel` 单例基类，定义 `OpenBindSheet`/`UpdateBindSheet`/`CloseBindSheet`/`openAnimation`/`closeAnimation` 接口 |
| 动态实现 | `frameworks/core/components_ng/pattern/view_context/view_context_model_ng.cpp` | `ViewContextModelNG`，动态前端弹窗/动画实现 |
| 静态实现 | `frameworks/core/components_ng/pattern/view_context/view_context_model_static.cpp` | `ViewContextModelStatic`，静态前端动画 `OpenAnimation(FrameNode*, option)`/`CloseAnimation(FrameNode*)` |
| 静态头文件 | `frameworks/core/components_ng/pattern/view_context/view_context_model_static.h` | 静态前端声明 |
| Sheet 样式 | `frameworks/core/components_ng/pattern/sheet/sheet_style.h` | `SheetStyle`（含 `titleBarVibrancyMode` 等），`OpenBindSheet` 参数 |

### 关键接口

| 接口 | 所属 | 说明 |
|------|------|------|
| `ViewContextModel::GetInstance()` | 基类 | 获取动态实例（单例） |
| `OpenBindSheet(...)` | `ViewContextModel` | 创建 bindSheet 弹窗，传入 FrameNode、标题构建回调、SheetStyle、各类 appear/dismiss/height 回调 |
| `UpdateBindSheet(...)` | `ViewContextModel` | 更新已存在 bindSheet 的 SheetStyle（支持 partialUpdate） |
| `CloseBindSheet(...)` | `ViewContextModel` | 关闭 bindSheet |
| `openAnimation(option)` | `ViewContextModel` | 开启动画上下文 |
| `closeAnimation(option, needFlush)` | `ViewContextModel` | 关闭动画上下文，`needFlush` 控制是否立即 flush |
| `ViewContextModelStatic::OpenAnimation(node, option)` | 静态 | 静态前端开启动画（`std::optional<AnimationOption>`） |
| `ViewContextModelStatic::CloseAnimation(node)` | 静态 | 静态前端关闭动画 |

### 与 PipelineContext/ElementRegister 的关系

- ViewContext 不持有独立 FrameNode 树，而是通过传入的 `FrameNode`（宿主）与 `SheetStyle` 操作 Sheet 弹窗子树。
- `OpenBindSheet` 的 `currentInstanceId`/`targetId` 用于跨实例（多实例）场景的弹窗定位，与 `PipelineContext` 的 instanceId 体系对接。
- 动画上下文 `openAnimation`/`closeAnimation` 最终通过 `PipelineContext` 的 `OpenImplicitAnimation`/`CloseImplicitAnimation` 驱动布局/属性动画。

### TDD 测试落点

| 测试 | 路径 | 说明 |
|------|------|------|
| 测试目录 | `test/unittest/core/pattern/view_context/` | 含 `view_context_test_ng.cpp`、`view_context_model_ng_test.cpp`、`view_context_integration_test.cpp` 等 |
| BUILD 注册 | `test/unittest/core/pattern/view_context/BUILD.gn` | 注册到 `view_context_test_ng` |
| OpenAnimation/CloseAnimation | 暂无对应单元测试 | `ViewContextModelStatic` 的动画接口当前无专属测试覆盖 |

## 常见问题定位

| 问题 | 优先查看 |
|------|----------|
| bindSheet 不弹出 | `ViewContextModelNG::OpenBindSheet` 的 instanceId 与 FrameNode 有效性 |
| 静态前端动画不生效 | `ViewContextModelStatic::OpenAnimation` 的 `std::optional<AnimationOption>` 是否有值 |
| 弹窗样式更新不刷新 | `UpdateBindSheet` 的 `isPartialUpdate` 与 `SheetStyle` 对比逻辑（`sheet_style.h` 的 `operator==`） |
| 跨实例弹窗错位 | `currentInstanceId`/`targetId` 传参 |

## 相关主题

- [Sheet](../components/overlay/sheet.md)
- [Basic Render Pipeline](basic-render-pipeline.md)
- [Multi Instance Management](multi-instance-management.md)
