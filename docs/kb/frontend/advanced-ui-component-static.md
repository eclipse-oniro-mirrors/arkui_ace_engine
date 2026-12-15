# Advanced UI Component Static Context

> 文档版本：v1.0
> 更新时间：2026-12-15
> 来源：`docs/context_registry.json` 主题 `AdvancedUiComponentStatic`

## 定位

`advanced_ui_component_static/` 是 ArkUI 高级 UI 组件的**静态前端（ArkTS-Sta）预编译聚合目录**，位于仓根（与 `advanced_ui_component/` 动态版并列）。它将高级组件以 ArkTS 字节码（.abc）形式预编译发布，供静态前端（arkts_frontend）直接导入使用，无需运行时编译。

与动态版 `advanced_ui_component/`（`@Component`/`@State` 动态源码）不同，`advanced_ui_component_static/` 提供的是**生成/聚合产物**，禁止直接编辑（见 AGENTS.md §8 Hard Boundaries「Manually edit generated files」）。

## 快速路由

### 目录结构

| 关注点 | 稳定路径 | 说明 |
|--------|----------|------|
| 目录说明 | `advanced_ui_component_static/CLAUDE.md` | 专项规则（须继承仓根 CLAUDE.md） |
| 聚合产物 | `advanced_ui_component_static/assembled_advanced_ui_component/` | 聚合的高级组件 `@ohos.arkui.advanced.*.ets` |
| 构建配置 | `advanced_ui_component_static/BUILD.gn` | 静态高级组件构建 |
| 独立组件 | `advanced_ui_component_static/<component>/` | 部分组件的独立静态实现（如 `downloadfilebutton/`、`formmenu/`、`fullscreenlaunchcomponent/`） |

### 聚合组件清单（assembled_advanced_ui_component/）

目录下以 `@ohos.arkui.advanced.<Component>.ets` 形式聚合，包括但不限于：

- `@ohos.arkui.advanced.ArcButton.ets` / `ArcSlider.ets`（穿戴设备）
- `@ohos.arkui.advanced.Chip.ets` / `ChipGroup.ets` / `ChipV2.ets` / `ChipGroupV2.ets`
- `@ohos.arkui.advanced.ComposeListItem.ets` / `ComposeListItemV2.ets` / `ComposeTitleBar.ets` / `ComposeTitleBarV2.ets`
- `@ohos.arkui.advanced.Counter.ets` / `CounterV2.ets`
- `@ohos.arkui.advanced.DatePickerComponent.ets`
- `@ohos.arkui.advanced.Dialog.ets` / `DialogV2.ets`
- `@ohos.arkui.advanced.EditableTitleBar.ets` / `EditableTitleBarV2.ets`
- `@ohos.arkui.advanced.Popup.ets`
- 其余高级组件

### 字节码生成管线

```
ArkTS 源码（advanced_ui_component/<comp>/source/*.ets）
    ↓
Ets2ABC 编译器
    ↓
字节码（.abc）
    ↓
聚合到 assembled_advanced_ui_component/@ohos.arkui.advanced.*.ets
```

### 与动态版/arkoala 的关系

| 概念 | 角色 | 关系 |
|------|------|------|
| `advanced_ui_component/` | 动态版源码（V1 `@Component`/V2 `@ObservedV2`） | 静态版的源，编译生成 `advanced_ui_component_static/` 产物 |
| `advanced_ui_component_static/` | 静态聚合产物 | 由动态版编译而来，供 arkts_frontend 导入 |
| `frameworks/bridge/arkts_frontend/arkoala_generator/` | arkoala 生成器 | 静态前端代码生成器源（编辑此处改生成逻辑） |
| `frameworks/bridge/arkts_frontend/koala_projects/arkoala-arkts/` | ArkTS 静态项目 | `@ohos.arkui.*.ets`/`.ts` 静态声明 |

### 关键约束

- **禁止直接编辑聚合产物**：`assembled_advanced_ui_component/@ohos.arkui.advanced.*.ets` 属生成产物，须改源（`advanced_ui_component/<comp>/source/*.ets`）与生成器后重新生成（见 AGENTS.md §8）。
- **静态/动态 V1/V2 对应**：静态聚合文件含 V1（`@ohos.arkui.advanced.<Comp>.ets`）与 V2（`<Comp>V2.ets`）两套，须按目标状态管理版本选择。
- **构建归属**：`advanced_ui_component_static/BUILD.gn` 独立配置，修改时须同步 `advanced_ui_component/` 动态版与 `arkoala_generator`。

## 常见问题定位

| 问题 | 优先查看 |
|------|----------|
| 静态高级组件不生效 | `assembled_advanced_ui_component/` 聚合文件是否更新（勿直接改） |
| V1/V2 混用 | 确认目标状态管理版本，选择对应 V1/V2 聚合文件 |
| 生成产物与源不同步 | 改 `advanced_ui_component/<comp>/source/*.ets` 后重新 Ets2ABC |
| 构建缺失 | `advanced_ui_component_static/BUILD.gn` 注册 |

## 相关主题

- [Bridge Architecture](bridge-architecture.md)
- [EditableTitleBar](../components/container/editable-title-bar.md)
- [State Management](state-management.md)
