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
struct struct_Progress_21_interactiveShowcase {
  @State ringValue: number = 40;
  @State linearValue: number = 60;
  @State capsuleValue: number = 50;
  @State eclipseValue: number = 30;
  @State useScan: boolean = false;
  @State useShadow: boolean = true;

  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('Ring: ' + this.ringValue + '%').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: this.ringValue, total: 100, type: ProgressType.Ring })
          .width(100).color(Color.Blue)
          .style({ strokeWidth: 20, shadow: this.useShadow, enableScanEffect: this.useScan })

        Row({ space: 10 }) {
          Button('Ring -10')
            .onClick(() => {
              this.ringValue = Math.max(0, this.ringValue - 10);
            })
          Button('Ring +10')
            .onClick(() => {
              this.ringValue = Math.min(100, this.ringValue + 10);
            })
        }

        Text('Linear: ' + this.linearValue + '%').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: this.linearValue, total: 100, type: ProgressType.Linear })
          .width(200).color(Color.Red)
          .style({ strokeWidth: 15, enableScanEffect: this.useScan })

        Row({ space: 10 }) {
          Button('Linear -10')
            .onClick(() => {
              this.linearValue = Math.max(0, this.linearValue - 10);
            })
          Button('Linear +10')
            .onClick(() => {
              this.linearValue = Math.min(100, this.linearValue + 10);
            })
        }

        Text('Capsule: ' + this.capsuleValue + '%').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: this.capsuleValue, total: 100, type: ProgressType.Capsule })
          .width(200).height(40).color(Color.Green)
          .style({ showDefaultPercentage: true, enableScanEffect: this.useScan })

        Row({ space: 10 }) {
          Button('Capsule -10')
            .onClick(() => {
              this.capsuleValue = Math.max(0, this.capsuleValue - 10);
            })
          Button('Capsule +10')
            .onClick(() => {
              this.capsuleValue = Math.min(100, this.capsuleValue + 10);
            })
        }

        Text('Eclipse: ' + this.eclipseValue + '%').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: this.eclipseValue, total: 100, type: ProgressType.Eclipse })
          .width(80).color(Color.Orange)

        Row({ space: 10 }) {
          Button('Eclipse -10')
            .onClick(() => {
              this.eclipseValue = Math.max(0, this.eclipseValue - 10);
            })
          Button('Eclipse +10')
            .onClick(() => {
              this.eclipseValue = Math.min(100, this.eclipseValue + 10);
            })
        }

        Row({ space: 10 }) {
          Button('Toggle Scan Effect')
            .onClick(() => {
              this.useScan = !this.useScan;
            })
          Button('Toggle Shadow')
            .onClick(() => {
              this.useShadow = !this.useShadow;
            })
        }

        Row({ space: 10 }) {
          Button('All +10')
            .onClick(() => {
              this.ringValue = Math.min(100, this.ringValue + 10);
              this.linearValue = Math.min(100, this.linearValue + 10);
              this.capsuleValue = Math.min(100, this.capsuleValue + 10);
              this.eclipseValue = Math.min(100, this.eclipseValue + 10);
            })
          Button('All Reset')
            .onClick(() => {
              this.ringValue = 40;
              this.linearValue = 60;
              this.capsuleValue = 50;
              this.eclipseValue = 30;
              this.useScan = false;
              this.useShadow = true;
            })
        }
      }.width('100%').margin({ top: 20 })
    }
  }
}
