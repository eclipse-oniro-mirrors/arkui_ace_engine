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
 * 示例11: CenterLarge与title/shadow/border属性组合
 * 该示例展示bindSheet的CENTER_LARGE居中大尺寸模态样式
 * 与title、shadow、border等视觉属性组合使用的效果。
 */
@Entry
@Component
struct CenterLargeExample11 {
  @State isShow: boolean = false
  @State showTitle: boolean = true
  @State showShadow: boolean = true
  @State showBorder: boolean = true
  @State showClose: boolean = true
  @State showDragBar: boolean = true

  @Builder
  myBuilder() {
    Column() {
      Text('title/shadow/border 属性组合')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40 })

      Text('preferType: SheetType.CENTER_LARGE')
        .fontSize(14)
        .margin({ top: 10 })
        .fontColor(Color.Gray)

      Text('当前已启用属性:')
        .fontSize(16)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 20 })

      Text('title: ' + (this.showTitle ? '是' : '否'))
        .fontSize(14)
        .margin({ top: 5 })
      Text('shadow: ' + (this.showShadow ? '是' : '否'))
        .fontSize(14)
        .margin({ top: 5 })
      Text('border: ' + (this.showBorder ? '是' : '否'))
        .fontSize(14)
        .margin({ top: 5 })
      Text('showClose: ' + (this.showClose ? '是' : '否'))
        .fontSize(14)
        .margin({ top: 5 })
      Text('dragBar: ' + (this.showDragBar ? '是' : '否'))
        .fontSize(14)
        .margin({ top: 5 })

      Column() {
        Row() {
          Text('title')
            .fontSize(14)
            .width(100)
          Toggle({ type: ToggleType.Switch, isOn: this.showTitle })
            .onChange((isOn: boolean) => {
              this.showTitle = isOn
            })
        }
        .margin({ top: 5 })

        Row() {
          Text('shadow')
            .fontSize(14)
            .width(100)
          Toggle({ type: ToggleType.Switch, isOn: this.showShadow })
            .onChange((isOn: boolean) => {
              this.showShadow = isOn
            })
        }
        .margin({ top: 5 })

        Row() {
          Text('border')
            .fontSize(14)
            .width(100)
          Toggle({ type: ToggleType.Switch, isOn: this.showBorder })
            .onChange((isOn: boolean) => {
              this.showBorder = isOn
            })
        }
        .margin({ top: 5 })

        Row() {
          Text('showClose')
            .fontSize(14)
            .width(100)
          Toggle({ type: ToggleType.Switch, isOn: this.showClose })
            .onChange((isOn: boolean) => {
              this.showClose = isOn
            })
        }
        .margin({ top: 5 })

        Row() {
          Text('dragBar')
            .fontSize(14)
            .width(100)
          Toggle({ type: ToggleType.Switch, isOn: this.showDragBar })
            .onChange((isOn: boolean) => {
              this.showDragBar = isOn
            })
        }
        .margin({ top: 5 })
      }
      .margin({ top: 20 })
      .padding(15)
      .backgroundColor('#ffffffff')
      .borderRadius(12)

      Button('关闭居中大尺寸模态')
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.isShow = false
        })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#ffd5d5d5')
  }

  build() {
    Column() {
      Text('示例11: CenterLarge与title/shadow/border属性组合')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('展示CENTER_LARGE与title、shadow、border\nshowClose、dragBar等视觉属性的组合效果')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 CenterLarge (title+shadow+border)')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CENTER_LARGE,
          backgroundColor: '#ffd5d5d5',
          showClose: this.showClose,
          dragBar: this.showDragBar,
          title: this.showTitle ? { title: 'CenterLarge 标题', subtitle: '副标题' } : undefined,
          shadow: this.showShadow ? ShadowStyle.OUTER_FLOATING_MD : undefined,
          borderWidth: this.showBorder ? 2 : 0,
          borderColor: this.showBorder ? Color.Red : Color.Black,
          borderStyle: this.showBorder ? BorderStyle.Solid : BorderStyle.Solid,
          radius: 32,
          onAppear: () => {
            console.info('CenterLargeExample11 onAppear.')
          },
          onDisappear: () => {
            console.info('CenterLargeExample11 onDisappear.')
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
