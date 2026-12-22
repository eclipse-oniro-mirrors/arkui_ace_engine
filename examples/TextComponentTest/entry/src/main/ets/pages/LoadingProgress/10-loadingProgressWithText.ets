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
struct struct_LoadingProgress_10_withText {
  @State loadingTexts: string[] = ['Loading...', 'Processing...', 'Almost done...', 'Complete!'];
  @State currentIndex: number = 0;
  @State isLoading: boolean = true;

  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('LoadingProgress paired with text labels').fontSize(9).fontColor(0xCCCCCC).width('90%')

        Column() {
          LoadingProgress()
            .color(Color.Blue)
            .enableLoading(this.isLoading)
            .width(60)
            .height(60)
          Text(this.loadingTexts[this.currentIndex])
            .fontSize(14)
            .fontColor('#ff182431')
            .margin({ top: 10 })
        }
        .padding(20)
        .borderRadius(12)
        .backgroundColor('#f5f5f5')

        Row({ space: 10 }) {
          Button('Next Status')
            .onClick(() => {
              this.currentIndex = (this.currentIndex + 1) % this.loadingTexts.length;
              this.isLoading = this.currentIndex < 3;
            })
          Button('Reset')
            .onClick(() => {
              this.currentIndex = 0;
              this.isLoading = true;
            })
        }

        Text('Row: loading + percentage text').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Row({ space: 10 }) {
          LoadingProgress().color(Color.Green).width(30).height(30)
          Text('50%').fontSize(12).fontColor('#ff182431')
        }

        Text('Row: loading + status text').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Row({ space: 10 }) {
          LoadingProgress().color(Color.Orange).width(25).height(25)
          Text('Syncing data...').fontSize(12).fontColor('#ff182431')
        }

        Text('Column: loading with subtitle').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Column() {
          LoadingProgress().color('#ff007dff').width(40).height(40)
          Text('Fetching content').fontSize(13).fontColor('#ff182431').margin({ top: 5 })
          Text('This may take a few seconds').fontSize(10).fontColor('#ff999999').margin({ top: 2 })
        }
        .padding(15)
        .borderRadius(10)
        .backgroundColor('#f9f9f9')

        Text('Row: multiple loading indicators with labels').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Row({ space: 25 }) {
          Column() {
            LoadingProgress().color(Color.Red).width(30).height(30)
            Text('Task A').fontSize(10).fontColor('#ff182431').margin({ top: 3 })
          }
          Column() {
            LoadingProgress().color(Color.Blue).width(30).height(30)
            Text('Task B').fontSize(10).fontColor('#ff182431').margin({ top: 3 })
          }
          Column() {
            LoadingProgress().color(Color.Green).enableLoading(false).width(30).height(30)
            Text('Task C').fontSize(10).fontColor('#ff182431').margin({ top: 3 })
          }
        }
      }.width('100%').margin({ top: 20 })
    }
  }
}
