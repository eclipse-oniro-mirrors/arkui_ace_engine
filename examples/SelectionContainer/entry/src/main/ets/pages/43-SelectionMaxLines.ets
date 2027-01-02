import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例43：maxLines 截断文本的跨节点选中。
// 展示被截断的文本参与选中时以完整内容参与复制拼接。
@Entry
@Component
struct SelectionMaxLinesPage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '截断文本选中', subtitle: 'maxLines 截断与完整拼接' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方两段文本设置 maxLines 截断展示，选中复制时以完整文本参与拼接')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('单行截断：这一段文本设置了 maxLines(1) 与 Ellipsis，超出部分在界面上显示为省略号，但内容仍完整保留，参与跨节点拼接。')
                .fontSize(15).maxLines(1).textOverflow({ overflow: TextOverflow.Ellipsis }).width('100%')
              Text('两行截断：这一段文本设置了 maxLines(2) 与 Ellipsis，内容较长时仅展示前两行，其余以省略号结尾，复制时同样以完整文本参与拼接。')
                .fontSize(15).maxLines(2).textOverflow({ overflow: TextOverflow.Ellipsis }).width('100%')
              Text('不截断：这一段文本未设置 maxLines，完整展示全部内容，可与上方两段连续选中。')
                .fontSize(15).lineHeight(22).width('100%')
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
