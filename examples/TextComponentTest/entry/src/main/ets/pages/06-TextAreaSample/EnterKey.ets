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

// TextArea API 参考 · 示例 4
@Entry
@Component
struct EnterKey {
  private readonly types: EnterKeyType[] = [
    EnterKeyType.NEW_LINE, EnterKeyType.Search, EnterKeyType.Send, EnterKeyType.Done
  ];
  private readonly labels: string[] = ['换行', '搜索', '发送', '完成'];
  @State mode: number = 0;
  @State keepEditing: boolean = false;
  @State lastSubmission: string = '尚未提交';
  @State draft: string = '';
  @State submittedCount: number = 0;

  build() {
    Scroll() {
      SamplePage({
        title: '回车键与提交',
        hint: '切换回车键后，在输入法上按回车。换行键插入换行，其余模式可在下方查看最近一次提交。'
      }) {
        TextArea({ text: this.draft, placeholder: '在这里输入并按回车' })
          .height(128)
          .enterKeyType(this.types[this.mode])
          .onChange((value: string) => {
            this.draft = value;
          })
          .onSubmit((key: EnterKeyType, event?: SubmitEvent) => {
            this.submittedCount++;
            const label = this.labels[this.types.indexOf(key)];
            this.lastSubmission = label + '：' + (event?.text ?? this.draft);
            if (this.keepEditing && event) {
              event.keepEditableState();
            }
          })

        Button('当前回车键：' + this.labels[this.mode])
          .onClick(() => {
            this.mode = (this.mode + 1) % this.types.length;
          })
        Row({ space: 8 }) {
          Text('提交后继续编辑')
          Toggle({ type: ToggleType.Switch, isOn: this.keepEditing })
            .onChange((on: boolean) => {
              this.keepEditing = on;
            })
        }

        Text('提交次数：' + this.submittedCount)
        Text(this.lastSubmission)
      }
    }
    .align(Alignment.TopStart)
  }
}
