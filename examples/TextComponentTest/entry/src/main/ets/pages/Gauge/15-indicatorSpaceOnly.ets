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
struct struct_Gauge_15_indicatorSpaceOnly {
  build() {
    Column({ space: 15 }) {
      Text('indicator: space=0 (default triangle, no gap)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 30, min: 0, max: 100 })
        .indicator({ space: 0 })
        .startAngle(225)
        .endAngle(135)
        .colors(Color.Red)
        .width('65%')
        .height('40%')
        .strokeWidth(18)
        .padding(15)

      Text('indicator: space=20 (larger gap)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 70, min: 0, max: 100 })
        .indicator({ space: 20 })
        .startAngle(225)
        .endAngle(135)
        .colors('#cca5d61d')
        .width('65%')
        .height('40%')
        .strokeWidth(18)
        .padding(15)

      Text('trackShadow: null (no shadow)').fontSize(9).fontColor(0xCCCCCC).width('90%')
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
        [new LinearGradient([{ color: '#c1e4be', offset: 0 }, { color: '#64bb5c', offset: 1 }]), 5]])
      .width('65%')
      .height('40%')
      .strokeWidth(18)
      .trackShadow(null)
      .padding(15)

      Text('indicator: null (no pointer) + description null').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 80, min: 0, max: 100 })
        .indicator(null)
        .description(null)
        .startAngle(225)
        .endAngle(135)
        .colors(Color.Blue)
        .width('65%')
        .height('40%')
        .strokeWidth(18)
        .trackShadow({ radius: 5, offsetX: 5, offsetY: 5 })
        .padding(15)
    }.margin({ top: 40 }).width('100%').height('100%')
  }
}
