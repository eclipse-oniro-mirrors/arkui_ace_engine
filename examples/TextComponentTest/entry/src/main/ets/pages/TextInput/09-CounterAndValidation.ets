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

// TextInput 计数与校验：
// 1. showCounter 字数统计
// 2. onChange 手动实现字数统计
// 3. 常见格式校验：手机号、邮箱、身份证
@Entry
@Component
struct CounterAndValidation {
  @State bioText: string = '';
  @State bioCount: number = 0;
  @State phoneText: string = '';
  @State emailText: string = '';
  @State idText: string = '';

  @State phoneValid: string = '';
  @State emailValid: string = '';
  @State idValid: string = '';

  build() {
    Scroll() {
      Column() {
        // ---------- 1. showCounter ----------
        Text('1. showCounter 字数统计')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('配合 maxLength 使用，接近上限时右下角高亮提示。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '最多 30 个字' })
          .maxLength(30)
          .showCounter(true)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 2. 手动字数统计 ----------
        Text('2. onChange 手动字数统计')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ text: this.bioText, placeholder: '介绍一下自己（50 字以内）' })
          .maxLength(50)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.bioText = value;
            this.bioCount = value.length;
          })

        Row() {
          Progress({ value: this.bioCount, total: 50, type: ProgressType.Linear })
            .width('60%')
            .color(this.bioCount >= 50 ? '#E84026' : '#007DFF')

          Text(this.bioCount.toString() + ' / 50')
            .fontSize(13)
            .fontColor(this.bioCount >= 50 ? '#E84026' : '#66182431')
            .margin({ left: 12 })
        }
        .width('100%')
        .margin({ top: 8 })

        // ---------- 3. 手机号校验 ----------
        Text('3. 手机号校验')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ text: this.phoneText, placeholder: '请输入手机号' })
          .type(InputType.PhoneNumber)
          .maxLength(11)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.phoneText = value;
            if (value.length === 0) {
              this.phoneValid = '';
            } else {
              this.phoneValid = /^1[3-9][0-9]{9}$/.test(value) ? '手机号有效' : '手机号格式有误';
            }
          })

        Text(this.phoneValid)
          .fontSize(13)
          .fontColor(this.phoneValid === '手机号有效' ? '#00B42A' : '#E84026')
          .width('100%')
          .margin({ top: 4 })

        // ---------- 4. 邮箱校验 ----------
        Text('4. 邮箱校验')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ text: this.emailText, placeholder: '请输入邮箱' })
          .type(InputType.Email)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.emailText = value;
            if (value.length === 0) {
              this.emailValid = '';
            } else {
              this.emailValid = /^[\w.-]+@[\w-]+(\.[\w-]+)+$/.test(value) ? '邮箱有效' : '邮箱格式有误';
            }
          })

        Text(this.emailValid)
          .fontSize(13)
          .fontColor(this.emailValid === '邮箱有效' ? '#00B42A' : '#E84026')
          .width('100%')
          .margin({ top: 4 })

        // ---------- 5. 身份证校验 ----------
        Text('5. 身份证号校验')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ text: this.idText, placeholder: '请输入 18 位身份证号' })
          .maxLength(18)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.idText = value;
            if (value.length === 0) {
              this.idValid = '';
            } else {
              this.idValid = /^[0-9]{17}[0-9X]$/.test(value) ? '格式有效' : '格式有误';
            }
          })

        Text(this.idValid)
          .fontSize(13)
          .fontColor(this.idValid === '格式有效' ? '#00B42A' : '#E84026')
          .width('100%')
          .margin({ top: 4 })

        // ---------- 汇总 ----------
        Button('重置全部输入')
          .fontSize(14)
          .width('100%')
          .height(40)
          .backgroundColor('#999999')
          .margin({ top: 24 })
          .onClick(() => {
            this.bioText = '';
            this.bioCount = 0;
            this.phoneText = '';
            this.emailText = '';
            this.idText = '';
            this.phoneValid = '';
            this.emailValid = '';
            this.idValid = '';
          })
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
