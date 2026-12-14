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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/textInput/SelectMenu.ets.
import { AfterTextUpdate } from './AfterTextUpdate';

@Component
export struct SelectedIndent {
  @State private draft: string = '步骤一\n检查清单\n归还物品';
  @State private start: number = 0;
  @State private end: number = 0;
  @State private message: string = '先选中需要调整的行';
  private editor: TextAreaController = new TextAreaController();

  private indent(remove: boolean): void {
    const from = Math.max(0, Math.min(this.start, this.draft.length));
    const end = Math.max(from, Math.min(this.end, this.draft.length));
    const lineStart = from > 0 ? this.draft.lastIndexOf('\n', from - 1) + 1 : 0;
    const tailStart = end > from ? end - 1 : end;
    const nextBreak = this.draft.indexOf('\n', tailStart);
    const lineEnd = nextBreak < 0 ? this.draft.length : nextBreak;
    const lines = this.draft.slice(lineStart, lineEnd).split('\n');
    const result: string[] = [];
    for (const line of lines) {
      result.push(remove ? line.replace(/^ {1,2}/, '') : '  ' + line);
    }
    const block = result.join('\n');
    this.draft = this.draft.slice(0, lineStart) + block + this.draft.slice(lineEnd);
    this.getUIContext().getFocusController().requestFocus('indentDraft');
    this.getUIContext().postFrameCallback(new AfterTextUpdate(() => {
      this.editor.setTextSelection(lineStart, lineStart + block.length);
    }));
    this.message = '已处理 ' + lines.length + ' 行';
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('选中多行后增加或移除缩进。修改后恢复对应的行选区，便于连续调整。')
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '输入分行清单', controller: this.editor })
          .width('100%')
          .height(150)
          .id('indentDraft')
          .onChange((value: string) => {
            this.draft = value;
          })
          .onTextSelectionChange((from: number, to: number) => {
            this.start = from;
            this.end = to;
          })
        Button('增加两格缩进')
          .onClick(() => {
            this.indent(false);
          })
        Button('移除两格缩进')
          .onClick(() => {
            this.indent(true);
          })
        Text(this.message)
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
