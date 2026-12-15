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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringBaselineOffsetStyle.ets.
import { LengthMetrics } from '@kit.ArkUI';
import { ProofEditor } from './ProofEditor';

@Component
export struct FormulaNotes {
  @State private draft: string = '水 H_2O\n面积 12 m^2\n体积 8 m^3';
  @State private revision: number = 0;
  @State private shift: number = 6;
  @State private sizeFp: number = 14;

  private format(value: string): StyledString {
    const proof = new MutableStyledString('');
    let i = 0;
    while (i < value.length) {
      const marker = value.charAt(i);
      let end = i + 1;
      if (marker === '^' || marker === '_') {
        while (end < value.length && /[0-9]/.test(value.charAt(end))) {
          end++;
        }
      }
      if (end === i + 1) {
        const next = value.slice(i + 1).search(/[\^_]/);
        const stop = next < 0 ? value.length : i + 1 + next;
        proof.appendStyledString(new StyledString(value.slice(i, stop)));
        i = stop;
        continue;
      }
      const digits = new MutableStyledString(value.slice(i + 1, end));
      digits.setStyle({
        start: 0, length: digits.length, styledKey: StyledStringKey.BASELINE_OFFSET,
        styledValue: new BaselineOffsetStyle(LengthMetrics.vp(marker === '^' ? this.shift : -this.shift))
      });
      digits.setStyle({
        start: 0, length: digits.length, styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({ fontSize: LengthMetrics.fp(this.sizeFp) })
      });
      proof.appendStyledString(digits);
      i = end;
    }
    return proof;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Text('基线位移（vp） ' + this.shift)
      Slider({ value: this.shift, min: 2, max: 12, step: 1 })
        .accessibilityText('基线位移（vp）')
        .onChange((value: number) => {
          this.shift = value;
          this.revision++;
        })
      Text('数字字号（fp） ' + this.sizeFp)
      Slider({ value: this.sizeFp, min: 10, max: 20, step: 1 })
        .accessibilityText('数字字号（fp）')
        .onChange((value: number) => {
          this.sizeFp = value;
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
      instruction: '在草稿中用 ^ 或 _ 标记后续数字，比较上标与下标。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
