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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/manageKeyBoard/PageChangeDestination.ets.
@Component
export struct ConfirmBeforeLeave {
  @State private saved: string = '原始议程';
  @State private draft: string = '原始议程';
  @State private confirm: boolean = false;
  @State private opened: boolean = true;
  private editor: TextAreaController = new TextAreaController();

  private leave(): void {
    this.editor.stopEditing();
    if (this.draft !== this.saved) {
      this.confirm = true;
    } else {
      this.opened = false;
    }
  }

  private close(save: boolean): void {
    if (save) {
      this.saved = this.draft;
    } else {
      this.draft = this.saved;
    }
    this.confirm = false;
    this.opened = false;
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('在页内离开编辑区时，根据草稿是否修改决定直接退出或显示保存选项。')
          .fontSize(16)
        if (this.opened) {
          TextArea({ text: this.draft, controller: this.editor })
            .id('confirmDraft')
            .enabled(!this.confirm)
            .height(125)
            .onChange((text: string) => { this.draft = text; })
          if (this.confirm) {
            Text('草稿已有修改，如何处理？')
            Button('保存后离开')
              .onClick(() => this.close(true))
            Button('放弃修改')
              .onClick(() => this.close(false))
            Button('继续编辑')
              .onClick(() => {
                this.confirm = false;
                this.getUIContext().getFocusController().requestFocus('confirmDraft');
              })
          } else {
            Button('离开编辑区')
              .onClick(() => this.leave())
          }
        } else {
          Text('已保存的议程')
          Text(this.saved)
          Button('重新打开编辑区')
            .onClick(() => { this.opened = true; })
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
