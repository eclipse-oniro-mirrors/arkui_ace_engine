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
struct struct_LoadingProgress_06_loadingProgressVisibility {
  @State isLoading: boolean = true;
  @State isVisible: boolean = true;

  build() {
    Column({ space: 15 }) {
      Text('enableLoading: ' + this.isLoading + ', visibility: ' + (this.isVisible ? 'Visible' : 'Hidden'))
        .fontSize(12).fontColor(0xCCCCCC).width('90%')

      LoadingProgress()
        .color(Color.Blue)
        .enableLoading(this.isLoading)
        .visibility(this.isVisible ? Visibility.Visible : Visibility.Hidden)
        .width(60)
        .height(60)

      Text('enableLoading false (component occupies space)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row() {
        Text('Before ')
          .fontSize(12)
        LoadingProgress()
          .color(Color.Red)
          .enableLoading(false)
          .width(40)
          .height(40)
        Text(' After')
          .fontSize(12)
      }

      Text('LoadingProgress with padding and border').fontSize(9).fontColor(0xCCCCCC).width('90%')
      LoadingProgress()
        .color(Color.Green)
        .width(50)
        .height(50)
        .padding(10)
        .border({ width: 2, color: Color.Gray })
        .margin({ top: 10 })

      Text('LoadingProgress with backgroundColor').fontSize(9).fontColor(0xCCCCCC).width('90%')
      LoadingProgress()
        .color(Color.White)
        .width(60)
        .height(60)
        .backgroundColor(Color.Black)
        .borderRadius(10)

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
    }.width('100%').margin({ top: 20 })
  }
}
