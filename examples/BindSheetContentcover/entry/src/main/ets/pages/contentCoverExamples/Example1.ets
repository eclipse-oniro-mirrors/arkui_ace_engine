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
 * 示例1: ContentCover基础显示与modalTransition转场
 * 该示例展示bindSheet的CONTENT_COVER全屏模态样式的基本用法，
 * 并演示ModalTransition.DEFAULT（默认上下切换）转场效果。
 */
@Entry
@Component
struct ContentCoverExample1 {
  @State isShow: boolean = false

  @Builder
  myBuilder() {
    Column() {
      Text('ContentCover 全屏模态内容')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Image($r('app.media.startIcon'))
        .width(80)
        .height(80)
        .margin({ top: 20 })

      Button('关闭全屏模态')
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
      Text('示例1: ContentCover基础显示')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('modalTransition: ModalTransition.DEFAULT\n全屏模态上下切换动画转场')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 ContentCover 全屏模态')
        .fontSize(20)
        .margin(10)
        .bindSheet(this.isShow, this.myBuilder(), {
          modalTransition: ModalTransition.DEFAULT,
          preferType: SheetType.CONTENT_COVER,
          backgroundColor: '#ffd5d5d5',
          onWillAppear: () => {
            console.info('ContentCoverExample1 onWillAppear.')
          },
          onAppear: () => {
            console.info('ContentCoverExample1 onAppear.')
          },
          onWillDisappear: () => {
            console.info('ContentCoverExample1 onWillDisappear.')
          },
          onDisappear: () => {
            console.info('ContentCoverExample1 onDisappear.')
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
