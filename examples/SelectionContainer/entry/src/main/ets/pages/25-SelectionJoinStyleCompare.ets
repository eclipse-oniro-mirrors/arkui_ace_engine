import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例25：拼接方式对比。
// 左右两个 SelectionContainer 分别用 NEWLINE 和 DIRECT，对比复制结果。
@Entry
@Component
struct JoinStyleComparePage {
  @State newlineCopy: string = '';
  @State directCopy: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '拼接方式对比', subtitle: 'NEWLINE vs DIRECT' })

      Scroll() {
        Column({ space: 12 }) {
          Text('分别选中两个容器文本并复制，对比拼接结果差异')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Column({ space: 6 }) {
            Text('换行拼接（NEWLINE）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('段落A1').fontSize(16)
                Text('段落A2').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
            .onCopy((value: string) => { this.newlineCopy = value; })
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('直接拼接（DIRECT）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('段落B1').fontSize(16)
                Text('段落B2').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .textJoinStyle(SelectionContainerTextJoinStyle.DIRECT)
            .onCopy((value: string) => { this.directCopy = value; })
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text(`换行拼接结果：${this.newlineCopy.length === 0 ? '无' : this.newlineCopy}`)
              .fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
            Text(`直接拼接结果：${this.directCopy.length === 0 ? '无' : this.directCopy}`)
              .fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
