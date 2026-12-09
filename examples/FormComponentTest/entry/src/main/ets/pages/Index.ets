/*
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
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

interface CategoryItem {
  title: string;
  url: string;
}

@Entry
@Component
struct Index {
  // 主导航：导航到各分类文件夹内部的 Index 页。
  // 当前只放开「综合用例」，其余分类文件夹待补充后取消注释即可。
  private items: CategoryItem[] = [
    { title: '综合用例', url: 'pages/FormComposite/Index' },
    // { title: 'Button', url: 'pages/Button/Index' },
    // { title: 'Checkbox', url: 'pages/Checkbox/Index' },
    // { title: 'Radio', url: 'pages/Radio/Index' },
    // { title: 'Toggle', url: 'pages/Toggle/Index' },
    // { title: 'Dialog', url: 'pages/Dialog/Index' },
    // { title: 'TextInput', url: 'pages/TextInput/Index' },
  ];

  build() {
    Column() {
      Text('表单类组件综合测试')
        .fontSize(22)
        .fontColor(0xFFFFFF)
        .fontWeight(FontWeight.Bold)
        .textAlign(TextAlign.Center)
        .width('100%')
        .height(56)
        .backgroundColor('#2ebd82')
      List({ space: 10 }) {
        ForEach(this.items, (item: CategoryItem) => {
          ListItem() {
            Text(item.title)
              .fontSize(16)
              .fontWeight(FontWeight.Bold)
          }
          .width('90%')
          .height(48)
          .backgroundColor('#ff53ecd9')
          .borderRadius(10)
          .onClick(() => {
            router.pushUrl({ url: item.url });
          })
        })
      }
      .alignListItem(ListItemAlign.Center)
      .margin({ top: 10 })
      .width('100%')
      .layoutWeight(1)
    }
    .width('100%')
    .height('100%')
  }
}
