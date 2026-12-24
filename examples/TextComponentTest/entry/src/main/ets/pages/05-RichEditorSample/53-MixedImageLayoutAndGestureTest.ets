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
struct MixedImageLayoutAndGesture {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  @State gestureInfo: string = '无手势';
  private start: number = -1;
  private end: number = -1;
  @State message: string = '[-1, -1]';

  build() {
    Column() {
      Column() {
        Text('gesture: ' + this.gestureInfo)
          .width('100%').fontSize(12).fontColor(Color.Gray)
        Text('selection: ' + this.message)
          .width('100%').fontSize(12).fontColor(Color.Blue)
      }
      .width('100%')
      .height('8%')

      Row({ space: 8 }) {
        Button('改图片大小')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              imageStyle: { size: ['80px', '80px'] }
            });
          })
        Button('改图片圆角')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              imageStyle: {
                layoutStyle: { borderRadius: 20 }
              }
            });
          })
        Button('改文本垂直居中')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateParagraphStyle({
              start: this.start,
              end: this.end,
              style: { textVerticalAlign: TextVerticalAlign.CENTER }
            });
          })
        Button('改字号')
          .fontSize(11)
          .onClick(() => {
            this.controller.updateSpanStyle({
              start: this.start,
              end: this.end,
              textStyle: { fontSize: 28 }
            });
          })
      }
      .width('100%')
      .height('6%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addImageSpan($r('app.media.startIcon'), {
            imageStyle: {
              size: ['50px', '50px'],
              layoutStyle: { margin: 5, borderRadius: 10 }
            },
            gesture: {
              onClick: () => {
                this.gestureInfo = '图片被点击';
              },
              onLongPress: () => {
                this.gestureInfo = '图片被长按';
              }
            },
            onHover: (status) => {
              this.gestureInfo = '图片悬停: ' + status;
            }
          });
          this.controller.addTextSpan('  图文混排示例文本', {
            style: { fontColor: Color.Black, fontSize: 16 },
            gesture: {
              onClick: () => {
                this.gestureInfo = '文本被点击';
              },
              onLongPress: () => {
                this.gestureInfo = '文本被长按';
              }
            }
          });
          this.controller.addTextSpan('\n第二行文本内容', {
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
        .height('76%')
    }
    .width('100%')
    .height('100%')
  }
}
