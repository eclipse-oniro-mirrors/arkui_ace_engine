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
struct struct_DataPanel_14_layoutVariations {
  public color1: LinearGradient =
    new LinearGradient([{ color: '#65EEC9A3', offset: 0 }, { color: '#FFEF629F', offset: 1 }]);
  public color2: LinearGradient =
    new LinearGradient([{ color: '#FF67F9D4', offset: 0 }, { color: '#FFFF9554', offset: 1 }]);
  @State colorArray: Array<LinearGradient | ResourceColor> = [this.color1, this.color2];

  build() {
    Scroll() {
      Column({ space: 20 }) {
        Text('Row: 3 circle panels side by side').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Row({ space: 15 }) {
          DataPanel({ values: [30, 70], max: 100, type: DataPanelType.Circle })
            .width(100).height(100)
            .valueColors(this.colorArray)
            .strokeWidth(15)

          DataPanel({ values: [50, 50], max: 100, type: DataPanelType.Circle })
            .width(100).height(100)
            .valueColors([Color.Red, Color.Blue])
            .strokeWidth(15)

          DataPanel({ values: [80, 20], max: 100, type: DataPanelType.Circle })
            .width(100).height(100)
            .valueColors([Color.Green, Color.Orange])
            .strokeWidth(15)
        }

        Text('Column: stacked line panels').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Column({ space: 10 }) {
          DataPanel({ values: [30, 70], max: 100, type: DataPanelType.Line })
            .width('90%').height(25)
            .valueColors(this.colorArray)

          DataPanel({ values: [50, 50], max: 100, type: DataPanelType.Line })
            .width('90%').height(25)
            .valueColors([Color.Red, Color.Blue])

          DataPanel({ values: [80, 20], max: 100, type: DataPanelType.Line })
            .width('90%').height(25)
            .valueColors([Color.Green, Color.Orange])
        }

        Text('Row: circle with different sizes').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Row({ space: 15 }) {
          DataPanel({ values: [40, 60], max: 100, type: DataPanelType.Circle })
            .width(60).height(60)
            .valueColors(this.colorArray)
            .strokeWidth(8)

          DataPanel({ values: [40, 60], max: 100, type: DataPanelType.Circle })
            .width(100).height(100)
            .valueColors(this.colorArray)
            .strokeWidth(15)

          DataPanel({ values: [40, 60], max: 100, type: DataPanelType.Circle })
            .width(150).height(150)
            .valueColors(this.colorArray)
            .strokeWidth(25)
        }

        Text('Mixed: circle and line together').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Column({ space: 10 }) {
          DataPanel({ values: [35, 65], max: 100, type: DataPanelType.Circle })
            .width(120).height(120)
            .valueColors(this.colorArray)
            .strokeWidth(20)
            .trackBackgroundColor('#08182431')

          DataPanel({ values: [35, 65], max: 100, type: DataPanelType.Line })
            .width('90%').height(25)
            .valueColors(this.colorArray)
        }

        Text('Row: panels with trackShadow').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Row({ space: 20 }) {
          DataPanel({ values: [25, 25, 25, 25], max: 100, type: DataPanelType.Circle })
            .width(120).height(120)
            .valueColors([this.color1, this.color2, Color.Red, Color.Blue])
            .strokeWidth(20)
            .trackShadow({ radius: 10, offsetX: 8, offsetY: 8 })
            .trackBackgroundColor('#08182431')

          DataPanel({ values: [40, 60], max: 100, type: DataPanelType.Circle })
            .width(120).height(120)
            .valueColors([Color.Green, Color.Orange])
            .strokeWidth(20)
            .trackShadow({ radius: 5, offsetX: 5, offsetY: 5 })
            .trackBackgroundColor('#08182431')
        }
      }.width('100%').margin({ top: 20 })
    }
  }
}
