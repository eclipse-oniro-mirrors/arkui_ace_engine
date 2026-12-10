import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例1：跨节点选中文本并复制。
// 展示 copyOption、textJoinStyle、onTextSelectionChange、onWillCopy、onCopy。
@Entry
@Component
struct CrossNodeSelectionPage {
  @State selectedParts: string[] = [];
  @State copiedText: string = '尚未复制';
  @State allowCopy: boolean = true;

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '跨节点选中并复制', subtitle: 'copyOption / textJoinStyle / onCopy' })

      Scroll() {
        Column({ space: 12 }) {
          Text('长按下方区域，跨多个 Text 组件拖动选择，点击菜单“复制”')
            .fontSize(14)
            .fontColor($r('sys.color.font_secondary'))

          Row({ space: 8 }) {
            Text('复制校验:')
              .fontSize(13)
              .fontColor($r('sys.color.font_secondary'))
            Toggle({ type: ToggleType.Switch, isOn: this.allowCopy })
              .onChange((on: boolean) => {
                this.allowCopy = on;
              })
          }

          SelectionContainer() {
            Column({ space: 10 }) {
              ForEach(SAMPLE_PARAGRAPHS.slice(0, 3), (paragraph: string) => {
                Text(paragraph)
                  .fontSize(18)
                  .lineHeight(26)
                  .copyOption(CopyOptions.InApp)
              }, (paragraph: string) => paragraph)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .caretColor(Color.Red)
          .selectedBackgroundColor('#33007DFF')
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onWillCopy((value: string) => {
            return this.allowCopy;
          })
          .onCopy((value: string) => {
            this.copiedText = `已复制：\n${value}`;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(12)
          .width('100%')

          this.statusPanel()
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

  @Builder
  statusPanel() {
    Column({ space: 6 }) {
      Text('选中分段')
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
      Text(this.copiedText)
        .fontSize(13)
        .fontColor($r('sys.color.font_primary'))
        .width('100%')
    }
    .width('100%')
    .padding(12)
    .backgroundColor($r('sys.color.background_secondary'))
    .borderRadius(10)
  }
}
