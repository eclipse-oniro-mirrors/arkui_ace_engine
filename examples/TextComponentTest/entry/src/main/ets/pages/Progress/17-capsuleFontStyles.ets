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
struct struct_Progress_17_capsuleFontStyles {
  build() {
    Column({ space: 15 }) {
      Text('Capsule: font size 12 (default)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Blue)
        .style({
          content: 'Loading 50%',
          font: { size: 12 }
        })

      Text('Capsule: font size 16, Bold').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Green)
        .style({
          content: 'Loading 50%',
          font: { size: 16, weight: FontWeight.Bold }
        })

      Text('Capsule: font Italic').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 50, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Orange)
        .style({
          content: 'Loading 50%',
          font: { size: 14, style: FontStyle.Italic }
        })

      Text('Capsule: fontColor White on dark background').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 60, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Black)
        .style({
          content: '60%',
          font: { size: 14 },
          fontColor: Color.White
        })

      Text('Capsule: borderColor, borderWidth, fontColor').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 75, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color(Color.Blue)
        .style({
          borderColor: Color.Red,
          borderWidth: 3,
          content: '75%',
          font: { size: 13 },
          fontColor: Color.Red
        })

      Text('Capsule: no content, showDefaultPercentage').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Progress({ value: 40, total: 100, type: ProgressType.Capsule })
        .width(200).height(40).color('#cca5d61d')
        .style({
          showDefaultPercentage: true,
          font: { size: 14, weight: FontWeight.Medium },
          fontColor: '#ff182431'
        })
    }.width('100%').margin({ top: 20 })
  }
}
