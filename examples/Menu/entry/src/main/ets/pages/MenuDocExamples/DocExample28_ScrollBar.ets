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

import { LengthMetrics } from '@kit.ArkUI';

// 补充示例（设置菜单滚动条状态）：bindContextMenu设置scrollBar控制菜单滚动条显示。
// 该API为API 26.0.0新增，文档中无对应示例，此处补充覆盖。
@Entry
@Component
struct DocExample28_ScrollBar {
  @State scrollBarIndex: number = 0

  private scrollBarOptions: Array<BarState | undefined> = [
    undefined,
    BarState.Auto,
    BarState.On,
    BarState.Off,
  ]
  private scrollBarLabels: string[] = [
    '未设置(默认Auto)',
    'BarState.Auto',
    'BarState.On',
    'BarState.Off',
  ]

  @Builder
  LongMenuBuilder() {
    Menu() {
      MenuItemGroup({ header: '滚动菜单测试' }) {
        MenuItem({ content: '菜单项 1' })
        MenuItem({ content: '菜单项 2' })
        MenuItem({ content: '菜单项 3' })
        MenuItem({ content: '菜单项 4' })
        MenuItem({ content: '菜单项 5' })
        MenuItem({ content: '菜单项 6' })
        MenuItem({ content: '菜单项 7' })
        MenuItem({ content: '菜单项 8' })
        MenuItem({ content: '菜单项 9' })
        MenuItem({ content: '菜单项 10' })
        MenuItem({ content: '菜单项 11' })
        MenuItem({ content: '菜单项 12' })
        MenuItem({ content: '菜单项 13' })
        MenuItem({ content: '菜单项 14' })
        MenuItem({ content: '菜单项 15' })
      }
    }
  }

  build() {
    Column({ space: 12 }) {
      Text('设置菜单滚动条状态')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .width('100%')
        .textAlign(TextAlign.Center)

      Text('scrollBar: 控制菜单项超出可视区域时滚动条显示状态 (API 26.0.0)')
        .fontSize(12)
        .fontColor(0x999999)
        .width('100%')
        .textAlign(TextAlign.Center)

      Button(this.scrollBarLabels[this.scrollBarIndex])
        .fontSize(14)
        .margin({ top: 16 })
        .onClick(() => {
          this.scrollBarIndex = (this.scrollBarIndex + 1) % this.scrollBarOptions.length
        })

      Text(`当前值: ${this.scrollBarLabels[this.scrollBarIndex]}`)
        .fontSize(14)
        .margin({ top: 8 })

      Button('长按弹出菜单(多菜单项)')
        .width('80%')
        .backgroundColor('#ff53ecd9')
        .margin({ top: 16 })
        .bindContextMenu(this.LongMenuBuilder, ResponseType.LongPress, {
          placement: Placement.Bottom,
          borderRadius: 12,
          scrollBar: this.scrollBarOptions[this.scrollBarIndex],
        })
    }
    .width('100%')
    .height('100%')
    .justifyContent(FlexAlign.Center)
  }
}
