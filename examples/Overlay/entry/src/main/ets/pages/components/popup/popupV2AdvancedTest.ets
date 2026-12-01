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

import { PopupV2, PopupV2InitInfo, PopupV2Button } from '@ohos.arkui.advanced.PopupV2';
import { ImageModifier, TextModifier } from '@ohos.arkui.modifier';

/**
 * PopupV2高级组件(@ohos.arkui.advanced.PopupV2): 应用层封装气泡组件, PopupV2InitInfo支持:
 * title/titleModifier(标题)、message/messageModifier(内容)、maxWidth(最大宽度)、icon/iconModifier(图标)、
 * showClose/onClose(关闭按钮)、buttons(按钮组)、direction(布局方向: Ltr/Rtl/Auto)。
 */
@Builder
export function PopupV2AdvancedBuilder(name: string, param: Object) {
  PopupV2AdvancedExample()
}

@ComponentV2
struct PopupV2AdvancedExample {
  pathStack: NavPathStack = new NavPathStack()
  @Local btnText: string = ''
  @Local closeText: string = ''
  @Local directionText: string = 'Auto'
  @Local currentDirection?: Direction = Direction.Auto

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 15 }) {
          Text('PopupV2高级组件全属性演示')
            .fontSize(18)
            .fontWeight(FontWeight.Bold)
            .width('100%')
            .textAlign(TextAlign.Center)

          Text(`1. 仅message(最小配置):`)
            .fontSize(14)
            .width('100%')
          PopupV2({
            message: 'PopupV2 with message only.',
          } as PopupV2InitInfo)

          Text(`2. title + message + maxWidth:`)
            .fontSize(14)
            .width('100%')
          PopupV2({
            title: 'PopupV2 Title',
            message: 'PopupV2 with title and message, maxWidth limits bubble width.',
            maxWidth: '80%',
          } as PopupV2InitInfo)

          Text(`3. icon + iconModifier + titleModifier + messageModifier:`)
            .fontSize(14)
            .width('100%')
          PopupV2({
            icon: $r('app.media.app_icon'),
            iconModifier: new ImageModifier()
              .width('50')
              .height('50')
              .fillColor(Color.Orange)
              .borderRadius('50'),
            title: 'PopupV2参数全设置',
            titleModifier: new TextModifier()
              .fontSize(20)
              .fontColor(Color.Red)
              .fontWeight(FontWeight.Bolder),
            message: 'PopupV2Message with icon and modifiers.',
            messageModifier: new TextModifier()
              .fontSize(16)
              .fontColor(Color.Blue)
              .fontWeight('400'),
          } as PopupV2InitInfo)

          Text(`4. showClose + onClose:`)
            .fontSize(14)
            .width('100%')
          PopupV2({
            title: 'showClose demo',
            message: 'Click close button on the right top.',
            showClose: true,
            onClose: () => {
              this.closeText = 'onClose triggered'
              console.info('PopupV2 close button click');
            },
          } as PopupV2InitInfo)
          Text(`onClose: ${this.closeText}`)
            .fontSize(12)
            .width('100%')

          Text(`5. buttons(主/辅按钮 + buttonTextModifier):`)
            .fontSize(14)
            .width('100%')
          PopupV2({
            title: 'buttons demo',
            message: 'PopupV2 with two buttons.',
            buttons: [{
              text: '确认',
              action: () => {
                this.btnText = '确认 clicked'
                console.info('PopupV2 confirm button click');
              },
              buttonTextModifier: new TextModifier().fontSize(18).fontColor(Color.Orange),
            }, {
              text: '取消',
              action: () => {
                this.btnText = '取消 clicked'
                console.info('PopupV2 cancel button click');
              },
              buttonTextModifier: new TextModifier().fontSize(18).fontColor(Color.Green),
            }] as [PopupV2Button | undefined, PopupV2Button | undefined],
          } as PopupV2InitInfo)
          Text(`button action: ${this.btnText}`)
            .fontSize(12)
            .width('100%')

          Text(`6. direction布局方向动态切换(当前: ${this.directionText}):`)
            .fontSize(14)
            .width('100%')
          Row({ space: 10 }) {
            Button('Auto')
              .backgroundColor(this.currentDirection == Direction.Auto ? Color.Red : Color.Blue)
              .onClick(() => {
                this.currentDirection = Direction.Auto
                this.directionText = 'Auto'
              })
            Button('Rtl')
              .backgroundColor(this.currentDirection == Direction.Rtl ? Color.Red : Color.Blue)
              .onClick(() => {
                this.currentDirection = Direction.Rtl
                this.directionText = 'Rtl'
              })
            Button('Ltr')
              .backgroundColor(this.currentDirection == Direction.Ltr ? Color.Red : Color.Blue)
              .onClick(() => {
                this.currentDirection = Direction.Ltr
                this.directionText = 'Ltr'
              })
          }
          PopupV2({
            title: 'direction demo',
            message: 'PopupV2 layout direction follows direction option, applicable to RTL scenes.',
            direction: this.currentDirection,
          } as PopupV2InitInfo)
        }
        .width('100%')
        .padding(15)
      }
      .width('100%')
      .height('100%')
    }
    .title('PopupV2AdvancedTest')
    .onBackPressed(() => {
      this.pathStack.pop()
      return true
    })
    .onReady((context: NavDestinationContext) => {
      this.pathStack = context.pathStack;
    })
  }
}
