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
struct struct_DataPanel_11_circleMaxVariations {
  public color1: LinearGradient =
    new LinearGradient([{ color: '#65EEC9A3', offset: 0 }, { color: '#FFEF629F', offset: 1 }]);
  public color2: LinearGradient =
    new LinearGradient([{ color: '#FF67F9D4', offset: 0 }, { color: '#FFFF9554', offset: 1 }]);
  public color3: LinearGradient =
    new LinearGradient([{ color: '#65e26709', offset: 0 }, { color: '#65efbd08', offset: 1 }]);
  @State colorArray: Array<LinearGradient | ResourceColor> = [this.color1, this.color2, this.color3];

  build() {
    Column({ space: 15 }) {
      Text('Circle: max=100, values sum=100 (full ring)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: [30, 40, 30], max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .strokeWidth(25)

      Text('Circle: max=200, values sum=100 (half ring)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: [30, 40, 30], max: 200, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .strokeWidth(25)

      Text('Circle: max=50, values sum=100 (overflow, capped to full)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: [30, 40, 30], max: 50, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .strokeWidth(25)

      Text('Circle: single value, max=value').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: [100], max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors([Color.Red])
        .strokeWidth(25)

      Text('Circle: single value, max > value').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: [25], max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors([Color.Blue])
        .strokeWidth(25)
        .trackBackgroundColor('#08182431')
    }.width('100%').margin({ top: 20 })
  }
}
