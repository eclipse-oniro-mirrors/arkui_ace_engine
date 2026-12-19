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
struct struct_DataPanel_08_strokeWidthEdgeCases {
  public values: number[] = [20, 30, 50];
  public color1: LinearGradient =
    new LinearGradient([{ color: '#65EEC9A3', offset: 0 }, { color: '#FFEF629F', offset: 1 }]);
  public color2: LinearGradient =
    new LinearGradient([{ color: '#FF67F9D4', offset: 0 }, { color: '#FFFF9554', offset: 1 }]);
  @State colorArray: Array<LinearGradient | ResourceColor> = [this.color1, this.color2, '#00FF00'];

  build() {
    Column({ space: 15 }) {
      Text('strokeWidth: 0 (uses default)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .strokeWidth(0)

      Text('strokeWidth: negative (uses default)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .strokeWidth(-10)

      Text('strokeWidth: very large (auto adjust)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .strokeWidth(200)

      Text('trackShadow: null (no shadow)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .strokeWidth(25)
        .trackShadow(null)

      Text('strokeWidth: normal (30vp)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .strokeWidth(30)
        .trackBackgroundColor('#08182431')
    }.width('100%').margin({ top: 20 })
  }
}
