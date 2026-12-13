/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License"),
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

/**
 * Tabs_RecognizerParallel1.ets
 * Tabs组件新增 onShouldBuiltInRecognizerParallelWith 接口测试demo页面（非Modifier场景，属性链直接设置）
 * 参考官方文档"手势阻断增强"示例1（嵌套滚动）+ 示例4（手势触发成功时取消子组件touch）改造：
 * 1. 嵌套滚动（横向）：Tabs内置横向滑动手势与TabContent内横向Scroll通过 onShouldBuiltInRecognizerParallelWith
 *    建立并行关系，结合 parallelGesture 按横向滚动边界动态启停识别器；
 * 2. 手势取消：内层Scroll的onTouch记录触摸状态；手势判定时通过 touchRecognizers 找到内层touch并 cancelTouch
 *    取消（innerState 变为 CANCELLED）；
 * 3. 动态开关：可通过按钮清除/重设回调（传undefined恢复默认行为验证）。
 * 4. 三组对照：实验组（Tabs新增接口 onShouldBuiltInRecognizerParallelWith）、
 *    对照组（不设置接口）、通用接口组（通用属性 shouldBuiltInRecognizerParallelWith）。
 * 与TabsModifierParallel.ets页面逻辑保持一致，仅设置路径不同（本页为属性链直接设置）。
 * 说明：GestureRecognizer、GestureRecognizerState、EventTargetInfo、ScrollableTargetInfo
 * 为UI范式全局声明类型，无需import。
 */
@Entry
@Component
struct Tabs_RecognizerParallel1 {
  scroller: Scroller = new Scroller()
  private childRecognizer: GestureRecognizer = new GestureRecognizer()
  private currentRecognizer: GestureRecognizer = new GestureRecognizer()
  private lastOffset: number = 0
  @State currentIndex: number = 0
  @State parallelTag: string = 'no_tag'
  @State innerAtEdge: string = 'no_edge'
  @State panTriggered: string = 'no_pan'
  @State parallelEnableFlag: boolean = true
  @State innerState: string = 'IDLE'
  @State willCancel: boolean = false
  // 对照组状态（未设置onShouldBuiltInRecognizerParallelWith）
  @State contrastIndex: number = 0
  @State contrastInnerAtEdge: string = 'no_edge'
  @State contrastInnerState: string = 'IDLE'
  @State contrastPanTriggered: string = 'no_pan'
  private contrastWillCancel: boolean = false
  private contrastChildRecognizer: GestureRecognizer = new GestureRecognizer()
  private contrastCurrentRecognizer: GestureRecognizer = new GestureRecognizer()
  private contrastLastOffset: number = 0
  scrollerContrast: Scroller = new Scroller()
  // 第三组（通用接口 shouldBuiltInRecognizerParallelWith 场景）
  @State genericIndex: number = 0
  @State genericInnerAtEdge: string = 'no_edge'
  @State genericInnerState: string = 'IDLE'
  @State genericPanTriggered: string = 'no_pan'
  @State genericParallelTag: string = 'no_tag'
  private genericWillCancel: boolean = false
  private genericChildRecognizer: GestureRecognizer = new GestureRecognizer()
  private genericCurrentRecognizer: GestureRecognizer = new GestureRecognizer()
  private genericLastOffset: number = 0
  scrollerGeneric: Scroller = new Scroller()

  build() {
    Column() {
      Text('Tabs onShouldBuiltInRecognizerParallelWith')
        .fontSize(16)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 10 })

      // 状态区：两列布局压缩纵向占用
      Row() {
        Column() {
          Text(`currentIndex: ${this.currentIndex}`).key('tabs_parallel_index').fontSize(11)
          Text(`parallelEnableFlag: ${this.parallelEnableFlag}`).key('tabs_parallel_flag').fontSize(11)
          Text(`parallelTag: ${this.parallelTag}`).key('tabs_parallel_tag').fontSize(11)
          Text(`innerAtEdge: ${this.innerAtEdge}`).key('tabs_parallel_inner_edge').fontSize(11)
          Text(`panTriggered: ${this.panTriggered}`).key('tabs_parallel_pan_state').fontSize(11)
        }
        .alignItems(HorizontalAlign.Start)
        .layoutWeight(1)

        Column() {
          Text(`innerState: ${this.innerState}`).key('tabs_parallel_inner_state').fontSize(11)
          Text(`contrastIndex: ${this.contrastIndex}`).key('tabs_parallel_contrast_index').fontSize(11)
          Text(`contrastInnerAtEdge: ${this.contrastInnerAtEdge}`).key('tabs_parallel_contrast_edge').fontSize(11)
          Text(`contrastInnerState: ${this.contrastInnerState}`).key('tabs_parallel_contrast_state').fontSize(11)
          Text(`contrastPanTriggered: ${this.contrastPanTriggered}`).key('tabs_parallel_contrast_pan').fontSize(11)
        }
        .alignItems(HorizontalAlign.Start)
        .layoutWeight(1)

        Column() {
          Text(`genericIndex: ${this.genericIndex}`).key('tabs_parallel_generic_index').fontSize(11)
          Text(`genericInnerAtEdge: ${this.genericInnerAtEdge}`).key('tabs_parallel_generic_edge').fontSize(11)
          Text(`genericInnerState: ${this.genericInnerState}`).key('tabs_parallel_generic_state').fontSize(11)
          Text(`genericPanTriggered: ${this.genericPanTriggered}`).key('tabs_parallel_generic_pan').fontSize(11)
          Text(`genericParallelTag: ${this.genericParallelTag}`).key('tabs_parallel_generic_tag').fontSize(11)
        }
        .alignItems(HorizontalAlign.Start)
        .layoutWeight(1)
      }
      .width('100%')

      Button('switch parallel callback')
        .id('tabs_parallel_switch_btn')
        .fontSize(12)
        .height(28)
        .margin({ top: 4 })
        .onClick(() => {
          this.parallelEnableFlag = !this.parallelEnableFlag
        })

      Tabs({ index: this.currentIndex }) {
        TabContent() {
          // 横向Scroll：与Tabs内置横向滑动手势同方向，构成横向嵌套滚动
          Scroll(this.scroller) {
            Row() {
              Text('Tab 0 left spacer')
                .fontSize(12)
                .width(200)
                .height('80%')
                .backgroundColor(0xFFFFFF)
                .borderRadius(10)
                .textAlign(TextAlign.Center)
                .margin({ left: 10 })
              ForEach([1, 2, 3, 4, 5, 6], (item: number) => {
                Text(`inner item ${item}`)
                  .fontSize(12)
                  .width(120)
                  .height('80%')
                  .backgroundColor(0xEEEEEE)
                  .borderRadius(10)
                  .textAlign(TextAlign.Center)
                  .margin({ left: 10 })
              }, (item: number) => item.toString())
              Text('Tab 0 right end')
                .fontSize(12)
                .width(200)
                .height('80%')
                .backgroundColor(0xFFFFFF)
                .borderRadius(10)
                .textAlign(TextAlign.Center)
                .margin({ left: 10, right: 10 })
            }
            .height('100%')
          }
          .id('inner')
          .width('100%')
          .height('100%')
          .scrollable(ScrollDirection.Horizontal)
          .edgeEffect(EdgeEffect.None)
          .onScrollEdge((side: Edge) => {
            this.innerAtEdge = side == Edge.End ? 'end' : (side == Edge.Start ? 'start' : 'none')
          })
          // 示例4：内层子组件onTouch记录触摸状态，被取消后显示CANCELLED
          .onTouch((event: TouchEvent) => {
            if (event.type === TouchType.Down) {
              this.innerState = 'TOUCHING';
              this.willCancel = false;
            } else if (event.type === TouchType.Up || event.type === TouchType.Cancel) {
              if (this.willCancel) {
                this.innerState = 'CANCELLED';
                setTimeout(() => {
                  this.innerState = 'IDLE';
                  this.willCancel = false;
                }, 1000);
              } else {
                this.innerState = 'IDLE';
              }
            }
          })
        }
        .tabBar('Tab0')

        TabContent() {
          Column() {
            Text('Tab 1 content')
              .fontSize(12)
              .width('90%')
              .height('20%')
              .backgroundColor(0xFFFFFF)
              .borderRadius(10)
              .textAlign(TextAlign.Center)
              .margin({ top: 10 })
          }
          .width('100%')
          .height('100%')
          .backgroundColor(0xF0F0F0)
        }
        .tabBar('Tab1')
      }
      .id('tabs_parallel')
      .barPosition(BarPosition.Start)
      .scrollable(true)
      .width('100%')
      .layoutWeight(1)
      .onChange((index: number) => {
        this.currentIndex = index
      })
      // 示例1核心：Tabs内置滑动手势与响应链中其他手势建立并行关系（开关关闭时不设置）
      .onShouldBuiltInRecognizerParallelWith(this.parallelEnableFlag
        ? (current: GestureRecognizer, others: Array<GestureRecognizer>): GestureRecognizer => {
          this.parallelTag = current.getTag()
          for (let i = 0; i < others.length; i++) {
            let target: EventTargetInfo | undefined = others[i].getEventTargetInfo();
            if (target && target.getId() == 'inner' && others[i].isBuiltIn()
              && others[i].getType() == GestureControl.GestureType.PAN_GESTURE) {
              this.currentRecognizer = current;
              this.childRecognizer = others[i];
              return others[i];
            }
          }
          return current;
        }
        : undefined)
      // 示例4核心：手势判定时通过touchRecognizers找到内层touch并cancelTouch取消
      .onGestureRecognizerJudgeBegin((event: BaseGestureEvent, current: GestureRecognizer,
        others: Array<GestureRecognizer>, touchRecognizers?: Array<TouchRecognizer>) => {
        if (current && touchRecognizers) {
          let target: EventTargetInfo | undefined = current.getEventTargetInfo();
          if (target && target.getId() == 'tabs_parallel' && current.isBuiltIn()
            && current.getType() == GestureControl.GestureType.PAN_GESTURE) {
            return GestureJudgeResult.CONTINUE;
          }
          for (let index = 0; index < touchRecognizers.length; index++) {
            const element: TouchRecognizer = touchRecognizers[index];
            let touchTarget: EventTargetInfo | undefined = element.getEventTargetInfo();
            if (touchTarget && touchTarget.getId() == 'inner') {
              this.willCancel = true;
              element.cancelTouch();
            }
          }
        }
        return GestureJudgeResult.CONTINUE;
      })
      // 示例1：并行Pan手势（横向方向），内层横向滚动到边界后动态切换启停，实现内外无缝衔接
      .parallelGesture(
        PanGesture({ direction: PanDirection.Horizontal })
          .onActionUpdate((event: GestureEvent) => {
            if (this.childRecognizer.getState() != GestureRecognizerState.SUCCESSFUL
              || this.currentRecognizer.getState() != GestureRecognizerState.SUCCESSFUL) {
              return;
            }
            this.panTriggered = 'pan_update'
            let target = this.childRecognizer.getEventTargetInfo() as ScrollableTargetInfo;
            let currentTarget = this.currentRecognizer.getEventTargetInfo() as ScrollableTargetInfo;
            if (target instanceof ScrollableTargetInfo && currentTarget instanceof ScrollableTargetInfo) {
              if (target.isEnd()) {
                if ((event.offsetX - this.lastOffset) < 0) {
                  this.childRecognizer.setEnabled(false)
                  if (currentTarget.isEnd()) {
                    this.currentRecognizer.setEnabled(false)
                  } else {
                    this.currentRecognizer.setEnabled(true)
                  }
                } else {
                  this.childRecognizer.setEnabled(true)
                  this.currentRecognizer.setEnabled(false)
                }
              } else if (target.isBegin()) {
                if ((event.offsetX - this.lastOffset) > 0) {
                  this.childRecognizer.setEnabled(false)
                  if (currentTarget.isBegin()) {
                    this.currentRecognizer.setEnabled(false)
                  } else {
                    this.currentRecognizer.setEnabled(true)
                  }
                } else {
                  this.childRecognizer.setEnabled(true)
                  this.currentRecognizer.setEnabled(false)
                }
              } else {
                this.childRecognizer.setEnabled(true)
                this.currentRecognizer.setEnabled(false)
              }
            }
            this.lastOffset = event.offsetX
          })
      )

      // ============ 对照组Tabs：未设置 onShouldBuiltInRecognizerParallelWith，其余结构完全相同 ============
      Text('contrast tabs (without onShouldBuiltInRecognizerParallelWith)')
        .fontSize(13)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 8 })

      Tabs({ index: this.contrastIndex }) {
        TabContent() {
          // 横向Scroll：与实验组结构一致，构成横向嵌套滚动
          Scroll(this.scrollerContrast) {
            Row() {
              Text('Contrast left spacer')
                .fontSize(12)
                .width(200)
                .height('80%')
                .backgroundColor(0xFFFFFF)
                .borderRadius(10)
                .textAlign(TextAlign.Center)
                .margin({ left: 10 })
              ForEach([1, 2, 3, 4, 5, 6], (item: number) => {
                Text(`contrast item ${item}`)
                  .fontSize(12)
                  .width(120)
                  .height('80%')
                  .backgroundColor(0xE8E8E8)
                  .borderRadius(10)
                  .textAlign(TextAlign.Center)
                  .margin({ left: 10 })
              }, (item: number) => item.toString())
              Text('Contrast right end')
                .fontSize(12)
                .width(200)
                .height('80%')
                .backgroundColor(0xFFFFFF)
                .borderRadius(10)
                .textAlign(TextAlign.Center)
                .margin({ left: 10, right: 10 })
            }
            .height('100%')
          }
          .id('inner_contrast')
          .width('100%')
          .height('100%')
          .scrollable(ScrollDirection.Horizontal)
          .edgeEffect(EdgeEffect.None)
          .onScrollEdge((side: Edge) => {
            this.contrastInnerAtEdge = side == Edge.End ? 'end' : (side == Edge.Start ? 'start' : 'none')
          })
          // 与实验组onTouch逻辑完全一致（示例4）
          .onTouch((event: TouchEvent) => {
            if (event.type === TouchType.Down) {
              this.contrastInnerState = 'TOUCHING';
              this.contrastWillCancel = false;
            } else if (event.type === TouchType.Up || event.type === TouchType.Cancel) {
              if (this.contrastWillCancel) {
                this.contrastInnerState = 'CANCELLED';
                setTimeout(() => {
                  this.contrastInnerState = 'IDLE';
                  this.contrastWillCancel = false;
                }, 1000);
              } else {
                this.contrastInnerState = 'IDLE';
              }
            }
          })
        }
        .tabBar('CTab0')

        TabContent() {
          Column() {
            Text('Contrast Tab 1 content')
              .fontSize(12)
              .width('90%')
              .height('20%')
              .backgroundColor(0xFFFFFF)
              .borderRadius(10)
              .textAlign(TextAlign.Center)
              .margin({ top: 10 })
          }
          .width('100%')
          .height('100%')
          .backgroundColor(0xEFEFEF)
        }
        .tabBar('CTab1')
      }
      .id('tabs_parallel_contrast')
      .barPosition(BarPosition.Start)
      .scrollable(true)
      .width('100%')
      .height(180)
      .margin({ top: 4, bottom: 6 })
      .onChange((index: number) => {
        this.contrastIndex = index
      })
      // 与实验组一致：手势判定时通过touchRecognizers找到内层touch并cancelTouch取消（示例4）
      .onGestureRecognizerJudgeBegin((event: BaseGestureEvent, current: GestureRecognizer,
        others: Array<GestureRecognizer>, touchRecognizers?: Array<TouchRecognizer>) => {
        if (current && touchRecognizers) {
          let target: EventTargetInfo | undefined = current.getEventTargetInfo();
          if (target && target.getId() == 'tabs_parallel_contrast' && current.isBuiltIn()
            && current.getType() == GestureControl.GestureType.PAN_GESTURE) {
            return GestureJudgeResult.CONTINUE;
          }
          for (let index = 0; index < touchRecognizers.length; index++) {
            const element: TouchRecognizer = touchRecognizers[index];
            let touchTarget: EventTargetInfo | undefined = element.getEventTargetInfo();
            if (touchTarget && touchTarget.getId() == 'inner_contrast') {
              this.contrastWillCancel = true;
              element.cancelTouch();
            }
          }
        }
        return GestureJudgeResult.CONTINUE;
      })
      // 与实验组一致：并行Pan手势（横向方向），按边界动态启停（示例1）。
      // 唯一差异：对照组未设置onShouldBuiltInRecognizerParallelWith，无法建立并行关系，
      // 因此本PanGesture因并行识别器状态非SUCCESSFUL而不会实际启停内外识别器（对照组观察点）。
      .parallelGesture(
        PanGesture({ direction: PanDirection.Horizontal })
          .onActionUpdate((event: GestureEvent) => {
            if (this.contrastChildRecognizer.getState() != GestureRecognizerState.SUCCESSFUL
              || this.contrastCurrentRecognizer.getState() != GestureRecognizerState.SUCCESSFUL) {
              return;
            }
            this.contrastPanTriggered = 'pan_update'
            let target = this.contrastChildRecognizer.getEventTargetInfo() as ScrollableTargetInfo;
            let currentTarget = this.contrastCurrentRecognizer.getEventTargetInfo() as ScrollableTargetInfo;
            if (target instanceof ScrollableTargetInfo && currentTarget instanceof ScrollableTargetInfo) {
              if (target.isEnd()) {
                if ((event.offsetX - this.contrastLastOffset) < 0) {
                  this.contrastChildRecognizer.setEnabled(false)
                  if (currentTarget.isEnd()) {
                    this.contrastCurrentRecognizer.setEnabled(false)
                  } else {
                    this.contrastCurrentRecognizer.setEnabled(true)
                  }
                } else {
                  this.contrastChildRecognizer.setEnabled(true)
                  this.contrastCurrentRecognizer.setEnabled(false)
                }
              } else if (target.isBegin()) {
                if ((event.offsetX - this.contrastLastOffset) > 0) {
                  this.contrastChildRecognizer.setEnabled(false)
                  if (currentTarget.isBegin()) {
                    this.contrastCurrentRecognizer.setEnabled(false)
                  } else {
                    this.contrastCurrentRecognizer.setEnabled(true)
                  }
                } else {
                  this.contrastChildRecognizer.setEnabled(true)
                  this.contrastCurrentRecognizer.setEnabled(false)
                }
              } else {
                this.contrastChildRecognizer.setEnabled(true)
                this.contrastCurrentRecognizer.setEnabled(false)
              }
            }
            this.contrastLastOffset = event.offsetX
          })
      )

      // ============ 第三组Tabs：使用通用接口 shouldBuiltInRecognizerParallelWith，其余结构完全相同 ============
      Text('generic tabs (with shouldBuiltInRecognizerParallelWith)')
        .fontSize(13)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 8 })

      Tabs({ index: this.genericIndex }) {
        TabContent() {
          // 横向Scroll：与实验组结构一致，构成横向嵌套滚动
          Scroll(this.scrollerGeneric) {
            Row() {
              Text('Generic left spacer')
                .fontSize(12)
                .width(200)
                .height('80%')
                .backgroundColor(0xFFFFFF)
                .borderRadius(10)
                .textAlign(TextAlign.Center)
                .margin({ left: 10 })
              ForEach([1, 2, 3, 4, 5, 6], (item: number) => {
                Text(`generic item ${item}`)
                  .fontSize(12)
                  .width(120)
                  .height('80%')
                  .backgroundColor(0xE8E8E8)
                  .borderRadius(10)
                  .textAlign(TextAlign.Center)
                  .margin({ left: 10 })
              }, (item: number) => item.toString())
              Text('Generic right end')
                .fontSize(12)
                .width(200)
                .height('80%')
                .backgroundColor(0xFFFFFF)
                .borderRadius(10)
                .textAlign(TextAlign.Center)
                .margin({ left: 10, right: 10 })
            }
            .height('100%')
          }
          .id('inner_generic')
          .width('100%')
          .height('100%')
          .scrollable(ScrollDirection.Horizontal)
          .edgeEffect(EdgeEffect.None)
          .onScrollEdge((side: Edge) => {
            this.genericInnerAtEdge = side == Edge.End ? 'end' : (side == Edge.Start ? 'start' : 'none')
          })
          // 与实验组onTouch逻辑完全一致（示例4）
          .onTouch((event: TouchEvent) => {
            if (event.type === TouchType.Down) {
              this.genericInnerState = 'TOUCHING';
              this.genericWillCancel = false;
            } else if (event.type === TouchType.Up || event.type === TouchType.Cancel) {
              if (this.genericWillCancel) {
                this.genericInnerState = 'CANCELLED';
                setTimeout(() => {
                  this.genericInnerState = 'IDLE';
                  this.genericWillCancel = false;
                }, 1000);
              } else {
                this.genericInnerState = 'IDLE';
              }
            }
          })
        }
        .tabBar('GTab0')

        TabContent() {
          Column() {
            Text('Generic Tab 1 content')
              .fontSize(12)
              .width('90%')
              .height('20%')
              .backgroundColor(0xFFFFFF)
              .borderRadius(10)
              .textAlign(TextAlign.Center)
              .margin({ top: 10 })
          }
          .width('100%')
          .height('100%')
          .backgroundColor(0xEFEFEF)
        }
        .tabBar('GTab1')
      }
      .id('tabs_parallel_generic')
      .barPosition(BarPosition.Start)
      .scrollable(true)
      .width('100%')
      .height(180)
      .margin({ top: 4, bottom: 6 })
      .onChange((index: number) => {
        this.genericIndex = index
      })
      // 通用接口核心：与Tabs新增接口参数/返回值语义一致，仅设置路径不同
      .shouldBuiltInRecognizerParallelWith((current: GestureRecognizer,
        others: Array<GestureRecognizer>): GestureRecognizer => {
        this.genericParallelTag = current.getTag()
        for (let i = 0; i < others.length; i++) {
          let target: EventTargetInfo | undefined = others[i].getEventTargetInfo();
          if (target && target.getId() == 'inner_generic' && others[i].isBuiltIn()
            && others[i].getType() == GestureControl.GestureType.PAN_GESTURE) {
            this.genericCurrentRecognizer = current;
            this.genericChildRecognizer = others[i];
            return others[i];
          }
        }
        return current;
      })
      // 与实验组一致：手势判定时通过touchRecognizers找到内层touch并cancelTouch取消（示例4）
      .onGestureRecognizerJudgeBegin((event: BaseGestureEvent, current: GestureRecognizer,
        others: Array<GestureRecognizer>, touchRecognizers?: Array<TouchRecognizer>) => {
        if (current && touchRecognizers) {
          let target: EventTargetInfo | undefined = current.getEventTargetInfo();
          if (target && target.getId() == 'tabs_parallel_generic' && current.isBuiltIn()
            && current.getType() == GestureControl.GestureType.PAN_GESTURE) {
            return GestureJudgeResult.CONTINUE;
          }
          for (let index = 0; index < touchRecognizers.length; index++) {
            const element: TouchRecognizer = touchRecognizers[index];
            let touchTarget: EventTargetInfo | undefined = element.getEventTargetInfo();
            if (touchTarget && touchTarget.getId() == 'inner_generic') {
              this.genericWillCancel = true;
              element.cancelTouch();
            }
          }
        }
        return GestureJudgeResult.CONTINUE;
      })
      // 与实验组一致：并行Pan手势（横向方向），按边界动态启停（示例1）
      .parallelGesture(
        PanGesture({ direction: PanDirection.Horizontal })
          .onActionUpdate((event: GestureEvent) => {
            if (this.genericChildRecognizer.getState() != GestureRecognizerState.SUCCESSFUL ||
                this.genericCurrentRecognizer.getState() != GestureRecognizerState.SUCCESSFUL) {
              return;
            }
            this.genericPanTriggered = 'pan_update'
            let target = this.genericChildRecognizer.getEventTargetInfo() as ScrollableTargetInfo;
            let currentTarget = this.genericCurrentRecognizer.getEventTargetInfo() as ScrollableTargetInfo;
            if (target instanceof ScrollableTargetInfo && currentTarget instanceof ScrollableTargetInfo) {
              if (target.isEnd()) {
                if ((event.offsetX - this.genericLastOffset) < 0) {
                  this.genericChildRecognizer.setEnabled(false)
                  if (currentTarget.isEnd()) {
                    this.genericCurrentRecognizer.setEnabled(false)
                  } else {
                    this.genericCurrentRecognizer.setEnabled(true)
                  }
                } else {
                  this.genericChildRecognizer.setEnabled(true)
                  this.genericCurrentRecognizer.setEnabled(false)
                }
              } else if (target.isBegin()) {
                if ((event.offsetX - this.genericLastOffset) > 0) {
                  this.genericChildRecognizer.setEnabled(false)
                  if (currentTarget.isBegin()) {
                    this.genericCurrentRecognizer.setEnabled(false)
                  } else {
                    this.genericCurrentRecognizer.setEnabled(true)
                  }
                } else {
                  this.genericChildRecognizer.setEnabled(true)
                  this.genericCurrentRecognizer.setEnabled(false)
                }
              } else {
                this.genericChildRecognizer.setEnabled(true)
                this.genericCurrentRecognizer.setEnabled(false)
              }
            }
            this.genericLastOffset = event.offsetX
          })
      )
    }
    .width('100%')
    .height('100%')
  }
}