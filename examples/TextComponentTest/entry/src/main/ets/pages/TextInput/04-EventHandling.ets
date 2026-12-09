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

// TextInput 事件处理：
// 1. onChange 输入内容变化
// 2. onSubmit 键盘回车提交
// 3. onEditChange 输入态切换
// 4. onFocus / onBlur 焦点事件
// 5. onCopy / onCut / onPaste 剪贴板事件
@Entry
@Component
struct EventHandling {
  @State changeLog: string = '尚未输入';
  @State changeCount: number = 0;
  @State submitLog: string = '未提交';
  @State editState: boolean = false;
  @State focusLog: string = '未获取焦点';
  @State clipLog: string = '无剪贴板操作';

  build() {
    Scroll() {
      Column() {
        // ---------- 1. onChange ----------
        Text('1. onChange 输入变化事件')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('输入内容每次变化都会触发回调，携带最新文本。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '输入并观察下方日志' })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.changeCount += 1;
            this.changeLog = '第 ' + this.changeCount.toString() + ' 次变化：' + value;
          })

        Text(this.changeLog)
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ top: 8 })

        Button('清空日志')
          .fontSize(14)
          .backgroundColor('#999999')
          .margin({ top: 8 })
          .onClick(() => {
            this.changeCount = 0;
            this.changeLog = '尚未输入';
          })

        // ---------- 2. onSubmit ----------
        Text('2. onSubmit 键盘提交事件')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '输入后按回车键' })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onSubmit((enterKey: EnterKeyType, event: SubmitEvent) => {
            this.submitLog = '回车类型：' + enterKey.toString() + '，内容：' + event.value;
            event.keepEditable(false);
          })

        Text(this.submitLog)
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ top: 8 })

        // ---------- 3. onEditChange ----------
        Text('3. onEditChange 输入状态变化')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '点击进入输入态，点击其他区域退出' })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onEditChange((isEditing: boolean) => {
            this.editState = isEditing;
          })

        Row({ space: 8 }) {
          Circle({ width: 10, height: 10 })
            .fill(this.editState ? '#00B42A' : '#999999')

          Text(this.editState ? '正在输入（键盘弹出）' : '未在输入（键盘收起）')
            .fontSize(14)
            .fontColor(this.editState ? '#00B42A' : '#999999')
        }
        .width('100%')
        .margin({ top: 8 })

        // ---------- 4. onFocus / onBlur ----------
        Text('4. onFocus / onBlur 焦点事件')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '点击我获取焦点' })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onFocus(() => {
            this.focusLog = '获得焦点';
          })
          .onBlur(() => {
            this.focusLog = '失去焦点';
          })

        Text(this.focusLog)
          .fontSize(14)
          .fontColor(this.focusLog === '获得焦点' ? '#007DFF' : '#E84026')
          .width('100%')
          .margin({ top: 8 })

        // ---------- 5. 剪贴板事件 ----------
        Text('5. onCopy / onCut / onPaste 剪贴板事件')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ text: '长按我进行复制或粘贴操作' })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onCopy((value: string) => {
            this.clipLog = 'onCopy：' + value;
          })
          .onCut((value: string) => {
            this.clipLog = 'onCut：' + value;
          })
          .onPaste((value: string) => {
            this.clipLog = 'onPaste：' + value;
          })

        Text(this.clipLog)
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ top: 8 })
      }
      .width('100%')
      .padding({ left: 16, right: 16, bottom: 32 })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F1F3F5')
    .align(Alignment.Top)
  }
}
