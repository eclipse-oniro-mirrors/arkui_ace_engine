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
struct struct_LoadingProgress_03_enableLoadingToggle {
  @State isLoading: boolean = true;
  @State colorIndex: number = 0;
  public colors: Array<ResourceColor> = [Color.Blue, Color.Red, Color.Green, '#ff666666'];

  build() {
    Column({ space: 15 }) {
      Text('enableLoading: ' + this.isLoading)
        .fontSize(12).fontColor(0xCCCCCC).width('90%')

      LoadingProgress()
        .color(this.colors[this.colorIndex])
        .enableLoading(this.isLoading)
        .width(80)
        .height(80)

      Text('Different Sizes').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 20 }) {
        LoadingProgress()
          .color(Color.Blue)
          .enableLoading(this.isLoading)
          .width(30)
          .height(30)
        LoadingProgress()
          .color(Color.Blue)
          .enableLoading(this.isLoading)
          .width(50)
          .height(50)
        LoadingProgress()
          .color(Color.Blue)
          .enableLoading(this.isLoading)
          .width(100)
          .height(100)
      }

      Row({ space: 10 }) {
        Button('Toggle Loading')
          .onClick(() => {
            this.isLoading = !this.isLoading;
          })
        Button('Switch Color')
          .onClick(() => {
            this.colorIndex = (this.colorIndex + 1) % this.colors.length;
          })
      }
    }.width('100%').margin({ top: 20 })
  }
}
