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

// TextArea API 参考 · 示例 2
@Entry
@Component
struct CharacterCounter {
  private readonly limit: number = 8;
  private readonly thresholds: number[] = [1, 50, 100];
  @State thresholdIndex: number = 1;
  @State highlight: boolean = true;
  @State visible: boolean = true;
  @State text: string = '';

  build() {
    Scroll() {
      SamplePage({
        title: '字符上限与计数器',
        hint: '输入八个字符，观察计数器何时出现。达到上限后继续输入可查看边框效果。'
      }) {
        TextArea({ text: this.text, placeholder: '填写简短标题' })
          .height(100)
          .maxLength(this.limit)
          .showCounter(this.visible, {
            thresholdPercentage: this.thresholds[this.thresholdIndex],
            highlightBorder: this.highlight
          })
          .onChange((value: string) => {
            this.text = value;
          })

        Button('显示阈值 ' + this.thresholds[this.thresholdIndex] + '%')
          .onClick(() => {
            this.thresholdIndex = (this.thresholdIndex + 1) % this.thresholds.length;
          })
        Row({ space: 8 }) {
          Text('显示计数器')
          Toggle({ type: ToggleType.Switch, isOn: this.visible })
            .onChange((on: boolean) => {
              this.visible = on;
            })
        }
        Row({ space: 8 }) {
          Text('达到上限时高亮边框')
          Toggle({ type: ToggleType.Switch, isOn: this.highlight })
            .onChange((on: boolean) => {
              this.highlight = on;
            })
        }
        Button('清空标题')
          .enabled(this.text.length > 0)
          .onClick(() => {
            this.text = '';
          })
      }
    }
    .align(Alignment.TopStart)
  }
}
