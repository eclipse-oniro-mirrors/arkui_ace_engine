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
struct struct_Progress_10_scaleRingVariations {
  build() {
    Column({ space: 15 }) {
      Text('ScaleRing: default scaleCount=120, scaleWidth=2vp').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.ScaleRing }).width(100)

      Text('ScaleRing: scaleCount=1, scaleWidth=5vp').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.ScaleRing }).width(100)
        .style({ strokeWidth: 30, scaleCount: 1, scaleWidth: 5 })

      Text('ScaleRing: scaleCount=15, scaleWidth=5vp').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 60, total: 100, type: ProgressType.ScaleRing }).width(100)
        .color(Color.Pink)
        .style({ strokeWidth: 15, scaleCount: 15, scaleWidth: 5 })

      Text('ScaleRing: scaleCount=30, scaleWidth=3vp').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 70, total: 100, type: ProgressType.ScaleRing }).width(100)
        .color(Color.Orange)
        .style({ strokeWidth: 20, scaleCount: 30, scaleWidth: 3 })

      Text('ScaleRing: scaleWidth > strokeWidth (uses default)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 80, total: 100, type: ProgressType.ScaleRing }).width(100)
        .color(Color.Green)
        .style({ strokeWidth: 5, scaleCount: 20, scaleWidth: 15 })

      Text('ScaleRing: enableSmoothEffect true/false').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 40, total: 100, type: ProgressType.ScaleRing }).width(100)
        .style({ strokeWidth: 10, scaleCount: 10, scaleWidth: 3, enableSmoothEffect: true })
      Progress({ value: 40, total: 100, type: ProgressType.ScaleRing }).width(100)
        .style({ strokeWidth: 10, scaleCount: 10, scaleWidth: 3, enableSmoothEffect: false })
    }.width('100%').margin({ top: 20 })
  }
}
