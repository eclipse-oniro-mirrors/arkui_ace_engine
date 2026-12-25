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

// SelectionMenu 事件回调读取选区信息（RichEditor 场景）：
// 1. onCopy / onCut / onSelectAll 回调中通过 EditorEventInfo.content 读取选区文本（spans 转
//    RichEditorTextSpanResult 取 value）与选区范围（selection），展示在页面文本中
// 2. onPaste 回调触发时选区为空，仅展示选区范围
// 3. controller 不为空时显示默认系统菜单，配置 onCopy/onCut/onPaste/onSelectAll 后替代内置功能
import {
  SelectionMenu,
  EditorMenuOptions,
  ExpandedMenuOptions,
  EditorEventInfo,
  SelectionMenuOptions
} from '@kit.ArkUI';

@Entry
@Component
struct SelectionMenuEventCallbacks {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  @State callbackLog: string = '尚未触发回调';

  private readSelectedText(event?: EditorEventInfo): string {
    let text: string = '';
    if (event && event.content && event.content.spans) {
      event.content.spans.forEach((span: RichEditorImageSpanResult | RichEditorTextSpanResult) => {
        let textSpan = span as RichEditorTextSpanResult;
        if (textSpan.value !== undefined && typeof textSpan.value === 'string') {
          text += textSpan.value;
        }
      });
    }
    return text;
  }

  private readSelectionRange(event?: EditorEventInfo): string {
    if (event && event.content && event.content.selection) {
      return '[' + event.content.selection[0] + ', ' + event.content.selection[1] + ']';
    }
    return '[-1, -1]';
  }

  private editorMenuOptions: Array<EditorMenuOptions> = [
    {
      icon: $r('app.media.startIcon'), action: () => {
      console.info('SelectionMenuEventCallbacks editor icon');
    }
    }
  ];
  private expandedMenuOptions: Array<ExpandedMenuOptions> = [
    {
      startIcon: $r('app.media.startIcon'), content: '导出', action: () => {
    }
    }
  ];
  private selectionMenuOptions: SelectionMenuOptions = {
    editorMenuOptions: this.editorMenuOptions,
    expandedMenuOptions: this.expandedMenuOptions,
    controller: this.controller,
    onCopy: (event?: EditorEventInfo) => {
      this.callbackLog = 'onCopy："' + this.readSelectedText(event) + '"，选区 ' +
        this.readSelectionRange(event);
    },
    onCut: (event?: EditorEventInfo) => {
      this.callbackLog = 'onCut："' + this.readSelectedText(event) + '"，选区 ' +
        this.readSelectionRange(event);
    },
    onPaste: (event?: EditorEventInfo) => {
      this.callbackLog = 'onPaste：选区 ' + this.readSelectionRange(event);
    },
    onSelectAll: (event?: EditorEventInfo) => {
      this.callbackLog = 'onSelectAll：选区 ' + this.readSelectionRange(event);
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
        // ---------- 1. 事件回调读取选区信息 ----------
        Text('1. 事件回调读取选区信息')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('选中部分文本后长按弹出菜单，使用复制、剪切、全选功能，观察回调读取的选中文本与选区范围。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column() {
          RichEditor(this.options)
            .onReady(() => {
              this.controller.addTextSpan('选中部分文本后使用菜单的复制、剪切、全选功能，观察回调信息。',
                { style: { fontColor: Color.Black, fontSize: 18 } });
            })
            .bindSelectionMenu(RichEditorSpanType.TEXT, this.MyMenu(), RichEditorResponseType.LONG_PRESS)
            .height(100)
            .width('100%')
            .borderWidth(1)

          Text(this.callbackLog)
            .fontSize(14)
            .fontColor('#007DFF')
            .width('100%')
            .margin({ top: 12 })
        }
        .backgroundColor('#FFFFFF')
        .borderRadius(8)
        .width('100%')
        .padding(15)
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
