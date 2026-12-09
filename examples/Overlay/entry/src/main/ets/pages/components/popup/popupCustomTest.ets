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
 * CustomPopupOptions专项(合并页, builder自定义气泡):
 * 1. 避让: avoidTarget/enableHoverMode/onWillDismiss/keyboardAvoidMode。
 * 2. 材质与主题(API 26+): systemMaterial/backgroundEffect/backgroundBlurStyleOptions/colorMode/levelMode。
 * 3. 箭头与样式: arrowPointPosition/arrowWidth/arrowHeight/arrowOffset/radius/width/shadow/focusable。
 */
@Builder
export function PopupCustomBuilder(name: string, param: Object) {
  PopupCustomExample()
}

@Entry
@Component
struct PopupCustomExample {
  pathStack: NavPathStack = new NavPathStack()
  @State handleAvoid1: boolean = false
  @State handleAvoid2: boolean = false
  @State handleAvoid3: boolean = false
  @State handleHover1: boolean = false
  @State handleHover2: boolean = false
  @State handleDismiss1: boolean = false
  @State handleDismiss2: boolean = false
  @State handleDismiss3: boolean = false
  @State handleKeyboard: boolean = false
  @State dismissReason: string = 'init'
  @State keyboardAvoid: boolean = true
  @State handleMaterial1: boolean = false
  @State handleMaterial2: boolean = false
  @State handleMaterial3: boolean = false
  @State handleMaterial4: boolean = false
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
  @State handlePoint1: boolean = false
  @State handlePoint2: boolean = false
  @State handlePoint3: boolean = false
  @State handleArrowWidth1: boolean = false
  @State handleArrowWidth2: boolean = false
  @State handleArrowHeight1: boolean = false
  @State handleOffset1: boolean = false
  @State handleOffset2: boolean = false
  @State handleRadius1: boolean = false
  @State handleRadius2: boolean = false
  @State handleWidthOpt: boolean = false
  @State handleShadow1: boolean = false
  @State handleFocus1: boolean = false
  @State handleFocus2: boolean = false
  @State handleMask1: boolean = false
  @State handleMask2: boolean = false
  @State handleMask3: boolean = false
  @State handleAutoCancel: boolean = false

  @Builder
  CustomPopupBuilder() {
    Column({ space: 5 }) {
      Text('This is a custom popup with CustomPopupOptions, this is a custom popup with options.')
        .fontSize(12)
    }.padding(8)
  }

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 12 }) {
          Text('avoidTarget:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('COVER_TARGET')
              .onClick(() => { this.handleAvoid1 = !this.handleAvoid1 })
              .bindPopup(this.handleAvoid1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                avoidTarget: AvoidanceMode.COVER_TARGET,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleAvoid1 = false } }
              } as CustomPopupOptions)
            Button('AVOID_AROUND_TARGET')
              .onClick(() => { this.handleAvoid2 = !this.handleAvoid2 })
              .bindPopup(this.handleAvoid2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                avoidTarget: AvoidanceMode.AVOID_AROUND_TARGET,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleAvoid2 = false } }
              } as CustomPopupOptions)
            Button('undefined')
              .onClick(() => { this.handleAvoid3 = !this.handleAvoid3 })
              .bindPopup(this.handleAvoid3, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                avoidTarget: undefined,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleAvoid3 = false } }
              } as CustomPopupOptions)
          }

          Text('enableHoverMode(半折叠避让折痕, 需折叠屏观察):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('hover_true')
              .onClick(() => { this.handleHover1 = !this.handleHover1 })
              .bindPopup(this.handleHover1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                enableHoverMode: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleHover1 = false } }
              } as CustomPopupOptions)
            Button('hover_false')
              .onClick(() => { this.handleHover2 = !this.handleHover2 })
              .bindPopup(this.handleHover2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                enableHoverMode: false,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleHover2 = false } }
              } as CustomPopupOptions)
          }

          Text('onWillDismiss:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('willDismiss_false')
              .onClick(() => { this.handleDismiss1 = !this.handleDismiss1 })
              .bindPopup(this.handleDismiss1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                onWillDismiss: false,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleDismiss1 = false } }
              } as CustomPopupOptions)
            Button('willDismiss_true')
              .onClick(() => { this.handleDismiss2 = !this.handleDismiss2 })
              .bindPopup(this.handleDismiss2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                onWillDismiss: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleDismiss2 = false } }
              } as CustomPopupOptions)
            Button('willDismiss_callback')
              .onClick(() => { this.handleDismiss3 = !this.handleDismiss3 })
              .bindPopup(this.handleDismiss3, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                onWillDismiss: (dismissPopupAction: DismissPopupAction) => {
                  this.dismissReason = JSON.stringify(dismissPopupAction.reason)
                  dismissPopupAction.dismiss()
                },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleDismiss3 = false } }
              } as CustomPopupOptions)
          }
          Text(`callback reason: ${this.dismissReason}`)
            .fontSize(12).width('100%')

          Text('keyboardAvoidMode(点击输入框弹出键盘观察):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button(`切换: ${this.keyboardAvoid ? 'DEFAULT' : 'NONE'}`)
              .onClick(() => { this.keyboardAvoid = !this.keyboardAvoid })
            Button('popup')
              .onClick(() => { this.handleKeyboard = !this.handleKeyboard })
              .bindPopup(this.handleKeyboard, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                keyboardAvoidMode: this.keyboardAvoid ? KeyboardAvoidMode.DEFAULT : KeyboardAvoidMode.NONE,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleKeyboard = false } }
              } as CustomPopupOptions)
            TextInput({ placeholder: '弹出软键盘' })
              .width('30%')
          }

          Text('systemMaterial:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('immersive_THIN')
              .onClick(() => { this.handleMaterial1 = !this.handleMaterial1 })
              .bindPopup(this.handleMaterial1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                systemMaterial: new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.THIN }),
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMaterial1 = false } }
              } as CustomPopupOptions)
            Button('immersive_REGULAR')
              .onClick(() => { this.handleMaterial2 = !this.handleMaterial2 })
              .bindPopup(this.handleMaterial2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                systemMaterial: new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.REGULAR }),
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMaterial2 = false } }
              } as CustomPopupOptions)
            Button('immersive_THICK')
              .onClick(() => { this.handleMaterial3 = !this.handleMaterial3 })
              .bindPopup(this.handleMaterial3, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                systemMaterial: new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.THICK }),
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMaterial3 = false } }
              } as CustomPopupOptions)
            Button('immersive_ULTRA_THIN')
              .onClick(() => { this.handleMaterial4 = !this.handleMaterial4 })
              .bindPopup(this.handleMaterial4, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                systemMaterial: new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.ULTRA_THIN }),
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMaterial4 = false } }
              } as CustomPopupOptions)
          }

          Text('backgroundEffect:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('radius_0')
              .onClick(() => { this.handleEffect1 = !this.handleEffect1 })
              .bindPopup(this.handleEffect1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                backgroundEffect: { radius: 0 },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleEffect1 = false } }
              } as CustomPopupOptions)
            Button('radius_40')
              .onClick(() => { this.handleEffect2 = !this.handleEffect2 })
              .bindPopup(this.handleEffect2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                backgroundEffect: { radius: 40 },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleEffect2 = false } }
              } as CustomPopupOptions)
          }

          Text('backgroundBlurStyleOptions:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('FOLLOWS_WINDOW')
              .onClick(() => { this.handleBlur1 = !this.handleBlur1 })
              .bindPopup(this.handleBlur1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                backgroundBlurStyleOptions: { policy: BlurStyleActivePolicy.FOLLOWS_WINDOW_ACTIVE_STATE },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlur1 = false } }
              } as CustomPopupOptions)
            Button('ALWAYS_ACTIVE')
              .onClick(() => { this.handleBlur2 = !this.handleBlur2 })
              .bindPopup(this.handleBlur2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                backgroundBlurStyleOptions: { policy: BlurStyleActivePolicy.ALWAYS_ACTIVE },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlur2 = false } }
              } as CustomPopupOptions)
            Button('ALWAYS_INACTIVE')
              .onClick(() => { this.handleBlur3 = !this.handleBlur3 })
              .bindPopup(this.handleBlur3, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                backgroundBlurStyleOptions: { policy: BlurStyleActivePolicy.ALWAYS_INACTIVE },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlur3 = false } }
              } as CustomPopupOptions)
          }

          Text('colorMode(WithTheme包裹生效):')
            .fontSize(14).width('100%')
          WithTheme({ colorMode: ThemeColorMode.LIGHT }) {
            Row({ space: 10 }) {
              Button('FOLLOW_SYSTEM')
                .onClick(() => { this.handleColor1 = !this.handleColor1 })
                .bindPopup(this.handleColor1, {
                  builder: this.CustomPopupBuilder,
                  placement: Placement.Bottom,
                  colorMode: AnchoredColorMode.FOLLOW_SYSTEM,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleColor1 = false } }
                } as CustomPopupOptions)
              Button('FOLLOW_TARGET')
                .onClick(() => { this.handleColor2 = !this.handleColor2 })
                .bindPopup(this.handleColor2, {
                  builder: this.CustomPopupBuilder,
                  placement: Placement.Bottom,
                  colorMode: AnchoredColorMode.FOLLOW_TARGET,
                  onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleColor2 = false } }
                } as CustomPopupOptions)
            }
          }

          Text('levelMode:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('default')
              .onClick(() => { this.handleLevel1 = !this.handleLevel1 })
              .bindPopup(this.handleLevel1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLevel1 = false } }
              } as CustomPopupOptions)
            Button('OVERLAY')
              .onClick(() => { this.handleLevel2 = !this.handleLevel2 })
              .bindPopup(this.handleLevel2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                levelMode: LevelMode.OVERLAY,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLevel2 = false } }
              } as CustomPopupOptions)
            Button('EMBEDDED')
              .onClick(() => { this.handleLevel3 = !this.handleLevel3 })
              .bindPopup(this.handleLevel3, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                levelMode: LevelMode.EMBEDDED,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLevel3 = false } }
              } as CustomPopupOptions)
          }

          Text('arrowPointPosition:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('START')
              .onClick(() => { this.handlePoint1 = !this.handlePoint1 })
              .bindPopup(this.handlePoint1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                arrowPointPosition: ArrowPointPosition.START,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handlePoint1 = false } }
              } as CustomPopupOptions)
            Button('CENTER')
              .onClick(() => { this.handlePoint2 = !this.handlePoint2 })
              .bindPopup(this.handlePoint2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                arrowPointPosition: ArrowPointPosition.CENTER,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handlePoint2 = false } }
              } as CustomPopupOptions)
            Button('END')
              .onClick(() => { this.handlePoint3 = !this.handlePoint3 })
              .bindPopup(this.handlePoint3, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                arrowPointPosition: ArrowPointPosition.END,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handlePoint3 = false } }
              } as CustomPopupOptions)
          }

          Text('arrowWidth(默认16vp)/arrowHeight(默认8vp):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('arrowWidth_32')
              .onClick(() => { this.handleArrowWidth1 = !this.handleArrowWidth1 })
              .bindPopup(this.handleArrowWidth1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                arrowWidth: 32,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleArrowWidth1 = false } }
              } as CustomPopupOptions)
            Button('arrowWidth_4')
              .onClick(() => { this.handleArrowWidth2 = !this.handleArrowWidth2 })
              .bindPopup(this.handleArrowWidth2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                arrowWidth: 4,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleArrowWidth2 = false } }
              } as CustomPopupOptions)
            Button('arrowHeight_16')
              .onClick(() => { this.handleArrowHeight1 = !this.handleArrowHeight1 })
              .bindPopup(this.handleArrowHeight1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                arrowHeight: 16,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleArrowHeight1 = false } }
              } as CustomPopupOptions)
          }

          Text('arrowOffset(arrowPointPosition不设置时生效):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('offset_0')
              .onClick(() => { this.handleOffset1 = !this.handleOffset1 })
              .bindPopup(this.handleOffset1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                arrowOffset: 0,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleOffset1 = false } }
              } as CustomPopupOptions)
            Button('offset_50')
              .onClick(() => { this.handleOffset2 = !this.handleOffset2 })
              .bindPopup(this.handleOffset2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                arrowOffset: 50,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleOffset2 = false } }
              } as CustomPopupOptions)
          }

          Text('radius(默认20vp)/width/shadow:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('radius_0')
              .onClick(() => { this.handleRadius1 = !this.handleRadius1 })
              .bindPopup(this.handleRadius1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                radius: 0,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRadius1 = false } }
              } as CustomPopupOptions)
            Button('radius_40')
              .onClick(() => { this.handleRadius2 = !this.handleRadius2 })
              .bindPopup(this.handleRadius2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                radius: 40,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRadius2 = false } }
              } as CustomPopupOptions)
            Button('width_200')
              .onClick(() => { this.handleWidthOpt = !this.handleWidthOpt })
              .bindPopup(this.handleWidthOpt, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                width: 200,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleWidthOpt = false } }
              } as CustomPopupOptions)
            Button('shadow')
              .onClick(() => { this.handleShadow1 = !this.handleShadow1 })
              .bindPopup(this.handleShadow1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                shadow: ShadowStyle.OUTER_DEFAULT_LG,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleShadow1 = false } }
              } as CustomPopupOptions)
          }

          Text('focusable(气泡弹出后是否获焦):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('focusable_true')
              .onClick(() => { this.handleFocus1 = !this.handleFocus1 })
              .bindPopup(this.handleFocus1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                focusable: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleFocus1 = false } }
              } as CustomPopupOptions)
            Button('focusable_false')
              .onClick(() => { this.handleFocus2 = !this.handleFocus2 })
              .bindPopup(this.handleFocus2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                focusable: false,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleFocus2 = false } }
              } as CustomPopupOptions)
          }

          Text('mask变体与autoCancel(true自动关闭/false需在气泡内关闭):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('mask_true')
              .onClick(() => { this.handleMask1 = !this.handleMask1 })
              .bindPopup(this.handleMask1, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                mask: true,
                autoCancel: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMask1 = false } }
              } as CustomPopupOptions)
            Button('mask_false')
              .onClick(() => { this.handleMask2 = !this.handleMask2 })
              .bindPopup(this.handleMask2, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                mask: false,
                autoCancel: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMask2 = false } }
              } as CustomPopupOptions)
            Button('mask_color')
              .onClick(() => { this.handleMask3 = !this.handleMask3 })
              .bindPopup(this.handleMask3, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                mask: { color: 0x33416E9E } as PopupMaskType,
                autoCancel: true,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMask3 = false } }
              } as CustomPopupOptions)
          }
          Row({ space: 10 }) {
            Button('autoCancel_false(点击页面不关闭)')
              .onClick(() => { this.handleAutoCancel = !this.handleAutoCancel })
              .bindPopup(this.handleAutoCancel, {
                builder: this.CustomPopupBuilder,
                placement: Placement.Bottom,
                autoCancel: false,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleAutoCancel = false } }
              } as CustomPopupOptions)
          }
        }
        .width('100%').padding(15)
      }
      .width('100%').height('100%')
    }
    .title('PopupCustomTest')
    .onBackPressed(() => { this.pathStack.pop(); return true })
    .onReady((context: NavDestinationContext) => { this.pathStack = context.pathStack; })
  }
}
