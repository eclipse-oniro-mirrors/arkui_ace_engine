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
export struct OutlineProof {
  @State private draft: string = '# 城市游记\n街区采访\n## 路线\n### 第一站';
  @State private revision: number = 0;
  @State private depth: number = 3;
  @State private stepVp: number = 12;

  private format(value: string): StyledString {
    const outline = new MutableStyledString('');
    for (const line of value.split('\n')) {
      const match = /^(#{1,3})\s+(.+)$/.exec(line);
      if (!match || match[1].length > this.depth) {
        continue;
      }
      const level = match[1].length;
      const heading = new MutableStyledString(match[2]);
      heading.setStyle({
        start: 0, length: heading.length,
        styledKey: StyledStringKey.PARAGRAPH_STYLE,
        styledValue: new ParagraphStyle({ textIndent: LengthMetrics.vp((level - 1) * this.stepVp) })
      });
      heading.setStyle({
        start: 0, length: heading.length,
        styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({
          fontSize: LengthMetrics.fp(26 - 3 * level),
          fontWeight: level === 1 ? FontWeight.Bold : FontWeight.Medium
        })
      });
      if (outline.length) {
        outline.appendStyledString(new StyledString('\n'));
      }
      outline.appendStyledString(heading);
    }
    return outline;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Text('展示到第几级 ' + this.depth)
      Slider({ value: this.depth, min: 1, max: 3, step: 1 })
        .accessibilityText('展示到第几级')
        .onChange((value: number) => {
          this.depth = value;
          this.revision++;
        })
      Text('每级缩进（vp） ' + this.stepVp)
      Slider({ value: this.stepVp, min: 0, max: 24, step: 2 })
        .accessibilityText('每级缩进（vp）')
        .onChange((value: number) => {
          this.stepVp = value;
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
      instruction: '用一到三级井号标记标题，按所选层级提取草稿大纲。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
