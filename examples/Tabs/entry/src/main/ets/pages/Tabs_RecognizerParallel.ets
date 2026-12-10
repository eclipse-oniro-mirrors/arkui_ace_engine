/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License"),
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

// xxx.ets
@Entry
@Component
struct Tabs_RecognizerParallel {
  private arr: number[] = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9];

  build() {
    Tabs() {
      TabContent() {
        // 内部横向滚动容器
        Scroll() {
          Row() {
            ForEach(this.arr, (item: number) => {
              Text(`${item}`)
                .width(150)
                .height('100%')
                .textAlign(TextAlign.Center)
                .fontSize(20)
                .backgroundColor(0xFFFFFF)
                .borderRadius(12)
                .margin({ left: 10 })
            }, (item: number) => item.toString())
          }
          .height('100%')
        }
        .id('inner')
        .width('100%')
        .height('100%')
        .scrollable(ScrollDirection.Horizontal)
        .scrollBar(BarState.On)
        .edgeEffect(EdgeEffect.None)
      }
      .tabBar('Tab1')

      TabContent() {
        Text('Tab2 Content')
          .width('100%')
          .height('100%')
          .textAlign(TextAlign.Center)
          .fontSize(20)
      }
      .tabBar('Tab2')
    }
    .barMode(BarMode.Fixed)
    .onShouldBuiltInRecognizerParallelWith(
      (current: GestureRecognizer, others: Array<GestureRecognizer>): GestureRecognizer | undefined => {
      // 查找TabContent内Scroll组件的内置Pan手势识别器，与Tabs内置滑动手势建立并行识别
      for (let i = 0; i < others.length; i++) {
        let target = others[i].getEventTargetInfo();
        if (target && target.getId() == 'inner' && others[i].isBuiltIn() &&
          others[i].getType() == GestureControl.GestureType.PAN_GESTURE) {
          others[i].setEnabled(false); // 禁用子组件Scroll的内置滑动手势，使其不响应滑动
          return others[i]; // 返回Scroll的识别器，使其与Tabs内置滑动手势并行识别
        }
      }
      return undefined; // 不需要并行时返回undefined
    })
  }
}
