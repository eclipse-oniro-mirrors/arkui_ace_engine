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
struct MixedContentExport {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  @State exportResult: string = '等待导出';
  @State spanSummary: string = '';

  build() {
    Column() {
      Text('export: ' + this.exportResult)
        .width('100%')
        .fontSize(12)
        .fontColor(Color.Gray)
        .height('5%')

      Text('summary: ' + this.spanSummary)
        .width('100%')
        .fontSize(11)
        .fontColor(Color.Blue)
        .height('8%')

      Row({ space: 6 }) {
        Button('导出纯文本')
          .fontSize(11)
          .onClick(() => {
            let spans = this.controller.getSpans({ start: 0, end: -1 });
            let text = '';
            spans?.forEach(item => {
              if (typeof (item as RichEditorImageSpanResult)['imageStyle'] != 'undefined') {
                text += '[图]';
              } else if (typeof (item as RichEditorTextSpanResult)['symbolSpanStyle'] != 'undefined') {
                text += '[符]';
              } else {
                text += (item as RichEditorTextSpanResult).value;
              }
            });
            this.exportResult = text;
          })
        Button('导出带样式JSON')
          .fontSize(11)
          .onClick(() => {
            let spans = this.controller.getSpans({ start: 0, end: -1 });
            let info = '';
            spans?.forEach(item => {
              if (typeof (item as RichEditorImageSpanResult)['imageStyle'] != 'undefined') {
                info += JSON.stringify((item as RichEditorImageSpanResult).imageStyle) + '\n';
              } else {
                info += JSON.stringify((item as RichEditorTextSpanResult).textStyle) + '\n';
              }
            });
            this.exportResult = info || 'empty';
          })
        Button('统计内容')
          .fontSize(11)
          .onClick(() => {
            let spans = this.controller.getSpans({ start: 0, end: -1 });
            let txtCount = 0;
            let imgCount = 0;
            let symCount = 0;
            spans?.forEach(item => {
              if (typeof (item as RichEditorImageSpanResult)['imageStyle'] != 'undefined') {
                imgCount++;
              } else if (typeof (item as RichEditorTextSpanResult)['symbolSpanStyle'] != 'undefined') {
                symCount++;
              } else {
                txtCount++;
              }
            });
            this.spanSummary = '文本:' + txtCount + ' 图片:' + imgCount + ' 符号:' + symCount;
          })
      }
      .width('100%')
      .height('5%')

      Row({ space: 6 }) {
        Button('导出段落信息')
          .fontSize(11)
          .onClick(() => {
            let paras = this.controller.getParagraphs({ start: 0, end: -1 });
            let info = '';
            paras?.forEach(item => {
              if (typeof (item as RichEditorParagraphResult)['style'] != 'undefined') {
                let style = (item as RichEditorParagraphResult)['style'];
                info += '[align:' + style.textAlign;
                if (style.leadingMargin != undefined) {
                  info += ' margin:' + style.leadingMargin;
                }
                info += '] ';
              }
            });
            this.spanSummary = info || 'none';
          })
        Button('导出StyledString')
          .fontSize(11)
          .onClick(() => {
            let styled = this.controller.toStyledString();
            if (styled != undefined) {
              this.exportResult = 'StyledString长度: ' + styled.length;
            }
          })
        Button('获取选中范围')
          .fontSize(11)
          .onClick(() => {
            let sel = this.controller.getSelection();
            this.spanSummary = 'selection: [' + sel.selection[0] + ',' + sel.selection[1] + ']';
          })
      }
      .width('100%')
      .height('5%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('内容导出示例\n', {
            style: { fontColor: Color.Orange, fontSize: 18 },
            paragraphStyle: { textAlign: TextAlign.Center }
          });
          this.controller.addTextSpan('支持导出纯文本、', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
          this.controller.addImageSpan($r('app.media.startIcon'), {
            imageStyle: { size: ['30px', '30px'] }
          });
          this.controller.addTextSpan('图片、', {
            style: { fontColor: Color.Red, fontSize: 16 }
          });
          this.controller.addSymbolSpan($r('sys.symbol.ohos_trash'), {
            style: { fontSize: 20 }
          });
          this.controller.addTextSpan('和段落信息。', {
            style: { fontColor: Color.Blue, fontSize: 16 }
          });
        })
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('67%')
    }
    .width('100%')
    .height('100%')
  }
}
