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

import { pasteboard } from '@kit.BasicServicesKit';

@Entry
@Component
struct MixedClipboardAndEdit {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  @State logContent: string = '';
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';

  build() {
    Column() {
      Scroll() {
        Text(this.logContent).fontSize(12).fontColor(Color.Gray)
      }
      .height('20%')
      .scrollable(ScrollDirection.FREE)
      .border({ color: Color.Red, width: 1 })
      .width('100%')

      Text('selection: ' + this.message)
        .width('100%')
        .fontSize(12)
        .fontColor(Color.Blue)
        .height('4%')

      Row({ space: 6 }) {
        Button('复制选中')
          .fontSize(11)
          .onClick(() => {
            let selection = this.controller.getSelection();
            if (selection.selection[0] != selection.selection[1]) {
              let spans = this.controller.getSpans({
                start: selection.selection[0],
                end: selection.selection[1]
              });
              let text = '';
              spans?.forEach(item => {
                if (typeof (item as RichEditorTextSpanResult)['value'] != 'undefined') {
                  text += (item as RichEditorTextSpanResult).value;
                }
              });
              let board = pasteboard.getSystemPasteboard();
              let data = pasteboard.createData(pasteboard.MIMETYPE_TEXT_PLAIN, text);
              board.setData(data);
              this.logContent += '\n已复制: ' + text;
            }
          })
        Button('粘贴到光标')
          .fontSize(11)
          .onClick(() => {
            let board = pasteboard.getSystemPasteboard();
            board.getData((err, data) => {
              if (!err && data.getRecordCount() > 0) {
                let record = data.getRecord(0);
                if (record && record.plainText) {
                  let offset = this.controller.getCaretOffset();
                  this.controller.addTextSpan(record.plainText, {
                    offset: offset,
                    style: { fontColor: Color.Red, fontSize: 16 }
                  });
                  this.logContent += '\n已粘贴: ' + record.plainText;
                }
              }
            });
          })
        Button('删除选中')
          .fontSize(11)
          .onClick(() => {
            this.controller.deleteSpans({ start: this.start, end: this.end });
            this.start = -1;
            this.end = -1;
            this.message = '[-1, -1]';
            this.logContent += '\n已删除选中内容';
          })
        Button('光标到末尾')
          .fontSize(11)
          .onClick(() => {
            let spans = this.controller.getSpans({ start: 0, end: -1 });
            let lastEnd = 0;
            spans?.forEach(item => {
              if (typeof (item as RichEditorTextSpanResult)['spanPosition'] != 'undefined') {
                lastEnd = (item as RichEditorTextSpanResult).spanPosition.spanRange[1];
              }
            });
            this.controller.setCaretOffset(lastEnd);
            this.logContent += '\n光标移至: ' + lastEnd;
          })
      }
      .width('100%')
      .height('6%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('剪贴板与编辑混合示例\n', {
            style: { fontColor: Color.Orange, fontSize: 18 }
          });
          this.controller.addTextSpan('选中文本可复制，点击粘贴按钮可插入剪贴板内容。', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
        })
        .onSelect((value: RichEditorSelection) => {
          this.start = value.selection[0];
          this.end = value.selection[1];
          this.message = '[' + this.start + ', ' + this.end + ']';
        })
        .onCopy((event: CopyEvent) => {
          this.logContent += '\nonCopy触发';
        })
        .onCut((event: CutEvent) => {
          this.logContent += '\nonCut触发';
        })
        .onPaste((event?: PasteEvent) => {
          this.logContent += '\nonPaste触发';
          if (event != undefined && event.preventDefault) {
            event.preventDefault();
          }
        })
        .aboutToDelete((value: RichEditorDeleteValue) => {
          this.logContent += '\naboutToDelete length=' + value.length;
          return true;
        })
        .onDeleteComplete(() => {
          this.logContent += '\nonDeleteComplete';
        })
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('60%')
    }
    .width('100%')
    .height('100%')
  }
}
