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

// 补充示例（设置菜单颜色模式）：bindContextMenu设置colorMode控制菜单深浅色模式。
// 该API为API 26.0.0新增，文档中无对应示例，此处补充覆盖。
@Entry
@Component
struct DocExample29_ColorMode {
  @State colorModeIndex: number = 1

  private colorModeOptions: Array<AnchoredColorMode | undefined> = [
    AnchoredColorMode.FOLLOW_SYSTEM,
    AnchoredColorMode.FOLLOW_TARGET,
    undefined,
  ]
  private colorModeLabels: string[] = [
    'FOLLOW_SYSTEM',
    'FOLLOW_TARGET (默认)',
    '未设置',
  ]

  @Builder
  MenuBuilder() {
    Menu() {
      MenuItemGroup({ header: '颜色模式测试' }) {
        MenuItem({ content: '复制', labelInfo: 'Ctrl+C' })
        MenuItem({ content: '粘贴', labelInfo: 'Ctrl+V' })
        MenuItem({ content: '剪切', labelInfo: 'Ctrl+X' })
        MenuItem({ content: '全选', labelInfo: 'Ctrl+A' })
      }
      MenuItemGroup({ header: '更多操作' }) {
        MenuItem({ content: '分享' })
        MenuItem({ content: '删除' })
      }
    }
  }

  build() {
    Column({ space: 12 }) {
      Text('设置菜单颜色模式')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .width('100%')
        .textAlign(TextAlign.Center)

      Text('colorMode / AnchoredColorMode (API 26.0.0)')
        .fontSize(12)
        .fontColor(0x999999)
        .width('100%')
        .textAlign(TextAlign.Center)

      Text('FOLLOW_TARGET: 菜单颜色模式跟随绑定目标组件\nFOLLOW_SYSTEM: 菜单颜色模式跟随系统深浅色配置')
        .fontSize(12)
        .fontColor(0x666666)
        .margin({ top: 16 })

      Button(this.colorModeLabels[this.colorModeIndex])
        .fontSize(14)
        .margin({ top: 16 })
        .onClick(() => {
          this.colorModeIndex = (this.colorModeIndex + 1) % this.colorModeOptions.length
        })

      Text(`当前值: ${this.colorModeLabels[this.colorModeIndex]}`)
        .fontSize(14)
        .margin({ top: 8 })

      Button('长按弹出菜单(验证colorMode)')
        .width('80%')
        .backgroundColor('#ff53ecd9')
        .margin({ top: 16 })
        .bindContextMenu(this.MenuBuilder, ResponseType.LongPress, {
          placement: Placement.Bottom,
          borderRadius: 12,
          enableArrow: true,
          colorMode: this.colorModeOptions[this.colorModeIndex],
        })

      Button('右键弹出菜单(验证colorMode)')
        .width('80%')
        .backgroundColor('#ff53ecd9')
        .margin({ top: 8 })
        .bindContextMenu(this.MenuBuilder, ResponseType.RightClick, {
          placement: Placement.Right,
          enableArrow: true,
          borderRadius: 12,
          colorMode: this.colorModeOptions[this.colorModeIndex],
        })
    }
    .width('100%')
    .height('100%')
    .justifyContent(FlexAlign.Center)
  }
}
