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
 * 示例5: CenterLarge onWillDismiss关闭原因拦截
 * 该示例展示bindSheet的CENTER_LARGE居中大尺寸模态样式的onWillDismiss回调。
 * 通过DismissSheetAction.reason获取关闭操作类型，根据不同原因决定是否关闭。
 */
@Entry
@Component
struct CenterLargeExample5 {
  @State isShow: boolean = false
  @State logText: string = '请尝试关闭居中大尺寸模态...'
  @State reasonText: string = ''

  private getReasonString(reason: DismissReason): string {
    switch (reason) {
      case DismissReason.PRESS_BACK:
        return 'PRESS_BACK (点击返回键)'
      case DismissReason.TOUCH_OUTSIDE:
        return 'TOUCH_OUTSIDE (点击外部区域)'
      case DismissReason.CLOSE_BUTTON:
        return 'CLOSE_BUTTON (点击关闭按钮)'
      case DismissReason.SLIDE:
        return 'SLIDE (侧滑关闭)'
      case DismissReason.SLIDE_DOWN:
        return 'SLIDE_DOWN (下滑关闭)'
      default:
        return 'UNKNOWN (' + reason + ')'
    }
  }

  @Builder
  myBuilder() {
    Column() {
      Text('onWillDismiss 关闭原因拦截')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('尝试通过不同方式关闭居中大尺寸模态\n查看关闭原因是否被正确拦截')
        .fontSize(16)
        .margin({ top: 20 })
        .textAlign(TextAlign.Center)
        .fontColor(Color.Gray)

      Column() {
        Text('上次关闭原因:')
          .fontSize(16)
          .margin({ bottom: 5 })

        Text(this.reasonText)
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .fontColor('#ffFF0000')
      }
      .margin({ top: 30 })
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)

      Button('允许关闭并退出')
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
      Text('示例5: CenterLarge onWillDismiss')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('注册onWillDismiss后可获取关闭操作类型(DismissReason)\n根据reason参数自主决定是否关闭')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 CenterLarge 居中大尺寸模态')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.logText = '请尝试关闭居中大尺寸模态...'
          this.reasonText = ''
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CENTER_LARGE,
          backgroundColor: '#ffd5d5d5',
          showClose: true,
          onWillDismiss: (dismissSheetAction: DismissSheetAction) => {
            let reasonStr = this.getReasonString(dismissSheetAction.reason)
            this.reasonText = reasonStr
            this.logText = `关闭原因: ${reasonStr}\n已允许关闭`
            dismissSheetAction.dismiss()
          },
          onDisappear: () => {
            this.logText = '居中大尺寸模态已关闭。' + (this.reasonText ? '最后原因: ' + this.reasonText : '')
          },
        })

      Text(this.logText)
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
