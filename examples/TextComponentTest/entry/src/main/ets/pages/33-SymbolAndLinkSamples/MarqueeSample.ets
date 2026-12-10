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
import { MARQUEE_CASES } from './SampleData';
import { MarqueeBoundarySample } from './MarqueeBoundarySample';

// Adapted from the dynamic-content example in OpenHarmony docs; see README.md.
@Component
export struct MarqueeSample {
  @State caseIndex: number = 0;
  @State stepIndex: number = 1;
  @State loopIndex: number = 0;
  @State sizeIndex: number = 1;
  @State widthIndex: number = 1;
  @State weightIndex: number = 0;
  @State colorIndex: number = 0;
  @State strategyIndex: number = 0;
  @State start: boolean = false;
  @State fromStart: boolean = true;
  @State allowScale: boolean = true;
  @State revision: number = 0;
  @State runId: number = 0;
  @State startCount: number = 0;
  @State bounceCount: number = 0;
  @State finishCount: number = 0;
  @State eventSequence: number = 0;
  @State events: string[] = [];
  @State compareRunning: boolean = false;
  @State compareRevision: number = 0;
  private steps: number[] = [2, 6, 12];
  private loops: number[] = [1, 3, -1];
  private sizes: number[] = [18, 28, 40];
  private widths: string[] = ['55%', '75%', '100%'];
  private weights: FontWeight[] = [FontWeight.Normal, FontWeight.Medium, FontWeight.Bold];
  private colors: ResourceColor[] = ['#005BBB', '#B45309', '#047857'];
  private strategies: MarqueeUpdateStrategy[] = [
    MarqueeUpdateStrategy.DEFAULT,
    MarqueeUpdateStrategy.PRESERVE_POSITION
  ];

  private source(): string {
    const text: string = MARQUEE_CASES[this.caseIndex].text;
    return this.revision === 0 ? text : text + ` [更新 ${this.revision}]`;
  }

  private record(event: string): void {
    this.eventSequence++;
    this.events = [`${this.eventSequence}. ${event}`, ...this.events].slice(0, 8);
  }

  private clearEvents(): void {
    this.startCount = 0;
    this.bounceCount = 0;
    this.finishCount = 0;
    this.eventSequence = 0;
    this.events = [];
  }

  private reset(): void {
    this.start = false;
    this.compareRunning = false;
    this.caseIndex = 0;
    this.stepIndex = 1;
    this.loopIndex = 0;
    this.sizeIndex = 1;
    this.widthIndex = 1;
    this.weightIndex = 0;
    this.colorIndex = 0;
    this.strategyIndex = 0;
    this.fromStart = true;
    this.allowScale = true;
    this.revision = 0;
    this.compareRevision = 0;
    this.runId++;
    this.clearEvents();
  }

  aboutToDisappear(): void {
    this.start = false;
    this.compareRunning = false;
  }

  @Builder
  preview() {
    Text('可配置的 Marquee')
      .fontSize(18)
      .fontWeight(FontWeight.Bold)
    ForEach([this.runId], (run: number) => {
      Marquee({
        start: this.start,
        step: this.steps[this.stepIndex],
        loop: this.loops[this.loopIndex],
        fromStart: this.fromStart,
        src: this.source()
      })
        .width(this.widths[this.widthIndex])
        .height(80)
        .fontSize(this.sizes[this.sizeIndex])
        .fontWeight(this.weights[this.weightIndex])
        .fontColor(this.colors[this.colorIndex])
        .allowScale(this.allowScale)
        .marqueeUpdateStrategy(this.strategies[this.strategyIndex])
        .backgroundColor('#F1F5F9')
        .border({ width: 1, color: '#94A3B8' })
        .onStart(() => {
          if (run === this.runId) {
            this.startCount++;
            this.record('onStart');
          }
        })
        .onBounce(() => {
          if (run === this.runId) {
            this.bounceCount++;
            this.record('onBounce');
          }
        })
        .onFinish(() => {
          if (run === this.runId) {
            this.finishCount++;
            this.record('onFinish');
          }
        })
    }, (run: number) => run.toString())
    Text(`start 参数：${this.start}；方向 fromStart：${this.fromStart}`)
      .fontSize(14)
    Text('完整内容对照')
      .fontSize(16)
    Text(this.source())
      .fontSize(16)
      .width('100%')
      .padding(8)
      .border({ width: 1, color: '#94A3B8' })
    Flex({ wrap: FlexWrap.Wrap }) {
      Button(this.start ? '暂停' : '启动 / 继续')
        .margin({ right: 6, bottom: 6 })
        .onClick(() => {
          this.start = !this.start;
        })
      Button('重新创建并启动')
        .margin({ right: 6, bottom: 6 })
        .onClick(() => {
          this.runId++;
          this.clearEvents();
          this.start = true;
        })
      Button('更新文本')
        .margin({ right: 6, bottom: 6 })
        .onClick(() => {
          this.revision++;
        })
      Button('反转方向')
        .onClick(() => {
          this.fromStart = !this.fromStart;
        })
    }
  }

  @Builder
  controls() {
    SampleChoices({
      title: '文本内容',
      options: MARQUEE_CASES.map((item) => item.name),
      selected: this.caseIndex,
      onSelect: (index: number) => {
        this.caseIndex = index;
        this.revision = 0;
      }
    })
    SampleChoices({
      title: '步长',
      options: ['2', '6', '12'],
      selected: this.stepIndex,
      onSelect: (index: number) => {
        this.stepIndex = index;
      }
    })
    SampleChoices({
      title: '循环次数',
      options: ['1', '3', '无限循环'],
      selected: this.loopIndex,
      onSelect: (index: number) => {
        this.loopIndex = index;
      }
    })
    SampleChoices({
      title: '更新策略',
      options: ['DEFAULT', 'PRESERVE_POSITION'],
      selected: this.strategyIndex,
      onSelect: (index: number) => {
        this.strategyIndex = index;
      }
    })
    SampleChoices({
      title: '字号（fp）',
      options: ['18', '28', '40'],
      selected: this.sizeIndex,
      onSelect: (index: number) => {
        this.sizeIndex = index;
      }
    })
    SampleChoices({
      title: '宽度',
      options: ['55%', '75%', '100%'],
      selected: this.widthIndex,
      onSelect: (index: number) => {
        this.widthIndex = index;
      }
    })
    SampleChoices({
      title: '字重',
      options: ['Normal', 'Medium', 'Bold'],
      selected: this.weightIndex,
      onSelect: (index: number) => {
        this.weightIndex = index;
      }
    })
    SampleChoices({
      title: '文字颜色',
      options: ['蓝色', '棕色', '绿色'],
      selected: this.colorIndex,
      onSelect: (index: number) => {
        this.colorIndex = index;
      }
    })
    Button(this.allowScale ? '跟随系统字号：开' : '跟随系统字号：关')
      .onClick(() => {
        this.allowScale = !this.allowScale;
      })
    Button('重置 Marquee')
      .onClick(() => this.reset())
  }

  @Builder
  eventPanel() {
    SampleNote({
      title: '事件记录',
      detail: '仅统计上方可配置跑马灯。有限循环结束后，可使用“重新创建并启动”再次观察。'
    })
    Row({ space: 16 }) {
      Text(`Start: ${this.startCount}`)
      Text(`Bounce: ${this.bounceCount}`)
      Text(`Finish: ${this.finishCount}`)
    }
    .width('100%')
    if (this.events.length === 0) {
      Text('尚无事件')
        .fontSize(14)
        .fontColor('#475569')
    } else {
      ForEach(this.events, (event: string) => {
        Text(event)
          .fontSize(14)
          .width('100%')
      }, (event: string) => event)
    }
    Button('清空事件记录')
      .onClick(() => this.clearEvents())
  }

  @Builder
  strategyComparison() {
    SampleNote({
      title: '动态文本更新对照',
      detail: '启动两组跑马灯，等待文本移动后点击更新，观察不同更新策略。'
    })
    Text('DEFAULT')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Marquee({
      start: this.compareRunning,
      step: 4,
      loop: -1,
      fromStart: true,
      src: `OpenHarmony Marquee update comparison. 第一段 AAA，第二段 BBB。版本 ${this.compareRevision}`
    })
      .width('100%')
      .height(56)
      .fontSize(24)
      .fontColor('#005BBB')
      .marqueeUpdateStrategy(MarqueeUpdateStrategy.DEFAULT)
      .backgroundColor('#EFF6FF')
    Text('PRESERVE_POSITION')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Marquee({
      start: this.compareRunning,
      step: 4,
      loop: -1,
      fromStart: true,
      src: `OpenHarmony Marquee update comparison. 第一段 AAA，第二段 BBB。版本 ${this.compareRevision}`
    })
      .width('100%')
      .height(56)
      .fontSize(24)
      .fontColor('#047857')
      .marqueeUpdateStrategy(MarqueeUpdateStrategy.PRESERVE_POSITION)
      .backgroundColor('#ECFDF5')
    Row({ space: 8 }) {
      Button(this.compareRunning ? '暂停对照组' : '启动对照组')
        .onClick(() => {
          this.compareRunning = !this.compareRunning;
        })
      Button('同时更新')
        .onClick(() => {
          this.compareRevision++;
        })
    }
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        SampleNote({
          title: 'Marquee',
          detail: '切换内容、滚动参数与更新策略，并记录真实触发的回调。'
        })
        this.preview()
        this.eventPanel()
        this.controls()
        this.strategyComparison()
        MarqueeBoundarySample()
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding({ bottom: 24 })
    }
    .width('100%')
    .height('100%')
  }
}
