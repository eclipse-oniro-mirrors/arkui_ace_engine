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
struct struct_LoadingProgress_08_interactive {
  @State isLoading: boolean = true;
  @State isVisible: boolean = true;
  @State currentColor: number = 0;
  @State currentSize: number = 60;
  public colorArr: Array<ResourceColor> = [Color.Blue, Color.Red, Color.Green, '#ff007dff', '#ffa5d61d'];

  build() {
    Scroll() {
      Column({ space: 15 }) {
        Text('enableLoading: ' + this.isLoading + ', visible: ' + (this.isVisible ? 'Yes' : 'No'))
          .fontSize(12).fontColor(0xCCCCCC).width('90%')
        Text('color index: ' + this.currentColor + ', size: ' + this.currentSize)
          .fontSize(12).fontColor(0xCCCCCC).width('90%')

        LoadingProgress()
          .color(this.colorArr[this.currentColor])
          .enableLoading(this.isLoading)
          .visibility(this.isVisible ? Visibility.Visible : Visibility.Hidden)
          .width(this.currentSize)
          .height(this.currentSize)

        Row({ space: 10 }) {
          Button('Toggle Loading')
            .onClick(() => {
              this.isLoading = !this.isLoading;
            })
          Button('Toggle Visibility')
            .onClick(() => {
              this.isVisible = !this.isVisible;
            })
        }

        Row({ space: 10 }) {
          Button('Switch Color')
            .onClick(() => {
              this.currentColor = (this.currentColor + 1) % this.colorArr.length;
            })
        }

        Row({ space: 10 }) {
          Button('Size 20')
            .onClick(() => {
              this.currentSize = 20;
            })
          Button('Size 60')
            .onClick(() => {
              this.currentSize = 60;
            })
          Button('Size 100')
            .onClick(() => {
              this.currentSize = 100;
            })
        }

        Row({ space: 10 }) {
          Button('Reset')
            .onClick(() => {
              this.isLoading = true;
              this.isVisible = true;
              this.currentColor = 0;
              this.currentSize = 60;
            })
        }

        Text('LoadingProgress with border and background').fontSize(9).fontColor(0xCCCCCC).width('90%')
        LoadingProgress()
          .color(Color.White)
          .enableLoading(this.isLoading)
          .width(60)
          .height(60)
          .backgroundColor(Color.Black)
          .borderRadius(10)
          .border({ width: 2, color: Color.Gray })

        Text('LoadingProgress with padding and margin').fontSize(9).fontColor(0xCCCCCC).width('90%')
        LoadingProgress()
          .color(Color.Blue)
          .width(50)
          .height(50)
          .padding(15)
          .margin({ top: 10, bottom: 10 })
          .backgroundColor('#f5f5f5')
          .borderRadius(8)
      }.width('100%').margin({ top: 20 })
    }
  }
}
