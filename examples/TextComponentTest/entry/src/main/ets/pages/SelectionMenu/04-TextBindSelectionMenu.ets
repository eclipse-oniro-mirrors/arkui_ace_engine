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

// 来源：applications_app_samples/code/DocsSample/ArkUISample/TextComponent/
//       entry/src/main/ets/pages/text/BindSelectionMenu.ets（适配版）
// Text 组件通过 bindSelectionMenu 绑定自定义文本选择菜单：
// 1. 右键文本触发（TextResponseType.RIGHT_CLICK），弹出 @Builder 定义的自定义菜单
// 2. onAppear/onDisappear 监听菜单弹出与关闭
// 3. 点击菜单项 CustomMenu One 时通过 TextController.closeSelectionMenu 主动关闭菜单
@Entry
@Component
struct TextBindSelectionMenu {
  controller: TextController = new TextController();

  build() {
    Scroll() {
      Column() {
        Text('1. Text 绑定自定义选择菜单')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('选中文本或鼠标右键点击文本，弹出右键自定义菜单；点击 CustomMenu One 会通过 closeSelectionMenu 关闭菜单。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Text('这是一段文本，用来展示选中菜单', { controller: this.controller })
          .fontSize(30)
          .copyOption(CopyOptions.InApp)
          .bindSelectionMenu(TextSpanType.TEXT, this.RightClickTextCustomMenu, TextResponseType.RIGHT_CLICK, {
            onAppear: () => {
              console.info('自定义选择菜单弹出时触发该回调');
            },
            onDisappear: () => {
              console.info('自定义选择菜单关闭时触发该回调');
            }
          })
      }
      .width('100%')
      .padding({ left: 16, right: 16, bottom: 32 })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F1F3F5')
    .align(Alignment.Top)
  }

  // 定义菜单项
  @Builder
  RightClickTextCustomMenu() {
    Column() {
      Menu() {
        MenuItemGroup() {
          MenuItem({ startIcon: $r('app.media.startIcon'), content: 'CustomMenu One', labelInfo: '' })
            .onClick(() => {
              // 使用closeSelectionMenu接口关闭菜单
              this.controller.closeSelectionMenu();
            })
          MenuItem({ startIcon: $r('app.media.startIcon'), content: 'CustomMenu Two', labelInfo: '' })
          MenuItem({ startIcon: $r('app.media.startIcon'), content: 'CustomMenu Three', labelInfo: '' })
        }
      }.backgroundColor('#F0F0F0')
    }
  }
}
