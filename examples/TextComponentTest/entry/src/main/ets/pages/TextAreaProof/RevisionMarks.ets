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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringDecorationStyle.ets.
import { ProofEditor } from './ProofEditor';

@Component
export struct RevisionMarks {
  @State private draft: string = '周五在~~旧馆~~++新馆++见面。\n请带++草图++。';
  @State private revision: number = 0;
  @State private mode: number = 0;
  @State private bold: boolean = true;

  private format(value: string): StyledString {
    const proof = new MutableStyledString('');
    let cursor = 0;
    while (cursor < value.length) {
      const next = value.slice(cursor).search(/~~|\+\+/);
      if (next < 0) {
        proof.appendStyledString(new StyledString(value.slice(cursor)));
        break;
      }
      const open = cursor + next;
      proof.appendStyledString(new StyledString(value.slice(cursor, open)));
      const marker = value.slice(open, open + 2);
      const close = value.indexOf(marker, open + 2);
      if (close < 0) {
        proof.appendStyledString(new StyledString(value.slice(open)));
        break;
      }
      const insertion = marker === '++';
      const span = new MutableStyledString(value.slice(open + 2, close));
      if (this.mode === 0 && span.length) {
        span.setStyle({
          start: 0, length: span.length, styledKey: StyledStringKey.DECORATION,
          styledValue: new DecorationStyle({
            type: insertion ? TextDecorationType.Underline : TextDecorationType.LineThrough
          })
        });
        if (insertion && this.bold) {
          span.setStyle({
            start: 0, length: span.length, styledKey: StyledStringKey.FONT,
            styledValue: new TextStyle({ fontWeight: FontWeight.Bold })
          });
        }
      }
      if (this.mode === 0 || (this.mode === 1 && insertion) || (this.mode === 2 && !insertion)) {
        proof.appendStyledString(span);
      }
      cursor = close + 2;
    }
    return proof;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Flex({ wrap: FlexWrap.Wrap }) {
        ForEach(['修订稿', '定稿', '原稿'], (option: string, index: number) => {
          Button(option, { type: ButtonType.Normal })
            .enabled(this.mode !== index)
            .margin(4)
            .onClick(() => {
              this.mode = index;
              this.revision++;
            })
        }, (option: string) => option)
      }
      Toggle({ type: ToggleType.Button, isOn: this.bold }) {
        Text('强调新增文字')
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
      instruction: '用 ~~ 标记待删文字，用 ++ 标记新增文字，可对比修订稿与定稿。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
