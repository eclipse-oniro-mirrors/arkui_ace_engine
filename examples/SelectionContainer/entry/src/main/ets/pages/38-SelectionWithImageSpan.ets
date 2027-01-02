import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例38：Text 内 ImageSpan 与 TextSpan 混排。
// 内联图片不参与复制拼接，两侧 TextSpan 文本参与跨节点选中。
@Entry
@Component
struct SelectionWithImageSpanPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: 'ImageSpan 混排选中', subtitle: '内联图片不参与拼接' })

      Scroll() {
        Column({ space: 12 }) {
          Text('ImageSpan 内联在 Text 中，两侧 TextSpan 文本参与选中，图片本身不出现在复制结果')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text() {
                TextSpan('公告图标：').fontSize(16)
                ImageSpan($r('app.media.startIcon'))
                  .width(18).height(18)
                  .verticalAlign(ImageSpanAlignment.CENTER)
                TextSpan('重要通知，本周五上午例行维护，请提前保存工作内容。').fontSize(16)
              }.lineHeight(24).width('100%')
              Text('上方为单条公告内容，可与下方公告连续选中').fontSize(16).lineHeight(24)
              Text() {
                TextSpan('第二条公告：').fontSize(16)
                ImageSpan($r('app.media.startIcon'))
                  .width(18).height(18)
                  .verticalAlign(ImageSpanAlignment.CENTER)
                TextSpan('新版本将于下周推送，请留意更新提示。').fontSize(16)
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
