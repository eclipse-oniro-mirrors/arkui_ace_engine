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
  }
];

// 全局 TAG，便于日志过滤。
export const SAMPLE_TAG = 'SelectionContainerSample';
