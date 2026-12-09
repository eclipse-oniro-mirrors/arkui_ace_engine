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

// TextArea API 参考 · 示例 13
@Entry
@Component
struct EditingCallbacks {
  @State blockInsert: boolean = false;
  @State blockDelete: boolean = false;
  @State events: string[] = [];
  private sequence: number = 0;

  private record(message: string): void {
    this.sequence++;
    this.events = [this.sequence + '  ' + message, ...this.events.slice(0, 7)];
  }

  build() {
    Scroll() {
      SamplePage({
        title: '插入和删除回调',
        hint: '输入或删除文字，观察操作前后的回调顺序。打开拦截后，对应的 did 回调不会出现。'
      }) {
        TextArea({ text: '在此处插入或删除文字' })
          .height(110)
          .onWillInsert((info: InsertValue) => {
            this.record('willInsert ' + info.insertOffset + '：' + info.insertValue);
            return !this.blockInsert;
          })
          .onDidInsert((info: InsertValue) => {
            this.record('didInsert ' + info.insertOffset + '：' + info.insertValue);
          })
          .onWillDelete((info: DeleteValue) => {
            this.record('willDelete ' + info.deleteOffset + '：' + info.deleteValue);
            return !this.blockDelete;
          })
          .onDidDelete((info: DeleteValue) => {
            this.record('didDelete ' + info.deleteOffset + '：' + info.deleteValue);
          })

        Row({ space: 8 }) {
          Text('拦截插入')
          Toggle({ type: ToggleType.Switch, isOn: this.blockInsert })
            .onChange((on: boolean) => {
              this.blockInsert = on;
            })
        }
        Row({ space: 8 }) {
          Text('拦截删除')
          Toggle({ type: ToggleType.Switch, isOn: this.blockDelete })
            .onChange((on: boolean) => {
              this.blockDelete = on;
            })
        }
        Text('最近八次回调')
        ForEach(this.events, (message: string) => {
          Text(message)
            .fontSize(14)
        }, (message: string) => message)
      }
    }
    .align(Alignment.TopStart)
  }
}
