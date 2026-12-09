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

@Component
export struct SampleChoices {
  @Prop title: string = '';
  options: string[] = [];
  @Prop selected: number = 0;
  onSelect: (index: number) => void = () => {};

  build() {
    Column({ space: 6 }) {
      Text(this.title)
        .fontSize(16)
        .fontWeight(FontWeight.Medium)
        .width('100%')
      Flex({ wrap: FlexWrap.Wrap }) {
        ForEach(this.options, (label: string, index: number) => {
          Button(label)
            .fontSize(14)
            .fontColor(this.selected === index ? Color.White : '#182431')
            .backgroundColor(this.selected === index ? '#005BBB' : '#E8EEF5')
            .margin({ right: 6, bottom: 6 })
            .onClick(() => this.onSelect(index))
        }, (label: string) => label)
      }
      .width('100%')
    }
    .width('100%')
  }
}

@Component
export struct SampleNote {
  @Prop title: string = '';
  @Prop detail: string = '';

  build() {
    Column({ space: 6 }) {
      Text(this.title)
        .fontSize(18)
        .fontWeight(FontWeight.Bold)
        .width('100%')
      Text(this.detail)
        .fontSize(14)
        .fontColor('#475569')
        .width('100%')
    }
    .width('100%')
    .padding(12)
    .backgroundColor('#F1F5F9')
    .borderRadius(8)
  }
}
