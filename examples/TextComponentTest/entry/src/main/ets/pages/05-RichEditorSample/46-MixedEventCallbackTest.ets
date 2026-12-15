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
struct MixedEventCallback {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  scroll: Scroller = new Scroller();
  @State logContent: string = '';
  @State editingStatus: boolean = false;

  build() {
    Column() {
      Scroll(this.scroll) {
        Text(this.logContent).fontSize(12).fontColor(Color.Gray)
      }
      .height('30%')
      .scrollable(ScrollDirection.FREE)
      .border({ color: Color.Red, width: 1 })
      .width('100%')

      Row({ space: 8 }) {
        Button('查看编辑状态')
          .fontSize(12)
          .onClick(() => {
            this.editingStatus = this.controller.isEditing();
            this.logContent += '\nisEditing: ' + this.editingStatus;
          })
        Button('停止编辑')
          .fontSize(12)
          .onClick(() => {
            this.controller.stopEditing();
            this.logContent += '\nstopped editing';
          })
      }
      .width('100%')
      .height('6%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('在此输入或删除文本可触发各类回调\n', {
            style: { fontColor: Color.Black, fontSize: 18 }
          });
        })
        .onEditingChange((isEditing: boolean) => {
          this.logContent += '\nonEditingChange: ' + isEditing;
          this.scroll.scrollEdge(Edge.Bottom);
        })
        .aboutToIMEInput((value: RichEditorInsertValue) => {
          this.logContent += '\naboutToIMEInput offset=' + value.insertOffset;
          return true;
        })
        .onIMEInputComplete((value: RichEditorTextSpanResult) => {
          this.logContent += '\nonIMEInputComplete value=' + value.value;
          this.scroll.scrollEdge(Edge.Bottom);
        })
        .aboutToDelete((value: RichEditorDeleteValue) => {
          this.logContent += '\naboutToDelete length=' + value.length;
          return true;
        })
        .onDeleteComplete(() => {
          this.logContent += '\nonDeleteComplete';
          this.scroll.scrollEdge(Edge.Bottom);
        })
        .onSelectionChange((range: RichEditorRange) => {
          this.logContent += '\nonSelectionChange: [' + range.start + ',' + range.end + ']';
          this.scroll.scrollEdge(Edge.Bottom);
        })
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('58%')
    }
    .width('100%')
    .height('100%')
  }
}
