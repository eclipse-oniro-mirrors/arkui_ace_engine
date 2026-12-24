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
import { SymbolGlyphWorkflowSample } from './SymbolGlyphWorkflowSample';
import { SymbolSpanWorkflowSample } from './SymbolSpanWorkflowSample';
import { MarqueeWorkflowSample } from './MarqueeWorkflowSample';
import { HyperlinkWorkflowSample } from './HyperlinkWorkflowSample';

@Entry
@Preview
@Component
struct SymbolAndLinkWorkflows {
  @State selected: number = 0;
  @State session: number = 0;

  build() {
    Column({ space: 10 }) {
      SampleNote({
        title: '符号、公告与链接工作流示例',
        detail: '选择组件体验应用工作流；每页模拟一个常见页面片段并提供状态反馈与重置操作。'
      })
      SampleChoices({
        title: '组件',
        options: ['SymbolGlyph', 'SymbolSpan', 'Marquee', 'Hyperlink'],
        selected: this.selected,
        onSelect: (index: number) => {
          this.selected = index;
        }
      })
      ForEach([this.session], (session: number) => {
        Column() {
          if (this.selected === 0) {
            SymbolGlyphWorkflowSample()
              .layoutWeight(1)
          } else if (this.selected === 1) {
            SymbolSpanWorkflowSample()
              .layoutWeight(1)
          } else if (this.selected === 2) {
            MarqueeWorkflowSample()
              .layoutWeight(1)
          } else {
            HyperlinkWorkflowSample()
              .layoutWeight(1)
          }
        }
        .width('100%')
        .layoutWeight(1)
      }, (session: number) => session.toString())
      Row({ space: 12 }) {
        Text('切换组件后恢复该页初始状态')
          .fontSize(12)
          .fontColor('#64748B')
          .layoutWeight(1)
        Button('重建当前页')
          .fontSize(13)
          .onClick(() => {
            this.session++;
          })
      }
      .width('100%')
    }
    .width('100%')
    .height('100%')
    .padding(12)
    .backgroundColor(Color.White)
  }
}
