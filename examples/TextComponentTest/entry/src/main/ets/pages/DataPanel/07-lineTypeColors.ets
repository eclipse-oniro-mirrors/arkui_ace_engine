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
struct struct_DataPanel_07_lineTypeColors {
  public values1: number[] = [10, 20, 30, 40];
  public values2: number[] = [5, 15, 25, 35, 20];
  public values3: number[] = [20, 20, 20, 20, 20, 20, 20, 20, 20];
  public color1: LinearGradient =
    new LinearGradient([{ color: '#FF67F9D4', offset: 0 }, { color: '#FFFF9554', offset: 1 }]);
  public color2: LinearGradient =
    new LinearGradient([{ color: '#65EEC9A3', offset: 0 }, { color: '#FFEF629F', offset: 1 }]);
  @State solidColors: Array<LinearGradient | ResourceColor> =
    [Color.Red, Color.Green, Color.Blue, Color.Orange];
  @State gradientColors: Array<LinearGradient | ResourceColor> =
    [this.color1, this.color2, '#00FF00', '#20FF0000', Color.Pink];
  @State mixedColors: Array<LinearGradient | ResourceColor> =
    [Color.Yellow, this.color1, '#FF0000', this.color2, Color.Cyan, '#8800FF00', Color.Brown];

  build() {
    Column({ space: 15 }) {
      Text('Line: Solid Colors').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values1, max: 100, type: DataPanelType.Line })
        .width('90%').height(25)
        .valueColors(this.solidColors)

      Text('Line: Gradient Colors').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values2, max: 100, type: DataPanelType.Line })
        .width('90%').height(25)
        .valueColors(this.gradientColors)

      Text('Line: Mixed Colors (9 segments)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values3, max: 200, type: DataPanelType.Line })
        .width('90%').height(25)
        .valueColors(this.mixedColors)

      Text('Line: Default Colors (no valueColors)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values1, max: 100, type: DataPanelType.Line })
        .width('90%').height(25)
    }.width('100%').margin({ top: 20 })
  }
}
