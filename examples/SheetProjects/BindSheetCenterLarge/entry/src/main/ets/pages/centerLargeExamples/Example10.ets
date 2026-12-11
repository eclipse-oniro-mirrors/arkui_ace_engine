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
 * 示例10: CenterLarge综合示例_多接口组合
 * 该示例将bindSheet的CENTER_LARGE居中大尺寸模态样式的多个接口组合使用，
 * 包括blurStyle、shouldDismiss、onWillDismiss、生命周期回调、
 * 尺寸变化回调、类型变化回调等。
 */
@Entry
@Component
struct CenterLargeExample10 {
  @State isShow: boolean = false
  @State logText: string = ''
  @State eventCount: number = 0
  @State bgColor: ResourceColor = '#ffd5d5d5'
  @State currentBlur: BlurStyle = BlurStyle.Thick
  @State heightValue: string = ''
  @State widthValue: string = ''
  @State typeValue: string = ''
  @State dismissReasonText: string = ''
  @State allowDismiss: boolean = true

  private addLog(msg: string): void {
    this.eventCount++
    let time = new Date().toLocaleTimeString()
    this.logText = `[${this.eventCount}] ${time} ${msg}\n` + this.logText
  }

  private getSheetTypeString(type: SheetType): string {
    switch (type) {
      case SheetType.BOTTOM: return 'BOTTOM'
      case SheetType.CENTER: return 'CENTER'
      case SheetType.POPUP: return 'POPUP'
      case SheetType.SIDE: return 'SIDE'
      case SheetType.CONTENT_COVER: return 'CONTENT_COVER'
      case SheetType.CENTER_LARGE: return 'CENTER_LARGE'
      default: return 'UNKNOWN'
    }
  }

  @Builder
  myBuilder() {
    Column() {
      Text('综合示例: 多接口组合')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Column() {
        Text('已注册接口:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 10 })

        Text('preferType: CENTER_LARGE')
          .fontSize(14)
          .margin({ top: 3 })
        Text('backgroundColor: ' + this.bgColor)
          .fontSize(14)
          .margin({ top: 3 })
        Text('blurStyle: Thick')
          .fontSize(14)
          .margin({ top: 3 })
        Text('shouldDismiss: 已注册')
          .fontSize(14)
          .margin({ top: 3 })
        Text('onWillDismiss: 已注册')
          .fontSize(14)
          .margin({ top: 3 })
        Text('onHeightDidChange: 已注册')
          .fontSize(14)
          .margin({ top: 3 })
        Text('onWidthDidChange: 已注册')
          .fontSize(14)
          .margin({ top: 3 })
        Text('onTypeDidChange: 已注册')
          .fontSize(14)
          .margin({ top: 3 })
      }
      .margin({ top: 20 })
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)

      Column() {
        Text('实时数据:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 5 })
        Text('Height: ' + this.heightValue)
          .fontSize(14)
          .margin({ top: 3 })
        Text('Width: ' + this.widthValue)
          .fontSize(14)
          .margin({ top: 3 })
        Text('Type: ' + this.typeValue)
          .fontSize(14)
          .margin({ top: 3 })
        Text('DismissReason: ' + this.dismissReasonText)
          .fontSize(14)
          .margin({ top: 3 })
      }
      .margin({ top: 20 })
      .padding(15)
      .backgroundColor('#fff0f0f0')
      .borderRadius(12)

      Row() {
        Text('允许关闭: ')
          .fontSize(16)
        Toggle({ type: ToggleType.Switch, isOn: this.allowDismiss })
          .onChange((isOn: boolean) => {
            this.allowDismiss = isOn
          })
      }
      .margin({ top: 20 })

      Button('关闭居中大尺寸模态')
        .margin({ top: 20 })
        .fontSize(18)
        .onClick(() => {
          this.isShow = false
        })
    }
    .width('100%')
    .height('100%')
    .justifyContent(FlexAlign.Center)
    .backgroundColor(this.bgColor)
  }

  build() {
    Column() {
      Text('示例10: CenterLarge综合示例')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 10 })

      Text('组合blurStyle + backgroundColor\n+ shouldDismiss + onWillDismiss\n+ 生命周期回调 + 尺寸/类型回调')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 20 })

      Button('显示 CenterLarge 综合示例')
        .fontSize(18)
        .margin({ bottom: 20 })
        .onClick(() => {
          this.logText = ''
          this.eventCount = 0
          this.heightValue = ''
          this.widthValue = ''
          this.typeValue = ''
          this.dismissReasonText = ''
          this.allowDismiss = true
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CENTER_LARGE,
          backgroundColor: this.bgColor,
          blurStyle: this.currentBlur,
          showClose: true,
          onWillAppear: () => {
            this.addLog('onWillAppear')
          },
          onAppear: () => {
            this.addLog('onAppear')
          },
          onWillDisappear: () => {
            this.addLog('onWillDisappear')
          },
          onDisappear: () => {
            this.addLog('onDisappear')
          },
          shouldDismiss: (sheetDismiss: SheetDismiss) => {
            this.addLog('shouldDismiss triggered, allow=' + this.allowDismiss)
            if (this.allowDismiss) {
              sheetDismiss.dismiss()
            }
          },
          onWillDismiss: (dismissSheetAction: DismissSheetAction) => {
            let reason = dismissSheetAction.reason
            let reasonStr = ''
            switch (reason) {
              case DismissReason.PRESS_BACK: reasonStr = 'PRESS_BACK'; break
              case DismissReason.TOUCH_OUTSIDE: reasonStr = 'TOUCH_OUTSIDE'; break
              case DismissReason.CLOSE_BUTTON: reasonStr = 'CLOSE_BUTTON'; break
              case DismissReason.SLIDE: reasonStr = 'SLIDE'; break
              case DismissReason.SLIDE_DOWN: reasonStr = 'SLIDE_DOWN'; break
              default: reasonStr = 'UNKNOWN'; break
            }
            this.dismissReasonText = reasonStr
            this.addLog('onWillDismiss reason=' + reasonStr)
            dismissSheetAction.dismiss()
          },
          onHeightDidChange: (height: number) => {
            this.heightValue = height + 'px'
            this.addLog('onHeightDidChange=' + height)
          },
          onWidthDidChange: (width: number) => {
            this.widthValue = width + 'px'
            this.addLog('onWidthDidChange=' + width)
          },
          onTypeDidChange: (type: SheetType) => {
            this.typeValue = this.getSheetTypeString(type)
            this.addLog('onTypeDidChange=' + this.getSheetTypeString(type))
          },
        })

      Scroll() {
        Column() {
          Text(this.logText)
            .fontSize(13)
            .fontColor('#ff333333')
            .width('100%')
            .padding(8)
        }
        .width('100%')
      }
      .width('90%')
      .height('35%')
      .backgroundColor('#fff5f5f5')
      .borderRadius(10)
    }
    .justifyContent(FlexAlign.Start)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
