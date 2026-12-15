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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringDecorationStyle.ets.
import { ProofEditor } from './ProofEditor';

@Component
export struct SearchMarks {
  @State private draft: string = 'Morning notes\nNotes from the morning walk.\nWrite more notes here.';
  @State private revision: number = 0;
  @State private term: string = 'notes';
  @State private matchCase: boolean = false;
  @State private allMatches: boolean = true;

  private format(value: string): StyledString {
    const marked = new MutableStyledString(value);
    if (!this.term.length) {
      return marked;
    }
    const needle = this.matchCase ? this.term : this.term.toLowerCase();
    // Compare slices of the original text to keep its selection offsets.
    for (let i = 0; i + this.term.length <= value.length; i++) {
      const slice = value.slice(i, i + this.term.length);
      if ((this.matchCase ? slice : slice.toLowerCase()) !== needle) {
        continue;
      }
      marked.setStyle({
        start: i,
        length: this.term.length,
        styledKey: StyledStringKey.DECORATION,
        styledValue: new DecorationStyle({ type: TextDecorationType.Underline, color: Color.Blue })
      });
      if (!this.allMatches) {
        break;
      }
      i += this.term.length - 1;
    }
    return marked;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      TextInput({ text: this.term, placeholder: '查找词' })
        .accessibilityText('查找词')
        .onChange((value: string) => {
          this.term = value;
          this.revision++;
        })
      Toggle({ type: ToggleType.Button, isOn: this.matchCase }) {
        Text('区分大小写')
      }
      .onChange((checked: boolean) => {
        this.matchCase = checked;
        this.revision++;
      })
      Toggle({ type: ToggleType.Button, isOn: this.allMatches }) {
        Text('标记全部匹配')
      }
      .onChange((checked: boolean) => {
        this.allMatches = checked;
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
      instruction: '键入查找词，切换大小写敏感及全部匹配。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
