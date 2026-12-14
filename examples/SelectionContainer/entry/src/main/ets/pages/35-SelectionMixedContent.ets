import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例35：混合内容跨节点选中。
// Text、Image、Divider 混合排列，验证只有 Text 参与选中。
@Entry
@Component
struct MixedContentPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '混合内容跨节点选中', subtitle: 'Text/Image/Divider 混排' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方混合排列 Text、Image、Divider，仅 Text 参与选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('文本段落一：可参与选中。').fontSize(16)
              Image($r('app.media.startIcon')).width(40).height(40)
              Divider().color($r('sys.color.comp_divider'))
              Text('文本段落二：图片和分隔线不参与选中。').fontSize(16)
              Row({ space: 8 }) {
                Image($r('app.media.startIcon')).width(24).height(24)
                Text('文本段落三：Row 内的 Text 仍可参与选中。').fontSize(16).layoutWeight(1)
              }.width('100%')
              Divider().color($r('sys.color.comp_divider'))
              Text('文本段落四：跨混合内容连续选中。').fontSize(16)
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
