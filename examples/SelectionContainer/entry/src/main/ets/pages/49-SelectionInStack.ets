import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例49：Stack 叠放布局内的跨节点选中。
// 背景水印 Text 与前景正文 Text 层叠，两者均可参与跨节点选中。
@Entry
@Component
struct SelectionInStackPage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: 'Stack 叠放选中', subtitle: '水印与前景层叠' })

      Scroll() {
        Column({ space: 12 }) {
          Text('背景低透明度水印与前景正文叠放，两层文本均参与跨节点选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Stack({ alignContent: Alignment.TopStart }) {
              Text('背景水印')
                .fontSize(40)
                .fontWeight(FontWeight.Bold)
                .opacity(0.12)
                .margin({ top: 8, left: 8 })
              Column({ space: 10 }) {
                Text('前景标题文本').fontSize(18).fontWeight(FontWeight.Medium)
                Text('前景正文文本一，位于水印上方层级。').fontSize(16).lineHeight(24)
                Text('前景正文文本二，可与水印及彼此之间跨节点选中。').fontSize(16).lineHeight(24)
              }.width('100%').alignItems(HorizontalAlign.Start)
            }.width('100%').height(150)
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
