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

import { uiMaterial, LevelMode } from '@kit.ArkUI';

/**
 * PopupOptions属性专项(合并页):
 * 1. enableHoverMode: 悬停态(半折叠)避让折痕区域(需折叠屏观察)。
 * 2. onWillDismiss: 关闭拦截(false仅show=false可关/true正常响应/回调记录reason)。
 * 3. systemMaterial: 系统材质(ImmersiveMaterial, 设置后背景/边框/阴影不生效)。
 * 4. backgroundEffect/backgroundBlurStyleOptions: 背景效果与模糊激活策略。
 * 5. colorMode: 深浅色模式(需WithTheme包裹生效)。
 * 6. levelMode: 显示层级模式(OVERLAY/EMBEDDED)。
 */
@Builder
export function PopupAttrBuilder(name: string, param: Object) {
  PopupAttrExample()
}

@Entry
@Component
struct PopupAttrExample {
  pathStack: NavPathStack = new NavPathStack()
  @State handleHover1: boolean = false
  @State handleHover2: boolean = false
  @State handleHover3: boolean = false
  @State handleHover4: boolean = false
  @State handleDismiss1: boolean = false
  @State handleDismiss2: boolean = false
  @State handleDismiss3: boolean = false
  @State handleDismiss4: boolean = false
  @State dismissReason: string = 'init'
  @State handleMaterial1: boolean = false
  @State handleMaterial2: boolean = false
  @State handleMaterial3: boolean = false
  @State handleMaterial4: boolean = false
  @State handleMaterial5: boolean = false
  @State handleEffect1: boolean = false
  @State handleEffect2: boolean = false
  @State handleBlur1: boolean = false
  @State handleBlur2: boolean = false
  @State handleBlur3: boolean = false
  @State handleColor1: boolean = false
  @State handleColor2: boolean = false
  @State handleLevel1: boolean = false
  @State handleLevel2: boolean = false
  @State handleLevel3: boolean = false

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 12 }) {
          Text('enableHoverMode(半折叠避让折痕, 需折叠屏观察):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('hover_true')
              .onClick(() => { this.handleHover1 = !this.handleHover1 })
              .bindPopup(this.handleHover1, {
                message: 'Popup with enableHoverMode true.',
                placement: Placement.Bottom,
                enableHoverMode: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleHover1 = false } }
              })
            Button('hover_false')
              .onClick(() => { this.handleHover2 = !this.handleHover2 })
              .bindPopup(this.handleHover2, {
                message: 'Popup with enableHoverMode false.',
                placement: Placement.Bottom,
                enableHoverMode: false,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleHover2 = false } }
              })
            Button('hover_undefined')
              .onClick(() => { this.handleHover3 = !this.handleHover3 })
              .bindPopup(this.handleHover3, {
                message: 'Popup with enableHoverMode undefined.',
                placement: Placement.Bottom,
                enableHoverMode: undefined,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleHover3 = false } }
              })
            Button('hover_动态切换')
              .onClick(() => { this.handleHover4 = !this.handleHover4 })
              .bindPopup(this.handleHover4, {
                message: 'Popup for dynamic enableHoverMode switch.',
                placement: Placement.Bottom,
                enableHoverMode: this.handleHover4,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleHover4 = false } }
              })
          }

          Text('onWillDismiss:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('unset')
              .onClick(() => { this.handleDismiss1 = !this.handleDismiss1 })
              .bindPopup(this.handleDismiss1, {
                message: 'Popup without onWillDismiss.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleDismiss1 = false } }
              })
            Button('willDismiss_false')
              .onClick(() => { this.handleDismiss2 = !this.handleDismiss2 })
              .bindPopup(this.handleDismiss2, {
                message: 'Popup blocked by onWillDismiss false.',
                placement: Placement.Bottom,
                autoCancel: true,
                onWillDismiss: false,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleDismiss2 = false } }
              })
            Button('willDismiss_true')
              .onClick(() => { this.handleDismiss3 = !this.handleDismiss3 })
              .bindPopup(this.handleDismiss3, {
                message: 'Popup with onWillDismiss true.',
                placement: Placement.Bottom,
                onWillDismiss: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleDismiss3 = false } }
              })
            Button('willDismiss_callback')
              .onClick(() => { this.handleDismiss4 = !this.handleDismiss4 })
              .bindPopup(this.handleDismiss4, {
                message: 'Popup with onWillDismiss callback, click mask to get reason.',
                placement: Placement.Bottom,
                onWillDismiss: (dismissPopupAction: DismissPopupAction) => {
                  this.dismissReason = JSON.stringify(dismissPopupAction.reason)
                  dismissPopupAction.dismiss()
                },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleDismiss4 = false } }
              })
          }
          Text(`callback reason: ${this.dismissReason}`)
            .fontSize(12).width('100%')

          Text('systemMaterial:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('immersive_THIN')
              .onClick(() => { this.handleMaterial1 = !this.handleMaterial1 })
              .bindPopup(this.handleMaterial1, {
                message: 'Popup with immersive material THIN.',
                placement: Placement.Bottom,
                systemMaterial: new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.THIN }),
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMaterial1 = false } }
              })
            Button('immersive_REGULAR')
              .onClick(() => { this.handleMaterial2 = !this.handleMaterial2 })
              .bindPopup(this.handleMaterial2, {
                message: 'Popup with immersive material REGULAR.',
                placement: Placement.Bottom,
                systemMaterial: new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.REGULAR }),
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMaterial2 = false } }
              })
            Button('immersive_THICK')
              .onClick(() => { this.handleMaterial3 = !this.handleMaterial3 })
              .bindPopup(this.handleMaterial3, {
                message: 'Popup with immersive material THICK.',
                placement: Placement.Bottom,
                systemMaterial: new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.THICK }),
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMaterial3 = false } }
              })
            Button('immersive_ULTRA_THIN')
              .onClick(() => { this.handleMaterial4 = !this.handleMaterial4 })
              .bindPopup(this.handleMaterial4, {
                message: 'Popup with immersive material ULTRA_THIN.',
                placement: Placement.Bottom,
                systemMaterial: new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.ULTRA_THIN }),
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMaterial4 = false } }
              })
            Button('undefined')
              .onClick(() => { this.handleMaterial5 = !this.handleMaterial5 })
              .bindPopup(this.handleMaterial5, {
                message: 'Popup with systemMaterial undefined.',
                placement: Placement.Bottom,
                systemMaterial: undefined,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMaterial5 = false } }
              })
          }

          Text('backgroundEffect:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('radius_0')
              .onClick(() => { this.handleEffect1 = !this.handleEffect1 })
              .bindPopup(this.handleEffect1, {
                message: 'Popup backgroundEffect radius 0.',
                placement: Placement.Bottom,
                backgroundEffect: { radius: 0 },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleEffect1 = false } }
              })
            Button('radius_40')
              .onClick(() => { this.handleEffect2 = !this.handleEffect2 })
              .bindPopup(this.handleEffect2, {
                message: 'Popup backgroundEffect radius 40.',
                placement: Placement.Bottom,
                backgroundEffect: { radius: 40 },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleEffect2 = false } }
              })
          }

          Text('backgroundBlurStyleOptions:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('FOLLOWS_WINDOW')
              .onClick(() => { this.handleBlur1 = !this.handleBlur1 })
              .bindPopup(this.handleBlur1, {
                message: 'Popup blur policy FOLLOWS_WINDOW_ACTIVE_STATE.',
                placement: Placement.Bottom,
                backgroundBlurStyleOptions: { policy: BlurStyleActivePolicy.FOLLOWS_WINDOW_ACTIVE_STATE },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlur1 = false } }
              })
            Button('ALWAYS_ACTIVE')
              .onClick(() => { this.handleBlur2 = !this.handleBlur2 })
              .bindPopup(this.handleBlur2, {
                message: 'Popup blur policy ALWAYS_ACTIVE.',
                placement: Placement.Bottom,
                backgroundBlurStyleOptions: { policy: BlurStyleActivePolicy.ALWAYS_ACTIVE },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlur2 = false } }
              })
            Button('ALWAYS_INACTIVE')
              .onClick(() => { this.handleBlur3 = !this.handleBlur3 })
              .bindPopup(this.handleBlur3, {
                message: 'Popup blur policy ALWAYS_INACTIVE.',
                placement: Placement.Bottom,
                backgroundBlurStyleOptions: { policy: BlurStyleActivePolicy.ALWAYS_INACTIVE },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlur3 = false } }
              })
          }

          Text('colorMode(WithTheme包裹生效):')
            .fontSize(14).width('100%')
          WithTheme({ colorMode: ThemeColorMode.LIGHT }) {
            Row({ space: 10 }) {
              Button('FOLLOW_SYSTEM')
                .onClick(() => { this.handleColor1 = !this.handleColor1 })
                .bindPopup(this.handleColor1, {
                  message: 'Popup colorMode FOLLOW_SYSTEM under LIGHT theme.',
                  placement: Placement.Bottom,
                  colorMode: AnchoredColorMode.FOLLOW_SYSTEM,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleColor1 = false } }
                })
              Button('FOLLOW_TARGET')
                .onClick(() => { this.handleColor2 = !this.handleColor2 })
                .bindPopup(this.handleColor2, {
                  message: 'Popup colorMode FOLLOW_TARGET under LIGHT theme.',
                  placement: Placement.Bottom,
                  colorMode: AnchoredColorMode.FOLLOW_TARGET,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleColor2 = false } }
                })
            }
          }

          Text('levelMode:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('default')
              .onClick(() => { this.handleLevel1 = !this.handleLevel1 })
              .bindPopup(this.handleLevel1, {
                message: 'Popup levelMode default(overlay).',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLevel1 = false } }
              })
            Button('OVERLAY')
              .onClick(() => { this.handleLevel2 = !this.handleLevel2 })
              .bindPopup(this.handleLevel2, {
                message: 'Popup levelMode OVERLAY.',
                placement: Placement.Bottom,
                levelMode: LevelMode.OVERLAY,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLevel2 = false } }
              })
            Button('EMBEDDED')
              .onClick(() => { this.handleLevel3 = !this.handleLevel3 })
              .bindPopup(this.handleLevel3, {
                message: 'Popup levelMode EMBEDDED.',
                placement: Placement.Bottom,
                levelMode: LevelMode.EMBEDDED,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLevel3 = false } }
              })
          }
        }
        .width('100%').padding(15)
      }
      .width('100%').height('100%')
    }
    .title('PopupAttrTest')
    .onBackPressed(() => { this.pathStack.pop(); return true })
    .onReady((context: NavDestinationContext) => { this.pathStack = context.pathStack; })
  }
}
