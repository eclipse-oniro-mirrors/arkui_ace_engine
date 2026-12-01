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
 * 示例8: systemMaterial的lightEffect光影效果
 * 通过ImmersiveMaterial的lightEffect属性设置光影效果。
 * 对比: 有lightEffect / 无lightEffect(null) / 不同光影颜色。
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample8 {
  @State isShow: boolean = false
  @State modeIndex: number = 0
  @State myMaterial: SystemUiMaterial | undefined = undefined

  private modeNames: string[] = [
    '有lightEffect (白色光)',
    '有lightEffect (黄色光)',
    '有lightEffect (红色光)',
    '无lightEffect (null)',
  ]
  private lightColors: number[] = [
    0xFFFFFFFF,
    0xFFFFFF00,
    0xFFFF0000,
    -1,
  ]

  aboutToAppear(): void {
    this.updateMaterial()
  }

  private updateMaterial(): void {
    if (this.lightColors[this.modeIndex] === -1) {
      this.myMaterial = new uiMaterial.ImmersiveMaterial({
        style: uiMaterial.ImmersiveStyle.REGULAR,
        lightEffect: null,
      })
    } else {
      this.myMaterial = new uiMaterial.ImmersiveMaterial({
        style: uiMaterial.ImmersiveStyle.REGULAR,
        lightEffect: { color: this.lightColors[this.modeIndex] },
      })
    }
  }

  @Builder
  myBuilder() {
    Column() {
      Text('lightEffect 光影效果')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前模式: ' + this.modeNames[this.modeIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Column() {
        Text('说明:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 10 })
        Text('lightEffect: { color: number }')
          .fontSize(14)
          .margin({ top: 5 })
        Text('  设置光影效果的颜色')
          .fontSize(14)
          .margin({ top: 5, left: 10 })
        Text('lightEffect: null')
          .fontSize(14)
          .margin({ top: 5 })
        Text('  禁用光影效果')
          .fontSize(14)
          .margin({ top: 5, left: 10 })
      }
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)
      .margin({ top: 30 })

      Row() {
        Button('上一个')
          .fontSize(16)
          .margin({ right: 10 })
          .onClick(() => {
            this.modeIndex = (this.modeIndex - 1 + this.modeNames.length) % this.modeNames.length
            this.updateMaterial()
          })
        Button('下一个')
          .fontSize(16)
          .onClick(() => {
            this.modeIndex = (this.modeIndex + 1) % this.modeNames.length
            this.updateMaterial()
          })
      }
      .margin({ top: 30 })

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
    .backgroundColor(Color.Transparent)
  }

  build() {
    Stack() {
      Image($r('app.media.startIcon'))
        .width('100%')
        .height('100%')
        .objectFit(ImageFit.Cover)

      Column() {
        Text('示例8: systemMaterial lightEffect')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('通过lightEffect设置光影效果\nlightEffect: { color: number } 或 null')
          .fontSize(16)
          .textAlign(TextAlign.Center)
          .margin({ bottom: 30 })

        Button('显示半模态 (' + this.modeNames[this.modeIndex] + ')')
          .fontSize(16)
          .margin(10)
          .onClick(() => {
            this.updateMaterial()
            this.isShow = true
          })
          .bindSheet(this.isShow, this.myBuilder(), {
            height: 400,
            backgroundColor: Color.Transparent,
            systemMaterial: this.myMaterial,
            onAppear: () => {
              console.info('MaterialExample8 onAppear. mode=' + this.modeNames[this.modeIndex])
            },
          })
      }
      .justifyContent(FlexAlign.Center)
      .width('100%')
      .height('100%')
    }
  }
}
