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
 * 示例8: CenterLarge动态切换preferType场景
 * 该示例展示在半模态显示期间动态切换preferType，
 * 在CENTER_LARGE、CENTER、BOTTOM、POPUP等样式之间切换，
 * 并通过onTypeDidChange回调记录样式变化。
 */
@Entry
@Component
struct CenterLargeExample8 {
  @State isShow: boolean = false
  @State currentType: SheetType = SheetType.CENTER_LARGE
  @State typeIndex: number = 0
  @State typeText: string = 'CENTER_LARGE'
  @State logText: string = ''
  @State switchCount: number = 0

  private typeList: SheetType[] = [
    SheetType.CENTER_LARGE, SheetType.CENTER, SheetType.BOTTOM, SheetType.POPUP, SheetType.CENTER_LARGE
  ]
  private typeNames: string[] = [
    'CENTER_LARGE', 'CENTER', 'BOTTOM', 'POPUP', 'CENTER_LARGE'
  ]

  private addLog(msg: string): void {
    let time = new Date().toLocaleTimeString()
    this.logText = `[${time}] ${msg}\n` + this.logText
  }

  private getSheetTypeString(type: SheetType): string {
    switch (type) {
      case SheetType.BOTTOM: return 'BOTTOM(0)'
      case SheetType.CENTER: return 'CENTER(1)'
      case SheetType.POPUP: return 'POPUP(2)'
      case SheetType.SIDE: return 'SIDE(3)'
      case SheetType.CONTENT_COVER: return 'CONTENT_COVER(4)'
      case SheetType.CENTER_LARGE: return 'CENTER_LARGE(5)'
      default: return 'UNKNOWN(' + type + ')'
    }
  }

  @Builder
  myBuilder() {
    Column() {
      Text('动态切换 preferType')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前样式: ' + this.typeNames[this.typeIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Text('onTypeDidChange: ' + this.typeText)
        .fontSize(16)
        .margin({ top: 10 })
        .fontColor('#ffFF0000')

      Text('切换次数: ' + this.switchCount)
        .fontSize(16)
        .margin({ top: 10 })
        .fontColor(Color.Gray)

      Button('切换到下一个样式')
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.typeIndex = (this.typeIndex + 1) % this.typeList.length
          this.currentType = this.typeList[this.typeIndex]
          this.switchCount++
          this.addLog('手动切换到: ' + this.typeNames[this.typeIndex])
        })

      Button('关闭半模态')
        .margin({ top: 20 })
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
      Text('示例8: CenterLarge动态切换preferType')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('在半模态显示期间动态切换preferType\n从CENTER_LARGE切换到CENTER/BOTTOM/POPUP等\n验证onTypeDidChange回调是否正确触发')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 CenterLarge 居中大尺寸模态')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.typeIndex = 0
          this.currentType = this.typeList[0]
          this.typeText = '未触发'
          this.logText = ''
          this.switchCount = 0
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: this.currentType,
          backgroundColor: '#ffd5d5d5',
          showClose: true,
          onTypeDidChange: (type: SheetType) => {
            this.typeText = this.getSheetTypeString(type)
            this.addLog('onTypeDidChange: ' + this.getSheetTypeString(type))
          },
          onAppear: () => {
            this.addLog('onAppear: 初始样式=' + this.typeNames[this.typeIndex])
          },
          onDisappear: () => {
            this.addLog('onDisappear')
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
      .padding(10)
    }
    .justifyContent(FlexAlign.Start)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
