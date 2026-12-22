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
struct struct_Gauge_20_interactivePanel {
  @State gaugeValue: number = 50;
  @State gaugeMin: number = 0;
  @State gaugeMax: number = 100;
  @State strokeWidth: number = 18;
  @State useShadow: boolean = true;
  @State useIndicator: boolean = true;
  @State colorIndex: number = 0;
  public colorArr: Array<ResourceColor | LinearGradient> = [
    Color.Red,
    Color.Blue,
    Color.Green,
    new LinearGradient([{ color: '#e84026', offset: 0 }, { color: '#f7ce00', offset: 0.5 },
      { color: '#64bb5c', offset: 1 }]),
    '#cca5d61d'
  ];

  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('value: ' + this.gaugeValue + ', min: ' + this.gaugeMin + ', max: ' + this.gaugeMax)
          .fontSize(12).fontColor(0xCCCCCC).width('90%')
        Text('strokeWidth: ' + this.strokeWidth + ', shadow: ' + this.useShadow +
          ', indicator: ' + this.useIndicator)
          .fontSize(12).fontColor(0xCCCCCC).width('90%')

        Gauge({ value: this.gaugeValue, min: this.gaugeMin, max: this.gaugeMax }) {
          Column() {
            Text(this.gaugeValue.toFixed(0))
              .fontSize(30)
              .fontColor('#ff182431')
              .fontWeight(FontWeight.Bold)
              .textAlign(TextAlign.Center)
              .margin({ top: '30%' })
          }.width('100%').height('100%')
        }
        .startAngle(225)
        .endAngle(135)
        .colors(this.colorArr[this.colorIndex])
        .value(this.gaugeValue)
        .width('80%')
        .height('40%')
        .strokeWidth(this.strokeWidth)
        .trackShadow(this.useShadow ? { radius: 7, offsetX: 7, offsetY: 7 } : null)
        .indicator(this.useIndicator ? { space: 10 } : null)
        .padding(18)

        Row({ space: 10 }) {
          Button('value -10')
            .onClick(() => {
              this.gaugeValue = Math.max(this.gaugeMin, this.gaugeValue - 10);
            })
          Button('value +10')
            .onClick(() => {
              this.gaugeValue = Math.min(this.gaugeMax, this.gaugeValue + 10);
            })
        }

        Row({ space: 10 }) {
          Button('min 0/max 100')
            .onClick(() => {
              this.gaugeMin = 0;
              this.gaugeMax = 100;
              this.gaugeValue = 50;
            })
          Button('min 20/max 80')
            .onClick(() => {
              this.gaugeMin = 20;
              this.gaugeMax = 80;
              this.gaugeValue = 50;
            })
        }

        Row({ space: 10 }) {
          Button('strokeWidth 5')
            .onClick(() => {
              this.strokeWidth = 5;
            })
          Button('strokeWidth 18')
            .onClick(() => {
              this.strokeWidth = 18;
            })
          Button('strokeWidth 40')
            .onClick(() => {
              this.strokeWidth = 40;
            })
        }

        Row({ space: 10 }) {
          Button('Toggle Shadow')
            .onClick(() => {
              this.useShadow = !this.useShadow;
            })
          Button('Toggle Indicator')
            .onClick(() => {
              this.useIndicator = !this.useIndicator;
            })
        }

        Row({ space: 10 }) {
          Button('Switch Color')
            .onClick(() => {
              this.colorIndex = (this.colorIndex + 1) % this.colorArr.length;
            })
          Button('Reset All')
            .onClick(() => {
              this.gaugeValue = 50;
              this.gaugeMin = 0;
              this.gaugeMax = 100;
              this.strokeWidth = 18;
              this.useShadow = true;
              this.useIndicator = true;
              this.colorIndex = 0;
            })
        }
      }.margin({ top: 40 }).width('100%').height('100%')
    }
  }
}
