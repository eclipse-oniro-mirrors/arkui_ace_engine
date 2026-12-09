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
 * 示例1: systemMaterial五种ImmersiveStyle样式
 * 展示systemMaterial的五种系统材质样式: ULTRA_THIN, THIN, REGULAR, THICK, ULTRA_THICK。
 * 通过切换不同style对比材质效果的差异。
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample1 {
  @State isShow: boolean = false
  @State currentStyleIndex: number = 0
  @State myMaterial: SystemUiMaterial | undefined = undefined

  private styleList: uiMaterial.ImmersiveStyle[] = [
    uiMaterial.ImmersiveStyle.ULTRA_THIN,
    uiMaterial.ImmersiveStyle.THIN,
    uiMaterial.ImmersiveStyle.REGULAR,
    uiMaterial.ImmersiveStyle.THICK,
    uiMaterial.ImmersiveStyle.ULTRA_THICK,
  ]
  private styleNames: string[] = ['ULTRA_THIN', 'THIN', 'REGULAR', 'THICK', 'ULTRA_THICK']

  aboutToAppear(): void {
    this.updateMaterial()
  }

  private updateMaterial(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      style: this.styleList[this.currentStyleIndex],
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('systemMaterial 系统材质')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Column() {
        Text('当前样式: ' + this.styleNames[this.currentStyleIndex])
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .fontColor('#ff1890ff')
          .margin({ top: 20 })

        Text('ImmersiveStyle枚举值: ' + this.styleList[this.currentStyleIndex])
          .fontSize(16)
          .margin({ top: 10 })
          .fontColor(Color.Gray)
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
            this.currentStyleIndex = (this.currentStyleIndex - 1 + this.styleList.length) % this.styleList.length
            this.updateMaterial()
          })
        Button('下一个')
          .fontSize(16)
          .onClick(() => {
            this.currentStyleIndex = (this.currentStyleIndex + 1) % this.styleList.length
            this.updateMaterial()
          })
      }
      .margin({ top: 30 })

      Button('关闭半模态')
        .margin({ top: 30 })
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
        Text('示例1: 五种ImmersiveStyle样式')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('ULTRA_THIN → THIN → REGULAR → THICK → ULTRA_THICK\n材质效果从薄到厚，模糊程度递增')
          .fontSize(16)
          .textAlign(TextAlign.Center)
          .margin({ bottom: 30 })

        Button('显示半模态 (' + this.styleNames[this.currentStyleIndex] + ')')
          .fontSize(18)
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
              console.info('MaterialExample1 onAppear. style=' + this.styleNames[this.currentStyleIndex])
            },
          })
      }
      .justifyContent(FlexAlign.Center)
      .width('100%')
      .height('100%')
    }
  }
}
