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
struct struct_Gauge_19_trackShadowConfig {
  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('trackShadow: radius=0 (no visible shadow)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 50, min: 0, max: 100 })
          .startAngle(225)
          .endAngle(135)
          .colors(Color.Red)
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .trackShadow({ radius: 0, offsetX: 5, offsetY: 5 })
          .padding(15)

        Text('trackShadow: large radius=30').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 70, min: 0, max: 100 })
          .startAngle(225)
          .endAngle(135)
          .colors(Color.Blue)
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .trackShadow({ radius: 30, offsetX: 0, offsetY: 0 })
          .padding(15)

        Text('trackShadow: negative offsets (top-left)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 40, min: 0, max: 100 })
          .startAngle(225)
          .endAngle(135)
          .colors('#cca5d61d')
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .trackShadow({ radius: 10, offsetX: -15, offsetY: -15 })
          .padding(15)

        Text('trackShadow: large offsets').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 60, min: 0, max: 100 }) {
          Column() {
            Text('60')
              .fontSize(25)
              .fontColor('#ff182431')
              .fontWeight(FontWeight.Medium)
              .textAlign(TextAlign.Center)
              .margin({ top: '30%' })
          }.width('100%').height('100%')
        }
        .startAngle(225)
        .endAngle(135)
        .colors(Color.Green)
        .width('65%')
        .height('35%')
        .strokeWidth(18)
        .trackShadow({ radius: 15, offsetX: 30, offsetY: 30 })
        .padding(15)

        Text('trackShadow: null (explicit no shadow)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 80, min: 0, max: 100 })
          .startAngle(225)
          .endAngle(135)
          .colors(Color.Orange)
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .trackShadow(null)
          .padding(15)

        Text('trackShadow: with multi-color gauge').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 50, min: 0, max: 100 })
          .startAngle(225)
          .endAngle(135)
          .colors([[Color.Red, 3], [Color.Green, 3], [Color.Blue, 4]])
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .trackShadow({ radius: 12, offsetX: 8, offsetY: 8 })
          .padding(15)

        Text('trackShadow: with LinearGradient colors').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 65, min: 0, max: 100 })
          .startAngle(225)
          .endAngle(135)
          .colors(new LinearGradient([{ color: '#e84026', offset: 0 },
            { color: '#f7ce00', offset: 0.5 },
            { color: '#64bb5c', offset: 1 }]))
          .width('65%')
          .height('35%')
          .strokeWidth(18)
          .trackShadow({ radius: 8, offsetX: 8, offsetY: 8 })
          .padding(15)
      }.margin({ top: 40 }).width('100%').height('100%')
    }
  }
}
