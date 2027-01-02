import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例41：Grid 网格内文本的跨节点选中。
// 网格项跨行跨列排布，选中拼接按视觉顺序进行。
interface GridText {
  id: number;
  text: string;
}

@Entry
@Component
struct SelectionInGridPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  private gridTexts: GridText[] = [
    { id: 1, text: '敏捷开发' },
    { id: 2, text: '持续集成' },
    { id: 3, text: '代码评审' },
    { id: 4, text: '单元测试' },
    { id: 5, text: '每日构建' },
    { id: 6, text: '缺陷跟踪' },
    { id: 7, text: '版本回归' },
    { id: 8, text: '性能基线' }
  ];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: 'Grid 内跨节点选中', subtitle: '网格文本跨节点选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方网格两列排布，跨多个网格项选中文本时按视觉顺序拼接')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Grid() {
              ForEach(this.gridTexts, (item: GridText) => {
                GridItem() {
                  Text(item.text)
                    .fontSize(14)
                    .textAlign(TextAlign.Center)
                    .padding({ top: 10, bottom: 10 })
                    .width('100%')
                    .backgroundColor($r('sys.color.background_secondary'))
                    .borderRadius(8)
                }
              }, (item: GridText) => `${item.id}`)
            }
            .columnsTemplate('1fr 1fr')
            .columnsGap(8)
            .rowsGap(8)
            .height(196)
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text(`选中分段数量：${this.selectedParts.length}`).fontSize(14).fontWeight(FontWeight.Medium)
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.copyResult.length === 0 ? '复制结果：无' : `复制结果：${this.copyResult}`)
              .fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
