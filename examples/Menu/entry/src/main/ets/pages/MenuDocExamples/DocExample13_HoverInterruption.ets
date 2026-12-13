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

// 示例13（设置一镜到底动效支持抬手打断）：bindContextMenu设置hoverScaleInterruption为true。
@Entry
@Component
struct DocExample13_HoverInterruption {
  private iconStr: ResourceStr = $r('app.media.app_icon');

  @Builder
  MyMenu() {
    Menu() {
      MenuItem({ startIcon: this.iconStr, content: '菜单选项' })
      MenuItem({ startIcon: this.iconStr, content: '菜单选项' })
      MenuItem({ startIcon: this.iconStr, content: '菜单选项' })
    }
  }

  @Builder
  MyPreview() {
    Column() {
      Image($r('app.media.background'))
        .width(300)
        .height(200)
    }
  }

  build() {
    Column({ space: 50 }) {
      Column() {
        Image($r('app.media.background'))
          .width(100)
          .height(100)
          .margin(100)
          .bindContextMenu(this.MyMenu, ResponseType.LongPress,
            {
              preview: this.MyPreview,
              previewAnimationOptions: {
                hoverScale: [1.0, 0.8],
                hoverScaleInterruption: true
              }
            })
          .onClick(() => {
            console.info('trigger onClick')
          })
      }.width('100%')
    }
  }
}
