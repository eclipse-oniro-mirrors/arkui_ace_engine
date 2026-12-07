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

import { LengthMetrics } from '@kit.ArkUI';
import { SamplePage } from './SamplePage';

// TextArea API 参考 · 示例 10
@Entry
@Component
struct LineSpacingSample {
  private readonly lines: string = '第一行 First\n第二行 Second\n第三行 Third';
  @State spacing: number = 8;

  @Builder
  measured(label: string, distance: LengthMetrics) {
    Text(label)
    TextArea({ text: this.lines })
      .width('100%')
      .fontSize(16)
      .lineSpacing(distance)
  }

  build() {
    Scroll() {
      SamplePage({
        title: '行间距的度量单位',
        hint: '使用相同的三行文本对照默认行距与显式设置的 px、vp、fp 和 lpx 行距。'
      }) {
        Button('当前间距值：' + this.spacing)
          .onClick(() => {
            this.spacing = this.spacing === 8 ? 16 : 8;
          })

        Text('默认行距')
        TextArea({ text: this.lines })
          .width('100%')
          .fontSize(16)

        this.measured(this.spacing + ' px', LengthMetrics.px(this.spacing))
        this.measured(this.spacing + ' vp', LengthMetrics.vp(this.spacing))
        this.measured(this.spacing + ' fp', LengthMetrics.fp(this.spacing))
        this.measured(this.spacing + ' lpx', LengthMetrics.lpx(this.spacing))
      }
    }
    .align(Alignment.TopStart)
  }
}
