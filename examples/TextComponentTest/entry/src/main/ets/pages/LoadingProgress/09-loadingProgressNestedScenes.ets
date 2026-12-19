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
struct struct_LoadingProgress_09_nestedScenes {
  @State showDialog: boolean = true;
  @State isRefreshing: boolean = true;
  @State isLoading: boolean = true;

  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('Dialog: loading dialog content').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Column() {
          LoadingProgress()
            .color('#ff007dff')
            .enableLoading(this.showDialog)
            .width(50)
            .height(50)
          Text('Processing request...').fontSize(14).fontColor('#ff182431').margin({ top: 10 })
          Text(this.showDialog ? 'Please wait' : 'Completed')
            .fontSize(12).fontColor('#ff666666').margin({ top: 5 })
        }
        .padding(20)
        .borderRadius(12)
        .backgroundColor('#f5f5f5')
        .alignItems(HorizontalAlign.Center)

        Row({ space: 10 }) {
          Button('Toggle Dialog')
            .onClick(() => {
              this.showDialog = !this.showDialog;
            })
        }

        Text('Footer: pull-to-refresh footer').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Column() {
          Text('Content area').fontSize(14).fontColor('#ff182431').padding(15)
          Row({ space: 10 }) {
            LoadingProgress()
              .color(Color.Orange)
              .enableLoading(this.isRefreshing)
              .width(25)
              .height(25)
            Text(this.isRefreshing ? 'Refreshing...' : 'Refresh done')
              .fontSize(12).fontColor('#ff666666')
          }
          .width('100%')
          .padding(10)
          .backgroundColor('#f9f9f9')
          .justifyContent(FlexAlign.Center)
        }
        .width('90%')
        .borderRadius(10)
        .backgroundColor('#fff')

        Row({ space: 10 }) {
          Button('Toggle Refresh')
            .onClick(() => {
              this.isRefreshing = !this.isRefreshing;
            })
        }

        Text('Row: loading in a button-like container').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Row({ space: 10 }) {
          Row({ space: 8 }) {
            LoadingProgress().color(Color.White).width(20).height(20)
            Text('Loading...').fontSize(14).fontColor(Color.White)
          }
          .padding({ left: 15, right: 15, top: 8, bottom: 8 })
          .backgroundColor(Color.Blue)
          .borderRadius(20)

          Row({ space: 8 }) {
            LoadingProgress().color(Color.White).enableLoading(false).width(20).height(20)
            Text('Ready').fontSize(14).fontColor(Color.White)
          }
          .padding({ left: 15, right: 15, top: 8, bottom: 8 })
          .backgroundColor(Color.Green)
          .borderRadius(20)
        }

        Text('Stack: loading overlay on content').fontSize(9).fontColor(0xCCCCCC).width('90%')
        Stack() {
          Column() {
            Text('Background content').fontSize(14).fontColor('#ff182431')
            Text('This is behind the loading').fontSize(12).fontColor('#ff999999')
          }
          .width('90%')
          .height(80)
          .backgroundColor('#f5f5f5')
          .borderRadius(10)
          .justifyContent(FlexAlign.Center)

          if (this.isLoading) {
            LoadingProgress()
              .color(Color.Blue)
              .width(40)
              .height(40)
          }
        }
        .width('90%')
        .height(80)

        Row({ space: 10 }) {
          Button('Toggle Overlay')
            .onClick(() => {
              this.isLoading = !this.isLoading;
            })
        }
      }.width('100%').margin({ top: 20 })
    }
  }
}
