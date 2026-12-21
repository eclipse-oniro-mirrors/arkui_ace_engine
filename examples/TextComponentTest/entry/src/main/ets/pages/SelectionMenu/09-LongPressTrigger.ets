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

// RichEditor + SelectionMenu 触屏长按场景：
// 1. RichEditorResponseType.LONG_PRESS 长按富文本内容触发（触屏/键盘焦点场景）
// 2. editorMenuOptions 编辑菜单（剪切/复制/粘贴）+ expandedMenuOptions 扩展下拉菜单（翻译/搜索）
// 3. controller 内置复制粘贴 + onCopy/onCut/onPaste/onSelectAll 回调
import {
  SelectionMenu,
  EditorMenuOptions,
  ExpandedMenuOptions,
  EditorEventInfo,
  SelectionMenuOptions
} from '@kit.ArkUI';

@Entry
@Component
struct RichEditorLongPressMenu {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  @State message: string = 'Hello world';
  private editorMenuOptions: Array<EditorMenuOptions> =
    [
      {
        icon: $r('sys.media.ohos_ic_public_cut'), action: () => {
        console.info('RichEditorLongPressMenu cut');
      }
      },
      {
        icon: $r('sys.media.ohos_ic_public_copy'), action: () => {
        console.info('RichEditorLongPressMenu copy');
      }
      },
      {
        icon: $r('sys.media.ohos_ic_public_paste'), action: () => {
        console.info('RichEditorLongPressMenu paste');
      }
      }
    ];
  private expandedMenuOptions: Array<ExpandedMenuOptions> =
    [
      {
        startIcon: $r('sys.media.ohos_ic_public_translate_c2e'), content: '翻译', action: () => {
      }
      },
      {
        startIcon: $r('sys.media.ohos_ic_public_search_filled'), content: '搜索', action: () => {
      }
      }
    ];
  private selectionMenuOptions: SelectionMenuOptions = {
    editorMenuOptions: this.editorMenuOptions,
    expandedMenuOptions: this.expandedMenuOptions,
    controller: this.controller,
    onCopy: (event?: EditorEventInfo) => {
      console.info('onCopy');
    },
    onCut: (event?: EditorEventInfo) => {
      console.info('onCut');
    },
    onPaste: (event?: EditorEventInfo) => {
      console.info('onPaste');
    },
    onSelectAll: (event?: EditorEventInfo) => {
      console.info('onSelectAll');
    }
  };

  @Builder
  MyMenu() {
    Column() {
      SelectionMenu(this.selectionMenuOptions)
    }
    .width(256)
    .backgroundColor(Color.Transparent)
  }

  build() {
    Scroll() {
      Column() {
        Text('1. RichEditor + SelectionMenu 长按触屏场景')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('长按选中富文本内容触发自定义菜单（LONG_PRESS，适配触屏场景）；编辑菜单含剪切/复制/粘贴，' +
          '更多按钮内含翻译/搜索扩展菜单。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        RichEditor(this.options)
          .onReady(() => {
            this.controller.addTextSpan(this.message, { style: { fontColor: Color.Black, fontSize: 20 } });
          })
          .bindSelectionMenu(RichEditorSpanType.TEXT, this.MyMenu(), RichEditorResponseType.LONG_PRESS)
          .width('100%')
          .height(100)
          .margin({ top: 24 })
          .borderWidth(1)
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
