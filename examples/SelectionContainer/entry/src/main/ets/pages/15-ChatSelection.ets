import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例15：聊天消息跨节点选中。
// 模拟聊天界面，多条消息文本可跨气泡连续选中并统一复制。
interface ChatMessage {
  id: number;
  sender: string;
  content: string;
  isMine: boolean;
}

@Entry
@Component
struct ChatSelectionPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  private messages: ChatMessage[] = [
    { id: 1, sender: '同事A', content: '今天的评审会议改到下午三点，请准时参加。', isMine: false },
    { id: 2, sender: '我', content: '收到，我会提前准备好评审材料。', isMine: true },
    { id: 3, sender: '同事B', content: '我这边的设计文档已经更新完毕，稍后发到群里。', isMine: false },
    { id: 4, sender: '同事A', content: '好的，我看一下文档后如果有问题会在评审会上讨论。', isMine: false },
    { id: 5, sender: '我', content: '评审材料已上传到共享文件夹，大家提前过目。', isMine: true }
  ];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '聊天消息跨节点选中', subtitle: '多气泡文本连续选中与复制' })

      Scroll() {
        Column({ space: 12 }) {
          Text('长按下方聊天区域，跨多个气泡选中文本并复制')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              ForEach(this.messages, (msg: ChatMessage) => {
                Row({ space: 8 }) {
                  if (!msg.isMine) {
                    Text(msg.sender)
                      .fontSize(12)
                      .fontColor($r('sys.color.font_secondary'))
                      .layoutWeight(1)
                  }
                  Text(msg.content)
                    .fontSize(16)
                    .lineHeight(22)
                    .padding(8)
                    .backgroundColor(msg.isMine ? '#007DFF' : '#F0F0F0')
                    .fontColor(msg.isMine ? Color.White : Color.Black)
                    .borderRadius(8)
                    .layoutWeight(3)
                  if (msg.isMine) {
                    Blank()
                  }
                }.width('100%')
              }, (msg: ChatMessage) => `${msg.id}`)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .caretColor('#007DFF')
          .selectedBackgroundColor('#33007DFF')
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
