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

// TextInput 选中与光标：
// 1. selectedColor 选中背景色
// 2. caretColor 光标颜色
// 3. caretPosition 与 stopEditing 控制输入态
// 4. 选中区间监听 onSelectionChange
@Entry
@Component
struct SelectionScene {
  @State caretColorHex: string = '#007DFF';
  @State selectionInfo: string = '未选中文本';
  @State editingLog: string = '输入态未知';
  private controller: TextInputController = new TextInputController();

  build() {
    Scroll() {
      Column() {
        // ---------- 1. selectedColor ----------
        Text('1. selectedColor 选中背景色')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('长按或双击选择文本，观察高亮颜色差异。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: '蓝色选中样式（默认）' })
          .selectedColor('#007DFF')
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ bottom: 8 })

        TextInput({ text: '橙色选中样式' })
          .selectedColor('#F77234')
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 2. caretColor ----------
        Text('2. caretColor 光标颜色')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('光标颜色可与主题色保持一致，点击输入框观察光标。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: '绿色光标', controller: this.controller })
          .caretColor(this.caretColorHex)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onEditChange((editing: boolean) => {
            this.editingLog = editing ? '输入态：是' : '输入态：否';
          })

        Row({ space: 12 }) {
          Button('切换红色光标')
            .fontSize(13)
            .backgroundColor('#E84026')
            .onClick(() => {
              this.caretColorHex = '#E84026';
            })

          Button('恢复蓝色光标')
            .fontSize(13)
            .backgroundColor('#007DFF')
            .onClick(() => {
              this.caretColorHex = '#007DFF';
            })
        }
        .width('100%')
        .margin({ top: 12 })

        // ---------- 3. controller ----------
        Text('3. controller 光标与输入态控制')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('caretPosition 移动光标；stopEditing 收起键盘退出输入态。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Row({ space: 12 }) {
          Button('光标到 0')
            .fontSize(13)
            .backgroundColor('#007DFF')
            .onClick(() => {
              this.controller.caretPosition(0);
            })

          Button('光标到 2')
            .fontSize(13)
            .backgroundColor('#007DFF')
            .onClick(() => {
              this.controller.caretPosition(2);
            })

          Button('收起键盘')
            .fontSize(13)
            .backgroundColor('#999999')
            .onClick(() => {
              this.controller.stopEditing();
            })
        }
        .width('100%')

        Text(this.editingLog)
          .fontSize(13)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ top: 8 })

        // ---------- 4. onSelectionChange ----------
        Text('4. onSelectionChange 选中区间监听')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('拖动选择手柄改变选区，下方实时显示区间与内容。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: '选中我的一段文字试试看' })
          .selectedColor('#007DFF')
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onSelectionChange((selectionStart: number, selectionEnd: number) => {
            if (selectionStart === selectionEnd) {
              this.selectionInfo = '光标位置：' + selectionStart.toString();
            } else {
              this.selectionInfo = '选中区间：[' + selectionStart.toString() + ', ' +
                selectionEnd.toString() + ')';
            }
          })

        Text(this.selectionInfo)
          .fontSize(13)
          .fontColor('#007DFF')
          .width('100%')
          .padding(10)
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
