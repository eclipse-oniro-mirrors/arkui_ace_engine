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
struct struct_DataPanel_15_extremeValues {
  public color1: LinearGradient =
    new LinearGradient([{ color: '#65EEC9A3', offset: 0 }, { color: '#FFEF629F', offset: 1 }]);
  public color2: LinearGradient =
    new LinearGradient([{ color: '#FF67F9D4', offset: 0 }, { color: '#FFFF9554', offset: 1 }]);
  public color3: LinearGradient =
    new LinearGradient([{ color: '#65e26709', offset: 0 }, { color: '#65efbd08', offset: 1 }]);
  @State colorArray3: Array<LinearGradient | ResourceColor> = [this.color1, this.color2, this.color3];
  @State colorArray4: Array<LinearGradient | ResourceColor> =
    [this.color1, this.color2, this.color3, '#00FF00'];

  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('Circle: all values are 0').fontSize(9).fontColor(0xCCCCCC).width('90%')
        DataPanel({ values: [0, 0, 0], max: 100, type: DataPanelType.Circle })
          .width(150).height(150)
          .valueColors(this.colorArray3)
          .strokeWidth(25)
          .trackBackgroundColor('#08182431')

        Text('Circle: single value 0').fontSize(9).fontColor(0xCCCCCC).width('90%')
        DataPanel({ values: [0], max: 100, type: DataPanelType.Circle })
          .width(150).height(150)
          .valueColors([Color.Red])
          .strokeWidth(25)
          .trackBackgroundColor('#08182431')

        Text('Circle: negative values (treated as 0)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        DataPanel({ values: [-10, -20, 30], max: 100, type: DataPanelType.Circle })
          .width(150).height(150)
          .valueColors(this.colorArray3)
          .strokeWidth(25)
          .trackBackgroundColor('#08182431')

        Text('Circle: values exceed max (capped to full ring)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        DataPanel({ values: [50, 50, 50], max: 100, type: DataPanelType.Circle })
          .width(150).height(150)
          .valueColors(this.colorArray3)
          .strokeWidth(25)
          .trackBackgroundColor('#08182431')

        Text('Circle: very large values').fontSize(9).fontColor(0xCCCCCC).width('90%')
        DataPanel({ values: [9999, 9999], max: 100, type: DataPanelType.Circle })
          .width(150).height(150)
          .valueColors([Color.Red, Color.Blue])
          .strokeWidth(25)
          .trackBackgroundColor('#08182431')

        Text('Line: empty array').fontSize(9).fontColor(0xCCCCCC).width('90%')
        DataPanel({ values: [], max: 100, type: DataPanelType.Line })
          .width('90%').height(25)
          .valueColors([])

        Text('Line: all zeros').fontSize(9).fontColor(0xCCCCCC).width('90%')
        DataPanel({ values: [0, 0, 0, 0], max: 100, type: DataPanelType.Line })
          .width('90%').height(25)
          .valueColors(this.colorArray4)

        Text('Circle: max=0 (no segments visible)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        DataPanel({ values: [30, 40, 30], max: 0, type: DataPanelType.Circle })
          .width(150).height(150)
          .valueColors(this.colorArray3)
          .strokeWidth(25)
          .trackBackgroundColor('#08182431')

        Text('Circle: max=1 (all values > max)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        DataPanel({ values: [30, 40, 30], max: 1, type: DataPanelType.Circle })
          .width(150).height(150)
          .valueColors(this.colorArray3)
          .strokeWidth(25)
          .trackBackgroundColor('#08182431')
      }.width('100%').margin({ top: 20 })
    }
  }
}
