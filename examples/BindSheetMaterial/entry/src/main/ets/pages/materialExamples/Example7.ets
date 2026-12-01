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
 * 示例7: systemMaterial的interactive交互材质
 * 通过ImmersiveMaterial的interactive属性设置交互材质模式。
 * 交互材质在用户交互时材质效果会有响应变化。
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample7 {
  @State isShow: boolean = false
  @State interactive: boolean = false
  @State myMaterial: SystemUiMaterial | undefined = undefined

  aboutToAppear(): void {
    this.updateMaterial()
  }

  private updateMaterial(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      style: uiMaterial.ImmersiveStyle.REGULAR,
      interactive: this.interactive,
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('interactive 交互材质')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('interactive: ' + this.interactive)
        .fontSize(20)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Column() {
        Text('说明:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 10 })
        Text('interactive=true: 启用交互材质')
          .fontSize(14)
          .margin({ top: 5 })
        Text('  材质效果在用户交互时有响应变化')
          .fontSize(14)
          .margin({ top: 5, left: 10 })
        Text('interactive=false: 普通材质(默认)')
          .fontSize(14)
          .margin({ top: 5 })
        Text('  材质效果静态显示')
          .fontSize(14)
          .margin({ top: 5, left: 10 })
      }
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)
      .margin({ top: 30 })

      Button('切换 interactive: ' + !this.interactive)
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.interactive = !this.interactive
          this.updateMaterial()
        })

      Text('尝试触摸/拖拽半模态面板观察材质变化')
        .fontSize(14)
        .margin({ top: 15 })
        .fontColor(Color.Gray)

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
        Text('示例7: systemMaterial interactive')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('通过interactive设置交互材质模式\n交互时材质效果有响应变化')
          .fontSize(16)
          .textAlign(TextAlign.Center)
          .margin({ bottom: 30 })

        Button('显示半模态 (interactive=' + this.interactive + ')')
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
              console.info('MaterialExample7 onAppear. interactive=' + this.interactive)
            },
          })
      }
      .justifyContent(FlexAlign.Center)
      .width('100%')
      .height('100%')
    }
  }
}
