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
 * 示例11: systemMaterial综合冲突测试_全部属性同时设置
 * 同时设置systemMaterial + backgroundColor + borderColor + borderWidth + shadow，
 * 观察各属性之间的冲突和覆盖效果。
 */
import { uiMaterial } from '@kit.ArkUI';

@Entry
@Component
struct MaterialExample11 {
  @State isShow: boolean = false
  @State modeIndex: number = 0
  @State myMaterial: SystemUiMaterial | undefined = undefined
  @State logText: string = ''

  private modeNames: string[] = [
    '仅systemMaterial (基准)',
    'systemMaterial + backgroundColor',
    'systemMaterial + borderColor + borderWidth',
    'systemMaterial + shadow',
    'systemMaterial + 全部冲突属性',
  ]

  aboutToAppear(): void {
    this.myMaterial = new uiMaterial.ImmersiveMaterial({
      style: uiMaterial.ImmersiveStyle.REGULAR,
    })
  }

  @Builder
  myBuilder() {
    Column() {
      Text('综合冲突测试')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前模式: ' + this.modeNames[this.modeIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ffFF0000')

      Column() {
        Text('已设置属性:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 10 })

        Text('systemMaterial: REGULAR')
          .fontSize(14)
          .margin({ top: 3 })
          .fontColor('#ff1890ff')

        if (this.modeIndex === 1 || this.modeIndex === 4) {
          Text('backgroundColor: Color.Green')
            .fontSize(14)
            .margin({ top: 3 })
            .fontColor('#ffFF0000')
        }
        if (this.modeIndex === 2 || this.modeIndex === 4) {
          Text('borderWidth: 10')
            .fontSize(14)
            .margin({ top: 3 })
            .fontColor('#ffFF0000')
          Text('borderColor: Color.Red')
            .fontSize(14)
            .margin({ top: 3 })
            .fontColor('#ffFF0000')
        }
        if (this.modeIndex === 3 || this.modeIndex === 4) {
          Text('shadow: { radius:30, color:Yellow }')
            .fontSize(14)
            .margin({ top: 3 })
            .fontColor('#ffFF0000')
        }
      }
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)
      .margin({ top: 30 })

      Text('红色标记的属性与systemMaterial冲突\n文档不建议一起使用')
        .fontSize(14)
        .margin({ top: 20 })
        .fontColor(Color.Gray)
        .textAlign(TextAlign.Center)

      Row() {
        Button('上一个模式')
          .fontSize(16)
          .margin({ right: 10 })
          .onClick(() => {
            this.modeIndex = (this.modeIndex - 1 + this.modeNames.length) % this.modeNames.length
          })
        Button('下一个模式')
          .fontSize(16)
          .onClick(() => {
            this.modeIndex = (this.modeIndex + 1) % this.modeNames.length
          })
      }
      .margin({ top: 30 })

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
        Text('示例11: systemMaterial综合冲突测试')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 40, bottom: 20 })

        Text('同时设置systemMaterial与冲突属性\n观察backgroundColor/border/shadow与材质的冲突效果')
          .fontSize(16)
          .textAlign(TextAlign.Center)
          .margin({ bottom: 20 })

        ForEach(this.modeNames, (name: string, index: number) => {
          Button(name)
            .fontSize(14)
            .margin(6)
            .width('85%')
            .onClick(() => {
              this.modeIndex = index
              this.isShow = true
            })
            .bindSheet(this.isShow, this.myBuilder(), {
              height: 400,
              backgroundColor: (this.modeIndex === 1 || this.modeIndex === 4) ? Color.Green : Color.Transparent,
              systemMaterial: this.myMaterial,
              borderWidth: (this.modeIndex === 2 || this.modeIndex === 4) ? 10 : 0,
              borderColor: (this.modeIndex === 2 || this.modeIndex === 4) ? Color.Red : Color.Black,
              shadow: (this.modeIndex === 3 || this.modeIndex === 4)
                ? { radius: 30, type: ShadowType.COLOR, color: Color.Yellow } : undefined,
              onAppear: () => {
                console.info('MaterialExample11 onAppear. mode=' + this.modeNames[this.modeIndex])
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
