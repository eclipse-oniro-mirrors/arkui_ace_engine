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

// TextInput 焦点控制：
// 1. defaultFocus 页面默认聚焦
// 2. focusable 是否允许聚焦
// 3. onEditChange 监听输入态切换
// 4. enabled 与 focusable 的区别
@Entry
@Component
struct FocusControl {
  @State editStates: boolean[] = [false, false, false];
  @State editLog: string = '尚未开始输入';

  build() {
    Scroll() {
      Column() {
        // ---------- 1. defaultFocus ----------
        Text('1. defaultFocus 默认聚焦')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('页面加载后第一个输入框自动获得焦点并弹出键盘。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '我会自动获得焦点' })
          .defaultFocus(true)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onEditChange((editing: boolean) => {
            this.editStates[0] = editing;
            this.editLog = '输入框 1 输入态：' + (editing ? '是' : '否');
          })

        Text(this.editLog)
          .fontSize(13)
          .fontColor('#007DFF')
          .width('100%')
          .margin({ top: 4 })

        // ---------- 2. focusable ----------
        Text('2. focusable 焦点可达性')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('focusable(false) 后输入框无法通过点击或键盘获得焦点。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '可以正常聚焦' })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ bottom: 8 })
          .onEditChange((editing: boolean) => {
            this.editStates[1] = editing;
            this.editLog = '输入框 2 输入态：' + (editing ? '是' : '否');
          })

        TextInput({ placeholder: '我不可聚焦（focusable = false）' })
          .focusable(false)
          .width('100%')
          .height(48)
          .backgroundColor('#F0F0F0')
          .borderRadius(8)

        // ---------- 3. enabled ----------
        Text('3. enabled 与 focusable 的区别')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('enabled(false) 组件整体不可用且样式置灰；focusable 仅影响焦点。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '我已禁用（enabled = false）' })
          .enabled(false)
          .width('100%')
          .height(48)
          .backgroundColor('#F0F0F0')
          .borderRadius(8)

        // ---------- 4. 焦点流转观察 ----------
        Text('4. 焦点流转观察')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('依次点击三个输入框，观察下方输入态指示的变化。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column({ space: 8 }) {
          Row() {
            Text('输入框 1')
              .fontSize(13)
              .layoutWeight(1)

            Text(this.editStates[0] ? '输入中' : '空闲')
              .fontSize(13)
              .fontColor(this.editStates[0] ? '#00B42A' : '#99182431')
          }
          .width('100%')
          .padding(10)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

          Row() {
            Text('输入框 2')
              .fontSize(13)
              .layoutWeight(1)

            Text(this.editStates[1] ? '输入中' : '空闲')
              .fontSize(13)
              .fontColor(this.editStates[1] ? '#00B42A' : '#99182431')
          }
          .width('100%')
          .padding(10)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

          Row() {
            Text('输入框 3')
              .fontSize(13)
              .layoutWeight(1)

            Text(this.editStates[2] ? '输入中' : '空闲')
              .fontSize(13)
              .fontColor(this.editStates[2] ? '#00B42A' : '#99182431')
          }
          .width('100%')
          .padding(10)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
        }
        .width('100%')

        TextInput({ placeholder: '第三个输入框，试试点击我' })
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ top: 12 })
          .onEditChange((editing: boolean) => {
            this.editStates[2] = editing;
            this.editLog = '输入框 3 输入态：' + (editing ? '是' : '否');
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
