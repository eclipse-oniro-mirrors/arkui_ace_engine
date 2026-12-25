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
struct MixedStylePresetAndApply {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';
  @State currentPreset: string = '默认';
  private presetIndex: number = 0;
  private presetNames: string[] = ['标题1', '标题2', '正文', '引用'];
  private presetStyles: RichEditorTextStyle[] = [
    { fontColor: Color.Black, fontSize: 28, fontWeight: FontWeight.Bold },
    { fontColor: Color.Black, fontSize: 22, fontWeight: FontWeight.Bold },
    { fontColor: Color.Gray, fontSize: 16, fontWeight: FontWeight.Normal },
    { fontColor: Color.Blue, fontSize: 14, fontStyle: FontStyle.Italic }
  ];
  private presetParagraph: RichEditorParagraphStyle[] = [
    { textAlign: TextAlign.Start, leadingMargin: 16 },
    { textAlign: TextAlign.Start, leadingMargin: 12 },
    { textAlign: TextAlign.Start, leadingMargin: 8 },
    { textAlign: TextAlign.Start, leadingMargin: 20 }
  ];

  build() {
    Column() {
      Text('selection: ' + this.message + ' | preset: ' + this.currentPreset)
        .width('100%')
        .fontSize(12)
        .fontColor(Color.Gray)
        .height('5%')

      Row({ space: 6 }) {
        Button('切换预设: ' + this.presetNames[this.presetIndex])
          .fontSize(11)
          .onClick(() => {
            this.presetIndex = (this.presetIndex + 1) % this.presetNames.length;
            this.currentPreset = this.presetNames[this.presetIndex];
            this.controller.setTypingStyle(this.presetStyles[this.presetIndex]);
            this.controller.setTypingParagraphStyle(this.presetParagraph[this.presetIndex]);
          })
        Button('应用预设到选中')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: this.presetStyles[this.presetIndex]
            });
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: this.presetParagraph[this.presetIndex]
            });
          })
      }
      .width('100%')
      .height('5%')

      Row({ space: 6 }) {
        Button('加粗选中')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontWeight: FontWeight.Bold }
            });
          })
        Button('选中改红色')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontColor: Color.Red }
            });
          })
        Button('选中加下划线')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: {
                decoration: { type: TextDecorationType.Underline, color: Color.Red }
              }
            });
          })
        Button('选中居中')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: { textAlign: TextAlign.Center }
            });
          })
        Button('删除选中')
          .fontSize(11)
          .onClick(() => {
            this.controller.deleteSpans({ start: this.start, end: this.end });
            this.start = -1;
            this.end = -1;
            this.message = '[-1, -1]';
          })
      }
      .width('100%')
      .height('5%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('预设样式与应用示例\n', {
            style: { fontColor: Color.Orange, fontSize: 20 },
            paragraphStyle: { textAlign: TextAlign.Center }
          });
          this.controller.addTextSpan('切换预设后输入新文本将自动应用预设样式。', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
          this.controller.addTextSpan('也可选中文本后点击应用预设。', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
        })
        .onSelect((value: RichEditorSelection) => {
          this.start = value.selection[0];
          this.end = value.selection[1];
          this.message = '[' + this.start + ', ' + this.end + ']';
        })
        .onSelectionChange((range: RichEditorRange) => {
          console.info('selectionChange: ' + range.start + ',' + range.end);
        })
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('75%')
    }
    .width('100%')
    .height('100%')
  }
}
