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

// TextArea API 参考 · 示例 1
@Entry
@Component
struct CaretPosition {
  private controller: TextAreaController = new TextAreaController();
  @State draft: string = '第一段\n第二段';
  @State caretOffset: CaretOffset = { index: 0, x: 0, y: 0 };

  private moveCaret(index: number): void {
    this.controller.caretPosition(index);
    this.caretOffset = this.controller.getCaretOffset();
  }

  build() {
    Scroll() {
      SamplePage({
        title: '设置与读取光标',
        hint: '轻点文本框，再移动光标。读取结果包含字符索引和光标坐标。'
      }) {
        TextArea({ text: this.draft, controller: this.controller })
          .height(120)
          .fontSize(20)
          .caretColor(Color.Blue)
          .onChange((value: string) => {
            this.draft = value;
          })

        Row({ space: 8 }) {
          Button('开头')
            .focusOnTouch(false)
            .onClick(() => {
              this.moveCaret(0);
            })
          Button('下一行')
            .focusOnTouch(false)
            .enabled(this.draft.includes('\n'))
            .onClick(() => {
              this.moveCaret(this.draft.indexOf('\n') + 1);
            })
          Button('末尾')
            .focusOnTouch(false)
            .onClick(() => {
              this.moveCaret(this.draft.length);
            })
        }

        Button('读取当前位置')
          .focusOnTouch(false)
          .onClick(() => {
            this.caretOffset = this.controller.getCaretOffset();
          })
        Text('索引 ' + this.caretOffset.index)
        Text('x = ' + this.caretOffset.x + '，y = ' + this.caretOffset.y)
      }
    }
    .align(Alignment.TopStart)
  }
}
