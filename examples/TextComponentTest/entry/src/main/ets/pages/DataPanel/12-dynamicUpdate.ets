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
struct struct_DataPanel_12_dynamicUpdate {
  @State values: number[] = [20, 30, 50];
  @State max: number = 100;
  @State panelType: DataPanelType = DataPanelType.Circle;
  public color1: LinearGradient =
    new LinearGradient([{ color: '#65EEC9A3', offset: 0 }, { color: '#FFEF629F', offset: 1 }]);
  public color2: LinearGradient =
    new LinearGradient([{ color: '#FF67F9D4', offset: 0 }, { color: '#FFFF9554', offset: 1 }]);
  public color3: LinearGradient =
    new LinearGradient([{ color: '#65e26709', offset: 0 }, { color: '#65efbd08', offset: 1 }]);
  @State colorArray: Array<LinearGradient | ResourceColor> = [this.color1, this.color2, this.color3];

  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('type: ' + (this.panelType === DataPanelType.Circle ? 'Circle' : 'Line') +
          ', max: ' + this.max + ', values: ' + this.values.toString())
          .fontSize(12).fontColor(0xCCCCCC).width('90%')

        DataPanel({ values: this.values, max: this.max, type: this.panelType })
          .width(180).height(this.panelType === DataPanelType.Circle ? 180 : 30)
          .valueColors(this.colorArray)
          .strokeWidth(25)
          .trackBackgroundColor('#08182431')

        Row({ space: 10 }) {
          Button('Add Segment')
            .onClick(() => {
              this.values.push(Math.floor(Math.random() * 30) + 10);
            })
          Button('Remove Last')
            .onClick(() => {
              if (this.values.length > 1) {
                this.values.pop();
              }
            })
        }

        Row({ space: 10 }) {
          Button('Random Values')
            .onClick(() => {
              this.values = this.values.map(() => Math.floor(Math.random() * 40) + 5);
            })
          Button('Reset Values')
            .onClick(() => {
              this.values = [20, 30, 50];
            })
        }

        Row({ space: 10 }) {
          Button('max 100')
            .onClick(() => {
              this.max = 100;
            })
          Button('max 200')
            .onClick(() => {
              this.max = 200;
            })
          Button('max 50')
            .onClick(() => {
              this.max = 50;
            })
        }

        Row({ space: 10 }) {
          Button('Toggle Circle/Line')
            .onClick(() => {
              this.panelType = this.panelType === DataPanelType.Circle ?
                DataPanelType.Line : DataPanelType.Circle;
            })
        }
      }.width('100%').margin({ top: 20 })
    }
  }
}
