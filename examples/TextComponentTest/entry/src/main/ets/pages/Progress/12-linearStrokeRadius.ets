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
struct struct_Progress_12_linearStrokeRadius {
  build() {
    Column({ space: 15 }) {
      Text('Linear: default strokeRadius (strokeWidth/2)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Linear })
        .width(200).color(Color.Blue)
        .style({ strokeWidth: 20 })

      Text('Linear: strokeRadius=0 (sharp corners)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Linear })
        .width(200).color(Color.Red)
        .style({ strokeWidth: 20, strokeRadius: 0 })

      Text('Linear: strokeRadius=10 (max = strokeWidth/2)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Linear })
        .width(200).color(Color.Green)
        .style({ strokeWidth: 20, strokeRadius: 10 })

      Text('Linear: strokeRadius exceeds range (uses default)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Linear })
        .width(200).color(Color.Orange)
        .style({ strokeWidth: 20, strokeRadius: 100 })

      Text('Linear: Vertical (height > width)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 40 }) {
        Progress({ value: 30, total: 100, type: ProgressType.Linear })
          .width(20).height(150).color(Color.Blue)
          .style({ strokeWidth: 20 })
        Progress({ value: 70, total: 100, type: ProgressType.Linear })
          .width(20).height(150).color(Color.Pink)
          .style({ strokeWidth: 20 })
      }

      Text('Linear: with enableSmoothEffect').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 80, total: 100, type: ProgressType.Linear })
        .width(200).color('#cca5d61d')
        .style({ strokeWidth: 15, enableSmoothEffect: true })
    }.width('100%').margin({ top: 20 })
  }
}
