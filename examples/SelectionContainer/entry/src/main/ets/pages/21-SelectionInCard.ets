import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例21：卡片内跨节点选中。
// 多张卡片排列在 Column 中，每张卡片内的文本可跨卡片连续选中。
@Entry
@Component
struct SelectionInCardPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '卡片内跨节点选中', subtitle: '多卡片文本连续选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方多张卡片排列，跨卡片选中文本')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Column({ space: 4 }) {
                Text('卡片标题一').fontSize(16).fontWeight(FontWeight.Medium)
                Text('卡片内容：这是第一张卡片的正文，可与其他卡片文本一起选中。').fontSize(14)
              }.width('100%').padding(12).backgroundColor('#FFFFFF').borderRadius(10)

              Column({ space: 4 }) {
                Text('卡片标题二').fontSize(16).fontWeight(FontWeight.Medium)
                Text('卡片内容：第二张卡片的正文，选中可跨越卡片边界。').fontSize(14)
              }.width('100%').padding(12).backgroundColor('#FFFFFF').borderRadius(10)

              Column({ space: 4 }) {
                Text('卡片标题三').fontSize(16).fontWeight(FontWeight.Medium)
                Text('卡片内容：第三张卡片的正文，验证多卡片场景的选中能力。').fontSize(14)
              }.width('100%').padding(12).backgroundColor('#FFFFFF').borderRadius(10)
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
