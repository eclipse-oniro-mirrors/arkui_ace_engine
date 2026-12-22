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
struct struct_Progress_20_eclipseShowcase {
  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('Eclipse: with padding and border').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 50, total: 100, type: ProgressType.Eclipse })
          .width(80).color(Color.Blue)
          .padding(10)
          .border({ width: 2, color: Color.Gray })

        Text('Eclipse: value 0').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 0, total: 100, type: ProgressType.Eclipse })
          .width(80).color(Color.Red)

        Text('Eclipse: value 100 (full)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 100, total: 100, type: ProgressType.Eclipse })
          .width(80).color(Color.Green)

        Text('Eclipse: with smoothEffect true').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 40, total: 100, type: ProgressType.Eclipse })
          .width(80).color(Color.Orange)
          .style({ enableSmoothEffect: true })

        Text('Eclipse: with smoothEffect false').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 40, total: 100, type: ProgressType.Eclipse })
          .width(80).color(Color.Orange)
          .style({ enableSmoothEffect: false })

        Text('Eclipse: with backgroundColor').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 60, total: 100, type: ProgressType.Eclipse })
          .width(80).color(Color.White)
          .backgroundColor(Color.Black)
          .borderRadius(10)

        Text('Eclipse: with gradient color').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 70, total: 100, type: ProgressType.Eclipse })
          .width(80).color(new LinearGradient([{ color: '#87BDF9', offset: 0 },
            { color: '#3662F0', offset: 1 }]))

        Text('Eclipse: LOADING status').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 50, total: 100, type: ProgressType.Eclipse })
          .width(80).color(Color.Purple)
          .style({ status: ProgressStatus.LOADING })

        Text('Eclipse: PROGRESSING status').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 50, total: 100, type: ProgressType.Eclipse })
          .width(80).color(Color.Purple)
          .style({ status: ProgressStatus.PROGRESSING })

        Text('Eclipse: value > total (capped)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Progress({ value: 150, total: 100, type: ProgressType.Eclipse })
          .width(80).color(Color.Brown)

        Text('Eclipse: total != 100').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Row({ space: 30 }) {
          Progress({ value: 3, total: 10, type: ProgressType.Eclipse })
            .width(60).color(Color.Blue)
          Progress({ value: 7, total: 10, type: ProgressType.Eclipse })
            .width(60).color(Color.Red)
        }
      }.width('100%').margin({ top: 20 })
    }
  }
}
