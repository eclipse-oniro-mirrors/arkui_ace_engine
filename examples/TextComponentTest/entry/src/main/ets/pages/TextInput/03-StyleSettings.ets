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

// TextInput 样式设置：
// 1. 占位符样式：placeholderColor / placeholderFont
// 2. 输入文本样式：fontColor / fontSize / fontWeight / fontStyle
// 3. 光标样式：caretColor
// 4. 下划线：showUnderline
@Entry
@Component
struct StyleSettings {
  @State inputColor: string = '#182431';
  @State inputSize: number = 18;

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 占位符颜色 ----------
        Text('1. 占位符颜色 placeholderColor')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('自定义占位文本的颜色，突出品牌色调或弱化提示。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '红色占位符' })
          .placeholderColor('#E84026')
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 2. 占位符字体 ----------
        Text('2. 占位符字体 placeholderFont')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('可设置占位文本的字号、粗细与字体族。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '大号加粗占位符' })
          .placeholderFont({ size: 20, weight: FontWeight.Bold})
          .width('100%')
          .height(56)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 3. 输入文本颜色 ----------
        Text('3. 输入文本颜色 fontColor')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '请输入文字观察颜色' })
          .fontColor(this.inputColor)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        Row({ space: 12 }) {
          Button('蓝色')
            .fontSize(14)
            .backgroundColor('#007DFF')
            .onClick(() => {
              this.inputColor = '#007DFF';
            })

          Button('红色')
            .fontSize(14)
            .backgroundColor('#E84026')
            .onClick(() => {
              this.inputColor = '#E84026';
            })

          Button('绿色')
            .fontSize(14)
            .backgroundColor('#00B42A')
            .onClick(() => {
              this.inputColor = '#00B42A';
            })

          Button('默认色')
            .fontSize(14)
            .backgroundColor('#999999')
            .onClick(() => {
              this.inputColor = '#182431';
            })
        }
        .width('100%')
        .margin({ top: 12 })

        // ---------- 4. 输入文本字号 ----------
        Text('4. 输入文本字号 fontSize')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('字号与输入框高度联动调整，滑块可在 12 与 30 之间调节。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '字号：' + this.inputSize.toString() + 'fp' })
          .fontSize(this.inputSize)
          .width('100%')
          .height(this.inputSize + 28)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        Slider({ value: this.inputSize, min: 12, max: 30, step: 1 })
          .width('100%')
          .margin({ top: 12 })
          .onChange((value: number) => {
            this.inputSize = Math.round(value);
          })

        // ---------- 5. 字体粗细与斜体 ----------
        Text('5. 字体粗细 fontWeight 与斜体 fontStyle')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '加粗文字' })
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ bottom: 8 })

        TextInput({ placeholder: '斜体文字' })
          .fontStyle(FontStyle.Italic)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 6. 光标颜色 ----------
        Text('6. 光标颜色 caretColor')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ placeholder: '绿色光标' })
          .caretColor('#00B42A')
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 7. 下划线样式 ----------
        Text('7. 下划线样式 showUnderline')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('底部显示下划线，呈现类似 MD 风格的输入框。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '带下划线的输入框' })
          .showUnderline(true)
          .caretColor('#007DFF')
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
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
