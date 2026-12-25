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
struct struct_DataPanel_05_dynamicValues {
  @State values: number[] = [20, 30, 10, 40];
  @State max: number = 100;
  public color1: LinearGradient =
    new LinearGradient([{ color: '#65EEC9A3', offset: 0 }, { color: '#FFEF629F', offset: 1 }]);
  public color2: LinearGradient =
    new LinearGradient([{ color: '#FF67F9D4', offset: 0 }, { color: '#FFFF9554', offset: 1 }]);
  @State colorArray: Array<LinearGradient | ResourceColor> = [this.color1, this.color2, '#00FF00', '#20FF0000'];

  build() {
    Column({ space: 10 }) {
      Text('Dynamic Circle DataPanel').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: this.max, type: DataPanelType.Circle })
        .width(200)
        .height(200)
        .valueColors(this.colorArray)
        .strokeWidth(25)
        .trackBackgroundColor('#08182431')

      Text('Dynamic Line DataPanel').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: this.max, type: DataPanelType.Line })
        .width('90%')
        .height(20)

      Row({ space: 10 }) {
        Button('Add 10')
          .onClick(() => {
            this.values = this.values.map((item: number) => item + 10);
          })
        Button('Reset')
          .onClick(() => {
            this.values = [20, 30, 10, 40];
          })
      }
      .margin({ top: 10 })

      Row({ space: 10 }) {
        Button('Max 200')
          .onClick(() => {
            this.max = 200;
          })
        Button('Max 100')
          .onClick(() => {
            this.max = 100;
          })
      }
    }.width('100%').margin({ top: 20 })
  }
}
