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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/manageKeyBoard/RequestFocusShowKeyboard.ets.
import { AfterTextUpdate } from './AfterTextUpdate';

@Component
export struct ParallelDrafts {
  @State private draftA: string = '上午的观察\n';
  @State private draftB: string = '下午的观察\n';
  @State private current: number = 0;
  @State private caretA: number = 0;
  @State private caretB: number = 0;
  private editor: TextAreaController = new TextAreaController();

  private switchDraft(next: number): void {
    const previous = this.editor.getCaretOffset().index;
    if (this.current === 0) {
      this.caretA = Math.max(0, previous);
    } else {
      this.caretB = Math.max(0, previous);
    }
    this.current = next;
    const saved = next === 0 ? this.caretA : this.caretB;
    const limit = next === 0 ? this.draftA.length : this.draftB.length;
    this.getUIContext().getFocusController().requestFocus('parallelDraft');
    const caret = Math.min(saved, limit);
    this.getUIContext().postFrameCallback(new AfterTextUpdate(() => this.editor.caretPosition(caret)));
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('在两份草稿之间切换。为每份草稿保存最后的光标位置，再从该处继续编辑。')
          .fontSize(16)
        Row({ space: 8 }) {
          Button('上午草稿')
            .enabled(this.current !== 0)
            .onClick(() => this.switchDraft(0))
          Button('下午草稿')
            .enabled(this.current !== 1)
            .onClick(() => this.switchDraft(1))
        }
        TextArea({ text: this.current === 0 ? this.draftA : this.draftB, controller: this.editor })
          .id('parallelDraft')
          .height(145)
          .onChange((value: string) => {
            if (this.current === 0) {
              this.draftA = value;
            } else {
              this.draftB = value;
            }
          })
        Text('上午保存位置：' + this.caretA)
          .fontSize(14)
        Text('下午保存位置：' + this.caretB)
          .fontSize(14)
        Text('另一份草稿：' + (this.current === 0 ? this.draftB : this.draftA))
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
