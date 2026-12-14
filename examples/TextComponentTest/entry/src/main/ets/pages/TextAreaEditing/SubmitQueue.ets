/*
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/manageKeyBoard/KeepEditableStateOnSubmit.ets.
@Component
export struct SubmitQueue {
  @State private draft: string = '';
  @State private messages: string[] = [];
  @State private continuous: boolean = true;
  @State private notice: string = '准备输入';

  private submit(event: SubmitEvent): void {
    const message = this.draft.trim();
    if (!message) {
      event.keepEditableState();
      this.notice = '空白消息无法发送';
      return;
    }
    this.messages = [message, ...this.messages].slice(0, 6);
    this.draft = '';
    this.notice = '已发送';
    if (this.continuous) {
      event.keepEditableState();
    }
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('启用连续输入后，发送会清空输入框并保留编辑态。空白消息会提示补充内容。')
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '输入消息后点击键盘发送' })
          .width('100%')
          .height(108)
          .enterKeyType(EnterKeyType.Send)
          .onChange((value: string) => {
            this.draft = value;
          })
          .onSubmit((key: EnterKeyType, event: SubmitEvent) => {
            this.submit(event);
          })
        Toggle({ type: ToggleType.Button, isOn: this.continuous }) {
          Text('发送后继续编辑')
        }
          .onChange((checked: boolean) => {
            this.continuous = checked;
          })
        Text(this.notice)
          .fontSize(14)
        ForEach(this.messages, (message: string, index: number) => {
          Row({ space: 8 }) {
            Text((this.messages.length - index).toString())
              .fontWeight(FontWeight.Medium)
            Text(message)
              .layoutWeight(1)
          }
          .width('100%')
        }, (message: string, index: number) => index.toString() + ':' + message)
        Button('清空记录')
          .enabled(this.messages.length > 0)
          .onClick(() => {
            this.messages = [];
            this.notice = '发送记录已清空';
          })
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding(16)
    }
    .align(Alignment.TopStart)
    .height('100%')
  }
}
