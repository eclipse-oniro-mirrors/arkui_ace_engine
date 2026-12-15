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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/CreateApply.ets.
import { ProofEditor, ProofRange } from './ProofEditor';

@Component
export struct ExcerptWindow {
  @State private draft: string = '第一段是背景。\n第二段包含重点。\n第三段给出解释。\n第四段是附注。';
  @State private revision: number = 0;
  @State private before: number = 1;
  @State private after: number = 1;

  private format(value: string, range: ProofRange): StyledString {
    if (!value.length) {
      return new StyledString('');
    }
    const starts: number[] = [0];
    for (let i = 0; i < value.length; i++) {
      if (value.charAt(i) === '\n') {
        starts.push(i + 1);
      }
    }
    let firstLine = 0;
    let lastLine = 0;
    for (let line = 1; line < starts.length; line++) {
      if (starts[line] <= range.start) {
        firstLine = line;
      }
      if (starts[line] < range.end) {
        lastLine = line;
      }
    }
    const from = starts[Math.max(0, firstLine - this.before)];
    const next = lastLine + this.after + 1;
    const to = next < starts.length ? starts[next] - 1 : value.length;
    const context = new MutableStyledString(value.slice(from, to));
    const markedEnd = Math.min(to, range.end);
    if (markedEnd > range.start) {
      context.setStyle({
        start: range.start - from, length: markedEnd - range.start,
        styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({ fontWeight: FontWeight.Bold, fontColor: Color.Blue })
      });
    }
    return context;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Text('前文行数 ' + this.before)
      Slider({ value: this.before, min: 0, max: 4, step: 1 })
        .accessibilityText('前文行数')
        .onChange((value: number) => {
          this.before = value;
          this.revision++;
        })
      Text('后文行数 ' + this.after)
      Slider({ value: this.after, min: 0, max: 4, step: 1 })
        .accessibilityText('后文行数')
        .onChange((value: number) => {
          this.after = value;
          this.revision++;
        })
    }
    .width('100%')
    .alignItems(HorizontalAlign.Start)
  }

  build() {
    ProofEditor({
      draft: $draft,
      revision: this.revision,
      instruction: '选中一个词，调整前后各保留几行，生成带上下文的批注摘录。',
      format: (value: string, range: ProofRange) => this.format(value, range)
    }) {
      this.controls()
    }
  }
}
