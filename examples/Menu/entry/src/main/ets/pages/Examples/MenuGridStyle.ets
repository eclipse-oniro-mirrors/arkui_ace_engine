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

// 示例56：使用gridStyle设置栅格菜单（宫格菜单）
// 通过设置count、horizontalSize和position属性，可以自定义菜单的栅格布局。
// 从API版本26.0.0开始新增bindContextMenuByIsShow接口，ContextMenuOptions新增gridStyle属性。
// gridStyle仅固定样式菜单生效（各bind接口中使用MenuElement或MenuItemOptions）。
// count默认3；horizontalSize默认3；position默认TOP。
@Entry
@Component
struct MenuGridStyleExample {
  @State isShown: boolean = false;
  @State isShownBottom: boolean = false;
  @State isShownMenu: boolean = false;
  @State isShownCtx: boolean = false;
  @State isShownByResp: boolean = false;
  @State isShownWithResp: boolean = false;
  @State isShownDefault: boolean = false;
  @State isShownPureIcon: boolean = false;
  @State isShownCombined: boolean = false;
  @State lastAction: string = '等待操作...';
  private iconStr: Resource = $r('app.media.app_icon');

  // 固定样式菜单元素数组（MenuElement），gridStyle在此形式下生效
  private gridMenuElements: Array<MenuElement> = [
    { value: '复制', icon: this.iconStr, action: () => { console.info('复制 clicked'); } },
    { value: '粘贴', icon: this.iconStr, action: () => { console.info('粘贴 clicked'); } },
    { value: '剪切', icon: this.iconStr, action: () => { console.info('剪切 clicked'); } },
    { value: '删除', icon: this.iconStr, action: () => { console.info('删除 clicked'); } },
    { value: '分享', icon: this.iconStr, action: () => { console.info('分享 clicked'); } },
    { value: '全选', icon: this.iconStr, action: () => { console.info('全选 clicked'); } },
    { value: '翻译', icon: this.iconStr, action: () => { console.info('翻译 clicked'); } },
    { value: '收藏', icon: this.iconStr, action: () => { console.info('收藏 clicked'); } },
  ];

  // 纯图标形菜单元素（horizontalSize可到4）
  private pureIconElements: Array<MenuElement> = [
    { value: '复制', icon: this.iconStr, action: () => { console.info('复制'); } },
    { value: '粘贴', icon: this.iconStr, action: () => { console.info('粘贴'); } },
    { value: '剪切', icon: this.iconStr, action: () => { console.info('剪切'); } },
    { value: '删除', icon: this.iconStr, action: () => { console.info('删除'); } },
  ];

  // 少量元素菜单
  private smallMenuElements: Array<MenuElement> = [
    { value: '复制', icon: this.iconStr, action: () => { console.info('复制'); } },
    { value: '粘贴', icon: this.iconStr, action: () => { console.info('粘贴'); } },
    { value: '剪切', icon: this.iconStr, action: () => { console.info('剪切'); } },
  ];

  @Builder
  MyMenu() {
    Menu() {
      MenuItem({ startIcon: this.iconStr, content: '复制' })
      MenuItem({ startIcon: this.iconStr, content: '粘贴' })
      MenuItem({ startIcon: this.iconStr, content: '剪切' })
      MenuItem({ startIcon: this.iconStr, content: '删除' })
      MenuItem({ startIcon: this.iconStr, content: '分享' })
      MenuItem({ startIcon: this.iconStr, content: '全选' })
      MenuItem({ startIcon: this.iconStr, content: '翻译' })
      MenuItem({ startIcon: this.iconStr, content: '收藏' })
    }
    .width(150)
  }

  build() {
    Scroll() {
    Column({ space: 15 }) {
      Text('宫格菜单 gridStyle 示例')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)

      Text('gridStyle 在各 bindMenu/bindContextMenu 接口中生效')
        .fontSize(12)
        .fontColor('#666666')
        .width('90%')
        .textAlign(TextAlign.Center)
      // 1. bindContextMenuByIsShow + gridStyle（栅格在上方，count=4，每行3个）
      Text('1. bindContextMenuByIsShow grid (TOP, count=4, hSize=3)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#FF5722')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShown, this.gridMenuElements, {
          gridStyle: {
            count: 4,
            horizontalSize: 3,
            position: MenuGridPosition.TOP
          },
          onWillDisappear: () => {
            this.isShown = false;
          },
        })
        .onClick(() => {
          this.isShown = true;
        })
      // 2. bindContextMenuByIsShow + gridStyle（栅格在下方，count=6，每行3个）
      Text('2. bindContextMenuByIsShow grid (BOTTOM, count=6, hSize=3)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#2196F3')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownBottom, this.gridMenuElements, {
          gridStyle: {
            count: 6,
            horizontalSize: 3,
            position: MenuGridPosition.BOTTOM
          },
          onWillDisappear: () => {
            this.isShownBottom = false;
          },
        })
        .onClick(() => {
          this.isShownBottom = true;
        })
      // 3. bindMenu + gridStyle（点击触发，栅格在上方，纯图标形 horizontalSize=4）
      Text('3. bindMenu grid (TOP, count=4, hSize=4)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#4CAF50')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindMenu(this.pureIconElements, {
          gridStyle: {
            count: 4,
            horizontalSize: 4,
            position: MenuGridPosition.TOP
          }
        })

      // 4. bindContextMenu + gridStyle（右键触发，栅格在上方）
      Text('4. bindContextMenu grid (RightClick, TOP, count=3)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#9C27B0')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          gridStyle: {
            count: 3,
            horizontalSize: 3,
            position: MenuGridPosition.TOP
          }
        })
      // 5. bindContextMenuByResponseType + gridStyle（长按触发，栅格在下方）
      Text('5. bindContextMenuByResponseType grid (LongPress, BOTTOM)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#FF9800')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.gridMenuElements, ResponseType.LongPress, {
          gridStyle: {
            count: 4,
            horizontalSize: 3,
            position: MenuGridPosition.BOTTOM
          },
          placement: Placement.BottomLeft,
        })
      // 6. bindContextMenuWithResponse + gridStyle（右键/长按均触发）
      Text('6. bindContextMenuWithResponse grid (count=3, hSize=3, TOP)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#009688')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.gridMenuElements, {
          gridStyle: {
            count: 3,
            horizontalSize: 3,
            position: MenuGridPosition.TOP
          },
          placement: Placement.Bottom,
        })

      // 7. gridStyle 使用默认值（不设置 count/horizontalSize/position）
      Text('7. bindContextMenuByIsShow grid (默认值 count=3, hSize=3, TOP)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#795548')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownDefault, this.smallMenuElements, {
          gridStyle: {},
          onWillDisappear: () => {
            this.isShownDefault = false;
          },
        })
        .onClick(() => {
          this.isShownDefault = true;
        })

      // 8. gridStyle 结合 placement、enableArrow、borderRadius
      Text('8. bindContextMenuByIsShow grid + placement/arrow/radius')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#607D8B')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownCombined, this.gridMenuElements, {
          gridStyle: {
            count: 6,
            horizontalSize: 3,
            position: MenuGridPosition.TOP
          },
          placement: Placement.Bottom,
          enableArrow: true,
          arrowOffset: 30,
          borderRadius: 20,
          offset: { x: 0, y: 10 },
          onWillDisappear: () => {
            this.isShownCombined = false;
          },
        })
        .onClick(() => {
          this.isShownCombined = true;
        })

      // 9. bindMenu(isShow) + gridStyle（状态控制 + 栅格在下方）
      Text('9. bindMenu(isShow) grid (BOTTOM, count=4, hSize=4)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#CDDC39')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindMenu(this.isShownPureIcon, this.pureIconElements, {
          gridStyle: {
            count: 4,
            horizontalSize: 4,
            position: MenuGridPosition.BOTTOM
          },
          placement: Placement.BottomLeft,
          onDisappear: () => {
            this.isShownPureIcon = false;
          },
        })
        .onClick(() => {
          this.isShownPureIcon = true;
        })

      // 10. bindContextMenu + gridStyle（长按触发，少量元素，栅格在上方）
      Text('10. bindContextMenu grid (LongPress, count=3, hSize=1)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#FFC107')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.LongPress, {
          gridStyle: {
            count: 3,
            horizontalSize: 1,
            position: MenuGridPosition.TOP
          }
        })

      // 11. bindContextMenuByIsShow + gridStyle（count=1，仅1个栅格元素）
      Text('11. bindContextMenuByIsShow grid (count=1, hSize=1)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#673AB7')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownCtx, [
          { value: '复制', icon: this.iconStr, action: () => { this.lastAction = '复制'; } },
          { value: '粘贴', icon: this.iconStr, action: () => { this.lastAction = '粘贴'; } },
          { value: '剪切', icon: this.iconStr, action: () => { this.lastAction = '剪切'; } },
        ], {
          gridStyle: {
            count: 1,
            horizontalSize: 1,
            position: MenuGridPosition.TOP
          },
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownCtx = false; },
        })
        .onClick(() => { this.isShownCtx = true; })

      // 12. bindContextMenuByResponseType + gridStyle（count=6, horizontalSize=2, BOTTOM）
      Text('12. bindContextMenuByResponseType grid (count=6, hSize=2)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#3F51B5')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.gridMenuElements, ResponseType.LongPress, {
          gridStyle: {
            count: 6,
            horizontalSize: 2,
            position: MenuGridPosition.BOTTOM
          },
          placement: Placement.BottomLeft,
          borderRadius: 16,
        })

      // 13. bindContextMenuByIsShow + gridStyle（count=3, TOP, 带箭头和偏移）
      Text('13. bindContextMenuByIsShow grid + arrow + offset')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#00BCD4')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownByResp, this.gridMenuElements, {
          gridStyle: {
            count: 3,
            horizontalSize: 3,
            position: MenuGridPosition.TOP
          },
          placement: Placement.Bottom,
          enableArrow: true,
          arrowOffset: 40,
          offset: { x: 0, y: 10 },
          borderRadius: 14,
          onWillDisappear: () => { this.isShownByResp = false; },
        })
        .onClick(() => { this.isShownByResp = true; })

      // 14. bindContextMenuByResponseType + gridStyle（count=2, hSize=2, TOP 纯图标）
      Text('14. bindContextMenuByResponseType grid (count=2, hSize=2)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#8BC34A')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.pureIconElements, ResponseType.RightClick, {
          gridStyle: {
            count: 2,
            horizontalSize: 2,
            position: MenuGridPosition.TOP
          },
          placement: Placement.BottomLeft,
          enableArrow: true,
          borderRadius: 16,
        })

      // 15. bindMenu + gridStyle（count=6, hSize=3, BOTTOM 带回调）
      Text('15. bindMenu grid (count=6, hSize=3, BOTTOM)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#FFC107')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindMenu(this.gridMenuElements, {
          gridStyle: {
            count: 6,
            horizontalSize: 3,
            position: MenuGridPosition.BOTTOM
          },
          placement: Placement.Bottom,
          aboutToAppear: () => { console.info('grid bindMenu aboutToAppear'); },
          onAppear: () => { console.info('grid bindMenu onAppear'); },
        })

      Button('关闭所有状态控制菜单')
        .onClick(() => {
          this.isShown = false;
          this.isShownBottom = false;
          this.isShownMenu = false;
          this.isShownCtx = false;
          this.isShownByResp = false;
          this.isShownWithResp = false;
          this.isShownDefault = false;
          this.isShownPureIcon = false;
          this.isShownCombined = false;
        })
    }
    .width('100%')
    }
    .width('100%')
    .height('100%')
  }
}
