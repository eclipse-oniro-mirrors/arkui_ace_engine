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
 * 示例2: ContentCover设置backgroundColor背板颜色
 * 该示例展示bindSheet的CONTENT_COVER全屏模态样式设置不同的backgroundColor，
 * 通过Color枚举值和十六进制字符串两种方式设置背板颜色。
 */
@Entry
@Component
struct ContentCoverExample2 {
  @State isShow: boolean = false
  @State bgColor: ResourceColor = Color.Green
  @State colorIndex: number = 0
  private colorList: ResourceColor[] = [Color.Green, Color.Blue, Color.Orange, '#ffFFC0CB', '#ff87CEEB']

  @Builder
  myBuilder() {
    Column() {
      Text('当前背板颜色索引: ' + this.colorIndex)
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })
        .fontColor(Color.White)

      Text('backgroundColor: ' + this.bgColor)
        .fontSize(16)
        .margin({ top: 10 })
        .fontColor(Color.White)

      Button('切换背板颜色')
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.colorIndex = (this.colorIndex + 1) % this.colorList.length
          this.bgColor = this.colorList[this.colorIndex]
        })

      Button('关闭全屏模态')
        .margin({ top: 20 })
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
    Column() {
      Text('示例2: ContentCover backgroundColor')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('通过backgroundColor设置全屏模态的背板颜色\n支持Color枚举和十六进制字符串')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 ContentCover (绿色背板)')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.colorIndex = 0
          this.bgColor = this.colorList[0]
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CONTENT_COVER,
          backgroundColor: this.bgColor,
          modalTransition: ModalTransition.DEFAULT,
          onAppear: () => {
            console.info('ContentCoverExample2 onAppear. bgColor=' + this.bgColor)
          },
          onDisappear: () => {
            console.info('ContentCoverExample2 onDisappear.')
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
