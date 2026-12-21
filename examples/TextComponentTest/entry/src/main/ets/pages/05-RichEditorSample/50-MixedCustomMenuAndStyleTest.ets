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
struct MixedCustomMenuAndStyle {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';
  @State menuVisible: boolean = false;

  @Builder
  CustomSelectionMenu() {
    Column() {
      Row({ space: 12 }) {
        Button('加粗')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontWeight: FontWeight.Bold }
            });
            this.controller.closeSelectionMenu();
          })
        Button('红色')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontColor: Color.Red }
            });
            this.controller.closeSelectionMenu();
          })
        Button('居中')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: { textAlign: TextAlign.Center }
            });
            this.controller.closeSelectionMenu();
          })
        Button('删除')
          .fontSize(12)
          .onClick(() => {
            this.controller.deleteSpans({ start: this.start, end: this.end });
            this.start = -1;
            this.end = -1;
            this.message = '[-1, -1]';
            this.controller.closeSelectionMenu();
          })
      }
      .padding(8)
      .backgroundColor('#f5f5f5')
      .borderRadius(8)
    }
  }

  build() {
    Column() {
      Text('selection: ' + this.message)
        .width('100%')
        .fontSize(13)
        .fontColor(Color.Gray)
        .height('5%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('长按选中文本可弹出自定义菜单\n', {
            style: { fontColor: Color.Orange, fontSize: 18 }
          });
          this.controller.addTextSpan('菜单包含加粗、改色、居中对齐和删除操作。', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
        })
        .onSelect((value: RichEditorSelection) => {
          this.start = value.selection[0];
          this.end = value.selection[1];
          this.message = '[' + this.start + ', ' + this.end + ']';
        })
        .bindSelectionMenu(RichEditorSpanType.TEXT, this.CustomSelectionMenu, ResponseType.LongPress, {
          onAppear: () => {
            this.menuVisible = true;
          },
          onDisappear: () => {
            this.menuVisible = false;
          }
        })
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('85%')
    }
    .width('100%')
    .height('100%')
  }
}
