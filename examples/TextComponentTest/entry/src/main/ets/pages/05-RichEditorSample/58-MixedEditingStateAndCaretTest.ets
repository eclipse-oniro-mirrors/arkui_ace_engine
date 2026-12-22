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
struct MixedEditingStateAndCaret {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  @State caretOffset: string = 'N/A';
  @State editingStatus: string = 'unknown';
  @State caretRectInfo: string = 'N/A';
  @State lineCount: string = 'N/A';

  build() {
    Column() {
      Column() {
        Text('editing: ' + this.editingStatus)
          .width('100%').fontSize(12).fontColor(Color.Gray)
        Text('caretOffset: ' + this.caretOffset)
          .width('100%').fontSize(12).fontColor(Color.Gray)
        Text('caretRect: ' + this.caretRectInfo)
          .width('100%').fontSize(12).fontColor(Color.Gray)
        Text('lineCount: ' + this.lineCount)
          .width('100%').fontSize(12).fontColor(Color.Gray)
      }
      .width('100%')
      .height('14%')

      Row({ space: 6 }) {
        Button('isEditing')
          .fontSize(11)
          .onClick(() => {
            this.editingStatus = '' + this.controller.isEditing();
          })
        Button('getCaretOffset')
          .fontSize(11)
          .onClick(() => {
            this.caretOffset = '' + this.controller.getCaretOffset();
          })
        Button('getCaretRect')
          .fontSize(11)
          .onClick(() => {
            let rect = this.controller.getCaretRect();
            if (rect != undefined) {
              this.caretRectInfo = 'x=' + rect.x + ' y=' + rect.y +
                ' w=' + rect.width + ' h=' + rect.height;
            }
          })
        Button('setCaretOffset(0)')
          .fontSize(11)
          .onClick(() => {
            this.controller.setCaretOffset(0);
            this.caretOffset = '0';
          })
      }
      .width('100%')
      .height('5%')

      Row({ space: 6 }) {
        Button('getLineCount')
          .fontSize(11)
          .onClick(() => {
            let lm = this.controller.getLayoutManager();
            this.lineCount = '' + lm.getLineCount();
          })
        Button('getGlyphAt(100,50)')
          .fontSize(11)
          .onClick(() => {
            let lm = this.controller.getLayoutManager();
            let pos = lm.getGlyphPositionAtCoordinate(100, 50);
            this.caretOffset = 'glyphPos=' + pos.position;
          })
        Button('stopEditing')
          .fontSize(11)
          .onClick(() => {
            this.controller.stopEditing();
            this.editingStatus = '' + this.controller.isEditing();
          })
        Button('scrollToVisible')
          .fontSize(11)
          .onClick(() => {
            this.controller.scrollToVisible({ start: 0, end: 10 });
          })
      }
      .width('100%')
      .height('5%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('编辑状态与光标管理示例\n', {
            style: { fontColor: Color.Orange, fontSize: 18 }
          });
          this.controller.addTextSpan('第一行文本内容\n', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
          this.controller.addTextSpan('第二行文本内容\n', {
            style: { fontColor: Color.Blue, fontSize: 16 }
          });
          this.controller.addTextSpan('第三行文本内容', {
            style: { fontColor: Color.Green, fontSize: 16 }
          });
        })
        .onEditingChange((isEditing: boolean) => {
          this.editingStatus = '' + isEditing;
        })
        .borderWidth(1)
        .borderColor(Color.Red)
        .width('100%')
        .height('66%')
    }
    .width('100%')
    .height('100%')
  }
}
