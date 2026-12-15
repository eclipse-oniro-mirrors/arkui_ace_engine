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
struct MixedCaretAndScroll {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  @State caretOffset: string = 'not set';
  @State caretRect: string = 'not set';
  @State selectionInfo: string = 'not set';
  @State editingStatus: string = 'unknown';

  build() {
    Column() {
      Column() {
        Text('caretOffset: ' + this.caretOffset)
          .width('100%').fontSize(12).fontColor(Color.Gray)
        Text('caretRect: ' + this.caretRect)
          .width('100%').fontSize(12).fontColor(Color.Gray)
        Text('selection: ' + this.selectionInfo)
          .width('100%').fontSize(12).fontColor(Color.Gray)
        Text('editing: ' + this.editingStatus)
          .width('100%').fontSize(12).fontColor(Color.Gray)
      }
      .width('100%')
      .height('16%')

      Row({ space: 6 }) {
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
              this.caretRect = 'x=' + rect.x + ' y=' + rect.y +
                ' w=' + rect.width + ' h=' + rect.height;
            }
          })
        Button('setCaretOffset(0)')
          .fontSize(11)
          .onClick(() => {
            this.controller.setCaretOffset(0);
            this.caretOffset = '0';
          })
        Button('getSelection')
          .fontSize(11)
          .onClick(() => {
            let sel = this.controller.getSelection();
            this.selectionInfo = '[' + sel.selection[0] + ',' + sel.selection[1] + ']';
          })
        Button('isEditing')
          .fontSize(11)
          .onClick(() => {
            this.editingStatus = '' + this.controller.isEditing();
          })
        Button('scrollToVisible')
          .fontSize(11)
          .onClick(() => {
            this.controller.scrollToVisible({ start: 0, end: 10 });
          })
        Button('stopEditing')
          .fontSize(11)
          .onClick(() => {
            this.controller.stopEditing();
            this.editingStatus = '' + this.controller.isEditing();
          })
      }
      .width('100%')
      .height('8%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('第一段示例文本内容\n', {
            style: { fontColor: Color.Orange, fontSize: 20 }
          });
          this.controller.addTextSpan('第二段示例文本内容\n', {
            style: { fontColor: Color.Blue, fontSize: 20 }
          });
          this.controller.addTextSpan('第三段示例文本内容\n', {
            style: { fontColor: Color.Green, fontSize: 20 }
          });
          this.controller.addTextSpan('第四段示例文本内容', {
            style: { fontColor: Color.Black, fontSize: 20 }
          });
        })
        .onSelect((value: RichEditorSelection) => {
          this.selectionInfo = '[' + value.selection[0] + ',' + value.selection[1] + ']';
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
