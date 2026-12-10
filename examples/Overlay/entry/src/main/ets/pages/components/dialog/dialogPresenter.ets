/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

import dialog, {
  DialogBaseAlignment,
  DialogButtonOrientation,
  DialogResult,
  DialogBaseController,
  DialogState,
  HandednessFollowMode,
  DialogDismissal,
} from '@ohos.arkui.dialog';
import { ComponentContent, LengthMetrics } from '@ohos.arkui.node';
import { LevelMode, ImmersiveMode } from '@ohos.promptAction';

class CustomParams {
  text: string = ''
  controller: DialogBaseController = new DialogBaseController()

  constructor(text: string, controller: DialogBaseController) {
    this.text = text
    this.controller = controller
  }
}

@Builder
function customDialogBuilder(params: CustomParams) {
  Column({ space: 12 }) {
    Text(params.text)
      .fontSize(18)
      .fontWeight(FontWeight.Bold)
    Text('姝ゅ脊绐楅€氳繃 DialogPresenter.present(content, options) 鎵撳紑')
      .fontSize(12)
      .fontColor('#999999')
    Button('閫氳繃 DialogBaseController.close() 鍏抽棴')
      .width('100%')
      .onClick(() => {
        params.controller.close()
      })
  }
  .width('80%')
  .padding(24)
  .backgroundColor(Color.White)
  .borderRadius(16)
}

@Builder
export function DialogPresenterBuilder(name: string, param: Object) {
  DialogPresenterDemo()
}

@Entry
@Component
struct DialogPresenterDemo {
  pathStack: NavPathStack = new NavPathStack()
  @State logMessage: string = '鐐瑰嚮鎸夐挳娴嬭瘯 DialogPresenter 鍚勫弬鏁?
  private presenter = this.getUIContext().getDialogPresenter()
  private customContentNode: ComponentContent<CustomParams> | null = null
  private controller: DialogBaseController = new DialogBaseController()
  @State controllerState: string = ''
  @State lastDialogId: number = -1
  @State stateHistory: string = ''
  @State dialogCount: number = 0

  private addLog(msg: string) {
    let time = new Date().toLocaleTimeString()
    this.logMessage = `[${time}] ${msg}`
  }

  private presentWithOptions(label: string, options: dialog.DialogStyleOptions) {
    this.presenter.present(options).then((result: DialogResult) => {
      this.lastDialogId = result.dialogId
      this.dialogCount++
      this.addLog(`${label} 宸叉墦寮€, dialogId=${result.dialogId}`)
    }).catch((err: Error) => {
      this.addLog(`${label} 閿欒: ${err}`)
    })
  }

  private presentCustomWithOptions(label: string, options: dialog.DialogCustomOptions) {
    let uiContext = this.getUIContext()
    this.controller = new DialogBaseController()
    this.customContentNode = new ComponentContent<CustomParams>(
      uiContext,
      wrapBuilder(customDialogBuilder),
      new CustomParams(label, this.controller)
    )
    this.presenter.present(this.customContentNode, options).then((result: DialogResult) => {
      this.addLog(`${label} 宸叉墦寮€, dialogId=${result.dialogId}, state=${this.controller.getState()}`)
      this.controllerState = `state=${this.controller.getState()}`
    }).catch((err: Error) => {
      this.addLog(`${label} 閿欒: ${err}`)
    })
  }

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 12 }) {
          Text('DialogPresenter 鍏ㄥ弬鏁?Demo')
            .fontSize(22)
            .fontWeight(FontWeight.Bold)
            .width('100%')
            .margin({ top: 20 })

          Text('閫氳繃 UIContext.getDialogPresenter() 鑾峰彇 DialogPresenter 瀹炰緥锛岃皟鐢?present / update / dismiss 鏂规硶銆?)
            .fontSize(13)
            .fontColor('#666666')
            .width('100%')
            .lineHeight(20)

          Divider()

          Text('1. present 鈥?DialogStyleOptions 鍩虹鍐呭')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('title + subtitle + message')
            .width('100%')
            .onClick(() => this.presentWithOptions('title+subtitle+message', {
              title: '鏍囬',
              subtitle: '鍓爣棰?,
              message: { content: '杩欐槸娑堟伅鍐呭锛岄€氳繃 DialogMessage.content 璁剧疆' },
              alignment: DialogBaseAlignment.CENTER,
              buttons: [
                { value: '纭畾', action: () => this.addLog('鐐瑰嚮浜嗙‘瀹?) },
                { value: '鍙栨秷', action: () => this.addLog('鐐瑰嚮浜嗗彇娑?) },
              ],
            } as dialog.DialogStyleOptions))

          Button('message.wordBreak = BREAK_ALL')
            .width('100%')
            .onClick(() => this.presentWithOptions('wordBreak', {
              title: 'WordBreak 娴嬭瘯',
              message: { content: 'This is a long English message that demonstrates word break behavior in the dialog.', wordBreak: WordBreak.BREAK_ALL },
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('buttons: style=HIGHLIGHT / fontColor / backgroundColor / enabled / primary')
            .width('100%')
            .onClick(() => this.presentWithOptions('buttons鏍峰紡', {
              title: 'Button 鏍峰紡娴嬭瘯',
              message: { content: '鎸夐挳鏀寔 fontColor銆乥ackgroundColor銆乪nabled銆乸rimary銆乻tyle 灞炴€? },
              buttons: [
                { value: 'DEFAULT', style: DialogButtonStyle.DEFAULT, action: () => this.addLog('鐐瑰嚮 DEFAULT') },
                { value: 'HIGHLIGHT', style: DialogButtonStyle.HIGHLIGHT, action: () => this.addLog('鐐瑰嚮 HIGHLIGHT') },
                { value: '鑷畾涔夎壊', fontColor: Color.White, backgroundColor: 0xFF5722, action: () => this.addLog('鐐瑰嚮 鑷畾涔夎壊') },
                { value: '绂佺敤', enabled: false, action: () => this.addLog('鐐瑰嚮 绂佺敤') },
                { value: 'primary', primary: true, action: () => this.addLog('鐐瑰嚮 primary') },
              ],
            } as dialog.DialogStyleOptions))

          Button('buttonDirection: HORIZONTAL / VERTICAL / AUTO')
            .width('100%')
            .onClick(() => this.presentWithOptions('buttonDirection', {
              title: '鎸夐挳鎺掑垪鏂瑰悜',
              message: { content: 'buttonDirection = VERTICAL' },
              buttonDirection: DialogButtonOrientation.VERTICAL,
              buttons: [
                { value: '鎸夐挳涓€', action: () => {} },
                { value: '鎸夐挳浜?, action: () => {} },
                { value: '鎸夐挳涓?, action: () => {} },
              ],
            } as dialog.DialogStyleOptions))

          Button('sheets: 鍒楄〃閫夋嫨寮圭獥')
            .width('100%')
            .onClick(() => this.presentWithOptions('sheets', {
              title: '璇烽€夋嫨鎿嶄綔',
              sheets: [
                { title: '鍒嗕韩', action: () => this.addLog('閫夋嫨浜?鍒嗕韩') },
                { title: '澶嶅埗', action: () => this.addLog('閫夋嫨浜?澶嶅埗') },
                { title: '鍒犻櫎', action: () => this.addLog('閫夋嫨浜?鍒犻櫎') },
              ],
              alignment: DialogBaseAlignment.BOTTOM,
            } as dialog.DialogStyleOptions))

          Button('gridCount = 2')
            .width('100%')
            .onClick(() => this.presentWithOptions('gridCount', {
              title: 'gridCount=2 缃戞牸鎸夐挳',
              buttons: [
                { value: 'A', action: () => {} },
                { value: 'B', action: () => {} },
                { value: 'C', action: () => {} },
                { value: 'D', action: () => {} },
              ],
              gridCount: 2,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('2. present 鈥?DialogCustomOptions 鑷畾涔夊脊绐?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('present(content, DialogCustomOptions)')
            .width('100%')
            .onClick(() => this.presentCustomWithOptions('鑷畾涔夊脊绐?, {
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogCustomOptions))

          Button('customStyle = true')
            .width('100%')
            .onClick(() => this.presentCustomWithOptions('customStyle', {
              customStyle: true,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogCustomOptions))

          Divider()

          Text('3. DialogBaseOptions 鈥?灏哄涓庤儗鏅?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('width / height 鍥哄畾灏哄')
            .width('100%')
            .onClick(() => this.presentWithOptions('width/height', {
              title: '鍥哄畾灏哄',
              message: { content: 'width=280, height=200' },
              width: 280,
              height: 200,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('backgroundColor + backgroundBlurStyle=NONE')
            .width('100%')
            .onClick(() => this.presentWithOptions('backgroundColor', {
              title: '鑳屾櫙棰滆壊',
              message: { content: 'backgroundColor=#FFE0B2, blurStyle=NONE' },
              backgroundColor: 0xFFE0B2,
              backgroundBlurStyle: BlurStyle.NONE,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('backgroundBlurStyle = COMPONENT_THIN')
            .width('100%')
            .onClick(() => this.presentWithOptions('blurStyle', {
              title: '鑳屾櫙妯＄硦',
              message: { content: 'backgroundBlurStyle=COMPONENT_THIN' },
              backgroundBlurStyle: BlurStyle.COMPONENT_THIN,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('4. DialogBaseOptions 鈥?杈规涓庡渾瑙掍笌闃村奖')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('borderRadius / borderWidth / borderColor / borderStyle')
            .width('100%')
            .onClick(() => this.presentWithOptions('border', {
              title: '杈规娴嬭瘯',
              message: { content: 'borderWidth=2, borderColor=Red, borderStyle=Dashed, borderRadius=8' },
              borderWidth: 2,
              borderColor: Color.Red,
              borderStyle: BorderStyle.Dashed,
              borderRadius: 8,
              backgroundBlurStyle: BlurStyle.NONE,
              backgroundColor: Color.White,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('shadow = ShadowStyle.OUTER_DEFAULT_MD')
            .width('100%')
            .onClick(() => this.presentWithOptions('shadow', {
              title: '闃村奖娴嬭瘯',
              message: { content: 'shadow=OUTER_DEFAULT_MD' },
              shadow: ShadowStyle.OUTER_DEFAULT_MD,
              backgroundBlurStyle: BlurStyle.NONE,
              backgroundColor: Color.White,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('5. DialogBaseOptions 鈥?瀵归綈涓庡亸绉?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 6 }) {
            Button('TOP').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('alignment=TOP', {
                title: 'TOP', alignment: DialogBaseAlignment.TOP,
              } as dialog.DialogStyleOptions))
            Button('CENTER').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('alignment=CENTER', {
                title: 'CENTER', alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('BOTTOM').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('alignment=BOTTOM', {
                title: 'BOTTOM', alignment: DialogBaseAlignment.BOTTOM,
              } as dialog.DialogStyleOptions))
            Button('DEFAULT').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('alignment=DEFAULT', {
                title: 'DEFAULT', alignment: DialogBaseAlignment.DEFAULT,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Row({ space: 6 }) {
            Button('TOP_START').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('TOP_START', {
                title: 'TOP_START', alignment: DialogBaseAlignment.TOP_START,
              } as dialog.DialogStyleOptions))
            Button('TOP_END').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('TOP_END', {
                title: 'TOP_END', alignment: DialogBaseAlignment.TOP_END,
              } as dialog.DialogStyleOptions))
            Button('CENTER_START').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('CENTER_START', {
                title: 'CENTER_START', alignment: DialogBaseAlignment.CENTER_START,
              } as dialog.DialogStyleOptions))
            Button('CENTER_END').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('CENTER_END', {
                title: 'CENTER_END', alignment: DialogBaseAlignment.CENTER_END,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Row({ space: 6 }) {
            Button('BOTTOM_START').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('BOTTOM_START', {
                title: 'BOTTOM_START', alignment: DialogBaseAlignment.BOTTOM_START,
              } as dialog.DialogStyleOptions))
            Button('BOTTOM_END').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('BOTTOM_END', {
                title: 'BOTTOM_END', alignment: DialogBaseAlignment.BOTTOM_END,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Button('offset: { dx: 50, dy: -50 }')
            .width('100%')
            .onClick(() => this.presentWithOptions('offset', {
              title: '鍋忕Щ娴嬭瘯',
              message: { content: 'dx=50, dy=-50' },
              alignment: DialogBaseAlignment.CENTER,
              offset: { dx: 50, dy: -50 },
            } as dialog.DialogStyleOptions))

          Divider()

          Text('6. DialogBaseOptions 鈥?閬僵')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('maskColor = 鍗婇€忔槑绾?)
            .width('100%')
            .onClick(() => this.presentWithOptions('maskColor', {
              title: '閬僵棰滆壊',
              message: { content: 'maskColor=rgba(255,0,0,0.3)' },
              maskColor: 0x4DFF0000,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('maskRect: 涓婂崐灞忛伄缃?)
            .width('100%')
            .onClick(() => this.presentWithOptions('maskRect', {
              title: '閬僵鍖哄煙',
              message: { content: 'maskRect 浠呰鐩栦笂鍗婂睆锛屼笅鍗婂睆浜嬩欢鍙┛閫? },
              maskRect: { x: 0, y: 0, width: '100%', height: '50%' },
              alignment: DialogBaseAlignment.TOP,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('7. DialogBaseOptions 鈥?妯℃€佷笌瀛愮獥鍙?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('isModal=false (闈炴ā鎬?')
            .width('100%')
            .onClick(() => this.presentWithOptions('isModal=false', {
              title: '闈炴ā鎬佸脊绐?,
              message: { content: 'isModal=false, 鐐瑰嚮閬僵鍖哄煙涓嶅叧闂紝鑳屾櫙鍙氦浜? },
              isModal: false,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('autoCancel=false (绂佹瑙︽懜鍏抽棴)')
            .width('100%')
            .onClick(() => this.presentWithOptions('autoCancel=false', {
              title: '绂佹鑷姩鍏抽棴',
              message: { content: 'autoCancel=false, 瑙︽懜閬僵涓嶅叧闂? },
              autoCancel: false,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('showInSubWindow=true (瀛愮獥鍙ｆ樉绀?')
            .width('100%')
            .onClick(() => this.presentWithOptions('showInSubWindow', {
              title: '瀛愮獥鍙ｅ脊绐?,
              message: { content: 'showInSubWindow=true, displayModeInSubWindow=WINDOW_BASED' },
              showInSubWindow: true,
              isModal: false,
              displayModeInSubWindow: DialogDisplayMode.WINDOW_BASED,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('8. DialogBaseOptions 鈥?鐒︾偣涓庤繃娓″姩鐢?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('focusable=false (涓嶅彲鑾风劍)')
            .width('100%')
            .onClick(() => this.presentWithOptions('focusable=false', {
              title: '涓嶅彲鑾风劍',
              message: { content: 'focusable=false' },
              focusable: false,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('dialogTransition + maskTransition')
            .width('100%')
            .onClick(() => this.presentWithOptions('transition', {
              title: '杩囨浮鍔ㄧ敾',
              message: { content: 'dialogTransition: OPACITY.translate, maskTransition: OPACITY' },
              dialogTransition: TransitionEffect.OPACITY.animation({ duration: 500 }).combine(TransitionEffect.translate({ y: 50 })),
              maskTransition: TransitionEffect.OPACITY.animation({ duration: 500 }),
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('9. DialogBaseOptions 鈥?鐢熷懡鍛ㄦ湡鍥炶皟')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('onWillAppear / onDidAppear / onWillDisappear / onDidDisappear')
            .width('100%')
            .onClick(() => this.presentWithOptions('鐢熷懡鍛ㄦ湡鍥炶皟', {
              title: '鐢熷懡鍛ㄦ湡娴嬭瘯',
              message: { content: '瑙傚療鏃ュ織鍖哄煙鏌ョ湅鍥炶皟瑙﹀彂椤哄簭' },
              alignment: DialogBaseAlignment.CENTER,
              onWillAppear: () => this.addLog('onWillAppear'),
              onDidAppear: () => this.addLog('onDidAppear'),
              onWillDisappear: () => this.addLog('onWillDisappear'),
              onDidDisappear: () => this.addLog('onDidDisappear'),
            } as dialog.DialogStyleOptions))

          Button('onWillDismiss (鎷︽埅鍏抽棴)')
            .width('100%')
            .onClick(() => this.presentWithOptions('onWillDismiss', {
              title: '鎷︽埅鍏抽棴娴嬭瘯',
              message: { content: 'onWillDismiss 涓牴鎹?reason 鍒ゆ柇鏄惁鍏佽鍏抽棴銆傝Е鎽搁伄缃╂椂涓嶅叧闂紝鎸夎繑鍥為敭鏃跺叧闂€? },
              autoCancel: true,
              alignment: DialogBaseAlignment.CENTER,
              onWillDismiss: (dismissal: DialogDismissal) => {
                if (dismissal.reason === DismissReason.PRESS_BACK) {
                  this.addLog('onWillDismiss: PRESS_BACK, 鍏佽鍏抽棴')
                  dismissal.dismiss()
                } else {
                  this.addLog(`onWillDismiss: reason=${dismissal.reason}, 鎷︽埅鍏抽棴`)
                }
              },
            } as dialog.DialogStyleOptions))

          Divider()

          Text('10. DialogBaseOptions 鈥?閿洏閬胯')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('keyboardAvoidMode + keyboardAvoidDistance')
            .width('100%')
            .onClick(() => {
              let opts: dialog.DialogCustomOptions = {
                alignment: DialogBaseAlignment.BOTTOM,
                keyboardAvoidMode: KeyboardAvoidMode.DEFAULT,
                keyboardAvoidDistance: new LengthMetrics(20),
              }
              this.presentCustomWithOptions('閿洏閬胯', opts)
            })

          Divider()

          Text('11. DialogBaseOptions 鈥?鎮诞妯″紡')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('enableHoverMode=true / hoverModeArea=TOP_SCREEN')
            .width('100%')
            .onClick(() => this.presentWithOptions('hoverMode', {
              title: '鎮诞妯″紡',
              message: { content: 'enableHoverMode=true, hoverModeArea=TOP_SCREEN' },
              enableHoverMode: true,
              hoverModeArea: HoverModeAreaType.TOP_SCREEN,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('12. DialogBaseOptions 鈥?鏄剧ず灞傜骇')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('levelMode=OVERLAY (榛樿瑕嗙洊灞?')
            .width('100%')
            .onClick(() => this.presentWithOptions('levelMode=OVERLAY', {
              title: '灞傜骇妯″紡',
              message: { content: 'levelMode=OVERLAY' },
              levelMode: LevelMode.OVERLAY,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('immersiveMode=EXTENDED')
            .width('100%')
            .onClick(() => this.presentWithOptions('immersiveMode', {
              title: '娌夋蹈妯″紡',
              message: { content: 'immersiveMode=EXTENDED' },
              immersiveMode: ImmersiveMode.EXTEND,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('13. DialogBaseOptions 鈥?adaptToHandedness')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE').layoutWeight(1).fontSize(13)
              .onClick(() => this.presentWithOptions('adaptToHandedness=NONE', {
                title: '閫傛墜閫傞厤',
                message: { content: 'adaptToHandedness=NONE' },
                adaptToHandedness: HandednessFollowMode.NONE,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('FOLLOW_ANCHOR').layoutWeight(1).fontSize(13)
              .onClick(() => this.presentWithOptions('adaptToHandedness=FOLLOW_ANCHOR', {
                title: '閫傛墜閫傞厤',
                message: { content: 'adaptToHandedness=FOLLOW_ANCHOR' },
                adaptToHandedness: HandednessFollowMode.FOLLOW_ANCHOR,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('FOLLOW_GRIP_HAND').layoutWeight(1).fontSize(13)
              .onClick(() => this.presentWithOptions('adaptToHandedness=FOLLOW_GRIP_HAND', {
                title: '閫傛墜閫傞厤',
                message: { content: 'adaptToHandedness=FOLLOW_GRIP_HAND' },
                adaptToHandedness: HandednessFollowMode.FOLLOW_GRIP_HAND,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Divider()

          Text('14. DialogBaseController 鈥?close / getState')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text(this.controllerState)
            .fontSize(12)
            .fontColor('#666666')

          Button('鎵撳紑甯?controller 鐨勫脊绐?)
            .width('100%')
            .onClick(() => this.presentCustomWithOptions('controller娴嬭瘯', {
              controller: this.controller,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogCustomOptions))

          Divider()

          Text('15. update 鈥?鍔ㄦ€佹洿鏂板脊绐?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('鎵撳紑鑷畾涔夊脊绐?).layoutWeight(1).fontSize(13)
              .onClick(() => this.presentCustomWithOptions('update娴嬭瘯', {
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogCustomOptions))
            Button('update鈫払OTTOM').layoutWeight(1).fontSize(13)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.update(this.customContentNode, {
                    alignment: DialogBaseAlignment.BOTTOM,
                  } as dialog.DialogBaseOptions).then(() => {
                    this.addLog('update: alignment鈫払OTTOM')
                  }).catch((err: Error) => {
                    this.addLog(`update 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛鎵撳紑鑷畾涔夊脊绐?)
                }
              })
          }.width('100%')

          Divider()

          Text('16. dismiss 鈥?鍏抽棴寮圭獥')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('dismiss by ComponentContent').layoutWeight(1).fontSize(12)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.dismiss(this.customContentNode).then(() => {
                    this.addLog('dismiss by ComponentContent 鎴愬姛')
                  }).catch((err: Error) => {
                    this.addLog(`dismiss 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('娌℃湁鍙叧闂殑 ComponentContent 寮圭獥')
                }
              })
            Button('dismiss by dialogId (闇€鍏堟墦寮€鍥哄畾鏍峰紡)').layoutWeight(1).fontSize(12)
              .onClick(() => {
                this.addLog('璇峰厛閫氳繃 present 鎵撳紑涓€涓浐瀹氭牱寮忓脊绐楋紝鐒跺悗浣跨敤杩斿洖鐨?dialogId dismiss')
              })
          }.width('100%')

          Divider()

          Text('17. DialogBaseOptions 鈥?BlurStyle 鍏ㄦ灇涓?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 6 }) {
            Button('NONE').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('blurStyle=NONE', {
                title: 'BlurStyle.NONE',
                message: { content: 'backgroundBlurStyle=NONE, 閰嶅悎 backgroundColor' },
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('Thin').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('blurStyle=Thin', {
                title: 'BlurStyle.Thin',
                message: { content: 'backgroundBlurStyle=Thin' },
                backgroundBlurStyle: BlurStyle.Thin,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('Regular').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('blurStyle=Regular', {
                title: 'BlurStyle.Regular',
                message: { content: 'backgroundBlurStyle=Regular' },
                backgroundBlurStyle: BlurStyle.Regular,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('Thick').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('blurStyle=Thick', {
                title: 'BlurStyle.Thick',
                message: { content: 'backgroundBlurStyle=Thick' },
                backgroundBlurStyle: BlurStyle.Thick,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Row({ space: 6 }) {
            Button('BACKGROUND_THIN').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('blurStyle=BG_THIN', {
                title: 'BACKGROUND_THIN',
                message: { content: 'backgroundBlurStyle=BACKGROUND_THIN' },
                backgroundBlurStyle: BlurStyle.BACKGROUND_THIN,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('BACKGROUND_REGULAR').layoutWeight(1).fontSize(7)
              .onClick(() => this.presentWithOptions('blurStyle=BG_REGULAR', {
                title: 'BACKGROUND_REGULAR',
                message: { content: 'backgroundBlurStyle=BACKGROUND_REGULAR' },
                backgroundBlurStyle: BlurStyle.BACKGROUND_REGULAR,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('BACKGROUND_THICK').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('blurStyle=BG_THICK', {
                title: 'BACKGROUND_THICK',
                message: { content: 'backgroundBlurStyle=BACKGROUND_THICK' },
                backgroundBlurStyle: BlurStyle.BACKGROUND_THICK,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('BG_ULTRA_THICK').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('blurStyle=BG_UT', {
                title: 'BACKGROUND_ULTRA_THICK',
                message: { content: 'backgroundBlurStyle=BACKGROUND_ULTRA_THICK' },
                backgroundBlurStyle: BlurStyle.BACKGROUND_ULTRA_THICK,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Row({ space: 6 }) {
            Button('COMP_ULTRA_THIN').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('blurStyle=COMP_UT', {
                title: 'COMPONENT_ULTRA_THIN',
                message: { content: 'backgroundBlurStyle=COMPONENT_ULTRA_THIN' },
                backgroundBlurStyle: BlurStyle.COMPONENT_ULTRA_THIN,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('COMP_THIN').layoutWeight(1).fontSize(9)
              .onClick(() => this.presentWithOptions('blurStyle=COMP_T', {
                title: 'COMPONENT_THIN',
                message: { content: 'backgroundBlurStyle=COMPONENT_THIN' },
                backgroundBlurStyle: BlurStyle.COMPONENT_THIN,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('COMP_REGULAR').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('blurStyle=COMP_R', {
                title: 'COMPONENT_REGULAR',
                message: { content: 'backgroundBlurStyle=COMPONENT_REGULAR' },
                backgroundBlurStyle: BlurStyle.COMPONENT_REGULAR,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('COMP_THICK').layoutWeight(1).fontSize(9)
              .onClick(() => this.presentWithOptions('blurStyle=COMP_TK', {
                title: 'COMPONENT_THICK',
                message: { content: 'backgroundBlurStyle=COMPONENT_THICK' },
                backgroundBlurStyle: BlurStyle.COMPONENT_THICK,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Row({ space: 6 }) {
            Button('COMP_ULTRA_THICK').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('blurStyle=COMP_UTK', {
                title: 'COMPONENT_ULTRA_THICK',
                message: { content: 'backgroundBlurStyle=COMPONENT_ULTRA_THICK' },
                backgroundBlurStyle: BlurStyle.COMPONENT_ULTRA_THICK,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Divider()

          Text('18. DialogBaseOptions 鈥?ShadowStyle 鍏ㄦ灇涓?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 6 }) {
            Button('OUTER_DEFAULT_XS').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('shadow=OUTER_DEFAULT_XS', {
                title: 'ShadowStyle.OUTER_DEFAULT_XS',
                message: { content: 'shadow=OUTER_DEFAULT_XS' },
                shadow: ShadowStyle.OUTER_DEFAULT_XS,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('OUTER_DEFAULT_SM').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('shadow=OUTER_DEFAULT_SM', {
                title: 'ShadowStyle.OUTER_DEFAULT_SM',
                message: { content: 'shadow=OUTER_DEFAULT_SM' },
                shadow: ShadowStyle.OUTER_DEFAULT_SM,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('OUTER_DEFAULT_MD').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('shadow=OUTER_DEFAULT_MD', {
                title: 'ShadowStyle.OUTER_DEFAULT_MD',
                message: { content: 'shadow=OUTER_DEFAULT_MD' },
                shadow: ShadowStyle.OUTER_DEFAULT_MD,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('OUTER_DEFAULT_LG').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('shadow=OUTER_DEFAULT_LG', {
                title: 'ShadowStyle.OUTER_DEFAULT_LG',
                message: { content: 'shadow=OUTER_DEFAULT_LG' },
                shadow: ShadowStyle.OUTER_DEFAULT_LG,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Row({ space: 6 }) {
            Button('OUTER_HOVER').layoutWeight(1).fontSize(9)
              .onClick(() => this.presentWithOptions('shadow=OUTER_HOVER', {
                title: 'ShadowStyle.OUTER_HOVER',
                message: { content: 'shadow=OUTER_HOVER' },
                shadow: ShadowStyle.OUTER_FLOATING_MD,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('OUTER_FLOATING_SM').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('shadow=OUTER_FLOATING_SM', {
                title: 'ShadowStyle.OUTER_FLOATING_SM',
                message: { content: 'shadow=OUTER_FLOATING_SM' },
                shadow: ShadowStyle.OUTER_FLOATING_SM,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('OUTER_FLOATING_MD').layoutWeight(1).fontSize(8)
              .onClick(() => this.presentWithOptions('shadow=OUTER_FLOATING_MD', {
                title: 'ShadowStyle.OUTER_FLOATING_MD',
                message: { content: 'shadow=OUTER_FLOATING_MD' },
                shadow: ShadowStyle.OUTER_FLOATING_MD,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Divider()

          Text('19. DialogBaseOptions 鈥?BorderStyle 鍏ㄦ灇涓?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 6 }) {
            Button('Solid').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('borderStyle=Solid', {
                title: 'BorderStyle.Solid',
                message: { content: 'borderWidth=2, borderStyle=Solid' },
                borderWidth: 2,
                borderColor: Color.Blue,
                borderStyle: BorderStyle.Solid,
                borderRadius: 12,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('Dashed').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('borderStyle=Dashed', {
                title: 'BorderStyle.Dashed',
                message: { content: 'borderWidth=2, borderStyle=Dashed' },
                borderWidth: 2,
                borderColor: Color.Red,
                borderStyle: BorderStyle.Dashed,
                borderRadius: 12,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('Dotted').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('borderStyle=Dotted', {
                title: 'BorderStyle.Dotted',
                message: { content: 'borderWidth=2, borderStyle=Dotted' },
                borderWidth: 2,
                borderColor: Color.Green,
                borderStyle: BorderStyle.Dotted,
                borderRadius: 12,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Divider()

          Text('20. DialogStyleOptions 鈥?WordBreak 鍏ㄦ灇涓?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 6 }) {
            Button('BREAK_ALL').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('wordBreak=BREAK_ALL', {
                title: 'WordBreak.BREAK_ALL',
                message: {
                  content: 'ThisIsALongEnglishMessageThatDemonstratesWordBreakBreakAllBehaviorInTheDialogArea.',
                  wordBreak: WordBreak.BREAK_ALL,
                },
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('BREAK_WORD').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('wordBreak=BREAK_WORD', {
                title: 'WordBreak.BREAK_WORD',
                message: {
                  content: 'This is a long English message that demonstrates word break word behavior in the dialog area.',
                  wordBreak: WordBreak.BREAK_WORD,
                },
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('NORMAL').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('wordBreak=NORMAL', {
                title: 'WordBreak.NORMAL',
                message: {
                  content: 'This is a long English message that demonstrates normal word break behavior.',
                  wordBreak: WordBreak.NORMAL,
                },
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Divider()

          Text('21. DialogBaseOptions 鈥?cornerRadius 鐙珛鍥涜')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('borderRadius = 0 (鐩磋)')
            .width('100%')
            .onClick(() => this.presentWithOptions('borderRadius=0', {
              title: '鐩磋寮圭獥',
              message: { content: 'borderRadius=0' },
              borderRadius: 0,
              backgroundBlurStyle: BlurStyle.NONE,
              backgroundColor: Color.White,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('borderRadius = 24 (澶у渾瑙?')
            .width('100%')
            .onClick(() => this.presentWithOptions('borderRadius=24', {
              title: '澶у渾瑙掑脊绐?,
              message: { content: 'borderRadius=24' },
              borderRadius: 24,
              backgroundBlurStyle: BlurStyle.NONE,
              backgroundColor: Color.White,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('borderRadius = 50 (鑳跺泭)')
            .width('100%')
            .onClick(() => this.presentWithOptions('borderRadius=50', {
              title: '鑳跺泭鍦嗚',
              message: { content: 'borderRadius=50, 鎺ヨ繎鑳跺泭褰㈢姸' },
              borderRadius: 50,
              backgroundBlurStyle: BlurStyle.NONE,
              backgroundColor: Color.White,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('22. DialogBaseOptions 鈥?borderWidth 鐙珛鍥涜竟')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('borderWidth = 5 (缁熶竴)')
            .width('100%')
            .onClick(() => this.presentWithOptions('borderWidth=5', {
              title: '缁熶竴杈规瀹藉害',
              message: { content: 'borderWidth=5, borderColor=Blue' },
              borderWidth: 5,
              borderColor: Color.Blue,
              borderStyle: BorderStyle.Solid,
              borderRadius: 12,
              backgroundBlurStyle: BlurStyle.NONE,
              backgroundColor: Color.White,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('borderWidth = 10 (绮楄竟妗?')
            .width('100%')
            .onClick(() => this.presentWithOptions('borderWidth=10', {
              title: '绮楄竟妗?,
              message: { content: 'borderWidth=10, borderColor=Red' },
              borderWidth: 10,
              borderColor: Color.Red,
              borderStyle: BorderStyle.Solid,
              borderRadius: 12,
              backgroundBlurStyle: BlurStyle.NONE,
              backgroundColor: Color.White,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('borderWidth = 1 (缁嗚竟妗?')
            .width('100%')
            .onClick(() => this.presentWithOptions('borderWidth=1', {
              title: '缁嗚竟妗?,
              message: { content: 'borderWidth=1, borderColor=Gray' },
              borderWidth: 1,
              borderColor: Color.Gray,
              borderStyle: BorderStyle.Solid,
              borderRadius: 12,
              backgroundBlurStyle: BlurStyle.NONE,
              backgroundColor: Color.White,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('23. DialogBaseOptions 鈥?borderColor 棰滆壊鍙樹綋')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 6 }) {
            Button('Red').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('borderColor=Red', {
                title: '绾㈣壊杈规',
                message: { content: 'borderColor=Color.Red' },
                borderWidth: 3,
                borderColor: Color.Red,
                borderRadius: 12,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('Blue').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('borderColor=Blue', {
                title: '钃濊壊杈规',
                message: { content: 'borderColor=Color.Blue' },
                borderWidth: 3,
                borderColor: Color.Blue,
                borderRadius: 12,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('Green').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('borderColor=Green', {
                title: '缁胯壊杈规',
                message: { content: 'borderColor=Color.Green' },
                borderWidth: 3,
                borderColor: Color.Green,
                borderRadius: 12,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('#FF5722').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('borderColor=#FF5722', {
                title: '鑷畾涔夎壊杈规',
                message: { content: 'borderColor=0xFF5722' },
                borderWidth: 3,
                borderColor: 0xFF5722,
                borderRadius: 12,
                backgroundBlurStyle: BlurStyle.NONE,
                backgroundColor: Color.White,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Divider()

          Text('24. DialogStyleOptions 鈥?buttons 杩涢樁灞炴€?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('buttons + fontColor + backgroundColor 缁勫悎')
            .width('100%')
            .onClick(() => this.presentWithOptions('buttons杩涢樁', {
              title: '鎸夐挳杩涢樁鏍峰紡',
              message: { content: '姣忎釜鎸夐挳鐙珛璁剧疆 fontColor銆乥ackgroundColor銆乪nabled' },
              buttons: [
                { value: '缁胯壊鑳屾櫙', fontColor: Color.White, backgroundColor: 0x4CAF50, action: () => this.addLog('鐐瑰嚮 缁胯壊鑳屾櫙') },
                { value: '姗欒壊鑳屾櫙', fontColor: Color.White, backgroundColor: 0xFF9800, action: () => this.addLog('鐐瑰嚮 姗欒壊鑳屾櫙') },
                { value: '绱壊鑳屾櫙', fontColor: Color.White, backgroundColor: 0x9C27B0, action: () => this.addLog('鐐瑰嚮 绱壊鑳屾櫙') },
                { value: '鐏拌壊绂佺敤', fontColor: Color.Gray, backgroundColor: 0xE0E0E0, enabled: false, action: () => this.addLog('鐐瑰嚮 鐏拌壊绂佺敤') },
              ],
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('buttons + style 娣锋惌')
            .width('100%')
            .onClick(() => this.presentWithOptions('buttons娣锋惌', {
              title: 'Style 娣锋惌',
              message: { content: 'DEFAULT 涓?HIGHLIGHT 娣峰悎浣跨敤' },
              buttons: [
                { value: '鍙栨秷', style: DialogButtonStyle.DEFAULT, action: () => this.addLog('鐐瑰嚮 鍙栨秷') },
                { value: '纭畾', style: DialogButtonStyle.HIGHLIGHT, action: () => this.addLog('鐐瑰嚮 纭畾') },
              ],
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('buttons + primary 鏍囪')
            .width('100%')
            .onClick(() => this.presentWithOptions('buttons primary', {
              title: 'Primary 鎸夐挳',
              message: { content: 'primary=true 鏍囪涓绘搷浣滄寜閽? },
              buttons: [
                { value: '娆¤', action: () => this.addLog('鐐瑰嚮 娆¤') },
                { value: '涓绘搷浣?, primary: true, action: () => this.addLog('鐐瑰嚮 涓绘搷浣?) },
              ],
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('25. DialogStyleOptions 鈥?sheets 甯?icon')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('sheets + icon (鍒楄〃閫夋嫨)')
            .width('100%')
            .onClick(() => this.presentWithOptions('sheets icon', {
              title: '璇烽€夋嫨鍒嗕韩鏂瑰紡',
              sheets: [
                { title: '寰俊', action: () => this.addLog('閫夋嫨浜?寰俊') },
                { title: 'QQ', action: () => this.addLog('閫夋嫨浜?QQ') },
                { title: '寰崥', action: () => this.addLog('閫夋嫨浜?寰崥') },
                { title: '澶嶅埗閾炬帴', action: () => this.addLog('閫夋嫨浜?澶嶅埗閾炬帴') },
              ],
              alignment: DialogBaseAlignment.BOTTOM,
            } as dialog.DialogStyleOptions))

          Button('sheets + gridCount = 3')
            .width('100%')
            .onClick(() => this.presentWithOptions('sheets gridCount=3', {
              title: '缃戞牸閫夋嫨',
              sheets: [
                { title: 'A', action: () => this.addLog('閫夋嫨浜?A') },
                { title: 'B', action: () => this.addLog('閫夋嫨浜?B') },
                { title: 'C', action: () => this.addLog('閫夋嫨浜?C') },
                { title: 'D', action: () => this.addLog('閫夋嫨浜?D') },
                { title: 'E', action: () => this.addLog('閫夋嫨浜?E') },
                { title: 'F', action: () => this.addLog('閫夋嫨浜?F') },
              ],
              gridCount: 3,
              alignment: DialogBaseAlignment.BOTTOM,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('26. DialogStyleOptions 鈥?buttonDirection 鍏ㄦ灇涓?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 6 }) {
            Button('HORIZONTAL').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('direction=HORIZONTAL', {
                title: '姘村钩鎺掑垪',
                message: { content: 'buttonDirection=HORIZONTAL' },
                buttonDirection: DialogButtonOrientation.HORIZONTAL,
                buttons: [
                  { value: '鍙栨秷', action: () => {} },
                  { value: '纭畾', action: () => {} },
                ],
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('VERTICAL').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('direction=VERTICAL', {
                title: '鍨傜洿鎺掑垪',
                message: { content: 'buttonDirection=VERTICAL' },
                buttonDirection: DialogButtonOrientation.VERTICAL,
                buttons: [
                  { value: '閫夐」涓€', action: () => {} },
                  { value: '閫夐」浜?, action: () => {} },
                  { value: '閫夐」涓?, action: () => {} },
                ],
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('AUTO').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('direction=AUTO', {
                title: '鑷姩鎺掑垪',
                message: { content: 'buttonDirection=AUTO, 绯荤粺鑷姩鍒ゆ柇' },
                buttonDirection: DialogButtonOrientation.AUTO,
                buttons: [
                  { value: '鍙栨秷', action: () => {} },
                  { value: '纭畾', action: () => {} },
                ],
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Divider()

          Text('27. DialogBaseOptions 鈥?DialogDisplayMode 鍏ㄦ灇涓?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 6 }) {
            Button('WINDOW_BASED').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('displayMode=WINDOW_BASED', {
                title: 'WINDOW_BASED',
                message: { content: 'displayModeInSubWindow=WINDOW_BASED' },
                showInSubWindow: true,
                isModal: false,
                displayModeInSubWindow: DialogDisplayMode.WINDOW_BASED,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('EMBEDDED').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('displayMode=EMBEDDED', {
                title: 'EMBEDDED',
                message: { content: 'displayModeInSubWindow=EMBEDDED' },
                showInSubWindow: true,
                isModal: false,
                displayModeInSubWindow: DialogDisplayMode.SCREEN_BASED,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Divider()

          Text('28. DialogResult 鈥?dialogId 杩斿洖鍊?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text(`lastDialogId = ${this.lastDialogId}, dialogCount = ${this.dialogCount}`)
            .fontSize(12)
            .fontColor('#666666')

          Button('present 骞惰褰?dialogId')
            .width('100%')
            .onClick(() => this.presentWithOptions('dialogId璁板綍', {
              title: 'DialogId 娴嬭瘯',
              message: { content: 'present 杩斿洖鐨?DialogResult 鍖呭惈 dialogId, 鍙敤浜庡悗缁?dismiss' },
              buttons: [
                { value: '鍏抽棴', action: () => {} },
              ],
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('29. DialogBaseController 鈥?鐘舵€佹祦杞?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text(this.stateHistory)
            .fontSize(12)
            .fontColor('#666666')

          Button('鎵撳紑骞惰瀵?Controller 鐘舵€?)
            .width('100%')
            .onClick(() => {
              this.controller = new DialogBaseController()
              this.presentCustomWithOptions('鐘舵€佹祦杞?, {
                controller: this.controller,
                alignment: DialogBaseAlignment.CENTER,
                onWillAppear: () => {
                  this.stateHistory = `onWillAppear: state=${this.controller.getState()}`
                  this.addLog(this.stateHistory)
                },
                onDidAppear: () => {
                  this.stateHistory = `onDidAppear: state=${this.controller.getState()}`
                  this.addLog(this.stateHistory)
                },
                onWillDisappear: () => {
                  this.stateHistory = `onWillDisappear: state=${this.controller.getState()}`
                  this.addLog(this.stateHistory)
                },
                onDidDisappear: () => {
                  this.stateHistory = `onDidDisappear: state=${this.controller.getState()}`
                  this.addLog(this.stateHistory)
                },
              } as dialog.DialogCustomOptions)
            })

          Divider()

          Text('30. update 鈥?鏇存柊灏哄涓庤儗鏅?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('鎵撳紑鑷畾涔夊脊绐?).layoutWeight(1).fontSize(12)
              .onClick(() => this.presentCustomWithOptions('update灏哄', {
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogCustomOptions))
            Button('update 灏哄').layoutWeight(1).fontSize(12)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.update(this.customContentNode, {
                    width: 320,
                    height: 240,
                  } as dialog.DialogBaseOptions).then(() => {
                    this.addLog('update: width=320, height=240')
                  }).catch((err: Error) => {
                    this.addLog(`update 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛鎵撳紑鑷畾涔夊脊绐?)
                }
              })
            Button('update 鑳屾櫙').layoutWeight(1).fontSize(12)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.update(this.customContentNode, {
                    backgroundColor: 0xFFE0B2,
                    backgroundBlurStyle: BlurStyle.NONE,
                  } as dialog.DialogBaseOptions).then(() => {
                    this.addLog('update: backgroundColor=0xFFE0B2')
                  }).catch((err: Error) => {
                    this.addLog(`update 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛鎵撳紑鑷畾涔夊脊绐?)
                }
              })
          }.width('100%')

          Divider()

          Text('31. update 鈥?鏇存柊杈规涓庡渾瑙?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('鎵撳紑').layoutWeight(1).fontSize(13)
              .onClick(() => this.presentCustomWithOptions('update杈规', {
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogCustomOptions))
            Button('update 杈规').layoutWeight(1).fontSize(12)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.update(this.customContentNode, {
                    borderWidth: 3,
                    borderColor: Color.Red,
                    borderStyle: BorderStyle.Solid,
                    borderRadius: 20,
                  } as dialog.DialogBaseOptions).then(() => {
                    this.addLog('update: borderWidth=3, borderColor=Red, borderRadius=20')
                  }).catch((err: Error) => {
                    this.addLog(`update 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛鎵撳紑鑷畾涔夊脊绐?)
                }
              })
            Button('update 闃村奖').layoutWeight(1).fontSize(12)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.update(this.customContentNode, {
                    shadow: ShadowStyle.OUTER_DEFAULT_LG,
                  } as dialog.DialogBaseOptions).then(() => {
                    this.addLog('update: shadow=OUTER_DEFAULT_LG')
                  }).catch((err: Error) => {
                    this.addLog(`update 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛鎵撳紑鑷畾涔夊脊绐?)
                }
              })
          }.width('100%')

          Divider()

          Text('32. update 鈥?鏇存柊瀵归綈涓庡亸绉?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('鎵撳紑').layoutWeight(1).fontSize(13)
              .onClick(() => this.presentCustomWithOptions('update瀵归綈', {
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogCustomOptions))
            Button('update鈫扵OP').layoutWeight(1).fontSize(12)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.update(this.customContentNode, {
                    alignment: DialogBaseAlignment.TOP,
                  } as dialog.DialogBaseOptions).then(() => {
                    this.addLog('update: alignment鈫扵OP')
                  }).catch((err: Error) => {
                    this.addLog(`update 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛鎵撳紑鑷畾涔夊脊绐?)
                }
              })
            Button('update offset').layoutWeight(1).fontSize(12)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.update(this.customContentNode, {
                    alignment: DialogBaseAlignment.CENTER,
                    offset: { dx: 60, dy: 60 },
                  } as dialog.DialogBaseOptions).then(() => {
                    this.addLog('update: offset dx=60, dy=60')
                  }).catch((err: Error) => {
                    this.addLog(`update 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛鎵撳紑鑷畾涔夊脊绐?)
                }
              })
          }.width('100%')

          Divider()

          Text('33. update 鈥?鏇存柊閬僵涓庢ā鎬?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('鎵撳紑').layoutWeight(1).fontSize(13)
              .onClick(() => this.presentCustomWithOptions('update閬僵', {
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogCustomOptions))
            Button('update maskColor').layoutWeight(1).fontSize(11)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.update(this.customContentNode, {
                    maskColor: 0x4D0000FF,
                  } as dialog.DialogBaseOptions).then(() => {
                    this.addLog('update: maskColor=鍗婇€忔槑钃?)
                  }).catch((err: Error) => {
                    this.addLog(`update 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛鎵撳紑鑷畾涔夊脊绐?)
                }
              })
            Button('update maskRect').layoutWeight(1).fontSize(11)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.update(this.customContentNode, {
                    maskRect: { x: 0, y: 0, width: '100%', height: '50%' },
                  } as dialog.DialogBaseOptions).then(() => {
                    this.addLog('update: maskRect=涓婂崐灞?)
                  }).catch((err: Error) => {
                    this.addLog(`update 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛鎵撳紑鑷畾涔夊脊绐?)
                }
              })
          }.width('100%')

          Divider()

          Text('34. dismiss 鈥?dismiss by dialogId')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('present 璁板綍Id').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('dismissById', {
                title: 'dismiss by dialogId',
                message: { content: `鍏?present, 鍐嶇敤 dialogId=${this.lastDialogId} dismiss` },
                autoCancel: false,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('dismiss by dialogId').layoutWeight(1).fontSize(11)
              .onClick(() => {
                if (this.lastDialogId >= 0) {
                  this.presenter.dismiss(this.lastDialogId).then(() => {
                    this.addLog(`dismiss dialogId=${this.lastDialogId} 鎴愬姛`)
                  }).catch((err: Error) => {
                    this.addLog(`dismiss 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛 present 涓€涓脊绐楄幏鍙?dialogId')
                }
              })
          }.width('100%')

          Divider()

          Text('35. 缁勫悎鍦烘櫙 鈥?闈炴ā鎬?+ 瀛愮獥鍙?+ 鍋忕Щ')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('isModal=false + showInSubWindow + offset')
            .width('100%')
            .onClick(() => this.presentWithOptions('缁勫悎:闈炴ā鎬?瀛愮獥鍙?, {
              title: '缁勫悎鍦烘櫙',
              message: { content: 'isModal=false, showInSubWindow=true, offset={dx:80,dy:80}' },
              isModal: false,
              showInSubWindow: true,
              displayModeInSubWindow: DialogDisplayMode.WINDOW_BASED,
              offset: { dx: 80, dy: 80 },
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('36. 缁勫悎鍦烘櫙 鈥?澶氬脊绐楀彔鍔?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('杩炵画 present 涓や釜寮圭獥')
            .width('100%')
            .onClick(() => {
              this.presentWithOptions('寮圭獥涓€', {
                title: '绗竴涓脊绐?,
                message: { content: '杩欐槸绗竴涓墦寮€鐨勫脊绐? },
                alignment: DialogBaseAlignment.TOP,
                autoCancel: false,
              } as dialog.DialogStyleOptions)
              setTimeout(() => {
                this.presentWithOptions('寮圭獥浜?, {
                  title: '绗簩涓脊绐?,
                  message: { content: '杩欐槸寤惰繜 500ms 鍚庢墦寮€鐨勭浜屼釜寮圭獥' },
                  alignment: DialogBaseAlignment.BOTTOM,
                  autoCancel: false,
                } as dialog.DialogStyleOptions)
              }, 500)
            })

          Divider()

          Text('37. 缁勫悎鍦烘櫙 鈥?鐢熷懡鍛ㄦ湡 + 鐘舵€佺洃鎺?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('鍏ㄧ敓鍛藉懆鏈熷洖璋?+ Controller 鐘舵€?)
            .width('100%')
            .onClick(() => {
              this.controller = new DialogBaseController()
              this.presentCustomWithOptions('鐢熷懡鍛ㄦ湡+鐘舵€?, {
                controller: this.controller,
                alignment: DialogBaseAlignment.CENTER,
                onWillAppear: () => {
                  let s = this.controller.getState()
                  this.addLog(`[鐢熷懡鍛ㄦ湡] onWillAppear, state=${s}`)
                },
                onDidAppear: () => {
                  let s = this.controller.getState()
                  this.addLog(`[鐢熷懡鍛ㄦ湡] onDidAppear, state=${s}`)
                  this.controllerState = `state=${s}`
                },
                onWillDisappear: () => {
                  let s = this.controller.getState()
                  this.addLog(`[鐢熷懡鍛ㄦ湡] onWillDisappear, state=${s}`)
                },
                onDidDisappear: () => {
                  let s = this.controller.getState()
                  this.addLog(`[鐢熷懡鍛ㄦ湡] onDidDisappear, state=${s}`)
                },
              } as dialog.DialogCustomOptions)
            })

          Divider()

          Text('38. 缁勫悎鍦烘櫙 鈥?杩囨浮鍔ㄧ敾缁勫悎')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('dialogTransition: scale + opacity')
            .width('100%')
            .onClick(() => this.presentWithOptions('transition scale', {
              title: '缂╂斁娓愬叆',
              message: { content: 'dialogTransition: OPACITY + scale({x:0.5,y:0.5})' },
              dialogTransition: TransitionEffect.OPACITY.animation({ duration: 400 })
                .combine(TransitionEffect.scale({ x: 0.5, y: 0.5 }).animation({ duration: 400 })),
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('dialogTransition: translate + rotate')
            .width('100%')
            .onClick(() => this.presentWithOptions('transition rotate', {
              title: '鏃嬭浆婊戝叆',
              message: { content: 'dialogTransition: translate({y:-100}) + rotate({angle:180})' },
              dialogTransition: TransitionEffect.translate({ y: -100 }).animation({ duration: 500 })
                .combine(TransitionEffect.rotate({ z: 1, angle: 180 }).animation({ duration: 500 })),
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Button('dialogTransition + maskTransition 缁勫悎')
            .width('100%')
            .onClick(() => this.presentWithOptions('transition缁勫悎', {
              title: '鍔ㄧ敾缁勫悎',
              message: { content: 'dialog: scale+opacity, mask: translate' },
              dialogTransition: TransitionEffect.OPACITY.animation({ duration: 300 })
                .combine(TransitionEffect.scale({ x: 0.8, y: 0.8 }).animation({ duration: 300 })),
              maskTransition: TransitionEffect.translate({ y: -50 }).animation({ duration: 300 }),
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('39. 缁勫悎鍦烘櫙 鈥?杈规 + 鍦嗚 + 闃村奖 + 鑳屾櫙')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('瀹屾暣瑙嗚鏍峰紡缁勫悎')
            .width('100%')
            .onClick(() => this.presentWithOptions('瑙嗚缁勫悎', {
              title: '瑙嗚鏍峰紡缁勫悎',
              message: { content: 'borderWidth=2, borderColor=Blue, borderStyle=Dashed, borderRadius=16, shadow=OUTER_DEFAULT_MD, backgroundColor=White, blurStyle=NONE' },
              borderWidth: 2,
              borderColor: Color.Blue,
              borderStyle: BorderStyle.Dashed,
              borderRadius: 16,
              shadow: ShadowStyle.OUTER_DEFAULT_MD,
              backgroundColor: Color.White,
              backgroundBlurStyle: BlurStyle.NONE,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('40. 缁勫悎鍦烘櫙 鈥?灏哄 + 瀵归綈 + 鍋忕Щ + 閬僵')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('瀹氫綅缁勫悎')
            .width('100%')
            .onClick(() => this.presentWithOptions('瀹氫綅缁勫悎', {
              title: '瀹氫綅缁勫悎',
              message: { content: 'width=300, height=200, alignment=BOTTOM, offset={dx:0,dy:-50}, maskColor=鍗婇€忔槑榛? },
              width: 300,
              height: 200,
              alignment: DialogBaseAlignment.BOTTOM,
              offset: { dx: 0, dy: -50 },
              maskColor: 0x4D000000,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('41. 缁勫悎鍦烘櫙 鈥?妯℃€?+ 鑷姩鍏抽棴 + 鐒︾偣')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('妯℃€?鑷姩鍏抽棴').layoutWeight(1).fontSize(11)
              .onClick(() => this.presentWithOptions('妯℃€?autoCancel', {
                title: '妯℃€佸脊绐?,
                message: { content: 'isModal=true, autoCancel=true, focusable=true' },
                isModal: true,
                autoCancel: true,
                focusable: true,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
            Button('闈炴ā鎬?涓嶅彲鑾风劍').layoutWeight(1).fontSize(10)
              .onClick(() => this.presentWithOptions('闈炴ā鎬?focusable=false', {
                title: '闈炴ā鎬佸脊绐?,
                message: { content: 'isModal=false, focusable=false, 瑙︽懜閬僵涓嶅叧闂? },
                isModal: false,
                autoCancel: false,
                focusable: false,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogStyleOptions))
          }.width('100%')

          Divider()

          Text('42. 缁勫悎鍦烘櫙 鈥?鎮诞 + 灞傜骇 + 娌夋蹈')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('enableHoverMode + levelMode + immersiveMode')
            .width('100%')
            .onClick(() => this.presentWithOptions('鎮诞+灞傜骇+娌夋蹈', {
              title: '缁勫悎妯″紡',
              message: { content: 'enableHoverMode=true, hoverModeArea=TOP_SCREEN, levelMode=OVERLAY, immersiveMode=EXTEND' },
              enableHoverMode: true,
              hoverModeArea: HoverModeAreaType.TOP_SCREEN,
              levelMode: LevelMode.OVERLAY,
              immersiveMode: ImmersiveMode.EXTEND,
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('43. 缁勫悎鍦烘櫙 鈥?鎷︽埅鍏抽棴 + 鐢熷懡鍛ㄦ湡')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('onWillDismiss + onWillDisappear')
            .width('100%')
            .onClick(() => this.presentWithOptions('鎷︽埅+鐢熷懡鍛ㄦ湡', {
              title: '鎷︽埅鍏抽棴+鐢熷懡鍛ㄦ湡',
              message: { content: 'onWillDismiss 鎷︽埅 TOUCH_OUTSIDE, 鍏佽 PRESS_BACK; 鍚屾椂鐩戝惉 onWillDisappear' },
              autoCancel: true,
              alignment: DialogBaseAlignment.CENTER,
              onWillDismiss: (dismissal: DialogDismissal) => {
                if (dismissal.reason === DismissReason.PRESS_BACK) {
                  this.addLog('onWillDismiss: PRESS_BACK 鈫?鍏佽鍏抽棴')
                  dismissal.dismiss()
                } else if (dismissal.reason === DismissReason.TOUCH_OUTSIDE) {
                  this.addLog('onWillDismiss: TOUCH_OUTSIDE 鈫?鎷︽埅')
                } else {
                  this.addLog(`onWillDismiss: reason=${dismissal.reason}`)
                  dismissal.dismiss()
                }
              },
              onWillDisappear: () => this.addLog('onWillDisappear 瑙﹀彂'),
              onDidDisappear: () => this.addLog('onDidDisappear 瑙﹀彂'),
            } as dialog.DialogStyleOptions))

          Divider()

          Text('44. 缁勫悎鍦烘櫙 鈥?鎸夐挳 + 鎺掑垪 + 鏍峰紡')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('澶氭寜閽?+ VERTICAL + HIGHLIGHT')
            .width('100%')
            .onClick(() => this.presentWithOptions('澶氭寜閽粍鍚?, {
              title: '澶氭寜閽瀭鐩存帓鍒?,
              message: { content: 'buttonDirection=VERTICAL, 娣峰悎 DEFAULT 鍜?HIGHLIGHT' },
              buttonDirection: DialogButtonOrientation.VERTICAL,
              buttons: [
                { value: '閫夐」 A', style: DialogButtonStyle.DEFAULT, action: () => this.addLog('鐐瑰嚮 A') },
                { value: '閫夐」 B', style: DialogButtonStyle.DEFAULT, action: () => this.addLog('鐐瑰嚮 B') },
                { value: '閫夐」 C', style: DialogButtonStyle.DEFAULT, action: () => this.addLog('鐐瑰嚮 C') },
                { value: '纭畾', style: DialogButtonStyle.HIGHLIGHT, action: () => this.addLog('鐐瑰嚮 纭畾') },
              ],
              alignment: DialogBaseAlignment.CENTER,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('45. 缁勫悎鍦烘櫙 鈥?閬僵鍖哄煙 + 瀵归綈 + 鍋忕Щ')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('maskRect + alignment + offset')
            .width('100%')
            .onClick(() => this.presentWithOptions('閬僵+瀵归綈+鍋忕Щ', {
              title: '閬僵鍖哄煙缁勫悎',
              message: { content: 'maskRect=涓嬪崐灞? alignment=BOTTOM, offset={dx:0,dy:-30}' },
              maskRect: { x: 0, y: '50%', width: '100%', height: '50%' },
              alignment: DialogBaseAlignment.BOTTOM,
              offset: { dx: 0, dy: -30 },
              autoCancel: true,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('46. 缁勫悎鍦烘櫙 鈥?閫傛墜 + 鎮诞 + 瀵归綈')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('adaptToHandedness + enableHoverMode + TOP_START')
            .width('100%')
            .onClick(() => this.presentWithOptions('閫傛墜+鎮诞', {
              title: '閫傛墜+鎮诞缁勫悎',
              message: { content: 'adaptToHandedness=FOLLOW_ANCHOR, enableHoverMode=true, hoverModeArea=TOP_SCREEN, alignment=TOP_START' },
              adaptToHandedness: HandednessFollowMode.FOLLOW_ANCHOR,
              enableHoverMode: true,
              hoverModeArea: HoverModeAreaType.TOP_SCREEN,
              alignment: DialogBaseAlignment.TOP_START,
            } as dialog.DialogStyleOptions))

          Divider()

          Text('47. 缁勫悎鍦烘櫙 鈥?閿洏閬胯 + 搴曢儴瀵归綈')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('keyboardAvoidMode + BOTTOM + 鑷畾涔夊唴瀹?)
            .width('100%')
            .onClick(() => {
              let opts: dialog.DialogCustomOptions = {
                alignment: DialogBaseAlignment.BOTTOM,
                keyboardAvoidMode: KeyboardAvoidMode.DEFAULT,
                keyboardAvoidDistance: new LengthMetrics(30),
              }
              this.presentCustomWithOptions('閿洏閬胯+搴曢儴', opts)
            })

          Divider()

          Text('48. 缁勫悎鍦烘櫙 鈥?update 鍏ㄥ睘鎬?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('鎵撳紑').layoutWeight(1).fontSize(13)
              .onClick(() => this.presentCustomWithOptions('update鍏ㄥ睘鎬?, {
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogCustomOptions))
            Button('update 鍏ㄥ睘鎬?).layoutWeight(1).fontSize(12)
              .onClick(() => {
                if (this.customContentNode != null) {
                  this.presenter.update(this.customContentNode, {
                    width: 300,
                    height: 220,
                    backgroundColor: 0xFFE0B2,
                    backgroundBlurStyle: BlurStyle.NONE,
                    borderWidth: 2,
                    borderColor: Color.Red,
                    borderStyle: BorderStyle.Solid,
                    borderRadius: 16,
                    shadow: ShadowStyle.OUTER_DEFAULT_MD,
                    alignment: DialogBaseAlignment.BOTTOM,
                    offset: { dx: 0, dy: -40 },
                    maskColor: 0x4D0000FF,
                  } as dialog.DialogBaseOptions).then(() => {
                    this.addLog('update: 鍏ㄥ睘鎬ф洿鏂板畬鎴?)
                  }).catch((err: Error) => {
                    this.addLog(`update 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('璇峰厛鎵撳紑鑷畾涔夊脊绐?)
                }
              })
          }.width('100%')

          Divider()

          Text('49. 缁勫悎鍦烘櫙 鈥?澶氬脊绐楃鐞?)
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('鎵撳紑寮圭獥 A').layoutWeight(1).fontSize(12)
              .onClick(() => this.presentWithOptions('寮圭獥A', {
                title: '寮圭獥 A',
                message: { content: '寮圭獥 A 宸叉墦寮€, 鍙户缁墦寮€寮圭獥 B' },
                autoCancel: false,
                alignment: DialogBaseAlignment.TOP,
              } as dialog.DialogStyleOptions))
            Button('鎵撳紑寮圭獥 B').layoutWeight(1).fontSize(12)
              .onClick(() => this.presentWithOptions('寮圭獥B', {
                title: '寮圭獥 B',
                message: { content: '寮圭獥 B 宸叉墦寮€, 涓庡脊绐?A 鍙犲姞鏄剧ず' },
                autoCancel: false,
                alignment: DialogBaseAlignment.BOTTOM,
              } as dialog.DialogStyleOptions))
            Button('dismiss by Id').layoutWeight(1).fontSize(11)
              .onClick(() => {
                if (this.lastDialogId >= 0) {
                  this.presenter.dismiss(this.lastDialogId).then(() => {
                    this.addLog(`dismiss dialogId=${this.lastDialogId} 鎴愬姛`)
                    this.dialogCount--
                  }).catch((err: Error) => {
                    this.addLog(`dismiss 閿欒: ${err}`)
                  })
                } else {
                  this.addLog('娌℃湁鍙?dismiss 鐨?dialogId')
                }
              })
          }.width('100%')

          Divider()

          Text('51. DialogBaseController 鈥?close 鍏抽棴')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('鎵撳紑甯?controller').layoutWeight(1).fontSize(12)
              .onClick(() => this.presentCustomWithOptions('close娴嬭瘯', {
                controller: this.controller,
                alignment: DialogBaseAlignment.CENTER,
              } as dialog.DialogCustomOptions))
            Button('controller.close()').layoutWeight(1).fontSize(12)
              .onClick(() => {
                this.controller.close()
                this.addLog('controller.close() 宸茶皟鐢?)
              })
          }.width('100%')

          Divider()

          Text('鎿嶄綔鏃ュ織')
            .fontSize(14)
            .fontColor(Color.Gray)

          Text(this.logMessage)
            .fontSize(12)
            .padding(10)
            .width('100%')
            .backgroundColor('#F5F5F5')
            .borderRadius(8)

          Blank()
        }
        .width('100%')
        .padding({ left: 16, right: 16 })
      }
      .width('100%')
      .height('100%')
    }
    .title('DialogPresenter')
    .onBackPressed(() => {
      this.pathStack.pop()
      return true
    })
    .onReady((context: NavDestinationContext) => {
      this.pathStack = context.pathStack;
    })
  }
}
