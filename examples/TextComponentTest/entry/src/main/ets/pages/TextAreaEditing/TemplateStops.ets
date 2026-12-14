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
export struct TemplateStops {
  private readonly template: string = '日期：[日期]\n地点：[地点]\n安排：[安排]';
  @State private draft: string = '日期：[日期]\n地点：[地点]\n安排：[安排]';
  @State private after: number = 0;
  @State private message: string = '点击下一处占位符';
  private editor: TextAreaController = new TextAreaController();

  private next(): void {
    const starts: number[] = [];
    const ends: number[] = [];
    const pattern = /\[[^\[\]\n]+\]/g;
    let match = pattern.exec(this.draft);
    while (match) {
      starts.push(match.index);
      ends.push(match.index + match[0].length);
      match = pattern.exec(this.draft);
    }
    if (!starts.length) {
      this.message = '所有占位符均已填写';
      return;
    }
    let at = starts.findIndex((offset: number) => offset >= this.after);
    if (at < 0) {
      at = 0;
    }
    this.after = ends[at];
    this.getUIContext().getFocusController().requestFocus('templateDraft');
    this.editor.setTextSelection(starts[at], ends[at]);
    this.message = '正在填写 ' + this.draft.slice(starts[at], ends[at]);
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('依次选中模板的占位字段并直接输入替换，从最后一项回到第一项。')
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '行程模板', controller: this.editor })
          .width('100%')
          .height(145)
          .id('templateDraft')
          .onChange((value: string) => {
            this.draft = value;
            this.after = this.editor.getCaretOffset().index;
          })
        Button('下一处占位符')
          .onClick(() => {
            this.next();
          })
        Button('重新载入模板')
          .onClick(() => {
            this.draft = this.template;
            this.after = 0;
            this.message = '已载入模板';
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
