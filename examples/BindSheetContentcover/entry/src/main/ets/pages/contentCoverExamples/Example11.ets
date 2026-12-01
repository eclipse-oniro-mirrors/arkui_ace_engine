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
 * 示例11: ContentCover ModalTransition.NONE无转场
 * 该示例展示bindSheet的CONTENT_COVER全屏模态样式设置modalTransition为NONE，
 * 全屏模态显示和关闭时无转场动画效果。
 */
@Entry
@Component
struct ContentCoverExample11 {
  @State isShow: boolean = false
  @State showLog: string = '点击按钮显示无转场动画的全屏模态'

  @Builder
  myBuilder() {
    Column() {
      Text('ModalTransition.NONE')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('无转场动画')
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor(Color.Gray)

      Text('全屏模态显示和关闭时没有任何动画过渡效果\n瞬间显示/消失')
        .fontSize(14)
        .margin({ top: 20 })
        .textAlign(TextAlign.Center)
        .fontColor(Color.Gray)

      Button('关闭全屏模态(无动画)')
        .margin({ top: 40 })
        .fontSize(18)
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
      Text('示例11: ContentCover ModalTransition.NONE')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('modalTransition设置为ModalTransition.NONE\n全屏模态无转场动画，瞬间显示和消失')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 ContentCover (NONE无转场)')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.showLog = '全屏模态即将显示(无动画)...'
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CONTENT_COVER,
          backgroundColor: '#ffd5d5d5',
          modalTransition: ModalTransition.NONE,
          onWillAppear: () => {
            this.showLog = 'onWillAppear: 即将显示(无动画)'
          },
          onAppear: () => {
            this.showLog = 'onAppear: 已显示(无动画过渡)'
          },
          onWillDisappear: () => {
            this.showLog = 'onWillDisappear: 即将消失(无动画)'
          },
          onDisappear: () => {
            this.showLog = 'onDisappear: 已消失(无动画过渡)'
          },
        })

      Text(this.showLog)
        .fontSize(16)
        .margin({ top: 20 })
        .padding(15)
        .backgroundColor('#fff5f5f5')
        .borderRadius(10)
        .width('90%')
        .textAlign(TextAlign.Center)
    }
    .justifyContent(FlexAlign.Start)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
