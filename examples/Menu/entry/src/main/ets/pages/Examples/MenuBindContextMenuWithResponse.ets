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

// 示例60：bindContextMenuWithResponse 接口示例
// builder内部根据响应类型（长按或右键）判断并构建菜单内容。
// 支持CustomBuilderT<ResponseType>和Array<MenuElement>两种内容形式，undefined 表示解绑。
// 从API版本23开始提供，从API版本26.0.0开始支持Array<MenuElement>。
// 仅可在Stage模型下使用。
// 本示例同时展示 ContextMenuOptions 各属性的组合用法。

@Entry
@Component
struct MenuBindContextMenuWithResponseExample {
  @State isMenuBound: boolean = true;
  @State lastAction: string = '等待操作...';
  private iconStr: Resource = $r('app.media.app_icon');

  // 根据 responseType 在 builder 内部动态构建菜单
  @Builder
  MyMenuWithResponse(responseType: ResponseType) {
    Menu() {
      if (responseType === ResponseType.RightClick) {
        MenuItem({ startIcon: this.iconStr, content: '右键-复制' })
          .onClick(() => { this.lastAction = '右键-复制'; })
        MenuItem({ startIcon: this.iconStr, content: '右键-粘贴' })
          .onClick(() => { this.lastAction = '右键-粘贴'; })
        MenuItem({ startIcon: this.iconStr, content: '右键-剪切' })
          .onClick(() => { this.lastAction = '右键-剪切'; })
      }
      if (responseType === ResponseType.LongPress) {
        MenuItem({ startIcon: this.iconStr, content: '长按-分享' })
          .onClick(() => { this.lastAction = '长按-分享'; })
        MenuItem({ startIcon: this.iconStr, content: '长按-收藏' })
          .onClick(() => { this.lastAction = '长按-收藏'; })
        MenuItem({ startIcon: this.iconStr, content: '长按-翻译' })
          .onClick(() => { this.lastAction = '长按-翻译'; })
      }
    }
    .width(180)
  }

  // 带预览图的动态菜单
  @Builder
  MyMenuWithPreview(responseType: ResponseType) {
    Menu() {
      if (responseType === ResponseType.RightClick) {
        MenuItem({ startIcon: this.iconStr, content: '保存图片' })
          .onClick(() => { this.lastAction = '保存图片'; })
        MenuItem({ startIcon: this.iconStr, content: '复制图片' })
          .onClick(() => { this.lastAction = '复制图片'; })
      }
      if (responseType === ResponseType.LongPress) {
        MenuItem({ startIcon: this.iconStr, content: '分享图片' })
          .onClick(() => { this.lastAction = '分享图片'; })
        MenuItem({ startIcon: this.iconStr, content: '编辑图片' })
          .onClick(() => { this.lastAction = '编辑图片'; })
      }
    }
  }

  // 固定样式菜单元素数组
  private menuElementList: Array<MenuElement> = [
    { value: '菜单一', icon: this.iconStr, action: () => { this.lastAction = '菜单一'; } },
    { value: '菜单二', icon: this.iconStr, action: () => { this.lastAction = '菜单二'; } },
    { value: '菜单三', icon: this.iconStr, action: () => { this.lastAction = '菜单三'; } },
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
      Text('bindContextMenuWithResponse 接口示例')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)

      Text('builder内根据responseType动态构建菜单，支持CustomBuilderT、数组、undefined解绑。')
        .fontSize(12)
        .fontColor('#666666')
        .width('90%')
        .textAlign(TextAlign.Center)

      Text(`上次操作: ${this.lastAction}`)
        .fontSize(14)
        .fontColor('#FF5722')

      // 1. CustomBuilderT 形式 - 根据 responseType 动态构建
      Text('1. CustomBuilderT (右键/长按不同菜单)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#FF5722')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.MyMenuWithResponse, {
          placement: Placement.Bottom,
          enableArrow: false,
        })

      // 2. Array<MenuElement> 形式 + enableArrow
      Text('2. Array<MenuElement> + enableArrow')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#2196F3')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.menuElementList, {
          placement: Placement.BottomLeft,
          enableArrow: true,
          arrowOffset: 30,
        })

      // 3. 动态绑定/解绑（undefined 解绑）
      Text(this.isMenuBound ? '3. 菜单已绑定（长按/右键触发）' : '3. 菜单已解绑')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor(this.isMenuBound ? '#4CAF50' : '#9E9E9E')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.isMenuBound ? this.menuElementList : undefined, {
          placement: Placement.Bottom,
        })

      // 4. CustomBuilderT + preview IMAGE
      Text('4. CustomBuilderT + preview IMAGE')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#9C27B0')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.MyMenuWithPreview, {
          placement: Placement.Bottom,
          preview: MenuPreviewMode.IMAGE,
          previewBorderRadius: 12,
        })

      // 5. Array + gridStyle
      Text('5. Array + gridStyle (TOP, count=4)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#FF9800')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.gridMenuElements, {
          gridStyle: {
            count: 4,
            horizontalSize: 3,
            position: MenuGridPosition.TOP
          },
          placement: Placement.BottomLeft,
        })

      // 6. CustomBuilderT + colorFilterEffect
      Text('6. CustomBuilderT + colorFilterEffect (护眼)')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#009688')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.MyMenuWithResponse, {
          placement: Placement.Bottom,
          colorFilterEffect: new ColorFilter([
            1, 0, 0, 0, 0,
            0, 1, 0, 0, 0,
            0, 0, 0.6, 0, 0,
            0, 0, 0, 1, 0
          ]),
        })

      // 7. Array + transition + callbacks
      Text('7. Array + transition + callbacks')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#795548')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.menuElementList, {
          placement: Placement.Bottom,
          borderRadius: 18,
          mask: true,
          modalMode: ModalMode.AUTO,
          aboutToAppear: () => { console.info('aboutToAppear'); },
          onAppear: () => { console.info('onAppear'); },
          aboutToDisappear: () => { console.info('aboutToDisappear'); },
          onDisappear: () => { console.info('onDisappear'); },
          transition: TransitionEffect.asymmetric(
            TransitionEffect.OPACITY.animation({ duration: 300, curve: Curve.EaseInOut })
              .combine(TransitionEffect.scale({ x: 0.9, y: 0.9 }).animation({ duration: 300 })),
            TransitionEffect.OPACITY.animation({ duration: 200, curve: Curve.EaseOut })
          ),
        })

      // 8. Array + gridStyle + colorFilterEffect 组合
      Text('8. Array + gridStyle + colorFilter 组合')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#607D8B')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.gridMenuElements, {
          gridStyle: {
            count: 6,
            horizontalSize: 3,
            position: MenuGridPosition.BOTTOM
          },
          colorFilterEffect: new ColorFilter([
            0.299, 0.587, 0.114, 0, 0,
            0.299, 0.587, 0.114, 0, 0,
            0.299, 0.587, 0.114, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
          borderRadius: 16,
        })

      // 9. CustomBuilderT + preview + previewAnimationOptions
      Text('9. CustomBuilderT + preview + animation')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#CDDC39')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.MyMenuWithPreview, {
          placement: Placement.Bottom,
          preview: MenuPreviewMode.IMAGE,
          previewBorderRadius: 16,
          previewAnimationOptions: {
            scale: [0.8, 1.2]
          },
        })

      // 10. Array + outlineColor + outlineWidth + offset
      Text('10. Array + outlineColor/Width + offset')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#FFC107')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.menuElementList, {
          placement: Placement.Bottom,
          enableArrow: true,
          arrowOffset: 50,
          offset: { x: 10, y: 10 },
          outlineColor: '#FF5722',
          outlineWidth: 2,
          borderRadius: 14,
        })

      // 11. CustomBuilderT + preview NONE + backgroundColor
      Text('11. CustomBuilderT + preview NONE + bgColor')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#FFEB3B')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.MyMenuWithResponse, {
          placement: Placement.Bottom,
          preview: MenuPreviewMode.NONE,
          backgroundColor: '#E8F5E9',
          borderRadius: 14,
        })

      // 12. Array + backgroundBlurStyle + enableHoverMode
      Text('12. Array + blurStyle + hoverMode')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#00BCD4')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.menuElementList, {
          placement: Placement.BottomLeft,
          backgroundBlurStyle: BlurStyle.Regular,
          enableHoverMode: true,
          borderRadius: 16,
        })

      // 13. CustomBuilderT + mask + modalMode + hapticFeedback
      Text('13. CustomBuilderT + mask + modalMode')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#3F51B5')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.MyMenuWithResponse, {
          placement: Placement.Bottom,
          mask: true,
          modalMode: ModalMode.AUTO,
          borderRadius: 18,
          offset: { x: 0, y: 10 },
        })

      // 14. Array + gridStyle + colorFilterEffect + transition 组合
      Text('14. Array + gridStyle + colorFilter + transition')
        .fontSize(14)
        .width('85%')
        .height(55)
        .backgroundColor('#FF6F00')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.gridMenuElements, {
          gridStyle: { count: 4, horizontalSize: 3, position: MenuGridPosition.TOP },
          colorFilterEffect: new ColorFilter([
            1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0.6, 0, 0, 0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
          borderRadius: 16,
          transition: TransitionEffect.OPACITY.animation({ duration: 300, curve: Curve.EaseInOut }),
        })

      Button(this.isMenuBound ? '解除菜单绑定' : '绑定菜单')
        .onClick(() => {
          this.isMenuBound = !this.isMenuBound;
        })
    }
    .width('100%')
    }
    .width('100%')
    .height('100%')
  }
}
