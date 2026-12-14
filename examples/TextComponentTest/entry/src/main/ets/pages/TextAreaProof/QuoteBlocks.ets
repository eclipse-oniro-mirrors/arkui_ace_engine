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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringParagraphStyle.ets.
import { LengthMetrics } from '@kit.ArkUI';
import { ProofEditor } from './ProofEditor';

@Component
export struct QuoteBlocks {
  @State private draft: string = '现场记录\n> 今天的风来自北方。\n这是记录者的补充。';
  @State private revision: number = 0;
  @State private indent: number = 18;
  @State private palette: number = 0;
  @State private italic: boolean = true;

  private format(value: string): StyledString {
    const proof = new MutableStyledString('');
    const lines = value.split('\n');
    for (let index = 0; index < lines.length; index++) {
      const line = lines[index];
      const quoted = line.startsWith('>');
      const body = quoted ? line.slice(1).trimStart() : line;
      const piece = new MutableStyledString(body);
      if (quoted && piece.length) {
        const colors: Color[] = [Color.Blue, Color.Green, Color.Gray];
        piece.setStyle({
          start: 0, length: piece.length, styledKey: StyledStringKey.FONT,
          styledValue: new TextStyle({
            fontColor: colors[this.palette],
            fontStyle: this.italic ? FontStyle.Italic : FontStyle.Normal
          })
        });
        piece.setStyle({
          start: 0, length: piece.length, styledKey: StyledStringKey.PARAGRAPH_STYLE,
          styledValue: new ParagraphStyle({ textIndent: LengthMetrics.vp(this.indent) })
        });
      }
      proof.appendStyledString(piece);
      if (index + 1 < lines.length) {
        proof.appendStyledString(new StyledString('\n'));
      }
    }
    return proof;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Text('引用缩进（vp） ' + this.indent)
      Slider({ value: this.indent, min: 0, max: 36, step: 2 })
        .accessibilityText('引用缩进（vp）')
        .onChange((value: number) => {
          this.indent = value;
          this.revision++;
        })
      Flex({ wrap: FlexWrap.Wrap }) {
        ForEach(['蓝色', '绿色', '灰色'], (option: string, index: number) => {
          Button(option, { type: ButtonType.Normal })
            .enabled(this.palette !== index)
            .margin(4)
            .onClick(() => {
              this.palette = index;
              this.revision++;
            })
        }, (option: string) => option)
      }
      Toggle({ type: ToggleType.Button, isOn: this.italic }) {
        Text('使用斜体')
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
      instruction: '在行首输入 > 标记引用，选择引用的缩进和颜色。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
