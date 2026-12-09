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
 * 示例12: ContentCover ModalTransition.ALPHA透明度渐变
 * 该示例展示bindSheet的CONTENT_COVER全屏模态样式设置modalTransition为ALPHA，
 * 全屏模态显示和关闭时使用透明度渐变动画效果。
 */
@Entry
@Component
struct ContentCoverExample12 {
  @State isShow: boolean = false
  @State showLog: string = '点击按钮显示透明度渐变转场的全屏模态'
  @State bgAlpha: number = 0.0

  @Builder
  myBuilder() {
    Column() {
      Text('ModalTransition.ALPHA')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('透明度渐变动画')
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor(Color.Gray)

      Text('全屏模态显示和关闭时使用透明度渐变效果\n从透明渐变到不透明(显示)或从不透明渐变到透明(关闭)')
        .fontSize(14)
        .margin({ top: 20 })
        .textAlign(TextAlign.Center)
        .fontColor(Color.Gray)

      Column() {
        Text('对比三种ModalTransition:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 10 })

        Text('DEFAULT: 上下切换动画')
          .fontSize(14)
          .margin({ top: 5 })
        Text('NONE: 无转场动画')
          .fontSize(14)
          .margin({ top: 5 })
        Text('ALPHA: 透明度渐变动画 (当前)')
          .fontSize(14)
          .margin({ top: 5 })
          .fontColor('#ffFF0000')
          .fontWeight(FontWeight.Bold)
      }
      .margin({ top: 30 })
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)

      Button('关闭全屏模态(透明度渐变)')
        .margin({ top: 30 })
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
      Text('示例12: ContentCover ModalTransition.ALPHA')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('modalTransition设置为ModalTransition.ALPHA\n全屏模态使用透明度渐变转场动画')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 ContentCover (ALPHA透明度渐变)')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.showLog = '全屏模态即将显示(透明度渐变)...'
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CONTENT_COVER,
          backgroundColor: '#ffd5d5d5',
          modalTransition: ModalTransition.ALPHA,
          onWillAppear: () => {
            this.showLog = 'onWillAppear: 即将显示(透明度渐变开始)'
          },
          onAppear: () => {
            this.showLog = 'onAppear: 已显示(透明度渐变结束)'
          },
          onWillDisappear: () => {
            this.showLog = 'onWillDisappear: 即将消失(透明度渐变开始)'
          },
          onDisappear: () => {
            this.showLog = 'onDisappear: 已消失(透明度渐变结束)'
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
