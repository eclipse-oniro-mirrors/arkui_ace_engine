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

// TextArea API 参考 · barState、onContentScroll
@Entry
@Component
struct ScrollingContent {
  private readonly passage: string = [
    '路线记录', '08:00 在车站集合', '08:30 抵达步道入口', '09:10 经过第一座桥',
    '09:50 林中休息', '10:30 登上观景台', '11:20 沿山脊继续前行', '12:00 午餐',
    '13:00 离开营地', '14:00 回到步道入口'
  ].join('\n');
  private readonly bars: BarState[] = [BarState.Auto, BarState.On, BarState.Off];
  private readonly labels: string[] = ['Auto', 'On', 'Off'];
  @State mode: number = 0;
  @State tall: boolean = false;
  @State offsetX: number = 0;
  @State offsetY: number = 0;

  build() {
    Scroll() {
      SamplePage({
        title: '文本滚动与偏移',
        hint: '在文本框内上下拖动，读取内容偏移量。调整文本框高度后再次滚动，比较可视范围。'
      }) {
        TextArea({ text: this.passage })
          .height(this.tall ? 210 : 116)
          .fontSize(20)
          .lineHeight(32)
          .barState(this.bars[this.mode])
          .enableKeyboardOnFocus(false)
          .onContentScroll((x: number, y: number) => {
            this.offsetX = x;
            this.offsetY = y;
          })

        Text('水平偏移：' + this.offsetX.toFixed(1))
        Text('垂直偏移：' + this.offsetY.toFixed(1))
        Button('滚动条状态：' + this.labels[this.mode])
          .onClick(() => {
            this.mode = (this.mode + 1) % this.bars.length;
          })
        Row({ space: 8 }) {
          Text('增大可视高度')
          Toggle({ type: ToggleType.Switch, isOn: this.tall })
            .onChange((on: boolean) => {
              this.tall = on;
            })
        }
      }
    }
    .align(Alignment.TopStart)
  }
}
