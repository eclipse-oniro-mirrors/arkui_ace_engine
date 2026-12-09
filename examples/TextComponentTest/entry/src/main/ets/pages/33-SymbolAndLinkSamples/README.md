# SymbolGlyph、SymbolSpan、Marquee 与 Hyperlink 示例

本目录包含四个组件的交互示例，入口为 `Index.ets`。
页面结构参考 ace_engine PR #68791 的独立 Sample 方式。
仅新增目录，不修改原入口、路由、依赖、权限或引擎代码。

## 来源与改编

原始示例作者：OpenHarmony docs contributors。
文档来源：<https://gitcode.com/openharmony/docs>。
阅读的本地文档快照为 `44200f5a8d7e86dc1f259e337cbc0e4d64ddeb34`。
2026-12-04 已通过 GitCode CLI 拉取上游 master，核对四份文档的基础示例与本地读取版本一致。
以下链接使用上游文档路径，后续文档内容可能更新。

- [SymbolGlyph](https://gitcode.com/openharmony/docs/blob/master/zh-cn/application-dev/reference/apis-arkui/arkui-ts/ts-basic-components-symbolGlyph.md)：字重、渲染与动效策略示例，以及 symbolEffect 的开关和触发值示例。
- [SymbolSpan](https://gitcode.com/openharmony/docs/blob/master/zh-cn/application-dev/reference/apis-arkui/arkui-ts/ts-basic-components-symbolSpan.md)：Text 内的字重、颜色和动效策略示例。
- [Marquee](https://gitcode.com/openharmony/docs/blob/master/zh-cn/application-dev/reference/apis-arkui/arkui-ts/ts-basic-components-marquee.md)：动态内容、更新策略和滚动回调示例。
- [Hyperlink](https://gitcode.com/openharmony/docs/blob/master/zh-cn/application-dev/reference/apis-arkui/arkui-ts/ts-container-hyperlink.md)：文本与 Image 子节点两种链接形式。

来源文档按 [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) 提供。
改编自上述文档的示例部分保留该许可和归属；新增代码按文件头的 Apache-2.0 许可提供。
改编包括拆分组件、缩小对照字号、增加状态控制、重置操作、事件面板和边界对照。
Marquee 示例没有引入文档中的时钟、API 23 spacing/delay 或 API 26 onStop。
Hyperlink 图片替换为本工程已有的 `app.media.startIcon`，未新增媒体文件。

## 环境

- 使用动态 ArkTS 工程；不要混用 docs 中的静态 ArkTS 示例。
- 本目录使用的 symbolEffect 和 marqueeUpdateStrategy 从 API 12 提供。
- 可配合本工程现有 API 18 配置；最终以实际 SDK 编译与设备验证结果为准。
- 设备应提供示例引用的系统 symbol 资源和系统浏览器。
- 符号效果依赖所选字形，单层与多层字形的表现可能不同。
- 预览器可用于检查布局，动效、拖拽和网页跳转需在设备确认。

## 打开方式

### 预览

1. 在 DevEco Studio 中打开 `examples/TextComponentTest`。
2. 配置本机已安装的 SDK，完成工程同步。
3. 打开本目录 `Index.ets`，选择 `@Preview` 入口。
4. 在顶部选择组件，滚动页面查看对照与参数按钮。

### 设备运行

为了保留原工程行为，请在个人副本中完成以下设置：

1. 在 `entry/src/main/resources/base/profile/main_pages.json` 的 `src` 数组追加路径：

   ```json
   "pages/33-SymbolAndLinkSamples/Index"
   ```

2. 把个人副本 `EntryAbility.ets` 中 `windowStage.loadContent` 的页面路径设为该路径。
3. 配置个人签名并连接兼容设备，运行 `entry` 模块。
4. 如要验证联网跳转，按 Hyperlink 官方文档在个人副本声明所需网络权限。
5. 使用系统浏览器检查跳转；本示例不使用 Web 组件，也不自行发起网络请求。

已配置 SDK、依赖与签名的工程可执行：

```bash
hvigorw --mode module -p product=default -p module=entry@default assembleHap
```

## 文件说明

| 文件 | 用途 |
| --- | --- |
| `Index.ets` | 预览入口及四个组件的切换 |
| `SymbolGlyphSample.ets` | 独立符号的字体、渲染与动效 |
| `SymbolSpanSample.ets` | 符号与文字的行内混排及父 Text 布局 |
| `MarqueeSample.ets` | 可配置跑马灯、回调与更新策略对照 |
| `MarqueeBoundarySample.ets` | 正反方向、短文本、空文本与静止对照 |
| `HyperlinkSample.ets` | 文本、图片、启用、拖拽、响应区域与焦点 |
| `SampleControls.ets` | 参数选择与说明组件 |
| `SampleData.ets` | 8 组跑马灯内容与 6 组链接内容 |

## 人工检查清单

这些条目是操作与观察点，不表示已完成设备验证。

| 组件 | 操作 | 观察点 |
| --- | --- | --- |
| 入口 | 依次进入四个组件并返回 | 页面可进入、滚动和操作 |
| SymbolGlyph | 切换垃圾桶、文件夹、Wi-Fi | 主符号更新，固定对照仍使用各自资源 |
| SymbolGlyph | 切换 32 / 64 / 96 字号 | 独立符号尺寸变化 |
| SymbolGlyph | 切换 Lighter / Normal / Bold | 主符号与固定字重对照 |
| SymbolGlyph | 切换三组颜色与三种渲染策略 | 同一多层符号的颜色层次 |
| SymbolGlyph | 切换 NONE / SCALE / HIERARCHICAL | 传统策略作用于主符号 |
| SymbolGlyph | 点击主符号 | 点击次数递增 |
| SymbolGlyph | 开启和停止层级动效 | Boolean 开关控制持续效果 |
| SymbolGlyph | 连续点击替换符号 | 符号源与触发值同步变化 |
| SymbolGlyph | 连续点击触发弹跳 | 同一符号可再次触发动效 |
| SymbolSpan | 修改符号字号，保持文字字号 | 观察行内符号与文字的相对大小 |
| SymbolSpan | 修改文字字号，保持符号字号 | 观察父 Text 字体对周围 Span 的影响 |
| SymbolSpan | 切换三种字重与渲染策略 | Text 内符号的局部样式 |
| SymbolSpan | 英文长句、窄宽度、1 行 | 符号参与布局和截断的效果 |
| SymbolSpan | 显式换行、2 行或4行 | 换行与最大行数限制 |
| SymbolSpan | 修改 Start / Center / End | 整个 Text 段落的对齐 |
| SymbolSpan | 观察多个符号段落 | 三个不同尺寸符号与文字混排 |
| Marquee | 启动、暂停、继续 | 滚动状态的变化 |
| Marquee | 循环设为 1 或 3 | 记录 onStart、onBounce 与 onFinish |
| Marquee | 完成后点击重新创建并启动 | 新实例的事件重新统计 |
| Marquee | 切换步长 2 / 6 / 12 | 同一内容下的移动速度差异 |
| Marquee | 滚动中更新文本 | 当前策略对更新位置的影响 |
| Marquee | 启动策略对照后同时更新 | DEFAULT 与 PRESERVE_POSITION 的区别 |
| Marquee | 切换短文本、单字符、空文本 | 不应继续显示上一段长文本 |
| Marquee | 正反方向对照 | 相同参数下两个方向的移动 |
| Marquee | 系统调整字号，切换 allowScale | 字体缩放行为 |
| Hyperlink | 切换六组链接 | 文本和目标地址同步变化 |
| Hyperlink | 切换颜色、宽度、内边距与透明度 | 主链接布局与外观 |
| Hyperlink | 点击文本与图片链接 | 系统浏览器处理目标地址 |
| Hyperlink | 主链接禁用后点击 | 与固定禁用链接比较 |
| Hyperlink | 切换拖拽并长按 | 与固定拖拽开关对照比较 |
| Hyperlink | 左半响应区域打开后点击两侧 | 比较边框内两侧的命中结果 |
| Hyperlink | 键盘焦点与鼠标悬停 | 记录对应回调及外观变化 |
| 各组件 | 修改参数后重置 | 恢复各页面初始参数 |

## 记录约定

- 主跑马灯、更新策略对照与边界对照分别控制启动状态。
- Marquee 事件面板只统计主跑马灯，最多保留最近 8 条事件。
- 清空事件记录不代表重启滚动，重建按钮会显式创建新实例。
- 循环结束后显示的是 start 参数，不把它冒充为动画实际运行状态。
- Hyperlink 焦点和悬停记录仅对应主链接，固定对照不会累计到该面板。
- Hyperlink 参数按钮只影响主链接；固定对照按标题标明的属性展示。
- 切换组件会销毁原组件，返回时恢复该组件的初始状态。
- 出现异常时记录组件、参数、操作顺序、设备型号、系统版本和 SDK 版本。
