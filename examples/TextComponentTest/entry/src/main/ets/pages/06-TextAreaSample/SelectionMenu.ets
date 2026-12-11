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

// TextArea API 参考 · 示例 14
@Entry
@Component
struct SelectionMenu {
  private readonly excerptId: TextMenuItemId = TextMenuItemId.of('excerpt');
  @State passage: string = '山路从溪边拐向山脊。请选择其中一段生成摘录。';
  @State excerpt: string = '';
  @State rangeLabel: string = '';

  private options: EditMenuOptions = {
    onCreateMenu: (items: TextMenuItem[]): TextMenuItem[] => {
      const excerpt: TextMenuItem = {
        id: this.excerptId,
        content: '摘录'
      };
      return [excerpt, ...items];
    },
    onMenuItemClick: (item: TextMenuItem, range: TextRange): boolean => {
      if (!item.id.equals(this.excerptId)) {
        return false;
      }
      const start = range.start ?? 0;
      const end = range.end ?? start;
      this.excerpt = this.passage.substring(start, end);
      this.rangeLabel = '[' + start + ', ' + end + ')';
      return true;
    }
  };

  build() {
    Scroll() {
      SamplePage({
        title: '为选区添加菜单项',
        hint: '长按文字并选择一段内容，在选择菜单中点“摘录”，可看到选中的文字和起止位置。'
      }) {
        TextArea({ text: this.passage })
          .height(128)
          .fontSize(20)
          .editMenuOptions(this.options)
          .onChange((value: string) => {
            this.passage = value;
          })

        if (this.rangeLabel.length > 0) {
          Text('摘录范围 ' + this.rangeLabel)
          Text(this.excerpt)
            .fontWeight(FontWeight.Medium)
          Button('清除摘录')
            .onClick(() => {
              this.excerpt = '';
              this.rangeLabel = '';
            })
        }
      }
    }
    .align(Alignment.TopStart)
  }
}
