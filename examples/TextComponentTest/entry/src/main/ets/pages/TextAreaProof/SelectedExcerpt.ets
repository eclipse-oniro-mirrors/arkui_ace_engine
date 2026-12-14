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
import { LengthMetrics } from '@kit.ArkUI';
import { ProofEditor, ProofRange } from './ProofEditor';

@Component
export struct SelectedExcerpt {
  @State private draft: string = '在海边的第二天。\n我们看到了迁徙的鸟群。\n它们飞过防波堤。';
  @State private revision: number = 0;
  @State private sourceName: string = '海岸笔记';
  @State private numbered: boolean = true;
  @State private quotes: boolean = true;

  private format(value: string, range: ProofRange): StyledString {
    if (!value.length) {
      return new StyledString('');
    }
    const selected = value.slice(range.start, range.end);
    const quote = this.quotes ? '“' + selected + '”' : selected;
    const result = new MutableStyledString(quote);
    const paragraph = value.slice(0, range.start).split('\n').length;
    const details: string[] = [];
    if (this.sourceName.trim().length) {
      details.push(this.sourceName.trim());
    }
    if (this.numbered) {
      details.push('第 ' + paragraph + ' 段');
    }
    if (details.length) {
      const credit = new MutableStyledString('\n— ' + details.join(' · '));
      credit.setStyle({
        start: 1, length: credit.length - 1, styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({ fontSize: LengthMetrics.fp(14), fontStyle: FontStyle.Italic })
      });
      result.appendStyledString(credit);
    }
    return result;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      TextInput({ text: this.sourceName, placeholder: '出处' })
        .accessibilityText('出处')
        .onChange((value: string) => {
          this.sourceName = value;
          this.revision++;
        })
      Toggle({ type: ToggleType.Button, isOn: this.numbered }) {
        Text('显示段落编号')
      }
      .onChange((checked: boolean) => {
        this.numbered = checked;
        this.revision++;
      })
      Toggle({ type: ToggleType.Button, isOn: this.quotes }) {
        Text('使用引号')
      }
      .onChange((checked: boolean) => {
        this.quotes = checked;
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
      instruction: '选中草稿中的一段生成摘录，按需附上出处和段落编号。',
      format: (value: string, range: ProofRange) => this.format(value, range)
    }) {
      this.controls()
    }
  }
}
