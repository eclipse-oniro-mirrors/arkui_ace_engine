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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringLetterSpacingStyle.ets.
import { LengthMetrics } from '@kit.ArkUI';
import { ProofEditor, ProofRange } from './ProofEditor';

@Component
export struct TrackingProof {
  @State private draft: string = '站台 Platform B12\n列车 Train 302 即将进站。';
  @State private revision: number = 0;
  @State private target: number = 0;
  @State private spacing: number = 3;

  private format(value: string, range: ProofRange): StyledString {
    const result = new MutableStyledString(value);
    const pattern = this.target === 0 ? /[A-Za-z]/ : /[0-9]/;
    let pos = this.target === 2 ? range.start : 0;
    const end = this.target === 2 ? range.end : value.length;
    while (pos < end) {
      if (this.target !== 2 && !pattern.test(value.charAt(pos))) {
        pos++;
        continue;
      }
      const start = pos;
      while (pos < end && (this.target === 2 || pattern.test(value.charAt(pos)))) {
        pos++;
      }
      result.setStyle({
        start: start,
        length: pos - start,
        styledKey: StyledStringKey.LETTER_SPACING,
        styledValue: new LetterSpacingStyle(LengthMetrics.vp(this.spacing))
      });
    }
    return result;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Flex({ wrap: FlexWrap.Wrap }) {
        ForEach(['英文', '数字', '选区'], (option: string, index: number) => {
          Button(option, { type: ButtonType.Normal })
            .enabled(this.target !== index)
            .margin(4)
            .onClick(() => {
              this.target = index;
              this.revision++;
            })
        }, (option: string) => option)
      }
      Text('字距（vp） ' + this.spacing)
      Slider({ value: this.spacing, min: 0, max: 8, step: 1 })
        .accessibilityText('字距（vp）')
        .onChange((value: number) => {
          this.spacing = value;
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
      instruction: '选择英文、数字或选区，调整相应字符的字距。',
      format: (value: string, range: ProofRange) => this.format(value, range)
    }) {
      this.controls()
    }
  }
}
