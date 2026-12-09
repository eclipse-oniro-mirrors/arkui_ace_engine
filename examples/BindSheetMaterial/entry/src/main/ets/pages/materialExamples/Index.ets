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

interface MaterialExampleItem {
  title: string;
  url: string;
}

@Entry
@Component
struct MaterialIndex {
  private items: MaterialExampleItem[] = [
    { title: 'systemMaterial五种ImmersiveStyle样式', url: 'pages/materialExamples/Example1' },
    { title: 'systemMaterial与backgroundColor冲突测试', url: 'pages/materialExamples/Example2' },
    { title: 'systemMaterial与borderColor/borderWidth冲突测试', url: 'pages/materialExamples/Example3' },
    { title: 'systemMaterial与shadow冲突测试', url: 'pages/materialExamples/Example4' },
    { title: 'systemMaterial设置materialColor材质颜色', url: 'pages/materialExamples/Example5' },
    { title: 'systemMaterial的applyShadow阴影开关', url: 'pages/materialExamples/Example6' },
    { title: 'systemMaterial的interactive交互材质', url: 'pages/materialExamples/Example7' },
    { title: 'systemMaterial的lightEffect光影效果', url: 'pages/materialExamples/Example8' },
    { title: 'systemMaterial的colorInvert颜色反转', url: 'pages/materialExamples/Example9' },
    { title: 'systemMaterial的colorBlendMode混合模式', url: 'pages/materialExamples/Example10' },
    { title: 'systemMaterial综合冲突测试_全部属性同时设置', url: 'pages/materialExamples/Example11' },
    { title: 'systemMaterial推荐用法_backgroundColor透明', url: 'pages/materialExamples/Example12' },
  ];

  build() {
    Column() {
      Text('systemMaterial 系统材质示例')
        .fontSize(22)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 20, bottom: 10 })

      Text('API 26.0.0+ | 影响backgroundColor/borderColor/borderWidth/shadow')
        .fontSize(14)
        .fontColor(Color.Gray)
        .margin({ bottom: 10 })

      List({ space: 10 }) {
        ForEach(this.items, (item: MaterialExampleItem) => {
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
      .height('78%')
    }
    .width('100%')
    .height('100%')
    .backgroundColor(Color.White)
  }
}
