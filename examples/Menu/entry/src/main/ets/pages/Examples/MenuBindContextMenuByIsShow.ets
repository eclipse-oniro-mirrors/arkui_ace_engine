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

// 示例58：bindContextMenuByIsShow 接口示例
// 该接口绑定一个上下文菜单到组件，菜单的显示与否由isShow参数控制。
// 支持CustomBuilder和Array<MenuElement>两种内容形式。
// 从API版本26.0.0开始，新增了bindContextMenuByIsShow的接口。
// 仅可在Stage模型下使用。
// 本示例同时展示 ContextMenuOptions 各属性的组合用法。

@Entry
@Component
struct MenuBindContextMenuByIsShowExample {
  @State isShown: boolean = false;
  @State isShownArray: boolean = false;
  @State isShownWithOptions: boolean = false;
  @State isShownPreview: boolean = false;
  @State isShownTransition: boolean = false;
  @State isShownPlacement: boolean = false;
  @State isShownMask: boolean = false;
  @State isShownGrid: boolean = false;
  @State isShownColorFilter: boolean = false;
  @State lastAction: string = '等待操作...';
  private iconStr: Resource = $r('app.media.app_icon');

  // 1. CustomBuilder 形式的菜单内容
  @Builder
  MyMenu() {
    Menu() {
      MenuItem({ startIcon: this.iconStr, content: '复制' })
        .onClick(() => { this.lastAction = '复制'; this.isShown = false; })
      MenuItem({ startIcon: this.iconStr, content: '粘贴' })
        .onClick(() => { this.lastAction = '粘贴'; this.isShown = false; })
      MenuItem({ startIcon: this.iconStr, content: '剪切' })
        .onClick(() => { this.lastAction = '剪切'; this.isShown = false; })
    }
    .width(180)
  }

  // 带预览图的 CustomBuilder
  @Builder
  MyMenuWithPreview() {
    Menu() {
      MenuItem({ startIcon: this.iconStr, content: '保存图片' })
        .onClick(() => { this.lastAction = '保存图片'; this.isShownPreview = false; })
      MenuItem({ startIcon: this.iconStr, content: '分享图片' })
        .onClick(() => { this.lastAction = '分享图片'; this.isShownPreview = false; })
      MenuItem({ startIcon: this.iconStr, content: '编辑图片' })
        .onClick(() => { this.lastAction = '编辑图片'; this.isShownPreview = false; })
    }
  }

  // 自定义预览内容
  @Builder
  MyCustomPreview() {
    Column() {
      Image(this.iconStr)
        .width(120)
        .height(120)
        .borderRadius(8)
      Text('自定义预览')
        .fontSize(14)
        .margin({ top: 8 })
    }
    .padding(12)
    .backgroundColor('#FFFFFF')
    .borderRadius(12)
  }
  // 2. Array<MenuElement> 形式的菜单内容（固定样式）
  private menuElementList: Array<MenuElement> = [
    { value: '菜单一', icon: this.iconStr,
      action: () => { this.lastAction = '菜单一'; this.isShownArray = false; } },
    { value: '菜单二', icon: this.iconStr,
      action: () => { this.lastAction = '菜单二'; this.isShownArray = false; } },
    { value: '菜单三', icon: this.iconStr,
      action: () => { this.lastAction = '菜单三'; this.isShownArray = false; } },
    { value: '菜单四', icon: this.iconStr,
      action: () => { this.lastAction = '菜单四'; this.isShownArray = false; } },
    { value: '菜单五', icon: this.iconStr,
      action: () => { this.lastAction = '菜单五'; this.isShownArray = false; } },
  ];

  // 栅格菜单元素
  private gridMenuElements: Array<MenuElement> = [
    { value: '复制', icon: this.iconStr, action: () => { this.lastAction = '复制'; } },
    { value: '粘贴', icon: this.iconStr, action: () => { this.lastAction = '粘贴'; } },
    { value: '剪切', icon: this.iconStr, action: () => { this.lastAction = '剪切'; } },
    { value: '删除', icon: this.iconStr, action: () => { this.lastAction = '删除'; } },
    { value: '分享', icon: this.iconStr, action: () => { this.lastAction = '分享'; } },
    { value: '收藏', icon: this.iconStr, action: () => { this.lastAction = '收藏'; } },
  ];
  build() {
    Scroll() {
    Column({ space: 12 }) {
      Text('bindContextMenuByIsShow 接口示例')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)

      Text('通过isShow状态变量控制菜单显示/隐藏，支持CustomBuilder和MenuElement数组。')
        .fontSize(12)
        .fontColor('#666666')
        .width('90%')
        .textAlign(TextAlign.Center)

      Text(`上次操作: ${this.lastAction}`)
        .fontSize(14)
        .fontColor('#FF5722')

      // 1. CustomBuilder 形式 + 基础配置
      Text('1. CustomBuilder + enableArrow')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FF5722')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShown, this.MyMenu, {
          placement: Placement.BottomLeft,
          enableArrow: true,
          onWillDisappear: () => { this.isShown = false; },
        })
        .onClick(() => { this.isShown = true; })

      // 2. Array<MenuElement> 形式
      Text('2. MenuElement 数组')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#2196F3')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownArray, this.menuElementList, {
          placement: Placement.BottomLeft,
          onWillDisappear: () => { this.isShownArray = false; },
        })
        .onClick(() => { this.isShownArray = true; })

      // 3. 完整回调 + 圆角配置
      Text('3. 完整回调 + borderRadius')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#4CAF50')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownWithOptions, this.menuElementList, {
          placement: Placement.Bottom,
          enableArrow: true,
          arrowOffset: 30,
          borderRadius: 20,
          offset: { x: 0, y: 10 },
          aboutToAppear: () => { console.info('aboutToAppear'); },
          onAppear: () => { console.info('onAppear'); },
          aboutToDisappear: () => { console.info('aboutToDisappear'); },
          onWillDisappear: () => { this.isShownWithOptions = false; },
        })
        .onClick(() => { this.isShownWithOptions = true; })

      // 4. 预览模式 - IMAGE
      Text('4. preview IMAGE + previewBorderRadius')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#9C27B0')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownPreview, this.MyMenuWithPreview, {
          placement: Placement.Bottom,
          preview: MenuPreviewMode.IMAGE,
          previewBorderRadius: 12,
          onWillDisappear: () => { this.isShownPreview = false; },
        })
        .onClick(() => { this.isShownPreview = true; })

      // 5. 预览模式 - 自定义 Builder + previewAnimationOptions
      Text('5. preview CustomBuilder + previewAnimation')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FF9800')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownTransition, this.MyMenuWithPreview, {
          placement: Placement.Bottom,
          preview: this.MyCustomPreview,
          previewAnimationOptions: {
            scale: [0.8, 1.2]
          },
          transition: TransitionEffect.asymmetric(
            TransitionEffect.OPACITY.animation({ duration: 300, curve: Curve.EaseInOut })
              .combine(TransitionEffect.scale({ x: 0.8, y: 0.8 }).animation({ duration: 300 })),
            TransitionEffect.OPACITY.animation({ duration: 200, curve: Curve.EaseOut })
          ),
          onWillDisappear: () => { this.isShownTransition = false; },
        })
        .onClick(() => { this.isShownTransition = true; })

      // 6. 不同 placement + offset
      Text('6. placement TopRight + offset')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#009688')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownPlacement, this.menuElementList, {
          placement: Placement.TopRight,
          enableArrow: true,
          arrowOffset: 20,
          offset: { x: 10, y: 10 },
          onWillDisappear: () => { this.isShownPlacement = false; },
        })
        .onClick(() => { this.isShownPlacement = true; })

      // 7. mask + modalMode
      Text('7. mask true + modalMode')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#795548')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownMask, this.menuElementList, {
          placement: Placement.Bottom,
          mask: true,
          modalMode: ModalMode.AUTO,
          borderRadius: 16,
          onWillDisappear: () => { this.isShownMask = false; },
        })
        .onClick(() => { this.isShownMask = true; })

      // 8. gridStyle + colorFilterEffect 组合
      Text('8. gridStyle + colorFilterEffect 组合')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#607D8B')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownGrid, this.gridMenuElements, {
          gridStyle: {
            count: 4,
            horizontalSize: 3,
            position: MenuGridPosition.TOP
          },
          colorFilterEffect: new ColorFilter([
            1, 0, 0, 0, 0,
            0, 1, 0, 0, 0,
            0, 0, 0.7, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.BottomLeft,
          borderRadius: 16,
          onWillDisappear: () => { this.isShownGrid = false; },
        })
        .onClick(() => { this.isShownGrid = true; })

      // 9. outlineColor + outlineWidth
      Text('9. outlineColor + outlineWidth')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#CDDC39')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownColorFilter, this.menuElementList, {
          placement: Placement.Bottom,
          enableArrow: true,
          outlineColor: '#FF0000',
          outlineWidth: 2,
          borderRadius: 12,
          onWillDisappear: () => { this.isShownColorFilter = false; },
        })
        .onClick(() => { this.isShownColorFilter = true; })

      // 10. preview NONE + backgroundColor
      Text('10. preview NONE + backgroundColor')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FFEB3B')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownWithOptions, this.menuElementList, {
          placement: Placement.Bottom,
          preview: MenuPreviewMode.NONE,
          backgroundColor: '#FFF8E1',
          borderRadius: 14,
          onWillDisappear: () => { this.isShownWithOptions = false; },
        })
        .onClick(() => { this.isShownWithOptions = true; })

      // 11. backgroundBlurStyle + enableHoverMode
      Text('11. backgroundBlurStyle + enableHoverMode')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#00BCD4')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownArray, this.menuElementList, {
          placement: Placement.BottomLeft,
          backgroundBlurStyle: BlurStyle.Regular,
          enableHoverMode: true,
          borderRadius: 16,
          onWillDisappear: () => { this.isShownArray = false; },
        })
        .onClick(() => { this.isShownArray = true; })

      // 12. gridStyle BOTTOM + transition 组合
      Text('12. gridStyle BOTTOM + transition')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#3F51B5')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownGrid, this.gridMenuElements, {
          gridStyle: {
            count: 6,
            horizontalSize: 3,
            position: MenuGridPosition.BOTTOM
          },
          placement: Placement.Bottom,
          borderRadius: 18,
          transition: TransitionEffect.OPACITY.animation({ duration: 300, curve: Curve.EaseInOut }),
          onWillDisappear: () => { this.isShownGrid = false; },
        })
        .onClick(() => { this.isShownGrid = true; })

      // 13. gridStyle + colorFilterEffect + preview IMAGE 组合
      Text('13. gridStyle + colorFilter + preview IMAGE')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FF6F00')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownWithOptions, this.gridMenuElements, {
          gridStyle: { count: 4, horizontalSize: 3, position: MenuGridPosition.TOP },
          colorFilterEffect: new ColorFilter([
            1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0.6, 0, 0, 0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
          borderRadius: 16,
          onWillDisappear: () => { this.isShownWithOptions = false; },
        })
        .onClick(() => { this.isShownWithOptions = true; })

      Button('关闭所有菜单')
        .onClick(() => {
          this.isShown = false;
          this.isShownArray = false;
          this.isShownWithOptions = false;
          this.isShownPreview = false;
          this.isShownTransition = false;
          this.isShownPlacement = false;
          this.isShownMask = false;
          this.isShownGrid = false;
          this.isShownColorFilter = false;
        })
    }
    .width('100%')
    }
    .width('100%')
    .height('100%')
  }
}
