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

// 示例17（bindMenu设置下拉菜单外描边样式）：bindMenu设置outlineWidth和outlineColor。
@Entry
@Component
struct DocExample17_Outline {
  @Builder
  MyMenu() {
    Menu() {
      MenuItem({ content: '菜单选项' })
      MenuItem({ content: '菜单选项' })
      MenuItem({ content: '菜单选项' })
    }.width(200)
  }

  build() {
    Column({ space: 50 }) {
      Column() {
        Text('click for Menu')
          .width(200)
          .height(100)
          .textAlign(TextAlign.Center)
          .margin(100)
          .fontSize(30)
          .bindMenu(this.MyMenu,
            {
              outlineWidth: '5vp',
              outlineColor: Color.Blue
            })
      }
      .width('100%')
      .height('100%')
      .backgroundColor('#F0F2F5')
    }
  }
}
