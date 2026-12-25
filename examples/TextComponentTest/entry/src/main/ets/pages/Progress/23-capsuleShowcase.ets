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
struct struct_Progress_23_capsuleShowcase {
  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('Capsule: basic with percentage').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 50, total: 100, type: ProgressType.Capsule })
          .width(200).height(40).color(Color.Blue)
          .style({ showDefaultPercentage: true })

        Text('Capsule: custom content text').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 65, total: 100, type: ProgressType.Capsule })
          .width(200).height(40).color(Color.Green)
          .style({ content: '65% Complete' })

        Text('Capsule: with status LOADING').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 80, total: 100, type: ProgressType.Capsule })
          .width(200).height(40).color(Color.Orange)
          .style({ status: ProgressStatus.LOADING, showDefaultPercentage: true })

        Text('Capsule: with smoothEffect false').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 45, total: 100, type: ProgressType.Capsule })
          .width(200).height(40).color(Color.Red)
          .style({ enableSmoothEffect: false, showDefaultPercentage: true })

        Text('Capsule: with scanEffect').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 55, total: 100, type: ProgressType.Capsule })
          .width(200).height(40).color('#cca5d61d')
          .style({ showDefaultPercentage: true, enableScanEffect: true })

        Text('Capsule: gradient color').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 70, total: 100, type: ProgressType.Capsule })
          .width(200).height(40)
          .color(new LinearGradient([{ color: '#A5A5AF', offset: 0 }, { color: '#67666C', offset: 1 }]))
          .style({ showDefaultPercentage: true })

        Text('Capsule: different heights comparison').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Column({ space: 8 }) {
          Progress({ value: 50, total: 100, type: ProgressType.Capsule })
            .width(200).height(20).color(Color.Blue)
            .style({ showDefaultPercentage: true })
          Progress({ value: 50, total: 100, type: ProgressType.Capsule })
            .width(200).height(40).color(Color.Blue)
            .style({ showDefaultPercentage: true })
          Progress({ value: 50, total: 100, type: ProgressType.Capsule })
            .width(200).height(60).color(Color.Blue)
            .style({ showDefaultPercentage: true })
        }

        Text('Capsule: total != 100 with percentage').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 3, total: 10, type: ProgressType.Capsule })
          .width(200).height(40).color(Color.Gray)
          .style({ showDefaultPercentage: true })

        Text('Capsule: with padding and margin').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 100, total: 100, type: ProgressType.Capsule })
          .width(200).height(40).color(Color.Blue)
          .style({ showDefaultPercentage: true })
          .padding(5)
          .margin({ top: 5, bottom: 5 })

        Text('Capsule: large size').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 60, total: 100, type: ProgressType.Capsule })
          .width(300).height(50).color(Color.Green)
          .style({ content: 'Downloading 60%', fontColor: Color.White })
      }.width('100%').margin({ top: 20 })
    }
  }
}
