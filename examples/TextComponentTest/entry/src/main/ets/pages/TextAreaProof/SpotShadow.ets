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

// Adapted from ArkUISample/TextComponent/entry/src/main/ets/pages/propertyString/StyledStringTextShadowStyle.ets.
import { ProofEditor, ProofRange } from './ProofEditor';

@Component
export struct SpotShadow {
  @State private draft: string = '夜幕降临\n城市的轮廓映在河面上。';
  @State private revision: number = 0;
  @State private distance: number = 3;
  @State private radius: number = 3;
  @State private light: number = 0;

  private format(value: string, range: ProofRange): StyledString {
    const result = new MutableStyledString(value);
    if (range.end <= range.start) {
      return result;
    }
    let x = 0;
    if (this.light === 0) {
      x = this.distance;
    } else if (this.light === 1) {
      x = -this.distance;
    }
    const shadow: ShadowOptions = {
      radius: this.radius, offsetX: x, offsetY: this.distance, color: Color.Gray
    };
    result.setStyle({
      start: range.start,
      length: range.end - range.start,
      styledKey: StyledStringKey.TEXT_SHADOW,
      styledValue: new TextShadowStyle(shadow)
    });
    return result;
  }

  @Builder
  controls() {
    Column({ space: 8 }) {
      Text('阴影距离（vp） ' + this.distance)
      Slider({ value: this.distance, min: 0, max: 9, step: 1 })
        .accessibilityText('阴影距离（vp）')
        .onChange((value: number) => {
          this.distance = value;
          this.revision++;
        })
      Text('模糊半径 ' + this.radius)
      Slider({ value: this.radius, min: 1, max: 12, step: 1 })
        .accessibilityText('模糊半径')
        .onChange((value: number) => {
          this.radius = value;
          this.revision++;
        })
      Flex({ wrap: FlexWrap.Wrap }) {
        ForEach(['左上光', '右上光', '顶部光'], (option: string, index: number) => {
          Button(option, { type: ButtonType.Normal })
            .enabled(this.light !== index)
            .margin(4)
            .onClick(() => {
              this.light = index;
              this.revision++;
            })
        }, (option: string) => option)
      }
    }
    .width('100%')
    .alignItems(HorizontalAlign.Start)
  }

  build() {
    ProofEditor({
      draft: $draft,
      revision: this.revision,
      instruction: '选中文字比较硬边和柔边阴影。可独立调节阴影距离与模糊半径。',
      format: (value: string, range: ProofRange) => this.format(value, range)
    }) {
      this.controls()
    }
  }
}
