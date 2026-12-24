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

// CounterV2 悬浮与焦点回调：
// 1. 列表型 CounterV2：鼠标悬浮/焦点/失焦回调，事件反馈显示在页面文本中
// 2. 紧凑型 CounterV2：focusable 设为 false，演示不可获焦
import { CounterV2Type, CounterV2Component } from '@kit.ArkUI';

@Entry
@ComponentV2
struct CounterV2FocusHoverCallbacks {
  @Local hoverLog: string = '未触发';
  @Local focusLog: string = '未触发';

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 悬浮与焦点回调 ----------
        Text('1. 悬浮与焦点回调')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('鼠标悬浮或使用键盘焦点切换“增加/减少”按钮，事件反馈实时显示在下方文本中。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Text('悬浮事件：' + this.hoverLog)
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ bottom: 4 })

        Text('焦点事件：' + this.focusLog)
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ bottom: 12 })

        CounterV2Component({
          options: {
            type: CounterV2Type.LIST,
            numberOptions: {
              label: '悬浮焦点回调',
              value: 5,
              min: 0,
              max: 10,
              onHoverIncrease: (isHover: boolean) => {
                this.hoverLog = '增加按钮悬浮：' + isHover;
              },
              onHoverDecrease: (isHover: boolean) => {
                this.hoverLog = '减少按钮悬浮：' + isHover;
              },
              onFocusIncrease: () => {
                this.focusLog = '增加按钮获焦';
              },
              onBlurIncrease: () => {
                this.focusLog = '增加按钮失焦';
              },
              onFocusDecrease: () => {
                this.focusLog = '减少按钮获焦';
              },
              onBlurDecrease: () => {
                this.focusLog = '减少按钮失焦';
              }
            }
          }
        })

        // ---------- 2. focusable 不可获焦 ----------
        Text('2. focusable 设为 false')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 32, bottom: 8 })

        Text('focusable 仅对列表型和紧凑型 CounterV2 生效；设为 false 后按钮不可获焦。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        CounterV2Component({
          options: {
            type: CounterV2Type.COMPACT,
            numberOptions: {
              label: '不可获焦',
              value: 3,
              min: 0,
              max: 9,
              focusable: false
            }
          }
        })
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
