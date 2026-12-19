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
  @Prop selected: number = 0;
  options: string[] = [];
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

@Component
export struct SampleMetric {
  @Prop title: string = '';
  @Prop value: string = '';

  build() {
    Column({ space: 4 }) {
      Text(this.value)
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .fontColor('#005BBB')
      Text(this.title)
        .fontSize(13)
        .fontColor('#475569')
    }
    .padding(10)
    .layoutWeight(1)
    .backgroundColor('#F1F5F9')
    .borderRadius(8)
  }
}

@Component
export struct SampleEventPanel {
  @Prop title: string = '最近事件（最新在前）';
  @Prop events: string[] = [];

  build() {
    Column({ space: 6 }) {
      Text(this.title)
        .fontSize(16)
        .fontWeight(FontWeight.Bold)
      if (this.events.length === 0) {
        Text('暂无记录')
          .fontSize(14)
          .fontColor('#64748B')
      }
      ForEach(this.events, (event: string) => {
        Text(event)
          .fontSize(14)
          .fontColor('#475569')
          .width('100%')
      }, (event: string, index: number) => `${index}-${event}`)
    }
    .width('100%')
    .alignItems(HorizontalAlign.Start)
    .padding(12)
    .border({ width: 1, color: '#CBD5E1' })
    .borderRadius(8)
  }
}
