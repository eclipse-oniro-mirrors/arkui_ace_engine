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

// 示例59：bindContextMenuByResponseType 接口示例
// 该接口绑定一个上下文菜单到组件，通过responseType指定触发方式（长按或右键）。
// 支持CustomBuilder和Array<MenuElement>两种内容形式。
// 从API版本26.0.0开始，新增了bindContextMenuByResponseType的接口。
// 仅可在Stage模型下使用。
// 本示例同时展示 ContextMenuOptions 各属性的组合用法。

@Entry
@Component
struct MenuBindContextMenuByResponseTypeExample {
  @State lastAction: string = '等待操作...';
  private iconStr: Resource = $r('app.media.app_icon');

  // 1. CustomBuilder 形式的菜单内容
  @Builder
  MyMenu() {
    Menu() {
      MenuItem({ startIcon: this.iconStr, content: '复制' })
        .onClick(() => { this.lastAction = '复制'; })
      MenuItem({ startIcon: this.iconStr, content: '粘贴' })
        .onClick(() => { this.lastAction = '粘贴'; })
      MenuItem({ startIcon: this.iconStr, content: '剪切' })
        .onClick(() => { this.lastAction = '剪切'; })
    }
    .width(180)
  }

  // 带预览图的 CustomBuilder
  @Builder
  MyMenuWithPreview() {
    Menu() {
      MenuItem({ startIcon: this.iconStr, content: '保存' })
        .onClick(() => { this.lastAction = '保存'; })
      MenuItem({ startIcon: this.iconStr, content: '分享' })
        .onClick(() => { this.lastAction = '分享'; })
      MenuItem({ startIcon: this.iconStr, content: '编辑' })
        .onClick(() => { this.lastAction = '编辑'; })
    }
  }

  // 自定义预览内容
  @Builder
  MyCustomPreview() {
    Column() {
      Image(this.iconStr)
        .width(100)
        .height(100)
        .borderRadius(8)
      Text('预览内容')
        .fontSize(13)
        .margin({ top: 6 })
    }
    .padding(10)
    .backgroundColor('#FFFFFF')
    .borderRadius(12)
  }

  // 2. Array<MenuElement> 形式的菜单内容（固定样式）
  private menuElementList: Array<MenuElement> = [
    { value: '菜单一', icon: this.iconStr, action: () => { this.lastAction = '菜单一'; } },
    { value: '菜单二', icon: this.iconStr, action: () => { this.lastAction = '菜单二'; } },
    { value: '菜单三', icon: this.iconStr, action: () => { this.lastAction = '菜单三'; } },
    { value: '菜单四', icon: this.iconStr, action: () => { this.lastAction = '菜单四'; } },
    { value: '菜单五', icon: this.iconStr, action: () => { this.lastAction = '菜单五'; } },
  ];

  // 栅格菜单元素
  private gridMenuElements: Array<MenuElement> = [
    { value: '复制', icon: this.iconStr, action: () => { this.lastAction = '复制'; } },
    { value: '粘贴', icon: this.iconStr, action: () => { this.lastAction = '粘贴'; } },
    { value: '剪切', icon: this.iconStr, action: () => { this.lastAction = '剪切'; } },
    { value: '删除', icon: this.iconStr, action: () => { this.lastAction = '删除'; } },
    { value: '分享', icon: this.iconStr, action: () => { this.lastAction = '分享'; } },
    { value: '全选', icon: this.iconStr, action: () => { this.lastAction = '全选'; } },
  ];

  build() {
    Scroll() {
    Column({ space: 12 }) {
      Text('bindContextMenuByResponseType 接口示例')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)

      Text('通过responseType指定触发方式（右键/长按），支持CustomBuilder和MenuElement数组。')
        .fontSize(12)
        .fontColor('#666666')
        .width('90%')
        .textAlign(TextAlign.Center)

      Text(`上次操作: ${this.lastAction}`)
        .fontSize(14)
        .fontColor('#FF5722')

      // 1. CustomBuilder + RightClick + enableArrow
      Text('1. Builder + RightClick + arrow')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FF5722')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.MyMenu, ResponseType.RightClick, {
          placement: Placement.Top,
          enableArrow: true,
          arrowOffset: 30,
        })

      // 2. CustomBuilder + LongPress + borderRadius
      Text('2. Builder + LongPress + borderRadius')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#2196F3')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.MyMenu, ResponseType.LongPress, {
          placement: Placement.Bottom,
          enableArrow: false,
          borderRadius: 20,
        })

      // 3. Array<MenuElement> + RightClick
      Text('3. Array + RightClick')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#4CAF50')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.menuElementList, ResponseType.RightClick)

      // 4. Array<MenuElement> + LongPress + placement
      Text('4. Array + LongPress + placement')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#9C27B0')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.menuElementList, ResponseType.LongPress, {
          placement: Placement.BottomLeft,
          enableArrow: true,
        })

      // 5. Builder + RightClick + preview IMAGE
      Text('5. Builder + RightClick + preview IMAGE')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FF9800')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.MyMenuWithPreview, ResponseType.RightClick, {
          placement: Placement.Bottom,
          preview: MenuPreviewMode.IMAGE,
          previewBorderRadius: 12,
        })

      // 6. Builder + LongPress + custom preview + animation
      Text('6. Builder + LongPress + custom preview + animation')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#009688')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.MyMenuWithPreview, ResponseType.LongPress, {
          placement: Placement.Bottom,
          preview: this.MyCustomPreview,
          previewAnimationOptions: {
            scale: [0.7, 1.3]
          },
        })

      // 7. Array + RightClick + gridStyle
      Text('7. Array + RightClick + gridStyle')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#795548')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.gridMenuElements, ResponseType.RightClick, {
          gridStyle: {
            count: 4,
            horizontalSize: 3,
            position: MenuGridPosition.TOP
          },
          placement: Placement.BottomLeft,
        })

      // 8. Array + LongPress + colorFilterEffect
      Text('8. Array + LongPress + colorFilterEffect')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#607D8B')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.menuElementList, ResponseType.LongPress, {
          colorFilterEffect: new ColorFilter([
            0.299, 0.587, 0.114, 0, 0,
            0.299, 0.587, 0.114, 0, 0,
            0.299, 0.587, 0.114, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
        })

      // 9. Builder + RightClick + transition + callbacks
      Text('9. Builder + RightClick + transition + callbacks')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#CDDC39')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.MyMenu, ResponseType.RightClick, {
          placement: Placement.Bottom,
          borderRadius: 16,
          offset: { x: 0, y: 10 },
          mask: true,
          modalMode: ModalMode.AUTO,
          aboutToAppear: () => { console.info('aboutToAppear'); },
          onAppear: () => { console.info('onAppear'); },
          aboutToDisappear: () => { console.info('aboutToDisappear'); },
          onDisappear: () => { console.info('onDisappear'); },
          transition: TransitionEffect.OPACITY.animation({ duration: 300, curve: Curve.EaseInOut }),
        })

      // 10. Array + LongPress + outlineColor + outlineWidth
      Text('10. Array + LongPress + outlineColor/Width')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FFC107')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.menuElementList, ResponseType.LongPress, {
          placement: Placement.BottomLeft,
          enableArrow: true,
          arrowOffset: 40,
          outlineColor: '#2196F3',
          outlineWidth: 2,
          borderRadius: 14,
        })

      // 11. Array + RightClick + gridStyle + colorFilterEffect 组合
      Text('11. Array + RightClick + gridStyle + colorFilter')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#8BC34A')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.gridMenuElements, ResponseType.RightClick, {
          gridStyle: {
            count: 6,
            horizontalSize: 3,
            position: MenuGridPosition.BOTTOM
          },
          colorFilterEffect: new ColorFilter([
            1.2, 0, 0, 0, 0,
            0, 1, 0, 0, 0,
            0, 0, 0.8, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
        })

      // 12. Builder + LongPress + preview NONE + backgroundColor
      Text('12. Builder + LongPress + preview NONE + bgColor')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FFEB3B')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.MyMenu, ResponseType.LongPress, {
          placement: Placement.Bottom,
          preview: MenuPreviewMode.NONE,
          backgroundColor: '#E3F2FD',
          borderRadius: 14,
        })

      // 13. Array + RightClick + backgroundBlurStyle + enableHoverMode
      Text('13. Array + RightClick + blurStyle + hoverMode')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#00BCD4')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.menuElementList, ResponseType.RightClick, {
          placement: Placement.BottomLeft,
          backgroundBlurStyle: BlurStyle.Regular,
          enableHoverMode: true,
          borderRadius: 16,
        })

      // 14. Builder + LongPress + previewAnimation + transition
      Text('14. Builder + LongPress + previewAnim + transition')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#3F51B5')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.MyMenuWithPreview, ResponseType.LongPress, {
          placement: Placement.Bottom,
          preview: MenuPreviewMode.IMAGE,
          previewBorderRadius: 14,
          previewAnimationOptions: {
            scale: [0.7, 1.3]
          },
          transition: TransitionEffect.asymmetric(
            TransitionEffect.OPACITY.animation({ duration: 300, curve: Curve.EaseInOut })
              .combine(TransitionEffect.scale({ x: 0.9, y: 0.9 }).animation({ duration: 300 })),
            TransitionEffect.OPACITY.animation({ duration: 200, curve: Curve.EaseOut })
          ),
        })

      // 15. Array + RightClick + gridStyle + colorFilter + borderRadius 组合
      Text('15. Array + RightClick grid + colorFilter 组合')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FF6F00')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.gridMenuElements, ResponseType.RightClick, {
          gridStyle: { count: 6, horizontalSize: 3, position: MenuGridPosition.TOP },
          colorFilterEffect: new ColorFilter([
            1.2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0.7, 0, 0, 0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
          borderRadius: 16,
        })
    }
    .width('100%')
    }
    .width('100%')
    .height('100%')
  }
}
