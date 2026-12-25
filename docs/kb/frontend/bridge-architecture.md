# Bridge Architecture Context

> 文档版本：v1.0
> 更新时间：2026-12-15
> 来源：`docs/context_registry.json` 主题 `BridgeArchitecture`

## 定位

ace_engine 前端桥接层（bridge）位于 `frameworks/bridge/`，是 ArkTS/JS 声明式语法与 native 框架（components_ng）之间的转换层。ace_engine 存在**多条前端管线**，对应不同语言/编译形态，必须区分使用，不得混淆（见 AGENTS.md §8 Common Agent Pitfalls「Confusing declarative_frontend (dynamic) and arkts_frontend (static)」）。

## 前端管线分类

| 前端 | 目录 | 形态 | 说明 |
|------|------|------|------|
| declarative_frontend（动态） | `frameworks/bridge/declarative_frontend/` | JSI 动态 | 基于 JSI 的动态前端，运行时解释 ArkTS/JS，`@Component`/`@State` 等 V1 装饰器 |
| arkts_frontend（静态） | `frameworks/bridge/arkts_frontend/` | 静态编译 | 基于 arkoala 的静态前端，编译期生成，`@ObservedV2`/`@Trace` 等 V2 装饰器 |
| js_frontend | `frameworks/bridge/js_frontend/` | JS | 传统 JS 前端 |
| card_frontend | `frameworks/bridge/card_frontend/` | 卡片 | 卡片场景前端 |
| cj_frontend | `frameworks/bridge/cj_frontend/` | Cangjie | Cangjie 语言前端 |
| plugin_frontend | `frameworks/bridge/plugin_frontend/` | 插件 | 插件场景前端 |

## 快速路由

### 动态前端（declarative_frontend）入口

| 关注点 | 稳定路径 | 说明 |
|--------|----------|------|
| 前端入口 | `frameworks/bridge/declarative_frontend/declarative_frontend.cpp` | 动态前端实现 |
| Ark 组件 | `frameworks/bridge/declarative_frontend/ark_component/` | Ark 动态组件桥接（`ArkComponent.ts` 等） |
| Ark 直接组件 | `frameworks/bridge/declarative_frontend/ark_direct_component/` | 直接组件桥接 |
| Ark Modifier | `frameworks/bridge/declarative_frontend/ark_modifier/` | 动态 Modifier（如 `relative_container_modifier.ts`） |
| Ark Node | `frameworks/bridge/declarative_frontend/ark_node/` | Node 桥接 |
| JSI 引擎 | `frameworks/bridge/declarative_frontend/engine/jsi/` | JSI 引擎（`jsi_declarative_engine.cpp`） |
| JSI nativeModule | `frameworks/bridge/declarative_frontend/engine/jsi/nativeModule/` | native 模块桥接（`arkts_native_common_bridge.cpp`） |
| JS View | `frameworks/bridge/declarative_frontend/jsview/` | JS 侧视图（`js_view_abstract.cpp`/`js_view.cpp` 等） |

### 静态前端（arkts_frontend）入口

| 关注点 | 稳定路径 | 说明 |
|--------|----------|------|
| 前端入口 | `frameworks/bridge/arkts_frontend/arkts_frontend.cpp` | 静态前端实现 |
| 动态前端（静态内） | `frameworks/bridge/arkts_frontend/arkts_dynamic_frontend.cpp` | 静态前端内的动态适配 |
| 生成器 | `frameworks/bridge/arkts_frontend/arkoala_generator/` | arkoala 代码生成器源码（**编辑此处而非生成产物**） |
| arkoala 产物 | `frameworks/bridge/arkts_frontend/arkoala/` | 生成产物（禁止直接编辑） |
| ANI 模块 | `frameworks/bridge/arkts_frontend/ani_context_module.cpp` | ANI 上下文模块 |
| koala_projects | `frameworks/bridge/arkts_frontend/koala_projects/arkoala-arkts/` | ArkTS 静态项目（`@ohos.arkui.*.ets`/`*.ts`） |

### 共用桥接

| 关注点 | 稳定路径 | 说明 |
|--------|----------|------|
| 通用桥接 | `frameworks/bridge/common/` | 前端共用桥接（media_query 等） |
| codec | `frameworks/bridge/codec/` | 编解码 |

## 关键约束

- **动态/静态管线不可混用**：declarative_frontend 的 `JSView`/`ViewStackProcessor` 与 arkts_frontend 的静态生成代码 API 不同，新代码须按目标前端选择（见 AGENTS.md §8）。
- **生成产物禁止直接编辑**：`arkts_frontend/arkoala/`（生成产物）与 `advanced_ui_component_static/assembled_advanced_ui_component/`（聚合产物）须改源码生成器（`arkoala_generator/`）而非直接编辑（见 AGENTS.md §8 Hard Boundaries）。
- **状态管理绑定**：动态前端状态管理见 `docs/kb/frontend/state_management/`（V1/V2 core/decorators），JSI 绑定见 `cpp-bindings.md`。

## 常见问题定位

| 问题 | 优先查看 |
|------|----------|
| 混淆动态/静态前端 | 确认目标 `components/`（legacy）/`components_ng/`（new）与前端对应关系 |
| 静态前端组件不生效 | `arkoala_generator/` 源码生成器是否更新，勿改 `arkoala/` 产物 |
| JSI 绑定问题 | `engine/jsi/jsi_declarative_engine.cpp` 与 `nativeModule/arkts_native_common_bridge.cpp` |
| common bridge 缺失 | `frameworks/bridge/common/` |

## 相关主题

- [State Management](state-management.md)
- [State Management C++ Bindings](state_management/cpp-bindings.md)
- [Advanced UI Component Static](advanced-ui-component-static.md)
