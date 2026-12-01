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
 * 示例4: systemMaterial与shadow冲突测试
 * 文档说明: systemMaterial影响shadow，不建议一起使用。
 * 本示例对比: 仅systemMaterial / systemMaterial+shadow / 仅shadow（无systemMaterial）
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample4 {
  @State isShow: boolean = false
  @State modeIndex: number = 0
  @State myMaterial: SystemUiMaterial | undefined = undefined
  @State useShadow: boolean = false
  @State useMaterial: boolean = true

  private modeNames: string[] = [
    '仅systemMaterial (无阴影)',
    'systemMaterial + shadow (冲突)',
    '仅shadow (无systemMaterial)',
  ]

  aboutToAppear(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      style: uiMaterial.ImmersiveStyle.REGULAR,
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('shadow冲突测试')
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
        Text('1. 仅systemMaterial: 材质自带阴影效果(applyShadow)')
          .fontSize(14)
          .margin({ top: 5 })
        Text('2. systemMaterial+shadow: shadow可能与材质阴影冲突')
          .fontSize(14)
          .margin({ top: 5 })
        Text('3. 仅shadow: 自定义阴影正常显示')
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
        Text('示例4: systemMaterial与shadow冲突')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('systemMaterial影响shadow\n不建议一起使用，材质自带阴影(applyShadow)')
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
              this.useShadow = (index === 1 || index === 2)
              this.isShow = true
            })
            .bindSheet(this.isShow, this.myBuilder(), {
              height: 400,
              backgroundColor: Color.Transparent,
              systemMaterial: this.useMaterial ? this.myMaterial : undefined,
              shadow: this.useShadow ? { radius: 30, type: ShadowType.COLOR, color: Color.Yellow } : undefined,
              onAppear: () => {
                console.info('MaterialExample4 onAppear. mode=' + this.modeNames[this.modeIndex])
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
