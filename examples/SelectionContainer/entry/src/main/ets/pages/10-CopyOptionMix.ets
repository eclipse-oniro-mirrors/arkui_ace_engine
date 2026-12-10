import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例10：CopyOptions.None / InApp 混排。
// 根据文档：选区跨越不可复制 Text 时，菜单仅基于实际选中的可复制文本进行处理；
// 不可复制 Text 不参与复制拼接结果。
@Entry
@Component
struct CopyOptionMixPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';
  @State log: string = '第二段为不可复制（CopyOptions.None），选中跨越时它不会进入复制结果';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '可复制与不可复制混排', subtitle: 'CopyOptions.None 不参与复制' })

      Scroll() {
        Column({ space: 12 }) {
          Text(this.log)
            .fontSize(13)
            .fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              // 可复制段落
              Text('【可复制】第一段：这段文本设置 copyOption 为 InApp，参与跨节点选中与复制。')
                .fontSize(17)
                .lineHeight(24)
                .copyOption(CopyOptions.InApp)

              // 不可复制段落：CopyOptions.None
              Text('【不可复制】第二段：这段文本设置 copyOption 为 None，跨越选中时不进入复制结果。')
                .fontSize(17)
                .lineHeight(24)
                .fontColor($r('sys.color.font_tertiary'))
                .copyOption(CopyOptions.None)

              // 可复制段落
              Text('【可复制】第三段：这段文本未单独设置 copyOption，沿用容器的 InApp 配置。')
                .fontSize(17)
                .lineHeight(24)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .caretColor('#007DFF')
          .selectedBackgroundColor('#33007DFF')
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(12)
          .width('100%')

          Column({ space: 6 }) {
            Text('选中分段（仅包含有选中的可复制 Text）')
              .fontSize(14)
              .fontWeight(FontWeight.Medium)
            if (this.selectedParts.length === 0) {
              Text('（暂无选中）')
                .fontSize(13)
                .fontColor($r('sys.color.font_secondary'))
            } else {
              ForEach(this.selectedParts, (part: string, index: number) => {
                Text(`[${index + 1}] ${part}`)
                  .fontSize(13)
                  .fontColor($r('sys.color.font_secondary'))
                  .width('100%')
              }, (part: string, index: number) => `${index}-${part}`)
            }
            Divider().margin({ top: 4, bottom: 4 })
            Text('复制结果（不含不可复制段落）')
              .fontSize(14)
              .fontWeight(FontWeight.Medium)
            Text(this.copyResult.length === 0 ? '（尚未复制）' : this.copyResult)
              .fontSize(13)
              .fontColor($r('sys.color.font_primary'))
              .width('100%')
          }
          .width('100%')
          .padding(12)
          .backgroundColor($r('sys.color.background_secondary'))
          .borderRadius(10)
        }
        .width('100%')
        .padding(12)
      }
      .layoutWeight(1)
    }
    .width('100%')
    .height('100%')
    .backgroundColor($r('sys.color.background_primary'))
  }
}
