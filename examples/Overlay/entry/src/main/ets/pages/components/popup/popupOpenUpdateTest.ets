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

import { ComponentContent } from '@ohos.arkui.node';
import { TargetInfo } from '@ohos.arkui.UIContext';

/**
 * openPopup/updatePopup/closePopup命令式接口专项(API 18+, PopupCommonOptions):
 * 1. openPopup: ComponentContent + TargetInfo(按id定位宿主) 打开气泡, 支持mask(true/false/{color}),
 *    focusable, showInSubWindow, onStateChange等。
 * 2. updatePopup: 动态更新气泡样式(popupColor/placement/autoCancel等), partialUpdate支持部分更新;
 *    onStateChange/showInSubWindow/focusable/transition/onWillDismiss不支持通过updatePopup更新。
 * 3. closePopup: 关闭指定content对应的气泡。
 */
class PopupContentParams {
  public text: string = 'This is a popup opened by openPopup API.'
}

@Builder
function popupContentBuilder(params: PopupContentParams) {
  Column({ space: 5 }) {
    Text(params.text)
      .fontSize(12)
      .padding(5)
  }
}

@Builder
export function PopupOpenUpdateBuilder(name: string, param: Object) {
  PopupOpenUpdateExample()
}

@Entry
@Component
struct PopupOpenUpdateExample {
  pathStack: NavPathStack = new NavPathStack()
  @State maskTypeIndex: number = 0
  @State popupStatus: string = 'not opened'
  @State updateInfo: string = 'no update'
  @State useSubWindow: boolean = false
  @State useFocusable: boolean = false
  content: ComponentContent<PopupContentParams> | null = null
  maskTypes: (boolean | PopupMaskType)[] = [true, false, { color: 0x33000000 } as PopupMaskType]

  getTargetInfo(): TargetInfo {
    return { id: 'openPopupTarget' } as TargetInfo
  }

  async openPopup(): Promise<void> {
    try {
      let uiContext = this.getUIContext()
      if (this.content === null) {
        this.content = new ComponentContent(uiContext, wrapBuilder(popupContentBuilder), new PopupContentParams())
      }
      await uiContext.getPromptAction().openPopup(this.content, this.getTargetInfo(), {
        placement: Placement.Bottom,
        popupColor: 0xFFFFE4B5,
        autoCancel: true,
        enableArrow: true,
        width: 240,
        radius: 20,
        mask: this.maskTypes[this.maskTypeIndex],
        focusable: this.useFocusable,
        showInSubWindow: this.useSubWindow,
        onStateChange: (event: PopupStateChangeParam) => {
          this.popupStatus = event.isVisible ? 'opened' : 'closed'
          console.info('PopupOpenUpdateTest state change, isVisible: ' + event.isVisible)
        }
      })
      this.popupStatus = 'opened'
    } catch (err) {
      console.error('PopupOpenUpdateTest openPopup failed: ' + JSON.stringify(err))
    }
  }

  async updatePopupColor(): Promise<void> {
    if (this.content === null) {
      this.updateInfo = 'open popup first'
      return
    }
    try {
      await this.getUIContext().getPromptAction().updatePopup(this.content, {
        placement: Placement.Bottom,
        popupColor: 0xFF87CEEB,
        width: 300,
        radius: 40,
        autoCancel: true
      })
      this.updateInfo = 'updated: popupColor/width/radius'
    } catch (err) {
      this.updateInfo = 'update failed: ' + JSON.stringify(err)
      console.error('PopupOpenUpdateTest updatePopup failed: ' + JSON.stringify(err))
    }
  }

  async updatePopupPlacement(): Promise<void> {
    if (this.content === null) {
      this.updateInfo = 'open popup first'
      return
    }
    try {
      await this.getUIContext().getPromptAction().updatePopup(this.content, {
        placement: Placement.Top,
        popupColor: 0xFFFFB6C1,
        autoCancel: true,
        enableArrow: false
      }, true)
      this.updateInfo = 'partial updated: placement Top, arrow off'
    } catch (err) {
      this.updateInfo = 'update failed: ' + JSON.stringify(err)
      console.error('PopupOpenUpdateTest updatePopup failed: ' + JSON.stringify(err))
    }
  }

  async closePopup(): Promise<void> {
    if (this.content === null) {
      return
    }
    try {
      await this.getUIContext().getPromptAction().closePopup(this.content)
      this.popupStatus = 'closed'
    } catch (err) {
      console.error('PopupOpenUpdateTest closePopup failed: ' + JSON.stringify(err))
    }
  }

  aboutToDisappear(): void {
    if (this.content !== null) {
      this.content.dispose()
      this.content = null
    }
  }

  build() {
    NavDestination() {
      Column({ space: 12 }) {
        Text('openPopup/updatePopup/closePopup命令式接口')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .textAlign(TextAlign.Center)

        Text('宿主组件(id: openPopupTarget), 气泡通过openPopup绑定到该组件:')
          .fontSize(14)
          .width('100%')
        Row({ space: 10 }) {
          Button('host')
            .id('openPopupTarget')
            .backgroundColor(Color.Orange)
          Button('打开popup')
            .onClick(() => { this.openPopup() })
          Button('关闭popup')
            .onClick(() => { this.closePopup() })
        }

        Text(`popup状态: ${this.popupStatus}, 更新状态: ${this.updateInfo}`)
          .fontSize(12)
          .width('100%')

        Text('mask变体(true/false/{color}动态切换):')
          .fontSize(14)
          .width('100%')
        Row({ space: 10 }) {
          Button(`切换mask: ${this.maskTypeIndex}`)
            .onClick(() => {
              this.maskTypeIndex++
              if (this.maskTypeIndex >= this.maskTypes.length) {
                this.maskTypeIndex = 0
              }
            })
          Button(`showInSubWindow: ${this.useSubWindow}`)
            .onClick(() => { this.useSubWindow = !this.useSubWindow })
          Button(`focusable: ${this.useFocusable}`)
            .onClick(() => { this.useFocusable = !this.useFocusable })
        }

        Text('updatePopup更新样式:')
          .fontSize(14)
          .width('100%')
        Row({ space: 10 }) {
          Button('更新popupColor/width/radius')
            .onClick(() => { this.updatePopupColor() })
          Button('部分更新placement(partialUpdate)')
            .onClick(() => { this.updatePopupPlacement() })
        }

        Text('异常场景(无效宿主id, 捕获错误码):')
          .fontSize(14)
          .width('100%')
        Row({ space: 10 }) {
          Button('openPopup无效target')
            .onClick(async () => {
              try {
                let uiContext = this.getUIContext()
                let badContent = new ComponentContent(uiContext, wrapBuilder(popupContentBuilder),
                  new PopupContentParams())
                await uiContext.getPromptAction().openPopup(badContent, { id: 'no_such_target' } as TargetInfo, {
                  placement: Placement.Bottom
                })
                this.updateInfo = 'unexpected success'
                badContent.dispose()
              } catch (err) {
                this.updateInfo = 'catch error: ' + JSON.stringify(err)
                console.error('PopupOpenUpdateTest invalid target error: ' + JSON.stringify(err))
              }
            })
          Button('未打开时updatePopup')
            .onClick(async () => {
              try {
                let uiContext = this.getUIContext()
                let idleContent = new ComponentContent(uiContext, wrapBuilder(popupContentBuilder),
                  new PopupContentParams())
                await uiContext.getPromptAction().updatePopup(idleContent, {
                  placement: Placement.Bottom,
                  autoCancel: true
                })
                this.updateInfo = 'unexpected success'
                idleContent.dispose()
              } catch (err) {
                this.updateInfo = 'catch error: ' + JSON.stringify(err)
                console.error('PopupOpenUpdateTest idle update error: ' + JSON.stringify(err))
              }
            })
        }
      }
      .width('100%').padding(15)
    }
    .title('PopupOpenUpdateTest')
    .onBackPressed(() => { this.pathStack.pop(); return true })
    .onReady((context: NavDestinationContext) => { this.pathStack = context.pathStack; })
  }
}
