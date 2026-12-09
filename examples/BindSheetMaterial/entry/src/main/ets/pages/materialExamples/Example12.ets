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
 * 示例12: systemMaterial推荐用法_backgroundColor透明
 * 文档建议: 某些材质效果不自带背景，会被backgroundColor覆盖，
 * 若要呈现材质效果，建议将backgroundColor改为Color.Transparent。
 * 本示例展示完整的推荐用法: systemMaterial + backgroundColor透明 + ImmersiveStyle切换。
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample12 {
  @State isShow: boolean = false
  @State styleIndex: number = 2
  @State myMaterial: SystemUiMaterial | undefined = undefined
  @State logText: string = ''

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
      style: this.styleList[this.styleIndex],
      applyShadow: true,
    })
    this.logText = '已创建 ImmersiveMaterial\nstyle: ' + this.styleNames[this.styleIndex] +
      '\napplyShadow: true\nbackgroundColor: Color.Transparent (推荐)'
  }

  @Builder
  myBuilder() {
    Column() {
      Text('推荐用法: systemMaterial + 透明背景')
        .fontSize(22)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('style: ' + this.styleNames[this.styleIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Column() {
        Text('推荐配置:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 10 })

        Text('systemMaterial: ImmersiveMaterial')
          .fontSize(14)
          .margin({ top: 5 })
          .fontColor('#ff1890ff')
        Text('backgroundColor: Color.Transparent')
          .fontSize(14)
          .margin({ top: 5 })
          .fontColor('#ff00A000')
        Text('  (透明色，不覆盖材质效果)')
          .fontSize(14)
          .margin({ top: 3, left: 10 })
          .fontColor(Color.Gray)

        Text('')
          .fontSize(14)
          .margin({ top: 5 })
        Text('未设置(不建议):')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 10 })

        Text('borderWidth / borderColor')
          .fontSize(14)
          .margin({ top: 5 })
          .fontColor('#ff999999')
        Text('  (会影响材质边框效果)')
          .fontSize(14)
          .margin({ top: 3, left: 10 })
          .fontColor(Color.Gray)

        Text('shadow')
          .fontSize(14)
          .margin({ top: 5 })
          .fontColor('#ff999999')
        Text('  (材质自带applyShadow，无需额外设置)')
          .fontSize(14)
          .margin({ top: 3, left: 10 })
          .fontColor(Color.Gray)
      }
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)
      .margin({ top: 30 })

      Row() {
        Button('ULTRA_THIN')
          .fontSize(12)
          .margin({ right: 5 })
          .onClick(() => {
            this.styleIndex = 0
            this.updateMaterial()
          })
        Button('THIN')
          .fontSize(12)
          .margin({ right: 5 })
          .onClick(() => {
            this.styleIndex = 1
            this.updateMaterial()
          })
        Button('REGULAR')
          .fontSize(12)
          .margin({ right: 5 })
          .onClick(() => {
            this.styleIndex = 2
            this.updateMaterial()
          })
        Button('THICK')
          .fontSize(12)
          .margin({ right: 5 })
          .onClick(() => {
            this.styleIndex = 3
            this.updateMaterial()
          })
        Button('ULTRA_THICK')
          .fontSize(12)
          .onClick(() => {
            this.styleIndex = 4
            this.updateMaterial()
          })
      }
      .margin({ top: 25 })

      Button('关闭半模态')
        .margin({ top: 25 })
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
        Text('示例12: systemMaterial推荐用法')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('systemMaterial + backgroundColor: Color.Transparent\n这是呈现材质效果的推荐配置')
          .fontSize(16)
          .textAlign(TextAlign.Center)
          .margin({ bottom: 20 })

        Text(this.logText)
          .fontSize(14)
          .padding(15)
          .backgroundColor('#fff5f5f5')
          .borderRadius(10)
          .width('90%')
          .margin({ bottom: 20 })

        Button('显示半模态 (推荐用法)')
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
            onWillAppear: () => {
              console.info('MaterialExample12 onWillAppear.')
            },
            onAppear: () => {
              console.info('MaterialExample12 onAppear. style=' + this.styleNames[this.styleIndex])
            },
            onWillDisappear: () => {
              console.info('MaterialExample12 onWillDisappear.')
            },
            onDisappear: () => {
              console.info('MaterialExample12 onDisappear.')
            },
          })
      }
      .justifyContent(FlexAlign.Center)
      .width('100%')
      .height('100%')
    }
  }
}
