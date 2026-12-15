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
@Component
export struct CaretParagraphs {
  @State private draft: string = '清晨出发。\n穿过树林。\n在山脊休息。\n下午返回营地。';
  @State private caret: number = 0;
  private editor: TextAreaController = new TextAreaController();

  private offsets(): number[] {
    const starts: number[] = [0];
    for (let i = 0; i < this.draft.length; i++) {
      if (this.draft.charAt(i) === '\n') {
        starts.push(i + 1);
      }
    }
    return starts;
  }

  private paragraph(): number {
    const starts = this.offsets();
    for (let i = starts.length - 1; i > 0; i--) {
      if (starts[i] <= this.caret) {
        return i;
      }
    }
    return 0;
  }

  private jump(delta: number): void {
    const starts = this.offsets();
    const next = Math.max(0, Math.min(this.paragraph() + delta, starts.length - 1));
    this.getUIContext().getFocusController().requestFocus('paragraphDraft');
    this.editor.caretPosition(starts[next]);
    this.caret = starts[next];
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('添加或删除段落，使用上一段和下一段按钮定位段首，观察光标随内容滚动。')
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '输入至少两段', controller: this.editor })
          .width('100%')
          .height(85)
          .id('paragraphDraft')
          .onChange((value: string) => {
            this.draft = value;
          })
          .onTextSelectionChange((start: number, end: number) => { this.caret = end; })
        Button('上一段')
          .enabled(this.paragraph() > 0)
          .onClick(() => {
            this.jump(-1);
          })
        Button('下一段')
          .enabled(this.paragraph() + 1 < this.offsets().length)
          .onClick(() => {
            this.jump(1);
          })
        Text('段落 ' + (this.paragraph() + 1) + ' / ' + this.offsets().length)
          .fontSize(14)
        Text('光标索引：' + this.caret)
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
