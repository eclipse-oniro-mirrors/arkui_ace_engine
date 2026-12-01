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
 * 示例2: systemMaterial与backgroundColor冲突测试
 * 文档说明: systemMaterial影响backgroundColor，不建议与backgroundColor一起使用。
 * 某些材质效果不自带背景，会被backgroundColor设置的颜色覆盖。
 * 本示例对比: 仅systemMaterial / systemMaterial+不透明backgroundColor / systemMaterial+透明backgroundColor
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample2 {
  @State isShow: boolean = false
  @State modeIndex: number = 0
  @State myMaterial: SystemUiMaterial | undefined = undefined
  @State bgColor: ResourceColor = Color.Transparent

  private modeNames: string[] = [
    '仅systemMaterial (无backgroundColor)',
    'systemMaterial + 不透明backgroundColor (冲突)',
    'systemMaterial + 透明backgroundColor (推荐)',
  ]
  private modeColors: ResourceColor[] = [
    Color.Transparent,
    Color.Green,
    Color.Transparent,
  ]

  aboutToAppear(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      style: uiMaterial.ImmersiveStyle.REGULAR,
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('backgroundColor 冲突测试')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前模式: ' + this.modeNames[this.modeIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Text('backgroundColor值: ' + this.bgColor)
        .fontSize(16)
        .margin({ top: 10 })
        .fontColor(Color.Gray)

      Column() {
        Text('说明:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 10 })
        Text('1. 仅systemMaterial: 材质效果正常显示')
          .fontSize(14)
          .margin({ top: 5 })
        Text('2. +不透明背景色: 背景色覆盖材质效果')
          .fontSize(14)
          .margin({ top: 5 })
        Text('3. +透明背景色: 材质效果正常显示(推荐)')
          .fontSize(14)
          .margin({ top: 5 })
      }
      .margin({ top: 30 })
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)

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
  }

  build() {
    Stack() {
      Image($r('app.media.startIcon'))
        .width('100%')
        .height('100%')
        .objectFit(ImageFit.Cover)

      Column() {
        Text('示例2: systemMaterial与backgroundColor冲突')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('systemMaterial影响backgroundColor\n不建议一起使用，某些材质会被不透明背景色覆盖')
          .fontSize(16)
          .textAlign(TextAlign.Center)
          .margin({ bottom: 20 })

        ForEach(this.modeNames, (name: string, index: number) => {
          Button(name)
            .fontSize(16)
            .margin(8)
            .width('85%')
            .onClick(() => {
              this.modeIndex = index
              this.bgColor = this.modeColors[index]
              this.isShow = true
            })
            .bindSheet(this.isShow, this.myBuilder(), {
              height: 400,
              backgroundColor: this.bgColor,
              systemMaterial: this.myMaterial,
              onAppear: () => {
                console.info('MaterialExample2 onAppear. mode=' + this.modeNames[this.modeIndex])
              },
            })
        })
      }
      .justifyContent(FlexAlign.Center)
      .width('100%')
      .height('100%')
    }
  }
}
