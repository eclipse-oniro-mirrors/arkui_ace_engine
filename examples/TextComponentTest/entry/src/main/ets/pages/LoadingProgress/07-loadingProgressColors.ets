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
struct struct_LoadingProgress_07_colors {
  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('Color: Color.Red').fontSize(9).fontColor(0xCCCCCC).width('90%')
        LoadingProgress()
          .color(Color.Red)
          .width(60)
          .height(60)

        Text('Color: Color.Blue').fontSize(9).fontColor(0xCCCCCC).width('90%')
        LoadingProgress()
          .color(Color.Blue)
          .width(60)
          .height(60)

        Text('Color: Color.Green').fontSize(9).fontColor(0xCCCCCC).width('90%')
        LoadingProgress()
          .color(Color.Green)
          .width(60)
          .height(60)

        Text('Color: hex #ff007dff').fontSize(9).fontColor(0xCCCCCC).width('90%')
        LoadingProgress()
          .color('#ff007dff')
          .width(60)
          .height(60)

        Text('Color: hex #ffa5d61d').fontSize(9).fontColor(0xCCCCCC).width('90%')
        LoadingProgress()
          .color('#ffa5d61d')
          .width(60)
          .height(60)

        Text('Color: hex with alpha #80FF0000').fontSize(9).fontColor(0xCCCCCC).width('90%')
        LoadingProgress()
          .color('#80FF0000')
          .width(60)
          .height(60)

        Text('Color: Color.Black').fontSize(9).fontColor(0xCCCCCC).width('90%')
        LoadingProgress()
          .color(Color.Black)
          .width(60)
          .height(60)
          .backgroundColor('#f5f5f5')
          .borderRadius(8)

        Text('Color: not set (default blue)').fontSize(9).fontColor(0xCCCCCC).width('90%')
        LoadingProgress()
          .width(60)
          .height(60)

        Text('Row: multiple colors together').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Row({ space: 15 }) {
          LoadingProgress().color(Color.Red).width(30).height(30)
          LoadingProgress().color(Color.Orange).width(30).height(30)
          LoadingProgress().color(Color.Yellow).width(30).height(30)
          LoadingProgress().color(Color.Green).width(30).height(30)
          LoadingProgress().color(Color.Blue).width(30).height(30)
        }
      }.width('100%').margin({ top: 20 })
    }
  }
}
