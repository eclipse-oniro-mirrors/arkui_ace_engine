import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例18：样式化文本跨节点选中。
// 不同字体大小、粗细、颜色的 Text 混排，验证选中样式统一生效。
@Entry
@Component
struct StyledTextSelectionPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '样式化文本跨节点选中', subtitle: '不同字号/粗细/颜色混排' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方各段 Text 样式不同，选中的手柄和底板颜色统一由 SelectionContainer 配置')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('大标题文本（24px Bold）')
                .fontSize(24).fontWeight(FontWeight.Bold).fontColor('#333333')
              Text('副标题文本（16px Medium 斜体）')
                .fontSize(16).fontWeight(FontWeight.Medium).fontStyle(FontStyle.Italic).fontColor('#666666')
              Text('正文文本（14px Regular），这是最常见的段落字体大小和样式。')
                .fontSize(14).fontColor('#333333')
              Text('强调文本（18px Bold 红色），用于突出关键信息。')
                .fontSize(18).fontWeight(FontWeight.Bold).fontColor('#E84026')
              Text('引用文本（14px 次要色），通常用于展示辅助说明或引用内容。')
                .fontSize(14).fontColor($r('sys.color.font_secondary'))
              Text('标注文本（12px 小号），用于脚注或版权声明等。')
                .fontSize(12).fontColor('#999999')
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
