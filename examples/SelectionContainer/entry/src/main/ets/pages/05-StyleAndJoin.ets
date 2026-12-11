import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例5：对比 caretColor、selectedBackgroundColor 与 textJoinStyle 的不同效果。
@Entry
@Component
struct StyleAndJoinPage {
  @State useNewline: boolean = true;
  @State selectedText: string = '';
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '颜色样式与拼接策略', subtitle: 'caretColor / selectedBackgroundColor / textJoinStyle' })

      Scroll() {
        Column({ space: 12 }) {
          Text('切换拼接方式后，复制结果会在 NEWLINE 时插入换行，DIRECT 时直接拼接')
            .fontSize(14)
            .fontColor($r('sys.color.font_secondary'))

          Row({ space: 12 }) {
            Button(this.useNewline ? '当前：换行拼接 (\\n)' : '当前：直接拼接')
              .fontSize(13)
              .onClick(() => {
                this.useNewline = !this.useNewline;
              })
          }
          .width('100%')
          .justifyContent(FlexAlign.Center)

          SelectionContainer() {
            Column({ space: 10 }) {
              Text(SAMPLE_PARAGRAPHS[1]).fontSize(18).lineHeight(26)
              Text(SAMPLE_PARAGRAPHS[2]).fontSize(18).lineHeight(26)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(this.useNewline ?
            SelectionContainerTextJoinStyle.NEWLINE : SelectionContainerTextJoinStyle.DIRECT)
          .caretColor('#E84026')
          .selectedBackgroundColor('#33E84026')
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedText = value.join(this.useNewline ? ' \\n ' : '');
            console.info(`${SAMPLE_TAG} onTextSelectionChange: ${JSON.stringify(value)}`);
          })
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(12)
          .width('100%')

          Column({ space: 6 }) {
            Text('选中内容（按当前拼接方式展示）')
              .fontSize(14)
              .fontWeight(FontWeight.Medium)
            Text(this.selectedText.length === 0 ? '（暂无选中）' : this.selectedText)
              .fontSize(13)
              .fontColor($r('sys.color.font_secondary'))
              .width('100%')
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.copyResult.length === 0 ? '复制结果：无' : `复制结果：${this.copyResult}`)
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
