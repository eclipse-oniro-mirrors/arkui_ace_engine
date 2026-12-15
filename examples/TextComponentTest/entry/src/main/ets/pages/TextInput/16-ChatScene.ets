/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the 'License');
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an 'AS IS' BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// TextInput 聊天输入场景：
// 1. 底部输入栏布局（输入框 + 发送按钮）
// 2. 空内容禁用发送
// 3. 消息列表实时刷新
// 4. 回车即发送
interface ChatMessage {
  id: number,
  from: string,
  content: string
}

@Entry
@Component
struct ChatScene {
  @State draft: string = '';
  @State messageList: ChatMessage[] = [
    { id: 1, from: '对方', content: '在吗？想请教你一个 TextInput 的问题' },
    { id: 2, from: '我', content: '在的，你说~' },
    { id: 3, from: '对方', content: '怎么让回车键变成发送呀？' }
  ];
  @State nextId: number = 4;
  @State inputStatus: string = '对方正在输入...';

  private sendMessage(): void {
    let content: string = this.draft.trim();
    if (content.length === 0) {
      return;
    }
    this.messageList.push({ id: this.nextId, from: '我', content: content });
    this.nextId += 1;
    this.draft = '';
    if (this.messageList.length % 2 === 0) {
      this.inputStatus = '对方正在输入...';
    } else {
      this.inputStatus = '对方已读';
    }
  }

  build() {
    Column() {
      // ---------- 顶部标题 ----------
      Text('TextInput 聊天示例')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .fontColor('#182431')
        .width('100%')
        .padding({ top: 20, bottom: 12 })
        .textAlign(TextAlign.Center)
        .backgroundColor('#FFFFFF')

      Text(this.inputStatus)
        .fontSize(12)
        .fontColor('#99182431')
        .width('100%')
        .padding({ bottom: 8 })
        .textAlign(TextAlign.Center)
        .backgroundColor('#FFFFFF')

      // ---------- 1. 消息列表 ----------
      List({ space: 10 }) {
        ForEach(this.messageList, (item: ChatMessage) => {
          ListItem() {
            Row() {
              if (item.from === '我') {
                Column() {
                  Text(item.content)
                    .fontSize(14)
                    .fontColor('#FFFFFF')
                    .padding({ left: 12, right: 12, top: 8, bottom: 8 })
                    .borderRadius(12)
                    .backgroundColor('#007DFF')
                    .constraintSize({ maxWidth: '80%' })
                }
                .alignItems(HorizontalAlign.End)

                Blank()
                  .layoutWeight(1)
              } else {
                Blank()
                  .layoutWeight(1)

                Column() {
                  Text(item.content)
                    .fontSize(14)
                    .fontColor('#182431')
                    .padding({ left: 12, right: 12, top: 8, bottom: 8 })
                    .borderRadius(12)
                    .backgroundColor('#FFFFFF')
                    .constraintSize({ maxWidth: '80%' })
                }
                .alignItems(HorizontalAlign.Start)
              }
            }
            .width('100%')
          }
        }, (item: ChatMessage) => item.id.toString())
      }
      .width('100%')
      .layoutWeight(1)
      .padding({ left: 16, right: 16, top: 12, bottom: 12 })

      // ---------- 2. 底部输入栏 ----------
      Row({ space: 8 }) {
        TextInput({ text: this.draft, placeholder: '输入消息，回车即发送' })
          .layoutWeight(1)
          .height(44)
          .backgroundColor('#FFFFFF')
          .borderRadius(22)
          .maxLength(100)
          .enterKeyType(EnterKeyType.Send)
          .onChange((value: string) => {
            this.draft = value;
          })
          .onSubmit(() => {
            this.sendMessage();
          })

        Button('发送')
          .fontSize(14)
          .height(44)
          .padding({ left: 16, right: 16 })
          .backgroundColor(this.draft.trim().length === 0 ? '#999999' : '#007DFF')
          .enabled(this.draft.trim().length > 0)
          .onClick(() => {
            this.sendMessage();
          })
      }
      .width('100%')
      .padding({ left: 12, right: 12, top: 8, bottom: 16 })
      .backgroundColor('#FFFFFF')
      .alignItems(VerticalAlign.Center)
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F1F3F5')
  }
}
