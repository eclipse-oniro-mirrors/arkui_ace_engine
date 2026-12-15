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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/textInput/CursorAvoidance.ets.
import { AfterTextUpdate } from './AfterTextUpdate';

@Component
export struct SplitAtCaret {
  @State private lead: string = '集合地点｜补充说明';
  @State private tail: string = '';
  @State private start: number = 0;
  @State private end: number = 0;
  private leadEditor: TextAreaController = new TextAreaController();
  private tailEditor: TextAreaController = new TextAreaController();

  private split(): void {
    const from = Math.max(0, Math.min(this.start, this.lead.length));
    const to = Math.max(from, Math.min(this.end, this.lead.length));
    const suffix = this.lead.slice(to);
    this.lead = this.lead.slice(0, from);
    this.tail = suffix + (suffix && this.tail ? '\n' : '') + this.tail;
    this.getUIContext().getFocusController().requestFocus('splitTail');
    this.tailEditor.caretPosition(0);
  }

  private join(): void {
    const boundary = this.lead.length;
    this.lead += this.tail;
    this.tail = '';
    this.getUIContext().getFocusController().requestFocus('splitLead');
    this.getUIContext().postFrameCallback(new AfterTextUpdate(() => this.leadEditor.caretPosition(boundary)));
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('在正文中定位光标或选择分隔符，把前后两部分拆成不同的编辑框。')
          .fontSize(16)
        TextArea({ text: this.lead, placeholder: '待拆分的正文', controller: this.leadEditor })
          .width('100%')
          .height(108)
          .id('splitLead')
          .onChange((value: string) => {
            this.lead = value;
          })
          .onTextSelectionChange((start: number, end: number) => {
            this.start = start;
            this.end = end;
          })
        Text('分隔范围：' + this.start + ' 至 ' + this.end)
          .fontSize(14)
        Button('将后半段移到备注')
          .enabled(this.lead.length > 0)
          .onClick(() => {
            this.split();
          })
        TextArea({ text: this.tail, placeholder: '补充备注', controller: this.tailEditor })
          .width('100%')
          .height(108)
          .id('splitTail')
          .onChange((value: string) => {
            this.tail = value;
          })
        Button('合并回正文')
          .enabled(this.tail.length > 0)
          .onClick(() => {
            this.join();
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
