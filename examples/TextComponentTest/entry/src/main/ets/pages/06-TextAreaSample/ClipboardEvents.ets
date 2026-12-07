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

// TextArea API 参考 · 示例 16
@Entry
@Component
struct ClipboardEvents {
  @State intercept: boolean = false;
  @State sourceText: string = '周六带上地图和水。\nMeet at the trailhead.';
  @State pastedText: string = '';
  @State action: string = '尚无剪贴操作';
  @State pending: string = '';

  build() {
    Scroll() {
      SamplePage({
        title: '复制、剪切与粘贴',
        hint: '从上方文本框复制或剪切一段文字，再粘贴到下方。可开启拦截以检查待粘贴内容。'
      }) {
        Text('原文')
        TextArea({ text: this.sourceText })
          .height(100)
          .copyOption(CopyOptions.LocalDevice)
          .onChange((value: string) => {
            this.sourceText = value;
          })
          .onCopy((value: string) => {
            this.action = '复制：' + value;
          })
          .onCut((value: string) => {
            this.action = '剪切：' + value;
          })

        Row({ space: 8 }) {
          Text('拦截粘贴')
          Toggle({ type: ToggleType.Switch, isOn: this.intercept })
            .onChange((on: boolean) => {
              this.intercept = on;
              this.pending = '';
            })
        }
        TextArea({ text: this.pastedText, placeholder: '长按并选择粘贴' })
          .height(100)
          .onChange((value: string) => {
            this.pastedText = value;
          })
          .onPaste((value: string, event: PasteEvent) => {
            if (this.intercept && event.preventDefault) {
              event.preventDefault();
              this.pending = value;
              this.action = '已拦截：' + value;
            } else {
              this.action = '系统粘贴：' + value;
            }
          })

        if (this.pending.length > 0) {
          Button('将拦截的文字另起一行追加')
            .onClick(() => {
              const separator = this.pastedText.length > 0 ? '\n' : '';
              this.pastedText += separator + this.pending;
              this.pending = '';
            })
        }
        Text(this.action)
      }
    }
    .align(Alignment.TopStart)
  }
}
