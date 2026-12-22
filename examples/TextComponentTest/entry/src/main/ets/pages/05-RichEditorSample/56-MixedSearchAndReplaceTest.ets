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
struct MixedSearchAndReplace {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  @State searchText: string = '';
  @State replaceText: string = '';
  @State resultInfo: string = '等待操作';
  @State searchInput: string = '文本';
  @State replaceInput: string = '内容';

  build() {
    Column() {
      Text('result: ' + this.resultInfo)
        .width('100%')
        .fontSize(12)
        .fontColor(Color.Gray)
        .height('5%')

      Row({ space: 8 }) {
        TextInput({ text: this.searchInput })
          .width('40%')
          .height(36)
          .fontSize(13)
          .onChange((value: string) => {
            this.searchInput = value;
          })
        TextInput({ text: this.replaceInput })
          .width('40%')
          .height(36)
          .fontSize(13)
          .onChange((value: string) => {
            this.replaceInput = value;
          })
      }
      .width('100%')
      .height('6%')

      Row({ space: 8 }) {
        Button('搜索')
          .fontSize(12)
          .onClick(() => {
            let spans = this.controller.getSpans({ start: 0, end: -1 });
            let found = 0;
            let firstPos = -1;
            spans?.forEach(item => {
              if (typeof (item as RichEditorTextSpanResult)['value'] != 'undefined') {
                let text = (item as RichEditorTextSpanResult).value;
                let idx = text.indexOf(this.searchInput);
                if (idx >= 0) {
                  found++;
                  let spanPos = (item as RichEditorTextSpanResult).spanPosition;
                  let absPos = spanPos.spanRange[0] + idx;
                  if (firstPos < 0) {
                    firstPos = absPos;
                  }
                }
              }
            });
            if (firstPos >= 0) {
              this.controller.setSelection(firstPos, firstPos + this.searchInput.length);
            }
            this.resultInfo = '找到 ' + found + ' 处';
          })
        Button('替换选中')
          .fontSize(12)
          .onClick(() => {
            let sel = this.controller.getSelection();
            if (sel.selection[0] != sel.selection[1]) {
              this.controller.deleteSpans({ start: sel.selection[0], end: sel.selection[1] });
              this.controller.addTextSpan(this.replaceInput, {
                offset: sel.selection[0],
                style: { fontColor: Color.Red, fontSize: 16 }
              });
              this.resultInfo = '已替换';
            }
          })
        Button('全部替换')
          .fontSize(12)
          .onClick(() => {
            let count = 0;
            let spans = this.controller.getSpans({ start: 0, end: -1 });
            spans?.forEach(item => {
              if (typeof (item as RichEditorTextSpanResult)['value'] != 'undefined') {
                let text = (item as RichEditorTextSpanResult).value;
                while (text.indexOf(this.searchInput) >= 0) {
                  count++;
                  text = text.replace(this.searchInput, this.replaceInput);
                }
              }
            });
            this.resultInfo = '替换 ' + count + ' 处（需手动确认）';
          })
        Button('高亮搜索词')
          .fontSize(12)
          .onClick(() => {
            let spans = this.controller.getSpans({ start: 0, end: -1 });
            spans?.forEach(item => {
              if (typeof (item as RichEditorTextSpanResult)['value'] != 'undefined') {
                let spanPos = (item as RichEditorTextSpanResult).spanPosition;
                let text = (item as RichEditorTextSpanResult).value;
                let idx = text.indexOf(this.searchInput);
                if (idx >= 0) {
                  this.controller.updateSpanStyle({
                    start: spanPos.spanRange[0] + idx,
                    end: spanPos.spanRange[0] + idx + this.searchInput.length,
                    textStyle: { fontColor: Color.Red, fontWeight: FontWeight.Bold }
                  });
                }
              }
            });
            this.resultInfo = '已高亮';
          })
      }
      .width('100%')
      .height('6%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('搜索替换示例文本\n', {
            style: { fontColor: Color.Orange, fontSize: 18 }
          });
          this.controller.addTextSpan('这是一段包含关键词的文本内容，', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
          this.controller.addTextSpan('可以搜索文本并替换。', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
        })
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('73%')
    }
    .width('100%')
    .height('100%')
  }
}
