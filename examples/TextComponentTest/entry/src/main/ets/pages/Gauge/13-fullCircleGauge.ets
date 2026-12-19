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
struct struct_Gauge_13_fullCircleGauge {
  build() {
    Column({ space: 15 }) {
      Text('Full Circle: startAngle=0, endAngle=360').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 75, min: 0, max: 100 }) {
        Column() {
          Text('75')
            .fontSize(40)
            .fontColor('#ff182431')
            .fontWeight(FontWeight.Bold)
            .textAlign(TextAlign.Center)
            .margin({ top: '25%' })
        }.width('100%').height('100%')
      }
      .startAngle(0)
      .endAngle(360)
      .colors([[new LinearGradient([{ color: '#deb6fb', offset: 0 }, { color: '#ac49f5', offset: 1 }]), 3],
        [new LinearGradient([{ color: '#f5b5c2', offset: 0 }, { color: '#e64566', offset: 1 }]), 3],
        [new LinearGradient([{ color: '#c1e4be', offset: 0 }, { color: '#64bb5c', offset: 1 }]), 4]])
      .width('70%')
      .height('50%')
      .strokeWidth(20)
      .trackShadow({ radius: 5, offsetX: 5, offsetY: 5 })
      .padding(10)

      Text('Half Circle Top: startAngle=180, endAngle=0').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 60, min: 0, max: 100 }) {
        Column() {
          Text('60')
            .fontSize(30)
            .fontColor('#ff182431')
            .fontWeight(FontWeight.Medium)
            .textAlign(TextAlign.Center)
            .margin({ top: '20%' })
        }.width('100%').height('100%')
      }
      .startAngle(180)
      .endAngle(0)
      .colors(Color.Red)
      .width('70%')
      .height('50%')
      .strokeWidth(18)
      .padding(15)

      Text('Quarter: startAngle=0, endAngle=90').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 40, min: 0, max: 100 })
        .startAngle(0)
        .endAngle(90)
        .colors('#cca5d61d')
        .width('60%')
        .height('40%')
        .strokeWidth(15)
        .padding(10)
    }.margin({ top: 40 }).width('100%').height('100%')
  }
}
