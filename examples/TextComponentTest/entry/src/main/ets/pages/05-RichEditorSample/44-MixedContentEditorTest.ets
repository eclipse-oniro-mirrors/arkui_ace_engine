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
struct MixedContentEditor {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';
  @State bold: boolean = false;
  @State alignIndex: number = 0;
  private alignList: TextAlign[] = [TextAlign.Start, TextAlign.Center, TextAlign.End];
  private alignLabel: string[] = ['Start', 'Center', 'End'];

  build() {
    Column() {
      Column() {
        Text('selection: ' + this.message)
          .width('100%')
          .fontSize(14)
          .fontColor(Color.Gray)
      }
      .width('100%')
      .height('8%')

      Row({ space: 8 }) {
        Button('addTextSpan')
          .fontSize(12)
          .onClick(() => {
            this.controller.addTextSpan('新文本段落', {
              style: { fontColor: Color.Black, fontSize: 18 }
            });
          })
        Button('addImageSpan')
          .fontSize(12)
          .onClick(() => {
            this.controller.addImageSpan($r('app.media.startIcon'), {
              imageStyle: { size: ['50px', '50px'] }
            });
          })
        Button('addSymbolSpan')
          .fontSize(12)
          .onClick(() => {
            this.controller.addSymbolSpan($r('sys.symbol.ohos_trash'), {
              style: { fontSize: 30 }
            });
          })
      }
      .width('100%')
      .height('8%')

      Row({ space: 8 }) {
        Button(this.bold ? '取消加粗' : '加粗')
          .fontSize(12)
          .onClick(() => {
            this.bold = !this.bold;
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontWeight: this.bold ? FontWeight.Bold : FontWeight.Normal }
            });
          })
        Button('改颜色')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontColor: Color.Red }
            });
          })
        Button('对齐:' + this.alignLabel[this.alignIndex])
          .fontSize(12)
          .onClick(() => {
            this.alignIndex = (this.alignIndex + 1) % this.alignList.length;
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: { textAlign: this.alignList[this.alignIndex] }
            });
          })
        Button('删除选中')
          .fontSize(12)
          .onClick(() => {
            this.controller.deleteSpans({ start: this.start, end: this.end });
            this.start = -1;
            this.end = -1;
            this.message = '[-1, -1]';
          })
      }
      .width('100%')
      .height('8%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('混合内容编辑器示例\n', {
            style: { fontColor: Color.Orange, fontSize: 24 }
          });
          this.controller.addTextSpan('选中文本后可加粗、改色、调对齐或删除。', {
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
        .height('76%')
    }
    .width('100%')
    .height('100%')
  }
}
