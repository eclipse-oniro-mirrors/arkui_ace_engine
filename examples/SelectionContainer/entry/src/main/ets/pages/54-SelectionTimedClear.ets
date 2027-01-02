import {
  SelectionContainer,
  SelectionContainerController
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例54：定时自动清除选中。
// 通过 setTimeout 延时调用 SelectionContainerController.clearTextSelection。
@Entry
@Component
struct SelectionTimedClearPage {
  @State selectedParts: string[] = [];
  @State log: string = '选中下方文本后点击“开始倒计时”，5 秒后自动清除选中';

  private controller: SelectionContainerController = new SelectionContainerController();
  private timerId: number = -1;

  aboutToDisappear() {
    this.cancelTimer();
  }

  cancelTimer() {
    if (this.timerId !== -1) {
      clearTimeout(this.timerId);
      this.timerId = -1;
      this.log = '已取消自动清除';
    }
  }

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '定时清除选中', subtitle: '延时 clearTextSelection' })

      Scroll() {
        Column({ space: 12 }) {
          Text('选中下方文本后点击按钮，倒计时结束后控制器将统一清除选中状态')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Row({ space: 12 }) {
            Button('开始倒计时')
              .fontSize(14)
              .backgroundColor('#007DFF')
              .onClick(() => {
                this.cancelTimer();
                this.timerId = setTimeout(() => {
                  this.controller.clearTextSelection();
                  this.timerId = -1;
                  this.log = '倒计时结束，已自动清除选中';
                }, 5000);
                this.log = '倒计时已开始，5 秒后清除选中';
              })
            Button('取消倒计时')
              .fontSize(14)
              .backgroundColor($r('sys.color.background_secondary'))
              .fontColor($r('sys.color.font_primary'))
              .onClick(() => {
                this.cancelTimer();
              })
          }.width('100%')

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('倒计时示例段落一：自动清除前文本保持选中状态。').fontSize(16).lineHeight(24)
              Text('倒计时示例段落二：控制器会在指定时间后统一清除。').fontSize(16).lineHeight(24)
              Text('倒计时示例段落三：也可在业务复制完成后立即调用清除。').fontSize(16).lineHeight(24)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .controller(this.controller)
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text(`当前选中分段数量：${this.selectedParts.length}`).fontSize(14).fontWeight(FontWeight.Medium)
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.log).fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
