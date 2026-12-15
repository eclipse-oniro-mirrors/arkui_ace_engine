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

interface DemoItem {
  title: string;
  url: string;
}

@Entry
@Component
struct FormCompositeIndex {
  // 综合用例子导航。
  private items: DemoItem[] = [
    { title: '美学换肤基础用例（全组件默认状态，不设颜色）', url: 'pages/FormComposite/SkinBaseDemo' },
  ];

  build() {
    Column() {
      Text('综合用例')
        .fontSize(22)
        .fontColor(0xFFFFFF)
        .fontWeight(FontWeight.Bold)
        .textAlign(TextAlign.Center)
        .width('100%')
        .height(56)
        .backgroundColor('#2ebd82')
      List({ space: 10 }) {
        ForEach(this.items, (item: DemoItem) => {
          ListItem() {
            Text(item.title)
              .fontSize(16)
              .fontWeight(FontWeight.Bold)
          }
          .width('90%')
          .height(56)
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
