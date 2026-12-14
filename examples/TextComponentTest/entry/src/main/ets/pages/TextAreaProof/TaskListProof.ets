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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringSceneExample.ets.
import { ProofEditor } from './ProofEditor';

@Component
export struct TaskListProof {
  @State private draft: string = '[ ] 借一本地图\n[x] 确认集合地点\n[ ] 归还钥匙';
  @State private revision: number = 0;
  @State private filterMode: number = 0;
  @State private strike: boolean = true;

  private format(value: string): StyledString {
    const result = new MutableStyledString('');
    let count = 0;
    for (const line of value.split('\n')) {
      const done = /^\[x\]\s*/i.test(line);
      const pending = /^\[ \]\s*/.test(line);
      if (!line.length || (this.filterMode === 1 && !pending) || (this.filterMode === 2 && !done)) {
        continue;
      }
      const body = line.replace(/^\[[ xX]\]\s*/, '');
      const prefix = done ? '☑ ' : pending ? '☐ ' : '';
      const item = new MutableStyledString(prefix + body);
      if (done && this.strike && body.length) {
        item.setStyle({
          start: prefix.length, length: body.length,
          styledKey: StyledStringKey.DECORATION,
          styledValue: new DecorationStyle({ type: TextDecorationType.LineThrough })
        });
      }
      if (count > 0) {
        result.appendStyledString(new StyledString('\n'));
      }
      result.appendStyledString(item);
      count++;
    }
    return result;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Flex({ wrap: FlexWrap.Wrap }) {
        ForEach(['所有条目', '仅待办', '仅完成'], (option: string, index: number) => {
          Button(option, { type: ButtonType.Normal })
            .enabled(this.filterMode !== index)
            .margin(4)
            .onClick(() => {
              this.filterMode = index;
              this.revision++;
            })
        }, (option: string) => option)
      }
      Toggle({ type: ToggleType.Button, isOn: this.strike }) {
        Text('划去已完成项')
      }
      .onChange((checked: boolean) => {
        this.strike = checked;
        this.revision++;
      })
    }
    .width('100%')
    .alignItems(HorizontalAlign.Start)
  }

  build() {
    ProofEditor({
      draft: $draft,
      revision: this.revision,
      instruction: '每行用 [ ] 或 [x] 开头，查看待办、已完成或完整清单。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
