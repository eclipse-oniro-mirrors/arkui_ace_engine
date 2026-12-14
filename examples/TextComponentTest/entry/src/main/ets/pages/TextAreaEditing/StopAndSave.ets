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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/manageKeyBoard/TextInputControllerCloseKeyboard.ets.
@Component
export struct StopAndSave {
  @State private saved: string = '活动地点待确认。';
  @State private draft: string = '活动地点待确认。';
  @State private editing: boolean = false;
  @State private message: string = '草稿已载入';
  private editor: TextAreaController = new TextAreaController();

  private save(): void {
    if (!this.draft.trim()) {
      this.message = '请输入正文后保存';
      this.getUIContext().getFocusController().requestFocus('saveDraft');
      return;
    }
    this.saved = this.draft;
    this.editor.stopEditing();
    this.message = '已保存并结束编辑';
  }

  private cancel(): void {
    this.draft = this.saved;
    this.editor.stopEditing();
    this.message = '已恢复上次保存的内容';
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('比较结束编辑、保存和取消的行为，在只读区核对已保存的版本。')
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '活动信息', controller: this.editor })
          .width('100%')
          .height(108)
          .id('saveDraft')
          .onChange((value: string) => {
            this.draft = value;
          })
          .onEditChange((active: boolean) => { this.editing = active; })
        Text(this.draft === this.saved ? '与保存版本一致' : '有未保存的修改')
          .fontSize(14)
        Button('只结束编辑')
          .enabled(this.editing)
          .onClick(() => {
            this.editor.stopEditing();
            this.message = '已结束编辑，草稿保留';
          })
        Button('保存修改')
          .enabled(this.draft !== this.saved)
          .onClick(() => {
            this.save();
          })
        Button('取消修改')
          .enabled(this.draft !== this.saved)
          .onClick(() => {
            this.cancel();
          })
        Text('已保存：' + this.saved)
          .fontSize(14)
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
