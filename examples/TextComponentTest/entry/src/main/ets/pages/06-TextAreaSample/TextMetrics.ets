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

// TextArea API 参考 · TextAreaController、getTextContentRect、getTextContentLineCount
@Entry
@Component
struct TextMetrics {
  private controller: TextAreaController = new TextAreaController();
  @State text: string = '开头\nText can wrap across multiple visual lines when the available width changes.\n结尾';
  @State narrow: boolean = false;
  @State lines: number = 0;
  @State rect: string = '';
  @State origin: string = '';

  private measure(): void {
    const bounds = this.controller.getTextContentRect();
    this.lines = this.controller.getTextContentLineCount();
    this.rect = bounds.width + ' × ' + bounds.height;
    this.origin = '(' + bounds.x + ', ' + bounds.y + ')';
  }

  build() {
    Scroll() {
      SamplePage({
        title: '读取内容尺寸和行数',
        hint: '更改宽度或编辑文本，待排版完成后读取测量值。自动折行和手动换行都会影响结果。'
      }) {
        TextArea({ text: this.text, controller: this.controller })
          .width(this.narrow ? '55%' : '100%')
          .height(148)
          .fontSize(18)
          .onChange((value: string) => {
            this.text = value;
          })

        Row({ space: 8 }) {
          Text('限制文本框宽度')
          Toggle({ type: ToggleType.Switch, isOn: this.narrow })
            .onChange((on: boolean) => {
              this.narrow = on;
            })
        }
        Button('读取排版结果')
          .onClick(() => {
            this.measure();
          })
        if (this.rect.length > 0) {
          Text('上次测量的行数：' + this.lines)
          Text('内容区域大小：' + this.rect)
          Text('内容区域起点：' + this.origin)
        }
      }
    }
    .align(Alignment.TopStart)
  }
}
