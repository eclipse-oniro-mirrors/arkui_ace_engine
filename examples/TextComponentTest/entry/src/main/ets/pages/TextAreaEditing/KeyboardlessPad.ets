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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/manageKeyBoard/EmptyCustomKeyboard.ets.
import { AfterTextUpdate } from './AfterTextUpdate';

@Component
export struct KeyboardlessPad {
  @State private draft: string = '';
  @State private softKeyboard: boolean = true;
  @State private start: number = 0;
  @State private end: number = 0;
  private controller: TextAreaController = new TextAreaController();

  private insert(symbol: string): void {
    const start = Math.max(0, Math.min(this.start, this.draft.length));
    const end = Math.max(start, Math.min(this.end, this.draft.length));
    this.draft = this.draft.slice(0, start) + symbol + this.draft.slice(end);
    this.start = start + symbol.length;
    this.end = this.start;
    this.getUIContext().getFocusController().requestFocus('symbolDraft');
    const caret = this.start;
    this.getUIContext().postFrameCallback(new AfterTextUpdate(() => this.controller.caretPosition(caret)));
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('关闭请求系统键盘后，用屏内按钮在选区插入符号，再切回系统键盘。')
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '现场记录', controller: this.controller })
          .width('100%')
          .height(108)
          .id('symbolDraft')
          .enableKeyboardOnFocus(this.softKeyboard)
          .onChange((value: string) => {
            this.draft = value;
          })
          .onTextSelectionChange((start: number, end: number) => {
            this.start = start;
            this.end = end;
          })
        Toggle({ type: ToggleType.Button, isOn: this.softKeyboard }) {
          Text('获取焦点时请求系统键盘')
        }
        .onChange((on: boolean) => {
          this.controller.stopEditing();
          this.softKeyboard = on;
        })
        Flex({ wrap: FlexWrap.Wrap }) {
          ForEach(['✓', '★', '→', '℃', '±', '×'], (symbol: string) => {
            Button(symbol)
              .margin(4)
              .onClick(() => this.insert(symbol))
          }, (symbol: string) => symbol)
        }
        Text('选区：' + this.start + ' ～ ' + this.end)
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
