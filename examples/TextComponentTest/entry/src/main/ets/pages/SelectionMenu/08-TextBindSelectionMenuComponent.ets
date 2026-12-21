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

// Text 组件绑定 SelectionMenu 组件：
// 1. editorMenuOptions 编辑菜单（复制/粘贴/全选图标）
// 2. expandedMenuOptions 扩展下拉菜单（搜索/翻译）
// 3. 长按选中文本触发（TextResponseType.LONG_PRESS，适配触屏场景；无 controller，不显示内置系统菜单）
import {
  SelectionMenu,
  EditorMenuOptions,
  ExpandedMenuOptions
} from '@kit.ArkUI';

@Entry
@Component
struct TextBindSelectionMenuComponent {
  textController: TextController = new TextController();
  private editorMenuOptions: Array<EditorMenuOptions> =
    [
      {
        icon: $r('sys.media.ohos_ic_public_copy'), action: () => {
        console.info('TextBindSelectionMenuComponent copy');
      }
      },
      {
        icon: $r('sys.media.ohos_ic_public_paste'), action: () => {
        console.info('TextBindSelectionMenuComponent paste');
      }
      },
      {
        icon: $r('sys.media.ohos_ic_public_select_all'), action: () => {
        console.info('TextBindSelectionMenuComponent select all');
      }
      }
    ];
  private expandedMenuOptions: Array<ExpandedMenuOptions> =
    [
      {
        startIcon: $r('sys.media.ohos_ic_public_search_filled'), content: '搜索', action: () => {
      }
      },
      {
        startIcon: $r('sys.media.ohos_ic_public_translate_c2e'), content: '翻译', action: () => {
      }
      }
    ];

  @Builder
  TextMenu() {
    Column() {
      SelectionMenu({
        editorMenuOptions: this.editorMenuOptions,
        expandedMenuOptions: this.expandedMenuOptions
      })
    }
    .width(256)
    .backgroundColor(Color.Transparent)
  }

  build() {
    Scroll() {
      Column() {
        Text('1. Text 绑定 SelectionMenu 组件')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('长按选中下方文本，弹出绑定在 Text 上的 SelectionMenu 自定义菜单；点击更多按钮查看扩展菜单项。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Text('长按选中此文本，弹出绑定在 Text 上的 SelectionMenu 自定义菜单。', { controller: this.textController })
          .fontSize(20)
          .copyOption(CopyOptions.InApp)
          .bindSelectionMenu(TextSpanType.TEXT, this.TextMenu, TextResponseType.LONG_PRESS)
          .width('100%')
          .margin({ top: 24 })
      }
      .width('100%')
      .padding({ left: 16, right: 16, bottom: 32 })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F1F3F5')
    .align(Alignment.Top)
  }
}
