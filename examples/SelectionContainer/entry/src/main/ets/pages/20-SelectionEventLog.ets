import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerMenuOptions,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例20：选择事件全链路日志。
// 监听 onTextSelectionChange、onWillCopy、onCopy 及菜单事件，完整记录选中生命周期。
@Entry
@Component
struct SelectionEventLogPage {
  @State selectedParts: string[] = [];
  @State logLines: string[] = [];

  private addLog(line: string): void {
    this.logLines = [line, ...this.logLines].slice(0, 12);
  }

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '选择事件全链路日志', subtitle: '选中/复制/菜单事件追踪' })

      Scroll() {
        Column({ space: 12 }) {
          Text('长按选中文本，下方日志区按时间倒序记录所有事件')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('第一段文本：选中变化触发 onTextSelectionChange。')
                .fontSize(18)
              Text('第二段文本：复制前触发 onWillCopy，复制完成触发 onCopy。')
                .fontSize(18)
              Text('第三段文本：长按弹出菜单时触发菜单事件回调。')
                .fontSize(18)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .bindSelectionMenu(
            TextSpanType.TEXT,
            this.menuBuilder,
            TextResponseType.LONG_PRESS,
            {
              onAppear: (text: string) => {
                this.addLog(`菜单出现：${text.slice(0, 10)}`);
              },
              onDisappear: () => {
                this.addLog('菜单消失');
              },
              onMenuShow: (text: string) => {
                this.addLog(`菜单显示：${text.slice(0, 10)}`);
              },
              onMenuHide: (text: string) => {
                this.addLog(`菜单隐藏：${text.slice(0, 10)}`);
              }
            } as SelectionContainerMenuOptions
          )
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
            this.addLog(`选中变化：${value.length}段`);
          })
          .onWillCopy((value: string) => {
            this.addLog(`准备复制：${value.slice(0, 10)}`);
            return true;
          })
          .onCopy((value: string) => {
            this.addLog(`复制成功：${value.slice(0, 10)}`);
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(12)
          .width('100%')

          Column({ space: 4 }) {
            Text('事件日志（倒序）').fontSize(14).fontWeight(FontWeight.Medium)
            if (this.logLines.length === 0) {
              Text('（暂无事件）').fontSize(13).fontColor($r('sys.color.font_secondary'))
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

  @Builder
  menuBuilder() {
    Column() {
      Menu() {
        MenuItemGroup() {
          MenuItem({ content: '复制' }).onClick(() => { this.addLog('点击：复制'); })
          MenuItem({ content: '分享' }).onClick(() => { this.addLog('点击：分享'); })
          MenuItem({ content: '翻译' }).onClick(() => { this.addLog('点击：翻译'); })
        }
      }
      .radius($r('sys.float.ohos_id_corner_radius_card'))
      .clip(true)
    }
  }
}
