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
struct MixedMultiSpanManage {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  @State spanList: string = '';
  @State spanCount: string = '0';

  build() {
    Column() {
      Column() {
        Text('spanCount: ' + this.spanCount)
          .width('100%').fontSize(12).fontColor(Color.Gray)
        Text('spanList: ' + this.spanList)
          .width('100%').fontSize(11).fontColor(Color.Blue)
      }
      .width('100%')
      .height('10%')

      Row({ space: 6 }) {
        Button('添加文本')
          .fontSize(11)
          .onClick(() => {
            this.controller.addTextSpan('[T]', {
              offset: this.controller.getCaretOffset(),
              style: { fontColor: Color.Black, fontSize: 16 }
            });
          })
        Button('添加图片')
          .fontSize(11)
          .onClick(() => {
            this.controller.addImageSpan($r('app.media.startIcon'), {
              offset: this.controller.getCaretOffset(),
              imageStyle: { size: ['40px', '40px'] }
            });
          })
        Button('添加Symbol')
          .fontSize(11)
          .onClick(() => {
            this.controller.addSymbolSpan($r('sys.symbol.ohos_trash'), {
              offset: this.controller.getCaretOffset(),
              style: { fontSize: 24 }
            });
          })
      }
      .width('100%')
      .height('5%')

      Row({ space: 6 }) {
        Button('列出所有Span')
          .fontSize(11)
          .onClick(() => {
            let spans = this.controller.getSpans({ start: 0, end: -1 });
            this.spanList = '';
            let count = 0;
            spans?.forEach(item => {
              count++;
              if (typeof (item as RichEditorImageSpanResult)['imageStyle'] != 'undefined') {
                this.spanList += '[img] ';
              } else if (typeof (item as RichEditorTextSpanResult)['symbolSpanStyle'] != 'undefined') {
                this.spanList += '[sym] ';
              } else {
                this.spanList += '[txt:' + (item as RichEditorTextSpanResult).value + '] ';
              }
            });
            this.spanCount = '' + count;
          })
        Button('删除所有图片')
          .fontSize(11)
          .onClick(() => {
            let spans = this.controller.getSpans({ start: 0, end: -1 });
            spans?.forEach(item => {
              if (typeof (item as RichEditorImageSpanResult)['imageStyle'] != 'undefined') {
                let pos = (item as RichEditorImageSpanResult).spanPosition;
                this.controller.deleteSpans({ start: pos.spanRange[0], end: pos.spanRange[1] });
              }
            });
          })
        Button('删除所有Symbol')
          .fontSize(11)
          .onClick(() => {
            let spans = this.controller.getSpans({ start: 0, end: -1 });
            spans?.forEach(item => {
              if (typeof (item as RichEditorTextSpanResult)['symbolSpanStyle'] != 'undefined') {
                let pos = (item as RichEditorTextSpanResult).spanPosition;
                this.controller.deleteSpans({ start: pos.spanRange[0], end: pos.spanRange[1] });
              }
            });
          })
        Button('清空全部')
          .fontSize(11)
          .onClick(() => {
            this.controller.deleteSpans({ start: 0, end: -1 });
            this.spanList = '';
            this.spanCount = '0';
          })
      }
      .width('100%')
      .height('5%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('多Span管理示例\n', {
            style: { fontColor: Color.Orange, fontSize: 18 }
          });
          this.controller.addImageSpan($r('app.media.startIcon'), {
            imageStyle: { size: ['40px', '40px'] }
          });
          this.controller.addTextSpan('文本', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
          this.controller.addSymbolSpan($r('sys.symbol.ohos_trash'), {
            style: { fontSize: 24 }
          });
        })
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('70%')
    }
    .width('100%')
    .height('100%')
  }
}
