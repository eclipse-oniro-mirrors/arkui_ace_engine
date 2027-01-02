import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例60：脚注排版场景的跨节点选中。
// 正文中的上标注记与底部小字号脚注均参与跨节点选中与拼接。
@Entry
@Component
struct FootnotePage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '脚注排版选中', subtitle: '小字号脚注拼接' })

      Scroll() {
        Column({ space: 12 }) {
          Text('正文标注 [1][2] 与底部脚注均为 Text 内容，可跨区域连续选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text() {
                TextSpan('跨节点选中按视觉顺序进行拼接').fontSize(16)
                TextSpan('[1]').fontSize(10)
              }.lineHeight(24).width('100%')
              Text() {
                TextSpan('脚注以小字号呈现，验证不同字号文本的拼接表现').fontSize(16)
                TextSpan('[2]').fontSize(10)
              }.lineHeight(24).width('100%')
              Divider().margin({ top: 4, bottom: 4 })
              Text('注[1]：视觉顺序指用户在屏幕上看到的文本排列顺序。')
                .fontSize(12).lineHeight(18).fontColor($r('sys.color.font_secondary')).width('100%')
              Text('注[2]：小字号脚注文本同样参与跨节点选中与拼接。')
                .fontSize(12).lineHeight(18).fontColor($r('sys.color.font_secondary')).width('100%')
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text('复制结果').fontSize(14).fontWeight(FontWeight.Medium)
            Text(this.copyResult.length === 0 ? '（暂无复制）' : this.copyResult)
              .fontSize(13).fontColor($r('sys.color.font_secondary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
