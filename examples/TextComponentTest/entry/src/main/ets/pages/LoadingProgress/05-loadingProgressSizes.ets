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
struct struct_LoadingProgress_05_loadingProgressSizes {
  build() {
    Column({ space: 15 }) {
      Text('Size: 20x20').fontSize(9).fontColor(0xCCCCCC).width('90%')
      LoadingProgress()
        .color(Color.Blue)
        .width(20)
        .height(20)

      Text('Size: 40x40').fontSize(9).fontColor(0xCCCCCC).width('90%')
      LoadingProgress()
        .color(Color.Red)
        .width(40)
        .height(40)

      Text('Size: 60x60').fontSize(9).fontColor(0xCCCCCC).width('90%')
      LoadingProgress()
        .color(Color.Green)
        .width(60)
        .height(60)

      Text('Size: 80x80').fontSize(9).fontColor(0xCCCCCC).width('90%')
      LoadingProgress()
        .color('#ff666666')
        .width(80)
        .height(80)

      Text('Color: Resource').fontSize(9).fontColor(0xCCCCCC).width('90%')
      LoadingProgress()
        .color($r('sys.color.ohos_id_color_text_secondary'))
        .width(60)
        .height(60)

      Text('enableLoading: false (hidden animation)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      LoadingProgress()
        .color(Color.Blue)
        .enableLoading(false)
        .width(60)
        .height(60)

      Text('Row: Multiple LoadingProgress').fontSize(9).fontColor(0xCCCCCC).width('90%')
      Row({ space: 20 }) {
        LoadingProgress().color(Color.Blue).width(30).height(30)
        LoadingProgress().color(Color.Red).width(30).height(30)
        LoadingProgress().color(Color.Green).width(30).height(30)
      }
    }.width('100%').margin({ top: 20 })
  }
}
