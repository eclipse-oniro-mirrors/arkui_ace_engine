import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例30：多层级嵌套容器中的跨节点选中。
// SelectionContainer 内含多层 Column/Row 嵌套，验证深层嵌套场景。
@Entry
@Component
struct MultiLevelPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '多层级嵌套选中', subtitle: '深层 Column/Row 嵌套' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方 SelectionContainer 内含多层嵌套容器，跨层级选中文本')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('顶层文本：跨层级选中起始点。').fontSize(16)

              Column({ space: 8 }) {
                Text('二级标题').fontSize(15).fontWeight(FontWeight.Medium)
                Row({ space: 12 }) {
                  Column({ space: 4 }) {
                    Text('三级左：嵌套文本A').fontSize(14)
                    Text('三级左：嵌套文本B').fontSize(14)
                  }.layoutWeight(1)
                  Column({ space: 4 }) {
                    Text('三级右：嵌套文本C').fontSize(14)
                    Text('三级右：嵌套文本D').fontSize(14)
                  }.layoutWeight(1)
                }.width('100%')
              }
              .padding(10)
              .backgroundColor($r('sys.color.background_tertiary'))
              .borderRadius(8)

              Text('底层文本：跨层级选中终点。').fontSize(16)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .onTextSelectionChange((value: Array<string>) => { this.selectedParts = value; })
          .onCopy((value: string) => { this.copyResult = value; })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text('选中分段').fontSize(14).fontWeight(FontWeight.Medium)
            if (this.selectedParts.length === 0) {
              Text('（暂无选中）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            } else {
              ForEach(this.selectedParts, (part: string, index: number) => {
                Text(`[${index + 1}] ${part}`).fontSize(13)
                  .fontColor($r('sys.color.font_secondary')).width('100%')
              }, (part: string, index: number) => `${index}-${part}`)
            }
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
