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
struct MixedDragAndSelection {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';
  @State dragInfo: string = '无拖拽';
  @State copyOptionsIndex: number = 0;
  private copyOptionsList: CopyOptions[] = [
    CopyOptions.None, CopyOptions.InApp, CopyOptions.LocalDevice, CopyOptions.CrossDevice
  ];
  private copyOptionsNames: string[] = ['None', 'InApp', 'LocalDevice', 'CrossDevice'];

  build() {
    Column() {
      Column() {
        Text('selection: ' + this.message)
          .width('100%').fontSize(12).fontColor(Color.Gray)
        Text('drag: ' + this.dragInfo)
          .width('100%').fontSize(12).fontColor(Color.Blue)
        Text('copyOptions: ' + this.copyOptionsNames[this.copyOptionsIndex])
          .width('100%').fontSize(12).fontColor(Color.Gray)
      }
      .width('100%')
      .height('8%')

      Row({ space: 6 }) {
        Button('切换copyOptions')
          .fontSize(11)
          .onClick(() => {
            this.copyOptionsIndex = (this.copyOptionsIndex + 1) % this.copyOptionsList.length;
          })
        Button('setSelection(0,5)')
          .fontSize(11)
          .onClick(() => {
            this.controller.setSelection(0, 5);
            this.message = '[0, 5]';
          })
        Button('getSelection')
          .fontSize(11)
          .onClick(() => {
            let sel = this.controller.getSelection();
            this.message = '[' + sel.selection[0] + ',' + sel.selection[1] + ']';
          })
        Button('closeSelectionMenu')
          .fontSize(11)
          .onClick(() => {
            this.controller.closeSelectionMenu();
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
        Button('选中改色')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontColor: Color.Purple }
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
          this.controller.addTextSpan('拖拽与选择混合示例\n', {
            style: { fontColor: Color.Orange, fontSize: 18 }
          });
          this.controller.addTextSpan('选中文本后可拖拽、复制或修改样式。', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
        })
        .copyOptions(this.copyOptionsList[this.copyOptionsIndex])
        .draggable(true)
        .selectedDragPreviewStyle({ color: Color.Gray })
        .onSelect((value: RichEditorSelection) => {
          this.start = value.selection[0];
          this.end = value.selection[1];
          this.message = '[' + this.start + ', ' + this.end + ']';
        })
        .onSelectionChange((range: RichEditorRange) => {
          this.dragInfo = 'selectionChange: ' + range.start + ',' + range.end;
        })
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('72%')
    }
    .width('100%')
    .height('100%')
  }
}
