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
export struct FocusTransfer {
  @State private address: string = '';
  @State private notes: string = '';
  @State private active: string = '尚未选择字段';
  @State private follow: boolean = true;
  private notesController: TextAreaController = new TextAreaController();

  private request(id: string): void {
    this.getUIContext().getFocusController().requestFocus(id);
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('在地址和备注之间转移焦点。提交地址可直接继续编辑备注。')
          .fontSize(16)
        TextArea({ text: this.address, placeholder: '多行收件地址' })
          .width('100%')
          .height(108)
          .id('addressField')
          .enterKeyType(EnterKeyType.Next)
          .onChange((value: string) => {
            this.address = value;
          })
          .onFocus(() => { this.active = '地址'; })
          .onSubmit((key: EnterKeyType, event: SubmitEvent) => {
            if (this.follow) {
              event.keepEditableState();
              this.request('deliveryNotes');
            }
          })
        TextArea({ text: this.notes, placeholder: '配送备注', controller: this.notesController })
          .width('100%')
          .height(108)
          .id('deliveryNotes')
          .onChange((value: string) => {
            this.notes = value;
          })
          .onFocus(() => { this.active = '备注'; })
        Toggle({ type: ToggleType.Button, isOn: this.follow }) {
          Text('提交后进入备注')
        }
          .onChange((checked: boolean) => {
            this.follow = checked;
          })
        Button('回到地址')
          .onClick(() => {
            this.request('addressField');
          })
        Button('结束备注编辑')
          .onClick(() => {
            this.notesController.stopEditing();
          })
        Text('最近获得焦点的字段：' + this.active)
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
