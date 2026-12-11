/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

import { SamplePage } from './SamplePage';

// TextArea API 参考 · 示例 7
@Entry
@Component
struct FontFeatures {
  @State digits: string = '0123456789';
  @State large: boolean = true;

  @Builder
  specimen(label: string, feature: string) {
    Text(label)
      .fontWeight(FontWeight.Medium)
    TextArea({ text: this.digits })
      .fontSize(this.large ? 36 : 24)
      .height(90)
      .fontFeature(feature)
      .onChange((value: string) => {
        this.digits = value;
      })
  }

  build() {
    Scroll() {
      SamplePage({
        title: 'OpenType 数字字形',
        hint: '对比同一串数字在 ss01 开启、关闭时的字形。显示效果取决于字体是否提供对应字形。'
      }) {
        this.specimen('ss01 开启', '"ss01" on')
        this.specimen('ss01 关闭', '"ss01" off')
        Row({ space: 8 }) {
          Text('放大字形')
          Toggle({ type: ToggleType.Switch, isOn: this.large })
            .onChange((on: boolean) => {
              this.large = on;
            })
        }
        Button('恢复数字样本')
          .onClick(() => {
            this.digits = '0123456789';
          })
      }
    }
    .align(Alignment.TopStart)
  }
}
