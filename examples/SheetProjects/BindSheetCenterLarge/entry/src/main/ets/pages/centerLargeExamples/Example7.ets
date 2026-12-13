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
 * 示例7: CenterLarge blurStyle模糊背景
 * 该示例展示bindSheet的CENTER_LARGE居中大尺寸模态样式设置不同的blurStyle，
 * 通过BlurStyle枚举值设置不同强度的模糊背景效果。
 */
@Entry
@Component
struct CenterLargeExample7 {
  @State isShow: boolean = false
  @State currentBlur: BlurStyle = BlurStyle.Thin
  @State blurIndex: number = 0
  private blurList: BlurStyle[] = [
    BlurStyle.Thin, BlurStyle.Regular, BlurStyle.Thick,
    BlurStyle.BACKGROUND_THIN, BlurStyle.BACKGROUND_REGULAR, BlurStyle.BACKGROUND_THICK,
    BlurStyle.BACKGROUND_ULTRA_THICK, BlurStyle.NONE
  ]
  private blurNames: string[] = [
    'Thin', 'Regular', 'Thick',
    'BACKGROUND_THIN', 'BACKGROUND_REGULAR', 'BACKGROUND_THICK',
    'BACKGROUND_ULTRA_THICK', 'NONE'
  ]

  @Builder
  myBuilder() {
    Column() {
      Text('blurStyle 模糊背景')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前模糊样式: ' + this.blurNames[this.blurIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Text('preferType: SheetType.CENTER_LARGE')
        .fontSize(14)
        .margin({ top: 10 })
        .fontColor(Color.Gray)

      Text('可通过下方按钮切换不同强度的模糊效果\n观察半模态背景的模糊变化')
        .fontSize(14)
        .margin({ top: 15 })
        .textAlign(TextAlign.Center)
        .fontColor(Color.Gray)

      Button('切换模糊样式')
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.blurIndex = (this.blurIndex + 1) % this.blurList.length
          this.currentBlur = this.blurList[this.blurIndex]
        })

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
  }

  build() {
    Column() {
      Text('示例7: CenterLarge blurStyle模糊背景')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('通过blurStyle设置居中大尺寸模态的模糊背景\n支持Thin/Regular/Thick等多种模糊强度')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 CenterLarge (Thin模糊)')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.blurIndex = 0
          this.currentBlur = this.blurList[0]
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CENTER_LARGE,
          blurStyle: this.currentBlur,
          showClose: true,
          onAppear: () => {
            console.info('CenterLargeExample7 onAppear. blur=' + this.blurNames[this.blurIndex])
          },
          onDisappear: () => {
            console.info('CenterLargeExample7 onDisappear.')
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
