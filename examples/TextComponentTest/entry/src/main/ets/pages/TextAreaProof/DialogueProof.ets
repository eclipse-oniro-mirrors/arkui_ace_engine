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
import { ProofEditor } from './ProofEditor';

@Component
export struct DialogueProof {
  @State private draft: string = '甲：带上地图了吗？\n乙：在背包里。\n甲：那就出发。';
  @State private revision: number = 0;
  @State private speaker: string = '甲';
  @State private emphasis: number = 0;
  @State private dim: boolean = false;

  private format(value: string): StyledString {
    const text = new MutableStyledString(value);
    let offset = 0;
    for (const line of value.split('\n')) {
      const colon = line.search(/[:：]/);
      if (colon > 0) {
        const name = line.slice(0, colon).trim();
        if (!this.speaker.trim() || name === this.speaker.trim()) {
          const length = this.emphasis === 0 ? colon : line.length;
          text.setStyle({
            start: offset, length: length,
            styledKey: StyledStringKey.FONT,
            styledValue: new TextStyle({ fontColor: Color.Blue, fontWeight: FontWeight.Bold })
          });
        } else if (this.dim) {
          text.setStyle({
            start: offset, length: line.length,
            styledKey: StyledStringKey.FONT, styledValue: new TextStyle({ fontColor: Color.Gray })
          });
        }
      }
      offset += line.length + 1;
    }
    return text;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      TextInput({ text: this.speaker, placeholder: '突出角色（留空代表所有角色）' })
        .accessibilityText('突出角色（留空代表所有角色）')
        .onChange((value: string) => {
          this.speaker = value;
          this.revision++;
        })
      Flex({ wrap: FlexWrap.Wrap }) {
        ForEach(['突出角色名', '突出整句'], (option: string, index: number) => {
          Button(option, { type: ButtonType.Normal })
            .enabled(this.emphasis !== index)
            .margin(4)
            .onClick(() => {
              this.emphasis = index;
              this.revision++;
            })
        }, (option: string) => option)
      }
      Toggle({ type: ToggleType.Button, isOn: this.dim }) {
        Text('其余对白淡化')
      }
      .onChange((checked: boolean) => {
        this.dim = checked;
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
      instruction: '以角色名和冒号区分对白，单独突出某位发言者或所有角色名。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
