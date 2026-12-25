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
struct struct_LoadingProgress_04_loadingProgressScenes {
  @State loadingList: boolean[] = [true, true, true, true, true];

  build() {
    Scroll() {
      Column({ space: 10 }) {
        Text('Loading List Scene').fontSize(12).fontColor(0xCCCCCC).width('90%')
        ForEach(this.loadingList, (item: boolean, index: number) => {
          Row({ space: 15 }) {
            LoadingProgress()
              .color(Color.Blue)
              .enableLoading(item)
              .width(40)
              .height(40)
            Text('Loading item ' + (index + 1))
              .fontSize(14)
              .fontColor('#ff182431')
          }
          .width('90%')
          .padding(10)
          .borderRadius(8)
          .backgroundColor('#f5f5f5')
        }, (item: boolean, index: number) => index.toString())

        Text('Card Loading Scene').fontSize(12).fontColor(0xCCCCCC).width('90%')
        Row({ space: 20 }) {
          Column() {
            LoadingProgress()
              .color('#ff007dff')
              .width(60)
              .height(60)
            Text('Uploading')
              .fontSize(12)
              .fontColor('#ff182431')
              .margin({ top: 5 })
          }
          .padding(15)
          .borderRadius(10)
          .backgroundColor('#f5f5f5')

          Column() {
            LoadingProgress()
              .color(Color.Orange)
              .width(60)
              .height(60)
            Text('Downloading')
              .fontSize(12)
              .fontColor('#ff182431')
              .margin({ top: 5 })
          }
          .padding(15)
          .borderRadius(10)
          .backgroundColor('#f5f5f5')
        }

        Button('Toggle All')
          .onClick(() => {
            this.loadingList = this.loadingList.map((item: boolean) => !item);
          })
      }.width('100%').margin({ top: 20 })
    }
  }
}
