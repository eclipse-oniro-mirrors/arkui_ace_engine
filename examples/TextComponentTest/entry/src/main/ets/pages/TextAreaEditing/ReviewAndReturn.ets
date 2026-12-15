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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/manageKeyBoard/PageChangeSource.ets.
import { AfterTextUpdate } from './AfterTextUpdate';

@Component
export struct ReviewAndReturn {
  @State private draft: string = '请核对时间和地址。\n周六下午在书店集合。';
  @State private review: boolean = false;
  @State private start: number = 0;
  @State private end: number = 0;
  private savedStart: number = 0;
  private savedEnd: number = 0;
  private editor: TextAreaController = new TextAreaController();

  private showReview(): void {
    this.savedStart = this.start;
    this.savedEnd = this.end;
    this.editor.stopEditing();
    this.review = true;
  }

  private restore(): void {
    this.getUIContext().getFocusController().requestFocus('reviewDraft');
    const from = Math.max(0, Math.min(this.savedStart, this.draft.length));
    const to = Math.max(from, Math.min(this.savedEnd, this.draft.length));
    if (from < to) {
      this.editor.setTextSelection(from, to);
    } else {
      this.editor.caretPosition(from);
    }
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('编辑多行内容，选中一个范围，再打开校对视图。返回时恢复草稿和选区。')
          .fontSize(16)
        if (this.review) {
          Text(this.draft)
            .width('100%')
            .padding(12)
          Text('选中的片段：' + this.draft.slice(this.savedStart, this.savedEnd))
          Button('继续编辑')
            .onClick(() => {
              this.review = false;
              this.getUIContext().postFrameCallback(new AfterTextUpdate(() => this.restore()));
            })
        } else {
          TextArea({ text: this.draft, controller: this.editor })
            .id('reviewDraft')
            .height(160)
            .onChange((value: string) => { this.draft = value; })
            .onTextSelectionChange((start: number, end: number) => {
              this.start = start;
              this.end = end;
            })
          Button('打开校对视图')
            .enabled(this.draft.trim().length > 0)
            .onClick(() => this.showReview())
        }
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding(16)
    }
    .align(Alignment.TopStart)
    .height('100%')
  }
}
