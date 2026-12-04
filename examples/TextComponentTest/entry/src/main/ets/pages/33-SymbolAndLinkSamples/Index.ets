/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

import { SampleChoices, SampleNote } from './SampleControls';
import { SymbolGlyphSample } from './SymbolGlyphSample';
import { SymbolSpanSample } from './SymbolSpanSample';
import { MarqueeSample } from './MarqueeSample';
import { HyperlinkSample } from './HyperlinkSample';

@Entry
@Preview
@Component
struct SymbolAndLinkSamples {
  @State selected: number = 0;

  build() {
    Column({ space: 12 }) {
      SampleNote({
        title: '符号、跑马灯与超链接示例',
        detail: '选择组件，调整参数并观察效果。每个页面提供重置按钮。'
      })
      SampleChoices({
        title: '组件',
        options: ['SymbolGlyph', 'SymbolSpan', 'Marquee', 'Hyperlink'],
        selected: this.selected,
        onSelect: (index: number) => {
          this.selected = index;
        }
      })
      if (this.selected === 0) {
        SymbolGlyphSample()
          .layoutWeight(1)
      } else if (this.selected === 1) {
        SymbolSpanSample()
          .layoutWeight(1)
      } else if (this.selected === 2) {
        MarqueeSample()
          .layoutWeight(1)
      } else {
        HyperlinkSample()
          .layoutWeight(1)
      }
    }
    .width('100%')
    .height('100%')
    .padding(12)
    .backgroundColor(Color.White)
  }
}
