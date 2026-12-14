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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringParagraphStyleOne.ets.
import { LengthMetrics } from '@kit.ArkUI';
import { ProofEditor } from './ProofEditor';

@Component
export struct PairedLines {
  @State private draft: string = 'The river is wide.\n河面开阔。\n\nThe boat is quiet.\n小舟无声。';
  @State private revision: number = 0;
  @State private language: number = 0;
  @State private translationFp: number = 16;

  private format(value: string): StyledString {
    const result = new MutableStyledString('');
    let original = true;
    let paragraphBreak = false;
    for (const line of value.split('\n')) {
      if (!line.trim()) {
        original = true;
        paragraphBreak = true;
        continue;
      }
      const show = this.language === 0 || (original ? this.language === 1 : this.language === 2);
      if (show) {
        if (result.length) {
          result.appendStyledString(new StyledString(paragraphBreak ? '\n\n' : '\n'));
        }
        paragraphBreak = false;
        const part = new MutableStyledString(line);
        part.setStyle({
          start: 0, length: part.length, styledKey: StyledStringKey.FONT,
          styledValue: new TextStyle({
            fontWeight: original ? FontWeight.Bold : FontWeight.Normal,
            fontSize: LengthMetrics.fp(original ? 20 : this.translationFp)
          })
        });
        result.appendStyledString(part);
      }
      original = !original;
    }
    return result;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Flex({ wrap: FlexWrap.Wrap }) {
        ForEach(['双语', '仅原文', '仅译文'], (option: string, index: number) => {
          Button(option, { type: ButtonType.Normal })
            .enabled(this.language !== index)
            .margin(4)
            .onClick(() => {
              this.language = index;
              this.revision++;
            })
        }, (option: string) => option)
      }
      Text('译文字号（fp） ' + this.translationFp)
      Slider({ value: this.translationFp, min: 12, max: 26, step: 1 })
        .accessibilityText('译文字号（fp）')
        .onChange((value: number) => {
          this.translationFp = value;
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
      instruction: '交替输入原文和译文，切换双语或单语预览。空白行开始新的一组。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
