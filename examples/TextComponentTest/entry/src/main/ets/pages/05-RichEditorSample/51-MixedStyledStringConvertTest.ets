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

import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct MixedStyledStringConvert {
  spanController: RichEditorController = new RichEditorController();
  spanOptions: RichEditorOptions = { controller: this.spanController };
  styledController: RichEditorStyledStringController = new RichEditorStyledStringController();
  styledOptions: RichEditorStyledStringOptions = { controller: this.styledController };
  @State resultText: string = '等待操作';

  build() {
    Column({ space: 8 }) {
      Text('result: ' + this.resultText)
        .width('100%')
        .fontSize(13)
        .fontColor(Color.Gray)

      Row({ space: 8 }) {
        Button('初始化Span组件')
          .fontSize(12)
          .onClick(() => {
            this.spanController.addTextSpan('Span模式文本', {
              style: { fontColor: Color.Orange, fontSize: 20 }
            });
            this.resultText = 'Span组件已初始化';
          })
        Button('toStyledString')
          .fontSize(12)
          .onClick(() => {
            let styled = this.spanController.toStyledString();
            if (styled != undefined) {
              this.styledController.setStyledString(styled);
              this.resultText = '已转换为StyledString并设置到下方组件';
            } else {
              this.resultText = '转换失败';
            }
          })
        Button('获取StyledString内容')
          .fontSize(12)
          .onClick(() => {
            let styled = this.styledController.getStyledString();
            if (styled != undefined) {
              this.resultText = '长度: ' + styled.length;
            } else {
              this.resultText = '无内容';
            }
          })
      }
      .width('100%')

      Row({ space: 8 }) {
        Button('fromStyledString')
          .fontSize(12)
          .onClick(() => {
            let styled = this.styledController.getStyledString();
            if (styled != undefined) {
              this.spanController.fromStyledString(styled);
              this.resultText = '已从StyledString恢复到Span组件';
            }
          })
        Button('清空Span组件')
          .fontSize(12)
          .onClick(() => {
            let spans = this.spanController.getSpans({ start: 0, end: -1 });
            spans?.forEach(item => {
              if (typeof (item as RichEditorTextSpanResult)['value'] != 'undefined') {
                let pos = (item as RichEditorTextSpanResult).spanPosition;
                this.spanController.deleteSpans({
                  start: pos.spanRange[0],
                  end: pos.spanRange[1]
                });
              }
            });
            this.resultText = '已清空';
          })
      }
      .width('100%')

      Text('Span模式RichEditor:')
        .fontSize(12)
        .fontColor(Color.Blue)
        .width('100%')
      RichEditor(this.spanOptions)
        .borderWidth(1)
        .borderColor(Color.Red)
        .width('100%')
        .height('30%')

      Text('StyledString模式RichEditor:')
        .fontSize(12)
        .fontColor(Color.Blue)
        .width('100%')
      RichEditor(this.styledOptions)
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('30%')
    }
    .width('100%')
    .height('100%')
    .padding(8)
  }
}
