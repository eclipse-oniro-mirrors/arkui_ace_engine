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
@Component
export struct ImeComposition {
  @State private draft: string = '';
  @State private preview: string = '';
  @State private origin: number = 0;
  @State private updates: number = 0;
  @State private snapshot: string = '';
  @State private composing: boolean = true;
  private editor: TextAreaController = new TextAreaController();

  private useMode(enable: boolean): void {
    this.editor.stopEditing();
    this.composing = enable;
    this.preview = '';
    this.origin = 0;
  }

  private capture(): void {
    this.snapshot = this.draft;
    this.updates = 0;
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('用拼音或其他支持组词的输入法输入内容，观察预上屏文本和已提交值。')
          .fontSize(16)
        TextArea({ text: this.draft, controller: this.editor, placeholder: '使用输入法组词' })
          .width('100%')
          .height(120)
          .enablePreviewText(this.composing)
          .onChange((value: string, preview?: PreviewText) => {
            this.draft = value;
            this.preview = preview?.value ?? '';
            this.origin = preview?.offset ?? 0;
            this.updates++;
          })
        Toggle({ type: ToggleType.Button, isOn: this.composing }) {
          Text('启用预上屏')
        }
        .onChange((enable: boolean) => this.useMode(enable))
        Text('预上屏内容：' + (this.preview || '无'))
          .fontSize(14)
        Text('预上屏起点：' + this.origin)
          .fontSize(14)
        Text('已提交文本：' + this.draft)
          .fontSize(14)
        Button('保存当前提交值')
          .onClick(() => {
            this.capture();
          })
        Text('上次快照：' + this.snapshot)
          .fontSize(14)
        Text('快照后回调次数：' + this.updates)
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
