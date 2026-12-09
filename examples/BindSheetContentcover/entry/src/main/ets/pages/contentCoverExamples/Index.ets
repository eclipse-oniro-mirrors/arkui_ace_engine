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
struct ContentCoverIndex {
  private items: ListItemCategory[] = [
    { title: 'ContentCover基础显示与modalTransition转场', url: 'pages/contentCoverExamples/Example1' },
    { title: 'ContentCover设置backgroundColor背板颜色', url: 'pages/contentCoverExamples/Example2' },
    { title: 'ContentCover生命周期回调', url: 'pages/contentCoverExamples/Example3' },
    { title: 'ContentCover shouldDismiss交互式关闭', url: 'pages/contentCoverExamples/Example4' },
    { title: 'ContentCover onWillDismiss关闭原因拦截', url: 'pages/contentCoverExamples/Example5' },
    { title: 'ContentCover尺寸与形态变化回调', url: 'pages/contentCoverExamples/Example6' },
    { title: 'ContentCover blurStyle模糊背景', url: 'pages/contentCoverExamples/Example7' },
    { title: 'ContentCover radiusRenderStrategy圆角绘制模式', url: 'pages/contentCoverExamples/Example8' },
    { title: 'ContentCover systemMaterial系统材质', url: 'pages/contentCoverExamples/Example9' },
    { title: 'ContentCover综合示例_多接口组合', url: 'pages/contentCoverExamples/Example10' },
    { title: 'ContentCover ModalTransition.NONE无转场', url: 'pages/contentCoverExamples/Example11' },
    { title: 'ContentCover ModalTransition.ALPHA透明度渐变', url: 'pages/contentCoverExamples/Example12' },
  ];

  build() {
    Column() {
      Text('ContentCover 全屏模态示例')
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
