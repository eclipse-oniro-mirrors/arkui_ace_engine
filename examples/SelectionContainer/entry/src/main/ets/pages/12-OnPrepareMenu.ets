import { router } from '@kit.ArkUI';
import {
  OnMenuItemClickWithTextCallback,
  SelectionContainer,
  SelectionContainerEditMenuOptions,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例12：editMenuOptions 的 onPrepareMenu 回调。
// 该回调在文本选中内容变化后、菜单显示前触发，可在其中根据选中文本动态调整菜单项。
// 本页根据选中长度：≤5 字仅显示“复制”；>5 字追加“摘要”；>20 字再追加“全文导出”。
@Entry
@Component
struct OnPrepareMenuPage {
  @State selectedText: string = '（暂无选中）';
  @State menuLog: string = '';
  @State actionLog: string = '';

  onCreateMenu = (menuItems: Array<TextMenuItem>) => {
    return menuItems;
  };

  // onPrepareMenu 仅接收 menuItems 参数，选中文本需在 onTextSelectionChange 中预先记录。
  // 本页根据最近一次选中文本的长度动态决定追加哪些菜单项。
  private lastJoinedText: string = '';

  onPrepareMenu = (menuItems: Array<TextMenuItem>): Array<TextMenuItem> => {
    const length: number = this.lastJoinedText.length;
    this.menuLog = `onPrepareMenu 触发，选中文本长度=${length}`;

    // 移除系统搜索与翻译，避免干扰自定义逻辑展示
    const filtered = menuItems.filter((item: TextMenuItem) => {
      return !item.id.equals(TextMenuItemId.SEARCH) && !item.id.equals(TextMenuItemId.TRANSLATE);
    });

    if (length > 5) {
      filtered.push({ content: '生成摘要', id: TextMenuItemId.of('summary') } as TextMenuItem);
    }
    if (length > 20) {
      filtered.push({ content: '全文导出', id: TextMenuItemId.of('fullexport') } as TextMenuItem);
    }
    return filtered;
  };

  onMenuItemClick: OnMenuItemClickWithTextCallback = (menuItem: TextMenuItem, text: string) => {
    this.actionLog = `点击：${menuItem.content}`;
    if (menuItem.id.equals(TextMenuItemId.COPY)) {
      this.selectedText = `已复制：${text}`;
      return true;
    }
    if (menuItem.id.equals(TextMenuItemId.of('summary'))) {
      this.selectedText = `摘要：${text.slice(0, 8)}…`;
      return true;
    }
    if (menuItem.id.equals(TextMenuItemId.of('fullexport'))) {
      this.selectedText = `已导出全文（${text.length} 字）`;
      return true;
    }
    return false;
  };

  @State editMenuOptions: SelectionContainerEditMenuOptions = {
    onCreateMenu: this.onCreateMenu,
    onMenuItemClick: this.onMenuItemClick,
    onPrepareMenu: this.onPrepareMenu
  };

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: 'onPrepareMenu 动态菜单', subtitle: 'editMenuOptions.onPrepareMenu' })

      Scroll() {
        Column({ space: 12 }) {
          Text('选中不同长度文本，菜单项会动态变化：≤5 字仅复制；>5 字加“生成摘要”；>20 字加“全文导出”')
            .fontSize(13)
            .fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text(SAMPLE_PARAGRAPHS[0]).fontSize(18).lineHeight(26)
              Text(SAMPLE_PARAGRAPHS[1]).fontSize(18).lineHeight(26)
              Text(SAMPLE_PARAGRAPHS[2]).fontSize(18).lineHeight(26)
              Text(SAMPLE_PARAGRAPHS[3]).fontSize(18).lineHeight(26)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.DIRECT)
          .editMenuOptions(this.editMenuOptions)
          .onTextSelectionChange((value: Array<string>) => {
            // DIRECT 拼接策略下直接拼接；记录供 onPrepareMenu 使用
            this.lastJoinedText = value.join('');
            this.selectedText = `选中：${value.join(' | ')}`;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(12)
          .width('100%')

          Column({ space: 6 }) {
            Text('操作结果')
              .fontSize(14)
              .fontWeight(FontWeight.Medium)
            Text(this.selectedText)
              .fontSize(13)
              .fontColor($r('sys.color.font_secondary'))
              .width('100%')
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.menuLog)
              .fontSize(13)
              .fontColor($r('sys.color.font_primary'))
              .width('100%')
            if (this.actionLog.length > 0) {
              Text(this.actionLog)
                .fontSize(13)
                .fontColor($r('sys.color.font_secondary'))
                .width('100%')
            }
          }
          .width('100%')
          .padding(12)
          .backgroundColor($r('sys.color.background_secondary'))
          .borderRadius(10)
        }
        .width('100%')
        .padding(12)
      }
      .layoutWeight(1)
    }
    .width('100%')
    .height('100%')
    .backgroundColor($r('sys.color.background_primary'))
  }
}
