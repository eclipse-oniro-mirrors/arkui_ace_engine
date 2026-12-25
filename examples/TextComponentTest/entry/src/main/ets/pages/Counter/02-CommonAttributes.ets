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

// Counter 通用属性定制：
// 1. 默认样式
// 2. 尺寸、背景色、圆角、边框等通用属性定制
@Entry
@Component
struct CounterCommonAttributes {
  @State count1: number = 0;
  @State count2: number = 0;

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 默认样式 ----------
        Text('1. 默认样式')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('不设置任何通用属性的 Counter 默认外观。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column() {
          Counter() {
            Text(this.count1.toString())
          }
          .onInc(() => {
            this.count1++;
          })
          .onDec(() => {
            this.count1--;
          })
        }
        .backgroundColor('#FFFFFF')
        .borderRadius(8)
        .width('100%')
        .padding(15)

        // ---------- 2. 通用属性定制 ----------
        Text('2. 通用属性定制')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('通过 width、height、backgroundColor、borderRadius、border 等通用属性定制计数器外观。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column() {
          Counter() {
            Text(this.count2.toString())
          }
          .onInc(() => {
            this.count2++;
          })
          .onDec(() => {
            this.count2--;
          })
          .width(240)
          .height(56)
          .backgroundColor('#007DFF')
          .borderRadius(28)
          .border({ width: 2, color: Color.White })
          .margin({ top: 10 })
        }
        .backgroundColor('#FFFFFF')
        .borderRadius(8)
        .width('100%')
        .padding(15)
      }
      .width('100%')
      .padding({ left: 16, right: 16, bottom: 32 })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F1F3F5')
    .align(Alignment.Top)
  }
}
