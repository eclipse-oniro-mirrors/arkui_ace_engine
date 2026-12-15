import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例23：横向排列跨节点选中。
// 多个 Text 横向排列在 Row 中，验证水平方向跨节点选中。
@Entry
@Component
struct SelectionInRowPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '横向排列跨节点选中', subtitle: 'Row 内多 Text 水平选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方多段 Text 横向排列，可跨列连续选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Row({ space: 12 }) {
                Text('左栏文本').fontSize(16).layoutWeight(1)
                Text('中栏文本').fontSize(16).layoutWeight(1)
                Text('右栏文本').fontSize(16).layoutWeight(1)
              }.width('100%')
              Row({ space: 12 }) {
                Text('第二行左').fontSize(16).layoutWeight(1)
                Text('第二行中').fontSize(16).layoutWeight(1)
                Text('第二行右').fontSize(16).layoutWeight(1)
              }.width('100%')
              Text('底部全宽文本：可与上方横向排列的文本一起跨节点选中。').fontSize(16)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.DIRECT)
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
