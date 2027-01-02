import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例59：双栏排版场景的跨节点选中。
// 左右双栏并排，跨栏选中时按视觉顺序先拼接左栏再拼接右栏。
@Entry
@Component
struct TwoColumnPage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '双栏排版选中', subtitle: '左右栏视觉顺序' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方左右双栏排版，跨栏选中时先拼接左栏文本，再拼接右栏文本')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Row({ space: 12 }) {
              Column({ space: 8 }) {
                Text('左栏第一段：双栏排版常见于杂志与论文。').fontSize(14).lineHeight(21)
                Text('左栏第二段：左栏文本在视觉顺序中靠前。').fontSize(14).lineHeight(21)
                Text('左栏第三段：先于右栏参与拼接。').fontSize(14).lineHeight(21)
              }.layoutWeight(1).alignItems(HorizontalAlign.Start)

              Column({ space: 8 }) {
                Text('右栏第一段：右栏文本在视觉顺序中靠后。').fontSize(14).lineHeight(21)
                Text('右栏第二段：跨栏选中时后拼接。').fontSize(14).lineHeight(21)
                Text('右栏第三段：与左栏共同参与选中。').fontSize(14).lineHeight(21)
              }.layoutWeight(1).alignItems(HorizontalAlign.Start)
            }.width('100%').alignItems(VerticalAlign.Top)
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
