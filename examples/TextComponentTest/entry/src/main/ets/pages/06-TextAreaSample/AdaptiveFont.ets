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

// TextArea API 参考 · 示例 9
@Entry
@Component
struct AdaptiveFont {
  private readonly passage: string =
    'The same text is measured with three different priorities. 每种策略共用相同的行数和字号范围。';
  @State compact: boolean = true;
  @State lines: number = 2;

  @Builder
  preview(label: string, policy: TextHeightAdaptivePolicy) {
    Text(label)
    TextArea({ text: this.passage })
      .width('100%')
      .height(this.compact ? 76 : 124)
      .minFontSize(12)
      .maxFontSize(32)
      .maxLines(this.lines)
      .heightAdaptivePolicy(policy)
      .border({ width: 1 })
  }

  build() {
    Scroll() {
      SamplePage({
        title: '受限高度下的字号',
        hint: '三个文本框使用相同内容、字号范围和行数上限。切换高度，对比自适应策略。'
      }) {
        Row({ space: 8 }) {
          Text('限制高度为 76 vp')
          Toggle({ type: ToggleType.Switch, isOn: this.compact })
            .onChange((on: boolean) => {
              this.compact = on;
            })
        }
        Button('最多显示 ' + this.lines + ' 行')
          .onClick(() => {
            this.lines = this.lines === 2 ? 3 : 2;
          })

        this.preview('优先满足最大行数', TextHeightAdaptivePolicy.MAX_LINES_FIRST)
        this.preview('优先满足最小字号', TextHeightAdaptivePolicy.MIN_FONT_SIZE_FIRST)
        this.preview('优先满足布局约束', TextHeightAdaptivePolicy.LAYOUT_CONSTRAINT_FIRST)
      }
    }
    .align(Alignment.TopStart)
  }
}
