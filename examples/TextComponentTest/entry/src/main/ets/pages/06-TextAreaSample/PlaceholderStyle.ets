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

import { SamplePage } from './SamplePage';

// TextArea API 参考 · placeholderFont、placeholderColor、fontColor
@Entry
@Component
struct PlaceholderStyle {
  private readonly weights: FontWeight[] = [FontWeight.Normal, FontWeight.Medium, FontWeight.Bold];
  private readonly labels: string[] = ['常规', '中等', '粗体'];
  @State weight: number = 0;
  @State placeholderSize: number = 16;
  @State tinted: boolean = false;
  @State draft: string = '';

  build() {
    Scroll() {
      SamplePage({
        title: '占位文本与输入文本',
        hint: '先在空文本框中切换占位提示的样式，再输入文字。清空后可重新对照占位效果。'
      }) {
        TextArea({ text: this.draft, placeholder: '补充活动时间、地点和人数' })
          .height(128)
          .placeholderFont({ size: this.placeholderSize, weight: this.weights[this.weight] })
          .placeholderColor(this.tinted ? '#375BA9' : '#737373')
          .fontSize(18)
          .fontColor('#202124')
          .backgroundColor('#F3F4F6')
          .onChange((value: string) => {
            this.draft = value;
          })
        Text('占位字号：' + this.placeholderSize + ' fp')
        Slider({ value: this.placeholderSize, min: 12, max: 28, step: 2 })
          .onChange((value: number) => {
            this.placeholderSize = value;
          })
        Button('占位字重：' + this.labels[this.weight])
          .onClick(() => {
            this.weight = (this.weight + 1) % this.weights.length;
          })
        Row({ space: 8 }) {
          Text('蓝色占位提示')
          Toggle({ type: ToggleType.Switch, isOn: this.tinted })
            .onChange((on: boolean) => {
              this.tinted = on;
            })
        }
        Button('清空并查看占位提示')
          .enabled(this.draft.length > 0)
          .onClick(() => {
            this.draft = '';
          })
      }
    }
    .align(Alignment.TopStart)
  }
}
