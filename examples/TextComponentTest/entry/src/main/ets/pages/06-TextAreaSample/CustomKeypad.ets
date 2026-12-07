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

// TextArea API 参考 · 示例 3
@Entry
@Component
struct CustomKeypad {
  private controller: TextAreaController = new TextAreaController();
  private readonly keys: string[] = ['1', '2', '3', '4', '5', '6', '7', '8', '9', '*', '0', '#'];
  @State value: string = '';
  private start: number = 0;
  private end: number = 0;

  private replaceSelection(key: string): void {
    const start = Math.min(this.start, this.value.length);
    const end = Math.min(this.end, this.value.length);
    this.value = this.value.substring(0, start) + key + this.value.substring(end);
    this.start = start + key.length;
    this.end = this.start;
    this.controller.caretPosition(this.start);
  }

  @Builder
  keypad() {
    Column({ space: 8 }) {
      Grid() {
        ForEach(this.keys, (key: string) => {
          GridItem() {
            Button(key)
              .width('100%')
              .onClick(() => {
                this.replaceSelection(key);
              })
          }
        }, (key: string) => key)
      }
      .columnsTemplate('1fr 1fr 1fr')
      .rowsTemplate('1fr 1fr 1fr 1fr')
      .columnsGap(8)
      .rowsGap(4)
      .height(168)

      Button('收起键盘')
        .onClick(() => {
          this.controller.stopEditing();
        })
    }
    .padding(8)
    .backgroundColor($r('sys.color.ohos_id_color_background'))
  }

  build() {
    Scroll() {
      SamplePage({
        title: '自定义数字键盘',
        hint: '点击文本框打开键盘。选择部分号码后输入数字，可以替换选中的内容。'
      }) {
        TextArea({ text: this.value, controller: this.controller, placeholder: '输入号码' })
          .height(100)
          .customKeyboard(this.keypad())
          .onChange((value: string) => {
            this.value = value;
          })
          .onTextSelectionChange((start: number, end: number) => {
            this.start = start;
            this.end = end;
          })
        Text('已输入 ' + this.value.length + ' 个字符')
      }
    }
    .align(Alignment.TopStart)
  }
}
