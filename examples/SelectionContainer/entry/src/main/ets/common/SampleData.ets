import {
  SelectionContainer,
  SelectionContainerTextJoinStyle,
  SelectionContainerAttribute,
  SelectionContainerController
} from '@kit.ArkUI';

// 共用的可跨节点选中的文本段落，便于多个示例页面复用。
export const SAMPLE_PARAGRAPHS: string[] = [
  '第一段文本：SelectionContainer 支持跨多个 Text 组件进行连续选中与统一复制。',
  '第二段文本：选中文本按照 Text 组件的视觉顺序进行拼接，拼接方式可配置。',
  '第三段文本：可监听选中变化、复制前校验以及复制完成回调，实现业务定制。',
  '第四段文本：通过控制器可主动关闭选择菜单或清除当前选中文本。'
];

// 示例页面索引项定义，供首页列表导航使用。
export interface SampleEntry {
  title: string;
  route: string;
  summary: string;
}

export const SAMPLE_ENTRIES: SampleEntry[] = [
  {
    title: '跨节点选中文本并复制',
    route: 'pages/01-CrossNodeSelection',
    summary: 'copyOption / textJoinStyle / onTextSelectionChange / onWillCopy / onCopy'
  },
  {
    title: '绑定自定义选择菜单',
    route: 'pages/02-BindSelectionMenu',
    summary: 'bindSelectionMenu 与菜单出现/消失/显示/隐藏事件'
  },
  {
    title: '扩展菜单选项',
    route: 'pages/03-EditMenuOptions',
    summary: 'editMenuOptions 增删菜单项并拦截系统行为'
  },
  {
    title: '控制器关闭菜单与清除选中',
    route: 'pages/04-Controller',
    summary: 'SelectionContainerController.closeSelectionMenu / clearTextSelection'
  },
  {
    title: '颜色样式与拼接策略',
    route: 'pages/05-StyleAndJoin',
    summary: 'caretColor / selectedBackgroundColor / textJoinStyle 对比'
  },
  {
    title: '嵌套容器布局',
    route: 'pages/06-ContainerLayout',
    summary: '在 Row / Column / Scroll 等容器中混合 Text 的跨节点选择'
  },
  {
    title: '综合场景',
    route: 'pages/07-Comprehensive',
    summary: '阅读详情页：多段落 + 自定义菜单 + 复制校验 + 控制器'
  },
  {
    title: '多容器并存与选中隔离',
    route: 'pages/08-MultiContainer',
    summary: '同一页面多个 SelectionContainer，选中互不影响'
  },
  {
    title: '动态增删可选中段落',
    route: 'pages/09-DynamicParagraphs',
    summary: '数据驱动动态生成 / 删除 Text，验证动态场景下的跨节点选择'
  },
  {
    title: '可复制与不可复制混排',
    route: 'pages/10-CopyOptionMix',
    summary: 'CopyOptions.None / InApp 混合，验证不可复制 Text 不参与复制拼接'
  },
  {
    title: '深色模式与主题色适配',
    route: 'pages/11-DarkModeTheme',
    summary: 'caretColor / selectedBackgroundColor 跟随深浅色模式'
  },
  {
    title: 'onPrepareMenu 动态菜单',
    route: 'pages/12-OnPrepareMenu',
    summary: 'editMenuOptions.onPrepareMenu 根据选中文本长度动态调整菜单项'
  },
  { title: '仅Text参与选中', route: 'pages/13-TextOnly', summary: 'Image 等非 Text 组件不参与选中' },
  { title: '复制拦截校验', route: 'pages/14-CopyIntercept', summary: 'onWillCopy 返回 false 阻止复制' },
  { title: '聊天消息跨节点选中', route: 'pages/15-ChatSelection', summary: '多气泡文本连续选中' },
  { title: '文章阅读场景', route: 'pages/16-ArticleReading', summary: '标题+作者+正文跨节点选中' },
  { title: '评论列表跨节点选中', route: 'pages/17-CommentSelection', summary: '多条评论连续选中' },
  { title: '样式化文本选中', route: 'pages/18-StyledTextSelection', summary: '不同字号/粗细/颜色混排' },
  { title: '列表项跨节点选中', route: 'pages/19-SelectionInList', summary: 'List 内嵌套选中' },
  { title: '选择事件全链路日志', route: 'pages/20-SelectionEventLog', summary: '选中/复制/菜单事件追踪' },
  { title: '卡片内跨节点选中', route: 'pages/21-SelectionInCard', summary: '多卡片文本连续选中' },
  { title: '含分隔线的跨节点选中', route: 'pages/22-SelectionWithDivider', summary: 'Divider 不影响选中' },
  { title: '横向排列跨节点选中', route: 'pages/23-SelectionInRow', summary: 'Row 内多 Text 水平选中' },
  { title: '手柄颜色对比', route: 'pages/24-SelectionCaretColorCompare', summary: 'caretColor 多色方案' },
  { title: '拼接方式对比', route: 'pages/25-SelectionJoinStyleCompare', summary: 'NEWLINE vs DIRECT' },
  { title: '复制级别对比', route: 'pages/26-SelectionCopyOptionsCompare', summary: 'None/InApp/LocalDevice' },
  { title: '触控反馈开关对比', route: 'pages/27-SelectionEnableHaptic', summary: 'enableHapticFeedback 开关' },
  { title: '嵌套滚动容器选中', route: 'pages/28-SelectionNestedScroll', summary: 'Scroll 内 Text 跨节点选中' },
  { title: '菜单出现/消失时序', route: 'pages/29-SelectionMenuAppearLog', summary: 'onAppear/onDisappear 计数' },
  { title: '多层级嵌套选中', route: 'pages/30-SelectionMultiLevel', summary: '深层 Column/Row 嵌套' },
  { title: '选中底板颜色对比', route: 'pages/31-SelectionSelectedBgCompare', summary: 'selectedBackgroundColor 多色' },
  { title: '长文本跨节点选中', route: 'pages/32-SelectionLongText', summary: '多段长文本选中与复制' },
  { title: '菜单显示/隐藏事件', route: 'pages/33-SelectionMenuShowHide', summary: 'onMenuShow/onMenuHide' },
  { title: 'onWillCopy 日志', route: 'pages/34-SelectionWillCopyLog', summary: '复制前校验流程记录' },
  { title: '混合内容跨节点选中', route: 'pages/35-SelectionMixedContent', summary: 'Text/Image/Divider 混排' },
  { title: '段落间距与跨节点选中', route: 'pages/36-SelectionParagraphSpacing', summary: '不同 lineHeight/margin' },
  { title: 'TextSpan 混排选中', route: 'pages/37-SelectionTextSpanMix', summary: 'Span 文本参与跨节点拼接' },
  { title: 'ImageSpan 混排选中', route: 'pages/38-SelectionWithImageSpan', summary: '内联图片不参与拼接' },
  { title: 'Swiper 页内选中', route: 'pages/39-SelectionInSwiper', summary: '翻页后各页独立选中' },
  { title: 'Tabs 页内选中', route: 'pages/40-SelectionInTabs', summary: '标签页内跨节点选中' },
  { title: 'Grid 内跨节点选中', route: 'pages/41-SelectionInGrid', summary: '网格文本跨节点选中' },
  { title: '对齐方式对比', route: 'pages/42-SelectionTextAlignCompare', summary: 'TextAlign 左/中/右' },
  { title: '截断文本选中', route: 'pages/43-SelectionMaxLines', summary: 'maxLines 截断与完整拼接' },
  { title: '字符间距对比', route: 'pages/44-SelectionLetterSpacing', summary: 'letterSpacing 影响展示' },
  { title: '字体样式对比', route: 'pages/45-SelectionFontStyleCompare', summary: '斜体/字重/装饰线' },
  { title: '字体族对比', route: 'pages/46-SelectionFontFamilyCompare', summary: '不同 fontFamily 混排' },
  { title: '空文本拼接表现', route: 'pages/47-SelectionBlankText', summary: '空串与纯空格分段' },
  { title: 'Flex 换行选中', route: 'pages/48-SelectionInFlex', summary: '标签流式换行布局' },
  { title: 'Stack 叠放选中', route: 'pages/49-SelectionInStack', summary: '水印与前景层叠' },
  { title: '订单信息选中', route: 'pages/50-SelectionOrderNumber', summary: '标签与值跨节点选中' },
  { title: '搜索结果选中', route: 'pages/51-SelectionSearchResult', summary: '结果卡片跨项选中' },
  { title: '诗词排版选中', route: 'pages/52-SelectionPoetry', summary: '居中短句 DIRECT 拼接' },
  { title: '账单明细选中', route: 'pages/53-SelectionBillDetail', summary: '名称与金额行选中' },
  { title: '定时清除选中', route: 'pages/54-SelectionTimedClear', summary: '延时 clearTextSelection' },
  { title: '菜单响应方式对比', route: 'pages/55-SelectionMenuResponseCompare', summary: '长按与右键菜单' },
  { title: 'DIRECT 拼接重组', route: 'pages/56-SelectionDirectJoinRebuild', summary: '分段手动重组展示' },
  { title: '评分混排选中', route: 'pages/57-SelectionWithRating', summary: 'Rating 不参与拼接' },
  { title: '进度混排选中', route: 'pages/58-SelectionProgressText', summary: 'Progress 不参与拼接' },
  { title: '双栏排版选中', route: 'pages/59-SelectionTwoColumn', summary: '左右栏视觉顺序' },
  { title: '脚注排版选中', route: 'pages/60-SelectionFootnote', summary: '小字号脚注拼接' },
  { title: '通讯录条目选中', route: 'pages/61-SelectionContacts', summary: '联系人字段跨节点选中' },
  { title: '表格文本选中', route: 'pages/62-SelectionTableText', summary: '跨单元格按行拼接' },
  { title: '引用块排版选中', route: 'pages/63-SelectionQuoteBlock', summary: '多引用块跨节点选中' },
  { title: '通知中心选中', route: 'pages/64-SelectionNotification', summary: '多条通知跨条目选中' }
];

// 全局 TAG，便于日志过滤。
export const SAMPLE_TAG = 'SelectionContainerSample';
