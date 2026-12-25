/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

// xxx.ets
@Entry
@Component
struct struct_Gauge_12_negativeMinMax {
  build() {
    Column({ space: 15 }) {
      Text('min=-50, max=50, value=0').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 0, min: -50, max: 50 }) {
        Column() {
          Text('0')
            .fontSize(30)
            .fontColor('#ff182431')
            .fontWeight(FontWeight.Medium)
            .textAlign(TextAlign.Center)
            .margin({ top: '30%' })
        }.width('100%').height('100%')
      }
      .startAngle(225)
      .endAngle(135)
      .colors([[new LinearGradient([{ color: '#deb6fb', offset: 0 }, { color: '#ac49f5', offset: 1 }]), 5],
        [new LinearGradient([{ color: '#bbb7fc', offset: 0 }, { color: '#564af7', offset: 1 }]), 5]])
      .width('70%')
      .height('50%')
      .strokeWidth(18)
      .padding(18)

      Text('min=-100, max=0, value=-30').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: -30, min: -100, max: 0 }) {
        Column() {
          Text('-30')
            .fontSize(30)
            .fontColor('#ff182431')
            .fontWeight(FontWeight.Medium)
            .textAlign(TextAlign.Center)
            .margin({ top: '30%' })
        }.width('100%').height('100%')
      }
      .startAngle(210)
      .endAngle(150)
      .colors(new LinearGradient([{ color: '#e84026', offset: 0 },
        { color: '#f7ce00', offset: 0.5 },
        { color: '#64bb5c', offset: 1 }]))
      .width('70%')
      .height('50%')
      .strokeWidth(18)
      .trackShadow({ radius: 7, offsetX: 7, offsetY: 7 })
      .padding(18)

      Text('min > max (reset to 0-100)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 200, max: 100 }) {
        Column() {
          Text('50')
            .fontSize(30)
            .fontColor('#ff182431')
            .fontWeight(FontWeight.Medium)
            .textAlign(TextAlign.Center)
            .margin({ top: '30%' })
        }.width('100%').height('100%')
      }
      .startAngle(225)
      .endAngle(135)
      .colors('#cca5d61d')
      .width('70%')
      .height('50%')
      .strokeWidth(18)
      .padding(18)
    }.margin({ top: 40 }).width('100%').height('100%')
  }
}
