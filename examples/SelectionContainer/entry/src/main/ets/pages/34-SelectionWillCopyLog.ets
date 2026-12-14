import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例34：onWillCopy 日志记录。
// 记录每次复制前的文本内容和返回值，展示校验流程。
@Entry
@Component
struct WillCopyLogPage {
  @State allowCopy: boolean = true;
  @State logLines: string[] = [];
  @State copyCount: number = 0;

  private addLog(line: string): void {
    this.logLines = [line, ...this.logLines].slice(0, 8);
  }

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: 'onWillCopy 日志', subtitle: '复制前校验流程记录' })

      Scroll() {
        Column({ space: 12 }) {
          Row({ space: 8 }) {
            Text('允许复制').fontSize(14).fontColor($r('sys.color.font_secondary'))
            Toggle({ type: ToggleType.Switch, isOn: this.allowCopy })
              .onChange((on: boolean) => { this.allowCopy = on; })
          }

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('第一段文本：复制前触发 onWillCopy 校验。').fontSize(18)
              Text('第二段文本：返回 true 允许复制，返回 false 阻止。').fontSize(18)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .onWillCopy((value: string) => {
            const allowed: boolean = this.allowCopy;
            this.addLog(`onWillCopy：返回${allowed}，文本"${value.slice(0, 12)}"`);
            return allowed;
          })
          .onCopy((value: string) => {
            this.copyCount++;
            this.addLog(`onCopy：第${this.copyCount}次复制成功`);
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 4 }) {
            Text(`复制成功次数：${this.copyCount}`).fontSize(14).fontWeight(FontWeight.Medium)
            Divider().margin({ top: 4, bottom: 4 })
            if (this.logLines.length === 0) {
              Text('（暂无日志）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            } else {
              ForEach(this.logLines, (line: string, index: number) => {
                Text(`${index + 1}. ${line}`).fontSize(12)
                  .fontColor($r('sys.color.font_secondary')).width('100%')
              }, (line: string, index: number) => `${index}-${line}`)
            }
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
