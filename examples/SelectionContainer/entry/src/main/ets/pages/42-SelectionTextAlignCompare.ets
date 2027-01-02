import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例42：TextAlign 对齐方式对比。
// 左/中/右对齐的文本均可参与跨节点选中，对齐方式不影响拼接顺序。
@Entry
@Component
struct TextAlignComparePage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '对齐方式对比', subtitle: 'TextAlign 左/中/右' })

      Scroll() {
        Column({ space: 12 }) {
          Text('三个容器分别设置左对齐、居中对齐与右对齐，均可跨节点选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Column({ space: 6 }) {
            Text('左对齐（TextAlign.Start）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('左对齐文本一：按视觉顺序拼接').fontSize(15).width('100%').textAlign(TextAlign.Start)
                Text('左对齐文本二：两侧对齐方式一致').fontSize(15).width('100%').textAlign(TextAlign.Start)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .onCopy((value: string) => {
              this.copyResult = `左对齐容器：${value}`;
            })
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('居中对齐（TextAlign.Center）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('居中对齐文本一：居中排版').fontSize(15).width('100%').textAlign(TextAlign.Center)
                Text('居中对齐文本二：选中不受影响').fontSize(15).width('100%').textAlign(TextAlign.Center)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .onCopy((value: string) => {
              this.copyResult = `居中容器：${value}`;
            })
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('右对齐（TextAlign.End）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('右对齐文本一：靠右排版').fontSize(15).width('100%').textAlign(TextAlign.End)
                Text('右对齐文本二：拼接顺序不变').fontSize(15).width('100%').textAlign(TextAlign.End)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .onCopy((value: string) => {
              this.copyResult = `右对齐容器：${value}`;
            })
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Text(this.copyResult.length === 0 ? '复制结果：无' : this.copyResult)
            .fontSize(13).fontColor($r('sys.color.font_primary'))
            .width('100%').padding(12)
            .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
