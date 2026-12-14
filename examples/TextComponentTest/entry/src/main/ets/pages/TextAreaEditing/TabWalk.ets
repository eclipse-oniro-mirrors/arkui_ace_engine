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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/manageKeyBoard/TabKeyFocusShowKeyboard.ets.
@Component
export struct TabWalk {
  @State private subject: string = '';
  @State private body: string = '';
  @State private focusName: string = '尚无';
  @State private traversal: string[] = [];
  @State private withPreview: boolean = true;

  private note(field: string): void {
    this.focusName = field;
    this.traversal = [...this.traversal, field].slice(-6);
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('使用 Tab 和 Shift+Tab 遍历标题、正文与预览，切换预览能否接收焦点。')
          .fontSize(16)
        TextArea({ text: this.subject, placeholder: '标题' })
          .width('100%')
          .height(68)
          .id('tabSubject')
          .onChange((value: string) => {
            this.subject = value;
          })
          .onFocus(() => this.note('标题'))
        TextArea({ text: this.body, placeholder: '正文' })
          .width('100%')
          .height(108)
          .id('tabBody')
          .onChange((value: string) => {
            this.body = value;
          })
          .onFocus(() => this.note('正文'))
        Text(this.subject + '\n' + this.body)
          .id('tabPreview')
          .focusable(this.withPreview)
          .width('100%')
          .padding(8)
          .borderWidth(this.focusName === '预览' ? 2 : 1)
          .onFocus(() => this.note('预览'))
          .onBlur(() => { this.focusName = ''; })
        Toggle({ type: ToggleType.Button, isOn: this.withPreview }) {
          Text('让只读预览参与遍历')
        }
          .onChange((checked: boolean) => {
            this.withPreview = checked;
          })
        Button('从标题开始')
          .onClick(() => {
            this.traversal = [];
            this.getUIContext().getFocusController().requestFocus('tabSubject');
          })
        Text('最近的焦点顺序：' + this.traversal.join(' → '))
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
