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
struct struct_Gauge_18_angleCombinations {
  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('startAngle=90, endAngle=270 (left semicircle)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 75, min: 0, max: 100 }) {
          Column() {
            Text('75')
              .fontSize(25)
              .fontColor('#ff182431')
              .fontWeight(FontWeight.Medium)
              .textAlign(TextAlign.Center)
              .margin({ top: '30%' })
          }.width('100%').height('100%')
        }
        .startAngle(90)
        .endAngle(270)
        .colors(Color.Red)
        .width('60%')
        .height('35%')
        .strokeWidth(18)
        .padding(15)

        Text('startAngle=180, endAngle=180 (semicircle top)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 40, min: 0, max: 100 })
          .startAngle(180)
          .endAngle(180)
          .colors(Color.Blue)
          .width('60%')
          .height('35%')
          .strokeWidth(18)
          .padding(15)

        Text('startAngle=270, endAngle=90 (right semicircle)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 60, min: 0, max: 100 })
          .startAngle(270)
          .endAngle(90)
          .colors(Color.Green)
          .width('60%')
          .height('35%')
          .strokeWidth(18)
          .padding(15)

        Text('startAngle=225, endAngle=135 (default 270deg arc)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 50, min: 0, max: 100 })
          .startAngle(225)
          .endAngle(135)
          .colors('#cca5d61d')
          .width('60%')
          .height('35%')
          .strokeWidth(18)
          .padding(15)

        Text('startAngle=135, endAngle=225 (reverse direction)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 80, min: 0, max: 100 }) {
          Column() {
            Text('80')
              .fontSize(25)
              .fontColor('#ff182431')
              .fontWeight(FontWeight.Medium)
              .textAlign(TextAlign.Center)
              .margin({ top: '30%' })
          }.width('100%').height('100%')
        }
        .startAngle(135)
        .endAngle(225)
        .colors(Color.Orange)
        .width('60%')
        .height('35%')
        .strokeWidth(18)
        .padding(15)

        Text('startAngle=0, endAngle=180 (bottom semicircle)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 30, min: 0, max: 100 })
          .startAngle(0)
          .endAngle(180)
          .colors(Color.Pink)
          .width('60%')
          .height('35%')
          .strokeWidth(18)
          .padding(15)

        Text('startAngle=-90, endAngle=90 (negative start)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Gauge({ value: 55, min: 0, max: 100 })
          .startAngle(-90)
          .endAngle(90)
          .colors(new LinearGradient([{ color: '#e84026', offset: 0 }, { color: '#64bb5c', offset: 1 }]))
          .width('60%')
          .height('35%')
          .strokeWidth(18)
          .padding(15)
      }.margin({ top: 40 }).width('100%').height('100%')
    }
  }
}
