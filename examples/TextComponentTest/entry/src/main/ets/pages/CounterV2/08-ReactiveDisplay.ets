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

// CounterV2 值变化回调驱动界面刷新：
// 1. 数值内联型：onChange 回调将当前值同步到页面，联动展示翻倍值
// 2. 列表型：numberOptions 同样支持 onChange（继承自 CounterV2InlineStyleOptions），汇总展示当前值
import { CounterV2Type, CounterV2Component } from '@kit.ArkUI';

@Entry
@ComponentV2
struct CounterV2ReactiveDisplay {
  @Local inlineValue: number = 50;
  @Local listValue: number = 5;

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 数值内联型 onChange ----------
        Text('1. 数值内联型 onChange')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('调节内联计数器，当前值通过 onChange 回调同步到页面文本并联动展示翻倍值。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column({ space: 16 }) {
          CounterV2Component({
            options: {
              type: CounterV2Type.INLINE,
              inlineOptions: {
                value: this.inlineValue,
                min: 0,
                max: 100,
                step: 5,
                onChange: (value: number) => {
                  this.inlineValue = value;
                }
              }
            }
          })
          Text('数值内联型当前值：' + this.inlineValue + '，翻倍后：' + this.inlineValue * 2)
            .fontSize(15)
            .width('100%')
        }
        .backgroundColor('#FFFFFF')
        .borderRadius(8)
        .width('100%')
        .padding(15)

        // ---------- 2. 列表型 onChange ----------
        Text('2. 列表型 onChange')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('列表型 numberOptions 继承自 CounterV2InlineStyleOptions，同样支持 onChange 回调。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column({ space: 16 }) {
          CounterV2Component({
            options: {
              type: CounterV2Type.LIST,
              numberOptions: {
                label: '数量',
                value: this.listValue,
                min: 0,
                max: 10,
                onChange: (value: number) => {
                  this.listValue = value;
                }
              }
            }
          })
          Text('列表型当前值：' + this.listValue)
            .fontSize(15)
            .width('100%')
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
