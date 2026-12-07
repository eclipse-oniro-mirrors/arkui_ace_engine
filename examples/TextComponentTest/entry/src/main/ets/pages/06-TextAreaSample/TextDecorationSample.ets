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

// TextArea API 参考 · 示例 6
@Entry
@Component
struct TextDecorationSample {
  private readonly passage: string = '这是一段多行文本\nThe second line';
  private readonly heights: number[] = [20, 30, 40];
  private readonly spacings: number[] = [0, 3, -1];
  private readonly decorations: TextDecorationType[] = [
    TextDecorationType.Underline, TextDecorationType.Overline, TextDecorationType.LineThrough
  ];
  private readonly names: string[] = ['下划线', '上划线', '删除线'];
  @State heightIndex: number = 0;
  @State spacingIndex: number = 0;
  @State decorationIndex: number = 0;

  build() {
    Scroll() {
      SamplePage({
        title: '行高、字距和装饰线',
        hint: '三个文本框分别演示行高、字符间距和装饰线。每次调整一个属性，观察两行文字的变化。'
      }) {
        TextArea({ text: this.passage })
          .fontSize(16)
          .height(110)
          .lineHeight(this.heights[this.heightIndex])
        Button('行高：' + this.heights[this.heightIndex] + ' fp')
          .onClick(() => {
            this.heightIndex = (this.heightIndex + 1) % this.heights.length;
          })

        TextArea({ text: this.passage })
          .fontSize(16)
          .height(90)
          .letterSpacing(this.spacings[this.spacingIndex])
        Button('字距：' + this.spacings[this.spacingIndex] + ' fp')
          .onClick(() => {
            this.spacingIndex = (this.spacingIndex + 1) % this.spacings.length;
          })

        TextArea({ text: this.passage })
          .fontSize(20)
          .height(100)
          .decoration({
            type: this.decorations[this.decorationIndex],
            color: Color.Red,
            style: TextDecorationStyle.WAVY
          })
        Button(this.names[this.decorationIndex])
          .onClick(() => {
            this.decorationIndex = (this.decorationIndex + 1) % this.decorations.length;
          })
      }
    }
    .align(Alignment.TopStart)
  }
}
