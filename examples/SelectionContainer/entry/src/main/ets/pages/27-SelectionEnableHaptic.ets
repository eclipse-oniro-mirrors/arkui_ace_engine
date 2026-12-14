import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例27：触控反馈开关对比。
// 两个容器分别开启和关闭 enableHapticFeedback，对比选中时振动反馈差异。
@Entry
@Component
struct EnableHapticPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '触控反馈开关对比', subtitle: 'enableHapticFeedback' })

      Scroll() {
        Column({ space: 12 }) {
          Text('上方容器开启触控反馈，下方容器关闭，选中时对比振动差异')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Text('提示：开启触控反馈需在 module.json5 配置 ohos.permission.VIBRATE 权限')
            .fontSize(12).fontColor($r('sys.color.font_secondary'))

          Column({ space: 6 }) {
            Text('触控反馈开启').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 8 }) {
                Text('开启触控反馈：选中手柄拖动时会有振动反馈。').fontSize(16)
                Text('此段文本同样参与跨节点选中。').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
            .enableHapticFeedback(true)
            .caretColor('#007DFF')
            .selectedBackgroundColor('#33007DFF')
            .onTextSelectionChange((value: Array<string>) => { this.selectedParts = value; })
            .onCopy((value: string) => { this.copyResult = value; })
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('触控反馈关闭').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 8 }) {
                Text('关闭触控反馈：选中手柄拖动时无振动反馈。').fontSize(16)
                Text('此段文本同样参与跨节点选中。').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
            .enableHapticFeedback(false)
            .caretColor('#E84026')
            .selectedBackgroundColor('#33E84026')
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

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
