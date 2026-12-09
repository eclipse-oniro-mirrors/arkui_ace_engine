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
 * bindPopup行为综合(合并页):
 * 1. 多气泡层级: 主窗后弹高于先弹(三气泡叠放)、子窗气泡高于主窗气泡、嵌套气泡、mask层级。
 * 2. 宿主变换: rotate/scale/translate/组合变换 + followTransformOfTarget动态对比、宿主销毁气泡消失。
 * 3. 生命周期: onStateChange全路径记录(时间倒序面板)、快速连点、'!!'双向绑定联动、
 *    onWillDismiss拦截时序、路由跳转/后台场景。
 */
@Builder
export function PopupBehaviorBuilder(name: string, param: Object) {
  PopupBehaviorExample()
}

@Entry
@Component
struct PopupBehaviorExample {
  pathStack: NavPathStack = new NavPathStack()
  @State handleFirst: boolean = false
  @State handleSecond: boolean = false
  @State handleThird: boolean = false
  @State handleFourth: boolean = false
  @State handleFifth: boolean = false
  @State handleInnerMost: boolean = false
  @State handleHostA: boolean = false
  @State handleHostB: boolean = false
  @State handleMaskTrue: boolean = false
  @State handleMaskFalse: boolean = false
  @State handleAutoCycle: boolean = false
  autoCycleTimer: number = -1
  @State handleSubFirst: boolean = false
  @State handleNestedOuter: boolean = false
  @State handleNestedInner: boolean = false
  @State handleMaskCompare: boolean = false
  @State handleRotate: boolean = false
  @State handleScale: boolean = false
  @State handleMove: boolean = false
  @State handleCombo: boolean = false
  @State handleMoveX: boolean = false
  @State handleOpacity: boolean = false
  @State handleSubLimit: boolean = false
  @State handleRepeat: boolean = false
  @State hostOpacity: number = 1
  @State showRoute: boolean = false
  @State handleDestroy: boolean = false
  @State followRotate: boolean = true
  @State followCombo: boolean = true
  @State hostAngle: number = 0
  @State curveIndex: number = 0
  @State hostScale: number = 1
  @State hostOffsetY: number = 0
  @State hostOffsetX: number = 0
  @State destroyVisible: boolean = true
  @State destroyShow: boolean = false
  @State destroyLog: string = 'idle'
  @State showPlain: boolean = false
  @State showFast: boolean = false
  @State showTwoWay: boolean = false
  @State showWillDismiss: boolean = false
  @State showBackground: boolean = false
  @State fastToggleCount: number = 0
  stateLogs: string[] = []

  recordLog(tag: string, visible: boolean): void {
    let stamp = new Date().getTime() % 100000
    this.stateLogs.unshift(`[${stamp}] ${tag}: ${visible ? 'visible' : 'hidden'}`)
    if (this.stateLogs.length > 8) {
      this.stateLogs.pop()
    }
    console.info(`PopupBehaviorTest ${tag} isVisible: ${visible}`)
  }

  @Builder
  behaviorPopupBuilder() {
    Column({ space: 5 }) {
      Text('Popup bound on transformed host, popup on transformed host.')
        .fontSize(12)
    }.padding(8)
  }

  @Builder
  nestedOuterBuilder() {
    Column({ space: 8 }) {
      Text('Outer custom popup, click inner button to open nested popup.')
        .fontSize(12)
      Button('inner popup')
        .fontSize(12)
        .onClick(() => { this.handleNestedInner = !this.handleNestedInner })
        .bindPopup(this.handleNestedInner, {
          message: 'Nested inner popup inside outer popup builder.',
          placement: Placement.Bottom,
          onStateChange: (e: PopupStateChangeParam) => {
            this.recordLog('nestedInner', e.isVisible)
            if (!e.isVisible) {
              this.handleNestedInner = false
              this.handleInnerMost = false
            }
          }
        })
      Button('innermost popup')
        .fontSize(12)
        .onClick(() => { this.handleInnerMost = !this.handleInnerMost })
        .bindPopup(this.handleInnerMost, {
          message: 'Innermost popup, three level nesting demo.',
          placement: Placement.Top,
          onStateChange: (e: PopupStateChangeParam) => {
            this.recordLog('innerMost', e.isVisible)
            if (!e.isVisible) {
              this.handleInnerMost = false
            }
          }
        })
    }.padding(10)
  }

  aboutToDisappear(): void {
    if (this.autoCycleTimer >= 0) {
      clearInterval(this.autoCycleTimer)
      this.autoCycleTimer = -1
    }
  }

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 12 }) {
          Text('多气泡层级(依次弹出first/second/third, 后弹层级递增):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('first')
              .onClick(() => { this.handleFirst = !this.handleFirst })
              .bindPopup(this.handleFirst, {
                message: 'First popup in main window, opened first, lower level.',
                placement: Placement.Bottom,
                autoCancel: false,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('first', e.isVisible)
                  if (!e.isVisible) {
                    this.handleFirst = false
                  }
                }
              })
            Button('second')
              .onClick(() => { this.handleSecond = !this.handleSecond })
              .bindPopup(this.handleSecond, {
                message: 'Second popup in main window, opened later, higher level.',
                placement: Placement.Top,
                autoCancel: false,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('second', e.isVisible)
                  if (!e.isVisible) {
                    this.handleSecond = false
                  }
                }
              })
            Button('third')
              .onClick(() => { this.handleThird = !this.handleThird })
              .bindPopup(this.handleThird, {
                message: 'Third popup opened last, highest level in main window.',
                placement: Placement.Bottom,
                autoCancel: false,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('third', e.isVisible)
                  if (!e.isVisible) {
                    this.handleThird = false
                  }
                }
              })
          }

          Row({ space: 10 }) {
            Button('fourth')
              .onClick(() => { this.handleFourth = !this.handleFourth })
              .bindPopup(this.handleFourth, {
                message: 'Fourth popup, level increases with open order.',
                placement: Placement.Top,
                autoCancel: false,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('fourth', e.isVisible)
                  if (!e.isVisible) {
                    this.handleFourth = false
                  }
                }
              })
            Button('fifth')
              .onClick(() => { this.handleFifth = !this.handleFifth })
              .bindPopup(this.handleFifth, {
                message: 'Fifth popup, opened last among five, highest level.',
                placement: Placement.Bottom,
                autoCancel: false,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('fifth', e.isVisible)
                  if (!e.isVisible) {
                    this.handleFifth = false
                  }
                }
              })
          }

          Text('子窗气泡层级(子窗气泡高于主窗气泡):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('sub_first')
              .onClick(() => { this.handleSubFirst = !this.handleSubFirst })
              .bindPopup(this.handleSubFirst, {
                message: 'Popup in sub window, higher level than main window popups.',
                placement: Placement.Bottom,
                showInSubWindow: true,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('subFirst', e.isVisible)
                  if (!e.isVisible) {
                    this.handleSubFirst = false
                  }
                }
              })
            Button('mask_color层级')
              .onClick(() => { this.handleMaskCompare = !this.handleMaskCompare })
              .bindPopup(this.handleMaskCompare, {
                message: 'Popup with colored mask, mask covers lower level popups.',
                placement: Placement.Bottom,
                mask: { color: 0x33FF0000 } as PopupMaskType,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('maskCompare', e.isVisible)
                  if (!e.isVisible) {
                    this.handleMaskCompare = false
                  }
                }
              })
          }

          Text('自动定时开合(定时器切换show, 观察状态记录节奏):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button(this.autoCycleTimer < 0 ? '启动自动开合' : '停止自动开合')
              .onClick(() => {
                if (this.autoCycleTimer >= 0) {
                  clearInterval(this.autoCycleTimer)
                  this.autoCycleTimer = -1
                  this.handleAutoCycle = false
                } else {
                  this.autoCycleTimer = setInterval(() => {
                    this.handleAutoCycle = !this.handleAutoCycle
                  }, 1200)
                }
              })
            Button('自动气泡')
              .onClick(() => { this.handleAutoCycle = !this.handleAutoCycle })
              .bindPopup(this.handleAutoCycle, {
                message: 'Auto cycle popup, show toggled by timer.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('autoCycle', e.isVisible)
                  if (!e.isVisible) {
                    this.handleAutoCycle = false
                  }
                }
              })
          }

          Text('多气泡mask对比(true透明/false无遮罩):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('mask_true')
              .onClick(() => { this.handleMaskTrue = !this.handleMaskTrue })
              .bindPopup(this.handleMaskTrue, {
                message: 'Multi popup with transparent mask.',
                placement: Placement.Bottom,
                autoCancel: false,
                mask: true,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('maskTrue', e.isVisible)
                  if (!e.isVisible) {
                    this.handleMaskTrue = false
                  }
                }
              })
            Button('mask_false')
              .onClick(() => { this.handleMaskFalse = !this.handleMaskFalse })
              .bindPopup(this.handleMaskFalse, {
                message: 'Multi popup without mask, page interaction still works.',
                placement: Placement.Bottom,
                autoCancel: false,
                mask: false,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('maskFalse', e.isVisible)
                  if (!e.isVisible) {
                    this.handleMaskFalse = false
                  }
                }
              })
          }

          Text('嵌套气泡(外层自定义气泡内再弹内层气泡):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('outer')
              .onClick(() => { this.handleNestedOuter = !this.handleNestedOuter })
              .bindPopup(this.handleNestedOuter, {
                builder: this.nestedOuterBuilder,
                placement: Placement.Bottom,
                autoCancel: false,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('nestedOuter', e.isVisible)
                  if (!e.isVisible) {
                    this.handleNestedOuter = false
                    this.handleNestedInner = false
                    this.handleInnerMost = false
                  }
                }
              } as CustomPopupOptions)
          }

          Text('双宿主联动(两个宿主各自气泡, 互不影响):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('host_A')
              .onClick(() => { this.handleHostA = !this.handleHostA })
              .bindPopup(this.handleHostA, {
                message: 'Popup bound on host A, independent from host B.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('hostA', e.isVisible)
                  if (!e.isVisible) {
                    this.handleHostA = false
                  }
                }
              })
            Button('host_B')
              .onClick(() => { this.handleHostB = !this.handleHostB })
              .bindPopup(this.handleHostB, {
                message: 'Popup bound on host B, independent from host A.',
                placement: Placement.Top,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('hostB', e.isVisible)
                  if (!e.isVisible) {
                    this.handleHostB = false
                  }
                }
              })
          }

          Text('宿主变换(rotate/scale/translate, followTransformOfTarget动态对比):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button(`follow: ${this.followRotate}`)
              .onClick(() => { this.followRotate = !this.followRotate })
            Button('rotate+45')
              .onClick(() => { this.hostAngle = (this.hostAngle + 45) % 360 })
            Button('rotate-45')
              .onClick(() => { this.hostAngle = (this.hostAngle + 315) % 360 })
            Button('popup')
              .rotate({ angle: this.hostAngle })
              .onClick(() => { this.handleRotate = !this.handleRotate })
              .bindPopup(this.handleRotate, {
                builder: this.behaviorPopupBuilder,
                placement: Placement.Bottom,
                followTransformOfTarget: this.followRotate,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRotate = false } }
              } as CustomPopupOptions)
          }

          Text('宿主位置动画(animateTo移动宿主, 气泡跟随):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('animateTo移动')
              .onClick(() => {
                let curves: Curve[] = [Curve.EaseIn, Curve.EaseOut, Curve.EaseInOut]
                this.curveIndex = (this.curveIndex + 1) % curves.length
                animateTo({ duration: 600, curve: curves[this.curveIndex] }, () => {
                  this.hostOffsetY = this.hostOffsetY === 0 ? 120 : 0
                })
              })
            Button('scale+0.3')
              .onClick(() => { this.hostScale = this.hostScale >= 2.5 ? 1 : this.hostScale + 0.3 })
            Button('popup')
              .translate({ y: this.hostOffsetY })
              .scale({ x: this.hostScale, y: this.hostScale })
              .onClick(() => { this.handleMove = !this.handleMove })
              .bindPopup(this.handleMove, {
                builder: this.behaviorPopupBuilder,
                placement: Placement.Bottom,
                followTransformOfTarget: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMove = false } }
              } as CustomPopupOptions)
          }

          Text('水平位移与透明度(气泡不受宿主透明度影响):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('x+100动画')
              .onClick(() => {
                animateTo({ duration: 600, curve: Curve.EaseInOut }, () => {
                  this.hostOffsetX = this.hostOffsetX === 0 ? 100 : 0
                })
              })
            Button('opacity切换')
              .onClick(() => { this.hostOpacity = this.hostOpacity === 1 ? 0.2 : 1 })
            Button('popup')
              .translate({ x: this.hostOffsetX })
              .opacity(this.hostOpacity)
              .onClick(() => { this.handleMoveX = !this.handleMoveX })
              .bindPopup(this.handleMoveX, {
                builder: this.behaviorPopupBuilder,
                placement: Placement.Bottom,
                followTransformOfTarget: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMoveX = false } }
              } as CustomPopupOptions)
          }

          Text('组合变换(rotate+scale+translate同时作用):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button(`follow: ${this.followCombo}`)
              .onClick(() => { this.followCombo = !this.followCombo })
            Button('x+100')
              .onClick(() => { this.hostOffsetX = this.hostOffsetX === 0 ? 100 : 0 })
            Button('popup')
              .rotate({ angle: this.hostAngle })
              .scale({ x: this.hostScale, y: this.hostScale })
              .translate({ x: this.hostOffsetX, y: this.hostOffsetY })
              .onClick(() => { this.handleCombo = !this.handleCombo })
              .bindPopup(this.handleCombo, {
                builder: this.behaviorPopupBuilder,
                placement: Placement.Bottom,
                followTransformOfTarget: this.followCombo,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleCombo = false } }
              } as CustomPopupOptions)
            Button('重置')
              .onClick(() => {
                this.hostAngle = 0
                this.hostScale = 1
                this.hostOffsetX = 0
                this.hostOffsetY = 0
              })
          }
          Text(`变换: rot=${this.hostAngle} scl=${this.hostScale.toFixed(1)} off=${this.hostOffsetX},${this.hostOffsetY}`)
            .fontSize(12).width('100%')

          Text('子窗嵌套限制(子窗气泡内不能再弹子窗气泡):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('sub_nested_limit')
              .onClick(() => { this.handleSubLimit = !this.handleSubLimit })
              .bindPopup(this.handleSubLimit, {
                message: 'showInSubWindow true, subwindow popup cannot open another subwindow popup.',
                placement: Placement.Bottom,
                showInSubWindow: true,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('subNested', e.isVisible)
                  if (!e.isVisible) {
                    this.handleSubLimit = false
                  }
                }
              })
            Button('repeat_autoCancel_false')
              .onClick(() => { this.handleRepeat = !this.handleRepeat })
              .bindPopup(this.handleRepeat, {
                message: 'Repeat toggle popup on same host, autoCancel false keeps visible.',
                placement: Placement.Bottom,
                autoCancel: false,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('repeat', e.isVisible)
                  if (!e.isVisible) {
                    this.handleRepeat = false
                  }
                }
              })
          }

          Text('宿主销毁(销毁后气泡自动消失, 不触发onStateChange):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button(this.destroyVisible ? '销毁宿主' : '重建宿主')
              .onClick(() => { this.destroyVisible = !this.destroyVisible })
            Button('弹出气泡')
              .onClick(() => { this.destroyShow = true })
            if (this.destroyVisible) {
              Button('host')
                .backgroundColor(Color.Orange)
                .bindPopup(this.destroyShow, {
                  message: 'Popup on host, host destroy dismisses popup without onStateChange.',
                  placement: Placement.Bottom,
                  onStateChange: (e: PopupStateChangeParam) => {
                    this.destroyLog = e.isVisible ? 'visible' : 'hidden'
                    if (!e.isVisible) {
                      this.destroyShow = false
                    }
                  }
                })
            }
          }

          Text('onStateChange状态记录(倒序面板, 所有场景共用):')
            .fontSize(14).width('100%')
          Column({ space: 3 }) {
            ForEach(this.stateLogs, (log: string, index: number) => {
              Text(log)
                .fontSize(11)
                .width('100%')
                .padding({ left: 8 })
                .backgroundColor(index === 0 ? 0x22FFD700 : Color.Transparent)
            }, (log: string) => log)
          }
          .width('100%').height(120).backgroundColor(0x11F5F5F5)

          Text(`基础与快速切换(连点计数: ${this.fastToggleCount}):`)
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('基础气泡')
              .onClick(() => { this.showPlain = !this.showPlain })
              .bindPopup(this.showPlain, {
                message: 'Basic popup, click mask to dismiss and record state.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('plain', e.isVisible)
                  if (!e.isVisible) {
                    this.showPlain = false
                  }
                }
              })
            Button('快速连点')
              .onClick(() => {
                this.fastToggleCount++
                this.showFast = !this.showFast
              })
              .bindPopup(this.showFast, {
                message: 'Fast toggle popup, final show value decides final state.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('fast', e.isVisible)
                  if (!e.isVisible) {
                    this.showFast = false
                  }
                }
              })
          }

          Text("'!!'双向绑定与onWillDismiss拦截时序:")
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('双向绑定')
              .onClick(() => { this.showTwoWay = !this.showTwoWay })
              .bindPopup(this.showTwoWay!!, {
                message: 'Two-way binding popup, autoCancel close syncs show to false.',
                placement: Placement.Bottom,
                autoCancel: true,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('twoWay', e.isVisible)
                }
              })
            Button('拦截气泡')
              .onClick(() => { this.showWillDismiss = !this.showWillDismiss })
              .bindPopup(this.showWillDismiss, {
                message: 'Will dismiss popup, dismiss called in callback then state changes.',
                placement: Placement.Bottom,
                onWillDismiss: (dismissPopupAction: DismissPopupAction) => {
                  this.recordLog('willDismiss-intercepted', true)
                  dismissPopupAction.dismiss()
                },
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('willDismiss', e.isVisible)
                  if (!e.isVisible) {
                    this.showWillDismiss = false
                  }
                }
              })
          }

          Text('路由跳转与后台场景(气泡消失, 不触发onWillDismiss):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('路由气泡')
              .onClick(() => { this.showRoute = !this.showRoute })
              .bindPopup(this.showRoute, {
                message: 'Popup before route jump, route change dismisses popup.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('route', e.isVisible)
                  if (!e.isVisible) {
                    this.showRoute = false
                  }
                }
              })
            Button('跳转回弹框首页')
              .onClick(() => {
                this.pathStack.pushPath({ name: 'PopupIndex' })
              })
            Button('后台气泡')
              .onClick(() => { this.showBackground = !this.showBackground })
              .bindPopup(this.showBackground, {
                message: 'Popup for background scenario, switch app to background to dismiss.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => {
                  this.recordLog('background', e.isVisible)
                  if (!e.isVisible) {
                    this.showBackground = false
                  }
                }
              })
          }
          Text(`销毁场景onStateChange记录: ${this.destroyLog}`)
            .fontSize(12).width('100%')
        }
        .width('100%').padding(15)
      }
      .width('100%').height('100%')
    }
    .title('PopupBehaviorTest')
    .onBackPressed(() => { this.pathStack.pop(); return true })
    .onReady((context: NavDestinationContext) => {
      this.pathStack = context.pathStack;
    })
  }
}
