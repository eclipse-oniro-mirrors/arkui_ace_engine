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
 * 示例6: systemMaterial的applyShadow阴影开关
 * 通过ImmersiveMaterial的applyShadow属性控制材质是否自带阴影。
 * 对比applyShadow为true和false时的视觉效果差异。
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample6 {
  @State isShow: boolean = false
  @State applyShadow: boolean = true
  @State myMaterial: SystemUiMaterial | undefined = undefined

  aboutToAppear(): void {
    this.updateMaterial()
  }

  private updateMaterial(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      style: uiMaterial.ImmersiveStyle.REGULAR,
      applyShadow: this.applyShadow,
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('applyShadow 阴影开关')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('applyShadow: ' + this.applyShadow)
        .fontSize(20)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Column() {
        Text('说明:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 10 })
        Text('applyShadow=true: 材质自带系统阴影效果')
          .fontSize(14)
          .margin({ top: 5 })
        Text('applyShadow=false: 材质不带阴影效果')
          .fontSize(14)
          .margin({ top: 5 })
        Text('')
          .fontSize(14)
          .margin({ top: 5 })
        Text('默认值: true')
          .fontSize(14)
          .margin({ top: 5 })
          .fontColor(Color.Gray)
      }
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)
      .margin({ top: 30 })

      Button('切换 applyShadow: ' + !this.applyShadow)
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.applyShadow = !this.applyShadow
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
        Text('示例6: systemMaterial applyShadow')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('通过applyShadow控制材质是否自带阴影\ntrue=有阴影(默认) | false=无阴影')
          .fontSize(16)
          .textAlign(TextAlign.Center)
          .margin({ bottom: 30 })

        Button('显示半模态 (applyShadow=' + this.applyShadow + ')')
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
              console.info('MaterialExample6 onAppear. applyShadow=' + this.applyShadow)
            },
          })
      }
      .justifyContent(FlexAlign.Center)
      .width('100%')
      .height('100%')
    }
  }
}
