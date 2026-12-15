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

// TextInput 实用输入场景：
// 1. 数量步进器（输入 + 加减按钮）
// 2. 金额输入与格式化显示
// 3. 备注输入（限制长度 + 实时预览）
@Entry
@Component
struct UtilityScenes {
  @State countText: string = '1';
  @State amountText: string = '';
  @State noteText: string = '';
  @State formatLog: string = '未输入金额';

  private changeCount(delta: number): void {
    let current: number = parseInt(this.countText);
    if (Number.isNaN(current)) {
      current = 1;
    }
    let next: number = current + delta;
    if (next < 1) {
      next = 1;
    }
    if (next > 99) {
      next = 99;
    }
    this.countText = next.toString();
  }

  private formatAmount(value: string): void {
    if (value.length === 0) {
      this.formatLog = '未输入金额';
      return;
    }
    let amount: number = parseFloat(value);
    if (Number.isNaN(amount)) {
      this.formatLog = '金额格式不正确';
      return;
    }
    this.formatLog = '实付金额：￥' + (Math.round(amount * 100) / 100).toString();
  }

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 数量步进器 ----------
        Text('1. 数量步进器')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('输入框限制为数字，配合加减按钮将数量限制在 1 - 99。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Row({ space: 12 }) {
          Button('-')
            .fontSize(18)
            .width(40)
            .height(40)
            .backgroundColor('#F0F0F0')
            .fontColor('#182431')
            .onClick(() => {
              this.changeCount(-1);
            })

          TextInput({ text: this.countText })
            .width(72)
            .height(40)
            .backgroundColor('#FFFFFF')
            .borderRadius(8)
            .type(InputType.Number)
            .maxLength(2)
            .textAlign(TextInputTextAlign.Center)
            .onChange((value: string) => {
              this.countText = value.length === 0 ? '1' : value;
            })

          Button('+')
            .fontSize(18)
            .width(40)
            .height(40)
            .backgroundColor('#F0F0F0')
            .fontColor('#182431')
            .onClick(() => {
              this.changeCount(1);
            })

          Text('件')
            .fontSize(14)
            .fontColor('#66182431')
        }
        .width('100%')
        .justifyContent(FlexAlign.Center)

        // ---------- 2. 金额输入 ----------
        Text('2. 金额输入与换算')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('限定数字键盘，输入后按四舍五入保留两位小数展示。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Row({ space: 8 }) {
          Text('￥')
            .fontSize(18)
            .fontWeight(FontWeight.Bold)
            .fontColor('#182431')

          TextInput({ text: this.amountText, placeholder: '0.00' })
            .layoutWeight(1)
            .height(48)
            .backgroundColor('#FFFFFF')
            .borderRadius(8)
            .type(InputType.NUMBER_DECIMAL)
            .maxLength(10)
            .onChange((value: string) => {
              this.amountText = value;
              this.formatAmount(value);
            })
        }
        .width('100%')

        Text(this.formatLog)
          .fontSize(13)
          .fontColor('#E84026')
          .width('100%')
          .margin({ top: 8 })

        // ---------- 3. 备注输入 ----------
        Text('3. 备注输入与实时预览')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('限制 20 字以内，下方卡片实时预览渲染效果。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: this.noteText, placeholder: '给商家留言（20 字以内）' })
          .maxLength(20)
          .showCounter(true)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.noteText = value;
          })

        Column() {
          Text('订单备注')
            .fontSize(12)
            .fontColor('#99182431')
            .width('100%')
            .margin({ bottom: 4 })

          Text(this.noteText.length === 0 ? '（无备注）' : this.noteText)
            .fontSize(14)
            .fontColor('#182431')
            .width('100%')
        }
        .width('100%')
        .padding(12)
        .backgroundColor('#FFFFFF')
        .borderRadius(8)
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
