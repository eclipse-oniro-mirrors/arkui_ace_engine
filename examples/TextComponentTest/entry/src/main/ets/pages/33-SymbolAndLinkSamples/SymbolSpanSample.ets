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

// Based on OpenHarmony docs SymbolSpan example 1; see README.md.
@Component
export struct SymbolSpanSample {
  @State sourceIndex: number = 1;
  @State sizeIndex: number = 1;
  @State textSizeIndex: number = 1;
  @State weightIndex: number = 1;
  @State colorIndex: number = 0;
  @State renderingIndex: number = 1;
  @State effectIndex: number = 0;
  @State widthIndex: number = 2;
  @State alignIndex: number = 0;
  @State linesIndex: number = 1;
  @State contentIndex: number = 0;
  private sources: Resource[] = [
    $r('sys.symbol.ohos_trash'),
    $r('sys.symbol.ohos_folder_badge_plus'),
    $r('sys.symbol.ohos_wifi')
  ];
  private sizes: number[] = [20, 36, 64];
  private textSizes: number[] = [16, 24, 32];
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
  private widths: string[] = ['55%', '75%', '100%'];
  private alignments: TextAlign[] = [TextAlign.Start, TextAlign.Center, TextAlign.End];
  private lines: number[] = [1, 2, 4];
  private prefixes: string[] = ['行内符号 ', 'Long text before symbol ', '第一行\n第二行 '];
  private suffixes: string[] = [' 与文字组合显示', ' followed by a long English sentence for wrapping.', ' 后续文字\n第三行'];

  private reset(): void {
    this.sourceIndex = 1;
    this.sizeIndex = 1;
    this.textSizeIndex = 1;
    this.weightIndex = 1;
    this.colorIndex = 0;
    this.renderingIndex = 1;
    this.effectIndex = 0;
    this.widthIndex = 2;
    this.alignIndex = 0;
    this.linesIndex = 1;
    this.contentIndex = 0;
  }

  @Builder
  preview() {
    Text('当前参数：符号与 Span 混排')
      .fontSize(18)
      .fontWeight(FontWeight.Bold)
    Text() {
      Span(this.prefixes[this.contentIndex])
      SymbolSpan(this.sources[this.sourceIndex])
        .fontSize(this.sizes[this.sizeIndex])
        .fontWeight(this.weights[this.weightIndex])
        .fontColor(this.palettes[this.colorIndex])
        .renderingStrategy(this.renderings[this.renderingIndex])
        .effectStrategy(this.effects[this.effectIndex])
      Span(this.suffixes[this.contentIndex])
    }
    .fontSize(this.textSizes[this.textSizeIndex])
    .fontColor('#182431')
    .width(this.widths[this.widthIndex])
    .textAlign(this.alignments[this.alignIndex])
    .maxLines(this.lines[this.linesIndex])
    .textOverflow({ overflow: TextOverflow.Ellipsis })
    .padding(8)
    .border({ width: 1, color: '#005BBB' })
    Text('同字号普通文本对照')
      .fontSize(16)
    Text(this.prefixes[this.contentIndex] + ' [符号位置] ' + this.suffixes[this.contentIndex])
      .fontSize(this.textSizes[this.textSizeIndex])
      .width(this.widths[this.widthIndex])
      .textAlign(this.alignments[this.alignIndex])
      .maxLines(this.lines[this.linesIndex])
      .textOverflow({ overflow: TextOverflow.Ellipsis })
      .padding(8)
      .border({ width: 1, color: '#94A3B8' })
  }

  @Builder
  symbolControls() {
    SampleChoices({
      title: '符号资源',
      options: ['垃圾桶', '文件夹加号', 'Wi-Fi'],
      selected: this.sourceIndex,
      onSelect: (index: number) => {
        this.sourceIndex = index;
      }
    })
    SampleChoices({
      title: '符号字号（fp）',
      options: ['20', '36', '64'],
      selected: this.sizeIndex,
      onSelect: (index: number) => {
        this.sizeIndex = index;
      }
    })
    SampleChoices({
      title: '文字字号（fp）',
      options: ['16', '24', '32'],
      selected: this.textSizeIndex,
      onSelect: (index: number) => {
        this.textSizeIndex = index;
      }
    })
    SampleChoices({
      title: '符号字重',
      options: ['Lighter', 'Normal', 'Bold'],
      selected: this.weightIndex,
      onSelect: (index: number) => {
        this.weightIndex = index;
      }
    })
    SampleChoices({
      title: '符号颜色数组',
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
      title: '动效策略',
      options: ['NONE', 'SCALE', 'HIERARCHICAL'],
      selected: this.effectIndex,
      onSelect: (index: number) => {
        this.effectIndex = index;
      }
    })
  }

  @Builder
  layoutControls() {
    SampleChoices({
      title: '混排内容',
      options: ['中文', '英文长句', '显式换行'],
      selected: this.contentIndex,
      onSelect: (index: number) => {
        this.contentIndex = index;
      }
    })
    SampleChoices({
      title: '父 Text 宽度',
      options: ['55%', '75%', '100%'],
      selected: this.widthIndex,
      onSelect: (index: number) => {
        this.widthIndex = index;
      }
    })
    SampleChoices({
      title: '父 Text 对齐',
      options: ['Start', 'Center', 'End'],
      selected: this.alignIndex,
      onSelect: (index: number) => {
        this.alignIndex = index;
      }
    })
    SampleChoices({
      title: '父 Text 最大行数',
      options: ['1', '2', '4'],
      selected: this.linesIndex,
      onSelect: (index: number) => {
        this.linesIndex = index;
      }
    })
    Button('重置 SymbolSpan')
      .onClick(() => this.reset())
  }

  @Builder
  weightComparison() {
    Text('Text 内固定字号：字重对照')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Text() {
      Span('Lighter：')
      SymbolSpan($r('sys.symbol.ohos_trash'))
        .fontSize(40)
        .fontColor(this.palettes[this.colorIndex])
        .fontWeight(FontWeight.Lighter)
      Span(' 结束')
    }
    .fontSize(20)
    .width('100%')
    .padding(8)
    .backgroundColor('#F1F5F9')
    Text() {
      Span('Normal：')
      SymbolSpan($r('sys.symbol.ohos_trash'))
        .fontSize(40)
        .fontColor(this.palettes[this.colorIndex])
        .fontWeight(FontWeight.Normal)
      Span(' 结束')
    }
    .fontSize(20)
    .width('100%')
    .padding(8)
    .backgroundColor('#F1F5F9')
    Text() {
      Span('Bold：')
      SymbolSpan($r('sys.symbol.ohos_trash'))
        .fontSize(40)
        .fontColor(this.palettes[this.colorIndex])
        .fontWeight(FontWeight.Bold)
      Span(' 结束')
    }
    .fontSize(20)
    .width('100%')
    .padding(8)
    .backgroundColor('#F1F5F9')
  }

  @Builder
  renderingComparison() {
    Text('Text 内相同颜色：渲染策略对照')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Text() {
      Span('单色：')
      SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
        .fontSize(40)
        .fontColor(this.palettes[this.colorIndex])
        .renderingStrategy(SymbolRenderingStrategy.SINGLE)
      Span(' 结束')
    }
    .fontSize(20)
    .width('100%')
    .padding(8)
    .backgroundColor('#F1F5F9')
    Text() {
      Span('多色：')
      SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
        .fontSize(40)
        .fontColor(this.palettes[this.colorIndex])
        .renderingStrategy(SymbolRenderingStrategy.MULTIPLE_COLOR)
      Span(' 结束')
    }
    .fontSize(20)
    .width('100%')
    .padding(8)
    .backgroundColor('#F1F5F9')
    Text() {
      Span('分层透明度：')
      SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
        .fontSize(40)
        .fontColor(this.palettes[this.colorIndex])
        .renderingStrategy(SymbolRenderingStrategy.MULTIPLE_OPACITY)
      Span(' 结束')
    }
    .fontSize(20)
    .width('100%')
    .padding(8)
    .backgroundColor('#F1F5F9')
  }

  @Builder
  effectComparison() {
    Text('Text 内 Wi-Fi：动效策略对照')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Text() {
      Span('无动效：')
      SymbolSpan($r('sys.symbol.ohos_wifi'))
        .fontSize(40)
        .fontColor(this.palettes[this.colorIndex])
        .effectStrategy(SymbolEffectStrategy.NONE)
      Span(' 结束')
    }
    .fontSize(20)
    .width('100%')
    .padding(8)
    .backgroundColor('#F1F5F9')
    Text() {
      Span('整体缩放：')
      SymbolSpan($r('sys.symbol.ohos_wifi'))
        .fontSize(40)
        .fontColor(this.palettes[this.colorIndex])
        .effectStrategy(SymbolEffectStrategy.SCALE)
      Span(' 结束')
    }
    .fontSize(20)
    .width('100%')
    .padding(8)
    .backgroundColor('#F1F5F9')
    Text() {
      Span('层级动效：')
      SymbolSpan($r('sys.symbol.ohos_wifi'))
        .fontSize(40)
        .fontColor(this.palettes[this.colorIndex])
        .effectStrategy(SymbolEffectStrategy.HIERARCHICAL)
      Span(' 结束')
    }
    .fontSize(20)
    .width('100%')
    .padding(8)
    .backgroundColor('#F1F5F9')
  }

  @Builder
  mixedSymbols() {
    SampleNote({
      title: '多个符号参与同一段落',
      detail: '调整上方宽度和文字字号，观察三个不同尺寸的符号在行内的位置。'
    })
    Text() {
      SymbolSpan($r('sys.symbol.ohos_wifi'))
        .fontSize(20)
        .fontColor(['#005BBB'])
      Span(' 网络 ')
      SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
        .fontSize(36)
        .fontColor(['#182431', '#047857', '#FFFFFF'])
        .renderingStrategy(SymbolRenderingStrategy.MULTIPLE_COLOR)
      Span(' 文件夹 ')
      SymbolSpan($r('sys.symbol.ohos_trash'))
        .fontSize(48)
        .fontColor(['#B45309'])
      Span(' 回收站')
    }
    .fontSize(this.textSizes[this.textSizeIndex])
    .width(this.widths[this.widthIndex])
    .padding(8)
    .border({ width: 1, color: '#94A3B8' })
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        SampleNote({
          title: 'SymbolSpan',
          detail: 'SymbolSpan 作为 Text 的子节点展示；布局参数由父 Text 控制。'
        })
        this.preview()
        this.symbolControls()
        this.layoutControls()
        this.weightComparison()
        this.renderingComparison()
        this.effectComparison()
        this.mixedSymbols()
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding({ bottom: 24 })
    }
    .width('100%')
    .height('100%')
  }
}
