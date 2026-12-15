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

// TextInput 回车键类型：
// 1. EnterKeyType 各枚举与键盘回车键文案
// 2. onSubmit 提交事件联动
// 3. 多输入框回车流转
@Entry
@Component
struct EnterKeyScene {
  @State account: string = '';
  @State code: string = '';
  @State submitLog: string = '尚未提交';

  build() {
    Scroll() {
      Column() {
        // ---------- 1. Go ----------
        Text('1. EnterKeyType.Go 前往')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('回车键显示「前往」，适合跳转类操作。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: this.account, placeholder: '输入网址或账号' })
          .enterKeyType(EnterKeyType.Go)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.account = value;
          })
          .onSubmit(() => {
            this.submitLog = 'Go 提交：' + this.account;
          })

        // ---------- 2. Search ----------
        Text('2. EnterKeyType.Search 搜索')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('回车键显示「搜索」，配合搜索场景使用。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '输入搜索关键词' })
          .enterKeyType(EnterKeyType.Search)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onSubmit(() => {
            this.submitLog = 'Search 提交';
          })

        // ---------- 3. Send ----------
        Text('3. EnterKeyType.Send 发送')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('回车键显示「发送」，适合聊天、评论场景。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '输入要发送的消息' })
          .enterKeyType(EnterKeyType.Send)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onSubmit(() => {
            this.submitLog = 'Send 提交';
          })

        // ---------- 4. Next / Done ----------
        Text('4. Next / Done 表单流转')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('账号框回车后应流转到验证码框，验证码框回车直接完成。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: this.account, placeholder: '账号（回车跳下一项）' })
          .enterKeyType(EnterKeyType.Next)
          .maxLength(20)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ bottom: 8 })
          .onChange((value: string) => {
            this.account = value;
          })
          .onSubmit(() => {
            this.submitLog = '账号已填写，请继续输入验证码';
          })

        TextInput({ text: this.code, placeholder: '验证码（回车完成）' })
          .enterKeyType(EnterKeyType.Done)
          .maxLength(6)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .type(InputType.Number)
          .onChange((value: string) => {
            this.code = value;
          })
          .onSubmit(() => {
            if (this.code.length < 6) {
              this.submitLog = '验证码不足 6 位，提交取消';
            } else {
              this.submitLog = '提交成功：' + this.account + ' / ' + this.code;
            }
          })

        // ---------- 5. 提交日志 ----------
        Text('5. 提交日志')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text(this.submitLog)
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .padding(12)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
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
