import { router } from '@kit.ArkUI';
import {
  OnMenuItemClickWithTextCallback,
  SelectionContainer,
  SelectionContainerController,
  SelectionContainerEditMenuOptions,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例7：综合场景 —— 文章阅读详情页。
// 融合多段落跨节点选择、复制校验、扩展菜单与控制器操作。
// 说明：bindSelectionMenu 与 editMenuOptions 同时设置时 bindSelectionMenu 优先，
// 故本页仅使用 editMenuOptions 扩展系统菜单，避免互相覆盖。
@Entry
@Component
struct ComprehensivePage {
  private controller: SelectionContainerController = new SelectionContainerController();
  @State selectedParts: string[] = [];
  @State copyResult: string = '';
  @State menuClickLog: string = '';
  @State allowCopy: boolean = true;

  // 扩展菜单：移除系统“搜索/翻译”，追加收藏与导出。
  onCreateMenu = (menuItems: Array<TextMenuItem>) => {
    const removeIndex = (id: TextMenuItemId): void => {
      let targetIndex = menuItems.findIndex((item: TextMenuItem) => item.id.equals(id));
      if (targetIndex !== -1) {
        menuItems.splice(targetIndex, 1);
      }
    };
    removeIndex(TextMenuItemId.SEARCH);
    removeIndex(TextMenuItemId.TRANSLATE);
    menuItems.push({ content: '收藏', id: TextMenuItemId.of('bookmark') } as TextMenuItem);
    menuItems.push({ content: '导出', id: TextMenuItemId.of('export') } as TextMenuItem);
    return menuItems;
  };

  onMenuItemClick: OnMenuItemClickWithTextCallback = (menuItem: TextMenuItem, text: string) => {
    this.menuClickLog = `点击：${menuItem.content}`;
    console.info(`${SAMPLE_TAG} comprehensive menu click: ${menuItem.content}`);
    if (menuItem.id.equals(TextMenuItemId.COPY)) {
      this.copyResult = `已复制：${text}`;
      return true;
    }
    if (menuItem.id.equals(TextMenuItemId.of('bookmark'))) {
      this.copyResult = `已收藏：${text}`;
      return true;
    }
    if (menuItem.id.equals(TextMenuItemId.of('export'))) {
      this.copyResult = `已导出：${text}`;
      return true;
    }
    return false;
  };

  @State editMenuOptions: SelectionContainerEditMenuOptions = {
    onCreateMenu: this.onCreateMenu,
    onMenuItemClick: this.onMenuItemClick
  };

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '综合场景：阅读详情页', subtitle: '多能力组合使用' })

      Scroll() {
        Column({ space: 12 }) {
          Column({ space: 4 }) {
            Text('SelectionContainer 能力概览')
              .fontSize(20)
              .fontWeight(FontWeight.Bold)
            Text('ArkUI · 跨节点文本选择 · API 26')
              .fontSize(12)
              .fontColor($r('sys.color.font_secondary'))
          }
          .width('100%')
          .alignItems(HorizontalAlign.Start)

          Row({ space: 6 }) {
            Text('允许复制').fontSize(13).fontColor($r('sys.color.font_secondary'))
            Toggle({ type: ToggleType.Switch, isOn: this.allowCopy })
              .onChange((on: boolean) => {
                this.allowCopy = on;
              })
          }
          .width('100%')
          .justifyContent(FlexAlign.Center)

          SelectionContainer({ controller: this.controller }) {
            Column({ space: 12 }) {
              ForEach(SAMPLE_PARAGRAPHS, (paragraph: string, index: number) => {
                Column({ space: 2 }) {
                  Text(`第 ${index + 1} 段`)
                    .fontSize(12)
                    .fontColor($r('sys.color.font_secondary'))
                  Text(paragraph)
                    .fontSize(17)
                    .lineHeight(24)
                }
                .width('100%')
                .alignItems(HorizontalAlign.Start)
              }, (paragraph: string, index: number) => `${index}-${paragraph}`)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .caretColor('#007DFF')
          .selectedBackgroundColor('#33007DFF')
          .editMenuOptions(this.editMenuOptions)
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onWillCopy((value: string) => {
            return this.allowCopy;
          })
          .onCopy((value: string) => {
            this.copyResult = `已复制：${value}`;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(12)
          .width('100%')

          Row({ space: 12 }) {
            Button('关闭菜单')
              .onClick(() => {
                this.controller.closeSelectionMenu();
              })
            Button('清除选中')
              .onClick(() => {
                this.controller.clearTextSelection();
                this.selectedParts = [];
              })
          }
          .width('100%')
          .justifyContent(FlexAlign.Center)

          Column({ space: 6 }) {
            Text('选中分段')
              .fontSize(14)
              .fontWeight(FontWeight.Medium)
            if (this.selectedParts.length === 0) {
              Text('（暂无选中）')
                .fontSize(13)
                .fontColor($r('sys.color.font_secondary'))
            } else {
              ForEach(this.selectedParts, (part: string, index: number) => {
                Text(`[${index + 1}] ${part}`)
                  .fontSize(13)
                  .fontColor($r('sys.color.font_secondary'))
                  .width('100%')
              }, (part: string, index: number) => `${index}-${part}`)
            }
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.copyResult.length === 0 ? '操作结果：无' : this.copyResult)
              .fontSize(13)
              .fontColor($r('sys.color.font_primary'))
              .width('100%')
            if (this.menuClickLog.length > 0) {
              Text(this.menuClickLog).fontSize(13)
                .fontColor($r('sys.color.font_secondary')).width('100%')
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
