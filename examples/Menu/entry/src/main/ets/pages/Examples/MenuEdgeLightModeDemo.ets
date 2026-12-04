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

// 示例64：edgeLightMode 边缘光效模式示例
// 注意：edgeLightMode 必须与 systemMaterial 一起使用才生效，单独使用无效。
// 覆盖 bindMenu/bindContextMenu/bindContextMenuByIsShow/
// bindContextMenuByResponseType/bindContextMenuWithResponse 五个接口。
// 演示 EDGELIGHT_AUTO/ENABLED/DISABLED 三种边缘光效模式（均配合 systemMaterial）。
// edgeLightMode 默认值为 EDGELIGHT_DISABLED。

@Entry
@Component
struct MenuEdgeLightModeDemo {
  @State isShownAuto: boolean = false;
  @State isShownEnabled: boolean = false;
  @State isShownDisabled: boolean = false;
  @State isShownCombined: boolean = false;
  private iconStr: Resource = $r('app.media.app_icon');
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
      Text('edgeLightMode 边缘光效示例')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
      Text('edgeLightMode必须与systemMaterial一起使用才生效')
        .fontSize(12).fontColor('#FF5722').width('90%').textAlign(TextAlign.Center)

      // === bindMenu ===
      Text('— bindMenu —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('1. bindMenu THICK + edgeLightMode AUTO')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          placement: Placement.Bottom,
        })
      Text('2. bindMenu THICK + edgeLightMode ENABLED')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          placement: Placement.Bottom,
        })
      Text('3. bindMenu THICK + edgeLightMode DISABLED')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#4CAF50').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          placement: Placement.Bottom,
        })

      // === bindContextMenu ===
      Text('— bindContextMenu —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('4. bindContextMenu THICK+AUTO (RightClick)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
        })
      Text('5. bindContextMenu THICK+ENABLED (LongPress)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF9800').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.LongPress, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
        })
      Text('6. bindContextMenu THICK+DISABLED (RightClick)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#009688').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
        })

      // === bindContextMenu(isShown) ===
      Text('7. bindContextMenu(isShown) THICK+ENABLED')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#795548').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.isShownAuto, this.MyMenu, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          placement: Placement.Bottom,
          onDisappear: () => { this.isShownAuto = false; },
        })
        .onClick(() => { this.isShownAuto = true; })

      // === bindContextMenuByIsShow ===
      Text('— bindContextMenuByIsShow —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('8. ByIsShow THICK+AUTO')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#607D8B').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownAuto, this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownAuto = false; },
        })
        .onClick(() => { this.isShownAuto = true; })
      Text('9. ByIsShow THICK+ENABLED')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#CDDC39').fontColor('#333333')
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownEnabled, this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownEnabled = false; },
        })
        .onClick(() => { this.isShownEnabled = true; })
      Text('10. ByIsShow THICK+DISABLED')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FFC107').fontColor('#333333')
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownDisabled, this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownDisabled = false; },
        })
        .onClick(() => { this.isShownDisabled = true; })

      // === bindContextMenuByResponseType ===
      Text('— bindContextMenuByResponseType —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('11. ByResponseType THICK+AUTO (RightClick)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#8BC34A').fontColor('#333333')
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
        })
      Text('12. ByResponseType THICK+ENABLED (LongPress)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#3F51B5').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.LongPress, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
        })
      Text('13. ByResponseType THICK+DISABLED (RightClick)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#E91E63').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
        })

      // === bindContextMenuWithResponse ===
      Text('— bindContextMenuWithResponse —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('14. WithResponse THICK+AUTO')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#00BCD4').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          placement: Placement.Bottom,
        })
      Text('15. WithResponse THICK+ENABLED')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF6F00').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          placement: Placement.Bottom,
        })
      Text('16. WithResponse THICK+DISABLED')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#673AB7').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          placement: Placement.Bottom,
        })

      // === edgeLightMode + 其他属性组合 ===
      Text('— THICK + edgeLightMode + 其他属性 —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('17. THICK+AUTO + enableArrow + radius')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          enableArrow: true, arrowOffset: 30,
          borderRadius: 20, placement: Placement.Bottom,
        })
      Text('18. THICK+ENABLED + offset + mask')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          offset: { x: 10, y: 10 }, mask: true,
          placement: Placement.Bottom,
        })
      Text('19. THICK+DISABLED + preview IMAGE')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#4CAF50').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          preview: MenuPreviewMode.IMAGE, previewBorderRadius: 12,
        })
      Text('20. THICK+AUTO + transition')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.LongPress, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          transition: TransitionEffect.OPACITY
            .animation({ duration: 300, curve: Curve.EaseInOut }),
        })
      Text('21. THICK+ENABLED + gridStyle')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF9800').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownCombined, this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          gridStyle: { count: 4, horizontalSize: 3, position: MenuGridPosition.TOP },
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownCombined = false; },
        })
        .onClick(() => { this.isShownCombined = true; })
      Text('22. THICK+DISABLED + colorFilter')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#009688').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          colorFilterEffect: new ColorFilter([
            1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0.6, 0, 0, 0, 0, 0, 1, 0
          ]),
        })
      Text('23. THICK+AUTO + outlineColor + callbacks')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#795548').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          outlineColor: '#FF5722', outlineWidth: 2,
          borderRadius: 16, placement: Placement.Bottom,
          aboutToAppear: () => { console.info('aboutToAppear'); },
        })

      // === edgeLightMode + distortionMode + systemMaterial 三者组合 ===
      Text('— THICK + edgeLightMode + distortionMode —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('24. THICK+EDGELIGHT_AUTO+DISTORTION_AUTO')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          distortionMode: DistortionMode.DISTORTION_AUTO,
          placement: Placement.Bottom,
        })
      Text('25. THICK+EDGELIGHT_ENABLED+DISTORTION_ENABLED')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          distortionMode: DistortionMode.DISTORTION_ENABLED,
          placement: Placement.Bottom,
        })
      Text('26. THICK+EDGELIGHT_DISABLED+DISTORTION_DISABLED')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#4CAF50').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          distortionMode: DistortionMode.DISTORTION_DISABLED,
        })
      Text('27. THICK+EDGELIGHT_AUTO+DISTORTION_ENABLED')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownCombined, this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          distortionMode: DistortionMode.DISTORTION_ENABLED,
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownCombined = false; },
        })
        .onClick(() => { this.isShownCombined = true; })
      Text('28. THICK+EDGELIGHT_ENABLED+DISTORTION_AUTO')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF9800').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.LongPress, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          distortionMode: DistortionMode.DISTORTION_AUTO,
        })
      Text('29. THICK+EDGELIGHT_DISABLED+DISTORTION_AUTO')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#009688').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          distortionMode: DistortionMode.DISTORTION_AUTO,
          placement: Placement.Bottom,
        })

      // === 各种placement组合 ===
      Text('— THICK + edgeLightMode + placement —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('30. THICK+AUTO + placement Top')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#F44336').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          placement: Placement.Top, enableArrow: true,
        })
      Text('31. THICK+ENABLED + placement Left')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#E91E63').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          placement: Placement.Left, enableArrow: true,
        })
      Text('32. THICK+DISABLED + TopRight')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownCombined, this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          placement: Placement.TopRight, enableArrow: true,
          onWillDisappear: () => { this.isShownCombined = false; },
        })
        .onClick(() => { this.isShownCombined = true; })
      Text('33. THICK+AUTO + BottomLeft')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#673AB7').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          placement: Placement.BottomLeft,
        })
      Text('34. THICK+ENABLED + TopLeft')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#3F51B5').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          placement: Placement.TopLeft, enableArrow: true,
        })

      // === systemMaterial + edgeLightMode + bgColor不生效 ===
      Text('— THICK+edgeLightMode + bgColor不生效 —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('设置systemMaterial后bgColor/blurStyle不生效(与edgeLightMode无关)')
        .fontSize(12).fontColor('#FF5722').width('85%')
      Text('35. THICK+AUTO + bgColor红色(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FF5722').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          backgroundColor: '#FF0000', placement: Placement.Bottom,
        })
      Text('36. THICK+ENABLED + blurStyle(不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#2196F3').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          backgroundBlurStyle: BlurStyle.Thick, placement: Placement.Bottom,
        })
      Text('37. THICK+DISABLED+bgColor+blur(均不生效)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#4CAF50').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          backgroundColor: '#00FF00',
          backgroundBlurStyle: BlurStyle.Regular,
        })

      // === 仅systemMaterial不设置edgeLightMode（默认DISABLED） ===
      Text('— 仅systemMaterial（edgeLightMode默认DISABLED） —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('38. THICK 不设置edgeLightMode(默认DISABLED)')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#CDDC39').fontColor('#333333')
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          placement: Placement.Bottom,
        })
      Text('39. THICK+AUTO+DISTORTION_ENABLED+arrow')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#FFC107').fontColor('#333333')
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          distortionMode: DistortionMode.DISTORTION_ENABLED,
        })
      Text('40. THICK+ENABLED+DISTORTION_AUTO+radius')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#8BC34A').fontColor('#333333')
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuWithResponse(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          distortionMode: DistortionMode.DISTORTION_AUTO,
          borderRadius: 18, placement: Placement.Bottom,
        })

      // === 更多三者组合（THICK+edgeLight+distortion+其他属性） ===
      Text('— THICK+edgeLight+distortion+其他属性 —')
        .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
      Text('41. THICK+AUTO+AUTO+enableArrow+radius')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#F44336').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          distortionMode: DistortionMode.DISTORTION_AUTO,
          enableArrow: true, arrowOffset: 40,
          borderRadius: 18, placement: Placement.Bottom,
        })
      Text('42. THICK+ENABLED+ENABLED+mask+modal')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#E91E63').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindMenu(this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          distortionMode: DistortionMode.DISTORTION_ENABLED,
          mask: true, modalMode: ModalMode.AUTO,
          placement: Placement.Bottom,
        })
      Text('43. THICK+DISABLED+DISABLED+offset')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#9C27B0').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.LongPress, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          distortionMode: DistortionMode.DISTORTION_DISABLED,
          offset: { x: 10, y: 10 },
        })
      Text('44. THICK+AUTO+ENABLED+preview IMAGE')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#673AB7').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.RightClick, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_AUTO,
          distortionMode: DistortionMode.DISTORTION_ENABLED,
          preview: MenuPreviewMode.IMAGE, previewBorderRadius: 12,
        })
      Text('45. THICK+ENABLED+AUTO+gridStyle')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#3F51B5').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByIsShow(this.isShownCombined, this.menuElements, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_ENABLED,
          distortionMode: DistortionMode.DISTORTION_AUTO,
          gridStyle: { count: 4, horizontalSize: 3, position: MenuGridPosition.TOP },
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownCombined = false; },
        })
        .onClick(() => { this.isShownCombined = true; })
      Text('46. THICK+DISABLED+AUTO+colorFilter')
        .fontSize(14).width('85%').height(50)
        .backgroundColor('#009688').fontColor(Color.White)
        .textAlign(TextAlign.Center).borderRadius(8)
        .bindContextMenuByResponseType(this.menuElements, ResponseType.LongPress, {
          systemMaterial: this.matThick,
          edgeLightMode: EdgeLightMode.EDGELIGHT_DISABLED,
          distortionMode: DistortionMode.DISTORTION_AUTO,
          colorFilterEffect: new ColorFilter([
            1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0.6, 0, 0, 0, 0, 0, 1, 0
          ]),
        })

      Button('关闭状态控制菜单')
        .onClick(() => {
          this.isShownAuto = false;
          this.isShownEnabled = false;
          this.isShownDisabled = false;
          this.isShownCombined = false;
        })
    }
    .width('100%')
    }
    .width('100%')
    .height('100%')
  }
}
