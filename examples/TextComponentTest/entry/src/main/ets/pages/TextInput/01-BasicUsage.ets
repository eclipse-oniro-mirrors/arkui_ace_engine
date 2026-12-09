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

// TextInput 基础用法：
// 1. 无参数构造的最简输入框
// 2. 通过 text 设置初始文本
// 3. 通过 placeholder 设置占位提示
// 4. 使用 TextInputController 控制光标位置
@Entry
@Component
struct BasicUsage {
  @State caretPosText: string = '光标位置：未设置';
  private controller: TextInputController = new TextInputController();

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 最简用法 ----------
        Text('1. 最简用法：无参数构造')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('不传入任何参数，即可创建一个空的单行输入框。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput()
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 2. 初始文本 ----------
        Text('2. 设置初始文本 text')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('构造时传入 text 参数，输入框创建后即显示该内容。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: '我是初始文本' })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 3. 占位文本 ----------
        Text('3. 设置占位提示 placeholder')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('输入框内容为空时显示占位文本，开始输入后自动消失。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '请输入内容...' })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 4. controller 控制光标 ----------
        Text('4. TextInputController 控制光标')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('caretPosition(index) 将光标移动到文本指定位置；点击按钮观察光标变化。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: '0123456789', controller: this.controller })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        Row({ space: 12 }) {
          Button('光标移到开头')
            .fontSize(14)
            .backgroundColor('#007DFF')
            .onClick(() => {
              this.controller.caretPosition(0);
              this.caretPosText = '光标位置：0';
            })

          Button('光标移到中间')
            .fontSize(14)
            .backgroundColor('#007DFF')
            .onClick(() => {
              this.controller.caretPosition(5);
              this.caretPosText = '光标位置：5';
            })

          Button('光标移到末尾')
            .fontSize(14)
            .backgroundColor('#007DFF')
            .onClick(() => {
              this.controller.caretPosition(10);
              this.caretPosText = '光标位置：10';
            })
        }
        .width('100%')
        .margin({ top: 12 })

        Text(this.caretPosText)
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ top: 8 })

        // ---------- 5. textAlign ----------
        Text('5. 文本对齐方式 textAlign')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('TextInputTextAlign 支持左侧、居中、右侧三种对齐方式。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '左对齐（默认）' })
          .width('100%')
          .height(44)
          .textAlign(TextInputTextAlign.Start)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ bottom: 8 })

        TextInput({ placeholder: '居中对齐' })
          .width('100%')
          .height(44)
          .textAlign(TextInputTextAlign.Center)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ bottom: 8 })

        TextInput({ placeholder: '右对齐' })
          .width('100%')
          .height(44)
          .textAlign(TextInputTextAlign.End)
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
