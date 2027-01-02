import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例58：进度组件与文本混排。
// Progress 为非 Text 组件，不参与跨节点选中与复制拼接。
@Entry
@Component
struct ProgressTextPage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '进度混排选中', subtitle: 'Progress 不参与拼接' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方进度条与文本混排，进度条不参与跨节点选中与复制拼接')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('项目进度：选择容器覆盖场景验证').fontSize(16)
              Progress({ value: 72, total: 100, type: ProgressType.Linear }).width('100%')
              Text('当前完成度 72%，剩余场景包括多栏布局与脚注排版。').fontSize(15).lineHeight(22)
              Progress({ value: 36, total: 100, type: ProgressType.Linear }).width('100%')
              Text('第二阶段完成度 36%，进度条不出现在复制结果中。').fontSize(15).lineHeight(22)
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
