/*
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/manageKeyBoard/ListScrollClearFocus.ets.
@Component
export struct ListFocus {
  @State private draft: string = '';
  @State private dismiss: boolean = true;
  @State private editing: boolean = false;
  @State private scrolls: number = 0;
  @State private items: string[] = ['集合地点', '出发时间', '交通方式', '携带物品', '午餐安排', '返程时间', '联系人员', '其他备注'];

  private insert(item: string): void {
    this.draft += (this.draft.length ? '\n' : '') + item + '：';
    this.getUIContext().getFocusController().requestFocus('checklistDraft');
  }

  build() {
    Column() {
      Column({ space: 12 }) {
        Text('编辑列表上方的备忘，再滚动条目。开关控制滚动开始时是否清除焦点。')
          .fontSize(16)
        TextArea({ text: this.draft, placeholder: '点选列表条目或直接写备忘' })
          .width('100%')
          .height(108)
          .id('checklistDraft')
          .onChange((value: string) => {
            this.draft = value;
          })
          .onEditChange((active: boolean) => { this.editing = active; })
        Toggle({ type: ToggleType.Button, isOn: this.dismiss }) {
          Text('列表滚动时清除焦点')
        }
          .onChange((checked: boolean) => {
            this.dismiss = checked;
          })
        List({ space: 6 }) {
          ForEach(this.items, (item: string) => {
            ListItem() {
              Button(item, { type: ButtonType.Normal })
                .width('100%')
                .onClick(() => this.insert(item))
            }
          }, (item: string) => item)
        }
        .width('100%')
        .height(165)
        .onScrollStart(() => {
          this.scrolls++;
          if (this.dismiss) {
            this.getUIContext().getFocusController().clearFocus();
          }
        })
        Text('开始滚动 ' + this.scrolls + ' 次，编辑态：' + (this.editing ? '是' : '否'))
          .fontSize(14)
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding(16)
    }
    .height('100%')
  }
}
