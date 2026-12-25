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
struct struct_Gauge_21_extremeValues {
  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('value = min (0): pointer at start').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 0, min: 0, max: 100 }) {
          Column() {
            Text('0')
              .fontSize(25)
              .fontColor('#ff182431')
              .fontWeight(FontWeight.Medium)
              .textAlign(TextAlign.Center)
              .margin({ top: '30%' })
          }.width('100%').height('100%')
        }
        .startAngle(225)
        .endAngle(135)
        .colors(Color.Red)
        .width('65%')
        .height('35%')
        .strokeWidth(18)
        .padding(15)

        Text('value = max (100): pointer at end').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 100, min: 0, max: 100 })
          .startAngle(225)
          .endAngle(135)
          .colors(Color.Blue)
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .padding(15)

        Text('value > max (capped to max)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 150, min: 0, max: 100 })
          .startAngle(225)
          .endAngle(135)
          .colors(Color.Green)
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .padding(15)

        Text('value < min (capped to min)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: -20, min: 0, max: 100 })
          .startAngle(225)
          .endAngle(135)
          .colors('#cca5d61d')
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .padding(15)

        Text('min = max (value equals both)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 50, min: 50, max: 50 })
          .startAngle(225)
          .endAngle(135)
          .colors(Color.Orange)
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .padding(15)

        Text('min > max (swapped internally)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 30, min: 100, max: 0 })
          .startAngle(225)
          .endAngle(135)
          .colors(Color.Pink)
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .padding(15)

        Text('value = 50 with negative min/max range').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 0, min: -100, max: 100 }) {
          Column() {
            Text('0')
              .fontSize(25)
              .fontColor('#ff182431')
              .fontWeight(FontWeight.Medium)
              .textAlign(TextAlign.Center)
              .margin({ top: '30%' })
          }.width('100%').height('100%')
        }
        .startAngle(225)
        .endAngle(135)
        .colors(new LinearGradient([{ color: '#e84026', offset: 0 },
          { color: '#f7ce00', offset: 0.5 },
          { color: '#64bb5c', offset: 1 }]))
        .width('65%')
        .height('35%')
        .strokeWidth(18)
        .trackShadow({ radius: 7, offsetX: 7, offsetY: 7 })
        .padding(15)
      }.margin({ top: 40 }).width('100%').height('100%')
    }
  }
}
