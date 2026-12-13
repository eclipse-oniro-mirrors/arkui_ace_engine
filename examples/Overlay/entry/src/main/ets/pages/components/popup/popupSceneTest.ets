/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

/**
 * bindPopup容器与子窗场景(合并页):
 * 1. 容器: Scroll/List/Grid/Swiper/Stack/RelativeContainer/Refresh内宿主气泡,
 *    滚动跟随/切页消失/长按触发/横竖屏场景。
 * 2. 子窗(showInSubWindow): 主窗/子窗对比、mask变体、autoCancel/onWillDismiss交互、
 *    样式与transition、placement四方向。
 * 3. 限制: 子窗弹窗内不能再弹子窗弹窗; 输入法窗口不支持子窗bindPopup。
 */
@Builder
export function PopupSceneBuilder(name: string, param: Object) {
  PopupSceneExample()
}

@Entry
@Component
struct PopupSceneExample {
  pathStack: NavPathStack = new NavPathStack()
  scroller: Scroller = new Scroller()
  swiperController: SwiperController = new SwiperController()
  @State handleScroll1: boolean = false
  @State handleScroll2: boolean = false
  @State handleList1: boolean = false
  @State handleList2: boolean = false
  @State handleListLong: boolean = false
  @State handleGrid1: boolean = false
  @State handleGrid2: boolean = false
  @State handleSwiper1: boolean = false
  @State handleSwiper2: boolean = false
  @State handleGridLong: boolean = false
  @State handleHScroll: boolean = false
  @State handleFlex: boolean = false
  @State handleStack1: boolean = false
  @State handleRelative1: boolean = false
  @State handleRefresh1: boolean = false
  @State handleRotateScene: boolean = false
  @State handlePress1: boolean = false
  @State refreshInfo: string = 'idle'
  @State pressInfo: string = 'idle'
  @State showMainBasic: boolean = false
  @State showSubBasic: boolean = false
  @State showSubMask: boolean = false
  @State showSubMaskTrue: boolean = false
  @State showSubTransition: boolean = false
  @State showSubAutoCancel: boolean = false
  @State showSubWillDismiss: boolean = false
  @State showSubStyle: boolean = false
  @State showSubTop: boolean = false
  @State showSubLeft: boolean = false
  @State showSubRight: boolean = false
  @State showSubOffset: boolean = false
  @State showSubNoArrow: boolean = false
  @State subReason: string = 'init'
  gridData: number[] = [0, 1, 2, 3, 4, 5, 6, 7]
  subWindowMessage: string = 'Popup shown in created sub window, popup in sub window.'

  @Builder
  pressPopup() {
    Column({ space: 5 }) {
      Text('Long press popup triggered, long press popup triggered.')
        .fontSize(12)
    }.padding(8)
  }

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 12 }) {
          Text('Scroll容器(滚动时观察气泡跟随宿主):')
            .fontSize(14).width('100%')
          Scroll(this.scroller) {
            Column({ space: 8 }) {
              Button('scroll_item_1')
                .onClick(() => { this.handleScroll1 = !this.handleScroll1 })
                .bindPopup(this.handleScroll1, {
                  message: 'Popup in Scroll container item 1.',
                  placement: Placement.Bottom,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleScroll1 = false } }
                })
              Button('scroll_item_2')
                .onClick(() => { this.handleScroll2 = !this.handleScroll2 })
                .bindPopup(this.handleScroll2, {
                  message: 'Popup in Scroll container item 2.',
                  placement: Placement.Top,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleScroll2 = false } }
                })
              Text('padding block').height(120).width('100%')
              Text('padding block').height(120).width('100%')
              Text('padding block').height(120).width('100%')
            }
          }
          .scrollable(ScrollDirection.Vertical)
          .height(180).width('100%').backgroundColor(0x11F5F5F5)

          Text('List容器(列表项宿主):')
            .fontSize(14).width('100%')
          List({ space: 8 }) {
            ListItem() {
              Button('list_item_0')
                .width('90%')
                .onClick(() => { this.handleList1 = !this.handleList1 })
                .bindPopup(this.handleList1, {
                  message: 'Popup in List item 0.',
                  placement: Placement.Bottom,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleList1 = false } }
                })
            }
            ListItem() {
              Button('list_item_1')
                .width('90%')
                .onClick(() => { this.handleList2 = !this.handleList2 })
                .bindPopup(this.handleList2, {
                  message: 'Popup in List item 1.',
                  placement: Placement.Top,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleList2 = false } }
                })
            }
            ListItem() {
              Button('list_item_长按')
                .width('90%')
                .gesture(LongPressGesture({ repeat: false })
                  .onAction(() => { this.handleListLong = true }))
                .bindPopup(this.handleListLong, {
                  message: 'List item long press popup.',
                  placement: Placement.Bottom,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleListLong = false } }
                })
            }
            ListItem() {
              Text('list padding item').height(60).width('90%').fontSize(12)
            }
          }
          .height(200).width('100%').backgroundColor(0x11F5F5F5)

          Text('Grid容器(网格项宿主):')
            .fontSize(14).width('100%')
          Grid() {
            ForEach(this.gridData, (item: number) => {
              GridItem() {
                Button(`grid_${item}`)
                  .fontSize(12)
                  .onClick(() => {
                    if (item === 0) {
                      this.handleGrid1 = !this.handleGrid1
                    } else if (item === 1) {
                      this.handleGrid2 = !this.handleGrid2
                    }
                  })
                  .bindPopup(item === 0 ? this.handleGrid1 : this.handleGrid2, {
                    message: `Popup in Grid item ${item}.`,
                    placement: Placement.Bottom,
                    onStateChange: (e: PopupStateChangeParam) => {
                      if (!e.isVisible) {
                        this.handleGrid1 = false
                        this.handleGrid2 = false
                      }
                    }
                  })
              }
            }, (item: number) => item.toString())
          }
          .columnsTemplate('1fr 1fr 1fr 1fr')
          .columnsGap(8).rowsGap(8)
          .height(90).width('100%')

          Text('Swiper容器(切页时观察气泡消失):')
            .fontSize(14).width('100%')
          Swiper(this.swiperController) {
            Column() {
              Button('swiper_page_0')
                .onClick(() => { this.handleSwiper1 = !this.handleSwiper1 })
                .bindPopup(this.handleSwiper1, {
                  message: 'Popup in Swiper page 0, swipe away to dismiss.',
                  placement: Placement.Bottom,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleSwiper1 = false } }
                })
            }
            .width('100%').height(80).justifyContent(FlexAlign.Center)
            Column() {
              Button('swiper_page_1')
                .onClick(() => { this.handleSwiper2 = !this.handleSwiper2 })
                .bindPopup(this.handleSwiper2, {
                  message: 'Popup in Swiper page 1.',
                  placement: Placement.Top,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleSwiper2 = false } }
                })
            }
            .width('100%').height(80).justifyContent(FlexAlign.Center)
          }
          .indicator(true)
          .width('100%')

          Text('横向Scroll容器与Flex容器:')
            .fontSize(14).width('100%')
          Scroll() {
            Row({ space: 10 }) {
              Button('h_scroll_item')
                .onClick(() => { this.handleHScroll = !this.handleHScroll })
                .bindPopup(this.handleHScroll, {
                  message: 'Popup in horizontal Scroll container.',
                  placement: Placement.Bottom,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleHScroll = false } }
                })
              Text('padding').height(40).width(160).fontSize(12)
              Text('padding').height(40).width(160).fontSize(12)
              Text('padding').height(40).width(160).fontSize(12)
            }
          }
          .scrollable(ScrollDirection.Horizontal)
          .height(60).width('100%').backgroundColor(0x11F5F5F5)
          Flex({ direction: FlexDirection.Row, justifyContent: FlexAlign.SpaceAround }) {
            Button('flex_item')
              .onClick(() => { this.handleFlex = !this.handleFlex })
              .bindPopup(this.handleFlex, {
                message: 'Popup in Flex container item.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleFlex = false } }
              })
          }
          .width('100%').height(50)

          Text('Grid长按触发(GridItem宿主):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('grid_长按弹窗')
              .gesture(LongPressGesture({ repeat: false })
                .onAction(() => { this.handleGridLong = true }))
              .bindPopup(this.handleGridLong, {
                message: 'Grid item long press popup.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleGridLong = false } }
              })
          }

          Text('Stack/RelativeContainer容器:')
            .fontSize(14).width('100%')
          Stack({ alignContent: Alignment.BottomStart }) {
            Text('stack background').fontSize(12).backgroundColor(0x220000FF).padding(10)
            Button('stack_child')
              .onClick(() => { this.handleStack1 = !this.handleStack1 })
              .bindPopup(this.handleStack1, {
                message: 'Popup in Stack child.',
                placement: Placement.Top,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleStack1 = false } }
              })
          }
          .width('100%').height(90).backgroundColor(0x11F5F5F5)
          RelativeContainer() {
            Button('relative_child')
              .id('relChild')
              .alignRules({
                top: { anchor: '__container__', align: VerticalAlign.Top },
                left: { anchor: '__container__', align: HorizontalAlign.Start }
              })
              .onClick(() => { this.handleRelative1 = !this.handleRelative1 })
              .bindPopup(this.handleRelative1, {
                message: 'Popup in RelativeContainer child.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRelative1 = false } }
              })
          }
          .width('100%').height(70).backgroundColor(0x11F5F5F5)

          Text('Refresh容器(下拉刷新区域宿主气泡):')
            .fontSize(14).width('100%')
          Refresh({ refreshing: $$this.handleRefresh1 }) {
            Column() {
              Button(`refresh_child(${this.refreshInfo})`)
                .onClick(() => { this.refreshInfo = 'clicked' })
                .bindPopup(this.handleRefresh1, {
                  message: 'Popup in Refresh container child.',
                  placement: Placement.Bottom,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRefresh1 = false } }
                })
            }
            .width('100%').height(60).justifyContent(FlexAlign.Center)
          }
          .onRefreshing(() => {
            this.refreshInfo = 'refreshing'
            setTimeout(() => {
              this.handleRefresh1 = false
              this.refreshInfo = 'idle'
            }, 1500)
          })
          .width('100%').backgroundColor(0x11F5F5F5)

          Text('横竖屏切换场景(旋转设备后气泡消失):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('横竖屏气泡')
              .onClick(() => { this.handleRotateScene = !this.handleRotateScene })
              .bindPopup(this.handleRotateScene, {
                message: 'Popup for rotation scene, rotate device to dismiss it.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRotateScene = false } }
              })
          }

          Text(`触发方式(点击/长按, 状态: ${this.pressInfo}):`)
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('长按触发')
              .gesture(LongPressGesture({ repeat: false })
                .onAction(() => {
                  this.pressInfo = 'long press'
                  this.handlePress1 = true
                }))
              .onClick(() => {
                this.pressInfo = 'click'
                this.handlePress1 = !this.handlePress1
              })
              .bindPopup(this.handlePress1, {
                builder: this.pressPopup,
                placement: Placement.Bottom,
                autoCancel: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handlePress1 = false } }
              } as CustomPopupOptions)
          }

          Text('子窗主窗对比(同参数showInSubWindow不同):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('主窗气泡')
              .onClick(() => { this.showMainBasic = !this.showMainBasic })
              .bindPopup(this.showMainBasic, {
                message: this.subWindowMessage,
                placement: Placement.Bottom,
                showInSubWindow: false,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showMainBasic = false } }
              })
            Button('子窗气泡')
              .onClick(() => { this.showSubBasic = !this.showSubBasic })
              .bindPopup(this.showSubBasic, {
                message: this.subWindowMessage,
                placement: Placement.Bottom,
                showInSubWindow: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubBasic = false } }
              })
          }

          Text('子窗mask与autoCancel/onWillDismiss:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('sub_mask_true')
              .onClick(() => { this.showSubMaskTrue = !this.showSubMaskTrue })
              .bindPopup(this.showSubMaskTrue, {
                message: this.subWindowMessage,
                placement: Placement.Bottom,
                showInSubWindow: true,
                mask: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubMaskTrue = false } }
              })
            Button('sub_mask_color')
              .onClick(() => { this.showSubMask = !this.showSubMask })
              .bindPopup(this.showSubMask, {
                message: this.subWindowMessage,
                placement: Placement.Bottom,
                showInSubWindow: true,
                mask: { color: 0x332F4F4F } as PopupMaskType,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubMask = false } }
              })
            Button('sub_autoCancel_false')
              .onClick(() => { this.showSubAutoCancel = !this.showSubAutoCancel })
              .bindPopup(this.showSubAutoCancel, {
                message: this.subWindowMessage,
                placement: Placement.Bottom,
                showInSubWindow: true,
                autoCancel: false,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubAutoCancel = false } }
              })
            Button('sub_willDismiss')
              .onClick(() => { this.showSubWillDismiss = !this.showSubWillDismiss })
              .bindPopup(this.showSubWillDismiss, {
                message: this.subWindowMessage,
                placement: Placement.Bottom,
                showInSubWindow: true,
                onWillDismiss: (dismissPopupAction: DismissPopupAction) => {
                  this.subReason = JSON.stringify(dismissPopupAction.reason)
                  dismissPopupAction.dismiss()
                },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubWillDismiss = false } }
              })
          }
          Text(`子窗willDismiss reason: ${this.subReason}`)
            .fontSize(12).width('100%')

          Text('子窗样式(radius/shadow)与placement四方向:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('sub_style')
              .onClick(() => { this.showSubStyle = !this.showSubStyle })
              .bindPopup(this.showSubStyle, {
                message: this.subWindowMessage,
                placement: Placement.Bottom,
                showInSubWindow: true,
                radius: 32,
                shadow: ShadowStyle.OUTER_FLOATING_MD,
                popupColor: 0xFFE6E6FA,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubStyle = false } }
              })
            Button('sub_transition')
              .onClick(() => { this.showSubTransition = !this.showSubTransition })
              .bindPopup(this.showSubTransition, {
                message: this.subWindowMessage,
                placement: Placement.Bottom,
                showInSubWindow: true,
                transition: TransitionEffect.asymmetric(
                  TransitionEffect.OPACITY.combine(TransitionEffect.scale({ x: 0.8, y: 0.8 }))
                    .animation({ duration: 500, curve: Curve.EaseOut }),
                  TransitionEffect.OPACITY.animation({ duration: 200, curve: Curve.EaseIn })
                ),
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubTransition = false } }
              })
            Button('sub_Top')
              .onClick(() => { this.showSubTop = !this.showSubTop })
              .bindPopup(this.showSubTop, {
                message: this.subWindowMessage,
                placement: Placement.Top,
                showInSubWindow: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubTop = false } }
              })
            Button('sub_Left')
              .onClick(() => { this.showSubLeft = !this.showSubLeft })
              .bindPopup(this.showSubLeft, {
                message: this.subWindowMessage,
                placement: Placement.Left,
                showInSubWindow: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubLeft = false } }
              })
            Button('sub_Right')
              .onClick(() => { this.showSubRight = !this.showSubRight })
              .bindPopup(this.showSubRight, {
                message: this.subWindowMessage,
                placement: Placement.Right,
                showInSubWindow: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubRight = false } }
              })
          }

          Text('子窗参数变体(offset/enableArrow):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('sub_offset_30')
              .onClick(() => { this.showSubOffset = !this.showSubOffset })
              .bindPopup(this.showSubOffset, {
                message: this.subWindowMessage,
                placement: Placement.Bottom,
                showInSubWindow: true,
                offset: { x: 30, y: 30 },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubOffset = false } }
              })
            Button('sub_noArrow')
              .onClick(() => { this.showSubNoArrow = !this.showSubNoArrow })
              .bindPopup(this.showSubNoArrow, {
                message: this.subWindowMessage,
                placement: Placement.Bottom,
                showInSubWindow: true,
                enableArrow: false,
                radius: 28,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSubNoArrow = false } }
              })
          }

          Text('限制: 子窗弹窗内不能再弹子窗弹窗; 输入法窗口不支持子窗bindPopup; PC/2in1子窗气泡可拖拽。')
            .fontSize(12).width('100%').fontColor(Color.Gray)
        }
        .width('100%').padding(15)
      }
      .width('100%').height('100%')
    }
    .title('PopupSceneTest')
    .onBackPressed(() => { this.pathStack.pop(); return true })
    .onReady((context: NavDestinationContext) => { this.pathStack = context.pathStack; })
  }
}
