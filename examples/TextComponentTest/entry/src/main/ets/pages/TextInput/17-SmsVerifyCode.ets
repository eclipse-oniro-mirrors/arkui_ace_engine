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

// TextInput 验证码输入场景：
// 1. 分格验证码展示（Stack 覆盖透明输入框）
// 2. 输入联动自动填充格子
// 3. 输满自动校验
// 4. 重新发送倒计时
@Entry
@Component
struct SmsVerifyCode {
  @State codeText: string = '';
  @State verifyResult: string = '';
  @State countdown: number = 0;
  @State phoneText: string = '';

  private codeLength: number = 6;

  private checkCode(): void {
    if (this.codeText.length < this.codeLength) {
      this.verifyResult = '验证码未输满 ' + this.codeLength.toString() + ' 位';
      return;
    }
    if (this.codeText === '123456') {
      this.verifyResult = '校验通过（演示验证码为 123456）';
    } else {
      this.verifyResult = '校验失败，请输入演示验证码 123456';
    }
  }

  private startCountdown(): void {
    this.countdown = 30;
    let timerId: number = setInterval(() => {
      this.countdown -= 1;
      if (this.countdown <= 0) {
        clearInterval(timerId);
        this.countdown = 0;
      }
    }, 1000);
  }

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 手机号 ----------
        Text('1. 绑定手机号')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('输入 11 位手机号后可获取演示验证码。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: this.phoneText, placeholder: '请输入手机号' })
          .type(InputType.PhoneNumber)
          .maxLength(11)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.phoneText = value;
          })

        // ---------- 2. 分格验证码 ----------
        Text('2. 分格验证码输入')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('透明输入框覆盖在格子之上，输入的每一位依次落入格子。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 12 })

        Stack({ alignContent: Alignment.Center }) {
          Row({ space: 8 }) {
            ForEach([0, 1, 2, 3, 4, 5], (index: number) => {
              Text(index < this.codeText.length ? this.codeText.charAt(index) : '')
                .fontSize(24)
                .fontWeight(FontWeight.Bold)
                .fontColor('#182431')
                .width(44)
                .height(52)
                .textAlign(TextAlign.Center)
                .backgroundColor('#FFFFFF')
                .borderRadius(8)
                .border({
                  width: 1,
                  color: index === this.codeText.length ? '#007DFF' : '#33000000'
                })
            }, (index: number) => index.toString())
          }
          .width('100%')
          .justifyContent(FlexAlign.Center)

          TextInput({ text: this.codeText })
            .width('100%')
            .height(52)
            .opacity(0)
            .maxLength(this.codeLength)
            .type(InputType.Number)
            .onChange((value: string) => {
              this.codeText = value;
              if (value.length === this.codeLength) {
                this.checkCode();
              } else {
                this.verifyResult = '';
              }
            })
            .onSubmit(() => {
              this.checkCode();
            })
        }
        .width('100%')

        // ---------- 3. 校验结果 ----------
        Text('3. 校验结果')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text(this.verifyResult.length === 0 ?
          '输满 6 位后自动校验，演示验证码为 123456' : this.verifyResult)
          .fontSize(14)
          .fontColor(this.verifyResult.indexOf('通过') >= 0 ? '#00B42A' :
            this.verifyResult.length === 0 ? '#66182431' : '#E84026')
          .width('100%')
          .padding(12)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 4. 操作按钮 ----------
        Row({ space: 12 }) {
          Button(this.countdown > 0 ?
            this.countdown.toString() + 's 后可重发' : '重新获取验证码')
            .fontSize(13)
            .backgroundColor(this.countdown > 0 ? '#999999' : '#007DFF')
            .enabled(this.countdown === 0)
            .onClick(() => {
              this.startCountdown();
            })

          Button('清空重输')
            .fontSize(13)
            .backgroundColor('#999999')
            .onClick(() => {
              this.codeText = '';
              this.verifyResult = '';
            })
        }
        .width('100%')
        .margin({ top: 16 })

        Text(this.countdown > 0 ? '倒计时：' + this.countdown.toString() + ' 秒' : '倒计时未启动')
          .fontSize(13)
          .fontColor('#99182431')
          .width('100%')
          .margin({ top: 12 })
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
