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

// Based on OpenHarmony docs SymbolGlyph examples 1 and 2; see README.md.
@Component
export struct SymbolGlyphSample {
  @State sourceIndex: number = 0;
  @State sizeIndex: number = 1;
  @State weightIndex: number = 1;
  @State colorIndex: number = 0;
  @State renderingIndex: number = 0;
  @State effectIndex: number = 0;
  @State active: boolean = false;
  @State replaced: boolean = false;
  @State replaceTrigger: number = 0;
  @State bounceTrigger: number = 0;
  @State clickCount: number = 0;
  private sources: Resource[] = [
    $r('sys.symbol.ohos_trash'),
    $r('sys.symbol.ohos_folder_badge_plus'),
    $r('sys.symbol.ohos_wifi')
  ];
  private sizes: number[] = [32, 64, 96];
  private weights: FontWeight[] = [FontWeight.Lighter, FontWeight.Normal, FontWeight.Bold];
  private palettes: ResourceColor[][] = [
    [Color.Black, Color.Green, Color.White],
    ['#005BBB', '#B45309', '#047857'],
    ['#B91C1C', '#7C3AED', '#0E7490']
  ];
  private renderings: SymbolRenderingStrategy[] = [
    SymbolRenderingStrategy.SINGLE,
    SymbolRenderingStrategy.MULTIPLE_COLOR,
    SymbolRenderingStrategy.MULTIPLE_OPACITY
  ];
  private effects: SymbolEffectStrategy[] = [
    SymbolEffectStrategy.NONE,
    SymbolEffectStrategy.SCALE,
    SymbolEffectStrategy.HIERARCHICAL
  ];

  private reset(): void {
    this.sourceIndex = 0;
    this.sizeIndex = 1;
    this.weightIndex = 1;
    this.colorIndex = 0;
    this.renderingIndex = 0;
    this.effectIndex = 0;
    this.active = false;
    this.replaced = false;
    this.replaceTrigger = 0;
    this.bounceTrigger = 0;
    this.clickCount = 0;
  }

  aboutToDisappear(): void {
    this.active = false;
  }

  @Builder
  preview() {
    Text('当前参数')
      .fontSize(18)
      .fontWeight(FontWeight.Bold)
    Row({ space: 24 }) {
      SymbolGlyph(this.sources[this.sourceIndex])
        .fontSize(this.sizes[this.sizeIndex])
        .fontWeight(this.weights[this.weightIndex])
        .fontColor(this.palettes[this.colorIndex])
        .renderingStrategy(this.renderings[this.renderingIndex])
        .effectStrategy(this.effects[this.effectIndex])
        .onClick(() => {
          this.clickCount++;
        })
      Column({ space: 8 }) {
        Text(`字号：${this.sizes[this.sizeIndex]} fp`)
        Text(`点击次数：${this.clickCount}`)
        Text('点击左侧符号记录交互')
          .fontSize(14)
      }
    }
    .width('100%')
    .padding(12)
    .border({ width: 1, color: '#94A3B8' })
  }

  @Builder
  controls() {
    SampleChoices({
      title: '符号资源',
      options: ['垃圾桶', '文件夹加号', 'Wi-Fi'],
      selected: this.sourceIndex,
      onSelect: (index: number) => {
        this.sourceIndex = index;
      }
    })
    SampleChoices({
      title: '字号（fp）',
      options: ['32', '64', '96'],
      selected: this.sizeIndex,
      onSelect: (index: number) => {
        this.sizeIndex = index;
      }
    })
    SampleChoices({
      title: '字重',
      options: ['Lighter', 'Normal', 'Bold'],
      selected: this.weightIndex,
      onSelect: (index: number) => {
        this.weightIndex = index;
      }
    })
    SampleChoices({
      title: '颜色数组',
      options: ['黑 / 绿 / 白', '蓝 / 棕 / 绿', '红 / 紫 / 青'],
      selected: this.colorIndex,
      onSelect: (index: number) => {
        this.colorIndex = index;
      }
    })
    SampleChoices({
      title: '渲染策略',
      options: ['SINGLE', 'MULTIPLE_COLOR', 'MULTIPLE_OPACITY'],
      selected: this.renderingIndex,
      onSelect: (index: number) => {
        this.renderingIndex = index;
      }
    })
    SampleChoices({
      title: '传统动效策略',
      options: ['NONE', 'SCALE', 'HIERARCHICAL'],
      selected: this.effectIndex,
      onSelect: (index: number) => {
        this.effectIndex = index;
      }
    })
    Button('重置 SymbolGlyph')
      .onClick(() => this.reset())
  }

  @Builder
  weightComparison() {
    Text('固定 64fp：字重对照')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Flex({ wrap: FlexWrap.Wrap }) {
      Column({ space: 8 }) {
        Text('Lighter')
          .fontSize(14)
        SymbolGlyph($r('sys.symbol.ohos_trash'))
          .fontSize(64)
          .fontColor(this.palettes[this.colorIndex])
          .fontWeight(FontWeight.Lighter)
      }
      .width('33%')
      .padding({ top: 8, bottom: 8 })
      Column({ space: 8 }) {
        Text('Normal')
          .fontSize(14)
        SymbolGlyph($r('sys.symbol.ohos_trash'))
          .fontSize(64)
          .fontColor(this.palettes[this.colorIndex])
          .fontWeight(FontWeight.Normal)
      }
      .width('33%')
      .padding({ top: 8, bottom: 8 })
      Column({ space: 8 }) {
        Text('Bold')
          .fontSize(14)
        SymbolGlyph($r('sys.symbol.ohos_trash'))
          .fontSize(64)
          .fontColor(this.palettes[this.colorIndex])
          .fontWeight(FontWeight.Bold)
      }
      .width('33%')
      .padding({ top: 8, bottom: 8 })
    }
    .width('100%')
  }

  @Builder
  renderingComparison() {
    Text('同一颜色数组：渲染策略对照')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Flex({ wrap: FlexWrap.Wrap }) {
      Column({ space: 8 }) {
        Text('单色')
          .fontSize(14)
        SymbolGlyph($r('sys.symbol.ohos_folder_badge_plus'))
          .fontSize(64)
          .fontColor(this.palettes[this.colorIndex])
          .renderingStrategy(SymbolRenderingStrategy.SINGLE)
      }
      .width('33%')
      .padding({ top: 8, bottom: 8 })
      Column({ space: 8 }) {
        Text('多色')
          .fontSize(14)
        SymbolGlyph($r('sys.symbol.ohos_folder_badge_plus'))
          .fontSize(64)
          .fontColor(this.palettes[this.colorIndex])
          .renderingStrategy(SymbolRenderingStrategy.MULTIPLE_COLOR)
      }
      .width('33%')
      .padding({ top: 8, bottom: 8 })
      Column({ space: 8 }) {
        Text('分层透明度')
          .fontSize(14)
        SymbolGlyph($r('sys.symbol.ohos_folder_badge_plus'))
          .fontSize(64)
          .fontColor(this.palettes[this.colorIndex])
          .renderingStrategy(SymbolRenderingStrategy.MULTIPLE_OPACITY)
      }
      .width('33%')
      .padding({ top: 8, bottom: 8 })
    }
    .width('100%')
  }

  @Builder
  effectComparison() {
    Text('同一 Wi-Fi 符号：传统动效对照')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Flex({ wrap: FlexWrap.Wrap }) {
      Column({ space: 8 }) {
        Text('无动效')
          .fontSize(14)
        SymbolGlyph($r('sys.symbol.ohos_wifi'))
          .fontSize(64)
          .fontColor(this.palettes[this.colorIndex])
          .effectStrategy(SymbolEffectStrategy.NONE)
      }
      .width('33%')
      .padding({ top: 8, bottom: 8 })
      Column({ space: 8 }) {
        Text('整体缩放')
          .fontSize(14)
        SymbolGlyph($r('sys.symbol.ohos_wifi'))
          .fontSize(64)
          .fontColor(this.palettes[this.colorIndex])
          .effectStrategy(SymbolEffectStrategy.SCALE)
      }
      .width('33%')
      .padding({ top: 8, bottom: 8 })
      Column({ space: 8 }) {
        Text('层级动效')
          .fontSize(14)
        SymbolGlyph($r('sys.symbol.ohos_wifi'))
          .fontSize(64)
          .fontColor(this.palettes[this.colorIndex])
          .effectStrategy(SymbolEffectStrategy.HIERARCHICAL)
      }
      .width('33%')
      .padding({ top: 8, bottom: 8 })
    }
    .width('100%')
  }

  @Builder
  controlledEffects() {
    SampleNote({
      title: 'symbolEffect：持续播放与单次触发',
      detail: '层级动效使用开关；替换和弹跳使用递增的触发值。'
    })
    Row({ space: 16 }) {
      SymbolGlyph($r('sys.symbol.ohos_wifi'))
        .fontSize(64)
        .fontColor(['#005BBB'])
        .symbolEffect(new HierarchicalSymbolEffect(EffectFillStyle.ITERATIVE), this.active)
      Button(this.active ? '停止层级动效' : '播放层级动效')
        .onClick(() => {
          this.active = !this.active;
        })
    }
    Row({ space: 16 }) {
      SymbolGlyph(this.replaced ? $r('sys.symbol.checkmark_circle') : $r('sys.symbol.repeat_1'))
        .fontSize(64)
        .fontColor(['#047857'])
        .symbolEffect(new ReplaceSymbolEffect(EffectScope.WHOLE), this.replaceTrigger)
      Button('替换符号')
        .onClick(() => {
          this.replaced = !this.replaced;
          this.replaceTrigger++;
        })
    }
    Text(`替换触发值：${this.replaceTrigger}`)
      .fontSize(14)
    Row({ space: 16 }) {
      SymbolGlyph($r('sys.symbol.ohos_trash'))
        .fontSize(64)
        .fontColor(['#B45309'])
        .symbolEffect(new BounceSymbolEffect(EffectScope.WHOLE), this.bounceTrigger)
      Button('触发弹跳')
        .onClick(() => {
          this.bounceTrigger++;
        })
    }
    Text(`弹跳触发值：${this.bounceTrigger}`)
      .fontSize(14)
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        SampleNote({
          title: 'SymbolGlyph',
          detail: '观察独立符号的字号、字重、颜色层次与动效。'
        })
        this.preview()
        this.controls()
        this.weightComparison()
        this.renderingComparison()
        this.effectComparison()
        this.controlledEffects()
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding({ bottom: 24 })
    }
    .width('100%')
    .height('100%')
  }
}
