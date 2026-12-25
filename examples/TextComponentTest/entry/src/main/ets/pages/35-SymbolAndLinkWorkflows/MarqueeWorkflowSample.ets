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

import { SampleChoices, SampleEventPanel, SampleMetric, SampleNote } from './SampleControls';
import { NOTICES, NoticeRecord, MARQUEE_STEPS, MARQUEE_LOOPS, CONTENT_WIDTHS } from './SampleData';

@Component
export struct MarqueeWorkflowSample {
  @State noticeIndex: number = 0;
  @State start: boolean = false;
  @State finished: boolean = false;
  @State runId: number = 0;
  @State status: string = '待播放';
  @State events: string[] = [];
  @State stepIndex: number = 1;
  @State loopIndex: number = 0;
  @State sizeIndex: number = 1;
  @State widthIndex: number = 2;
  @State strategyIndex: number = 0;
  @State fromStart: boolean = true;
  @State revision: number = 0;
  @State compareRunning: boolean = false;
  @State compareRevision: number = 0;
  @State directionRunning: boolean = false;
  @State scaleRunning: boolean = false;
  @State boundaryRunning: boolean = false;
  @State startCount: number = 0;
  @State bounceCount: number = 0;
  @State finishCount: number = 0;
  @State eventSequence: number = 0;
  private sizes: number[] = [18, 24, 32];
  private strategies: MarqueeUpdateStrategy[] = [
    MarqueeUpdateStrategy.DEFAULT,
    MarqueeUpdateStrategy.PRESERVE_POSITION
  ];
  private active: boolean = false;
  private notices: string[] = NOTICES.map((notice: NoticeRecord) => notice.text);

  aboutToAppear(): void {
    this.active = true;
  }

  aboutToDisappear(): void {
    this.active = false;
    this.compareRunning = false;
    this.directionRunning = false;
    this.boundaryRunning = false;
    this.scaleRunning = false;
    this.start = false;
    this.runId++;
  }

  private record(event: string): void {
    this.eventSequence++;
    this.events = [`${this.eventSequence}. ${event}`, ...this.events].slice(0, 6);
  }

  private recreate(play: boolean): void {
    this.runId++;
    this.finished = false;
    this.start = play;
    this.status = play ? '已请求播放' : '待播放';
    this.events = [];
    this.startCount = 0;
    this.bounceCount = 0;
    this.finishCount = 0;
    this.eventSequence = 0;
  }

  private togglePlayback(): void {
    if (this.finished) {
      this.recreate(true);
      return;
    }
    this.start = !this.start;
    this.status = this.start ? '已请求播放 / 继续' : '已请求暂停';
  }

  @Builder
  noticeBar() {
    Column({ space: 8 }) {
      Text('公告栏')
        .fontSize(18)
        .fontWeight(FontWeight.Bold)
      ForEach([this.runId], (run: number) => {
        Marquee({
          start: this.start,
          step: MARQUEE_STEPS[this.stepIndex],
          loop: MARQUEE_LOOPS[this.loopIndex],
          fromStart: this.fromStart,
          src: this.currentText()
        })
          .width(CONTENT_WIDTHS[this.widthIndex])
          .height(56)
          .fontSize(this.sizes[this.sizeIndex])
          .fontColor('#005BBB')
          .allowScale(true)
          .marqueeUpdateStrategy(this.strategies[this.strategyIndex])
          .backgroundColor('#E8EEF5')
          .onStart(() => {
            if (this.active && run === this.runId) {
              this.startCount++;
              this.status = '收到 onStart';
              this.record('onStart：本条公告开始滚动');
            }
          })
          .onBounce(() => {
            if (this.active && run === this.runId) {
              this.bounceCount++;
              this.record('onBounce：到达滚动边界');
            }
          })
          .onFinish(() => {
            if (this.active && run === this.runId) {
              this.finishCount++;
              this.finished = true;
              this.start = false;
              this.status = '收到 onFinish：本条播放结束';
              this.record('onFinish：可重播或选择其他公告');
            }
          })
      }, (run: number) => run.toString())
    }
    .width('100%')
  }

  private currentText(): string {
    const text: string = this.notices[this.noticeIndex];
    return this.revision === 0 ? text : `${text} [内容更新 ${this.revision}]`;
  }

  private comparisonText(): string {
    return `${NOTICES[0].text} [对照更新 ${this.compareRevision}]`;
  }

  private reset(): void {
    this.noticeIndex = 0;
    this.stepIndex = 1;
    this.loopIndex = 0;
    this.sizeIndex = 1;
    this.widthIndex = 2;
    this.strategyIndex = 0;
    this.fromStart = true;
    this.revision = 0;
    this.compareRunning = false;
    this.compareRevision = 0;
    this.directionRunning = false;
    this.boundaryRunning = false;
    this.scaleRunning = false;
    this.recreate(false);
  }

  @Builder
  callbackSummary() {
    Row({ space: 8 }) {
      SampleMetric({ title: 'onStart', value: this.startCount.toString() })
      SampleMetric({ title: 'onBounce', value: this.bounceCount.toString() })
      SampleMetric({ title: 'onFinish', value: this.finishCount.toString() })
    }
    .width('100%')
    SampleEventPanel({ title: '主公告最近回调', events: this.events })
    Text(`start 参数：${this.start}；fromStart 参数：${this.fromStart}`)
      .fontSize(14)
      .fontColor('#475569')
  }

  @Builder
  parameterOptions() {
    SampleNote({
      title: '主公告参数',
      detail: '切换步长、轮数、字号、宽度或方向后等待重新播放；更新文本时保留当前启动参数。'
    })
    SampleChoices({
      title: '滚动步长',
      options: ['2', '6', '12'],
      selected: this.stepIndex,
      onSelect: (index: number) => {
        this.stepIndex = index;
        this.recreate(false);
      }
    })
    SampleChoices({
      title: '循环次数',
      options: ['1', '3', '无限循环'],
      selected: this.loopIndex,
      onSelect: (index: number) => {
        this.loopIndex = index;
        this.recreate(false);
      }
    })
    SampleChoices({
      title: '主公告字号（fp）',
      options: ['18', '24', '32'],
      selected: this.sizeIndex,
      onSelect: (index: number) => {
        this.sizeIndex = index;
        this.recreate(false);
      }
    })
    SampleChoices({
      title: '主公告宽度',
      options: CONTENT_WIDTHS,
      selected: this.widthIndex,
      onSelect: (index: number) => {
        this.widthIndex = index;
        this.recreate(false);
      }
    })
    SampleChoices({
      title: '主公告文本更新策略',
      options: ['DEFAULT', 'PRESERVE_POSITION'],
      selected: this.strategyIndex,
      onSelect: (index: number) => {
        this.strategyIndex = index;
        this.recreate(false);
      }
    })
    Flex({ wrap: FlexWrap.Wrap }) {
      Button('反转主公告方向')
        .margin({ right: 8, bottom: 8 })
        .onClick(() => {
          this.fromStart = !this.fromStart;
          this.recreate(false);
        })
      Button('更新主公告文本')
        .margin({ right: 8, bottom: 8 })
        .onClick(() => {
          this.revision++;
        })
    }
    Text(NOTICES[this.noticeIndex].hint)
      .fontSize(14)
      .fontColor('#64748B')
  }

  @Builder
  updateComparison() {
    SampleNote({
      title: '文本更新策略对照',
      detail: '先启动下面两条相同文本，再同时更新内容，观察 DEFAULT 与 PRESERVE_POSITION 的位置变化。'
    })
    Text('DEFAULT')
      .fontSize(16)
    Marquee({ start: this.compareRunning, step: 6, loop: -1, fromStart: true, src: this.comparisonText() })
      .width('100%')
      .height(48)
      .fontSize(20)
      .fontColor('#005BBB')
      .marqueeUpdateStrategy(MarqueeUpdateStrategy.DEFAULT)
      .backgroundColor('#F1F5F9')
    Text('PRESERVE_POSITION')
      .fontSize(16)
    Marquee({ start: this.compareRunning, step: 6, loop: -1, fromStart: true, src: this.comparisonText() })
      .width('100%')
      .height(48)
      .fontSize(20)
      .fontColor('#047857')
      .marqueeUpdateStrategy(MarqueeUpdateStrategy.PRESERVE_POSITION)
      .backgroundColor('#F1F5F9')
    Flex({ wrap: FlexWrap.Wrap }) {
      Button(this.compareRunning ? '暂停策略对照' : '启动策略对照')
        .margin({ right: 8, bottom: 8 })
        .onClick(() => {
          this.compareRunning = !this.compareRunning;
        })
      Button('同时更新两条文本')
        .onClick(() => {
          this.compareRevision++;
        })
    }
  }

  @Builder
  directionComparison() {
    SampleNote({
      title: '同一公告的方向对照',
      detail: '两条公告使用相同内容、字号与步长，启动状态独立于主公告和策略对照。'
    })
    Text('fromStart = true')
      .fontSize(16)
    Marquee({ start: this.directionRunning, step: 4, loop: -1, fromStart: true, src: NOTICES[1].text })
      .width('100%')
      .height(44)
      .fontSize(18)
      .fontColor('#005BBB')
      .backgroundColor('#F1F5F9')
    Text('fromStart = false')
      .fontSize(16)
    Marquee({ start: this.directionRunning, step: 4, loop: -1, fromStart: false, src: NOTICES[1].text })
      .width('100%')
      .height(44)
      .fontSize(18)
      .fontColor('#B45309')
      .backgroundColor('#F1F5F9')
    Button(this.directionRunning ? '暂停方向对照' : '启动方向对照')
      .onClick(() => {
        this.directionRunning = !this.directionRunning;
      })
  }

  @Builder
  boundaryComparison() {
    SampleNote({
      title: '短文本与空文本',
      detail: '分别观察短文本、单字符与空字符串在同样的容器内如何显示，不将启动参数等同于实际滚动。'
    })
    ForEach(['Hi', '字', ''], (text: string) => {
      Text(text.length === 0 ? '空字符串' : `内容：${text}`)
        .fontSize(14)
      Marquee({ start: this.boundaryRunning, step: 6, loop: -1, fromStart: true, src: text })
        .width('100%')
        .height(44)
        .fontSize(20)
        .fontColor('#005BBB')
        .border({ width: 1, color: '#94A3B8' })
    }, (text: string) => text.length === 0 ? 'empty' : text)
    Button(this.boundaryRunning ? '关闭边界对照启动参数' : '开启边界对照启动参数')
      .fontSize(14)
      .onClick(() => {
        this.boundaryRunning = !this.boundaryRunning;
      })
  }

  @Builder
  scalingComparison() {
    SampleNote({
      title: '系统字体缩放对照',
      detail: '设备调整系统字体大小后，比较允许缩放和固定字号的公告。两条公告使用同一文本与启动开关。'
    })
    ForEach([true, false], (allowScale: boolean) => {
      Text(allowScale ? 'allowScale = true' : 'allowScale = false')
        .fontSize(16)
      Marquee({ start: this.scaleRunning, step: 6, loop: -1, fromStart: true, src: NOTICES[3].text })
        .width('100%')
        .height(56)
        .fontSize(20)
        .fontColor('#005BBB')
        .allowScale(allowScale)
        .backgroundColor('#F1F5F9')
        .border({ width: 1, color: '#CBD5E1' })
    }, (allowScale: boolean) => allowScale.toString())
    Button(this.scaleRunning ? '暂停字体缩放对照' : '启动字体缩放对照')
      .fontSize(14)
      .onClick(() => {
        this.scaleRunning = !this.scaleRunning;
      })
    Text('对照公告不累计到主公告回调统计；重置页面会同时停止各组对照。')
      .fontSize(14)
      .fontColor('#64748B')
  }

  build() {
    Scroll() {
      Column({ space: 16 }) {
        SampleNote({
          title: 'Marquee：滚动公告',
          detail: '选择公告后点击播放，可暂停、继续和重播。循环、方向与速度可配置，全文始终显示在公告栏下方。'
        })
        this.noticeBar()
        Text(this.currentText())
          .fontSize(16)
          .width('100%')
          .padding(12)
          .backgroundColor('#F1F5F9')
        Text(this.status)
          .fontSize(16)
          .fontColor('#475569')
        SampleChoices({
          title: '公告内容',
          options: NOTICES.map((notice: NoticeRecord) => notice.title),
          selected: this.noticeIndex,
          onSelect: (index: number) => {
            this.noticeIndex = index;
            this.revision = 0;
            this.recreate(false);
          }
        })
        Flex({ wrap: FlexWrap.Wrap }) {
          Button(this.finished ? '重新播放' : (this.start ? '暂停' : '播放 / 继续'))
            .margin({ right: 8, bottom: 8 })
            .onClick(() => this.togglePlayback())
          Button('从头播放')
            .margin({ right: 8, bottom: 8 })
            .onClick(() => this.recreate(true))
          Button('重置公告')
            .onClick(() => {
              this.reset();
            })
        }
        this.callbackSummary()
        this.parameterOptions()
        this.updateComparison()
        this.directionComparison()
        this.boundaryComparison()
        this.scalingComparison()
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding({ bottom: 24 })
    }
    .width('100%')
    .height('100%')
  }
}
