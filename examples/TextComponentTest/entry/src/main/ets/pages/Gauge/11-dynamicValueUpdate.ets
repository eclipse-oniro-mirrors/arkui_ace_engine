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
struct struct_Gauge_11_dynamicValueUpdate {
  @State gaugeValue: number = 50;
  @State colorIndex: number = 0;
  public colorArr: Array<ResourceColor | LinearGradient> = [
    Color.Red,
    new LinearGradient([{ color: '#e84026', offset: 0 }, { color: '#f7ce00', offset: 0.6 },
      { color: '#64bb5c', offset: 1 }]),
    '#cca5d61d',
    Color.Blue
  ];

  build() {
    Column({ space: 15 }) {
      Text('value: ' + this.gaugeValue + ', color: ' + this.colorIndex)
        .fontSize(12).fontColor(0xCCCCCC).width('90%')

      Gauge({ value: this.gaugeValue, min: 0, max: 100 }) {
        Column() {
          Text(this.gaugeValue.toString())
            .fontSize(30)
            .fontColor('#ff182431')
            .fontWeight(FontWeight.Medium)
            .textAlign(TextAlign.Center)
            .margin({ top: '30%' })
        }.width('100%').height('100%')
      }
      .startAngle(225)
      .endAngle(135)
      .colors(this.colorArr[this.colorIndex])
      .value(this.gaugeValue)
      .width('80%')
      .height('60%')
      .strokeWidth(18)
      .trackShadow({ radius: 7, offsetX: 7, offsetY: 7 })
      .padding(18)

      Row({ space: 10 }) {
        Button('value -10')
          .onClick(() => {
            this.gaugeValue = Math.max(0, this.gaugeValue - 10);
          })
        Button('value +10')
          .onClick(() => {
            this.gaugeValue = Math.min(100, this.gaugeValue + 10);
          })
      }

      Row({ space: 10 }) {
        Button('Switch Color')
          .onClick(() => {
            this.colorIndex = (this.colorIndex + 1) % this.colorArr.length;
          })
        Button('Reset')
          .onClick(() => {
            this.gaugeValue = 50;
            this.colorIndex = 0;
          })
      }
    }.margin({ top: 40 }).width('100%').height('100%')
  }
}
