# EditableTitleBar Context

> 文档版本：v1.0
> 更新时间：2026-12-11
> 来源：`docs/context_registry.json` 主题 `EditableTitleBar`

## 定位

EditableTitleBar 是 ArkUI 高级 UI 组件（Advanced UI Component），提供标题栏的编辑/只读态切换能力，位于 `advanced_ui_component/editabletitlebar/`（V1）和 `advanced_ui_component/editabletitlebarv2/`（V2）。EditableTitleBar 是高级封装组件，基于 ArkTS 声明式语法构建，通过 `@ohos.arkui.advanced.EditableTitleBar` 模块导出。EditableTitleBar 没有独立的 `components_ng/pattern/` 实现，不涉及独立 Pattern 和 C API。

V1 使用 `@Component`/`@State`/`@Prop`/`@Provide` 装饰器；V2 使用 `@ObservedV2`/`@Trace` 装饰器，支持 V2 状态管理响应式更新。

本文档用于快速定位 EditableTitleBar 相关源码、SDK 声明和接口。具体行为、默认值、边界条件和兼容性说明以对应 SDK 声明、源码实现为准。

## 快速路由

### 源码入口

| 关注点 | 稳定路径 | 说明 |
|--------|----------|------|
| V1 源码 | `advanced_ui_component/editabletitlebar/source/editabletitlebar.ets` | EditableTitleBar V1 组件实现（`@Component`） |
| V1 接口 | `advanced_ui_component/editabletitlebar/interfaces/editabletitlebar.cpp` | V1 C++ 接口桥接（NAPI 模块注册） |
| V1 JS 接口 | `advanced_ui_component/editabletitlebar/interfaces/editabletitlebar.js` | V1 JS 接口导出 |
| V2 源码 | `advanced_ui_component/editabletitlebarv2/source/editabletitlebarv2.ets` | EditableTitleBar V2 组件实现（`@ObservedV2`/`@Trace`） |
| V2 接口 | `advanced_ui_component/editabletitlebarv2/interfaces/editabletitlebarv2.cpp` | V2 C++ 接口桥接 |
| V2 JS 接口 | `advanced_ui_component/editabletitlebarv2/interfaces/editabletitlebarv2.js` | V2 JS 接口导出 |
| 静态 V1 聚合 | `advanced_ui_component_static/assembled_advanced_ui_component/@ohos.arkui.advanced.EditableTitleBar.ets` | 静态前端 V1 聚合源码 |
| 静态 V2 聚合 | `advanced_ui_component_static/assembled_advanced_ui_component/@ohos.arkui.advanced.EditableTitleBarV2.ets` | 静态前端 V2 聚合源码 |
| CODEOWNERS | `.gitcode/CODEOWNERS` | `advanced_ui_component/editabletitlebar/ @arkuiadvancedcomponent` |

### API 入口

| 范式 | 稳定路径 | 说明 |
|------|----------|------|
| Dynamic API | `<OH_ROOT>/interface/sdk-js/api/@ohos.arkui.advanced.EditableTitleBar.d.ts` | `@ohos.arkui.advanced.EditableTitleBar` 动态声明 |
| Static API | `<OH_ROOT>/interface/sdk-js/api/@ohos.arkui.advanced.EditableTitleBar.static.d.ets` | `@ohos.arkui.advanced.EditableTitleBar` 静态声明 |
| CAPI（native） | 无 | 高级组件无独立 C API 接口 |

API 检索建议：

- API 声明：在 SDK 文件中搜索 `EditableTitleBar`、`EditableTitleBarMenuItem`、`EditableTitleBarOptions`。
- 模块导入：搜索 `@ohos.arkui.advanced.EditableTitleBar`。
- V2 类型：搜索 `EditableLeftIconV2`、`EditableTitleV2`、`EditableTitleBarMenuItemV2`（别名 `EditableTitleBarItemV2`）。

### API 解析实现路径

**尚未组件化**，属性解析采用双路径架构，编译产物在主 `libace_compatible.z.so` 中。

EditableTitleBar 是 ArkTS 应用层高级组件，不涉及底层 Pattern/Bridge/Modifier 路径。组件通过 `advanced_ui_component/` 构建系统生成 `.cpp` / `.js` / `.abc` 接口。

| 路径 | 入口文件 | 说明 |
|------|----------|------|
| 动态前端源码（V1） | `advanced_ui_component/editabletitlebar/source/editabletitlebar.ets` | ArkTS V1 组件源码（`@Component`） |
| 动态接口桥接（V1） | `advanced_ui_component/editabletitlebar/interfaces/editabletitlebar.cpp` | C++ NAPI 模块注册（`nm_modname = "arkui.advanced.EditableTitleBar"`） |
| 动态 JS 接口（V1） | `advanced_ui_component/editabletitlebar/interfaces/editabletitlebar.js` | JS 接口导出（含 `EditableTitleBar`、`EditableLeftIconType` 等） |
| 动态前端源码（V2） | `advanced_ui_component/editabletitlebarv2/source/editabletitlebarv2.ets` | ArkTS V2 组件源码（`@ObservedV2`/`@Trace`） |
| 动态接口桥接（V2） | `advanced_ui_component/editabletitlebarv2/interfaces/editabletitlebarv2.cpp` | V2 NAPI 模块注册 |
| 动态 JS 接口（V2） | `advanced_ui_component/editabletitlebarv2/interfaces/editabletitlebarv2.js` | V2 JS 接口导出 |
| 静态前端聚合（V1） | `advanced_ui_component_static/assembled_advanced_ui_component/@ohos.arkui.advanced.EditableTitleBar.ets` | 静态前端 V1 聚合组件 |
| 静态前端聚合（V2） | `advanced_ui_component_static/assembled_advanced_ui_component/@ohos.arkui.advanced.EditableTitleBarV2.ets` | 静态前端 V2 聚合组件 |

### 关键属性与事件

| 属性/事件 | 类型 | 说明 |
|-----------|------|------|
| `leftIconStyle` | `EditableLeftIconType` | 左侧图标样式（`Back`/`Cancel`） |
| `title` | `ResourceStr` | 主标题 |
| `subtitle` | `ResourceStr` | 副标题 |
| `isSaveIconRequired` | `boolean` | 是否显示保存图标 |
| `imageItem` | `EditableTitleBarItem` | 左侧图片项 |
| `menuItems` | `Array<EditableTitleBarMenuItem>` | 右侧菜单项列表 |
| `options` | `EditableTitleBarOptions` | 配置选项（背景色、模糊样式、安全区） |
| `onSave` | `() => void` | 保存回调 |
| `onCancel` | `() => void` | 取消回调 |
| `leftIconDefaultFocus` | `boolean` | 左侧图标默认焦点 |
| `saveIconDefaultFocus` | `boolean` | 保存图标默认焦点 |

### 关键类型

| 类型 | 说明 |
|------|------|
| `EditableLeftIconType` | 枚举：`Back`、`Cancel` |
| `EditableTitleBarMenuItem` | 菜单项接口（`value`、`isEnabled`、`action`、`symbolStyle` 等） |
| `EditableTitleBarItem` | `EditableTitleBarMenuItem` 的别名 |
| `EditableTitleBarOptions` | 配置选项（`backgroundColor`、`backgroundBlurStyle`、`safeAreaTypes`、`safeAreaEdges`） |
| `EditableTitleBarTheme` | 主题类（图标颜色、背景色、标题色等） |

### V2 增强类型

V2 版本（`editabletitlebarv2.ets`）引入了 `@ObservedV2`/`@Trace` 响应式类：

| 类型 | 说明 |
|------|------|
| `EditableLeftIconV2` | `@ObservedV2` 类，含 `iconType`、`defaultFocus`、`onAction` |
| `EditableTitleV2` | `@ObservedV2` 类，含 `mainTitle`、`subTitle` |
| `EditableLeftIconTypeV2` | 枚举：`Back`、`Cancel`（V2 版本） |

### 与 TitleBar/Navigation 标题区的协作

EditableTitleBar 与 Navigation 内部的 TitleBar（`title_bar_pattern.cpp`）是**不同层级**的组件：

- **Navigation TitleBar**：Navigation 容器内部的标题栏子组件，由 `TitleBarPattern` 实现，属于 `components_ng` 框架层。
- **EditableTitleBar**：应用层高级组件，独立于 Navigation 使用，提供编辑/只读态切换能力。应用可将其嵌入 `NavDestination` 内容区或独立页面中。

两者无直接继承或组合关系。EditableTitleBar 通过 `@Provide`/`@Inject`（V1）或 `@ObservedV2`（V2）在内部子组件间共享主题状态。

### 测试入口

| 类型 | 稳定路径 | 用途 |
|------|----------|------|
| Context registry | `docs/context_registry.json` | EditableTitleBar 的 KB、源码、API 统一路由 |

> 注：EditableTitleBar 当前暂无独立单元测试。

### 相关 Spec

| Spec | 路径 | 说明 |
|------|------|------|
| 暂无独立 Spec | — | EditableTitleBar 为高级 UI 组件，当前无独立 Spec 规格 |

## 常见问题定位

| 问题 | 优先查看 |
|------|----------|
| 组件不显示 | `editabletitlebar.ets` 的 `build()` 方法和属性传递 |
| 保存/取消回调不触发 | `onSave`/`onCancel` 属性绑定 |
| 菜单项溢出 | `maxCountOfExtraItems`（3）/ `maxOtherCountOfExtraItems`（2）限制 |
| 静态前端不生效 | `assembled_advanced_ui_component/` 中的聚合源码 |
| V2 状态不更新 | `@ObservedV2`/`@Trace` 装饰器使用是否正确 |
| 主题颜色异常 | `EditableTitleBarTheme` 类和 `onWillApplyTheme` 回调 |
| 字体缩放不生效 | `aboutToAppear` 中的 `isFollowingSystemFontScale`/`maxFontScale` 初始化 |

## 调试入口

- 组件源码：从 `editabletitlebar.ets` 跟踪 `build()` 方法，查看 `leftIconLayout`/`titleLayout`/`rightMenuItemsLayout`。
- V2 响应式：从 `editabletitlebarv2.ets` 跟踪 `@ObservedV2` 类的 `@Trace` 属性变化。
- NAPI 模块：`editabletitlebar.cpp` 中 `NAPI_arkui_advanced_EditableTitleBar_GetABCCode` 和 `EditableTitleBarRegisterModule`。
- 底层依赖：EditableTitleBar 基于 `Flex`/`Row`/`Image`/`Button` 等基础组件构建，查看对应 Pattern 源码。

## 相关主题

- [Navigation](navigation.md)（Navigation 内部 TitleBar）
- [NavDestination](navdestination.md)
