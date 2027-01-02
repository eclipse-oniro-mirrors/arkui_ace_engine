import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例63：引用块排版的跨节点选中。
// 多个引用块（竖线 + 引文 + 出处）之间可跨块连续选中。
@Entry
@Component
struct SelectionQuoteBlockPage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '引用块排版选中', subtitle: '多引用块跨节点选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方多个引用块可跨块连续选中，竖线为装饰元素不参与拼接')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Row({ space: 10 }) {
                Divider().vertical(true).height('100%').width(2)
                Column({ space: 4 }) {
                  Text('选中文本按照 Text 组件的视觉顺序进行拼接，拼接方式可配置。')
                    .fontSize(15).lineHeight(22)
                  Text('—— 官方文档').fontSize(12).fontColor($r('sys.color.font_secondary'))
                }.layoutWeight(1).alignItems(HorizontalAlign.Start)
              }.width('100%')

              Row({ space: 10 }) {
                Divider().vertical(true).height('100%').width(2)
                Column({ space: 4 }) {
                  Text('onWillCopy 返回 false 可以阻止本次复制，适用于内容保护场景。')
                    .fontSize(15).lineHeight(22)
                  Text('—— 开发者社区').fontSize(12).fontColor($r('sys.color.font_secondary'))
                }.layoutWeight(1).alignItems(HorizontalAlign.Start)
              }.width('100%')

              Row({ space: 10 }) {
                Divider().vertical(true).height('100%').width(2)
                Column({ space: 4 }) {
                  Text('控制器提供 closeSelectionMenu 与 clearTextSelection 两个能力。')
                    .fontSize(15).lineHeight(22)
                  Text('—— 技术博客').fontSize(12).fontColor($r('sys.color.font_secondary'))
                }.layoutWeight(1).alignItems(HorizontalAlign.Start)
              }.width('100%')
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
