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
struct struct_Progress_15_capsuleTextPercentage {
  build() {
    Column({ space: 15 }) {
      Text('Capsule: showDefaultPercentage true').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 33, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Blue)
        .style({ showDefaultPercentage: true })

      Text('Capsule: showDefaultPercentage + content (content takes priority)')
        .fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Green)
        .style({
          content: 'Downloading 50%',
          showDefaultPercentage: true
        })

      Text('Capsule: custom font and fontColor').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 75, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Orange)
        .style({
          content: '75%',
          font: { size: 16, weight: FontWeight.Bold, style: FontStyle.Italic },
          fontColor: Color.White
        })

      Text('Capsule: borderColor and borderWidth').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 60, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Red)
        .style({
          borderColor: Color.Blue,
          borderWidth: 2,
          showDefaultPercentage: true
        })

      Text('Capsule: Vertical (height > width)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 40 }) {
        Progress({ value: 30, total: 100, type: ProgressType.Capsule })
          .width(40).height(200).color(Color.Blue)
          .style({ showDefaultPercentage: true })
        Progress({ value: 70, total: 100, type: ProgressType.Capsule })
          .width(40).height(200).color(Color.Green)
          .style({ content: '70%', fontColor: Color.White })
      }

      Text('Capsule: scanEffect + percentage').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 45, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color('#cca5d61d')
        .style({
          showDefaultPercentage: true,
          enableScanEffect: true
        })

      Text('Capsule: full (100%)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 100, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Blue)
        .style({ showDefaultPercentage: true })
    }.width('100%').margin({ top: 20 })
  }
}
