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

// CounterV2 数值文本宽度与步长：
// 1. textWidth：数值文本宽度对比——默认自适应宽度、固定 100vp、设置为 0（按 0 处理）
// 2. step：内联计数器步长 10，onChange 展示按步长的下一次取值
import { CounterV2Type, CounterV2Component } from '@kit.ArkUI';

@Entry
@ComponentV2
struct CounterV2TextWidthStep {
  @Local steppedValue: number = 10;

  build() {
    Scroll() {
      Column() {
        // ---------- 1. textWidth 数值文本宽度对比 ----------
        Text('1. textWidth 数值文本宽度对比')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('textWidth 设置数值文本的宽度：不设置时自适应文本宽度；设置为 100 固定为 100vp；' +
          '设置小于 0 的值按 0 处理。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column({ space: 16 }) {
          Row() {
            Text('自适应宽度')
              .fontSize(13)
              .layoutWeight(1)
            CounterV2Component({
              options: {
                type: CounterV2Type.INLINE,
                inlineOptions: {
                  value: 888,
                  min: 0,
                  max: 999
                }
              }
            })
          }
          .width('100%')

          Row() {
            Text('textWidth: 100')
              .fontSize(13)
              .layoutWeight(1)
            CounterV2Component({
              options: {
                type: CounterV2Type.INLINE,
                inlineOptions: {
                  value: 888,
                  min: 0,
                  max: 999,
                  textWidth: 100
                }
              }
            })
          }
          .width('100%')

          Row() {
            Text('textWidth: 0（按 0 处理）')
              .fontSize(13)
              .layoutWeight(1)
            CounterV2Component({
              options: {
                type: CounterV2Type.INLINE,
                inlineOptions: {
                  value: 888,
                  min: 0,
                  max: 999,
                  textWidth: 0
                }
              }
            })
          }
          .width('100%')
        }
        .backgroundColor('#FFFFFF')
        .borderRadius(8)
        .width('100%')
        .padding(15)

        // ---------- 2. step 步长 ----------
        Text('2. step 步长')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('内联计数器设置 step: 10，每次调节变化 10；当前值通过 onChange 回调同步到页面文本。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column({ space: 16 }) {
          CounterV2Component({
            options: {
              type: CounterV2Type.INLINE,
              inlineOptions: {
                value: this.steppedValue,
                min: 0,
                max: 100,
                step: 10,
                onChange: (value: number) => {
                  this.steppedValue = value;
                }
              }
            }
          })
          Text('步长 10：当前值 ' + this.steppedValue + '，下一次调整后为 ' +
            (this.steppedValue + 10 > 100 ? '边界 100' : this.steppedValue + 10))
            .fontSize(15)
            .width('100%')
        }
        .backgroundColor('#FFFFFF')
        .borderRadius(8)
        .width('100%')
        .padding(15)
      }
      .width('100%')
      .padding({ left: 16, right: 16, bottom: 32 })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F1F3F5')
    .align(Alignment.Top)
  }
}
