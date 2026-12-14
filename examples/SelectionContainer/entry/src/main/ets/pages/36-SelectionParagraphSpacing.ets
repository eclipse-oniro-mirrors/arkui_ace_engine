import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例36：段落间距与跨节点选中。
// 不同 lineHeight/margin 的 Text 段落，验证间距不影响选中能力。
@Entry
@Component
struct ParagraphSpacingPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '段落间距与跨节点选中', subtitle: '不同 lineHeight/margin' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方各段落间距不同，选中文本可跨段落连续选择')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 16 }) {
              Text('紧凑段落（lineHeight 18）：这段文本行高较小，文字排列紧凑。')
                .fontSize(14).lineHeight(18)
              Text('标准段落（lineHeight 24）：这段文本行高适中，是最常见的排版方式。')
                .fontSize(16).lineHeight(24)
              Text('宽松段落（lineHeight 32）：这段文本行高较大，适合需要轻松阅读体验的场景。')
                .fontSize(16).lineHeight(32)
              Text('大字段落（fontSize 20，lineHeight 30）：这段文本字号较大行高也较高。')
                .fontSize(20).lineHeight(30)
              Text('小字段落（fontSize 12，lineHeight 16）：这段文本字号较小行高也较低。')
                .fontSize(12).lineHeight(16)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .caretColor('#007DFF')
          .selectedBackgroundColor('#33007DFF')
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
