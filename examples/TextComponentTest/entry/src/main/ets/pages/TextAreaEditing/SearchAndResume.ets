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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/textInput/SelectMenu.ets.
@Component
export struct SearchAndResume {
  @State private draft: string = '码头北侧停着一艘船。\n往南走，到第二个码头等候。';
  @State private query: string = '码头';
  @State private cursor: number = 0;
  @State private message: string = '准备查找';
  private editor: TextAreaController = new TextAreaController();

  private findNext(): void {
    if (!this.query.length) {
      this.message = '请输入查找词';
      return;
    }
    let hit = this.draft.indexOf(this.query, this.cursor);
    const wrapped = hit < 0;
    if (wrapped) {
      hit = this.draft.indexOf(this.query);
    }
    if (hit < 0) {
      this.message = '未找到匹配项';
      return;
    }
    this.cursor = hit + this.query.length;
    this.getUIContext().getFocusController().requestFocus('findBody');
    this.editor.setTextSelection(hit, this.cursor);
    this.message = (wrapped ? '从头找到：' : '找到：') + hit + ' ～ ' + this.cursor;
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('在搜索框里提交关键词，找到后把编辑焦点移回正文并选中匹配项。')
          .fontSize(16)
        TextInput({ text: this.query, placeholder: '查找词' })
          .enterKeyType(EnterKeyType.Search)
          .onChange((term: string) => {
            this.query = term;
            this.cursor = 0;
          })
          .onSubmit(() => this.findNext())
        TextArea({ text: this.draft, placeholder: '输入搜索范围', controller: this.editor })
          .width('100%')
          .height(108)
          .id('findBody')
          .onChange((value: string) => {
            this.draft = value;
            this.cursor = 0;
          })
        Button('下一处匹配')
          .enabled(this.query.length > 0)
          .onClick(() => {
            this.findNext();
          })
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
