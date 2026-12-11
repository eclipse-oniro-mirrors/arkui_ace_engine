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

// TextArea API 参考 · 示例 18
@Entry
@Component
struct ProgrammaticSelection {
  private controller: TextAreaController = new TextAreaController();
  @State passage: string = '第一行有五个字吗？\nSecond line';
  @State start: number = 0;
  @State end: number = 0;
  @State showMenu: boolean = false;

  private select(end: number): void {
    this.controller.setTextSelection(0, end, {
      menuPolicy: this.showMenu ? MenuPolicy.SHOW : MenuPolicy.HIDE
    });
  }

  build() {
    Scroll() {
      SamplePage({
        title: '按范围选中文字',
        hint: '先点入文本框，再选择第一行或全文。也可以拖动选择手柄，核对下方的索引及选区文字。'
      }) {
        TextArea({ text: this.passage, controller: this.controller })
          .height(120)
          .selectedBackgroundColor('#663A82F7')
          .onChange((value: string) => {
            this.passage = value;
          })
          .onTextSelectionChange((start: number, end: number) => {
            this.start = start;
            this.end = end;
          })

        Row({ space: 8 }) {
          Button('选择第一行')
            .focusOnTouch(false)
            .onClick(() => {
              const newline = this.passage.indexOf('\n');
              this.select(newline < 0 ? this.passage.length : newline);
            })
          Button('选择全文')
            .focusOnTouch(false)
            .onClick(() => {
              this.select(this.passage.length);
            })
        }
        Row({ space: 8 }) {
          Text('设置选区时显示菜单')
          Toggle({ type: ToggleType.Switch, isOn: this.showMenu })
            .onChange((on: boolean) => {
              this.showMenu = on;
            })
        }
        Text('选区 [' + this.start + ', ' + this.end + ')')
        Text(this.passage.substring(this.start, this.end))
      }
    }
    .align(Alignment.TopStart)
  }
}
