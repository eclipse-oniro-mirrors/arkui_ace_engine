import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例44：letterSpacing 字符间距对比。
// 不同字符间距的文本混排，间距影响视觉展示但不影响拼接内容。
@Entry
@Component
struct LetterSpacingPage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '字符间距对比', subtitle: 'letterSpacing 影响展示' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方三段文本分别设置不同字符间距，均可参与跨节点选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('常规间距段落：字符间距为默认值 0。')
                .fontSize(16).letterSpacing(0).width('100%')
              Text('中等间距段落：字符间距设置为 2。')
                .fontSize(16).letterSpacing(2).width('100%')
              Text('较宽间距段落：字符间距设置为 5，视觉上更松散。')
                .fontSize(16).letterSpacing(5).width('100%')
              Text('说明：间距仅影响展示效果，拼接内容不含间距。')
                .fontSize(14).lineHeight(20).fontColor($r('sys.color.font_secondary')).width('100%')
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
