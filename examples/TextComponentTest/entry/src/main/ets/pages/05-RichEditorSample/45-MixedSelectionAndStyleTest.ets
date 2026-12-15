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
struct MixedSelectionAndStyle {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';
  @State spanInfo: string = '';

  build() {
    Column() {
      Column() {
        Text('selection: ' + this.message)
          .width('100%')
          .fontSize(14)
          .fontColor(Color.Gray)
        Text('spanInfo: ' + this.spanInfo)
          .width('100%')
          .fontSize(12)
          .fontColor(Color.Blue)
      }
      .width('100%')
      .height('12%')

      Row({ space: 8 }) {
        Button('getSpans')
          .fontSize(12)
          .onClick(() => {
            this.spanInfo = '';
            let spans = this.controller.getSpans({ start: this.start, end: this.end });
            spans?.forEach(item => {
              if (typeof (item as RichEditorImageSpanResult)['imageStyle'] != 'undefined') {
                this.spanInfo += '[img] ';
              } else {
                this.spanInfo += '[text:' + (item as RichEditorTextSpanResult).value + '] ';
              }
            });
            if (this.spanInfo === '') {
              this.spanInfo = 'no spans';
            }
          })
        Button('加粗选中')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontWeight: FontWeight.Bold }
            });
          })
        Button('斜体选中')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontStyle: FontStyle.Italic }
            });
          })
        Button('移动光标到首')
          .fontSize(12)
          .onClick(() => {
            this.controller.setCaretOffset(0);
          })
      }
      .width('100%')
      .height('8%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('第一段文本内容', {
            style: { fontColor: Color.Orange, fontSize: 20 }
          });
          this.controller.addTextSpan('\n第二段文本内容', {
            style: { fontColor: Color.Blue, fontSize: 20 }
          });
        })
        .onSelect((value: RichEditorSelection) => {
          this.start = value.selection[0];
          this.end = value.selection[1];
          this.message = '[' + this.start + ', ' + this.end + ']';
        })
        .onSelectionChange((range: RichEditorRange) => {
          console.info('onSelectionChange: ' + range.start + ',' + range.end);
        })
        .borderWidth(1)
        .borderColor(Color.Red)
        .width('100%')
        .height('70%')
    }
    .width('100%')
    .height('100%')
  }
}
