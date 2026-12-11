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

import { SamplePage } from './SamplePage';

// TextArea API 参考 · textAlign、direction
@Entry
@Component
struct DirectionalAlignment {
  private readonly alignment: TextAlign[] = [TextAlign.Start, TextAlign.Center, TextAlign.End];
  private readonly labels: string[] = ['Start', 'Center', 'End'];
  @State mode: number = 0;
  @State rtl: boolean = false;

  @Builder
  paragraph(label: string, passage: string) {
    Text(label)
    TextArea({ text: passage })
      .width('100%')
      .height(90)
      .fontSize(20)
      .direction(this.rtl ? Direction.Rtl : Direction.Ltr)
      .textAlign(this.alignment[this.mode])
  }

  build() {
    Scroll() {
      SamplePage({
        title: '书写方向与段落对齐',
        hint: '在左至右和右至左的布局方向间切换，比较 Start、Center、End 三种对齐方式。'
      }) {
        Row({ space: 8 }) {
          Text('从右至左布局')
          Toggle({ type: ToggleType.Switch, isOn: this.rtl })
            .onChange((on: boolean) => {
              this.rtl = on;
            })
        }
        Button('段落对齐：' + this.labels[this.mode])
          .onClick(() => {
            this.mode = (this.mode + 1) % this.alignment.length;
          })

        this.paragraph('中文', '第一站\n第二站')
        this.paragraph('阿拉伯语', 'المحطة الأولى\nالمحطة الثانية')
        this.paragraph('混合文字', 'Station 1 المحطة الأولى\n第二站 Station 2')
      }
    }
    .align(Alignment.TopStart)
  }
}
