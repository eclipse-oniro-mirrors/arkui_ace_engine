import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例56：DIRECT 拼接结果的手动重组。
// 系统按 DIRECT 策略拼接分段，业务侧可基于分段数组自行重组展示。
@Entry
@Component
struct DirectJoinRebuildPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: 'DIRECT 拼接重组', subtitle: '分段手动重组展示' })

      Scroll() {
        Column({ space: 12 }) {
          Text('textJoinStyle 为 DIRECT，系统拼接不加分隔；下方同时展示业务侧自定义分隔符的重组结果')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('重组示例段落一：分段之间使用自定义分隔符重新组合。').fontSize(16).lineHeight(24)
              Text('重组示例段落二：逗号、竖线等分隔符由业务决定。').fontSize(16).lineHeight(24)
              Text('重组示例段落三：系统拼接结果与此对照展示。').fontSize(16).lineHeight(24)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.DIRECT)
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text(`分段数量：${this.selectedParts.length}`).fontSize(14).fontWeight(FontWeight.Medium)
            Text(this.selectedParts.length === 0 ? '逗号重组：无' : `逗号重组：${this.selectedParts.join('，')}`)
              .fontSize(13).fontColor($r('sys.color.font_secondary')).width('100%')
            Text(this.selectedParts.length === 0 ? '竖线重组：无' : `竖线重组：${this.selectedParts.join(' | ')}`)
              .fontSize(13).fontColor($r('sys.color.font_secondary')).width('100%')
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.copyResult.length === 0 ? '系统拼接结果：无' : `系统拼接结果：${this.copyResult}`)
              .fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
