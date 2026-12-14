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
import { ProofEditor } from './ProofEditor';

@Component
export struct InlineTerms {
  @State private draft: string = '通过[镜头]调节景深。\n使用[快门]记录运动。';
  @State private revision: number = 0;
  @State private brackets: boolean = false;
  @State private markStyle: number = 0;

  private format(value: string): StyledString {
    const result = new MutableStyledString('');
    let pos = 0;
    while (pos < value.length) {
      const open = value.indexOf('[', pos);
      const close = open < 0 ? -1 : value.indexOf(']', open + 1);
      if (close < 0) {
        result.appendStyledString(new StyledString(value.slice(pos)));
        break;
      }
      result.appendStyledString(new StyledString(value.slice(pos, open)));
      const token = this.brackets ? value.slice(open, close + 1) : value.slice(open + 1, close);
      const styled = new MutableStyledString(token);
      if (token.length && this.markStyle !== 1) {
        styled.setStyle({
          start: 0, length: token.length, styledKey: StyledStringKey.FONT,
          styledValue: new TextStyle({ fontWeight: FontWeight.Bold })
        });
      }
      if (token.length && this.markStyle !== 0) {
        styled.setStyle({
          start: 0, length: token.length, styledKey: StyledStringKey.DECORATION,
          styledValue: new DecorationStyle({ type: TextDecorationType.Underline })
        });
      }
      result.appendStyledString(styled);
      pos = close + 1;
    }
    return result;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Toggle({ type: ToggleType.Button, isOn: this.brackets }) {
        Text('保留方括号')
      }
      .onChange((checked: boolean) => {
        this.brackets = checked;
        this.revision++;
      })
      Flex({ wrap: FlexWrap.Wrap }) {
        ForEach(['粗体', '下划线', '粗体及下划线'], (option: string, index: number) => {
          Button(option, { type: ButtonType.Normal })
            .enabled(this.markStyle !== index)
            .margin(4)
            .onClick(() => {
              this.markStyle = index;
              this.revision++;
            })
        }, (option: string) => option)
      }
    }
    .width('100%')
    .alignItems(HorizontalAlign.Start)
  }

  build() {
    ProofEditor({
      draft: $draft,
      revision: this.revision,
      instruction: '使用方括号标记术语，可保留括号或仅突出术语正文。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
