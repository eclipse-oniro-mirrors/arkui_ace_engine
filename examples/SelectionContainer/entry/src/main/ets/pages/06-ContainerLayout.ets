import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle,
  SelectionContainerController
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例6：SelectionContainer 默认走 Stack 布局，如需其他布局应在其内部放置容器组件。
// 本页演示在 Column、Row、Scroll 等不同容器中混排多个 Text 后仍可跨节点选中。
@Entry
@Component
struct ContainerLayoutPage {
  private controller: SelectionContainerController = new SelectionContainerController();
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '嵌套容器布局', subtitle: '内含 Column / Row / Scroll 的跨节点选择' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方 SelectionContainer 内嵌 Column + Row + Scroll，跨这些容器选中文本')
            .fontSize(14)
            .fontColor($r('sys.color.font_secondary'))

          SelectionContainer({ controller: this.controller }) {
            Column({ space: 10 }) {
              // 标题行：单 Text
              Text(SAMPLE_PARAGRAPHS[0])
                .fontSize(18)
                .fontWeight(FontWeight.Medium)
                .lineHeight(26)

              // 横向排列的说明行：两个 Text 并排
              Row({ space: 16 }) {
                Text('左侧文本：跨节点选择会跨越 Row 与 Column 边界。')
                  .fontSize(16)
                  .lineHeight(22)
                  .layoutWeight(1)
                Text('右侧文本：依然参与整体拼接。')
                  .fontSize(16)
                  .lineHeight(22)
                  .layoutWeight(1)
              }
              .width('100%')

              // 可滚动长段落：注意子 Text 仍参与跨节点选择
              Scroll() {
                Column({ space: 8 }) {
                  Text(SAMPLE_PARAGRAPHS[2])
                    .fontSize(16)
                    .lineHeight(22)
                  Text(SAMPLE_PARAGRAPHS[3])
                    .fontSize(16)
                    .lineHeight(22)
                }
                .width('100%')
              }
              .width('100%')
              .height(120)
              .backgroundColor($r('sys.color.background_tertiary'))
              .borderRadius(8)
              .padding(8)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .caretColor('#007DFF')
          .selectedBackgroundColor('#33007DFF')
          .enableHapticFeedback(false)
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

          Row({ space: 12 }) {
            Button('清除选中')
              .onClick(() => {
                this.controller.clearTextSelection();
                this.selectedParts = [];
              })
          }
          .width('100%')
          .justifyContent(FlexAlign.Center)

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
