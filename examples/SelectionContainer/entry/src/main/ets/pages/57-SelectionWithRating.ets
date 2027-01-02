import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例57：评分组件与文本混排。
// Rating 为非 Text 组件，不参与跨节点选中与复制拼接。
@Entry
@Component
struct SelectionWithRatingPage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '评分混排选中', subtitle: 'Rating 不参与拼接' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方两组 Rating 与 Text 混排，评分组件不参与跨节点选中与复制拼接')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('用户评价标题：整体体验值得推荐').fontSize(16)
              Rating({ rating: 4, stars: 5 })
              Text('评分组件为非 Text 组件，选中时不出现在复制结果中。').fontSize(15).lineHeight(22)
              Rating({ rating: 2, stars: 5 })
              Text('上方第二组评分同样不参与拼接，两侧文本仍可连续选中。').fontSize(15).lineHeight(22)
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
