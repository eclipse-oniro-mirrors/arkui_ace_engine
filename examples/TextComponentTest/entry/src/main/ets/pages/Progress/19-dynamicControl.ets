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
struct struct_Progress_19_dynamicControl {
  @State currentValue: number = 30;
  @State currentTotal: number = 100;
  @State currentType: ProgressType = ProgressType.Ring;
  @State status: ProgressStatus = ProgressStatus.PROGRESSING;
  @State useScanEffect: boolean = false;
  @State useSmoothEffect: boolean = true;
  @State colorIndex: number = 0;
  public colorArr: Array<ResourceColor | LinearGradient> = [
    Color.Blue,
    Color.Red,
    Color.Green,
    new LinearGradient([{ color: '#87BDF9', offset: 0 }, { color: '#3662F0', offset: 1 }]),
    '#cca5d61d'
  ];

  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('type: ' + this.typeName() + ', value: ' + this.currentValue + '/' + this.currentTotal)
          .fontSize(12).fontColor(0xCCCCCC).width('90%')
        Text('status: ' + (this.status === ProgressStatus.LOADING ? 'LOADING' : 'PROGRESSING') +
          ', scan: ' + this.useScanEffect + ', smooth: ' + this.useSmoothEffect)
          .fontSize(12).fontColor(0xCCCCCC).width('90%')

        Progress({ value: this.currentValue, total: this.currentTotal, type: this.currentType })
          .width(this.currentType === ProgressType.Linear ? 200 : 100)
          .height(this.currentType === ProgressType.Capsule ? 40 : 100)
          .color(this.colorArr[this.colorIndex])
          .style({
            strokeWidth: 20,
            status: this.status,
            enableScanEffect: this.useScanEffect,
            enableSmoothEffect: this.useSmoothEffect
          })

        Row({ space: 10 }) {
          Button('value -10')
            .onClick(() => {
              this.currentValue = Math.max(0, this.currentValue - 10);
            })
          Button('value +10')
            .onClick(() => {
              this.currentValue = Math.min(this.currentTotal, this.currentValue + 10);
            })
        }

        Row({ space: 10 }) {
          Button('Set 0')
            .onClick(() => {
              this.currentValue = 0;
            })
          Button('Set 50')
            .onClick(() => {
              this.currentValue = 50;
            })
          Button('Set Max')
            .onClick(() => {
              this.currentValue = this.currentTotal;
            })
        }

        Row({ space: 10 }) {
          Button('Ring')
            .onClick(() => {
              this.currentType = ProgressType.Ring;
            })
          Button('Linear')
            .onClick(() => {
              this.currentType = ProgressType.Linear;
            })
          Button('Capsule')
            .onClick(() => {
              this.currentType = ProgressType.Capsule;
            })
          Button('Eclipse')
            .onClick(() => {
              this.currentType = ProgressType.Eclipse;
            })
        }

        Row({ space: 10 }) {
          Button('Toggle Status')
            .onClick(() => {
              this.status = this.status === ProgressStatus.LOADING ?
                ProgressStatus.PROGRESSING : ProgressStatus.LOADING;
            })
          Button('Toggle Scan')
            .onClick(() => {
              this.useScanEffect = !this.useScanEffect;
            })
        }

        Row({ space: 10 }) {
          Button('Toggle Smooth')
            .onClick(() => {
              this.useSmoothEffect = !this.useSmoothEffect;
            })
          Button('Switch Color')
            .onClick(() => {
              this.colorIndex = (this.colorIndex + 1) % this.colorArr.length;
            })
        }

        Row({ space: 10 }) {
          Button('total 100')
            .onClick(() => {
              this.currentTotal = 100;
              this.currentValue = Math.min(this.currentValue, 100);
            })
          Button('total 50')
            .onClick(() => {
              this.currentTotal = 50;
              this.currentValue = Math.min(this.currentValue, 50);
            })
        }
      }.width('100%').margin({ top: 20 })
    }
  }

  typeName(): string {
    switch (this.currentType) {
      case ProgressType.Ring:
        return 'Ring';
      case ProgressType.Linear:
        return 'Linear';
      case ProgressType.Capsule:
        return 'Capsule';
      case ProgressType.Eclipse:
        return 'Eclipse';
      default:
        return 'Unknown';
    }
  }
}
