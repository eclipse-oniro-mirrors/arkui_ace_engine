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
struct MixedTypingAndInputControl {
  controller: RichEditorController = new RichEditorController();
  options: RichEditorOptions = { controller: this.controller };
  @State logContent: string = '';
  @State enterKeyTypeIndex: number = 0;
  private enterKeyTypes: EnterKeyType[] = [
    EnterKeyType.Go, EnterKeyType.Search, EnterKeyType.Send, EnterKeyType.Done
  ];
  private enterKeyNames: string[] = ['Go', 'Search', 'Send', 'Done'];

  build() {
    Column() {
      Scroll() {
        Text(this.logContent).fontSize(11).fontColor(Color.Gray)
      }
      .height('15%')
      .scrollable(ScrollDirection.FREE)
      .border({ color: Color.Red, width: 1 })
      .width('100%')

      Text('enterKeyType: ' + this.enterKeyNames[this.enterKeyTypeIndex])
        .width('100%')
        .fontSize(12)
        .fontColor(Color.Blue)
        .height('4%')

      Row({ space: 6 }) {
        Button('切换回车键')
          .fontSize(11)
          .onClick(() => {
            this.enterKeyTypeIndex = (this.enterKeyTypeIndex + 1) % this.enterKeyTypes.length;
          })
        Button('设置预设样式')
          .fontSize(11)
          .onClick(() => {
            this.controller.setTypingStyle({
              fontColor: Color.Green,
              fontSize: 18,
              fontWeight: FontWeight.Medium
            });
            this.logContent += '\n已设置预设样式';
          })
        Button('设置预设段落')
          .fontSize(11)
          .onClick(() => {
            this.controller.setTypingParagraphStyle({
              textAlign: TextAlign.Center
            });
            this.logContent += '\n已设置预设段落居中';
          })
      }
      .width('100%')
      .height('5%')

      Row({ space: 6 }) {
        Button('停止编辑')
          .fontSize(11)
          .onClick(() => {
            this.controller.stopEditing();
            this.logContent += '\n已停止编辑';
          })
        Button('查看编辑状态')
          .fontSize(11)
          .onClick(() => {
            this.logContent += '\nisEditing: ' + this.controller.isEditing();
          })
        Button('清空日志')
          .fontSize(11)
          .onClick(() => {
            this.logContent = '';
          })
      }
      .width('100%')
      .height('5%')

      RichEditor(this.options)
        .onReady(() => {
          this.controller.addTextSpan('输入控制与预设混合示例\n', {
            style: { fontColor: Color.Orange, fontSize: 18 }
          });
          this.controller.addTextSpan('输入文本时可触发各类输入回调。', {
            style: { fontColor: Color.Black, fontSize: 16 }
          });
        })
        .enterKeyType(this.enterKeyTypes[this.enterKeyTypeIndex])
        .onSubmit((enterKey: EnterKeyType, event: SubmitEvent) => {
          this.logContent += '\nonSubmit: ' + enterKey;
          this.controller.addTextSpan(' [submitted]', {
            style: { fontColor: Color.Red, fontSize: 14 }
          });
          event.keepEditableState();
        })
        .aboutToIMEInput((value: RichEditorInsertValue) => {
          this.logContent += '\naboutToIMEInput: ' + value.insertValue;
          return true;
        })
        .onIMEInputComplete((value: RichEditorTextSpanResult) => {
          this.logContent += '\nonIMEInputComplete: ' + value.value;
        })
        .onEditingChange((isEditing: boolean) => {
          this.logContent += '\nonEditingChange: ' + isEditing;
        })
        .placeholder('请输入内容...', {
          fontColor: Color.Gray,
          font: { size: 14 }
        })
        .borderWidth(1)
        .borderColor(Color.Green)
        .width('100%')
        .height('61%')
    }
    .width('100%')
    .height('100%')
  }
}
