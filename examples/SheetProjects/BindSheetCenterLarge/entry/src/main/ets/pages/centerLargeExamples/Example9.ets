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
 * 示例9: CenterLarge与智感握姿adaptToHandedness
 * 该示例展示bindSheet的CENTER_LARGE居中大尺寸模态样式与智感握姿接口adaptToHandedness配合使用。
 * adaptToHandedness使半模态跟随触发它的组件的位置偏移，
 * 支持FOLLOW_ANCHOR（跟随锚点）和FOLLOW_GRIP_HAND（跟随握姿手）两种模式。
 */
import { HandednessFollowMode } from '@ohos.arkui.dialog';

@Entry
@Component
struct CenterLargeExample9 {
  @State isShow: boolean = false
  @State currentMode: HandednessFollowMode = HandednessFollowMode.FOLLOW_ANCHOR
  @State modeIndex: number = 0
  @State modeText: string = 'FOLLOW_ANCHOR'

  private modeList: HandednessFollowMode[] = [
    HandednessFollowMode.NONE,
    HandednessFollowMode.FOLLOW_ANCHOR,
    HandednessFollowMode.FOLLOW_GRIP_HAND
  ]
  private modeNames: string[] = [
    'NONE (不适配)',
    'FOLLOW_ANCHOR (跟随锚点)',
    'FOLLOW_GRIP_HAND (跟随握姿手)'
  ]

  @Builder
  myBuilder() {
    Column() {
      Text('智感握姿 adaptToHandedness')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前模式: ' + this.modeNames[this.modeIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Text('preferType: SheetType.CENTER_LARGE')
        .fontSize(14)
        .margin({ top: 10 })
        .fontColor(Color.Gray)

      Text('adaptToHandness使半模态跟随触发组件位置偏移\nFOLLOW_ANCHOR跟随锚点组件位置\nFOLLOW_GRIP_HAND跟随握姿手方向')
        .fontSize(14)
        .margin({ top: 15 })
        .textAlign(TextAlign.Center)
        .fontColor(Color.Gray)

      Button('关闭居中大尺寸模态')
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
      Text('示例9: CenterLarge与智感握姿adaptToHandedness')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 10 })

      Text('adaptToHandedness属性配合CENTER_LARGE使用\n使半模态根据握持习惯跟随偏移')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 20 })

      Row() {
        Button('左侧按钮')
          .onClick(() => {
            this.modeIndex = 1
            this.currentMode = this.modeList[1]
            this.modeText = this.modeNames[1]
            this.isShow = true
          })
          .fontSize(16)
          .margin({ right: 10 })

        Button('中间按钮')
          .onClick(() => {
            this.modeIndex = 2
            this.currentMode = this.modeList[2]
            this.modeText = this.modeNames[2]
            this.isShow = true
          })
          .fontSize(16)
          .margin({ right: 10 })

        Button('右侧按钮')
          .onClick(() => {
            this.modeIndex = 1
            this.currentMode = this.modeList[1]
            this.modeText = this.modeNames[1]
            this.isShow = true
          })
          .fontSize(16)
      }
      .margin({ bottom: 20 })
      .bindSheet(this.isShow, this.myBuilder(), {
        preferType: SheetType.CENTER_LARGE,
        backgroundColor: '#ffd5d5d5',
        showClose: true,
        width: 400,
        title: { title: 'CenterLarge 智感握姿', subtitle: this.modeText },
        adaptToHandedness: this.currentMode,
        onAppear: () => {
          console.info('CenterLargeExample9 onAppear. mode=' + this.modeText)
        },
        onDisappear: () => {
          console.info('CenterLargeExample9 onDisappear.')
        },
      })

      Column() {
        Text('当前适配模式:')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 5 })
        Text(this.modeText)
          .fontSize(18)
          .fontColor('#ff1890ff')
      }
      .margin({ top: 20 })
      .padding(20)
      .backgroundColor('#fff0f0f0')
      .borderRadius(12)

      Text('提示: 分别点击左侧、中间、右侧按钮\n观察半模态弹出位置是否跟随按钮位置偏移')
        .fontSize(14)
        .margin({ top: 15 })
        .fontColor(Color.Gray)
        .textAlign(TextAlign.Center)
    }
    .justifyContent(FlexAlign.Start)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
