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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringStyle.ets.
import { LengthMetrics } from '@kit.ArkUI';
import { ProofEditor } from './ProofEditor';

@Component
export struct LabelValues {
  @State private draft: string = '日期：十二月\n地点：展览馆\n备注：携带纸笔';
  @State private revision: number = 0;
  @State private delimiter: number = 0;
  @State private labelFp: number = 18;
  @State private bold: boolean = true;

  private format(value: string): StyledString {
    const proof = new MutableStyledString(value);
    const separators: string[] = ['：', ':', '='];
    let offset = 0;
    for (const line of value.split('\n')) {
      const boundary = line.indexOf(separators[this.delimiter]);
      if (boundary > 0) {
        proof.setStyle({
          start: offset,
          length: boundary,
          styledKey: StyledStringKey.FONT,
          styledValue: new TextStyle({
            fontSize: LengthMetrics.fp(this.labelFp),
            fontWeight: this.bold ? FontWeight.Bold : FontWeight.Normal,
            fontColor: Color.Blue
          })
        });
      }
      offset += line.length + 1;
    }
    return proof;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Flex({ wrap: FlexWrap.Wrap }) {
        ForEach(['中文冒号', '英文冒号', '等号'], (option: string, index: number) => {
          Button(option, { type: ButtonType.Normal })
            .enabled(this.delimiter !== index)
            .margin(4)
            .onClick(() => {
              this.delimiter = index;
              this.revision++;
            })
        }, (option: string) => option)
      }
      Text('标签字号（fp） ' + this.labelFp)
      Slider({ value: this.labelFp, min: 12, max: 28, step: 2 })
        .accessibilityText('标签字号（fp）')
        .onChange((value: number) => {
          this.labelFp = value;
          this.revision++;
        })
      Toggle({ type: ToggleType.Button, isOn: this.bold }) {
        Text('标签加粗')
      }
      .onChange((checked: boolean) => {
        this.bold = checked;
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
      instruction: '每行用分隔符隔开标签和值。切换分隔符，观察未匹配行的显示。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
