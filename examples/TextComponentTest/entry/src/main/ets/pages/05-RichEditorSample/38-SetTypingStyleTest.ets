/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the 'License');
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an 'AS IS' BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

@Entry
@Component
struct Index {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };

  build() {
    Column({ space: 12 }) {
      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('点击按钮，改变预设文本样式。',
            {
              style: {
                fontColor: Color.Black,
                fontSize: 15
              }
            })
        })
        .width(300)
        .height(60)
      Row() {
        Button('setTypingStyle', {
          buttonStyle: ButtonStyleMode.NORMAL
        })
          .height(30)
          .fontSize(13)
          .onClick(() => {
            this.controller.setTypingStyle({
              fontWeight: 'medium',
              fontColor: Color.Pink,
              fontSize: 15,
              fontStyle: FontStyle.Italic,
              decoration: {
                type: TextDecorationType.Underline,
                color: Color.Gray
              }
            })
          })
      }.justifyContent(FlexAlign.Center).width('100%')
    }
    .alignItems(HorizontalAlign.Start)
    .backgroundColor('#fff')
    .borderRadius(12)
    .padding(12)
    .width('100%')
  }
}
