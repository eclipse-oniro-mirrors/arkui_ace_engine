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
struct MixedLineBreakAndTypography {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';
  @State lineBreakInfo: string = 'GREEDY';
  private lbIndex: number = 0;
  private lbList: LineBreakStrategy[] = [
    LineBreakStrategy.GREEDY, LineBreakStrategy.HIGH_QUALITY, LineBreakStrategy.BALANCED
  ];
  private lbNames: string[] = ['GREEDY', 'HIGH_QUALITY', 'BALANCED'];
  @State orphanChar: boolean = true;
  @State autoSpacing: boolean = true;

  build() {
    Column() {
      Text('selection: ' + this.message + ' | lineBreak: ' + this.lineBreakInfo)
        .width('100%')
        .fontSize(12)
        .fontColor(Color.Gray)
        .height('5%')

      Row({ space: 6 }) {
        Button('折行:' + this.lbNames[this.lbIndex])
          .fontSize(11)
          .onClick(() => {
            this.lbIndex = (this.lbIndex + 1) % this.lbList.length;
            this.lineBreakInfo = this.lbNames[this.lbIndex];
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: { lineBreakStrategy: this.lbList[this.lbIndex] }
            });
          })
        Button('孤字:' + (this.orphanChar ? '开' : '关'))
          .fontSize(11)
          .onClick(() => {
            this.orphanChar = !this.orphanChar;
          })
        Button('自动间距:' + (this.autoSpacing ? '开' : '关'))
          .fontSize(11)
          .onClick(() => {
            this.autoSpacing = !this.autoSpacing;
          })
        Button('获取折行类型')
          .fontSize(11)
          .onClick(() => {
            let paras = this.controller.getParagraphs({ start: this.start, end: this.end });
            paras?.forEach(item => {
              if (typeof (item as RichEditorParagraphResult)['style'] != 'undefined') {
                let style = (item as RichEditorParagraphResult)['style'];
                this.lineBreakInfo = this.lbNames[Number(style.lineBreakStrategy)];
              }
            });
          })
      }
      .width('100%')
      .height('5%')

      Row({ space: 6 }) {
        Button('选中加粗')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontWeight: FontWeight.Bold }
            });
          })
        Button('选中行高40')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { lineHeight: 40 }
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
      }
      .width('100%')
      .height('5%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('排版与折行混合示例\n', {
            style: { fontColor: Color.Orange, fontSize: 18 },
            paragraphStyle: { textAlign: TextAlign.Center }
          });
          this.controller.addTextSpan('This is a mixed text 中西文混排示例，01234567890123456789。', {
            style: { fontColor: Color.Black, fontSize: 16 },
            paragraphStyle: { lineBreakStrategy: LineBreakStrategy.GREEDY }
          });
        })
        .orphanCharOptimization(this.orphanChar)
        .enableAutoSpacing(this.autoSpacing)
        .onSelect((value: RichEditorSelection) => {
          this.start = value.selection[0];
          this.end = value.selection[1];
          this.message = '[' + this.start + ', ' + this.end + ']';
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
