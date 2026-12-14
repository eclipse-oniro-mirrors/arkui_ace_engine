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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringLineHeightStyle.ets.
import { LengthMetrics } from '@kit.ArkUI';
import { ProofEditor } from './ProofEditor';

@Component
export struct LineRhythm {
  @State private draft: string = '周五\n工作坊结束后，我们沿着河堤散步，记录沿途的声音。';
  @State private revision: number = 0;
  @State private threshold: number = 12;
  @State private shortLine: number = 24;
  @State private longLine: number = 36;

  private format(value: string): StyledString {
    const proof = new MutableStyledString(value);
    let offset = 0;
    for (const line of value.split('\n')) {
      if (line.length > 0) {
        const height = Array.from(line).length >= this.threshold ? this.longLine : this.shortLine;
        proof.setStyle({
          start: offset,
          length: line.length,
          styledKey: StyledStringKey.LINE_HEIGHT,
          styledValue: new LineHeightStyle(LengthMetrics.vp(height))
        });
      }
      offset += line.length + 1;
    }
    return proof;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Text('长段字数分界 ' + this.threshold)
      Slider({ value: this.threshold, min: 4, max: 40, step: 2 })
        .accessibilityText('长段字数分界')
        .onChange((value: number) => {
          this.threshold = value;
          this.revision++;
        })
      Text('短段行高（vp） ' + this.shortLine)
      Slider({ value: this.shortLine, min: 18, max: 44, step: 2 })
        .accessibilityText('短段行高（vp）')
        .onChange((value: number) => {
          this.shortLine = value;
          this.revision++;
        })
      Text('长段行高（vp） ' + this.longLine)
      Slider({ value: this.longLine, min: 18, max: 60, step: 2 })
        .accessibilityText('长段行高（vp）')
        .onChange((value: number) => {
          this.longLine = value;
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
      instruction: '修改长段落和短段落的行高，改变字数分界观察排版。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
