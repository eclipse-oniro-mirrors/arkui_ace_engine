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
 * 示例3: systemMaterial与borderColor/borderWidth冲突测试
 * 文档说明: systemMaterial影响borderColor和borderWidth，不建议一起使用。
 * 本示例对比: 仅systemMaterial / systemMaterial+border / 仅border（无systemMaterial）
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample3 {
  @State isShow: boolean = false
  @State modeIndex: number = 0
  @State myMaterial: SystemUiMaterial | undefined = undefined
  @State useBorder: boolean = false
  @State useMaterial: boolean = true

  private modeNames: string[] = [
    '仅systemMaterial (无边框)',
    'systemMaterial + borderWidth/borderColor (冲突)',
    '仅borderWidth/borderColor (无systemMaterial)',
  ]

  aboutToAppear(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      style: uiMaterial.ImmersiveStyle.REGULAR,
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('border冲突测试')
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
        Text('1. 仅systemMaterial: 材质效果正常，无边框')
          .fontSize(14)
          .margin({ top: 5 })
        Text('2. systemMaterial+border: 边框可能覆盖材质效果')
          .fontSize(14)
          .margin({ top: 5 })
        Text('3. 仅border: 边框正常显示，无材质效果')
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
    .backgroundColor(Color.Transparent)
  }

  build() {
    Stack() {
      Image($r('app.media.startIcon'))
        .width('100%')
        .height('100%')
        .objectFit(ImageFit.Cover)

      Column() {
        Text('示例3: systemMaterial与border冲突')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('systemMaterial影响borderColor和borderWidth\n不建议一起使用')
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
              this.useMaterial = (index !== 2)
              this.useBorder = (index === 1 || index === 2)
              this.isShow = true
            })
            .bindSheet(this.isShow, this.myBuilder(), {
              height: 400,
              backgroundColor: Color.Transparent,
              systemMaterial: this.useMaterial ? this.myMaterial : undefined,
              borderWidth: this.useBorder ? 10 : 0,
              borderColor: this.useBorder ? Color.Red : Color.Black,
              onAppear: () => {
                console.info('MaterialExample3 onAppear. mode=' + this.modeNames[this.modeIndex])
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
