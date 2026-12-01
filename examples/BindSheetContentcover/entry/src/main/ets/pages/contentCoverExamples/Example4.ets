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
 * 示例4: ContentCover shouldDismiss交互式关闭
 * 该示例展示bindSheet的CONTENT_COVER全屏模态样式的shouldDismiss回调。
 * 当用户尝试关闭半模态时，不会立即关闭，而是通过shouldDismiss.dismiss()控制。
 */
@Entry
@Component
struct ContentCoverExample4 {
  @State isShow: boolean = false
  @State dismissCount: number = 0
  @State allowDismiss: boolean = true
  @State logText: string = '请尝试滑动关闭全屏模态...'

  @Builder
  myBuilder() {
    Column() {
      Text('shouldDismiss 交互式关闭')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('尝试侧滑关闭全屏模态时将触发shouldDismiss回调')
        .fontSize(16)
        .margin({ top: 20 })
        .textAlign(TextAlign.Center)
        .fontColor(Color.Gray)

      Column() {
        Text('当前是否允许关闭: ' + (this.allowDismiss ? '是' : '否'))
          .fontSize(18)
          .margin({ top: 20 })

        Toggle({ type: ToggleType.Switch, isOn: this.allowDismiss })
          .margin({ top: 10 })
          .onChange((isOn: boolean) => {
            this.allowDismiss = isOn
          })

        Text('关闭拦截次数: ' + this.dismissCount)
          .fontSize(16)
          .margin({ top: 20 })
          .fontColor(Color.Gray)

        Button('手动关闭全屏模态')
          .margin({ top: 30 })
          .fontSize(18)
          .onClick(() => {
            this.isShow = false
          })
      }
      .margin({ top: 40 })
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
      Text('示例4: ContentCover shouldDismiss')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('注册shouldDismiss后，关闭操作不会立即生效\n需要在回调中调用dismiss()才会关闭')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 ContentCover 全屏模态')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.dismissCount = 0
          this.allowDismiss = true
          this.logText = '请尝试滑动关闭全屏模态...'
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CONTENT_COVER,
          backgroundColor: '#ffd5d5d5',
          modalTransition: ModalTransition.DEFAULT,
          shouldDismiss: (sheetDismiss: SheetDismiss) => {
            this.dismissCount++
            if (this.allowDismiss) {
              this.logText = `第${this.dismissCount}次拦截: 允许关闭，调用dismiss()`
              sheetDismiss.dismiss()
            } else {
              this.logText = `第${this.dismissCount}次拦截: 不允许关闭，未调用dismiss()`
            }
          },
          onDisappear: () => {
            this.logText = '全屏模态已关闭'
          },
        })

      Text(this.logText)
        .fontSize(16)
        .margin({ top: 20 })
        .padding(15)
        .backgroundColor('#fff5f5f5')
        .borderRadius(10)
        .width('90%')
        .textAlign(TextAlign.Center)
    }
    .justifyContent(FlexAlign.Start)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
