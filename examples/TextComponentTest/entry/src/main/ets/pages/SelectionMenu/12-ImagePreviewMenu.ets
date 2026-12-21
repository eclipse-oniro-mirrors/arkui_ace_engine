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

// Text 组件设置图片预览菜单（API 26）：
// 1. Text 内嵌 ImageSpan，长按图片弹出图片预览菜单
// 2. spanType 设置为 TextSpanType.IMAGE，responseType 设置为 TextResponseType.LONG_PRESS
// 3. options 中 menuType 设置为 MenuType.PREVIEW_MENU，previewMenuOptions 开启触感反馈
// 说明：copyOption 为 CopyOptions.None 时图片预览菜单不生效
@Entry
@Component
struct TextImagePreviewMenu {
  @Builder
  previewPanel() {
    Column() {
      Image($r('app.media.startIcon'))
        .width(128)
        .height(128)
        .objectFit(ImageFit.Contain)
    }
    .width(256)
    .backgroundColor('#F0F0F0')
  }

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 图片预览菜单 ----------
        Text('1. 图片预览菜单')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('长按下图中 ImageSpan 区域，弹出图片预览菜单（spanType 为 IMAGE、responseType 为 LONG_PRESS、' +
          'menuType 为 PREVIEW_MENU 同时设置才生效），预览面板由 @Builder 自定义。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column() {
          Text() {
            Span('Hello')
              .fontSize(50)
            ImageSpan($r('app.media.startIcon'))
              .width(30)
              .height(30)
              .verticalAlign(ImageSpanAlignment.FOLLOW_PARAGRAPH)
            Span('World')
          }
          .textVerticalAlign(TextVerticalAlign.CENTER)
          .borderWidth(1)
          .copyOption(CopyOptions.InApp)
          .bindSelectionMenu(TextSpanType.IMAGE, this.previewPanel, TextResponseType.LONG_PRESS, {
            menuType: MenuType.PREVIEW_MENU,
            previewMenuOptions: {
              hapticFeedbackMode: HapticFeedbackMode.ENABLED
            }
          })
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
