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
struct struct_Gauge_17_descriptionVariations {
  @Builder
  descriptionText() {
    Text('50%')
      .maxFontSize('20sp')
      .minFontSize('10.0vp')
      .fontColor('#fffa2a2d')
      .fontWeight(FontWeight.Bold)
      .width('100%')
      .height('100%')
      .textAlign(TextAlign.Center)
  }

  @Builder
  descriptionImage() {
    Image($r('sys.media.ohos_ic_public_clock'))
      .width(60)
      .height(60)
  }

  @Builder
  descriptionRow() {
    Row({ space: 5 }) {
      Text('min:0')
        .fontSize(10)
        .fontColor('#ff182431')
      Text('max:100')
        .fontSize(10)
        .fontColor('#ff182431')
    }
    .width('100%')
    .justifyContent(FlexAlign.Center)
  }

  build() {
    Column({ space: 15 }) {
      Text('description: text builder').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 50, min: 0, max: 100 }) {
        Column() {
          Text('50')
            .fontSize(30)
            .fontColor('#ff182431')
            .fontWeight(FontWeight.Medium)
            .textAlign(TextAlign.Center)
            .margin({ top: '25%' })
        }.width('100%').height('100%')
      }
      .startAngle(225)
      .endAngle(135)
      .colors(Color.Red)
      .width('65%')
      .height('35%')
      .strokeWidth(18)
      .description(this.descriptionText)
      .padding(15)

      Text('description: image builder').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 30, min: 0, max: 100 }) {
        Column() {
          Text('30')
            .fontSize(25)
            .fontColor('#ff182431')
            .fontWeight(FontWeight.Medium)
            .textAlign(TextAlign.Center)
            .margin({ top: '25%' })
        }.width('100%').height('100%')
      }
      .startAngle(225)
      .endAngle(135)
      .colors('#cca5d61d')
      .width('65%')
      .height('35%')
      .strokeWidth(18)
      .description(this.descriptionImage)
      .padding(15)

      Text('description: row builder (min/max)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 70, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors(Color.Blue)
        .width('65%')
        .height('35%')
        .strokeWidth(18)
        .description(this.descriptionRow)
        .padding(15)

      Text('description: not set (shows min/max auto)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Gauge({ value: 60, min: 0, max: 100 })
        .startAngle(225)
        .endAngle(135)
        .colors(Color.Green)
        .width('65%')
        .height('35%')
        .strokeWidth(18)
        .padding(15)
    }.margin({ top: 40 }).width('100%').height('100%')
  }
}
