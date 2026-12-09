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

// 示例21（设置菜单相对于绑定组件左上角的弹出位置）：bindContextMenu设置anchorPosition控制弹出位置。
@Entry
@Component
struct DocExample21_AnchorPosition {
  private iconStr: ResourceStr = $r('app.media.startIcon');
  @State isShown: boolean = false;

  @Builder
  MyMenu() {
    Menu() {
      MenuItem({ startIcon: this.iconStr, content: '菜单选项' })
      MenuItem({ startIcon: this.iconStr, content: '菜单选项' })
      MenuItem({ startIcon: this.iconStr, content: '菜单选项' })
    }
  }

  @State menuAnchorPositionIndex: number = 0;
  private menuAnchorPositionArray: Array<Position> = new Array<Position>(
    { x: 0, y: 0 },
    { x: 150, y: 0 },
    { x: 0, y: 150 },
    { x: 150, y: 150 },
  );

  build() {
    Column({ space: 50 }) {
      Column() {
        Text('Test Menu AnchorPosition')
          .width(500)
          .height(100)
          .textAlign(TextAlign.Center)
          .margin(100)
          .fontSize(30)
          .bindContextMenu(this.isShown, this.MyMenu,
            {
              anchorPosition: this.menuAnchorPositionArray[this.menuAnchorPositionIndex],
              aboutToDisappear: () => {
                this.isShown = false;
              }
            })
        Button('click')
          .margin(5)
          .onClick(() => {
            this.isShown = true;
          })

        Button('AnchorPosition change')
          .margin(5)
          .onClick(() => {
            this.menuAnchorPositionIndex++;
            if (this.menuAnchorPositionIndex >= this.menuAnchorPositionArray.length) {
              this.menuAnchorPositionIndex = 0;
            }
          })
        Text('Current x: ' + this.menuAnchorPositionArray[this.menuAnchorPositionIndex]?.x +
          ' , y: ' + this.menuAnchorPositionArray[this.menuAnchorPositionIndex]?.y)
      }.width('100%')
    }
  }
}
