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

import { window } from '@kit.ArkUI';

/**
 * bindPopup避让专项(合并页):
 * 1. avoidTarget: 避让时是否覆盖指向组件(COVER_TARGET/AVOID_AROUND_TARGET/undefined/动态切换)。
 * 2. 安全区避让(引擎默认行为): 气泡自动避让状态栏/挖孔(横屏左右安全区计入边距)/系统导航条,
 *    自由窗口下避让容器标题栏与三键(avoidPopupFreeNav默认开启), 显示避让区数值。
 * 3. keyboardAvoidMode: 软键盘避让(DEFAULT/NONE动态切换)。
 */
@Builder
export function PopupAvoidBuilder(name: string, param: Object) {
  PopupAvoidExample()
}

@Entry
@Component
struct PopupAvoidExample {
  pathStack: NavPathStack = new NavPathStack()
  @State handleAvoid1: boolean = false
  @State handleAvoid2: boolean = false
  @State handleAvoid3: boolean = false
  @State handleAvoid4: boolean = false
  @State avoidTargetIndex: number = 0
  @State avoidTargetList: (AvoidanceMode | undefined)[] = [
    AvoidanceMode.COVER_TARGET, AvoidanceMode.AVOID_AROUND_TARGET, undefined
  ]
  @State handleTop: boolean = false
  @State handleBottom: boolean = false
  @State handleLeft: boolean = false
  @State handleRight: boolean = false
  @State handleKeyboard: boolean = false
  @State keyboardAvoid: boolean = true
  @State avoidInfo: string = 'avoid area: not loaded'
  longMessage: string = 'Popup avoids target and safe area automatically, popup avoids automatically, ' +
    'popup avoids target and safe area automatically, popup avoids automatically, ' +
    'popup avoids target and safe area automatically, popup avoids automatically.'

  async loadAvoidArea(): Promise<void> {
    try {
      let ctx = this.getUIContext().getHostContext()
      if (!ctx) {
        return
      }
      let win = await window.getLastWindow(ctx)
      let systemArea = win.getWindowAvoidArea(window.AvoidAreaType.TYPE_SYSTEM)
      let cutoutArea = win.getWindowAvoidArea(window.AvoidAreaType.TYPE_CUTOUT)
      let navArea = win.getWindowAvoidArea(window.AvoidAreaType.TYPE_NAVIGATION_INDICATOR)
      this.avoidInfo = `system(top): ${systemArea.topRect.height}vp, ` +
        `cutout(top): ${cutoutArea.topRect.height}vp, nav(bottom): ${navArea.bottomRect.height}vp`
    } catch (err) {
      console.error('PopupAvoidTest get avoid area failed: ' + JSON.stringify(err))
    }
  }

  aboutToAppear(): void {
    this.loadAvoidArea()
  }

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 12 }) {
          Text(`avoidTarget:`)
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button('COVER_TARGET')
              .onClick(() => { this.handleAvoid1 = !this.handleAvoid1 })
              .bindPopup(this.handleAvoid1, {
                message: this.longMessage,
                placement: Placement.Bottom,
                avoidTarget: AvoidanceMode.COVER_TARGET,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleAvoid1 = false } }
              })
            Button('AVOID_AROUND_TARGET')
              .onClick(() => { this.handleAvoid2 = !this.handleAvoid2 })
              .bindPopup(this.handleAvoid2, {
                message: this.longMessage,
                placement: Placement.Bottom,
                avoidTarget: AvoidanceMode.AVOID_AROUND_TARGET,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleAvoid2 = false } }
              })
            Button('undefined')
              .onClick(() => { this.handleAvoid3 = !this.handleAvoid3 })
              .bindPopup(this.handleAvoid3, {
                message: this.longMessage,
                placement: Placement.Bottom,
                avoidTarget: undefined,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleAvoid3 = false } }
              })
            Button('动态切换 : ' + this.avoidTargetList[this.avoidTargetIndex])
              .onClick(() => {
                this.avoidTargetIndex++
                if (this.avoidTargetIndex >= this.avoidTargetList.length) {
                  this.avoidTargetIndex = 0
                }
              })
            Button('popup')
              .onClick(() => { this.handleAvoid4 = !this.handleAvoid4 })
              .bindPopup(this.handleAvoid4, {
                message: this.longMessage,
                placement: Placement.Bottom,
                avoidTarget: this.avoidTargetList[this.avoidTargetIndex],
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleAvoid4 = false } }
              })
          }

          Text(`安全区避让(状态栏/挖孔/导航条, 自由窗口避让三键为引擎默认行为, 需2in1/自由窗口观察):`)
            .fontSize(14).width('100%')
          Text(this.avoidInfo)
            .fontSize(12).width('100%').textAlign(TextAlign.Center)
          Row({ space: 10 }) {
            Button('top')
              .onClick(() => { this.handleTop = !this.handleTop })
              .bindPopup(this.handleTop, {
                message: this.longMessage,
                placement: Placement.Top,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleTop = false } }
              })
            Button('left')
              .onClick(() => { this.handleLeft = !this.handleLeft })
              .bindPopup(this.handleLeft, {
                message: this.longMessage,
                placement: Placement.Left,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleLeft = false } }
              })
            Button('right')
              .onClick(() => { this.handleRight = !this.handleRight })
              .bindPopup(this.handleRight, {
                message: this.longMessage,
                placement: Placement.Right,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleRight = false } }
              })
            Button('bottom')
              .onClick(() => { this.handleBottom = !this.handleBottom })
              .bindPopup(this.handleBottom, {
                message: this.longMessage,
                placement: Placement.Bottom,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleBottom = false } }
              })
          }

          Text(`keyboardAvoidMode(点击输入框弹出软键盘观察):`)
            .fontSize(14).width('100%')
          Row({ space: 10 }) {
            Button(`切换: ${this.keyboardAvoid ? 'DEFAULT' : 'NONE'}`)
              .onClick(() => { this.keyboardAvoid = !this.keyboardAvoid })
            Button('popup')
              .onClick(() => { this.handleKeyboard = !this.handleKeyboard })
              .bindPopup(this.handleKeyboard, {
                message: this.longMessage,
                placement: Placement.Bottom,
                keyboardAvoidMode: this.keyboardAvoid ? KeyboardAvoidMode.DEFAULT : KeyboardAvoidMode.NONE,
                onStateChange: (e: PopupStateChangeParam) => { if (!e.isVisible) { this.handleKeyboard = false } }
              })
            TextInput({ placeholder: '弹出软键盘' })
              .width('30%')
          }
        }
        .width('100%').padding(15)
      }
      .width('100%').height('100%')
    }
    .title('PopupAvoidTest')
    .onBackPressed(() => { this.pathStack.pop(); return true })
    .onReady((context: NavDestinationContext) => { this.pathStack = context.pathStack; })
  }
}
