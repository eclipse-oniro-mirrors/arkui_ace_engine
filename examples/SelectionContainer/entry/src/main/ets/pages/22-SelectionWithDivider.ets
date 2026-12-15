import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例22：含分隔线的跨节点选中。
// Text 之间插入 Divider，验证分隔线不影响跨节点选中。
@Entry
@Component
struct SelectionWithDividerPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '含分隔线的跨节点选中', subtitle: 'Divider 不影响选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方 Text 间插入 Divider，选中可跨越分隔线')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 8 }) {
              Text('段落一：分隔线上方文本，参与跨节点选中。').fontSize(16)
              Divider().color($r('sys.color.comp_divider')).margin({ top: 4, bottom: 4 })
              Text('段落二：分隔线下方文本，与段落一可跨分隔线选中。').fontSize(16)
              Divider().color($r('sys.color.comp_divider')).margin({ top: 4, bottom: 4 })
              Text('段落三：第三个段落，验证多段含分隔线场景。').fontSize(16)
              Divider().color($r('sys.color.comp_divider')).margin({ top: 4, bottom: 4 })
              Text('段落四：最后一个段落，与前三段可连续选中。').fontSize(16)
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
