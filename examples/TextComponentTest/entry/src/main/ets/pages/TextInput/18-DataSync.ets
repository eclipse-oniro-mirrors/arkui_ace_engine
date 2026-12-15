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

// TextInput 数据同步：
// 1. 状态变量与输入内容双向同步
// 2. 保存 / 重置 / 回显三种操作
// 3. 未保存修改提示
@Entry
@Component
struct DataSync {
  @State savedName: string = '李雷';
  @State savedCity: string = '深圳';
  @State savedSign: string = '热爱前端开发';

  @State editName: string = '李雷';
  @State editCity: string = '深圳';
  @State editSign: string = '热爱前端开发';

  @State toast: string = '修改资料后点击保存';

  private isDirty(): boolean {
    return this.editName !== this.savedName ||
      this.editCity !== this.savedCity ||
      this.editSign !== this.savedSign;
  }

  private saveAll(): void {
    if (this.editName.trim().length === 0) {
      this.toast = '姓名不能为空，保存取消';
      return;
    }
    this.savedName = this.editName;
    this.savedCity = this.editCity;
    this.savedSign = this.editSign;
    this.toast = '保存成功';
  }

  private resetAll(): void {
    this.editName = this.savedName;
    this.editCity = this.savedCity;
    this.editSign = this.savedSign;
    this.toast = '已还原为上次保存的内容';
  }

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 编辑区 ----------
        Text('1. 编辑资料')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('输入框内容与 @State 变量保持同步，实时影响下方预览。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Text('姓名')
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .width('100%')
          .margin({ bottom: 6 })

        TextInput({ text: this.editName, placeholder: '请输入姓名' })
          .maxLength(12)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ bottom: 12 })
          .onChange((value: string) => {
            this.editName = value;
          })

        Text('城市')
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .width('100%')
          .margin({ bottom: 6 })

        TextInput({ text: this.editCity, placeholder: '请输入所在城市' })
          .maxLength(10)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .margin({ bottom: 12 })
          .onChange((value: string) => {
            this.editCity = value;
          })

        Text('个性签名')
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .width('100%')
          .margin({ bottom: 6 })

        TextInput({ text: this.editSign, placeholder: '一句话介绍自己' })
          .maxLength(30)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.editSign = value;
          })

        // ---------- 2. 操作按钮 ----------
        Row({ space: 12 }) {
          Button('保存')
            .fontSize(14)
            .layoutWeight(1)
            .backgroundColor(this.isDirty() ? '#007DFF' : '#999999')
            .onClick(() => {
              this.saveAll();
            })

          Button('重置')
            .fontSize(14)
            .layoutWeight(1)
            .backgroundColor('#999999')
            .onClick(() => {
              this.resetAll();
            })
        }
        .width('100%')
        .margin({ top: 16 })

        Text(this.toast)
          .fontSize(13)
          .fontColor(this.toast === '保存成功' ? '#00B42A' : '#66182431')
          .width('100%')
          .margin({ top: 8 })

        // ---------- 3. 保存值预览 ----------
        Text('3. 已保存数据预览')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('以下内容只在点击「保存」后才会更新。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column({ space: 6 }) {
          Text('姓名：' + this.savedName + '｜城市：' + this.savedCity)
            .fontSize(13)
            .fontColor('#182431')
            .width('100%')

          Text('签名：' + this.savedSign)
            .fontSize(13)
            .fontColor('#182431')
            .width('100%')

          Text(this.isDirty() ? '存在未保存的修改' : '无未保存修改')
            .fontSize(13)
            .fontColor(this.isDirty() ? '#E84026' : '#00B42A')
            .width('100%')
        }
        .width('100%')
        .padding(12)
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
