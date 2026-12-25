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
struct MixedToolbarFullEditor {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';
  @State fontSizeIndex: number = 1;
  private fontSizes: number[] = [14, 18, 24, 32];
  private colorIndex: number = 0;
  private colors: ResourceColor[] = [Color.Black, Color.Red, Color.Blue, Color.Green, Color.Purple];
  private alignIndex: number = 0;
  private alignList: TextAlign[] = [TextAlign.Start, TextAlign.Center, TextAlign.End];
  @State undoStyle: UndoStyle = UndoStyle.KEEP_STYLE;

  build() {
    Column() {
      Text('selection: ' + this.message + ' | fontSize: ' + this.fontSizes[this.fontSizeIndex])
        .width('100%')
        .fontSize(12)
        .fontColor(Color.Gray)
        .height('4%')

      Row({ space: 6 }) {
        Button('字号' + this.fontSizes[this.fontSizeIndex])
          .fontSize(10)
          .onClick(() => {
            this.fontSizeIndex = (this.fontSizeIndex + 1) % this.fontSizes.length;
            this.controller.setTypingStyle({ fontSize: this.fontSizes[this.fontSizeIndex] });
          })
        Button('改颜色')
          .fontSize(10)
          .onClick(() => {
            this.colorIndex = (this.colorIndex + 1) % this.colors.length;
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontColor: this.colors[this.colorIndex] }
            });
          })
        Button('加粗')
          .fontSize(10)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontWeight: FontWeight.Bold }
            });
          })
        Button('斜体')
          .fontSize(10)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontStyle: FontStyle.Italic }
            });
          })
        Button('下划线')
          .fontSize(10)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: {
                decoration: { type: TextDecorationType.Underline, color: Color.Red }
              }
            });
          })
      }
      .width('100%')
      .height('5%')

      Row({ space: 6 }) {
        Button('对齐:' + this.alignIndex)
          .fontSize(10)
          .onClick(() => {
            this.alignIndex = (this.alignIndex + 1) % this.alignList.length;
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: { textAlign: this.alignList[this.alignIndex] }
            });
          })
        Button('文本')
          .fontSize(10)
          .onClick(() => {
            this.controller.addTextSpan('新文本', {
              style: { fontSize: this.fontSizes[this.fontSizeIndex] }
            });
          })
        Button('图片')
          .fontSize(10)
          .onClick(() => {
            this.controller.addImageSpan($r('app.media.startIcon'), {
              imageStyle: { size: ['40px', '40px'] }
            });
          })
        Button('Symbol')
          .fontSize(10)
          .onClick(() => {
            this.controller.addSymbolSpan($r('sys.symbol.ohos_trash'), {
              style: { fontSize: 24 }
            });
          })
        Button('撤销样式')
          .fontSize(10)
          .onClick(() => {
            this.undoStyle = this.undoStyle === UndoStyle.KEEP_STYLE
              ? UndoStyle.CLEAR_STYLE : UndoStyle.KEEP_STYLE;
          })
        Button('删除选中')
          .fontSize(10)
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
          this.controller.addTextSpan('全功能工具栏编辑器\n', {
            style: { fontColor: Color.Orange, fontSize: 20, fontWeight: FontWeight.Bold }
          });
          this.controller.addTextSpan('选中文本后可使用上方工具栏调整样式、插入内容或删除。', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
        })
        .onSelect((value: RichEditorSelection) => {
          this.start = value.selection[0];
          this.end = value.selection[1];
          this.message = '[' + this.start + ', ' + this.end + ']';
        })
        .undoStyle(this.undoStyle)
        .placeholder('请输入内容...', {
          fontColor: Color.Gray,
          font: { size: 14 }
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
