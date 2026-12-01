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
 * 示例7: ContentCover blurStyle模糊背景
 * 该示例展示bindSheet的CONTENT_COVER全屏模态样式的blurStyle属性。
 * 虽然ContentCover为全屏样式，blurStyle仍然可以注册设置。
 */
@Entry
@Component
struct ContentCoverExample7 {
  @State isShow: boolean = false
  @State currentBlurIndex: number = 0
  private blurList: BlurStyle[] = [
    BlurStyle.Thin,
    BlurStyle.Regular,
    BlurStyle.Thick,
    BlurStyle.BACKGROUND_THIN,
    BlurStyle.BACKGROUND_REGULAR,
    BlurStyle.BACKGROUND_THICK,
    BlurStyle.BACKGROUND_ULTRA_THICK,
    BlurStyle.COMPONENT_ULTRA_THIN,
    BlurStyle.COMPONENT_THIN,
    BlurStyle.COMPONENT_REGULAR,
    BlurStyle.COMPONENT_THICK,
    BlurStyle.COMPONENT_ULTRA_THICK,
  ]
  private blurNames: string[] = [
    'Thin', 'Regular', 'Thick',
    'BACKGROUND_THIN', 'BACKGROUND_REGULAR', 'BACKGROUND_THICK', 'BACKGROUND_ULTRA_THICK',
    'COMPONENT_ULTRA_THIN', 'COMPONENT_THIN', 'COMPONENT_REGULAR', 'COMPONENT_THICK', 'COMPONENT_ULTRA_THICK',
  ]

  @Builder
  myBuilder() {
    Column() {
      Text('blurStyle 模糊背景')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前模糊样式: ' + this.blurNames[this.currentBlurIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Text('blurStyle枚举值: ' + this.blurList[this.currentBlurIndex])
        .fontSize(16)
        .margin({ top: 10 })
        .fontColor(Color.Gray)

      Button('切换模糊样式')
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.currentBlurIndex = (this.currentBlurIndex + 1) % this.blurList.length
        })

      Button('关闭全屏模态')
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
      Text('示例7: ContentCover blurStyle')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('通过blurStyle设置全屏模态的模糊背景效果\n支持多种BlurStyle枚举值')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 ContentCover (blurStyle=' + this.blurNames[this.currentBlurIndex] + ')')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CONTENT_COVER,
          backgroundColor: '#ffd5d5d5',
          blurStyle: this.blurList[this.currentBlurIndex],
          modalTransition: ModalTransition.DEFAULT,
          onAppear: () => {
            console.info('ContentCoverExample7 onAppear. blurStyle=' + this.blurNames[this.currentBlurIndex])
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
