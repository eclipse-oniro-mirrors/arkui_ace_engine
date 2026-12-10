import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

interface ParagraphItem {
  id: number;
  content: string;
}

// 示例9：数据驱动的动态段落。运行时增删 Text 后，SelectionContainer 仍支持跨节点选择，
// 验证动态子节点场景下的选中能力。
@Entry
@Component
struct DynamicParagraphsPage {
  @State paragraphs: ParagraphItem[] = [
    { id: 1, content: SAMPLE_PARAGRAPHS[0] },
    { id: 2, content: SAMPLE_PARAGRAPHS[1] },
    { id: 3, content: SAMPLE_PARAGRAPHS[2] }
  ];
  private nextId: number = 4;
  @State selectedParts: string[] = [];
  @State copyResult: string = '';
  @State log: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '动态增删可选中段落', subtitle: '运行时增删 Text 子节点' })

      Scroll() {
        Column({ space: 12 }) {
          Row({ space: 12 }) {
            Button('追加段落')
              .onClick(() => {
                const template = SAMPLE_PARAGRAPHS[this.paragraphs.length % SAMPLE_PARAGRAPHS.length];
                this.paragraphs.push({ id: this.nextId, content: `动态段落 ${this.nextId}：${template}` });
                this.nextId++;
                this.log = `已追加，当前 ${this.paragraphs.length} 段`;
              })
            Button('删除末段')
              .onClick(() => {
                if (this.paragraphs.length > 1) {
                  this.paragraphs.pop();
                  this.log = `已删除末段，当前 ${this.paragraphs.length} 段`;
                }
              })
            Button('清空')
              .onClick(() => {
                this.selectedParts = [];
                this.copyResult = '';
                this.log = '已清空选中展示';
              })
          }
          .width('100%')
          .justifyContent(FlexAlign.Center)

          Text(`当前段落数：${this.paragraphs.length}`)
            .fontSize(13)
            .fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              ForEach(this.paragraphs, (item: ParagraphItem) => {
                Text(item.content)
                  .fontSize(17)
                  .lineHeight(24)
              }, (item: ParagraphItem) => `${item.id}`)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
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
            if (this.log.length > 0) {
              Text(this.log).fontSize(12).fontColor($r('sys.color.font_secondary')).width('100%')
            }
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
