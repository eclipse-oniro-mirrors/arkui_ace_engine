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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/textInput/TextInputAddEvent.ets.
import { AfterTextUpdate } from './AfterTextUpdate';

@Component
export struct ProtectedPrefix {
  private readonly prefix: string = '记录号 084 | ';
  @State private draft: string = '记录号 084 | ';
  @State private locked: boolean = true;
  @State private lastEvent: string = '等待输入';
  private editor: TextAreaController = new TextAreaController();

  private insidePrefix(offset: number): boolean {
    return this.locked && offset < this.prefix.length;
  }

  private restore(): void {
    const body = this.draft.startsWith(this.prefix) ? this.draft.slice(this.prefix.length) : this.draft;
    this.draft = this.prefix + body;
    this.getUIContext().getFocusController().requestFocus('ticketDraft');
    this.getUIContext().postFrameCallback(new AfterTextUpdate(() => this.editor.caretPosition(this.prefix.length)));
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('尝试删除开头的固定编号，或在编号之后输入正文，观察编辑回调是否允许修改。')
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '记录内容', controller: this.editor })
          .width('100%')
          .height(108)
          .id('ticketDraft')
          .onChange((value: string) => {
            this.draft = value;
          })
          .onWillChange((change: EditableTextChangeValue) => {
            const allow = !this.locked || change.content.startsWith(this.prefix);
            if (!allow) {
              this.lastEvent = '编号区禁止替换';
            }
            return allow;
          })
          .onWillInsert((add: InsertValue) => {
            const allow = !this.insidePrefix(add.insertOffset);
            this.lastEvent = allow ? '允许插入' : '编号区禁止插入';
            return allow;
          })
          .onWillDelete((del: DeleteValue) => {
            const start = del.direction === TextDeleteDirection.BACKWARD ?
              del.deleteOffset - del.deleteValue.length : del.deleteOffset;
            const allow = !this.insidePrefix(start);
            this.lastEvent = allow ? '允许删除' : '编号区禁止删除';
            return allow;
          })
        Toggle({ type: ToggleType.Button, isOn: this.locked }) {
          Text('保护记录号')
        }
        .onChange((checked: boolean) => {
          this.locked = checked;
          if (checked) {
            this.restore();
          }
        })
        Button('回到正文起点')
          .onClick(() => {
            this.getUIContext().getFocusController().requestFocus('ticketDraft');
            const start = this.draft.startsWith(this.prefix) ? this.prefix.length : 0;
            this.editor.caretPosition(start);
          })
        Text(this.lastEvent)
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
