# SymbolGlyph、SymbolSpan、Marquee 与 Hyperlink 工作流示例

本目录为独立动态 ArkTS 示例，入口 `Index.ets` 带有 `@Preview`。
沿用 `samples/symbol-marquee-hyperlink-20261204` 的独立 Sample 结构。
仅新增本目录，不修改原示例、工程入口、路由、权限、依赖或引擎代码。

## 来源

2026-12-14 使用 GitCode CLI 读取了 applications_app_samples 的以下示例：

- [SymbolSceneExample.ets](https://gitcode.com/openharmony/applications_app_samples/blob/master/code/DocsSample/ArkUISample/TextComponent/entry/src/main/ets/pages/symbol/SymbolSceneExample.ets)：参考符号工具栏的状态与动效组合。
- [SymbolAddToText.ets](https://gitcode.com/openharmony/applications_app_samples/blob/master/code/DocsSample/ArkUISample/TextComponent/entry/src/main/ets/pages/symbol/SymbolAddToText.ets)：参考 Text 内的符号、颜色与渲染策略。

原始作者为 OpenHarmony contributors，原示例与本目录代码使用 Apache-2.0。
Marquee 和 Hyperlink 场景参考本工程已有组件示例，并按应用工作流重新组合。
未引入上游示例的公共组件、资源文件或依赖。

## 文件

| 文件 | 示例内容 |
| --- | --- |
| `Index.ets` | 组件选择、独立预览与重建当前页 |
| `SymbolGlyphWorkflowSample.ets` | 工具栏、资源画廊、颜色、字重、渲染与动效 |
| `SymbolSpanWorkflowSample.ets` | 图文状态卡、资料列表、段落布局与渲染对照 |
| `MarqueeWorkflowSample.ets` | 公告控制、有限循环、更新策略、方向与字体缩放 |
| `HyperlinkWorkflowSample.ets` | 资源目录、图片入口、响应区域、拖拽与焦点 |
| `SampleControls.ets` | 参数按钮、说明、计数与事件面板 |
| `SampleData.ets` | 符号参数、资料、公告与资源链接 |

## 运行

1. 在 DevEco Studio 打开 `examples/TextComponentTest` 并同步本机 SDK。
2. 打开本目录 `Index.ets`，使用 `@Preview` 检查布局和状态交互。
3. 设备运行时，在个人副本的 `main_pages.json` 追加 `pages/35-SymbolAndLinkWorkflows/Index`。
4. 在个人副本中将 `EntryAbility.ets` 的 loadContent 页面设为该路径，配置个人签名。
5. 使用兼容设备确认动效、滚动、拖拽、键盘和系统浏览器跳转。
6. 若联网跳转需要网络权限，按 Hyperlink 官方文档在个人副本声明。

本目录沿用工程 API 18 配置，使用的 symbolEffect、marqueeUpdateStrategy 从 API 12 提供。
图片复用 `app.media.startIcon`，符号使用已有的 Wi-Fi、文件夹与回收站系统资源。
已配置 SDK、依赖和签名后，在工程目录执行：

```bash
hvigorw --mode module -p product=default -p module=entry@default assembleHap
```

## 人工检查

- SymbolGlyph：连续点击工具栏，删除至零后重新新建；切换资源、颜色、字重与渲染策略；重复触发动效并重置。
- SymbolSpan：点击资料标题；增删本地计数；调整宽度、文字和符号字号、对齐、行数；比较显式换行和渲染策略。
- Marquee：启动、暂停、继续、完成后重播；切换参数；滚动中更新文本；分别启动策略、方向、边界与字体缩放对照。
- Hyperlink：筛选目录并切换目标；检查标题、地址和图片同步；调整响应区域；比较固定禁用与拖拽状态。
- 键盘与鼠标：观察主链接焦点、悬停与事件面板；面板不表示网页已成功加载。
- 各组件：重置本页、重建当前页、切换组件后检查初始状态；文件和网络状态为本地演示数据。
- 事件：主公告最多保留 6 条，主链接最多保留 8 条；公告旧实例回调不会累计到新实例。
- 报告异常时记录组件、参数、操作顺序、SDK、系统版本和设备型号。
