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
struct MixedImageAndTextStyle {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';
  @State decoIndex: number = 0;
  private decoList: TextDecorationType[] = [
    TextDecorationType.Underline,
    TextDecorationType.LineThrough,
    TextDecorationType.None
  ];
  private decoLabel: string[] = ['Underline', 'LineThrough', 'None'];

  build() {
    Column() {
      Text('selection: ' + this.message + ' | decoration: ' + this.decoLabel[this.decoIndex])
        .width('100%')
        .fontSize(13)
        .fontColor(Color.Gray)
        .height('6%')

      Row({ space: 8 }) {
        Button('改图片大小')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              imageStyle: { size: ['80px', '80px'] }
            });
          })
        Button('改字号24')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontSize: 24 }
            });
          })
        Button('改颜色')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontColor: Color.Purple }
            });
          })
        Button('装饰线:' + this.decoLabel[this.decoIndex])
          .fontSize(12)
          .onClick(() => {
            this.decoIndex = (this.decoIndex + 1) % this.decoList.length;
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: {
                decoration: {
                  type: this.decoList[this.decoIndex],
                  color: Color.Red
                }
              }
            });
          })
      }
      .width('100%')
      .height('8%')

      Row({ space: 8 }) {
        Button('居中对齐')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: { textAlign: TextAlign.Center }
            });
          })
        Button('行高40')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { lineHeight: 40 }
            });
          })
        Button('字间距2')
          .fontSize(12)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { letterSpacing: 2 }
            });
          })
      }
      .width('100%')
      .height('8%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('图文混排样式示例：', {
            style: { fontColor: Color.Black, fontSize: 18 }
          });
          this.controller.addImageSpan($r('app.media.startIcon'), {
            imageStyle: { size: ['50px', '50px'] }
          });
          this.controller.addTextSpan('选中文本或图片后可调整样式。', {
            style: { fontColor: Color.Blue, fontSize: 16 }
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
        .height('68%')
    }
    .width('100%')
    .height('100%')
  }
}
