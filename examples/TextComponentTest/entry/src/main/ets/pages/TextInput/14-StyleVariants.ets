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

// TextInput 风格变体：
// 1. 填充式（浅灰底）输入框
// 2. 描边式输入框
// 3. 下划线式输入框
// 4. 带前后缀图标的输入框
@Entry
@Component
struct StyleVariants {
  @State filledText: string = '';
  @State outlineText: string = '';
  @State underlineText: string = '';
  @State prefixText: string = '';
  @State priceText: string = '';

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 填充式 ----------
        Text('1. 填充式输入框')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('浅色底 + 大圆角，视觉轻量，适合内容区表单。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: this.filledText, placeholder: '昵称' })
          .width('100%')
          .height(48)
          .backgroundColor('#F5F6F7')
          .borderRadius(24)
          .padding({ left: 20, right: 20 })
          .onChange((value: string) => {
            this.filledText = value;
          })

        // ---------- 2. 描边式 ----------
        Text('2. 描边式输入框')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('白底 + 细边框，聚焦时可配合事件切换描边色。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: this.outlineText, placeholder: '邮箱' })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .border({ width: 1, color: '#33000000' })
          .padding({ left: 16, right: 16 })
          .onChange((value: string) => {
            this.outlineText = value;
          })

        // ---------- 3. 下划线式 ----------
        Text('3. 下划线式输入框')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('去除圆角背景，仅保留底部 2px 分隔线，适合极简页面。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column() {
          TextInput({ text: this.underlineText, placeholder: '姓名' })
            .width('100%')
            .height(44)
            .backgroundColor(Color.Transparent)
            .borderRadius(0)
            .padding({ left: 4, right: 4 })
            .onChange((value: string) => {
              this.underlineText = value;
            })
        }
        .width('100%')
        .border({ width: { bottom: 2 }, color: '#182431' })

        // ---------- 4. 前缀图标 ----------
        Text('4. 带前缀图标的输入框')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('Row 包裹图标与输入框，输入框通过 layoutWeight 撑满剩余空间。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Row({ space: 8 }) {
          Text('👤')
            .fontSize(18)
            .width(28)
            .textAlign(TextAlign.Center)

          TextInput({ text: this.prefixText, placeholder: '用户名' })
            .layoutWeight(1)
            .height(44)
            .backgroundColor('#FFFFFF')
            .borderRadius(8)
            .onChange((value: string) => {
              this.prefixText = value;
            })
        }
        .width('100%')
        .padding(8)
        .backgroundColor('#FFFFFF')
        .borderRadius(12)

        // ---------- 5. 后缀单位 ----------
        Text('5. 带后缀单位的输入框')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('金额输入限定数字，右侧展示单位，输入时实时换算。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Row({ space: 8 }) {
          TextInput({ text: this.priceText, placeholder: '0' })
            .layoutWeight(1)
            .height(44)
            .backgroundColor('#FFFFFF')
            .borderRadius(8)
            .type(InputType.Number)
            .maxLength(8)
            .textAlign(TextInputTextAlign.End)
            .onChange((value: string) => {
              this.priceText = value;
            })

          Text('元')
            .fontSize(14)
            .fontColor('#182431')
            .width(28)
        }
        .width('100%')

        Text(this.priceText.length === 0 ? '尚未输入金额' :
          '输入金额：' + this.priceText + ' 元（折扣价 ' +
          (Math.round(parseFloat(this.priceText) * 95) / 100).toString() + ' 元）')
          .fontSize(13)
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
