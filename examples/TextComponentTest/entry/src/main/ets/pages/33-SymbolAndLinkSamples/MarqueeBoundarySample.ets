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

import { SampleChoices, SampleNote } from './SampleControls';

@Component
export struct MarqueeBoundarySample {
  @State running: boolean = false;
  @State widthIndex: number = 0;
  @State sizeIndex: number = 0;
  @State stepIndex: number = 0;
  @State shortText: boolean = false;
  private widths: string[] = ['55%', '75%', '100%'];
  private sizes: number[] = [20, 32, 48];
  private steps: number[] = [2, 6, 12];
  private sentence: string = '第一段 AAA，第二段 BBB，第三段 CCC，第四段 DDD。Marquee direction comparison.';

  private reset(): void {
    this.running = false;
    this.widthIndex = 0;
    this.sizeIndex = 0;
    this.stepIndex = 0;
    this.shortText = false;
  }

  aboutToDisappear(): void {
    this.running = false;
  }

  @Builder
  controls() {
    SampleChoices({
      title: '对照组宽度',
      options: ['55%', '75%', '100%'],
      selected: this.widthIndex,
      onSelect: (index: number) => {
        this.widthIndex = index;
      }
    })
    SampleChoices({
      title: '对照组字号（fp）',
      options: ['20', '32', '48'],
      selected: this.sizeIndex,
      onSelect: (index: number) => {
        this.sizeIndex = index;
      }
    })
    SampleChoices({
      title: '对照组步长',
      options: ['2', '6', '12'],
      selected: this.stepIndex,
      onSelect: (index: number) => {
        this.stepIndex = index;
      }
    })
    Flex({ wrap: FlexWrap.Wrap }) {
      Button(this.running ? '暂停边界对照' : '启动边界对照')
        .margin({ right: 6, bottom: 6 })
        .onClick(() => {
          this.running = !this.running;
        })
      Button(this.shortText ? '切换为长文本' : '切换为短文本')
        .margin({ right: 6, bottom: 6 })
        .onClick(() => {
          this.shortText = !this.shortText;
        })
      Button('重置边界对照')
        .onClick(() => this.reset())
    }
  }

  @Builder
  directionComparison() {
    Text('fromStart = true')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Marquee({
      start: this.running,
      step: this.steps[this.stepIndex],
      loop: -1,
      fromStart: true,
      src: this.shortText ? 'Hi' : this.sentence
    })
      .width(this.widths[this.widthIndex])
      .height(72)
      .fontSize(this.sizes[this.sizeIndex])
      .fontColor('#005BBB')
      .backgroundColor('#EFF6FF')
      .border({ width: 1, color: '#94A3B8' })
    Text('fromStart = false')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Marquee({
      start: this.running,
      step: this.steps[this.stepIndex],
      loop: -1,
      fromStart: false,
      src: this.shortText ? 'Hi' : this.sentence
    })
      .width(this.widths[this.widthIndex])
      .height(72)
      .fontSize(this.sizes[this.sizeIndex])
      .fontColor('#047857')
      .backgroundColor('#ECFDF5')
      .border({ width: 1, color: '#94A3B8' })
    Text('两组使用相同内容、字号、宽度和步长，仅滚动方向不同。')
      .fontSize(14)
      .fontColor('#475569')
  }

  @Builder
  stationaryComparison() {
    Text('start = false：长文本静止对照')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Marquee({
      start: false,
      step: this.steps[this.stepIndex],
      loop: -1,
      fromStart: true,
      src: this.sentence
    })
      .width(this.widths[this.widthIndex])
      .height(72)
      .fontSize(this.sizes[this.sizeIndex])
      .fontColor('#182431')
      .backgroundColor('#F1F5F9')
      .border({ width: 1, color: '#94A3B8' })
    Text('空内容：保留边框以观察组件区域')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Marquee({
      start: this.running,
      step: this.steps[this.stepIndex],
      loop: -1,
      fromStart: true,
      src: ''
    })
      .width(this.widths[this.widthIndex])
      .height(48)
      .fontSize(this.sizes[this.sizeIndex])
      .backgroundColor('#F1F5F9')
      .border({ width: 1, color: '#94A3B8' })
  }

  build() {
    Column({ space: 12 }) {
      SampleNote({
        title: '方向与内容边界对照',
        detail: '这组对照独立控制，不计入主跑马灯的事件计数。'
      })
      this.directionComparison()
      this.stationaryComparison()
      this.controls()
    }
    .width('100%')
    .alignItems(HorizontalAlign.Start)
  }
}
