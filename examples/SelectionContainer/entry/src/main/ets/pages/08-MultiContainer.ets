import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例8：同一页面存在多个 SelectionContainer，各自的选中文本与复制互不影响。
// 每个 SelectionContainer 拥有独立的选中状态展示区域。
@Entry
@Component
struct MultiContainerPage {
  @State groupASelected: string[] = [];
  @State groupACopy: string = '';
  @State groupBSelected: string[] = [];
  @State groupBCopy: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '多容器并存与选中隔离', subtitle: '多个 SelectionContainer 独立工作' })

      Scroll() {
        Column({ space: 14 }) {
          Text('下方为两个独立 SelectionContainer，在一个容器内选中文本不会影响另一个容器')
            .fontSize(14)
            .fontColor($r('sys.color.font_secondary'))

          // 容器 A：换行拼接、红色手柄
          this.containerCard('容器 A', SelectionContainerTextJoinStyle.NEWLINE, '#E84026',
            (value: Array<string>) => {
              this.groupASelected = value;
            }, (value: string) => {
              this.groupACopy = value;
            })

          // 容器 B：直接拼接、蓝色手柄
          this.containerCard('容器 B', SelectionContainerTextJoinStyle.DIRECT, '#007DFF',
            (value: Array<string>) => {
              this.groupBSelected = value;
            }, (value: string) => {
              this.groupBCopy = value;
            })

          this.comparePanel()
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
  containerCard(label: string,
    joinStyle: SelectionContainerTextJoinStyle,
    handleColor: ResourceColor,
    onSelect: (value: Array<string>) => void,
    onCopy: (value: string) => void) {
    Column({ space: 8 }) {
      Text(label)
        .fontSize(14)
        .fontWeight(FontWeight.Medium)
        .fontColor($r('sys.color.font_primary'))

      SelectionContainer() {
        Column({ space: 8 }) {
          Text(SAMPLE_PARAGRAPHS[0]).fontSize(17).lineHeight(24)
          Text(SAMPLE_PARAGRAPHS[1]).fontSize(17).lineHeight(24)
        }
        .width('100%')
      }
      .copyOption(CopyOptions.InApp)
      .textJoinStyle(joinStyle)
      .caretColor(handleColor)
      .selectedBackgroundColor(handleColor)
      .onTextSelectionChange((value: Array<string>) => {
        onSelect(value);
      })
      .onCopy((value: string) => {
        onCopy(value);
      })
      .border({ width: 1, color: $r('sys.color.comp_divider') })
      .borderRadius(10)
      .padding(12)
      .width('100%')
    }
    .width('100%')
    .alignItems(HorizontalAlign.Start)
  }

  @Builder
  comparePanel() {
    Column({ space: 8 }) {
      Text('选中状态对比')
        .fontSize(14)
        .fontWeight(FontWeight.Medium)
      Row({ space: 16 }) {
        Column({ space: 4 }) {
          Text('容器 A').fontSize(13).fontColor($r('sys.color.font_secondary'))
          Text(`分段数：${this.groupASelected.length}`).fontSize(12).fontColor($r('sys.color.font_secondary'))
          Text(`复制：${this.groupACopy.length === 0 ? '无' : this.groupACopy}`)
            .fontSize(12).fontColor($r('sys.color.font_primary'))
        }
        .layoutWeight(1).alignItems(HorizontalAlign.Start)
        Column({ space: 4 }) {
          Text('容器 B').fontSize(13).fontColor($r('sys.color.font_secondary'))
          Text(`分段数：${this.groupBSelected.length}`).fontSize(12).fontColor($r('sys.color.font_secondary'))
          Text(`复制：${this.groupBCopy.length === 0 ? '无' : this.groupBCopy}`)
            .fontSize(12).fontColor($r('sys.color.font_primary'))
        }
        .layoutWeight(1).alignItems(HorizontalAlign.Start)
      }
      .width('100%')
    }
    .width('100%')
    .padding(12)
    .backgroundColor($r('sys.color.background_secondary'))
    .borderRadius(10)
  }
}
