import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例13：仅 Text 组件中的文本内容参与跨节点选中与拼接。
// SelectionContainer 内混排 Text 与 Image，Image 不参与选中。
@Entry
@Component
struct TextOnlyPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '仅Text参与选中', subtitle: 'Image等非Text组件不参与' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方混排 Text 与 Image，选中时仅 Text 文本参与跨节点拼接')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text(SAMPLE_PARAGRAPHS[0]).fontSize(18).lineHeight(26)
              Image($r('app.media.startIcon')).width(48).height(48)
              Text(SAMPLE_PARAGRAPHS[1]).fontSize(18).lineHeight(26)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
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
