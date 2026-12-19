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
struct struct_Progress_22_edgeCases {
  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('Ring: value 0 (empty ring)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 0, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Blue).style({ strokeWidth: 20 })

        Text('Ring: value = total (full ring)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 100, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Blue).style({ strokeWidth: 20 })

        Text('Ring: value > total (capped to full)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 150, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Red).style({ strokeWidth: 20 })

        Text('Ring: negative value (treated as 0)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: -20, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Green).style({ strokeWidth: 20 })

        Text('Ring: total 0').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 50, total: 0, type: ProgressType.Ring })
          .width(80).color(Color.Orange).style({ strokeWidth: 20 })

        Text('Linear: value 0').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 0, total: 100, type: ProgressType.Linear })
          .width(200).color(Color.Blue).style({ strokeWidth: 15 })

        Text('Linear: value = total').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 100, total: 100, type: ProgressType.Linear })
          .width(200).color(Color.Blue).style({ strokeWidth: 15 })

        Text('Capsule: value 0').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 0, total: 100, type: ProgressType.Capsule })
          .width(200).height(40).color(Color.Blue)
          .style({ showDefaultPercentage: true })

        Text('Capsule: value = total').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 100, total: 100, type: ProgressType.Capsule })
          .width(200).height(40).color(Color.Green)
          .style({ showDefaultPercentage: true })

        Text('Ring: strokeWidth 0 (uses default)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 50, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Pink).style({ strokeWidth: 0 })

        Text('Ring: negative strokeWidth').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 50, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Brown).style({ strokeWidth: -10 })

        Text('Ring: strokeWidth >= diameter').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 50, total: 100, type: ProgressType.Ring })
          .width(80).color(Color.Purple).style({ strokeWidth: 100 })

        Text('Linear: very large strokeWidth').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 50, total: 100, type: ProgressType.Linear })
          .width(200).color('#cca5d61d').style({ strokeWidth: 200 })
      }.width('100%').margin({ top: 20 })
    }
  }
}
