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

// TextInput 输入类型 type(InputType)：
// 不同类型会唤起不同键盘，并带有对应的输入约束与安全策略。
@Entry
@Component
struct InputTypeDemo {
  build() {
    Scroll() {
      Column() {
        // ---------- Normal ----------
        Text('1. InputType.Normal 普通输入')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('默认类型，唤起全键盘，可输入任意字符。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '请输入任意内容' })
          .type(InputType.Normal)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- Email ----------
        Text('2. InputType.Email 邮箱输入')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('唤起带 "@" 与 ".com" 快捷键的键盘，方便输入邮箱。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: 'name@example.com' })
          .type(InputType.Email)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- Number ----------
        Text('3. InputType.Number 数字输入')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '请输入 6 位短信验证码' })
          .type(InputType.Number)
          .maxLength(6)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- PhoneNumber ----------
        Text('4. InputType.PhoneNumber 电话号码')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '请输入 11 位手机号' })
          .type(InputType.PhoneNumber)
          .maxLength(11)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- Password ----------
        Text('5. InputType.Password 密码输入')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('输入内容自动显示为圆点，末尾附带显示/隐藏按钮。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '请输入密码' })
          .type(InputType.Password)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- NumberPassword ----------
        Text('6. InputType.NUMBER_PASSWORD 数字密码')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '请输入数字 PIN 码' })
          .type(InputType.NUMBER_PASSWORD)
          .maxLength(6)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- USER_NAME ----------
        Text('7. InputType.USER_NAME 用户名')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '请输入用户名' })
          .type(InputType.USER_NAME)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- NEW_PASSWORD ----------
        Text('8. InputType.NEW_PASSWORD 新密码')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '8-16 位，需包含大小写字母和数字' })
          .type(InputType.NEW_PASSWORD)
          .passwordRules('begin<=2;size>=8;enlower;enupper;digit')
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- NUMBER_DECIMAL ----------
        Text('10. InputType.NUMBER_DECIMAL 小数输入')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '请输入金额，如 99.99' })
          .type(InputType.NUMBER_DECIMAL)
          .width('100%')
          .height(48)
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
