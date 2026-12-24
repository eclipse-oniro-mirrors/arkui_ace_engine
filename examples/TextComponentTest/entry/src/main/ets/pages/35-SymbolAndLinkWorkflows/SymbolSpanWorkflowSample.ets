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

import { SampleChoices, SampleMetric, SampleNote } from './SampleControls';
import { DOCUMENTS, DocumentRecord, TEXT_ALIGNS, PARAGRAPH_LINES } from './SampleData';
import { SYMBOL_PALETTES, SYMBOL_RENDERINGS } from './SampleData';

// Inspired by applications_app_samples SymbolAddToText.ets; see README.md.
@Component
export struct SymbolSpanWorkflowSample {
  @State connected: boolean = true;
  @State fileCount: number = 3;
  @State widthIndex: number = 1;
  @State sizeIndex: number = 0;
  @State expanded: boolean = true;
  @State selectedDocument: number = 0;
  @State alignmentIndex: number = 0;
  @State lineLimitIndex: number = 1;
  @State symbolSizeIndex: number = 1;
  private symbolSizes: number[] = [16, 24, 36];
  private widths: string[] = ['65%', '100%'];
  private textSizes: number[] = [18, 24, 30];

  private reset(): void {
    this.connected = true;
    this.fileCount = 3;
    this.widthIndex = 1;
    this.sizeIndex = 0;
    this.expanded = true;
    this.selectedDocument = 0;
    this.alignmentIndex = 0;
    this.lineLimitIndex = 1;
    this.symbolSizeIndex = 1;
  }

  @Builder
  statusCard() {
    Column({ space: 16 }) {
      Text() {
        SymbolSpan($r('sys.symbol.ohos_wifi'))
          .fontSize(this.textSizes[this.sizeIndex])
          .fontColor([this.connected ? '#047857' : '#64748B'])
        Span(this.connected ? ' 网络已连接，可以同步文件。' : ' 网络已断开，请稍后重试。')
          .fontColor(this.connected ? '#047857' : '#B45309')
      }
      .fontSize(this.textSizes[this.sizeIndex])
      .width('100%')
      .onClick(() => {
        this.connected = !this.connected;
      })
      .accessibilityText(this.connected ? '网络已连接，点击断开' : '网络已断开，点击连接')
      Text() {
        Span('本地目录 ')
        SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
          .fontSize(this.textSizes[this.sizeIndex] + 8)
          .fontColor(['#005BBB', '#047857', '#FFFFFF'])
          .renderingStrategy(SymbolRenderingStrategy.MULTIPLE_COLOR)
        Span(` 共 ${this.fileCount} 个文件`)
          .fontWeight(FontWeight.Bold)
          .fontColor('#005BBB')
      }
      .fontSize(this.textSizes[this.sizeIndex])
      .width('100%')
      Text() {
        Span('使用说明：点击 ')
        SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
          .fontSize(this.textSizes[this.sizeIndex])
          .fontColor(['#005BBB'])
        Span(' 新建文件，点击 ')
        SymbolSpan($r('sys.symbol.ohos_trash'))
          .fontSize(this.textSizes[this.sizeIndex])
          .fontColor(['#B45309'])
        Span(' 删除文件。符号与说明文字共同参与换行，调整卡片宽度与文字大小后可观察行内排版。')
      }
      .fontSize(this.textSizes[this.sizeIndex])
      .fontColor('#182431')
      .maxLines(this.expanded ? 10 : 2)
      .textOverflow({ overflow: TextOverflow.Ellipsis })
      .width('100%')
    }
    .width(this.widths[this.widthIndex])
    .padding(16)
    .backgroundColor('#F1F5F9')
    .borderRadius(12)
  }

  private currentDocument(): DocumentRecord {
    return DOCUMENTS[this.selectedDocument];
  }

  @Builder
  documentGallery() {
    SampleNote({
      title: '行内符号组成的资料列表',
      detail: '点击资料标题更新下方摘要。每个标题和状态说明各由一个 Text 承载，符号自身不注册事件。'
    })
    ForEach(DOCUMENTS, (document: DocumentRecord) => {
      Column({ space: 8 }) {
        Text() {
          SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
            .fontSize(this.symbolSizes[this.symbolSizeIndex])
            .fontColor(['#005BBB', '#047857', '#FFFFFF'])
            .renderingStrategy(SymbolRenderingStrategy.MULTIPLE_COLOR)
          Span(` ${document.title}`)
            .fontWeight(FontWeight.Bold)
          Span(`（${document.count}）`)
            .fontColor('#64748B')
        }
        .fontSize(this.textSizes[this.sizeIndex])
        .width('100%')
        .onClick(() => {
          this.selectedDocument = document.id;
        })
        .accessibilityText(`选择${document.title}，共${document.count}个文件`)
        Text() {
          SymbolSpan($r('sys.symbol.ohos_wifi'))
            .fontSize(this.symbolSizes[this.symbolSizeIndex])
            .fontColor([this.connected ? '#047857' : '#64748B'])
          Span(this.connected ? ' 可同步' : ' 离线查看')
          Span(` · ${document.owner}`)
            .fontColor('#64748B')
        }
        .fontSize(this.textSizes[this.sizeIndex])
        .width('100%')
      }
      .width('100%')
      .padding(12)
      .backgroundColor(document.id === this.selectedDocument ? '#E8EEF5' : '#F8FAFC')
      .border({ width: 1, color: document.id === this.selectedDocument ? '#005BBB' : '#CBD5E1' })
      .borderRadius(8)
    }, (document: DocumentRecord) => document.id.toString())
  }

  @Builder
  selectedSummary() {
    SampleNote({
      title: `当前资料：${this.currentDocument().title}`,
      detail: '资料列表使用固定示例数据；卡片顶部的增删按钮只改变本页独立的本地文件计数。'
    })
    Row({ space: 8 }) {
      SampleMetric({ title: '资料文件数', value: this.currentDocument().count.toString() })
      SampleMetric({ title: '本地文件数', value: this.fileCount.toString() })
    }
    .width('100%')
    Text() {
      SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
        .fontSize(this.symbolSizes[this.symbolSizeIndex])
        .fontColor(['#005BBB'])
      Span(` ${this.currentDocument().title}：`)
        .fontWeight(FontWeight.Bold)
      Span(this.currentDocument().note)
    }
    .fontSize(this.textSizes[this.sizeIndex])
    .width(this.widths[this.widthIndex])
    .textAlign(TEXT_ALIGNS[this.alignmentIndex])
    .maxLines(PARAGRAPH_LINES[this.lineLimitIndex])
    .textOverflow({ overflow: TextOverflow.Ellipsis })
    .padding(12)
    .border({ width: 1, color: '#94A3B8' })
    Text(this.currentDocument().note)
      .fontSize(14)
      .fontColor('#64748B')
      .width('100%')
  }

  @Builder
  paragraphOptions() {
    SampleChoices({
      title: '独立符号字号（fp）',
      options: ['16', '24', '36'],
      selected: this.symbolSizeIndex,
      onSelect: (index: number) => {
        this.symbolSizeIndex = index;
      }
    })
    SampleChoices({
      title: '摘要段落对齐',
      options: ['Start', 'Center', 'End'],
      selected: this.alignmentIndex,
      onSelect: (index: number) => {
        this.alignmentIndex = index;
      }
    })
    SampleChoices({
      title: '摘要最大行数',
      options: ['1', '2', '4'],
      selected: this.lineLimitIndex,
      onSelect: (index: number) => {
        this.lineLimitIndex = index;
      }
    })
    Button(this.connected ? '切为离线状态' : '恢复网络状态')
      .onClick(() => {
        this.connected = !this.connected;
      })
  }

  @Builder
  sizeComparison() {
    SampleNote({
      title: '符号大小与文字大小的对照',
      detail: '三段文字均为 20fp，只有行内 Wi-Fi 符号的大小分别设为 16、24 和 36fp。'
    })
    ForEach([16, 24, 36], (size: number) => {
      Text() {
        Span('网络状态 ')
        SymbolSpan($r('sys.symbol.ohos_wifi'))
          .fontSize(size)
          .fontColor(['#047857'])
        Span(` 已连接（符号 ${size}fp）`)
      }
      .fontSize(20)
      .width('100%')
      .padding(10)
      .backgroundColor('#F1F5F9')
    }, (size: number) => size.toString())
  }

  @Builder
  styleComparison() {
    SampleNote({
      title: '同一段文字中的局部样式',
      detail: '普通文字、加粗文字和符号分别设置颜色；父 Text 控制整个段落宽度与对齐方式。'
    })
    Text() {
      Span('资料目录 ')
        .fontColor('#182431')
      SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
        .fontSize(28)
        .fontColor(['#005BBB', '#047857', '#FFFFFF'])
        .renderingStrategy(SymbolRenderingStrategy.MULTIPLE_COLOR)
      Span(' 已同步 ')
        .fontColor('#047857')
        .fontWeight(FontWeight.Bold)
      SymbolSpan($r('sys.symbol.ohos_trash'))
        .fontSize(24)
        .fontColor(['#B45309'])
      Span(' 回收站为空')
        .fontColor('#B45309')
    }
    .fontSize(20)
    .width(this.widths[this.widthIndex])
    .textAlign(TEXT_ALIGNS[this.alignmentIndex])
    .padding(12)
    .backgroundColor('#F8FAFC')
    .borderRadius(8)
  }

  @Builder
  lineBreakComparison() {
    SampleNote({
      title: '自然换行与显式换行',
      detail: '两段包含相同符号与文字，第二段在文件夹说明后插入换行符。切换卡片宽度观察排版。'
    })
    ForEach([false, true], (forceBreak: boolean) => {
      Text(forceBreak ? '显式换行' : '自然换行')
        .fontSize(16)
        .fontWeight(FontWeight.Bold)
      Text() {
        SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
          .fontSize(this.symbolSizes[this.symbolSizeIndex])
          .fontColor(['#005BBB'])
        Span(forceBreak ? ' 文件夹已同步。\n' : ' 文件夹已同步。 ')
        SymbolSpan($r('sys.symbol.ohos_wifi'))
          .fontSize(this.symbolSizes[this.symbolSizeIndex])
          .fontColor(['#047857'])
        Span('网络状态正常，可以查看最新的资料与验证记录。')
      }
      .fontSize(this.textSizes[this.sizeIndex])
      .width(this.widths[this.widthIndex])
      .maxLines(4)
      .textOverflow({ overflow: TextOverflow.Ellipsis })
      .padding(12)
      .backgroundColor('#F1F5F9')
      .borderRadius(8)
    }, (forceBreak: boolean) => forceBreak.toString())
  }

  @Builder
  renderingComparison() {
    SampleNote({
      title: '行内多层符号的渲染对照',
      detail: '三段使用相同的文件夹资源、颜色数组和文字，仅切换 SymbolSpan 的渲染策略。'
    })
    ForEach([0, 1, 2], (index: number) => {
      Column({ space: 8 }) {
        Text(['单色', '多色', '多层透明度'][index])
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .fontColor('#475569')
        Text() {
          Span('资料 ')
            .fontColor('#182431')
          SymbolSpan($r('sys.symbol.ohos_folder_badge_plus'))
            .fontSize(32)
            .fontColor(SYMBOL_PALETTES[0])
            .renderingStrategy(SYMBOL_RENDERINGS[index])
          Span(' 目录已同步，可以查看最新文件。')
            .fontColor('#047857')
        }
        .fontSize(20)
        .width('100%')
        .maxLines(3)
        .textOverflow({ overflow: TextOverflow.Ellipsis })
      }
      .width(this.widths[this.widthIndex])
      .alignItems(HorizontalAlign.Start)
      .padding(12)
      .backgroundColor('#F1F5F9')
      .border({ width: 1, color: '#CBD5E1' })
      .borderRadius(8)
    }, (index: number) => index.toString())
  }

  build() {
    Scroll() {
      Column({ space: 16 }) {
        SampleNote({
          title: 'SymbolSpan：图文状态卡',
          detail: '符号嵌入同一段文字。点击卡片第一段可切换网络状态，下方按钮可改变文件计数与段落布局。'
        })
        this.statusCard()
        this.paragraphOptions()
        this.documentGallery()
        this.selectedSummary()
        this.sizeComparison()
        this.styleComparison()
        this.lineBreakComparison()
        this.renderingComparison()
        SampleChoices({
          title: '卡片宽度',
          options: ['65%', '100%'],
          selected: this.widthIndex,
          onSelect: (index: number) => {
            this.widthIndex = index;
          }
        })
        SampleChoices({
          title: '文字字号（fp）',
          options: ['18', '24', '30'],
          selected: this.sizeIndex,
          onSelect: (index: number) => {
            this.sizeIndex = index;
          }
        })
        Flex({ wrap: FlexWrap.Wrap }) {
          Button('增加文件')
            .margin({ right: 8, bottom: 8 })
            .onClick(() => {
              this.fileCount++;
            })
          Button('删除文件')
            .margin({ right: 8, bottom: 8 })
            .enabled(this.fileCount > 0)
            .onClick(() => {
              if (this.fileCount > 0) {
                this.fileCount--;
              }
            })
          Button(this.expanded ? '说明限为两行' : '展开说明')
            .margin({ right: 8, bottom: 8 })
            .onClick(() => {
              this.expanded = !this.expanded;
            })
          Button('重置状态卡')
            .onClick(() => this.reset())
        }
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding({ bottom: 24 })
    }
    .width('100%')
    .height('100%')
  }
}
