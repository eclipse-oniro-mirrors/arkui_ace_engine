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

// 示例57：设置菜单颜色滤镜效果（colorFilterEffect）
// 通过4x5颜色矩阵对菜单像素进行颜色变换，实现护眼模式、色温调节等视觉效果。
// 从API版本26.1.0开始，在ContextMenuOptions中新增了colorFilterEffect属性。
// 未设置或设置为undefined时，不生效。
@Entry
@Component
struct MenuColorFilterEffectExample {
  @State isShown: boolean = false;
  @State isShownByResp: boolean = false;
  @State isShownWithResp: boolean = false;
  private iconStr: Resource = $r('app.media.app_icon');

  @Builder
  MyMenu() {
    Menu() {
      MenuItem({ startIcon: this.iconStr, content: '复制' })
      MenuItem({ startIcon: this.iconStr, content: '粘贴' })
      MenuItem({ startIcon: this.iconStr, content: '剪切' })
    }
    .width(180)
  }
  @Builder
  MyMenu2() {
    Menu() {
      MenuItem({ startIcon: this.iconStr, content: '菜单选项' })
      MenuItem({ startIcon: this.iconStr, content: '菜单选项' })
      MenuItem({ startIcon: this.iconStr, content: '菜单选项' })
    }
  }
  // 菜单元素数组（固定样式，用于 gridStyle 组合测试）
  private menuElementList: Array<MenuElement> = [
    { value: '复制', icon: this.iconStr, action: () => { console.info('复制'); } },
    { value: '粘贴', icon: this.iconStr, action: () => { console.info('粘贴'); } },
    { value: '剪切', icon: this.iconStr, action: () => { console.info('剪切'); } },
    { value: '删除', icon: this.iconStr, action: () => { console.info('删除'); } },
  ];

  build() {
    Scroll() {
    Column({ space: 12 }) {
      Text('菜单颜色滤镜 colorFilterEffect 示例')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)

      Text('通过4x5颜色矩阵变换菜单像素，实现护眼、色温调节、灰度、反色等效果。')
        .fontSize(12)
        .fontColor('#666666')
        .width('90%')
        .textAlign(TextAlign.Center)

      // 1. bindMenu + colorFilterEffect（降低蓝色分量实现护眼模式）
      Text('1. bindMenu 护眼模式（降蓝）')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FF5722')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindMenu(this.MyMenu, {
          colorFilterEffect: new ColorFilter([
            1, 0, 0, 0, 0,
            0, 1, 0, 0, 0,
            0, 0, 0.6, 0, 0,
            0, 0, 0, 1, 0
          ])
        })

      // 2. bindContextMenu + colorFilterEffect（提高红色分量为暖色温）
      Text('2. bindContextMenu 暖色温（增红降蓝）')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#2196F3')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenu(this.MyMenu2, ResponseType.LongPress, {
          colorFilterEffect: new ColorFilter([
            1.2, 0, 0, 0, 0,
            0, 1, 0, 0, 0,
            0, 0, 0.8, 0, 0,
            0, 0, 0, 1, 0
          ])
        })

      // 3. bindContextMenu(isShown) + colorFilterEffect（灰度滤镜）
      Text('3. bindContextMenu(isShown) 灰度滤镜')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#4CAF50')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenu(this.isShown, this.MyMenu2, {
          colorFilterEffect: new ColorFilter([
            0.299, 0.587, 0.114, 0, 0,
            0.299, 0.587, 0.114, 0, 0,
            0.299, 0.587, 0.114, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
          onDisappear: () => { this.isShown = false; },
        })
        .onClick(() => { this.isShown = true; })

      // 4. bindContextMenuByIsShow + colorFilterEffect（冷色温，增蓝降红）
      Text('4. bindContextMenuByIsShow 冷色温（增蓝降红）')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#9C27B0')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShown, this.MyMenu, {
          colorFilterEffect: new ColorFilter([
            0.8, 0, 0, 0, 0,
            0, 1, 0, 0, 0,
            0, 0, 1.2, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.BottomLeft,
          onWillDisappear: () => {
            this.isShown = false;
          },
        })
        .onClick(() => {
          this.isShown = true;
        })

      // 5. bindContextMenuByResponseType + colorFilterEffect（反色滤镜）
      Text('5. bindContextMenuByResponseType 反色滤镜')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FF9800')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByResponseType(this.menuElementList, ResponseType.RightClick, {
          colorFilterEffect: new ColorFilter([
            -1, 0, 0, 0, 1,
            0, -1, 0, 0, 1,
            0, 0, -1, 0, 1,
            0, 0, 0, 1, 0
          ])
        })

      // 6. bindContextMenuWithResponse + colorFilterEffect（怀旧/复古效果）
      Text('6. bindContextMenuWithResponse 怀旧复古')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#009688')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.menuElementList, {
          colorFilterEffect: new ColorFilter([
            0.393, 0.769, 0.189, 0, 0,
            0.349, 0.686, 0.168, 0, 0,
            0.272, 0.534, 0.131, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
        })

      // 7. bindMenu + colorFilterEffect（高对比度）
      Text('7. bindMenu 高对比度')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#795548')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindMenu(this.menuElementList, {
          colorFilterEffect: new ColorFilter([
            1.5, 0, 0, 0, -0.25,
            0, 1.5, 0, 0, -0.25,
            0, 0, 1.5, 0, -0.25,
            0, 0, 0, 1, 0
          ])
        })

      // 8. bindContextMenu + colorFilterEffect（亮度提升 + 圆角 + 箭头）
      Text('8. bindContextMenu 亮度提升 + borderRadius + arrow')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#607D8B')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenu(this.MyMenu2, ResponseType.RightClick, {
          colorFilterEffect: new ColorFilter([
            1, 0, 0, 0, 0.1,
            0, 1, 0, 0, 0.1,
            0, 0, 1, 0, 0.1,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
          enableArrow: true,
          arrowOffset: 40,
          borderRadius: 20,
        })

      // 9. bindContextMenuByIsShow + colorFilterEffect + gridStyle（组合）
      Text('9. bindContextMenuByIsShow colorFilter + gridStyle')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#CDDC39')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownByResp, this.menuElementList, {
          colorFilterEffect: new ColorFilter([
            0.8, 0, 0, 0, 0.05,
            0, 0.9, 0, 0, 0.05,
            0, 0, 0.7, 0, 0.05,
            0, 0, 0, 1, 0
          ]),
          gridStyle: {
            count: 4,
            horizontalSize: 3,
            position: MenuGridPosition.TOP
          },
          placement: Placement.BottomLeft,
          onWillDisappear: () => {
            this.isShownByResp = false;
          },
        })
        .onClick(() => {
          this.isShownByResp = true;
        })

      // 10. bindContextMenuWithResponse + colorFilterEffect + transition
      Text('10. bindContextMenuWithResponse colorFilter + transition')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FFC107')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.menuElementList, {
          colorFilterEffect: new ColorFilter([
            1.1, 0, 0, 0, 0,
            0, 0.95, 0, 0, 0,
            0, 0, 0.85, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
          borderRadius: 16,
          transition: TransitionEffect.OPACITY.animation({ duration: 300, curve: Curve.EaseInOut }),
        })

      // 11. bindMenu + colorFilterEffect（饱和度降低/去色）
      Text('11. bindMenu 低饱和度')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#8BC34A')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindMenu(this.MyMenu, {
          colorFilterEffect: new ColorFilter([
            0.7, 0.3, 0, 0, 0,
            0.3, 0.7, 0, 0, 0,
            0, 0.3, 0.7, 0, 0,
            0, 0, 0, 1, 0
          ])
        })

      // 12. bindContextMenu + colorFilterEffect（自定义偏色：偏紫色调）
      Text('12. bindContextMenu 偏紫色调')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#673AB7')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenu(this.MyMenu, ResponseType.LongPress, {
          colorFilterEffect: new ColorFilter([
            1, 0, 0.1, 0, 0,
            0, 0.9, 0.1, 0, 0,
            0, 0, 1.1, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.BottomLeft,
          enableArrow: true,
          borderRadius: 12,
        })

      // 13. bindMenu + colorFilterEffect（黑白二值化效果）
      Text('13. bindMenu 黑白二值化')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#000000')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindMenu(this.menuElementList, {
          colorFilterEffect: new ColorFilter([
            1.5, 1.5, 1.5, 0, -1,
            1.5, 1.5, 1.5, 0, -1,
            1.5, 1.5, 1.5, 0, -1,
            0, 0, 0, 1, 0
          ])
        })
      // 14. bindContextMenuByIsShow + colorFilterEffect（高饱和度 + 箭头）
      Text('14. bindContextMenuByIsShow 高饱和度 + arrow')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#E91E63')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuByIsShow(this.isShownWithResp, this.MyMenu, {
          colorFilterEffect: new ColorFilter([
            1.4, -0.2, -0.2, 0, 0,
            -0.2, 1.4, -0.2, 0, 0,
            -0.2, -0.2, 1.4, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
          enableArrow: true,
          arrowOffset: 40,
          borderRadius: 18,
          onWillDisappear: () => { this.isShownWithResp = false; },
        })
        .onClick(() => { this.isShownWithResp = true; })
      // 15. bindContextMenuWithResponse + colorFilterEffect（棕褐色调/复古）
      Text('15. bindContextMenuWithResponse 棕褐色调')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#FFC107')
        .fontColor('#333333')
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindContextMenuWithResponse(this.menuElementList, {
          colorFilterEffect: new ColorFilter([
            0.393, 0.769, 0.189, 0, 0,
            0.349, 0.686, 0.168, 0, 0.05,
            0.272, 0.534, 0.131, 0, 0,
            0, 0, 0, 1, 0
          ]),
          placement: Placement.Bottom,
          borderRadius: 16,
        })
      // 16. bindMenu + colorFilterEffect（亮度降低/暗化）
      Text('16. bindMenu 暗化（亮度降低）')
        .fontSize(14)
        .width('85%')
        .height(50)
        .backgroundColor('#37474F')
        .fontColor(Color.White)
        .textAlign(TextAlign.Center)
        .borderRadius(8)
        .bindMenu(this.MyMenu, {
          colorFilterEffect: new ColorFilter([
            0.6, 0, 0, 0, 0, 0, 0.6, 0, 0, 0, 0, 0, 0.6, 0, 0, 0, 0, 0, 1, 0
          ])
        })

      Button('关闭状态控制菜单')
        .onClick(() => {
          this.isShown = false;
          this.isShownByResp = false;
          this.isShownWithResp = false;
        })
    }
    .width('100%')
    }
    .width('100%')
    .height('100%')
  }
}
