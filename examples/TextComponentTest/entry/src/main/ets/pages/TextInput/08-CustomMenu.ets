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

// TextInput 菜单与复制能力：
// 1. copyOption 复制策略
// 2. 禁用复制但允许剪切
// 3. selectionMenuHidden 配合自定义选择菜单
// 4. 自定义键盘 customKeyboard
@Entry
@Component
struct CustomMenu {
  @State copyLog: string = '暂无操作';
  @State customInputText: string = '';

  build() {
    Scroll() {
      Column() {
        // ---------- 1. copyOption ----------
        Text('1. copyOption 复制策略')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('CopyOptions.Inline：允许选中复制；长按文本观察菜单项。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: '允许复制的内容' })
          .copyOption(CopyOptions.Inline)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        Text('CopyOptions.None：禁止复制，长按不会出现复制选项。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ top: 12, bottom: 8 })

        TextInput({ text: '禁止复制的内容' })
          .copyOption(CopyOptions.None)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 2. 剪切回调 ----------
        Text('2. 复制与剪切回调')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ text: '试着复制或剪切这段文字' })
          .copyOption(CopyOptions.Inline)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onCopy((value: string) => {
            this.copyLog = '已复制：' + value;
          })
          .onCut((value: string) => {
            this.copyLog = '已剪切：' + value;
          })
          .onPaste((value: string) => {
            this.copyLog = '已粘贴：' + value;
          })

        Text(this.copyLog)
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ top: 8 })

        // ---------- 3. 隐藏系统菜单 ----------
        Text('3. selectionMenuHidden 隐藏系统菜单')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        TextInput({ text: '长按我，菜单不会弹出' })
          .selectionMenuHidden(true)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 4. 自定义键盘 ----------
        Text('4. customKeyboard 自定义键盘')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('不唤起系统键盘，弹出下方自定义数字键盘，点击按键输入。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: this.customInputText, placeholder: '点击唤起自定义键盘' })
          .customKeyboard(this.CustomKeyboardBuilder(), { supportAvoidance: false })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        Text('键盘输入内容：' + (this.customInputText.length === 0 ? '（空）' : this.customInputText))
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ top: 8 })

        Button('清空自定义键盘输入')
          .fontSize(14)
          .backgroundColor('#999999')
          .margin({ top: 8 })
          .onClick(() => {
            this.customInputText = '';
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

  // 自定义键盘构建器：数字九宫格
  @Builder
  CustomKeyboardBuilder() {
    Column() {
      Grid() {
        ForEach(['1', '2', '3', '4', '5', '6', '7', '8', '9', 'C', '0', '⌫'], (key: string) => {
          GridItem() {
            Text(key)
              .fontSize(22)
              .fontColor('#182431')
              .textAlign(TextAlign.Center)
              .width('100%')
              .height('100%')
              .onClick(() => {
                if (key === 'C') {
                  this.customInputText = '';
                } else if (key === '⌫') {
                  if (this.customInputText.length > 0) {
                    this.customInputText =
                      this.customInputText.substring(0, this.customInputText.length - 1);
                  }
                } else {
                  this.customInputText += key;
                }
              })
          }
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin(4)
        }, (key: string) => key)
      }
      .columnsTemplate('1fr 1fr 1fr')
      .rowsTemplate('1fr 1fr 1fr 1fr')
      .width('100%')
      .height(240)
      .padding(8)
      .backgroundColor('#F1F3F5')
    }
    .width('100%')
  }
}
