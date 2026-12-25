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
struct struct_DataPanel_10_polylineConfiguration {
  public values: number[] = [15, 25, 35, 25];
  public color1: LinearGradient =
    new LinearGradient([{ color: '#65EEC9A3', offset: 0 }, { color: '#FFEF629F', offset: 1 }]);
  public color2: LinearGradient =
    new LinearGradient([{ color: '#FF67F9D4', offset: 0 }, { color: '#FFFF9554', offset: 1 }]);
  @State colorArray: Array<LinearGradient | ResourceColor> = [this.color1, this.color2, '#00FF00', '#20FF0000'];

  build() {
    Column({ space: 15 }) {
      Text('Line: closeEffect false (rotation enabled)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Line })
        .width('90%').height(25)
        .valueColors(this.colorArray)
        .closeEffect(false)

      Text('Line: closeEffect true (no effect)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Line })
        .width('90%').height(25)
        .valueColors(this.colorArray)
        .closeEffect(true)

      Text('Line: strokeWidth does not affect Line type').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Line })
        .width('90%').height(25)
        .valueColors(this.colorArray)
        .strokeWidth(50)
        .trackBackgroundColor('#08182431')

      Text('Line: single value').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: [80], max: 100, type: DataPanelType.Line })
        .width('90%').height(25)
        .valueColors([Color.Red])

      Text('Line: empty values array').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: [], max: 100, type: DataPanelType.Line })
        .width('90%').height(25)
        .valueColors([Color.Blue])

      Text('Line: value 0 (displayed as 0)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: [0, 50, 0, 50], max: 100, type: DataPanelType.Line })
        .width('90%').height(25)
        .valueColors(this.colorArray)
    }.width('100%').margin({ top: 20 })
  }
}
