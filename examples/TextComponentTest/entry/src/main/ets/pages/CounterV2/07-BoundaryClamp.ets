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

// CounterV2 边界约束行为：
// 1. 初始值 value 超过上限，按 max 处理；低于下限，按 min 处理
// 2. step 步长在边界处停止步进
// 3. min 大于 max 时按 max 处理
import { CounterV2Type, CounterV2Component } from '@kit.ArkUI';

@Entry
@ComponentV2
struct CounterV2BoundaryClamp {
  build() {
    Scroll() {
      Column({ space: 20 }) {
        // ---------- 1. 初始值越界钳制 ----------
        Text('1. 初始值越界钳制')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('value 超出 [min, max] 范围时被钳制：150 超上限显示为 max=100；-5 低于下限显示为 min=0。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        CounterV2Component({
          options: {
            type: CounterV2Type.LIST,
            numberOptions: {
              label: 'value=150 超上限',
              value: 150,
              min: 0,
              max: 100
            }
          }
        })

        CounterV2Component({
          options: {
            type: CounterV2Type.LIST,
            numberOptions: {
              label: 'value=-5 低于下限',
              value: -5,
              min: 0,
              max: 100
            }
          }
        })

        // ---------- 2. 步长边界 ----------
        Text('2. 步长在边界停止')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('从 20 开始步长 30：20 → 50 → 80，再增加不会超过 max=100；减少同理不会低于 min=0。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        CounterV2Component({
          options: {
            type: CounterV2Type.COMPACT,
            numberOptions: {
              label: 'step=30 到边界停止',
              value: 20,
              min: 0,
              max: 100,
              step: 30
            }
          }
        })

        // ---------- 3. min 大于 max ----------
        Text('3. min 大于 max')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('min=200 大于 max=100 时按 max 处理，实际有效范围为以 max 为界。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        CounterV2Component({
          options: {
            type: CounterV2Type.INLINE,
            inlineOptions: {
              value: 5,
              min: 200,
              max: 100
            }
          }
        })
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
