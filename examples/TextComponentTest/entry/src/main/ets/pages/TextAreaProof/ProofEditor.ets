/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

export interface ProofRange {
  start: number;
  end: number;
}

@Component
export struct ProofEditor {
  @Link draft: string;
  @Prop @Watch('refresh') revision: number = 0;
  instruction: string = '';
  format: (draft: string, range: ProofRange) => StyledString = (draft: string) => new StyledString(draft);
  @BuilderParam options: () => void;
  @State private selectionStart: number = 0;
  @State private selectionEnd: number = 0;
  private preview: TextController = new TextController();

  private refresh(): void {
    const start = Math.max(0, Math.min(this.selectionStart, this.draft.length));
    const end = Math.max(start, Math.min(this.selectionEnd, this.draft.length));
    const range: ProofRange = start === end ? { start: 0, end: this.draft.length } : { start, end };
    this.preview.setStyledString(this.format(this.draft, range));
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text(this.instruction)
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '输入多行草稿' })
          .height(128)
          .width('100%')
          .onChange((value: string) => {
            this.draft = value;
            this.refresh();
          })
          .onTextSelectionChange((start: number, end: number) => {
            this.selectionStart = start;
            this.selectionEnd = end;
            this.refresh();
          })
        this.options()
        Text('排版预览')
          .fontWeight(FontWeight.Bold)
        Text(undefined, { controller: this.preview })
          .width('100%')
          .constraintSize({ minHeight: 80 })
          .padding(12)
          .borderWidth(1)
          .borderRadius(8)
          .onAppear(() => this.refresh())
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding(16)
    }
    .align(Alignment.TopStart)
    .height('100%')
  }
}
