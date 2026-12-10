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

import router from '@ohos.router';
import { NavList, NavListItem } from '../../utils/navigationList'

interface MenuMaterialItem {
  name: string;
  url: string;
}

@Builder
export function SelectMenuMaterialIndexBuilder(name: string, param: Object) {
  SelectMenuMaterialIndex()
}

@Entry
@Component
struct SelectMenuMaterialIndex {
  pathStack: NavPathStack = new NavPathStack()
  private items: MenuMaterialItem[] = [
    { name: 'menuSystemMaterial 菜单系统材质', url: 'pages/components/menuMaterial/SelectMenuSystemMaterialDemo' },
    { name: 'menuDistortionMode 菜单扭曲模式', url: 'pages/components/menuMaterial/SelectMenuDistortionModeDemo' },
    { name: 'menuEdgeLightMode 菜单边缘光效', url: 'pages/components/menuMaterial/SelectMenuEdgeLightModeDemo' },
  ]

  build() {
    NavDestination() {
      Column() {
        Text('Select 菜单材质示例')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 12, bottom: 12 })
        List({ space: '10vp' }) {
          ForEach(this.items, (item: MenuMaterialItem) => {
            ListItem() {
              Text(item.name)
                .fontSize(16)
                .fontWeight(FontWeight.Bold)
            }
            .width('90%')
            .height('40vp')
            .backgroundColor('#ff53ecd9')
            .borderRadius(10)
            .onClick(() => {
              router.pushUrl({ url: item.url })
            })
          })
        }
        .alignListItem(ListItemAlign.Center)
        .width('100%')
        .height('80%')
      }
      .width('100%')
      .height('100%')
    }
    .title('Select菜单材质')
    .onBackPressed(() => {
      this.pathStack.pop()
      return true
    })
    .onReady((context: NavDestinationContext) => {
      this.pathStack = context.pathStack;
    })
  }
}
