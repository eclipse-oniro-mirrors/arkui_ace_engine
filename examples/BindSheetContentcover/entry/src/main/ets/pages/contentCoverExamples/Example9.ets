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
 * 示例9: ContentCover systemMaterial系统材质
 * 该示例展示bindSheet的CONTENT_COVER全屏模态样式的systemMaterial属性。
 * 从API版本26.0.0开始，SheetOptions新增systemMaterial属性用于设置系统材质效果。
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct ContentCoverExample9 {
  @State isShow: boolean = false
  @State myMaterial: SystemUiMaterial | undefined = undefined

  aboutToAppear(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      colorInvert: true,
      materialColor: Color.White,
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('systemMaterial 系统材质')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前系统材质已设置')
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Text('systemMaterial影响背景色、边框颜色、边框宽度、阴影\n不建议与上述接口一起使用')
        .fontSize(14)
        .margin({ top: 20 })
        .fontColor(Color.Gray)
        .textAlign(TextAlign.Center)

      Column() {
        Text('ImmersiveMaterial属性:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 10 })

        Text('colorAdaptation: true')
          .fontSize(14)
          .margin({ top: 5 })

        Text('materialColor: Color.WHITE')
          .fontSize(14)
          .margin({ top: 5 })
      }
      .margin({ top: 30 })
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)

      Button('关闭全屏模态')
        .margin({ top: 30 })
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
      Text('示例9: ContentCover systemMaterial')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('从API版本26.0.0开始支持systemMaterial属性\n通过uiMaterial.ImmersiveMaterial创建系统材质对象')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 ContentCover (systemMaterial)')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CONTENT_COVER,
          systemMaterial: this.myMaterial,
          modalTransition: ModalTransition.DEFAULT,
          onWillAppear: () => {
            console.info('ContentCoverExample9 onWillAppear.')
          },
          onAppear: () => {
            console.info('ContentCoverExample9 onAppear. systemMaterial is set.')
          },
          onWillDisappear: () => {
            console.info('ContentCoverExample9 onWillDisappear.')
          },
          onDisappear: () => {
            console.info('ContentCoverExample9 onDisappear.')
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
