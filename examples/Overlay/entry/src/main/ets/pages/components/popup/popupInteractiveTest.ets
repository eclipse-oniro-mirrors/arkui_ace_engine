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
 * bindPopup交互专项(合并页):
 * 1. show参数'!!'双向绑定(API 18+): autoCancel关闭气泡时show自动同步为false, 再次点击可重新弹出。
 * 2. transition(API 12+): TransitionEffect自定义气泡显示/退出动效。
 * 3. onWillDismiss reason对比: 点遮罩触发TOUCH_OUTSIDE, 按back/侧滑触发PRESS_BACK。
 * 4. mask变体: true(透明遮罩)/false(无遮罩)/{color}(指定颜色遮罩)。
 */
@Builder
export function PopupInteractiveBuilder(name: string, param: Object) {
  PopupInteractiveExample()
}

@Entry
@Component
struct PopupInteractiveExample {
  pathStack: NavPathStack = new NavPathStack()
  @State showTwoWay: boolean = false
  @State showTransition: boolean = false
  @State showReason1: boolean = false
  @State showReason2: boolean = false
  @State showMask: boolean = false
  @State showButtons: boolean = false
  @State buttonsInfo: string = 'init'
  @State maskIndex: number = 0
  reason1: string = 'init'
  reason2: string = 'init'
  maskList: (boolean | PopupMaskType)[] = [true, false, { color: 0x336B8E23 } as PopupMaskType]

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 12 }) {
          Text("show参数'!!'双向绑定(autoCancel关闭后变量自动同步false, 再点重新弹出):")
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('twoWay')
              .onClick(() => { this.showTwoWay = !this.showTwoWay })
              .bindPopup(this.showTwoWay!!, {
                message: 'Popup with two-way binding, click blank to close and sync show to false.',
                placement: Placement.Bottom,
                autoCancel: true,
                onStateChange: (event: PopupStateChangeParam) => { }
              })
            Text(`showTwoWay: ${this.showTwoWay}`)
              .fontSize(12)
          }

          Text('transition自定义动效(asymmetric不透明度+位移):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('transition')
              .onClick(() => { this.showTransition = !this.showTransition })
              .bindPopup(this.showTransition, {
                message: 'Popup with custom transition effect, popup with custom transition effect.',
                placement: Placement.Bottom,
                transition: TransitionEffect.asymmetric(
                  TransitionEffect.OPACITY.combine(TransitionEffect.translate({ y: 16 }))
                    .animation({ duration: 600, curve: Curve.EaseOut }),
                  TransitionEffect.OPACITY.animation({ duration: 300, curve: Curve.EaseIn })
                ),
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showTransition = false } }
              })
          }

          Text('onWillDismiss reason对比(callback reason显示在下):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('点遮罩TOUCH_OUTSIDE')
              .onClick(() => { this.showReason1 = !this.showReason1 })
              .bindPopup(this.showReason1, {
                message: 'Click mask to trigger TOUCH_OUTSIDE reason.',
                placement: Placement.Bottom,
                mask: true,
                onWillDismiss: (dismissPopupAction: DismissPopupAction) => {
                  this.reason1 = JSON.stringify(dismissPopupAction.reason)
                  dismissPopupAction.dismiss()
                },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showReason1 = false } }
              })
            Text(`reason: ${this.reason1}`)
              .fontSize(12)
          }
          Row({ space: 10 }) {
            Button('back/侧滑PRESS_BACK')
              .onClick(() => { this.showReason2 = !this.showReason2 })
              .bindPopup(this.showReason2, {
                message: 'Press back or slide to trigger PRESS_BACK reason.',
                placement: Placement.Bottom,
                onWillDismiss: (dismissPopupAction: DismissPopupAction) => {
                  this.reason2 = JSON.stringify(dismissPopupAction.reason)
                  dismissPopupAction.dismiss()
                },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showReason2 = false } }
              })
            Text(`reason: ${this.reason2}`)
              .fontSize(12)
          }

          Text('mask变体(true透明/false无遮罩/指定颜色):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button(`切换mask: ${this.maskIndex}`)
              .onClick(() => {
                this.maskIndex++
                if (this.maskIndex >= this.maskList.length) {
                  this.maskIndex = 0
                }
              })
            Button('popup')
              .onClick(() => { this.showMask = !this.showMask })
              .bindPopup(this.showMask, {
                message: 'Popup with mask variant, popup with mask variant.',
                placement: Placement.Bottom,
                mask: this.maskList[this.maskIndex],
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showMask = false } }
              })
          }

          Text('primaryButton/secondaryButton按钮气泡 + messageOptions文本样式:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('buttons')
              .onClick(() => { this.showButtons = !this.showButtons })
              .bindPopup(this.showButtons, {
                message: 'Popup with primary and secondary buttons.',
                messageOptions: {
                  textColor: Color.White,
                  font: {
                    size: '14vp',
                    style: FontStyle.Italic,
                    weight: FontWeight.Bold
                  }
                },
                popupColor: 0xFF2F4F4F,
                placement: Placement.Bottom,
                autoCancel: false,
                primaryButton: {
                  value: '确认',
                  action: () => {
                    this.buttonsInfo = 'primary clicked'
                    this.showButtons = false
                  }
                },
                secondaryButton: {
                  value: '取消',
                  action: () => {
                    this.buttonsInfo = 'secondary clicked'
                    this.showButtons = false
                  }
                },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showButtons = false } }
              })
            Text(`按钮回调: ${this.buttonsInfo}`)
              .fontSize(12)
          }
        }
        .width('100%').padding(15)
      }
      .width('100%').height('100%')
    }
    .title('PopupInteractiveTest')
    .onBackPressed(() => { this.pathStack.pop(); return true })
    .onReady((context: NavDestinationContext) => { this.pathStack = context.pathStack; })
  }
}
