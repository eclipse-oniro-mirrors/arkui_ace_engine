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
struct struct_Progress_14_progressStatusLoading {
  @State status: ProgressStatus = ProgressStatus.PROGRESSING;
  @State value: number = 30;

  build() {
    Column({ space: 15 }) {
      Text('status: ' + (this.status === ProgressStatus.LOADING ? 'LOADING' : 'PROGRESSING'))
        .fontSize(12).fontColor(0xCCCCCC).width('90%')

      Text('Ring: LOADING (value not effective)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: this.value, total: 100, type: ProgressType.Ring })
        .width(100).color(Color.Blue)
        .style({ strokeWidth: 20, status: ProgressStatus.LOADING })

      Text('Ring: PROGRESSING (value = ' + this.value + ')').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: this.value, total: 100, type: ProgressType.Ring })
        .width(100).color(Color.Orange)
        .style({ strokeWidth: 20, status: ProgressStatus.PROGRESSING })

      Text('Ring: dynamic status toggle').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: this.value, total: 100, type: ProgressType.Ring })
        .width(100).color(Color.Green)
        .style({ strokeWidth: 20, status: this.status })

      Row({ space: 10 }) {
        Button('Set LOADING')
          .onClick(() => {
            this.status = ProgressStatus.LOADING;
          })
        Button('Set PROGRESSING')
          .onClick(() => {
            this.status = ProgressStatus.PROGRESSING;
          })
      }

      Row({ space: 10 }) {
        Button('value -10')
          .onClick(() => {
            this.value = Math.max(0, this.value - 10);
          })
        Button('value +10')
          .onClick(() => {
            this.value = Math.min(100, this.value + 10);
          })
      }

      Text('Ring: LOADING + scanEffect').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Ring })
        .width(80).color(Color.Pink)
        .style({ strokeWidth: 15, status: ProgressStatus.LOADING, enableScanEffect: true })
    }.width('100%').margin({ top: 20 })
  }
}
