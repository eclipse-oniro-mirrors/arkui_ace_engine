import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例32：长文本跨节点选中。
// 包含长段落的多个 Text，验证长文本场景下选中与拼接的正确性。
@Entry
@Component
struct LongTextPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '长文本跨节点选中', subtitle: '多段长文本选中与复制' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方为多段长文本，选中后复制验证拼接完整性')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('SelectionContainer 是 ArkUI 提供的跨节点文本选中容器组件，它能够将多个独立的 Text 组件纳入统一的选择管理范围，使得用户可以在不同 Text 组件之间进行连续的文本选择操作，而无需分别处理每个 Text 组件的选择状态。')
                .fontSize(15).lineHeight(22)
              Text('该组件支持配置选中文本的手柄颜色和底板颜色，支持换行拼接和直接拼接两种文本拼接策略，支持通过 bindSelectionMenu 绑定完全自定义的选择菜单，也支持通过 editMenuOptions 在系统默认菜单基础上扩展自定义菜单项。')
                .fontSize(15).lineHeight(22)
              Text('此外，SelectionContainer 还提供了 SelectionContainerController 控制器，允许开发者通过代码主动关闭选择菜单或清除当前的文本选中状态，满足更复杂的交互场景需求，如阅读器应用中的批量复制和自动清除选中。')
                .fontSize(15).lineHeight(22)
              Text('在布局方面，SelectionContainer 默认采用 Stack 布局，如果需要其他布局方式，可以在 SelectionContainer 内部放置一个容器组件（如 Column、Row 或 Scroll），这些容器内的 Text 子组件仍然可以参与跨节点选中。')
                .fontSize(15).lineHeight(22)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .onTextSelectionChange((value: Array<string>) => { this.selectedParts = value; })
          .onCopy((value: string) => { this.copyResult = value; })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text(`选中段数：${this.selectedParts.length}`).fontSize(14).fontWeight(FontWeight.Medium)
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.copyResult.length === 0 ? '复制结果：无' : `复制结果（${this.copyResult.length}字）：${this.copyResult.slice(0, 50)}…`)
              .fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
