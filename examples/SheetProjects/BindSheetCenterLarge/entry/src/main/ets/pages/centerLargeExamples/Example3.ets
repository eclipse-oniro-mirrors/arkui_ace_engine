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
 * 示例3: CenterLarge生命周期回调
 * 该示例展示bindSheet的CENTER_LARGE居中大尺寸模态样式的全部生命周期回调：
 * onWillAppear, onAppear, onWillDisappear, onDisappear。
 * 每个回调触发时在界面上显示对应的日志信息。
 */
@Entry
@Component
struct CenterLargeExample3 {
  @State isShow: boolean = false
  @State logText: string = '等待操作...'
  @State eventCount: number = 0

  private addLog(eventName: string): void {
    this.eventCount++
    let timestamp = new Date().toLocaleTimeString()
    this.logText = `[${this.eventCount}] ${timestamp} - ${eventName}\n` + this.logText
  }

  @Builder
  myBuilder() {
    Column() {
      Text('居中大尺寸模态内容区域')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('生命周期日志已输出到主页面')
        .fontSize(16)
        .margin({ top: 20 })
        .fontColor(Color.Gray)

      Text('preferType: SheetType.CENTER_LARGE')
        .fontSize(14)
        .margin({ top: 10 })
        .fontColor(Color.Gray)

      Button('关闭居中大尺寸模态')
        .margin({ top: 40 })
        .fontSize(20)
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
      Text('示例3: CenterLarge生命周期回调')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 10 })

      Button('显示 CenterLarge 居中大尺寸模态')
        .fontSize(18)
        .margin({ bottom: 20 })
        .onClick(() => {
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CENTER_LARGE,
          backgroundColor: '#ffd5d5d5',
          showClose: true,
          onWillAppear: () => {
            this.addLog('onWillAppear - 居中大尺寸模态即将显示(动画开始前)')
          },
          onAppear: () => {
            this.addLog('onAppear - 居中大尺寸模态已显示(动画结束后)')
          },
          onWillDisappear: () => {
            this.addLog('onWillDisappear - 居中大尺寸模态即将消失(动画开始前)')
          },
          onDisappear: () => {
            this.addLog('onDisappear - 居中大尺寸模态已消失(动画结束后)')
          },
        })

      Scroll() {
        Column() {
          Text(this.logText)
            .fontSize(14)
            .fontColor('#ff333333')
            .width('100%')
            .padding(10)
        }
        .width('100%')
      }
      .width('90%')
      .height('50%')
      .backgroundColor('#fff5f5f5')
      .borderRadius(10)
      .padding(10)
    }
    .justifyContent(FlexAlign.Start)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
