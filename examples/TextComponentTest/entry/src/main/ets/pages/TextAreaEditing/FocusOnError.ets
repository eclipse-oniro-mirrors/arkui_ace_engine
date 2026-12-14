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
@Component
export struct FocusOnError {
  @State private route: string = '';
  @State private contact: string = '';
  @State private problem: string = '等待提交';
  private routeEditor: TextAreaController = new TextAreaController();
  private contactEditor: TextAreaController = new TextAreaController();

  private locate(id: string, editor: TextAreaController, length: number): void {
    this.getUIContext().getFocusController().requestFocus(id);
    if (length > 0) {
      editor.setTextSelection(0, length);
    } else {
      editor.caretPosition(0);
    }
  }

  private validate(): void {
    if (this.route.trim().length < 4) {
      this.problem = '路线至少需要四个字符';
      this.locate('routePlan', this.routeEditor, this.route.length);
      return;
    }
    const phone = this.contact.trim();
    if (!/^[0-9+ ()-]{6,20}$/.test(phone) || phone.replace(/[^0-9]/g, '').length < 6) {
      this.problem = '联系方式需要六位以上数字';
      this.locate('routeContact', this.contactEditor, this.contact.length);
      return;
    }
    this.getUIContext().getFocusController().clearFocus();
    this.problem = '路线计划已通过校验';
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('提交路线计划后，把焦点和选区移到第一项校验错误，修正后可再次提交。')
          .fontSize(16)
        TextArea({ text: this.route, placeholder: '多行行程', controller: this.routeEditor })
          .width('100%')
          .height(108)
          .id('routePlan')
          .onChange((value: string) => {
            this.route = value;
          })
        TextArea({ text: this.contact, placeholder: '联系电话', controller: this.contactEditor })
          .width('100%')
          .height(70)
          .id('routeContact')
          .enterKeyType(EnterKeyType.Done)
          .onChange((value: string) => {
            this.contact = value;
          })
          .onSubmit((key: EnterKeyType, event: SubmitEvent) => {
            event.keepEditableState();
            this.validate();
          })
        Button('校验并提交')
          .onClick(() => {
            this.validate();
          })
        Text(this.problem)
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
