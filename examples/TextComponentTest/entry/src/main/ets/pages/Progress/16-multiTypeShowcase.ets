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
struct struct_Progress_16_multiTypeShowcase {
  @State value: number = 50;

  build() {
    Column({ space: 15 }) {
      Text('All types at value=' + this.value).fontSize(12).fontColor(0xCCCCCC).width('90%')

      Text('Linear').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: this.value, total: 100, type: ProgressType.Linear })
        .width(200).color(Color.Blue)
        .style({ strokeWidth: 10 })

      Text('Ring').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 30 }) {
        Progress({ value: this.value, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Red)
          .style({ strokeWidth: 15 })
        Progress({ value: this.value, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Red)
          .style({ strokeWidth: 15, shadow: true })
      }

      Text('Eclipse').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: this.value, total: 100, type: ProgressType.Eclipse })
        .width(80).color(Color.Green)

      Text('ScaleRing').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: this.value, total: 100, type: ProgressType.ScaleRing })
        .width(80).color(Color.Orange)
        .style({ strokeWidth: 15, scaleCount: 20, scaleWidth: 3 })

      Text('Capsule').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: this.value, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Pink)
        .style({ showDefaultPercentage: true })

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
    }.width('100%').margin({ top: 20 })
  }
}
