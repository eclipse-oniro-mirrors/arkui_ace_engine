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

// TextInput 组件通过 editMenuOptions 自定义与拦截选择菜单项：
// 1. onCreateMenu：头部插入 inputItem1 自定义菜单项，移除 TRANSLATE 系统菜单项
// 2. onMenuItemClick：点击自定义/系统菜单项时拦截并展示处理信息（return true 拦截，return false 放行）
// 3. onPrepareMenu：每次菜单弹出前头部插入 prepare1 菜单项
@Entry
@Component
struct TextInputEditMenuOptions {
  @State blockCallbackText: string = '';

  private onCreateMenu = (menuItems: Array<TextMenuItem>): Array<TextMenuItem> => {
    let customItem: TextMenuItem = {
      content: 'inputItem1',
      icon: $r('app.media.startIcon'),
      id: TextMenuItemId.of('inputItem1')
    };
    menuItems.unshift(customItem);
    this.removeMenuItemById(menuItems, TextMenuItemId.TRANSLATE);
    return menuItems;
  }

  private removeMenuItemById(menuItems: Array<TextMenuItem>, menuItemId: TextMenuItemId): void {
    const targetIndex: number =
      menuItems.findIndex((item: TextMenuItem) => item.id.equals(menuItemId));
    if (targetIndex !== -1) {
      menuItems.splice(targetIndex, 1);
    }
  }

  private onMenuItemClick = (menuItem: TextMenuItem, textRange: TextRange): boolean => {
    if (menuItem.id.equals(TextMenuItemId.of('inputItem1'))) {
      this.blockCallbackText = '点击 inputItem1，选区 [' + textRange.start + ', ' +
        textRange.end + ']，返回 false 菜单关闭';
      return false;
    }
    if (menuItem.id.equals(TextMenuItemId.COPY)) {
      this.blockCallbackText = '拦截 COPY，返回 true 菜单不关闭';
      return true;
    }
    return false;
  }

  private onPrepareMenu = (menuItems: Array<TextMenuItem>): Array<TextMenuItem> => {
    let prepareItem: TextMenuItem = {
      content: 'prepare1',
      icon: $r('app.media.startIcon'),
      id: TextMenuItemId.of('prepare1')
    };
    menuItems.unshift(prepareItem);
    return menuItems;
  }

  @State editMenuOptions: EditMenuOptions = {
    onCreateMenu: this.onCreateMenu,
    onMenuItemClick: this.onMenuItemClick,
    onPrepareMenu: this.onPrepareMenu
  };

  build() {
    Scroll() {
      Column() {
        // ---------- 1. editMenuOptions 自定义与拦截菜单项 ----------
        Text('1. TextInput editMenuOptions')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('长按或双击选中文本弹出菜单：头部插入 inputItem1、移除翻译项；点击菜单项观察下方拦截信息。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column() {
          TextInput({ text: '长按或双击选中文本，弹出可定制的输入框选择菜单' })
            .editMenuOptions(this.editMenuOptions)
            .width('100%')

          Text(this.blockCallbackText)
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
