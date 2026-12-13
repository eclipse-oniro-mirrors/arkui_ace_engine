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
 * bindPopup样式与参数控制台(合并页):
 * 1. Placement全12枚举值逐一演示。
 * 2. 动态控制台: placement/offset/targetSpace/radius/箭头尺寸/popupColor/enableArrow/
 *    arrowPoint/messageOptions/autoCancel/showInSubWindow动态切换。
 * 3. messageOptions文本样式: textColor/size/style/weight变体与组合。
 * 4. 边界与异常值: 超长文本高度约束、负值/0值、arrowWidth超界、百分比不支持、
 *    arrowPointPosition与arrowOffset互斥、单字符/空message、popupColor三类型。
 */
@Builder
export function PopupStyleConsoleBuilder(name: string, param: Object) {
  PopupStyleConsoleExample()
}

@Entry
@Component
struct PopupStyleConsoleExample {
  pathStack: NavPathStack = new NavPathStack()
  @State handleLeft: boolean = false
  @State handleRight: boolean = false
  @State handleTop: boolean = false
  @State handleBottom: boolean = false
  @State handleTopLeft: boolean = false
  @State handleTopRight: boolean = false
  @State handleBottomLeft: boolean = false
  @State handleBottomRight: boolean = false
  @State handleLeftTop: boolean = false
  @State handleLeftBottom: boolean = false
  @State handleRightTop: boolean = false
  @State handleRightBottom: boolean = false
  @State consoleShow: boolean = false
  @State placementIndex: number = 0
  @State offsetValue: number = 0
  @State targetSpaceIndex: number = 0
  @State radiusValue: number = 20
  @State arrowWidthValue: number = 16
  @State arrowHeightValue: number = 8
  @State colorIndex: number = 0
  @State arrowEnable: boolean = true
  @State pointIndex: number = 0
  @State textColorIndex: number = 0
  @State fontSizeIndex: number = 0
  @State consoleAutoCancel: boolean = true
  @State consoleSubWindow: boolean = false
  @State showColor1: boolean = false
  @State showColor2: boolean = false
  @State showColor3: boolean = false
  @State showWeight2: boolean = false
  @State handleVeryWide: boolean = false
  @State handlePctSpace: boolean = false
  @State handleZeroWidth: boolean = false
  @State handleZeroSpace: boolean = false
  @State handleZeroArrow: boolean = false
  @State handleEmptyMsg: boolean = false
  @State handleColorNum: boolean = false
  @State handleColorStr: boolean = false
  @State handleColorEnum: boolean = false
  @State handleBlurThin: boolean = false
  @State handleBlurThick: boolean = false
  @State handleBlurUltra: boolean = false
  @State handleShadowXs: boolean = false
  @State handleShadowMd: boolean = false
  @State handleShadowFloating: boolean = false
  @State handleRadius5: boolean = false
  @State handleRadius30: boolean = false
  @State handleRadius50: boolean = false
  @State handlePointStart: boolean = false
  @State handlePointCenter: boolean = false
  @State handleOffset20: boolean = false
  @State handleOffset40: boolean = false
  @State handleNoArrowTop: boolean = false
  @State handleNoArrowLeft: boolean = false
  @State handleSpace8: boolean = false
  @State handleSpace60: boolean = false
  @State handleWidth150: boolean = false
  @State handleWidth250: boolean = false
  @State showSize1: boolean = false
  @State showSize2: boolean = false
  @State showStyle1: boolean = false
  @State showStyle2: boolean = false
  @State showWeight1: boolean = false
  @State showCombo: boolean = false
  @State handleLongText: boolean = false
  @State handleNegWidth: boolean = false
  @State handleBigArrow: boolean = false
  @State handleZeroRadius: boolean = false
  @State handleTinyMsg: boolean = false
  @State handleMutex1: boolean = false
  @State handleMutex2: boolean = false
  placements: Placement[] = [
    Placement.Left, Placement.Right, Placement.Top, Placement.Bottom,
    Placement.TopLeft, Placement.TopRight, Placement.BottomLeft, Placement.BottomRight,
    Placement.LeftTop, Placement.LeftBottom, Placement.RightTop, Placement.RightBottom
  ]
  targetSpaces: number[] = [0, 8, 30, 60]
  colorList: ResourceColor[] = [0xFFFFE4B5, 0xFF87CEEB, 0xFFFFB6C1, 0xFF98FB98, Color.Transparent]
  pointPositions: ArrowPointPosition[] = [ArrowPointPosition.START, ArrowPointPosition.CENTER, ArrowPointPosition.END]
  textColors: ResourceColor[] = [Color.Red, Color.Blue, Color.Green, Color.White]
  fontSizes: string[] = ['10vp', '14vp', '18vp']
  consoleMessage: string = 'Console popup for dynamic parameter switch, console popup for dynamic parameter switch.'
  styleMessage: string = 'Popup message with messageOptions style, popup message with style.'
  superLongText: string = ''

  aboutToAppear(): void {
    for (let i = 0; i < 40; i++) {
      this.superLongText += `Line ${i + 1}: long text to exceed max popup height, long text to exceed, `
    }
  }

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 12 }) {
          Text('Placement全枚举(12个):')
            .fontSize(14).width('100%')
          Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.SpaceAround }) {
            Button('Left').margin(3)
              .onClick(() => { this.handleLeft = !this.handleLeft })
              .bindPopup(this.handleLeft, {
                message: 'Popup with Placement.Left.',
                placement: Placement.Left,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLeft = false } }
              })
            Button('Right').margin(3)
              .onClick(() => { this.handleRight = !this.handleRight })
              .bindPopup(this.handleRight, {
                message: 'Popup with Placement.Right.',
                placement: Placement.Right,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRight = false } }
              })
            Button('Top').margin(3)
              .onClick(() => { this.handleTop = !this.handleTop })
              .bindPopup(this.handleTop, {
                message: 'Popup with Placement.Top.',
                placement: Placement.Top,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleTop = false } }
              })
            Button('Bottom').margin(3)
              .onClick(() => { this.handleBottom = !this.handleBottom })
              .bindPopup(this.handleBottom, {
                message: 'Popup with Placement.Bottom.',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBottom = false } }
              })
            Button('TopLeft').margin(3)
              .onClick(() => { this.handleTopLeft = !this.handleTopLeft })
              .bindPopup(this.handleTopLeft, {
                message: 'Popup with Placement.TopLeft.',
                placement: Placement.TopLeft,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleTopLeft = false } }
              })
            Button('TopRight').margin(3)
              .onClick(() => { this.handleTopRight = !this.handleTopRight })
              .bindPopup(this.handleTopRight, {
                message: 'Popup with Placement.TopRight.',
                placement: Placement.TopRight,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleTopRight = false } }
              })
            Button('BottomLeft').margin(3)
              .onClick(() => { this.handleBottomLeft = !this.handleBottomLeft })
              .bindPopup(this.handleBottomLeft, {
                message: 'Popup with Placement.BottomLeft.',
                placement: Placement.BottomLeft,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBottomLeft = false } }
              })
            Button('BottomRight').margin(3)
              .onClick(() => { this.handleBottomRight = !this.handleBottomRight })
              .bindPopup(this.handleBottomRight, {
                message: 'Popup with Placement.BottomRight.',
                placement: Placement.BottomRight,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBottomRight = false } }
              })
            Button('LeftTop').margin(3)
              .onClick(() => { this.handleLeftTop = !this.handleLeftTop })
              .bindPopup(this.handleLeftTop, {
                message: 'Popup with Placement.LeftTop.',
                placement: Placement.LeftTop,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLeftTop = false } }
              })
            Button('LeftBottom').margin(3)
              .onClick(() => { this.handleLeftBottom = !this.handleLeftBottom })
              .bindPopup(this.handleLeftBottom, {
                message: 'Popup with Placement.LeftBottom.',
                placement: Placement.LeftBottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLeftBottom = false } }
              })
            Button('RightTop').margin(3)
              .onClick(() => { this.handleRightTop = !this.handleRightTop })
              .bindPopup(this.handleRightTop, {
                message: 'Popup with Placement.RightTop.',
                placement: Placement.RightTop,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRightTop = false } }
              })
            Button('RightBottom').margin(3)
              .onClick(() => { this.handleRightBottom = !this.handleRightBottom })
              .bindPopup(this.handleRightBottom, {
                message: 'Popup with Placement.RightBottom.',
                placement: Placement.RightBottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRightBottom = false } }
              })
          }
          .width('100%')

          Text(`动态控制台(placement=${this.placements[this.placementIndex]}, offset=${this.offsetValue}):`)
            .fontSize(14).width('100%')
          Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.SpaceAround }) {
            Button('placement切换').margin(3)
              .onClick(() => {
                this.placementIndex = (this.placementIndex + 1) % this.placements.length
              })
            Button('offset+10').margin(3)
              .onClick(() => { this.offsetValue = (this.offsetValue + 10) % 80 })
            Button('targetSpace切换').margin(3)
              .onClick(() => {
                this.targetSpaceIndex = (this.targetSpaceIndex + 1) % this.targetSpaces.length
              })
            Button('radius切换').margin(3)
              .onClick(() => { this.radiusValue = (this.radiusValue + 10) % 50 })
            Button('arrowWidth切换').margin(3)
              .onClick(() => { this.arrowWidthValue = (this.arrowWidthValue + 8) % 40 })
            Button('arrowHeight切换').margin(3)
              .onClick(() => { this.arrowHeightValue = (this.arrowHeightValue + 4) % 20 })
            Button('popupColor切换').margin(3)
              .onClick(() => { this.colorIndex = (this.colorIndex + 1) % this.colorList.length })
            Button('enableArrow切换').margin(3)
              .onClick(() => { this.arrowEnable = !this.arrowEnable })
            Button('arrowPoint切换').margin(3)
              .onClick(() => { this.pointIndex = (this.pointIndex + 1) % this.pointPositions.length })
            Button('textColor切换').margin(3)
              .onClick(() => { this.textColorIndex = (this.textColorIndex + 1) % this.textColors.length })
            Button('fontSize切换').margin(3)
              .onClick(() => { this.fontSizeIndex = (this.fontSizeIndex + 1) % this.fontSizes.length })
            Button('autoCancel切换').margin(3)
              .onClick(() => { this.consoleAutoCancel = !this.consoleAutoCancel })
            Button('subWindow切换').margin(3)
              .onClick(() => { this.consoleSubWindow = !this.consoleSubWindow })
          }
          .width('100%')
          Button('控制台气泡')
            .onClick(() => { this.consoleShow = !this.consoleShow })
            .bindPopup(this.consoleShow, {
              message: this.consoleMessage,
              placement: this.placements[this.placementIndex],
              offset: { x: this.offsetValue, y: this.offsetValue },
              targetSpace: this.targetSpaces[this.targetSpaceIndex],
              radius: this.radiusValue,
              arrowWidth: this.arrowWidthValue,
              arrowHeight: this.arrowHeightValue,
              popupColor: this.colorList[this.colorIndex],
              enableArrow: this.arrowEnable,
              arrowPointPosition: this.pointPositions[this.pointIndex],
              autoCancel: this.consoleAutoCancel,
              showInSubWindow: this.consoleSubWindow,
              messageOptions: {
                textColor: this.textColors[this.textColorIndex],
                font: {
                  size: this.fontSizes[this.fontSizeIndex],
                  style: FontStyle.Italic,
                  weight: FontWeight.Bold
                }
              },
              onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.consoleShow = false } }
            })

          Text('messageOptions文本样式(textColor/size/style/weight):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('textColor_Red')
              .onClick(() => { this.showColor1 = !this.showColor1 })
              .bindPopup(this.showColor1, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                messageOptions: { textColor: Color.Red },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showColor1 = false } }
              })
            Button('textColor_蓝number')
              .onClick(() => { this.showColor2 = !this.showColor2 })
              .bindPopup(this.showColor2, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                messageOptions: { textColor: 0xFF0000CC },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showColor2 = false } }
              })
            Button('textColor_绿string')
              .onClick(() => { this.showColor3 = !this.showColor3 })
              .bindPopup(this.showColor3, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                messageOptions: { textColor: '#228B22' },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showColor3 = false } }
              })
            Button('size_20')
              .onClick(() => { this.showSize1 = !this.showSize1 })
              .bindPopup(this.showSize1, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                messageOptions: { font: { size: '20vp' } },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSize1 = false } }
              })
            Button('style_Italic')
              .onClick(() => { this.showStyle1 = !this.showStyle1 })
              .bindPopup(this.showStyle1, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                messageOptions: { font: { style: FontStyle.Italic } },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showStyle1 = false } }
              })
          }
          Row({ space: 10 }) {
            Button('weight_Bolder')
              .onClick(() => { this.showWeight1 = !this.showWeight1 })
              .bindPopup(this.showWeight1, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                messageOptions: { font: { weight: FontWeight.Bolder } },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showWeight1 = false } }
              })
            Button('style_Normal')
              .onClick(() => { this.showStyle2 = !this.showStyle2 })
              .bindPopup(this.showStyle2, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                messageOptions: { font: { style: FontStyle.Normal } },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showStyle2 = false } }
              })
            Button('size_40')
              .onClick(() => { this.showSize2 = !this.showSize2 })
              .bindPopup(this.showSize2, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                messageOptions: { font: { size: '40vp' } },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showSize2 = false } }
              })
            Button('weight_Medium')
              .onClick(() => { this.showWeight2 = !this.showWeight2 })
              .bindPopup(this.showWeight2, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                messageOptions: { font: { weight: FontWeight.Medium } },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showWeight2 = false } }
              })
            Button('深色背景组合')
              .onClick(() => { this.showCombo = !this.showCombo })
              .bindPopup(this.showCombo, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                popupColor: 0xFF2F4F4F,
                backgroundBlurStyle: BlurStyle.NONE,
                messageOptions: {
                  textColor: Color.White,
                  font: { size: '16vp', style: FontStyle.Italic, weight: FontWeight.Bold }
                },
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.showCombo = false } }
              })
          }

          Text('边界与异常值(超长/负值/超界/互斥/单字符):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('超长文本')
              .onClick(() => { this.handleLongText = !this.handleLongText })
              .bindPopup(this.handleLongText, {
                message: this.superLongText,
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLongText = false } }
              })
            Button('width_-1')
              .onClick(() => { this.handleNegWidth = !this.handleNegWidth })
              .bindPopup(this.handleNegWidth, {
                message: 'Popup with abnormal width -1, treated as auto width.',
                placement: Placement.Bottom,
                width: -1,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleNegWidth = false } }
              })
            Button('arrowWidth_999')
              .onClick(() => { this.handleBigArrow = !this.handleBigArrow })
              .bindPopup(this.handleBigArrow, {
                message: 'Popup with arrowWidth 999, arrow exceeds edge limit and will not be drawn.',
                placement: Placement.Left,
                arrowWidth: 999,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBigArrow = false } }
              })
            Button('radius_0')
              .onClick(() => { this.handleZeroRadius = !this.handleZeroRadius })
              .bindPopup(this.handleZeroRadius, {
                message: 'Popup with radius 0, square corners.',
                placement: Placement.Bottom,
                radius: 0,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleZeroRadius = false } }
              })
          }
          Row({ space: 10 }) {
            Button('单字符')
              .onClick(() => { this.handleTinyMsg = !this.handleTinyMsg })
              .bindPopup(this.handleTinyMsg, {
                message: 'A',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleTinyMsg = false } }
              })
            Button('超宽气泡')
              .onClick(() => { this.handleVeryWide = !this.handleVeryWide })
              .bindPopup(this.handleVeryWide, {
                message: 'Very wide popup content. Very wide popup content.',
                placement: Placement.Bottom,
                width: 360,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleVeryWide = false } }
              })
            Button('targetSpace_10%')
              .onClick(() => { this.handlePctSpace = !this.handlePctSpace })
              .bindPopup(this.handlePctSpace, {
                message: 'Percent targetSpace not supported, falls back to default.',
                placement: Placement.Bottom,
                targetSpace: '10%',
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handlePctSpace = false } }
              })
            Button('width_0')
              .onClick(() => { this.handleZeroWidth = !this.handleZeroWidth })
              .bindPopup(this.handleZeroWidth, {
                message: 'Popup with width 0 boundary value.',
                placement: Placement.Bottom,
                width: 0,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleZeroWidth = false } }
              })
            Button('仅arrowOffset_50')
              .onClick(() => { this.handleMutex1 = !this.handleMutex1 })
              .bindPopup(this.handleMutex1, {
                message: 'Only arrowOffset 50 set, arrow offset takes effect.',
                placement: Placement.Bottom,
                arrowOffset: 50,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMutex1 = false } }
              })
            Button('point_END+offset_50(互斥)')
              .onClick(() => { this.handleMutex2 = !this.handleMutex2 })
              .bindPopup(this.handleMutex2, {
                message: 'arrowPointPosition END set with arrowOffset 50, arrowOffset is ignored.',
                placement: Placement.Bottom,
                arrowPointPosition: ArrowPointPosition.END,
                arrowOffset: 50,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleMutex2 = false } }
              })
            Button('targetSpace_0')
              .onClick(() => { this.handleZeroSpace = !this.handleZeroSpace })
              .bindPopup(this.handleZeroSpace, {
                message: 'Popup with targetSpace 0, bubble attaches to host.',
                placement: Placement.Bottom,
                targetSpace: 0,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleZeroSpace = false } }
              })
            Button('arrow_0')
              .onClick(() => { this.handleZeroArrow = !this.handleZeroArrow })
              .bindPopup(this.handleZeroArrow, {
                message: 'Popup with arrowWidth 0 and arrowHeight 0.',
                placement: Placement.Bottom,
                arrowWidth: 0,
                arrowHeight: 0,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleZeroArrow = false } }
              })
            Button('空字符串')
              .onClick(() => { this.handleEmptyMsg = !this.handleEmptyMsg })
              .bindPopup(this.handleEmptyMsg, {
                message: '',
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleEmptyMsg = false } }
              })
          }

          Text('popupColor三种类型(number/string/Color枚举):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('number_0xFFFF4444')
              .onClick(() => { this.handleColorNum = !this.handleColorNum })
              .bindPopup(this.handleColorNum, {
                message: 'Popup color as number 0xFFFF4444.',
                placement: Placement.Bottom,
                popupColor: 0xFFFF4444,
                backgroundBlurStyle: BlurStyle.NONE,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleColorNum = false } }
              })
            Button('string_red')
              .onClick(() => { this.handleColorStr = !this.handleColorStr })
              .bindPopup(this.handleColorStr, {
                message: 'Popup color as string red.',
                placement: Placement.Bottom,
                popupColor: 'red',
                backgroundBlurStyle: BlurStyle.NONE,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleColorStr = false } }
              })
            Button('enum_Color_Red')
              .onClick(() => { this.handleColorEnum = !this.handleColorEnum })
              .bindPopup(this.handleColorEnum, {
                message: 'Popup color as enum Color.Red.',
                placement: Placement.Bottom,
                popupColor: Color.Red,
                backgroundBlurStyle: BlurStyle.NONE,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleColorEnum = false } }
              })
          }

          Text('popupColor与backgroundBlurStyle组合:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('blur_Thin')
              .onClick(() => { this.handleBlurThin = !this.handleBlurThin })
              .bindPopup(this.handleBlurThin, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                popupColor: 0x80DC143C,
                backgroundBlurStyle: BlurStyle.COMPONENT_THIN,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlurThin = false } }
              })
            Button('blur_Thick')
              .onClick(() => { this.handleBlurThick = !this.handleBlurThick })
              .bindPopup(this.handleBlurThick, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                popupColor: 0x80416E9E,
                backgroundBlurStyle: BlurStyle.COMPONENT_THICK,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlurThick = false } }
              })
            Button('blur_UltraThick')
              .onClick(() => { this.handleBlurUltra = !this.handleBlurUltra })
              .bindPopup(this.handleBlurUltra, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                popupColor: Color.Transparent,
                backgroundBlurStyle: BlurStyle.COMPONENT_ULTRA_THICK,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBlurUltra = false } }
              })
          }

          Text('shadow枚举变体:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('shadow_XS')
              .onClick(() => { this.handleShadowXs = !this.handleShadowXs })
              .bindPopup(this.handleShadowXs, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                shadow: ShadowStyle.OUTER_DEFAULT_XS,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleShadowXs = false } }
              })
            Button('shadow_MD')
              .onClick(() => { this.handleShadowMd = !this.handleShadowMd })
              .bindPopup(this.handleShadowMd, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                shadow: ShadowStyle.OUTER_DEFAULT_MD,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleShadowMd = false } }
              })
            Button('shadow_Floating_MD')
              .onClick(() => { this.handleShadowFloating = !this.handleShadowFloating })
              .bindPopup(this.handleShadowFloating, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                shadow: ShadowStyle.OUTER_FLOATING_MD,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleShadowFloating = false } }
              })
          }

          Text('radius阶梯(5/30/50):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('radius_5')
              .onClick(() => { this.handleRadius5 = !this.handleRadius5 })
              .bindPopup(this.handleRadius5, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                radius: 5,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRadius5 = false } }
              })
            Button('radius_30')
              .onClick(() => { this.handleRadius30 = !this.handleRadius30 })
              .bindPopup(this.handleRadius30, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                radius: 30,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRadius30 = false } }
              })
            Button('radius_50')
              .onClick(() => { this.handleRadius50 = !this.handleRadius50 })
              .bindPopup(this.handleRadius50, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                radius: 50,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRadius50 = false } }
              })
          }

          Text('arrowPointPosition与arrowOffset速览:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('point_START')
              .onClick(() => { this.handlePointStart = !this.handlePointStart })
              .bindPopup(this.handlePointStart, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                arrowPointPosition: ArrowPointPosition.START,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handlePointStart = false } }
              })
            Button('point_CENTER')
              .onClick(() => { this.handlePointCenter = !this.handlePointCenter })
              .bindPopup(this.handlePointCenter, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                arrowPointPosition: ArrowPointPosition.CENTER,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handlePointCenter = false } }
              })
            Button('offset_20')
              .onClick(() => { this.handleOffset20 = !this.handleOffset20 })
              .bindPopup(this.handleOffset20, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                arrowOffset: 20,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleOffset20 = false } }
              })
            Button('offset_40')
              .onClick(() => { this.handleOffset40 = !this.handleOffset40 })
              .bindPopup(this.handleOffset40, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                arrowOffset: 40,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleOffset40 = false } }
              })
          }

          Text('enableArrow为false(不同placement):')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('noArrow_Top')
              .onClick(() => { this.handleNoArrowTop = !this.handleNoArrowTop })
              .bindPopup(this.handleNoArrowTop, {
                message: this.styleMessage,
                placement: Placement.Top,
                enableArrow: false,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleNoArrowTop = false } }
              })
            Button('noArrow_Left')
              .onClick(() => { this.handleNoArrowLeft = !this.handleNoArrowLeft })
              .bindPopup(this.handleNoArrowLeft, {
                message: this.styleMessage,
                placement: Placement.Left,
                enableArrow: false,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleNoArrowLeft = false } }
              })
          }

          Text('targetSpace与width阶梯:')
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('space_8')
              .onClick(() => { this.handleSpace8 = !this.handleSpace8 })
              .bindPopup(this.handleSpace8, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                targetSpace: 8,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleSpace8 = false } }
              })
            Button('space_60')
              .onClick(() => { this.handleSpace60 = !this.handleSpace60 })
              .bindPopup(this.handleSpace60, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                targetSpace: 60,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleSpace60 = false } }
              })
            Button('width_150')
              .onClick(() => { this.handleWidth150 = !this.handleWidth150 })
              .bindPopup(this.handleWidth150, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                width: 150,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleWidth150 = false } }
              })
            Button('width_250')
              .onClick(() => { this.handleWidth250 = !this.handleWidth250 })
              .bindPopup(this.handleWidth250, {
                message: this.styleMessage,
                placement: Placement.Bottom,
                width: 250,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleWidth250 = false } }
              })
          }
        }
        .width('100%').padding(15)
      }
      .width('100%').height('100%')
    }
    .title('PopupStyleConsoleTest')
    .onBackPressed(() => { this.pathStack.pop(); return true })
    .onReady((context: NavDestinationContext) => { this.pathStack = context.pathStack; })
  }
}
