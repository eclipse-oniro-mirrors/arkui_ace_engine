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
struct struct_Gauge_16_mixedColorsGauge {
  build() {
    Column({ space: 15 }) {
      Text('Mixed colors: LinearGradient + ResourceColor').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 0, max: 100 }) {
        Column() {
          Text('50')
            .fontSize(25)
            .fontColor('#ff182431')
            .fontWeight(FontWeight.Medium)
            .textAlign(TextAlign.Center)
            .margin({ top: '30%' })
        }.width('100%').height('100%')
      }
      .startAngle(225)
      .endAngle(135)
      .colors([[new LinearGradient([{ color: '#deb6fb', offset: 0 }, { color: '#ac49f5', offset: 1 }]), 5],
        [Color.Red, 3],
        ['#cca5d61d', 2]])
      .width('65%')
      .height('40%')
      .strokeWidth(18)
      .padding(15)

      Text('Colors: all proportions 0 (ring not displayed)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors([[Color.Red, 0], [Color.Green, 0], [Color.Blue, 0]])
        .width('65%')
        .height('35%')
        .strokeWidth(18)
        .padding(15)

      Text('Colors: negative proportion (set to 0)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors([[Color.Red, -5], [Color.Green, 10]])
        .width('65%')
        .height('35%')
        .strokeWidth(18)
        .padding(15)

      Text('Colors: more than 9 segments (excess not displayed)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors([[Color.Red, 1], [Color.Orange, 1], [Color.Yellow, 1], [Color.Green, 1],
          [Color.Blue, 1], ['#cca5d61d', 1], ['#deb6fb', 1], ['#f5b5c2', 1],
          ['#bbb7fc', 1], [Color.Pink, 1], [Color.Brown, 1]])
        .width('65%')
        .height('35%')
        .strokeWidth(18)
        .padding(15)

      Text('Colors: single LinearGradient (full gradient)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 75, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors(new LinearGradient([{ color: '#e84026', offset: 0 },
          { color: '#f7ce00', offset: 0.5 },
          { color: '#64bb5c', offset: 1 }]))
        .width('65%')
        .height('35%')
        .strokeWidth(18)
        .trackShadow({ radius: 5, offsetX: 5, offsetY: 5 })
        .padding(15)
    }.margin({ top: 40 }).width('100%').height('100%')
  }
}
