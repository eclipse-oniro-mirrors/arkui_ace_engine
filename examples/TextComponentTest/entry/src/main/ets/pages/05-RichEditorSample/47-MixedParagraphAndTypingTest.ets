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
struct MixedParagraphAndTyping {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';
  @State paraInfo: string = '';
  private alignIndex: number = 0;
  private alignList: TextAlign[] = [TextAlign.Start, TextAlign.Center, TextAlign.End];

  build() {
    Column() {
      Column() {
        Text('selection: ' + this.message)
          .width('100%')
          .fontSize(14)
          .fontColor(Color.Gray)
        Text('paraInfo: ' + this.paraInfo)
          .width('100%')
          .fontSize(12)
          .fontColor(Color.Blue)
      }
      .width('100%')
      .height('10%')

      Row({ space: 8 }) {
        Button('设置预设样式')
          .fontSize(12)
          .onClick(() => {
            this.controller.setTypingStyle({
              fontColor: Color.Pink,
              fontSize: 18,
              fontWeight: FontWeight.Medium
            });
          })
        Button('设置预设段落')
          .fontSize(12)
          .onClick(() => {
            this.controller.setTypingParagraphStyle({
              textAlign: this.alignList[this.alignIndex]
            });
          })
        Button('切换对齐')
          .fontSize(12)
          .onClick(() => {
            this.alignIndex = (this.alignIndex + 1) % this.alignList.length;
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: { textAlign: this.alignList[this.alignIndex] }
            });
          })
        Button('获取段落信息')
          .fontSize(12)
          .onClick(() => {
            this.paraInfo = '';
            let paragraphs = this.controller.getParagraphs({ start: this.start, end: this.end });
            paragraphs?.forEach(item => {
              if (typeof (item as RichEditorParagraphResult)['style'] != 'undefined') {
                let style = (item as RichEditorParagraphResult)['style'];
                this.paraInfo += '[align:' + style.textAlign + '] ';
              }
            });
            if (this.paraInfo === '') {
              this.paraInfo = 'no paragraphs';
            }
          })
      }
      .width('100%')
      .height('8%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('预设样式与段落混合示例\n', {
            style: { fontColor: Color.Orange, fontSize: 20 }
          });
          this.controller.addTextSpan('选中文本后可切换段落对齐方式。', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
        })
        .onSelect((value: RichEditorSelection) => {
          this.start = value.selection[0];
          this.end = value.selection[1];
          this.message = '[' + this.start + ', ' + this.end + ']';
        })
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('72%')
    }
    .width('100%')
    .height('100%')
  }
}
