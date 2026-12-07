/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

import { SamplePage } from './SamplePage';

// TextArea API 参考 · onEditChange、onChange、stopEditing
@Entry
@Component
struct DraftEditing {
  private controller: TextAreaController = new TextAreaController();
  @State saved: string = '集合时间暂定八点。';
  @State draft: string = '集合时间暂定八点。';
  @State editing: boolean = false;
  @State revision: number = 0;

  build() {
    Scroll() {
      SamplePage({
        title: '草稿的编辑状态',
        hint: '编辑留言后保存或撤销，观察编辑状态与草稿内容的变化。保存的留言会显示在下方。'
      }) {
        TextArea({ text: this.draft, controller: this.controller, placeholder: '写一条留言' })
          .height(120)
          .onEditChange((editing: boolean) => {
            this.editing = editing;
          })
          .onChange((value: string) => {
            this.draft = value;
          })
        Text(this.editing ? '正在编辑' : '已退出编辑')
        Text(this.draft === this.saved ? '草稿与已保存版本一致' : '有未保存的修改')

        Row({ space: 8 }) {
          Button('保存')
            .enabled(this.draft !== this.saved)
            .onClick(() => {
              this.saved = this.draft;
              this.revision++;
              this.controller.stopEditing();
            })
          Button('撤销修改')
            .enabled(this.draft !== this.saved)
            .onClick(() => {
              this.draft = this.saved;
              this.controller.stopEditing();
            })
        }
        Text('已保存版本 ' + this.revision)
          .fontWeight(FontWeight.Medium)
        Text(this.saved)
      }
    }
    .align(Alignment.TopStart)
  }
}
