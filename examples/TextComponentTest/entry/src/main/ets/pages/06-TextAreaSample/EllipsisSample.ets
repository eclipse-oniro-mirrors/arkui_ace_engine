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

// TextArea API 参考 · 示例 15
@Entry
@Component
struct EllipsisSample {
  private controller: TextAreaController = new TextAreaController();
  private readonly positions: EllipsisMode[] = [EllipsisMode.END, EllipsisMode.START, EllipsisMode.CENTER];
  private readonly names: string[] = ['行尾', '行首', '行中'];
  @State positionIndex: number = 0;
  @State maxRows: number = 1;
  @State ellipsis: boolean = true;
  @State inlineStyle: boolean = false;
  @State passage: string =
    '从起点出发，沿林间小径上坡，经过石桥和观景亭，最后在山顶集合。' +
    'From the trailhead, follow the marked path past the stone bridge to the summit.';

  build() {
    Scroll() {
      SamplePage({
        title: '非编辑态的文本省略',
        hint: '点入文本框可编辑全文。结束编辑后切换省略位置、行数或裁剪方式，观察超长段落。'
      }) {
        TextArea({ text: this.passage, controller: this.controller })
          .width('80%')
          .style(this.inlineStyle ? TextContentStyle.INLINE : TextContentStyle.DEFAULT)
          .fontSize(22)
          .maxLines(this.maxRows)
          .textOverflow(this.ellipsis ? TextOverflow.Ellipsis : TextOverflow.Clip)
          .ellipsisMode(this.positions[this.positionIndex])
          .onChange((value: string) => {
            this.passage = value;
          })
        Button('结束编辑')
          .onClick(() => {
            this.controller.stopEditing();
          })

        Row({ space: 8 }) {
          Text('使用省略号')
          Toggle({ type: ToggleType.Switch, isOn: this.ellipsis })
            .onChange((on: boolean) => {
              this.ellipsis = on;
            })
        }
        Row({ space: 8 }) {
          Text('使用内联样式')
          Toggle({ type: ToggleType.Switch, isOn: this.inlineStyle })
            .onChange((on: boolean) => {
              this.inlineStyle = on;
            })
        }
        Button('省略位置：' + this.names[this.positionIndex])
          .enabled(this.ellipsis)
          .onClick(() => {
            this.positionIndex = (this.positionIndex + 1) % this.positions.length;
          })
        Button('最多显示 ' + this.maxRows + ' 行')
          .onClick(() => {
            this.maxRows = this.maxRows % 3 + 1;
          })
      }
    }
    .align(Alignment.TopStart)
  }
}
