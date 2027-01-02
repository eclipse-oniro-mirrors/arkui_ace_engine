import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例46：fontFamily 字体族对比。
// 不同字体族的文本混排，字体族差异不影响选中与拼接内容。
@Entry
@Component
struct FontFamilyComparePage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '字体族对比', subtitle: '不同 fontFamily 混排' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方三段文本分别使用默认字体与 HarmonyOS Sans 系列，均可参与跨节点选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('默认字体段落：未显式设置 fontFamily。').fontSize(16).width('100%')
              Text('HarmonyOS Sans 段落：显式指定字体族名称。')
                .fontSize(16).fontFamily('HarmonyOS Sans').width('100%')
              Text('HarmonyOS Sans Condensed 段落：窄体字形展示。')
                .fontSize(16).fontFamily('HarmonyOS Sans Condensed').width('100%')
              Text('说明：字体族仅影响展示字形，拼接内容为原始文本。')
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
