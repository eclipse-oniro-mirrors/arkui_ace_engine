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
 * 示例12: CenterLarge与width自定义宽度组合
 * 该示例展示bindSheet的CENTER_LARGE居中大尺寸模态样式
 * 与width自定义宽度属性组合使用的效果。
 * CENTER_LARGE默认宽度为窗口短边的85%，通过width属性可以覆盖默认宽度。
 */
@Entry
@Component
struct CenterLargeExample12 {
  @State isShow: boolean = false
  @State currentWidth: number = 400
  @State widthIndex: number = 0
  @State heightText: string = ''
  @State widthText: string = ''

  private widthList: number[] = [300, 400, 500, 600, 800]
  private widthNames: string[] = ['300vp', '400vp', '500vp', '600vp', '800vp(默认)']

  @Builder
  myBuilder() {
    Column() {
      Text('width 自定义宽度')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前宽度设置: ' + this.widthNames[this.widthIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Text('preferType: SheetType.CENTER_LARGE')
        .fontSize(14)
        .margin({ top: 10 })
        .fontColor(Color.Gray)

      Column() {
        Text('实际尺寸:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 5 })
        Text('Width: ' + this.widthText)
          .fontSize(14)
          .margin({ top: 3 })
        Text('Height: ' + this.heightText)
          .fontSize(14)
          .margin({ top: 3 })
      }
      .margin({ top: 20 })
      .padding(15)
      .backgroundColor('#ffffffff')
      .borderRadius(12)

      Text('CENTER_LARGE默认宽度为窗口短边85%\n通过width属性可覆盖默认宽度\n居中弹窗最小高度320vp，最大高度为窗口短边90%')
        .fontSize(12)
        .margin({ top: 15 })
        .fontColor(Color.Gray)
        .textAlign(TextAlign.Center)

      Button('切换宽度')
        .margin({ top: 25 })
        .fontSize(18)
        .onClick(() => {
          this.widthIndex = (this.widthIndex + 1) % this.widthList.length
          this.currentWidth = this.widthList[this.widthIndex]
        })

      Button('关闭居中大尺寸模态')
        .margin({ top: 20 })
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
      Text('示例12: CenterLarge与width自定义宽度组合')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('通过width属性设置居中大尺寸模态的自定义宽度\n覆盖CENTER_LARGE默认的85%宽度')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 CenterLarge (宽度400vp)')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.widthIndex = 1
          this.currentWidth = this.widthList[1]
          this.heightText = ''
          this.widthText = ''
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CENTER_LARGE,
          backgroundColor: '#ffd5d5d5',
          showClose: true,
          width: this.currentWidth,
          title: { title: 'CenterLarge 自定义宽度', subtitle: this.widthNames[this.widthIndex] },
          onWidthDidChange: (width: number) => {
            this.widthText = width + ' px'
          },
          onHeightDidChange: (height: number) => {
            this.heightText = height + ' px'
          },
          onAppear: () => {
            console.info('CenterLargeExample12 onAppear. width=' + this.currentWidth)
          },
          onDisappear: () => {
            console.info('CenterLargeExample12 onDisappear.')
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
