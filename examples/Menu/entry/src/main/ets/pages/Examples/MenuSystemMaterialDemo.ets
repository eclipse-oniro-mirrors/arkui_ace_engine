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
import uiMaterial from '@ohos.arkui.uiMaterial';

// 示例62：systemMaterial 系统材质示例
// 覆盖 bindMenu/bindContextMenu/bindContextMenuByIsShow/
// bindContextMenuByResponseType/bindContextMenuWithResponse 五个接口。
// 演示 Material.empty 和 ImmersiveMaterial(THICK) 两种材质。
// 同时演示设置 systemMaterial 后 backgroundColor 和 backgroundBlurStyle 不生效。

@Entry
@Component
struct MenuSystemMaterialDemo {
  @State isShown: boolean = false;
  @State isShownSemi: boolean = false;
  @State isShownNone: boolean = false;
  @State isShownBgColor: boolean = false;
  @State isShownBlur: boolean = false;
  @State isShownBoth: boolean = false;
  private iconStr: Resource = $r('app.media.app_icon');
  private matEmpty = uiMaterial.Material.empty;
  private matThick = new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.THICK });

  @Builder
  MyMenu() {
    Menu() {
      MenuItem({ startIcon: this.iconStr, content: '复制' })
      MenuItem({ startIcon: this.iconStr, content: '粘贴' })
      MenuItem({ startIcon: this.iconStr, content: '剪切' })
    }
  }

  private menuElements: Array<MenuElement> = [
    { value: '复制', icon: this.iconStr, action: () => {} },
    { value: '粘贴', icon: this.iconStr, action: () => {} },
    { value: '剪切', icon: this.iconStr, action: () => {} },
    { value: '删除', icon: this.iconStr, action: () => {} },
  ];

  build() {
    Scroll() {
    Column({ space: 12 }) {
      Text('systemMaterial 系统材质示例')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
      Text('覆盖5个bind接口，演示EMPTY/THICK(ImmersiveMaterial)材质')
        .fontSize(12).fontColor('#666666').width('90%').textAlign(TextAlign.Center)

      // === bindMenu ===
      Text('— bindMenu —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('1. bindMenu systemMaterial EMPTY')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matEmpty,
          placement: Placement.Bottom,
        })
      Text('2. bindMenu systemMaterial THICK')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          placement: Placement.Bottom,
        })

      // === bindContextMenu ===
      Text('— bindContextMenu —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('3. bindContextMenu systemMaterial EMPTY (RightClick)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#4CAF50').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: this.matEmpty,
        })
      Text('4. bindContextMenu systemMaterial THICK (LongPress)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.LongPress, {
          systemMaterial: this.matThick,
        })

      // === bindContextMenu(isShown) ===
      Text('5. bindContextMenu(isShown) systemMaterial THICK')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF9800').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.isShown, this.MyMenu, {
          systemMaterial: this.matThick,
          placement: Placement.Bottom,
          onDisappear: () => { this.isShown = false; },
        })
        .onClick(() => { this.isShown = true; })

      // === bindContextMenuByIsShow ===
      Text('— bindContextMenuByIsShow —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('6. bindContextMenuByIsShow systemMaterial EMPTY')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#009688').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownNone, this.menuElements, {
          systemMaterial: this.matEmpty,
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownNone = false; },
        })
        .onClick(() => { this.isShownNone = true; })
      Text('7. bindContextMenuByIsShow systemMaterial THICK')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#795548').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownSemi, this.menuElements, {
          systemMaterial: this.matThick,
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownSemi = false; },
        })
        .onClick(() => { this.isShownSemi = true; })

      // === bindContextMenuByResponseType ===
      Text('— bindContextMenuByResponseType —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('8. bindContextMenuByResponseType THICK (RightClick)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#607D8B').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.RightClick, {
          systemMaterial: this.matThick,
        })
      Text('9. bindContextMenuByResponseType EMPTY (LongPress)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#CDDC39').fontColor('#333333')
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.LongPress, {
          systemMaterial: this.matEmpty,
        })

      // === bindContextMenuWithResponse ===
      Text('— bindContextMenuWithResponse —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('10. bindContextMenuWithResponse THICK')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FFC107').fontColor('#333333')
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          placement: Placement.Bottom,
        })
      Text('11. bindContextMenuWithResponse EMPTY')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#8BC34A').fontColor('#333333')
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matEmpty,
          placement: Placement.Bottom,
        })

      // === systemMaterial + backgroundColor 不生效 ===
      Text('— systemMaterial + backgroundColor 不生效 —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('设置systemMaterial后backgroundColor被覆盖，红色背景不生效')
        .fontSize(12).fontColor('#FF5722').width('85%')
      Text('12. bindMenu THICK + bgColor(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#FF0000',
          placement: Placement.Bottom,
        })
      Text('13. bindContextMenu THICK + bgColor(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          backgroundColor: '#00FF00',
        })
      Text('14. bindContextMenuByIsShow THICK + bgColor(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#4CAF50').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownBgColor, this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#0000FF',
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownBgColor = false; },
        })
        .onClick(() => { this.isShownBgColor = true; })
      Text('15. bindContextMenuByResponseType THICK + bgColor')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          backgroundColor: '#FFFF00',
        })
      Text('16. bindContextMenuWithResponse THICK + bgColor')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF9800').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#FF00FF',
          placement: Placement.Bottom,
        })

      // === systemMaterial + backgroundBlurStyle 不生效 ===
      Text('— systemMaterial + backgroundBlurStyle 不生效 —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('设置systemMaterial后backgroundBlurStyle被覆盖，模糊效果不生效')
        .fontSize(12).fontColor('#FF5722').width('85%')
      Text('17. bindMenu THICK + blurStyle(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.Thick,
          placement: Placement.Bottom,
        })
      Text('18. bindContextMenu THICK + blurStyle(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.LongPress, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.Regular,
        })
      Text('19. bindContextMenuByIsShow THICK + blurStyle')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#4CAF50').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownBlur, this.menuElements, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.BACKGROUND_THICK,
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownBlur = false; },
        })
        .onClick(() => { this.isShownBlur = true; })
      Text('20. bindContextMenuByResponseType THICK + blur')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.LongPress, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.COMPONENT_ULTRA_THICK,
        })
      Text('21. bindContextMenuWithResponse THICK + blur')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF9800').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.BACKGROUND_THIN,
          placement: Placement.Bottom,
        })

      // === systemMaterial + bgColor + blurStyle 都不生效 ===
      Text('— systemMaterial + bgColor + blurStyle 都不生效 —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('同时设置systemMaterial、backgroundColor和backgroundBlurStyle，后两者均不生效')
        .fontSize(12).fontColor('#FF5722').width('85%')
      Text('22. bindMenu THICK + bgColor + blur(均不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#FF0000',
          backgroundBlurStyle: BlurStyle.Thick,
          placement: Placement.Bottom,
        })
      Text('23. bindContextMenu THICK + bgColor + blur')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          backgroundColor: '#00FF00',
          backgroundBlurStyle: BlurStyle.Regular,
        })
      Text('24. bindContextMenuByIsShow THICK + bgColor + blur')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#4CAF50').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownBoth, this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#0000FF',
          backgroundBlurStyle: BlurStyle.BACKGROUND_THICK,
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownBoth = false; },
        })
        .onClick(() => { this.isShownBoth = true; })
      Text('25. bindContextMenuByResponseType THICK + both')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          backgroundColor: '#FFFF00',
          backgroundBlurStyle: BlurStyle.COMPONENT_THICK,
        })
      Text('26. bindContextMenuWithResponse THICK + both')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF9800').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#FF00FF',
          backgroundBlurStyle: BlurStyle.BACKGROUND_REGULAR,
          placement: Placement.Bottom,
        })

      // === Material.empty 用法 ===
      Text('— Material.empty 清除材质 —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('27. bindMenu Material.empty（清除系统材质）')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#00BCD4').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: uiMaterial.Material.empty,
          placement: Placement.Bottom,
        })

      // === systemMaterial + 其他属性组合 ===
      Text('— systemMaterial + 其他属性组合 —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('28. bindMenu THICK + enableArrow + borderRadius')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          enableArrow: true, arrowOffset: 30,
          borderRadius: 20, placement: Placement.Bottom,
        })
      Text('29. bindMenu THICK + offset + mask')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          offset: { x: 10, y: 10 }, mask: true,
          placement: Placement.Bottom,
        })
      Text('30. bindContextMenu THICK + preview IMAGE')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#4CAF50').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          preview: MenuPreviewMode.IMAGE, previewBorderRadius: 12,
        })
      Text('31. bindContextMenu THICK + transition')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.LongPress, {
          systemMaterial: this.matThick,
          transition: TransitionEffect.OPACITY
            .animation({ duration: 300, curve: Curve.EaseInOut }),
        })
      Text('32. ByIsShow THICK + gridStyle')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF9800').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownSemi, this.menuElements, {
          systemMaterial: this.matThick,
          gridStyle: { count: 4, horizontalSize: 3, position: MenuGridPosition.TOP },
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownSemi = false; },
        })
        .onClick(() => { this.isShownSemi = true; })
      Text('33. ByResponseType THICK + colorFilter')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#009688').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          colorFilterEffect: new ColorFilter([
            1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0.6, 0, 0, 0, 0, 0, 1, 0
          ]),
        })
      Text('34. WithResponse THICK + outlineColor')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#795548').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          outlineColor: '#FF0000', outlineWidth: 2,
          borderRadius: 16, placement: Placement.Bottom,
        })
      Text('35. bindMenu THICK + modalMode + callbacks')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#607D8B').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          modalMode: ModalMode.AUTO,
          aboutToAppear: () => { console.info('aboutToAppear'); },
          onAppear: () => { console.info('onAppear'); },
          placement: Placement.Bottom,
        })

      // === systemMaterial + bgColor不生效 更多颜色对比 ===
      Text('— systemMaterial + bgColor不生效 更多对比 —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('36. bindMenu THICK + bgColor红色(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#F44336').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#FF0000', placement: Placement.Bottom,
        })
      Text('37. bindMenu THICK + bgColor绿色(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#4CAF50').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#00FF00', placement: Placement.Bottom,
        })
      Text('38. bindMenu THICK + bgColor蓝色(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#0000FF', placement: Placement.Bottom,
        })
      Text('39. bindMenu THICK + bgColor白色(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FFFFFF').fontColor('#333333')
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#FFFFFF', placement: Placement.Bottom,
        })
      Text('40. bindMenu THICK + bgColor黑色(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#000000').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#000000', placement: Placement.Bottom,
        })

      // === 不设置systemMaterial时bgColor生效（对比组） ===
      Text('— 不设置systemMaterial时bgColor生效（对比组） —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('41. bindMenu 无material + bgColor红色(生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          backgroundColor: '#FF0000', placement: Placement.Bottom,
        })
      Text('42. bindMenu 无material + blurStyle(生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          backgroundBlurStyle: BlurStyle.Thick, placement: Placement.Bottom,
        })

      // === systemMaterial + backgroundBlurStyle 各种BlurStyle不生效 ===
      Text('— THICK + 各种backgroundBlurStyle均不生效 —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('43. THICK + blurThin(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#F44336').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.BACKGROUND_THIN,
          placement: Placement.Bottom,
        })
      Text('44. THICK + blurRegular(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#E91E63').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.BACKGROUND_REGULAR,
          placement: Placement.Bottom,
        })
      Text('45. THICK + blurThick(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.BACKGROUND_THICK,
          placement: Placement.Bottom,
        })
      Text('46. THICK + blurUltraThick(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#673AB7').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.BACKGROUND_ULTRA_THICK,
          placement: Placement.Bottom,
        })
      Text('47. THICK + blurComponentThin(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#3F51B5').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.COMPONENT_THIN,
          placement: Placement.Bottom,
        })
      Text('48. THICK + blurNone(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#000000').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.NONE,
          placement: Placement.Bottom,
        })
      Text('49. NONE + bgColor + blur(均不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matEmpty,
          backgroundColor: '#00FF00',
          backgroundBlurStyle: BlurStyle.Thick,
          placement: Placement.Bottom,
        })
      Text('50. THICK + bgColor + blur + arrow(均不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#FF0000',
          backgroundBlurStyle: BlurStyle.Regular,
          enableArrow: true, borderRadius: 16,
          placement: Placement.Bottom,
        })

      // === systemMaterial + bgColor 各接口完整对比 ===
      Text('— systemMaterial + bgColor 各接口对比 —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('51. ByIsShow NONE + bgColor(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#F44336').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownNone, this.menuElements, {
          systemMaterial: this.matEmpty,
          backgroundColor: '#FFFF00',
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownNone = false; },
        })
        .onClick(() => { this.isShownNone = true; })
      Text('52. ByResponseType THICK + blur(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#E91E63').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.LongPress, {
          systemMaterial: this.matThick,
          backgroundBlurStyle: BlurStyle.COMPONENT_REGULAR,
        })
      Text('53. WithResponse NONE + bgColor(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matEmpty,
          backgroundColor: '#00FFFF',
          placement: Placement.Bottom,
        })
      Text('54. ByIsShow THICK + bgColor + blur(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#673AB7').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownSemi, this.menuElements, {
          systemMaterial: this.matThick,
          backgroundColor: '#FF00FF',
          backgroundBlurStyle: BlurStyle.COMPONENT_THIN,
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownSemi = false; },
        })
        .onClick(() => { this.isShownSemi = true; })

      // === Material.empty 各接口 ===
      Text('— Material.empty 各接口 —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('55. bindContextMenu Material.empty')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#3F51B5').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: uiMaterial.Material.empty,
        })
      Text('56. ByResponseType Material.empty')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#009688').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.LongPress, {
          systemMaterial: uiMaterial.Material.empty,
        })
      Text('57. WithResponse Material.empty')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF9800').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: uiMaterial.Material.empty,
          placement: Placement.Bottom,
        })

      Button('关闭状态控制菜单')
        .onClick(() => {
          this.isShown = false;
          this.isShownSemi = false;
          this.isShownNone = false;
          this.isShownBgColor = false;
          this.isShownBlur = false;
          this.isShownBoth = false;
        })
    }
    .width('100%')
    }
    .width('100%')
    .height('100%')
  }
}
