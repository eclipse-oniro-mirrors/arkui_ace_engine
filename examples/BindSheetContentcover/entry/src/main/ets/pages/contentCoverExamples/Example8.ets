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
 * 示例8: ContentCover radiusRenderStrategy圆角绘制模式
 * 该示例展示bindSheet的CONTENT_COVER全屏模态样式的radiusRenderStrategy属性。
 * 通过设置RenderStrategy.FAST和RenderStrategy.OFFSCREEN对比圆角绘制效果。
 */
@Entry
@Component
struct ContentCoverExample8 {
  @State isShow: boolean = false
  @State currentStrategyIndex: number = 0
  private strategyList: RenderStrategy[] = [RenderStrategy.FAST, RenderStrategy.OFFSCREEN]
  private strategyNames: string[] = ['FAST (快速模式)', 'OFFSCREEN (离屏模式)']

  @Builder
  myBuilder() {
    Column() {
      Text('radiusRenderStrategy 圆角绘制模式')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Text('当前绘制模式: ' + this.strategyNames[this.currentStrategyIndex])
        .fontSize(18)
        .margin({ top: 20 })
        .fontColor('#ff1890ff')

      Text('RenderStrategy枚举值: ' + this.strategyList[this.currentStrategyIndex])
        .fontSize(16)
        .margin({ top: 10 })
        .fontColor(Color.Gray)

      Text('FAST: 快速绘制模式，性能优先\nOFFSCREEN: 离屏绘制模式，效果优先')
        .fontSize(14)
        .margin({ top: 20 })
        .fontColor(Color.Gray)
        .textAlign(TextAlign.Center)

      Button('切换绘制模式')
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.currentStrategyIndex = (this.currentStrategyIndex + 1) % this.strategyList.length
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
    .backgroundColor('#ffd5d5d5')
  }

  build() {
    Column() {
      Text('示例8: ContentCover radiusRenderStrategy')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('通过radiusRenderStrategy设置组件绘制圆角的模式\nFAST为快速模式(默认)，OFFSCREEN为离屏模式')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 ContentCover (' + this.strategyNames[this.currentStrategyIndex] + ')')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CONTENT_COVER,
          backgroundColor: '#ffd5d5d5',
          blurStyle: BlurStyle.Thick,
          radiusRenderStrategy: this.strategyList[this.currentStrategyIndex],
          modalTransition: ModalTransition.DEFAULT,
          onAppear: () => {
            console.info('ContentCoverExample8 onAppear. strategy=' + this.strategyNames[this.currentStrategyIndex])
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
