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
export struct TimeCues {
  @State private draft: string = '00:00 入场\n00:12 脚步声\n00:30 转入室内\n01:00 结束';
  @State private revision: number = 0;
  @State private at: number = 12;
  @State private dim: boolean = true;

  private format(value: string): StyledString {
    const proof = new MutableStyledString(value);
    const lines = value.split('\n');
    let offset = 0;
    let activeStart = -1;
    let activeLength = 0;
    let activeTime = -1;
    for (const line of lines) {
      const match = /^(\d{2}):([0-5]\d)\s/.exec(line);
      if (match) {
        const seconds = Number(match[1]) * 60 + Number(match[2]);
        if (seconds <= this.at && seconds >= activeTime) {
          activeTime = seconds;
          activeStart = offset;
          activeLength = line.length;
        }
      }
      offset += line.length + 1;
    }
    if (this.dim && value.length) {
      proof.setStyle({
        start: 0, length: value.length, styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({ fontColor: Color.Gray })
      });
    }
    if (activeStart >= 0) {
      proof.setStyle({
        start: activeStart, length: activeLength, styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({ fontColor: Color.Blue, fontWeight: FontWeight.Bold })
      });
    }
    return proof;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Text('播放位置（秒） ' + this.at)
      Slider({ value: this.at, min: 0, max: 120, step: 1 })
        .accessibilityText('播放位置（秒）')
        .onChange((value: number) => {
          this.at = value;
          this.revision++;
        })
      Toggle({ type: ToggleType.Button, isOn: this.dim }) {
        Text('弱化未选字幕')
      }
      .onChange((checked: boolean) => {
        this.dim = checked;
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
      instruction: '按行输入分秒时间戳，通过播放位置高亮最近的一条字幕。',
      format: (value: string) => this.format(value)
    }) {
      this.controls()
    }
  }
}
