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

// TextArea API 参考 · 示例 8
@Entry
@Component
struct KeyboardAvoidance {
  private controller: TextAreaController = new TextAreaController();
  @State avoidsKeyboard: boolean = true;
  @State nearBottom: boolean = true;
  @State note: string = '';

  @Builder
  keyboard() {
    Column({ space: 8 }) {
      Text('自定义短语键盘')
      Row({ space: 8 }) {
        ForEach(['收到', '稍后回复'], (phrase: string) => {
          Button(phrase)
            .onClick(() => {
              this.note += phrase;
            })
        }, (phrase: string) => phrase)
        Button('收起')
          .onClick(() => {
            this.controller.stopEditing();
          })
      }
    }
    .width('100%')
    .height(152)
    .justifyContent(FlexAlign.Center)
    .backgroundColor($r('sys.color.ohos_id_color_background'))
  }

  build() {
    Column({ space: 12 }) {
      Text('自定义键盘避让')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
      Text('先设置输入框位置和避让选项，再点入输入框。收起键盘后可切换条件重试。')

      Row({ space: 8 }) {
        Text('键盘避让')
        Toggle({ type: ToggleType.Switch, isOn: this.avoidsKeyboard })
          .onChange((on: boolean) => {
            this.controller.stopEditing();
            this.avoidsKeyboard = on;
          })
      }
      Row({ space: 8 }) {
        Text('将输入框放在底部')
        Toggle({ type: ToggleType.Switch, isOn: this.nearBottom })
          .onChange((on: boolean) => {
            this.controller.stopEditing();
            this.nearBottom = on;
          })
      }
      if (this.nearBottom) {
        Blank()
      }

      TextArea({ text: this.note, controller: this.controller, placeholder: '点击打开短语键盘' })
        .height(72)
        .customKeyboard(this.keyboard(), { supportAvoidance: this.avoidsKeyboard })
        .onChange((value: string) => {
          this.note = value;
        })
    }
    .alignItems(HorizontalAlign.Start)
    .width('100%')
    .height('100%')
    .padding(16)
  }
}
