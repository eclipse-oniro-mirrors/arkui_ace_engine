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
export struct KeyPolicy {
  @State private draft: string = '';
  @State private action: number = 0;
  @State private submits: number = 0;
  @State private submitted: string = '';
  @State private editing: boolean = false;
  private readonly actions: EnterKeyType[] = [EnterKeyType.NEW_LINE, EnterKeyType.Send, EnterKeyType.Done];
  private readonly labels: string[] = ['换行', '发送', '完成'];
  private editor: TextAreaController = new TextAreaController();

  private switchKey(index: number): void {
    this.editor.stopEditing();
    this.action = index;
  }

  private submit(event: SubmitEvent): void {
    this.submits++;
    this.submitted = this.draft;
    if (this.action === 1) {
      event.keepEditableState();
      this.draft = '';
    }
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('比较换行、发送与完成三种回车键；分别观察提交值以及编辑态。')
          .fontSize(16)
        Flex({ wrap: FlexWrap.Wrap }) {
          ForEach(this.labels, (label: string, index: number) => {
            Button(label)
              .margin(4)
              .enabled(this.action !== index)
              .onClick(() => this.switchKey(index))
          }, (label: string) => label)
        }
        TextArea({ text: this.draft, placeholder: '按下键盘回车键', controller: this.editor })
          .width('100%')
          .height(108)
          .enterKeyType(this.actions[this.action])
          .onChange((value: string) => {
            this.draft = value;
          })
          .onEditChange((active: boolean) => { this.editing = active; })
          .onSubmit((key: EnterKeyType, event: SubmitEvent) => this.submit(event))
        Text('键盘动作：' + this.labels[this.action])
          .fontSize(14)
        Text('提交次数：' + this.submits + '，编辑态：' + (this.editing ? '是' : '否'))
          .fontSize(14)
        Text('最近提交：' + this.submitted)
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
