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
import { router } from '@kit.ArkUI';

interface ListItemCategory {
  title: string;
  url: string;
}

@Entry
@Component
struct CenterLargeIndex {
  private items: ListItemCategory[] = [
    { title: 'CenterLarge基础显示', url: 'pages/centerLargeExamples/Example1' },
    { title: 'CenterLarge设置backgroundColor背板颜色', url: 'pages/centerLargeExamples/Example2' },
    { title: 'CenterLarge生命周期回调', url: 'pages/centerLargeExamples/Example3' },
    { title: 'CenterLarge shouldDismiss交互式关闭', url: 'pages/centerLargeExamples/Example4' },
    { title: 'CenterLarge onWillDismiss关闭原因拦截', url: 'pages/centerLargeExamples/Example5' },
    { title: 'CenterLarge onTypeDidChange回调验证', url: 'pages/centerLargeExamples/Example6' },
    { title: 'CenterLarge blurStyle模糊背景', url: 'pages/centerLargeExamples/Example7' },
    { title: 'CenterLarge动态切换preferType场景', url: 'pages/centerLargeExamples/Example8' },
    { title: 'CenterLarge与智感握姿adaptToHandedness', url: 'pages/centerLargeExamples/Example9' },
    { title: 'CenterLarge综合示例_多接口组合', url: 'pages/centerLargeExamples/Example10' },
    { title: 'CenterLarge与title/shadow/border属性组合', url: 'pages/centerLargeExamples/Example11' },
    { title: 'CenterLarge与width自定义宽度组合', url: 'pages/centerLargeExamples/Example12' },
  ];

  build() {
    Column() {
      Text('CenterLarge 居中大尺寸模态示例')
        .fontSize(22)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 20, bottom: 10 })

      List({ space: 10 }) {
        ForEach(this.items, (item: ListItemCategory) => {
          ListItem() {
            Text(item.title)
              .fontSize(16)
              .fontWeight(FontWeight.Medium)
              .width('100%')
              .padding(12)
          }
          .backgroundColor('#ff53ecd9')
          .borderRadius(10)
          .width('90%')
          .onClick(() => {
            router.pushUrl({ url: item.url })
          })
        })
      }
      .alignListItem(ListItemAlign.Center)
      .width('100%')
      .height('85%')
    }
    .width('100%')
    .height('100%')
    .backgroundColor(Color.White)
  }
}
