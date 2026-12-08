/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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
/*
 * 示例1: CenterLarge基础显示
 * 该示例展示bindSheet的CENTER_LARGE居中大尺寸模态样式的基本用法。
 * CENTER_LARGE是CENTER的变体，默认宽高为窗口短边的85%，
 * 居中显示在屏幕中央，适合大屏设备上的内容展示。
 */
@Entry
@Component
struct CenterLargeExample1 {
  @State isShow: boolean = false

  @Builder
  myBuilder() {
    Column() {
      Text('CenterLarge 居中大尺寸模态内容')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Image($r('app.media.startIcon'))
        .width(80)
        .height(80)
        .margin({ top: 20 })

      Text('preferType: SheetType.CENTER_LARGE')
        .fontSize(16)
        .margin({ top: 15 })
        .fontColor(Color.Gray)

      Text('默认宽高为窗口短边的85%\n居中显示在屏幕中央')
        .fontSize(14)
        .margin({ top: 10 })
        .textAlign(TextAlign.Center)
        .fontColor(Color.Gray)

      Button('关闭居中大尺寸模态')
        .margin({ top: 40 })
        .fontSize(20)
        .onClick(() => {
          this.isShow = false
        })
    }
    .width('100%')
    .height('100%')
    .justifyContent(FlexAlign.Center)
    .backgroundColor('#ffd5d5d5')
  }

  build() {
    Column() {
      Text('示例1: CenterLarge基础显示')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('preferType: SheetType.CENTER_LARGE\n居中大尺寸模态，默认宽高为窗口短边85%')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 CenterLarge 居中大尺寸模态')
        .fontSize(20)
        .margin(10)
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CENTER_LARGE,
          backgroundColor: '#ffd5d5d5',
          showClose: true,
          onWillAppear: () => {
            console.info('CenterLargeExample1 onWillAppear.')
          },
          onAppear: () => {
            console.info('CenterLargeExample1 onAppear.')
          },
          onWillDisappear: () => {
            console.info('CenterLargeExample1 onWillDisappear.')
          },
          onDisappear: () => {
            console.info('CenterLargeExample1 onDisappear.')
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
