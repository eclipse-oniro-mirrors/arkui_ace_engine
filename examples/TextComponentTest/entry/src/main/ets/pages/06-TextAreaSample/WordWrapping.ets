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

// TextArea API 参考 · 示例 5
@Entry
@Component
struct WordWrapping {
  private readonly passage: string =
    'A long place name is Taumatawhakatangihangakoauauotamateaturipukakapikimaungahoronukupokaiwhenuakitanatahu.';
  @State narrow: boolean = true;

  @Builder
  paragraph(label: string, rule: WordBreak) {
    Text(label)
      .fontWeight(FontWeight.Medium)
    TextArea({ text: this.passage })
      .width(this.narrow ? '70%' : '100%')
      .fontSize(16)
      .padding(8)
      .border({ width: 1 })
      .wordBreak(rule)
  }

  build() {
    Scroll() {
      SamplePage({
        title: '长单词的断行',
        hint: '对照三种断行方式。缩窄文本框后，可观察长单词和普通单词在行尾的区别。'
      }) {
        Row({ space: 8 }) {
          Text('窄文本框')
          Toggle({ type: ToggleType.Switch, isOn: this.narrow })
            .onChange((on: boolean) => {
              this.narrow = on;
            })
        }

        this.paragraph('NORMAL', WordBreak.NORMAL)
        this.paragraph('BREAK_ALL', WordBreak.BREAK_ALL)
        this.paragraph('BREAK_WORD', WordBreak.BREAK_WORD)

        Text('中英文混排')
        TextArea({ text: '请在下一站 Taumatawhakatangihanga 下车。' })
          .width(this.narrow ? '70%' : '100%')
          .padding(8)
          .border({ width: 1 })
          .wordBreak(WordBreak.BREAK_WORD)
      }
    }
    .align(Alignment.TopStart)
  }
}
