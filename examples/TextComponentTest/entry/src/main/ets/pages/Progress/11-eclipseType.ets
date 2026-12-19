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
struct struct_Progress_11_eclipseType {
  @State value: number = 50;

  build() {
    Column({ space: 15 }) {
      Text('Eclipse: default').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 40 }) {
        Progress({ value: 10, type: ProgressType.Eclipse }).width(80)
        Progress({ value: 50, type: ProgressType.Eclipse }).width(80)
        Progress({ value: 100, type: ProgressType.Eclipse }).width(80)
      }

      Text('Eclipse: different colors').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 40 }) {
        Progress({ value: 50, type: ProgressType.Eclipse }).color(Color.Blue).width(80)
        Progress({ value: 50, type: ProgressType.Eclipse }).color(Color.Red).width(80)
        Progress({ value: 50, type: ProgressType.Eclipse }).color('#cca5d61d').width(80)
      }

      Text('Eclipse: different sizes').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 30 }) {
        Progress({ value: 60, type: ProgressType.Eclipse }).color(Color.Orange).width(30)
        Progress({ value: 60, type: ProgressType.Eclipse }).color(Color.Orange).width(60)
        Progress({ value: 60, type: ProgressType.Eclipse }).color(Color.Orange).width(100)
      }

      Text('Eclipse: value ' + this.value).fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: this.value, total: 100, type: ProgressType.Eclipse })
        .color(Color.Green).width(80)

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
