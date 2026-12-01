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
 * 示例10: systemMaterial的colorBlendMode混合模式
 * 通过ImmersiveMaterial的colorBlendMode属性设置材质颜色混合模式。
 * LINEAR_MIX: 线性混合；TINTED_GLASS: 有色玻璃效果。
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample10 {
  @State isShow: boolean = false
  @State modeIndex: number = 0
  @State myMaterial: SystemUiMaterial | undefined = undefined

  private modeNames: string[] = [
    'LINEAR_MIX (线性混合)',
    'TINTED_GLASS (有色玻璃)',
  ]

  aboutToAppear(): void {
    this.updateMaterial()
  }

  private updateMaterial(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      style: uiMaterial.ImmersiveStyle.REGULAR,
      materialColor: 0x80FF6600,
      colorBlendMode: this.modeIndex === 0
        ? uiMaterial.MaterialColorBlendMode.LINEAR_MIX
        : uiMaterial.MaterialColorBlendMode.TINTED_GLASS,
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('colorBlendMode 混合模式')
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
        Text('LINEAR_MIX: 材质颜色线性混合')
          .fontSize(14)
          .margin({ top: 5 })
        Text('  颜色与材质效果线性叠加')
          .fontSize(14)
          .margin({ top: 5, left: 10 })
        Text('TINTED_GLASS: 有色玻璃效果')
          .fontSize(14)
          .margin({ top: 5 })
        Text('  模拟有色玻璃的视觉效果')
          .fontSize(14)
          .margin({ top: 5, left: 10 })
        Text('')
          .fontSize(14)
          .margin({ top: 5 })
        Text('materialColor: 0x80FF6600 (半透明橙色)')
          .fontSize(14)
          .margin({ top: 5 })
          .fontColor(Color.Gray)
      }
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)
      .margin({ top: 30 })

      Button('切换模式')
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.modeIndex = (this.modeIndex + 1) % this.modeNames.length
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
        Text('示例10: systemMaterial colorBlendMode')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('通过colorBlendMode设置材质颜色混合模式\nLINEAR_MIX=线性混合 | TINTED_GLASS=有色玻璃')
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
              console.info('MaterialExample10 onAppear. mode=' + this.modeNames[this.modeIndex])
            },
          })
      }
      .justifyContent(FlexAlign.Center)
      .width('100%')
      .height('100%')
    }
  }
}
