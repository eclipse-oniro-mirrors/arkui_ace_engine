# FrameNodeAdapter Context

> 文档版本：v1.0
> 更新时间：2026-12-15
> 来源：`docs/context_registry.json` 主题 `FrameNodeAdapter`

## 定位

「FrameNodeAdapter」是 AGENTS.md §3.2 KB 路由表中的检索术语（`Term: CustomNode, CustomSpan, FrameNodeAdapter → docs/kb/components/custom-node/`），用于将 ArkTS 自定义节点与 native `FrameNode` 之间的互转/适配需求路由到 custom-node 知识库。

ace_engine 源码中**没有名为 `FrameNodeAdapter` 的类**；该术语实际覆盖的是 `components_ng/pattern/custom/` 下一组负责 ArkTS↔native 节点适配的组件：`CustomNode`、`CustomNodeBase`、`CustomMeasureLayoutNode`、`CustomNodePattern`、`CustomNodeStatic`，以及与 `BuilderNode`/`NodeContent`/`ContentSlot` 的协作。本文档澄清术语映射并提供源码入口。

## 快速路由

### 源码入口

| 关注点 | 稳定路径 | 说明 |
|--------|----------|------|
| CustomNode | `frameworks/core/components_ng/pattern/custom/custom_node.h` | 自定义节点（ArkTS 与 native 互转的核心节点） |
| CustomNodeBase | `frameworks/core/components_ng/pattern/custom/custom_node_base.h` | 自定义节点基类 |
| CustomNodePattern | `frameworks/core/components_ng/pattern/custom/custom_node_pattern.h` | 自定义节点 Pattern |
| CustomNodeStatic | `frameworks/core/components_ng/pattern/custom/custom_node_static.h` | 静态前端自定义节点入口 |
| CustomMeasureLayoutNode | `frameworks/core/components_ng/pattern/custom/custom_measure_layout_node.h` | 自定义测量/布局节点（`onMeasureSize`/`onLayout`） |
| CustomNodeLayoutAlgorithm | `frameworks/core/components_ng/pattern/custom/custom_node_layout_algorithm.h` | 自定义布局算法 |
| CustomAppBarNode | `frameworks/core/components_ng/pattern/custom/custom_app_bar_node.h` | 自定义应用栏节点 |
| CustomTitleNode | `frameworks/core/components_ng/pattern/custom/custom_title_node.h` | 自定义标题节点 |
| NodeContent | `frameworks/core/components_ng/syntax/node_content.cpp` | `NodeContent`（addFrameNode/removeFrameNode，ContentSlot 底层） |
| ContentSlot | `frameworks/core/components_ng/syntax/content_slot_node.cpp` | 内容插槽节点 |

### 与 BuilderNode/NodeContainer 的协作

| 概念 | 角色 | 关系 |
|------|------|------|
| FrameNode | native 侧通用框架节点 | 自定义节点继承或持有 FrameNode |
| BuilderNode | ArkTS 侧通过 `BuilderNode` 构建 native 子树 | BuilderNode 产物挂载到 ContentSlot/NodeContent |
| NodeContent | 节点内容容器 | `addFrameNode`/`removeFrameNode` 动态管理子节点 |
| ContentSlot | 内容插槽组件 | 将 NodeContent 暴露给声明式语法 |
| CustomMeasureLayoutNode | 自定义测量/布局 | 在 `onMeasureSize`/`onLayout` 回调中自定义节点尺寸 |

### 常见误用

- **混淆 FrameNode 类名与方法**：`FrameNode`、`Pattern`、`LayoutProperty` 是**类型（类）**，不是可调用方法，不可加 `()`。加括号或判断可调用性前须查阅头文件确认标识符类型（见 AGENTS.md §8 Common Agent Pitfalls）。
- **直接编辑 generated 产物**：静态前端自定义节点的聚合源码位于 `advanced_ui_component_static/`，属生成产物，须改源码生成器而非直接编辑。

## 常见问题定位

| 问题 | 优先查看 |
|------|----------|
| 自定义节点不显示 | `custom_node.cpp` 的构建链路与 `CustomNodePattern::OnAttachToMainTree` |
| 自定义测量不生效 | `custom_measure_layout_node.cpp` 的 `onMeasureSize`/`onLayout` 回调注册 |
| 静态前端自定义节点缺失 | `custom_node_static.cpp` 的静态入口 |
| ArkTS↔native 节点传递 | `NodeContent::addFrameNode`/`removeFrameNode` |

## 相关主题

- [ContentSlot](content-slot.md)
- [NodeContainer](node-container.md)
- [Custom Measure/Layout](../../capabilities/custom-measure-layout.md)
