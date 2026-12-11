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
 * 示例6: CenterLarge onTypeDidChange回调验证
 * 该示例展示bindSheet的CENTER_LARGE居中大尺寸模态样式的onTypeDidChange回调。
 * CENTER_LARGE的有效类型为CENTER，但在onTypeDidChange回调中会恢复为CENTER_LARGE。
 * 通过此示例验证回调返回的SheetType是否正确还原为CENTER_LARGE。
 */
@Entry
@Component
struct CenterLargeExample6 {
  @State isShow: boolean = false
  @State heightText: string = '未触发'
  @State widthText: string = '未触发'
  @State typeText: string = '未触发'
  @State callCount: number = 0
  @State typeChangeHistory: string = ''

  @Builder
  myBuilder() {
    Column() {
      Text('onTypeDidChange 回调验证')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Column() {
        Row() {
          Text('onHeightDidChange: ')
            .fontSize(16)
          Text(this.heightText)
            .fontSize(16)
            .fontWeight(FontWeight.Bold)
            .fontColor('#ff1890ff')
        }
        .margin({ top: 10 })

        Row() {
          Text('onWidthDidChange: ')
            .fontSize(16)
          Text(this.widthText)
            .fontSize(16)
            .fontWeight(FontWeight.Bold)
            .fontColor('#ff1890ff')
        }
        .margin({ top: 10 })

        Row() {
          Text('onTypeDidChange: ')
            .fontSize(16)
          Text(this.typeText)
            .fontSize(16)
            .fontWeight(FontWeight.Bold)
            .fontColor('#ff1890ff')
        }
        .margin({ top: 10 })
      }
      .margin({ top: 30 })
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)

      Text('回调总次数: ' + this.callCount)
        .fontSize(16)
        .margin({ top: 20 })
        .fontColor(Color.Gray)

      Column() {
        Text('类型变化历史:')
          .fontSize(14)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 5 })
        Text(this.typeChangeHistory)
          .fontSize(13)
          .fontColor('#ff666666')
      }
      .margin({ top: 15 })
      .padding(15)
      .backgroundColor('#fff0f0f0')
      .borderRadius(12)
      .width('80%')

      Text('验证要点:\nCENTER_LARGE内部有效类型为CENTER\n但onTypeDidChange应恢复返回CENTER_LARGE(值=5)')
        .fontSize(12)
        .margin({ top: 15 })
        .fontColor(Color.Gray)
        .textAlign(TextAlign.Center)

      Button('关闭居中大尺寸模态')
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

  build() {
    Column() {
      Text('示例6: CenterLarge onTypeDidChange回调验证')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('注册onHeightDidChange、onWidthDidChange、onTypeDidChange\n验证CENTER_LARGE在回调中是否正确还原')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 CenterLarge 居中大尺寸模态')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.heightText = '未触发'
          this.widthText = '未触发'
          this.typeText = '未触发'
          this.callCount = 0
          this.typeChangeHistory = ''
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CENTER_LARGE,
          backgroundColor: '#ffd5d5d5',
          showClose: true,
          onHeightDidChange: (height: number) => {
            this.heightText = height + ' px'
            this.callCount++
          },
          onWidthDidChange: (width: number) => {
            this.widthText = width + ' px'
            this.callCount++
          },
          onTypeDidChange: (type: SheetType) => {
            let typeStr = this.getSheetTypeString(type)
            this.typeText = typeStr
            this.callCount++
            let time = new Date().toLocaleTimeString()
            this.typeChangeHistory = `[${time}] ${typeStr}\n` + this.typeChangeHistory
          },
          onAppear: () => {
            console.info('CenterLargeExample6 onAppear.')
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
