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
struct struct_DataPanel_09_trackShadowVariations {
  public values: number[] = [25, 25, 25, 25];
  public color1: LinearGradient =
    new LinearGradient([{ color: '#65EEC9A3', offset: 0 }, { color: '#FFEF629F', offset: 1 }]);
  public color2: LinearGradient =
    new LinearGradient([{ color: '#FF67F9D4', offset: 0 }, { color: '#FFFF9554', offset: 1 }]);
  public color3: LinearGradient =
    new LinearGradient([{ color: '#65e26709', offset: 0 }, { color: '#65efbd08', offset: 1 }]);
  public color4: LinearGradient =
    new LinearGradient([{ color: '#6572B513', offset: 0 }, { color: '#6508efa6', offset: 1 }]);
  @State colorArray: Array<LinearGradient | ResourceColor> = [this.color1, this.color2, this.color3, this.color4];
  @State shadowColors: Array<LinearGradient | ResourceColor> = [this.color1, this.color2, this.color3, this.color4];
  @State bgColor: string = '#08182431';

  build() {
    Column({ space: 15 }) {
      Text('trackShadow: radius only').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .trackShadow({ radius: 10 })
        .strokeWidth(25)
        .trackBackgroundColor(this.bgColor)

      Text('trackShadow: offsetX and offsetY').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .trackShadow({ radius: 5, offsetX: 20, offsetY: 20 })
        .strokeWidth(25)
        .trackBackgroundColor(this.bgColor)

      Text('trackShadow: custom shadow colors').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .trackShadow({
          radius: 15,
          colors: this.shadowColors,
          offsetX: 10,
          offsetY: 10
        })
        .strokeWidth(25)
        .trackBackgroundColor(this.bgColor)

      Text('trackShadow: fewer shadow colors than segments').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.values, max: 100, type: DataPanelType.Circle })
        .width(150).height(150)
        .valueColors(this.colorArray)
        .trackShadow({
          radius: 12,
          colors: [Color.Red, Color.Blue],
          offsetX: 8,
          offsetY: 8
        })
        .strokeWidth(25)
        .trackBackgroundColor(this.bgColor)
    }.width('100%').margin({ top: 20 })
  }
}
