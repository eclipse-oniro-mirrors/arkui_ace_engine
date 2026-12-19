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
struct struct_Gauge_14_strokeWidthEdgeCases {
  build() {
    Column({ space: 15 }) {
      Text('strokeWidth: 0 (uses default 4vp)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors(Color.Red)
        .width('60%')
        .height('35%')
        .strokeWidth(0)
        .padding(10)

      Text('strokeWidth: negative (uses default)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors(Color.Blue)
        .width('60%')
        .height('35%')
        .strokeWidth(-5)
        .padding(10)

      Text('strokeWidth: very large (capped to radius)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors('#cca5d61d')
        .width('60%')
        .height('35%')
        .strokeWidth(500)
        .padding(10)

      Text('colors: empty array (default gradient)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors([])
        .width('60%')
        .height('35%')
        .strokeWidth(18)
        .padding(10)

      Text('colors: proportion 0 (color not displayed)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors([[Color.Red, 0], [Color.Green, 10]])
        .width('60%')
        .height('35%')
        .strokeWidth(18)
        .padding(10)
    }.margin({ top: 40 }).width('100%').height('100%')
  }
}
