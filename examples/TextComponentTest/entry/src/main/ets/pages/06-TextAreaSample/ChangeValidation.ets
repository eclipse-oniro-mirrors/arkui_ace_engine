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

// TextArea API 参考 · onWillChange、onChange
@Entry
@Component
struct ChangeValidation {
  private readonly maxRows: number = 3;
  @State items: string = '带上地图\n准备饮水';
  @State enforce: boolean = true;
  @State rejected: string = '';
  @State acceptedCount: number = 0;

  build() {
    Scroll() {
      SamplePage({
        title: '提交编辑前校验全文',
        hint: '在每行输入一项待办事项。超过三行时可以拒绝整次修改，保留原有内容。'
      }) {
        TextArea({ text: this.items, placeholder: '每行一项' })
          .height(160)
          .onWillChange((change: EditableTextChangeValue) => {
            const rowCount = change.content.split('\n').length;
            const previousRows = this.items.split('\n').length;
            if (this.enforce && rowCount > this.maxRows && rowCount >= previousRows) {
              this.rejected = '本次修改将产生 ' + rowCount + ' 行，已保留原文。';
              return false;
            }
            this.rejected = '';
            return true;
          })
          .onChange((value: string) => {
            this.items = value;
            this.acceptedCount++;
          })
        Row({ space: 8 }) {
          Text('限制为三行')
          Toggle({ type: ToggleType.Switch, isOn: this.enforce })
            .onChange((on: boolean) => {
              this.enforce = on;
              this.rejected = '';
            })
        }
        Text('当前行数：' + this.items.split('\n').length)
        Text('已接受的变更：' + this.acceptedCount)
        if (this.rejected.length > 0) {
          Text(this.rejected)
            .fontColor('#A32B24')
        }
        Button('恢复待办清单')
          .onClick(() => {
            this.items = '带上地图\n准备饮水';
            this.rejected = '';
            this.acceptedCount = 0;
          })
      }
    }
    .align(Alignment.TopStart)
  }
}
