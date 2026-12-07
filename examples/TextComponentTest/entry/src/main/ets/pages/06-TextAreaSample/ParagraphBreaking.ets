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

// TextArea API 参考 · 示例 12
@Entry
@Component
struct ParagraphBreaking {
  private readonly strategies: LineBreakStrategy[] = [
    LineBreakStrategy.GREEDY, LineBreakStrategy.HIGH_QUALITY, LineBreakStrategy.BALANCED
  ];
  private readonly labels: string[] = ['GREEDY', 'HIGH_QUALITY', 'BALANCED'];
  @State index: number = 0;
  @State widthPercent: number = 85;
  @State passage: string =
    'Built-in components and custom components can share a page. ' +
    'A layout with several short words and a few longer expressions makes the line endings easier to compare.';

  build() {
    Scroll() {
      SamplePage({
        title: '段落折行策略',
        hint: '对同一段文字切换折行策略和文本宽度，观察各行的长度。'
      }) {
        TextArea({ text: this.passage })
          .width(this.widthPercent + '%')
          .fontSize(18)
          .lineBreakStrategy(this.strategies[this.index])
          .onChange((value: string) => {
            this.passage = value;
          })

        Text('文本框宽度：' + this.widthPercent + '%')
        Slider({ value: this.widthPercent, min: 50, max: 100, step: 5 })
          .width('100%')
          .onChange((value: number) => {
            this.widthPercent = value;
          })
        Text('当前策略：' + this.labels[this.index])
        ForEach(this.labels, (label: string, index: number) => {
          Button(label)
            .enabled(index !== this.index)
            .onClick(() => {
              this.index = index;
            })
        }, (label: string) => label)
      }
    }
    .align(Alignment.TopStart)
  }
}
