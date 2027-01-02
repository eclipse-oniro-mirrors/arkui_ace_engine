import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例50：订单信息场景的跨节点选中。
// 标签 Text 与值 Text 分属不同节点，跨节点选中后拼接为完整信息。
@Entry
@Component
struct OrderNumberPage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '订单信息选中', subtitle: '标签与值跨节点选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方订单详情每行由标签 Text 与值 Text 组成，跨节点选中后拼接完整信息')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Row({ space: 8 }) {
                Text('订单编号').fontSize(14).fontColor($r('sys.color.font_secondary')).width(72)
                Text('SO-2026-0102-000317').fontSize(14).fontWeight(FontWeight.Medium).layoutWeight(1)
              }.width('100%')
              Row({ space: 8 }) {
                Text('下单时间').fontSize(14).fontColor($r('sys.color.font_secondary')).width(72)
                Text('2026-01-02 09:41:53').fontSize(14).layoutWeight(1)
              }.width('100%')
              Row({ space: 8 }) {
                Text('订单金额').fontSize(14).fontColor($r('sys.color.font_secondary')).width(72)
                Text('¥ 486.50').fontSize(14).fontWeight(FontWeight.Medium).layoutWeight(1)
              }.width('100%')
              Row({ space: 8 }) {
                Text('订单状态').fontSize(14).fontColor($r('sys.color.font_secondary')).width(72)
                Text('运输中').fontSize(14).fontColor('#007DFF').layoutWeight(1)
              }.width('100%')
              Row({ space: 8 }) {
                Text('承运信息').fontSize(14).fontColor($r('sys.color.font_secondary')).width(72)
                Text('顺达快运 SF-7720881').fontSize(14).layoutWeight(1)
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
