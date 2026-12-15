import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例19：列表项跨节点选中。
// 在 List 中嵌套 SelectionContainer，验证列表场景下的跨节点选择。
interface ListItem {
  id: number;
  title: string;
  content: string;
}

@Entry
@Component
struct SelectionInListPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  private items: ListItem[] = [
    { id: 1, title: '特性一', content: '跨节点选中支持跨多个 Text 组件进行连续选择。' },
    { id: 2, title: '特性二', content: '选中文本按视觉顺序拼接，拼接方式可配置。' },
    { id: 3, title: '特性三', content: '支持自定义选择菜单和扩展菜单选项。' },
    { id: 4, title: '特性四', content: '通过控制器可关闭菜单和清除选中状态。' },
    { id: 5, title: '特性五', content: '支持统一配置手柄颜色和底板颜色。' },
    { id: 6, title: '特性六', content: '仅 Text 组件文本参与跨节点选中。' }
  ];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '列表项跨节点选中', subtitle: 'List 内嵌套 SelectionContainer' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方列表每项包含标题和内容 Text，可跨项连续选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 8 }) {
              ForEach(this.items, (item: ListItem) => {
                Row({ space: 12 }) {
                  Text(item.title)
                    .fontSize(14)
                    .fontWeight(FontWeight.Medium)
                    .fontColor('#007DFF')
                    .width(60)
                  Text(item.content)
                    .fontSize(15)
                    .lineHeight(22)
                    .layoutWeight(1)
                }
                .width('100%')
                .padding(10)
                .backgroundColor($r('sys.color.background_secondary'))
                .borderRadius(8)
              }, (item: ListItem) => `${item.id}`)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .caretColor('#007DFF')
          .selectedBackgroundColor('#33007DFF')
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(12)
          .width('100%')

          Column({ space: 6 }) {
            Text('选中分段').fontSize(14).fontWeight(FontWeight.Medium)
            if (this.selectedParts.length === 0) {
              Text('（暂无选中）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            } else {
              ForEach(this.selectedParts, (part: string, index: number) => {
                Text(`[${index + 1}] ${part}`).fontSize(13)
                  .fontColor($r('sys.color.font_secondary')).width('100%')
              }, (part: string, index: number) => `${index}-${part}`)
            }
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.copyResult.length === 0 ? '复制结果：无' : `复制结果：${this.copyResult}`)
              .fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
