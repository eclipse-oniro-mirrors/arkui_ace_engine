import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例28：嵌套滚动容器中的跨节点选中。
// SelectionContainer 内嵌套 Scroll，验证滚动区域内文本参与跨节点选中。
@Entry
@Component
struct NestedScrollPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '嵌套滚动容器选中', subtitle: 'Scroll 内 Text 跨节点选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方 SelectionContainer 含标题和可滚动正文区，跨区域选中文本')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('文章标题：嵌套滚动容器跨节点选中示例').fontSize(20).fontWeight(FontWeight.Bold)
              Text('作者：示例').fontSize(13).fontColor($r('sys.color.font_secondary'))

              Scroll() {
                Column({ space: 8 }) {
                  Text('正文第一段：这段文本在可滚动区域内，但仍参与跨节点选中。').fontSize(15)
                  Text('正文第二段：选中可跨越 Scroll 边界与外部 Text 连续选择。').fontSize(15)
                  Text('正文第三段：验证嵌套滚动场景下的选中能力。').fontSize(15)
                  Text('正文第四段：多段落场景确保选中拼接顺序正确。').fontSize(15)
                  Text('正文第五段：最后一个段落，与前几段可连续选中。').fontSize(15)
                }.width('100%')
              }
              .width('100%').height(120)
              .backgroundColor($r('sys.color.background_tertiary'))
              .borderRadius(8).padding(8)

              Text('底部说明：这段文本在 Scroll 之外，可与其上方滚动区域内文本一起选中。').fontSize(15)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .onTextSelectionChange((value: Array<string>) => { this.selectedParts = value; })
          .onCopy((value: string) => { this.copyResult = value; })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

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
