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

// TextInput 动态输入项：
// 1. 动态添加 / 删除输入框
// 2. ForEach 渲染动态列表
// 3. 收集全部输入并汇总
interface OptionItem {
  id: number,
  value: string
}

@Entry
@Component
struct DynamicInputs {
  @State optionList: OptionItem[] = [
    { id: 1, value: '' },
    { id: 2, value: '' }
  ];
  @State nextId: number = 3;
  @State summary: string = '尚未生成汇总';

  private addOption(): void {
    if (this.optionList.length >= 6) {
      this.summary = '选项最多 6 个，无法继续添加';
      return;
    }
    this.optionList.push({ id: this.nextId, value: '' });
    this.nextId += 1;
    this.summary = '当前共 ' + this.optionList.length.toString() + ' 个选项';
  }

  private removeOption(id: number): void {
    if (this.optionList.length <= 1) {
      this.summary = '至少保留 1 个选项';
      return;
    }
    this.optionList = this.optionList.filter((item: OptionItem) => item.id !== id);
    this.summary = '已删除，剩余 ' + this.optionList.length.toString() + ' 个选项';
  }

  private collectValues(): void {
    let filled: string[] = [];
    for (let i = 0; i < this.optionList.length; i++) {
      let value: string = this.optionList[i].value.trim();
      if (value.length > 0) {
        filled.push(value);
      }
    }
    if (filled.length === 0) {
      this.summary = '所有选项均为空';
      return;
    }
    this.summary = '已填写 ' + filled.length.toString() + ' 项：' + filled.join('、');
  }

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 动态选项列表 ----------
        Text('1. 动态添加 / 删除输入项')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('点击「添加选项」新增输入框，点击行尾 ✕ 删除该行。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column({ space: 8 }) {
          ForEach(this.optionList, (item: OptionItem, index: number) => {
            Row({ space: 8 }) {
              Text('选项 ' + (index + 1).toString())
                .fontSize(13)
                .fontColor('#66182431')
                .width(56)

              TextInput({ text: item.value, placeholder: '输入选项内容（20 字内）' })
                .layoutWeight(1)
                .height(44)
                .backgroundColor('#FFFFFF')
                .borderRadius(8)
                .maxLength(20)
                .onChange((value: string) => {
                  item.value = value;
                })

              Text('✕')
                .fontSize(16)
                .fontColor('#E84026')
                .width(32)
                .height(44)
                .textAlign(TextAlign.Center)
                .onClick(() => {
                  this.removeOption(item.id);
                })
            }
            .width('100%')
          }, (item: OptionItem) => item.id.toString())
        }
        .width('100%')

        // ---------- 2. 添加按钮 ----------
        Row({ space: 12 }) {
          Button('添加选项')
            .fontSize(14)
            .backgroundColor('#007DFF')
            .onClick(() => {
              this.addOption();
            })

          Button('收集全部输入')
            .fontSize(14)
            .backgroundColor('#00B42A')
            .onClick(() => {
              this.collectValues();
            })
        }
        .width('100%')
        .margin({ top: 16 })

        Text('当前 ' + this.optionList.length.toString() + ' / 6 个选项')
          .fontSize(13)
          .fontColor('#99182431')
          .width('100%')
          .margin({ top: 8 })

        // ---------- 3. 汇总结果 ----------
        Text('3. 汇总结果')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text(this.summary)
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .padding(12)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        // ---------- 4. 重置 ----------
        Button('重置为 2 个空选项')
          .fontSize(13)
          .height(36)
          .backgroundColor('#999999')
          .margin({ top: 16 })
          .onClick(() => {
            this.optionList = [
              { id: this.nextId, value: '' },
              { id: this.nextId + 1, value: '' }
            ];
            this.nextId += 2;
            this.summary = '尚未生成汇总';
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
