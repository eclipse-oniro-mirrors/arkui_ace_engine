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
 * 示例9: systemMaterial的colorInvert颜色反转
 * 通过ImmersiveMaterial的colorInvert属性控制材质颜色反转。
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample9 {
  @State isShow: boolean = false
  @State colorInvert: boolean = false
  @State myMaterial: SystemUiMaterial | undefined = undefined

  aboutToAppear(): void {
    this.updateMaterial()
  }

  private updateMaterial(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      style: uiMaterial.ImmersiveStyle.REGULAR,
      colorInvert: this.colorInvert,
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('colorInvert 颜色反转')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('colorInvert: ' + this.colorInvert)
        .fontSize(20)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Column() {
        Text('说明:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 10 })
        Text('colorInvert=true: 启用颜色反转')
          .fontSize(14)
          .margin({ top: 5 })
        Text('  材质效果中的颜色进行反转处理')
          .fontSize(14)
          .margin({ top: 5, left: 10 })
        Text('colorInvert=false: 不反转(默认)')
          .fontSize(14)
          .margin({ top: 5 })
        Text('  材质效果保持原始颜色')
          .fontSize(14)
          .margin({ top: 5, left: 10 })
      }
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)
      .margin({ top: 30 })

      Button('切换 colorInvert: ' + !this.colorInvert)
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.colorInvert = !this.colorInvert
          this.updateMaterial()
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
    .backgroundColor(Color.Transparent)
  }

  build() {
    Stack() {
      Image($r('app.media.startIcon'))
        .width('100%')
        .height('100%')
        .objectFit(ImageFit.Cover)

      Column() {
        Text('示例9: systemMaterial colorInvert')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('通过colorInvert控制材质颜色反转\ntrue=反转 | false=不反转(默认)')
          .fontSize(16)
          .textAlign(TextAlign.Center)
          .margin({ bottom: 30 })

        Button('显示半模态 (colorInvert=' + this.colorInvert + ')')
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
              console.info('MaterialExample9 onAppear. colorInvert=' + this.colorInvert)
            },
          })
      }
      .justifyContent(FlexAlign.Center)
      .width('100%')
      .height('100%')
    }
  }
}
