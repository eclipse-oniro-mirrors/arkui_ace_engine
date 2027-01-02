import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例37：Text 内多个 TextSpan 混排，Span 中的文本同样参与跨节点选中与拼接。
@Entry
@Component
struct TextSpanMixPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: 'TextSpan 混排选中', subtitle: 'Span 文本参与跨节点拼接' })

      Scroll() {
        Column({ space: 12 }) {
          Text('同一 Text 内混排多个 TextSpan，并与独立 Text 连续选中，验证 Span 参与拼接')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text() {
                TextSpan('加粗段落开头').fontWeight(FontWeight.Bold).fontSize(18)
                TextSpan('，中部为普通样式文本').fontSize(18)
                TextSpan('，结尾使用红色强调').fontColor('#E84026').fontSize(18)
              }.lineHeight(26).width('100%')
              Text('独立 Text 段落，可与上方 Span 所在 Text 跨节点连续选中').fontSize(16).lineHeight(24)
              Text() {
                TextSpan('第二组前缀：').fontSize(16)
                TextSpan('斜体内容部分').fontStyle(FontStyle.Italic).fontSize(17)
                TextSpan('，第二组结束').fontSize(16)
              }.lineHeight(24).width('100%')
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onCopy((value: string) => {
            this.copyResult = value;
          })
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
