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

// TextArea API 参考 · inputFilter、onChange
@Entry
@Component
struct InputFilterSample {
  private readonly rules: string[] = ['[0-9]', '[a-zA-Z]', '[a-zA-Z0-9]'];
  private readonly labels: string[] = ['仅数字', '仅英文字母', '字母或数字'];
  @State ruleIndex: number = 0;
  @State value: string = '';
  @State rejected: string = '';

  private changeRule(index: number): void {
    this.ruleIndex = index;
    this.value = '';
    this.rejected = '';
  }

  build() {
    Scroll() {
      SamplePage({
        title: '输入过滤与拒绝回调',
        hint: '在输入框中键入或粘贴字母、数字和标点，比较最终文本与过滤回调返回的字符。'
      }) {
        TextArea({ text: this.value, placeholder: this.labels[this.ruleIndex] })
          .height(100)
          .inputFilter(this.rules[this.ruleIndex], (invalid: string) => {
            this.rejected = invalid;
          })
          .onChange((value: string) => {
            this.value = value;
          })

        Text('当前规则：' + this.rules[this.ruleIndex])
        ForEach(this.labels, (label: string, index: number) => {
          Button(label)
            .enabled(this.ruleIndex !== index)
            .onClick(() => {
              this.changeRule(index);
            })
        }, (label: string) => label)

        Text('已接受：' + this.value)
        Text('最近过滤：' + this.rejected)
        Button('重试当前规则')
          .onClick(() => {
            this.changeRule(this.ruleIndex);
          })
      }
    }
    .align(Alignment.TopStart)
  }
}
