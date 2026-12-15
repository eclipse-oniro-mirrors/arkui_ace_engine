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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/manageKeyBoard/KeepEditableStateOnSubmit.ets.
@Component
export struct ChecklistAdvance {
  private readonly labels: string[] = ['时间', '地点', '交接内容'];
  @State private values: string[] = ['', '', ''];
  @State private slot: number = 0;
  @State private notice: string = '请填写时间';
  private editor: TextAreaController = new TextAreaController();

  private update(text: string): void {
    const next = this.values.slice();
    next[this.slot] = text;
    this.values = next;
  }

  private advance(): void {
    for (let step = 1; step <= this.labels.length; step++) {
      const candidate = (this.slot + step) % this.labels.length;
      if (!this.values[candidate].trim()) {
        this.slot = candidate;
        this.notice = '请填写' + this.labels[candidate];
        this.getUIContext().getFocusController().requestFocus('handoffField');
        return;
      }
    }
    this.notice = '交接清单已填写完整';
    this.editor.stopEditing();
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('逐项输入交接信息。每次提交会跳到下一处空项，全部填完后显示清单。')
          .fontSize(16)
        TextArea({ text: this.values[this.slot], controller: this.editor, placeholder: this.labels[this.slot] })
          .id('handoffField')
          .height(105)
          .enterKeyType(EnterKeyType.Next)
          .onChange((value: string) => this.update(value))
          .onSubmit((key: EnterKeyType, event: SubmitEvent) => {
            event.keepEditableState();
            this.advance();
          })
        Button('定位下一处空项')
          .onClick(() => {
            this.advance();
          })
        ForEach(this.labels, (label: string, index: number) => {
          Button(label + '：' + (this.values[index] || '待填写'), { type: ButtonType.Normal })
            .width('100%')
            .onClick(() => {
              this.slot = index;
              this.notice = '正在填写' + label;
              this.getUIContext().getFocusController().requestFocus('handoffField');
            })
        }, (label: string) => label)
        Text(this.notice)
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
