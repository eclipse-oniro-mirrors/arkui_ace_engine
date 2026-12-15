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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringTextStyle.ets.
import { LengthMetrics } from '@kit.ArkUI';
import { ProofEditor, ProofRange } from './ProofEditor';

@Component
export struct SelectionType {
  @State private draft: string = '展览手记\n城市转角有一座旧邮局。';
  @State private revision: number = 0;
  @State private sizeFp: number = 22;
  @State private bold: boolean = true;
  @State private italic: boolean = false;

  private format(value: string, range: ProofRange): StyledString {
    const result = new MutableStyledString(value);
    if (range.end > range.start) {
      result.setStyle({
        start: range.start,
        length: range.end - range.start,
        styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({
          fontSize: LengthMetrics.fp(this.sizeFp),
          fontWeight: this.bold ? FontWeight.Bold : FontWeight.Normal,
          fontStyle: this.italic ? FontStyle.Italic : FontStyle.Normal
        })
      });
    }
    return result;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Text('字号（fp） ' + this.sizeFp)
      Slider({ value: this.sizeFp, min: 12, max: 36, step: 2 })
        .accessibilityText('字号（fp）')
        .onChange((value: number) => {
          this.sizeFp = value;
          this.revision++;
        })
      Toggle({ type: ToggleType.Button, isOn: this.bold }) {
        Text('粗体')
      }
      .onChange((checked: boolean) => {
        this.bold = checked;
        this.revision++;
      })
      Toggle({ type: ToggleType.Button, isOn: this.italic }) {
        Text('斜体')
      }
      .onChange((checked: boolean) => {
        this.italic = checked;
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
      instruction: '选中文字调整字重和字号，收起选区后观察全文。',
      format: (value: string, range: ProofRange) => this.format(value, range)
    }) {
      this.controls()
    }
  }
}
