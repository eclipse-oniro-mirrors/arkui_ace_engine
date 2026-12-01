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
 * 示例5: systemMaterial设置materialColor材质颜色
 * 通过ImmersiveMaterial的materialColor属性设置材质的自定义颜色，
 * 对比不同颜色下的材质效果。
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample5 {
  @State isShow: boolean = false
  @State colorIndex: number = 0
  @State myMaterial: SystemUiMaterial | undefined = undefined

  private colorValues: number[] = [
    0x80FF0000,
    0x8000FF00,
    0x800000FF,
    0x80FFFF00,
    0x80FF00FF,
    0x8000FFFF,
  ]
  private colorNames: string[] = [
    '半透明红色 (0x80FF0000)',
    '半透明绿色 (0x8000FF00)',
    '半透明蓝色 (0x800000FF)',
    '半透明黄色 (0x80FFFF00)',
    '半透明品红 (0x80FF00FF)',
    '半透明青色 (0x8000FFFF)',
  ]

  aboutToAppear(): void {
    this.updateMaterial()
  }

  private updateMaterial(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      style: uiMaterial.ImmersiveStyle.REGULAR,
      materialColor: this.colorValues[this.colorIndex],
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('materialColor 材质颜色')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前颜色: ' + this.colorNames[this.colorIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Column() {
        Text('颜色值: 0x' + this.colorValues[this.colorIndex].toString(16).toUpperCase())
          .fontSize(16)
          .margin({ top: 10 })
          .fontColor(Color.Gray)

        Text('materialColor为材质叠加颜色\n半透明颜色可同时看到材质模糊和颜色效果')
          .fontSize(14)
          .margin({ top: 15 })
          .fontColor(Color.Gray)
          .textAlign(TextAlign.Center)
      }
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)
      .margin({ top: 30 })

      Row() {
        Button('上一个颜色')
          .fontSize(16)
          .margin({ right: 10 })
          .onClick(() => {
            this.colorIndex = (this.colorIndex - 1 + this.colorValues.length) % this.colorValues.length
            this.updateMaterial()
          })
        Button('下一个颜色')
          .fontSize(16)
          .onClick(() => {
            this.colorIndex = (this.colorIndex + 1) % this.colorValues.length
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
        Text('示例5: systemMaterial materialColor')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('通过materialColor设置材质的自定义颜色\n支持半透明颜色值')
          .fontSize(16)
          .textAlign(TextAlign.Center)
          .margin({ bottom: 30 })

        Button('显示半模态 (' + this.colorNames[this.colorIndex] + ')')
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
              console.info('MaterialExample5 onAppear. color=' + this.colorNames[this.colorIndex])
            },
          })
      }
      .justifyContent(FlexAlign.Center)
      .width('100%')
      .height('100%')
    }
  }
}
