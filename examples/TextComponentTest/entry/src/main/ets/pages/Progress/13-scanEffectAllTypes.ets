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
struct struct_Progress_13_scanEffectAllTypes {
  build() {
    Column({ space: 15 }) {
      Text('Linear: enableScanEffect true').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Linear })
        .width(200).color(Color.Blue)
        .style({ strokeWidth: 10, enableScanEffect: true })

      Text('Linear: enableScanEffect false').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Linear })
        .width(200).color(Color.Blue)
        .style({ strokeWidth: 10, enableScanEffect: false })

      Text('Ring: enableScanEffect true').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 40 }) {
        Progress({ value: 40, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Orange)
          .style({ strokeWidth: 15, enableScanEffect: true })
        Progress({ value: 40, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Orange)
          .style({ strokeWidth: 15, enableScanEffect: false })
      }

      Text('Capsule: enableScanEffect true').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Green)
        .style({ enableScanEffect: true })

      Text('Capsule: enableScanEffect false').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Green)
        .style({ enableScanEffect: false })

      Text('Linear: scanEffect + smoothEffect').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 60, total: 100, type: ProgressType.Linear })
        .width(200).color('#cca5d61d')
        .style({ strokeWidth: 20, enableScanEffect: true, enableSmoothEffect: true })
    }.width('100%').margin({ top: 20 })
  }
}
