import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例45：字体样式对比。
// 斜体、字重与装饰线（下划线/删除线）文本均可参与跨节点选中。
@Entry
@Component
struct FontStyleComparePage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '字体样式对比', subtitle: '斜体/字重/装饰线' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方五段文本使用不同字体样式，样式差异不影响选中与拼接')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('正常样式文本：默认字体样式。').fontSize(16).width('100%')
              Text('斜体样式文本：fontStyle 设置为 Italic。')
                .fontSize(16).fontStyle(FontStyle.Italic).width('100%')
              Text('加粗样式文本：fontWeight 设置为 Bold。')
                .fontSize(16).fontWeight(FontWeight.Bold).width('100%')
              Text('下划线装饰文本：decoration 设置为 Underline。')
                .fontSize(16).decoration({ type: TextDecorationType.Underline }).width('100%')
              Text('删除线装饰文本：decoration 设置为 LineThrough。')
                .fontSize(16).decoration({ type: TextDecorationType.LineThrough }).width('100%')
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
