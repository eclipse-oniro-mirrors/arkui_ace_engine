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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/manageKeyBoard/RequestFocusCloseKeyBoard.ets.
@Component
export struct KeyboardParking {
  @State private draft: string = '会前请检查投影和音响。';
  @State private editing: boolean = false;
  @State private events: string[] = [];
  @State private restore: boolean = true;
  @State private lastCaret: number = 0;
  private controller: TextAreaController = new TextAreaController();

  private record(message: string): void {
    this.events = [...this.events, message].slice(-5);
  }

  private park(): void {
    this.lastCaret = this.controller.getCaretOffset().index;
    this.getUIContext().getFocusController().requestFocus('parkingSummary');
  }

  private resume(): void {
    this.getUIContext().getFocusController().requestFocus('parkingDraft');
    if (this.restore) {
      this.controller.caretPosition(Math.max(0, Math.min(this.lastCaret, this.draft.length)));
    }
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('把焦点移到只读摘要，再回到草稿继续输入。观察焦点与编辑态的变化顺序。')
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '编辑通知', controller: this.controller })
          .width('100%')
          .height(108)
          .id('parkingDraft')
          .onChange((value: string) => {
            this.draft = value;
          })
          .onFocus(() => this.record('草稿获得焦点'))
          .onBlur(() => this.record('草稿失去焦点'))
          .onEditChange((editing: boolean) => {
            this.editing = editing;
            this.record(editing ? '开始编辑' : '结束编辑');
          })
        Text(this.draft || '摘要为空')
          .id('parkingSummary')
          .focusable(true)
          .onFocus(() => this.record('摘要获得焦点'))
        Toggle({ type: ToggleType.Button, isOn: this.restore }) {
          Text('恢复离开时的光标位置')
        }
          .onChange((checked: boolean) => {
            this.restore = checked;
          })
        Button('查看只读摘要')
          .onClick(() => {
            this.park();
          })
        Button('继续写草稿')
          .onClick(() => {
            this.resume();
          })
        Text(this.editing ? '当前处于编辑态' : '当前已退出编辑态')
          .fontSize(14)
        Text(this.events.join(' → '))
          .fontSize(14)
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding(16)
    }
    .align(Alignment.TopStart)
    .height('100%')
  }
}
