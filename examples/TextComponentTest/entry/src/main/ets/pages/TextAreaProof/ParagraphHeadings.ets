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
export struct ParagraphHeadings {
  @State private draft: string = '秋季读书会\n本周一起阅读一篇短文。\n带上你喜欢的段落。';
  @State private revision: number = 0;
  @State private headingFp: number = 26;
  @State private indentVp: number = 18;
  @State private center: boolean = true;

  private format(value: string): StyledString {
    const text = new MutableStyledString(value);
    const nextLine = value.indexOf('\n');
    const titleLength = nextLine < 0 ? value.length : nextLine;
    if (titleLength > 0) {
      text.setStyle({
        start: 0,
        length: titleLength,
        styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({ fontSize: LengthMetrics.fp(this.headingFp), fontWeight: FontWeight.Bold })
      });
      text.setStyle({
        start: 0,
        length: titleLength,
        styledKey: StyledStringKey.PARAGRAPH_STYLE,
        styledValue: new ParagraphStyle({ textAlign: this.center ? TextAlign.Center : TextAlign.Start })
      });
    }
    const body = titleLength + 1;
    if (body < value.length) {
      text.setStyle({
        start: body,
        length: value.length - body,
        styledKey: StyledStringKey.PARAGRAPH_STYLE,
        styledValue: new ParagraphStyle({ textIndent: LengthMetrics.vp(this.indentVp) })
      });
    }
    return text;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Text('标题字号 ' + this.headingFp)
      Slider({ value: this.headingFp, min: 16, max: 36, step: 2 })
        .accessibilityText('标题字号')
        .onChange((value: number) => {
          this.headingFp = value;
          this.revision++;
        })
      Text('正文缩进（vp） ' + this.indentVp)
      Slider({ value: this.indentVp, min: 0, max: 32, step: 2 })
        .accessibilityText('正文缩进（vp）')
        .onChange((value: number) => {
          this.indentVp = value;
          this.revision++;
        })
      Toggle({ type: ToggleType.Button, isOn: this.center }) {
        Text('标题居中')
      }
      .onChange((checked: boolean) => {
        this.center = checked;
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
      instruction: '把第一行作为标题，其余段落按正文缩进。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
