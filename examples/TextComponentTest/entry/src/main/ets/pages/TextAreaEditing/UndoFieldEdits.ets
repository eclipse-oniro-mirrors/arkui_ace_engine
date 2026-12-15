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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/textInput/TextInputAddEvent.ets.
import { AfterTextUpdate } from './AfterTextUpdate';

@Component
export struct UndoFieldEdits {
  @State private draft: string = '初稿';
  @State private versions: string[] = ['初稿'];
  @State private active: boolean = false;
  @State private message: string = '已记录初稿';
  private editor: TextAreaController = new TextAreaController();

  private capture(): void {
    const last = this.versions[this.versions.length - 1];
    if (last === this.draft) {
      return;
    }
    this.versions = [...this.versions, this.draft].slice(-5);
    this.message = '已记录本轮编辑';
  }

  private restore(text: string): void {
    this.draft = text;
    this.getUIContext().getFocusController().requestFocus('versionsDraft');
    this.getUIContext().postFrameCallback(new AfterTextUpdate(() => this.editor.caretPosition(text.length)));
    this.message = '已恢复该版本，可以继续输入';
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('输入多行内容，在每次结束编辑时记录版本，选择旧版本后回到输入框。')
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '版本草稿', controller: this.editor })
          .width('100%')
          .height(108)
          .id('versionsDraft')
          .onChange((value: string) => {
            this.draft = value;
          })
          .onEditChange((active: boolean) => {
            this.active = active;
            if (!active) {
              this.capture();
            }
          })
        Button('结束本次编辑')
          .enabled(this.active)
          .onClick(() => {
            this.editor.stopEditing();
          })
        Text(this.message)
          .fontSize(14)
        ForEach(this.versions, (version: string, index: number) => {
          Button('版本 ' + (index + 1) + '  ' + (version.slice(0, 18) || '空草稿'), { type: ButtonType.Normal })
            .width('100%')
            .onClick(() => this.restore(version))
        }, (version: string, index: number) => index.toString() + ':' + version)
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding(16)
    }
    .align(Alignment.TopStart)
    .height('100%')
  }
}
