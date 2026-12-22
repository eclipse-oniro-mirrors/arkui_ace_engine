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
struct MixedDocumentEditor {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';
  @State paraCount: string = '0';
  private headingStyle: RichEditorTextStyle = {
    fontColor: Color.Black,
    fontSize: 24,
    fontWeight: FontWeight.Bold
  };
  private bodyStyle: RichEditorTextStyle = {
    fontColor: Color.Gray,
    fontSize: 16,
    fontWeight: FontWeight.Normal
  };

  build() {
    Column() {
      Column() {
        Text('selection: ' + this.message)
          .width('100%').fontSize(12).fontColor(Color.Gray)
        Text('paragraphs: ' + this.paraCount)
          .width('100%').fontSize(12).fontColor(Color.Blue)
      }
      .width('100%')
      .height('8%')

      Row({ space: 6 }) {
        Button('插入标题')
          .fontSize(11)
          .onClick(() => {
            let offset = this.controller.getCaretOffset();
            this.controller.addTextSpan('\n文档标题\n', {
              offset: offset,
              style: this.headingStyle,
              paragraphStyle: {
                textAlign: TextAlign.Center,
                leadingMargin: 12
              }
            });
          })
        Button('插入正文')
          .fontSize(11)
          .onClick(() => {
            let offset = this.controller.getCaretOffset();
            this.controller.addTextSpan('这是一段正文内容，用于演示文档编辑。\n', {
              offset: offset,
              style: this.bodyStyle,
              paragraphStyle: {
                textAlign: TextAlign.Start,
                leadingMargin: 8
              }
            });
          })
        Button('插入图片')
          .fontSize(11)
          .onClick(() => {
            let offset = this.controller.getCaretOffset();
            this.controller.addImageSpan($r('app.media.startIcon'), {
              offset: offset,
              imageStyle: {
                size: ['60px', '60px'],
                layoutStyle: { margin: 5, borderRadius: 8 }
              }
            });
          })
      }
      .width('100%')
      .height('6%')

      Row({ space: 6 }) {
        Button('选中段落加缩进')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: { leadingMargin: 24 }
            });
          })
        Button('选中段落左对齐')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: { textAlign: TextAlign.Start }
            });
          })
        Button('统计段落')
          .fontSize(11)
          .onClick(() => {
            let paragraphs = this.controller.getParagraphs({ start: 0, end: -1 });
            this.paraCount = '' + paragraphs.length;
          })
        Button('获取选中段信息')
          .fontSize(11)
          .onClick(() => {
            let paragraphs = this.controller.getParagraphs({ start: this.start, end: this.end });
            let info = '';
            paragraphs?.forEach(item => {
              if (typeof (item as RichEditorParagraphResult)['style'] != 'undefined') {
                let style = (item as RichEditorParagraphResult)['style'];
                info += '[align:' + style.textAlign + '] ';
              }
            });
            this.paraCount = info || 'none';
          })
      }
      .width('100%')
      .height('6%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('文档编辑器示例\n', {
            style: { fontColor: Color.Orange, fontSize: 20, fontWeight: FontWeight.Bold },
            paragraphStyle: { textAlign: TextAlign.Center }
          });
        })
        .onSelect((value: RichEditorSelection) => {
          this.start = value.selection[0];
          this.end = value.selection[1];
          this.message = '[' + this.start + ', ' + this.end + ']';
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
