import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerController,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例4：通过 SelectionContainerController 主动关闭选择菜单与清除选中文本。
@Entry
@Component
struct ControllerPage {
  private controller: SelectionContainerController = new SelectionContainerController();
  @State selectedParts: string[] = [];
  @State log: string = '操作日志将显示在此处';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '控制器关闭菜单与清除选中', subtitle: 'SelectionContainerController' })

      Scroll() {
        Column({ space: 12 }) {
          Text('长按下方区域跨节点选中后，点击按钮关闭菜单或清除选中')
            .fontSize(14)
            .fontColor($r('sys.color.font_secondary'))

          SelectionContainer({ controller: this.controller }) {
            Column({ space: 10 }) {
              Text(SAMPLE_PARAGRAPHS[0])
                .fontSize(18)
                .lineHeight(26)
                .copyOption(CopyOptions.InApp)
              Text(SAMPLE_PARAGRAPHS[3])
                .fontSize(18)
                .lineHeight(26)
                .copyOption(CopyOptions.InApp)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
            this.log = `选中变化：${value.length} 段`;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(12)
          .width('100%')

          Row({ space: 12 }) {
            Button('关闭选择菜单')
              .onClick(() => {
                this.controller.closeSelectionMenu();
                this.log = '已调用 closeSelectionMenu';
                console.info(`${SAMPLE_TAG} closeSelectionMenu`);
              })
            Button('清除文本选中')
              .onClick(() => {
                this.controller.clearTextSelection();
                this.selectedParts = [];
                this.log = '已调用 clearTextSelection';
                console.info(`${SAMPLE_TAG} clearTextSelection`);
              })
          }
          .width('100%')
          .justifyContent(FlexAlign.Center)

          Column({ space: 6 }) {
            Text('当前选中')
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
            Text(this.log)
              .fontSize(13)
              .fontColor($r('sys.color.font_primary'))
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
