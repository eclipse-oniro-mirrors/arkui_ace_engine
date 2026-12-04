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

// TextInput 表单场景：登录表单综合示例
// 1. 用户名 + 密码输入
// 2. 输入校验与错误提示
// 3. EnterKeyType 换行流转
// 4. 提交结果反馈
@Entry
@Component
struct FormScene {
  @State userName: string = '';
  @State userPhone: string = '';
  @State userPassword: string = '';
  @State nameError: string = '';
  @State phoneError: string = '';
  @State pwdError: string = '';
  @State formResult: string = '';
  @State agreed: boolean = false;
  @State submitting: boolean = false;

  private validateName(): boolean {
    if (this.userName.length === 0) {
      this.nameError = '用户名不能为空';
      return false;
    }
    if (this.userName.length < 3) {
      this.nameError = '用户名至少 3 个字符';
      return false;
    }
    this.nameError = '';
    return true;
  }

  private validatePhone(): boolean {
    if (this.userPhone.length === 0) {
      this.phoneError = '手机号不能为空';
      return false;
    }
    if (!/^1[0-9]{10}$/.test(this.userPhone)) {
      this.phoneError = '请输入 11 位有效手机号';
      return false;
    }
    this.phoneError = '';
    return true;
  }

  private validatePassword(): boolean {
    if (this.userPassword.length === 0) {
      this.pwdError = '密码不能为空';
      return false;
    }
    if (this.userPassword.length < 8) {
      this.pwdError = '密码至少 8 位';
      return false;
    }
    this.pwdError = '';
    return true;
  }

  private submitForm(): void {
    let nameOk = this.validateName();
    let phoneOk = this.validatePhone();
    let pwdOk = this.validatePassword();
    if (!nameOk || !phoneOk || !pwdOk) {
      this.formResult = '校验未通过，请检查标红项';
      return;
    }
    if (!this.agreed) {
      this.formResult = '请先勾选用户协议';
      return;
    }
    this.submitting = true;
    this.formResult = '提交中...';
  }

  build() {
    Scroll() {
      Column() {
        Text('账号注册')
          .fontSize(26)
          .fontWeight(FontWeight.Bold)
          .fontColor('#182431')
          .margin({ top: 32, bottom: 24 })

        // ---------- 用户名 ----------
        Text('用户名')
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .width('100%')
          .margin({ bottom: 6 })

        TextInput({ text: this.userName, placeholder: '3-20 位字母、数字或下划线' })
          .enterKeyType(EnterKeyType.Next)
          .maxLength(20)
          .width('100%')
          .height(48)
          .backgroundColor(this.nameError.length > 0 ? '#1AE84026' : '#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.userName = value;
            if (this.nameError.length > 0) {
              this.validateName();
            }
          })
          .onSubmit(() => {
            this.validateName();
          })

        Text(this.nameError)
          .fontSize(12)
          .fontColor('#E84026')
          .width('100%')
          .margin({ top: 4, bottom: 8 })
          .visibility(this.nameError.length > 0 ? Visibility.Visible : Visibility.None)

        // ---------- 手机号 ----------
        Text('手机号')
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .width('100%')
          .margin({ bottom: 6 })

        TextInput({ text: this.userPhone, placeholder: '11 位手机号码' })
          .type(InputType.PhoneNumber)
          .enterKeyType(EnterKeyType.Next)
          .maxLength(11)
          .width('100%')
          .height(48)
          .backgroundColor(this.phoneError.length > 0 ? '#1AE84026' : '#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.userPhone = value;
            if (this.phoneError.length > 0) {
              this.validatePhone();
            }
          })

        Text(this.phoneError)
          .fontSize(12)
          .fontColor('#E84026')
          .width('100%')
          .margin({ top: 4, bottom: 8 })
          .visibility(this.phoneError.length > 0 ? Visibility.Visible : Visibility.None)

        // ---------- 密码 ----------
        Text('密码')
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .width('100%')
          .margin({ bottom: 6 })

        TextInput({ text: this.userPassword, placeholder: '至少 8 位，建议字母 + 数字' })
          .type(InputType.Password)
          .enterKeyType(EnterKeyType.Done)
          .maxLength(20)
          .width('100%')
          .height(48)
          .backgroundColor(this.pwdError.length > 0 ? '#1AE84026' : '#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.userPassword = value;
            if (this.pwdError.length > 0) {
              this.validatePassword();
            }
          })
          .onSubmit(() => {
            this.submitForm();
          })

        Text(this.pwdError)
          .fontSize(12)
          .fontColor('#E84026')
          .width('100%')
          .margin({ top: 4, bottom: 8 })
          .visibility(this.pwdError.length > 0 ? Visibility.Visible : Visibility.None)

        // ---------- 协议与提交 ----------
        Row({ space: 8 }) {
          Toggle({ type: ToggleType.Checkbox, isOn: this.agreed })
            .onChange((isOn: boolean) => {
              this.agreed = isOn;
            })

          Text('我已阅读并同意《用户协议》与《隐私政策》')
            .fontSize(13)
            .fontColor('#66182431')
        }
        .width('100%')
        .margin({ top: 8, bottom: 16 })

        Button(this.submitting ? '提交中...' : '注 册')
          .fontSize(16)
          .fontWeight(FontWeight.Medium)
          .width('100%')
          .height(48)
          .backgroundColor(this.submitting ? '#999999' : '#007DFF')
          .margin({ top: 8 })
          .onClick(() => {
            this.submitForm();
          })

        Text(this.formResult)
          .fontSize(14)
          .fontColor(this.formResult === '提交中...' ? '#66182431' :
            this.formResult.length === 0 ? '#66182431' : '#E84026')
          .width('100%')
          .textAlign(TextAlign.Center)
          .margin({ top: 12 })
      }
      .width('100%')
      .padding({ left: 24, right: 24, bottom: 32 })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F1F3F5')
    .align(Alignment.Top)
  }
}
