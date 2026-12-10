import { router } from '@kit.ArkUI';
import {
  OnMenuItemClickWithTextCallback,
  SelectionContainer,
  SelectionContainerEditMenuOptions,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例3：通过 editMenuOptions 在系统菜单基础上增删菜单项并拦截系统行为。
@Entry
@Component
struct EditMenuOptionsPage {
  @State selectedText: string = '（暂无选中）';
  @State menuClickLog: string = '';

  // 每次菜单显示前触发：移除系统“翻译/搜索”项，追加自定义项。
  onCreateMenu = (menuItems: Array<TextMenuItem>) => {
    const removeIndex = (id: TextMenuItemId): void => {
      let targetIndex = menuItems.findIndex((item: TextMenuItem) => item.id.equals(id));
      if (targetIndex !== -1) {
        menuItems.splice(targetIndex, 1);
      }
    };
    removeIndex(TextMenuItemId.TRANSLATE);
    removeIndex(TextMenuItemId.SEARCH);

    const customItems: Array<TextMenuItem> = [
      { content: '标注', id: TextMenuItemId.of('highlight') },
      { content: '收藏', id: TextMenuItemId.of('bookmark') },
      { content: '批注', id: TextMenuItemId.of('comment') },
      { content: '导出', id: TextMenuItemId.of('export') }
    ];
    menuItems.push(...customItems);
    return menuItems;
  };

  // 菜单项点击回调：return true 表示已拦截，return false 表示走系统默认行为。
  onMenuItemClick: OnMenuItemClickWithTextCallback = (menuItem: TextMenuItem, text: string) => {
    this.menuClickLog = `点击：${menuItem.content}，文本：${text}`;

    if (menuItem.id.equals(TextMenuItemId.COPY)) {
      this.selectedText = `已复制：${text}`;
      return true;
    }
    if (menuItem.id.equals(TextMenuItemId.SELECT_ALL)) {
      this.selectedText = `全选：${text}`;
      return false;
    }
    const customMap: Record<string, string> = {
      'highlight': '已标注',
      'bookmark': '已收藏',
      'comment': '已批注',
      'export': '已导出'
    };
    for (const key of Object.keys(customMap)) {
      if (menuItem.id.equals(TextMenuItemId.of(key))) {
        this.selectedText = `${customMap[key]}：${text}`;
        return true;
      }
    }
    return false;
  };

  @State editMenuOptions: SelectionContainerEditMenuOptions = {
    onCreateMenu: this.onCreateMenu,
    onMenuItemClick: this.onMenuItemClick
  };

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '扩展菜单选项', subtitle: 'editMenuOptions' })

      Scroll() {
        Column({ space: 12 }) {
          Text('长按下方区域选择文本，菜单中已移除翻译/搜索并新增自定义项')
            .fontSize(14)
            .fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text(SAMPLE_PARAGRAPHS[0]).fontSize(18).lineHeight(26)
              Text(SAMPLE_PARAGRAPHS[1]).fontSize(18).lineHeight(26)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.DIRECT)
          .editMenuOptions(this.editMenuOptions)
          .onTextSelectionChange((value: Array<string>) => {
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
            if (this.menuClickLog.length > 0) {
              Text(this.menuClickLog)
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
