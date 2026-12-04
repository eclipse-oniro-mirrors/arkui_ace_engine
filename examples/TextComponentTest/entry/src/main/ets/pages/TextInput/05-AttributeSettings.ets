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

// TextInput 常用属性：
// 1. maxLength 最大输入长度
// 2. enabled 是否可用
// 3. focusable 是否可聚焦
// 4. filter 正则输入过滤
// 5. align 光标对齐方式
@Entry
@Component
struct AttributeSettings {
  @State maxLengthValue: number = 10;
  @State enabledValue: boolean = true;
  @State filterText: string = '';

  build() {
    Scroll() {
      Column() {
        // ---------- 1. maxLength ----------
        Text('1. maxLength 最大输入长度')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('超出长度后无法继续输入，滑块可动态调整上限（5-20）。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '最多输入 ' + this.maxLengthValue.toString() + ' 个字符' })
          .maxLength(this.maxLengthValue)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.filterText = value;
          })

        Slider({ value: this.maxLengthValue, min: 5, max: 20, step: 1 })
          .width('100%')
          .margin({ top: 8 })
          .onChange((value: number) => {
            this.maxLengthValue = Math.round(value);
          })

        // ---------- 2. enabled ----------
        Text('2. enabled 是否可用')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('禁用后输入框不可交互，通常呈现置灰样式。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: '禁用状态下的输入框' })
          .enabled(this.enabledValue)
          .width('100%')
          .height(48)
          .backgroundColor(this.enabledValue ? '#FFFFFF' : '#F5F5F5')
          .borderRadius(8)

        Row({ space: 12 }) {
          Toggle({ type: ToggleType.Switch, isOn: this.enabledValue })
            .onChange((isOn: boolean) => {
              this.enabledValue = isOn;
            })

          Text(this.enabledValue ? '当前：可用' : '当前：禁用')
            .fontSize(14)
            .fontColor('#182431')
        }
        .width('100%')
        .margin({ top: 8 })

        // ---------- 3. focusable ----------
        Text('3. focusable 是否可聚焦')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('focusable 为 false 时无法获取焦点，键盘不会弹出。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '不可聚焦的输入框' })
          .focusable(false)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 4. filter ----------
        Text('4. filter 正则输入过滤')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('只允许输入汉字：正则 "^[\\u4e00-\\u9fa5]*$"，非法字符被拦截。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: this.filterText, placeholder: '只能输入汉字' })
          .filter('^[\\u4e00-\\u9fa5]*$')
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.filterText = value;
          })

        Text('当前内容：' + (this.filterText.length === 0 ? '（空）' : this.filterText))
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ top: 8 })

        TextInput({ placeholder: '只允许输入数字和大写字母' })
          .filter('^[0-9A-Z]*$')
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ top: 8 })

        // ---------- 5. align ----------
        Text('5. align 光标对齐方式')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('设置输入内容与光标在输入框中的位置。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '光标居中' })
          .align(TextAlign.Center)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ bottom: 8 })

        TextInput({ placeholder: '光标在右侧' })
          .align(TextAlign.End)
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
