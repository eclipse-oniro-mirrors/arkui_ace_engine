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

// Text 组件同一文本绑定多种触发方式的自定义选择菜单：
// 1. 同一 Text 分别绑定 RIGHT_CLICK（剪切/复制/粘贴）、LONG_PRESS（自定义项）、SELECT（分享/搜索）三种触发方式
// 2. TextSpanType.DEFAULT + TextResponseType.DEFAULT：未注册具体类型组合时的兜底菜单，右键、长按、拖选均触发
// 说明：菜单匹配顺序为先查具体的 (spanType, responseType) 组合，再回落到 DEFAULT 组合
@Entry
@Component
struct TextMultiResponseTypes {
  @Builder
  rightClickMenu() {
    Menu() {
      MenuItem({ startIcon: $r('app.media.startIcon'), content: '右键：剪切' })
      MenuItem({ startIcon: $r('app.media.startIcon'), content: '右键：复制' })
      MenuItem({ startIcon: $r('app.media.startIcon'), content: '右键：粘贴' })
    }
  }

  @Builder
  longPressMenu() {
    Menu() {
      MenuItem({ startIcon: $r('app.media.startIcon'), content: '长按：自定义项一' })
      MenuItem({ startIcon: $r('app.media.startIcon'), content: '长按：自定义项二' })
    }
  }

  @Builder
  selectMenu() {
    Menu() {
      MenuItem({ startIcon: $r('app.media.startIcon'), content: '拖选：分享' })
      MenuItem({ startIcon: $r('app.media.startIcon'), content: '拖选：搜索' })
    }
  }

  @Builder
  defaultMenu() {
    Menu() {
      MenuItem({ startIcon: $r('app.media.startIcon'), content: '默认兜底菜单项' })
    }
  }

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 三种触发方式各配不同菜单 ----------
        Text('1. 三种触发方式各配不同菜单')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('同一 Text 组件多次调用 bindSelectionMenu：右键弹出剪切/复制/粘贴菜单，' +
          '长按弹出自定义菜单，鼠标拖选弹出分享/搜索菜单。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column() {
          Text('右键弹出剪切复制粘贴菜单，长按弹出自定义菜单，鼠标拖选弹出分享搜索菜单。')
            .fontSize(16)
            .copyOption(CopyOptions.InApp)
            .bindSelectionMenu(TextSpanType.TEXT, this.rightClickMenu, TextResponseType.RIGHT_CLICK)
            .bindSelectionMenu(TextSpanType.TEXT, this.longPressMenu, TextResponseType.LONG_PRESS)
            .bindSelectionMenu(TextSpanType.TEXT, this.selectMenu, TextResponseType.SELECT)
        }
        .backgroundColor('#FFFFFF')
        .borderRadius(8)
        .width('100%')
        .padding(15)

        // ---------- 2. DEFAULT 兜底菜单 ----------
        Text('2. DEFAULT 兜底菜单')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('只注册 TextSpanType.DEFAULT + TextResponseType.DEFAULT 组合时，右键、长按、拖选均弹出同一个兜底菜单。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column() {
          Text('只注册 DEFAULT 类型：右键、长按、拖选均弹出同一个兜底菜单。')
            .fontSize(16)
            .copyOption(CopyOptions.InApp)
            .bindSelectionMenu(TextSpanType.DEFAULT, this.defaultMenu, TextResponseType.DEFAULT)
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
