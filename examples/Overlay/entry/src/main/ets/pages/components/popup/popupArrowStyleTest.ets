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
 * PopupOptions箭头与气泡样式专项(message气泡):
 * 1. arrowPointPosition: 箭头相对宿主位置(START/CENTER/END, 设置后arrowOffset不生效)。
 * 2. arrowWidth(默认16vp)/arrowHeight(默认8vp): 箭头尺寸, 箭头宽度超过边长减两倍圆角时不绘制。
 * 3. arrowOffset: 箭头在气泡处的偏移(不设置arrowPointPosition时生效)。
 * 4. radius(默认20vp)/width/shadow/targetSpace/placement/offset组合。
 */
@Builder
export function PopupArrowStyleBuilder(name: string, param: Object) {
  PopupArrowStyleExample()
}

@Entry
@Component
struct PopupArrowStyleExample {
  pathStack: NavPathStack = new NavPathStack()
  @State handlePoint1: boolean = false
  @State handlePoint2: boolean = false
  @State handlePoint3: boolean = false
  @State handleArrowWidth1: boolean = false
  @State handleArrowWidth2: boolean = false
  @State handleArrowHeight1: boolean = false
  @State handleArrowHeight2: boolean = false
  @State handleOffset1: boolean = false
  @State handleOffset2: boolean = false
  @State handleRadius1: boolean = false
  @State handleRadius2: boolean = false
  @State handleWidth1: boolean = false
  @State handleShadow1: boolean = false
  @State handleTargetSpace: boolean = false
  @State handlePlacementOffset: boolean = false
  @State handleColor1: boolean = false
  @State handleBlur1: boolean = false
  @State handleBlur2: boolean = false
  arrowMessage: string = 'Popup with arrow style options, popup with arrow style options, ' +
    'popup with arrow style options.'

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 12 }) {
          Text('arrowPointPosition(START/CENTER/END):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('START')
              .onClick(() => { this.handlePoint1 = !this.handlePoint1 })
              .bindPopup(this.handlePoint1, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                arrowPointPosition: ArrowPointPosition.START,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handlePoint1 = false } }
              })
            Button('CENTER')
              .onClick(() => { this.handlePoint2 = !this.handlePoint2 })
              .bindPopup(this.handlePoint2, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                arrowPointPosition: ArrowPointPosition.CENTER,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handlePoint2 = false } }
              })
            Button('END')
              .onClick(() => { this.handlePoint3 = !this.handlePoint3 })
              .bindPopup(this.handlePoint3, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                arrowPointPosition: ArrowPointPosition.END,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handlePoint3 = false } }
              })
          }

          Text('arrowWidth(默认16vp)/arrowHeight(默认8vp):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('arrowWidth_32')
              .onClick(() => { this.handleArrowWidth1 = !this.handleArrowWidth1 })
              .bindPopup(this.handleArrowWidth1, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                arrowWidth: 32,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleArrowWidth1 = false } }
              })
            Button('arrowWidth_4')
              .onClick(() => { this.handleArrowWidth2 = !this.handleArrowWidth2 })
              .bindPopup(this.handleArrowWidth2, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                arrowWidth: 4,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleArrowWidth2 = false } }
              })
            Button('arrowHeight_16')
              .onClick(() => { this.handleArrowHeight1 = !this.handleArrowHeight1 })
              .bindPopup(this.handleArrowHeight1, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                arrowHeight: 16,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleArrowHeight1 = false } }
              })
            Button('arrowHeight_2')
              .onClick(() => { this.handleArrowHeight2 = !this.handleArrowHeight2 })
              .bindPopup(this.handleArrowHeight2, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                arrowHeight: 2,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleArrowHeight2 = false } }
              })
          }

          Text('arrowOffset(arrowPointPosition不设置时生效):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('offset_0')
              .onClick(() => { this.handleOffset1 = !this.handleOffset1 })
              .bindPopup(this.handleOffset1, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                arrowOffset: 0,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleOffset1 = false } }
              })
            Button('offset_60')
              .onClick(() => { this.handleOffset2 = !this.handleOffset2 })
              .bindPopup(this.handleOffset2, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                arrowOffset: 60,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleOffset2 = false } }
              })
          }

          Text('radius(默认20vp)/width/shadow:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('radius_0')
              .onClick(() => { this.handleRadius1 = !this.handleRadius1 })
              .bindPopup(this.handleRadius1, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                radius: 0,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRadius1 = false } }
              })
            Button('radius_40')
              .onClick(() => { this.handleRadius2 = !this.handleRadius2 })
              .bindPopup(this.handleRadius2, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                radius: 40,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRadius2 = false } }
              })
            Button('width_250')
              .onClick(() => { this.handleWidth1 = !this.handleWidth1 })
              .bindPopup(this.handleWidth1, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                width: 250,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleWidth1 = false } }
              })
            Button('shadow')
              .onClick(() => { this.handleShadow1 = !this.handleShadow1 })
              .bindPopup(this.handleShadow1, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                shadow: ShadowStyle.OUTER_DEFAULT_LG,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleShadow1 = false } }
              })
          }

          Text('targetSpace/placement/offset组合:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('targetSpace_30')
              .onClick(() => { this.handleTargetSpace = !this.handleTargetSpace })
              .bindPopup(this.handleTargetSpace, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                targetSpace: 30,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleTargetSpace = false } }
              })
            Button('Top_offset_20')
              .onClick(() => { this.handlePlacementOffset = !this.handlePlacementOffset })
              .bindPopup(this.handlePlacementOffset, {
                message: this.arrowMessage,
                placement: Placement.Top,
                offset: { x: 20, y: 20 },
                onStateChange: (event: PopupStateChangeParam) => {
                  if (!event.isVisible) { this.handlePlacementOffset = false }
                }
              })
          }

          Text('popupColor与backgroundBlurStyle组合:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('popupColor_Red')
              .onClick(() => { this.handleColor1 = !this.handleColor1 })
              .bindPopup(this.handleColor1, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                popupColor: 0xFFF08080,
                backgroundBlurStyle: BlurStyle.NONE,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleColor1 = false } }
              })
            Button('blur_Thin')
              .onClick(() => { this.handleBlur1 = !this.handleBlur1 })
              .bindPopup(this.handleBlur1, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                popupColor: 0x80DC143C,
                backgroundBlurStyle: BlurStyle.COMPONENT_THIN,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlur1 = false } }
              })
            Button('blur_NONE_透明')
              .onClick(() => { this.handleBlur2 = !this.handleBlur2 })
              .bindPopup(this.handleBlur2, {
                message: this.arrowMessage,
                placement: Placement.Bottom,
                popupColor: Color.Transparent,
                backgroundBlurStyle: BlurStyle.NONE,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlur2 = false } }
              })
          }
        }
        .width('100%').padding(15)
      }
      .width('100%').height('100%')
    }
    .title('PopupArrowStyleTest')
    .onBackPressed(() => { this.pathStack.pop(); return true })
    .onReady((context: NavDestinationContext) => { this.pathStack = context.pathStack; })
  }
}
