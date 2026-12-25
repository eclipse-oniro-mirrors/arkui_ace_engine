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
struct struct_Progress_18_ringStyleComparison {
  private gradientColor: LinearGradient = new LinearGradient([{ color: '#87BDF9', offset: 0 },
    { color: '#3662F0', offset: 1 }]);

  build() {
    Column({ space: 15 }) {
      Text('Ring: strokeWidth comparison').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 30 }) {
        Progress({ value: 50, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Blue)
          .style({ strokeWidth: 4 })
        Progress({ value: 50, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Blue)
          .style({ strokeWidth: 15 })
        Progress({ value: 50, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Blue)
          .style({ strokeWidth: 30 })
      }

      Text('Ring: shadow true vs false').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 30 }) {
        Progress({ value: 70, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Orange)
          .style({ strokeWidth: 20, shadow: false })
        Progress({ value: 70, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Orange)
          .style({ strokeWidth: 20, shadow: true })
      }

      Text('Ring: gradient color vs solid color').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 30 }) {
        Progress({ value: 80, total: 100, type: ProgressType.Ring })
          .width(80).color(this.gradientColor)
          .style({ strokeWidth: 20 })
        Progress({ value: 80, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Green)
          .style({ strokeWidth: 20 })
      }

      Text('Ring: LOADING vs PROGRESSING').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 30 }) {
        Progress({ value: 30, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Red)
          .style({ strokeWidth: 20, status: ProgressStatus.LOADING })
        Progress({ value: 30, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Red)
          .style({ strokeWidth: 20, status: ProgressStatus.PROGRESSING })
      }

      Text('Ring: scanEffect + shadow').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 60, total: 100, type: ProgressType.Ring })
        .width(100).color(Color.Pink)
        .style({ strokeWidth: 20, shadow: true, enableScanEffect: true })

      Text('Ring: strokeWidth >= radius (auto halved)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Ring })
        .width(80).color(Color.Brown)
        .style({ strokeWidth: 80 })
    }.width('100%').margin({ top: 20 })
  }
}
