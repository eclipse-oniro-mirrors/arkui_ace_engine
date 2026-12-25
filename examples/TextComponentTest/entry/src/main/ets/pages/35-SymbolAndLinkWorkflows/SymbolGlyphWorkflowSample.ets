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
import { SYMBOL_NAMES, SYMBOL_SOURCES, SYMBOL_SIZES, SYMBOL_PALETTES } from './SampleData';
import { SYMBOL_RENDERINGS, SYMBOL_WEIGHTS } from './SampleData';

// Inspired by applications_app_samples SymbolSceneExample.ets; see README.md.
@Component
export struct SymbolGlyphWorkflowSample {
  @State connected: boolean = true;
  @State fileCount: number = 3;
  @State networkTrigger: number = 0;
  @State createTrigger: number = 0;
  @State deleteTrigger: number = 0;
  @State sizeIndex: number = 1;
  @State lastAction: string = '请选择工具栏操作';
  @State sourceIndex: number = 1;
  @State paletteIndex: number = 0;
  @State renderingIndex: number = 1;
  @State weightIndex: number = 1;
  @State previewTrigger: number = 0;
  @State previewClicks: number = 0;
  @State animationActive: boolean = false;
  private sizes: number[] = SYMBOL_SIZES;

  private reset(): void {
    this.connected = true;
    this.fileCount = 3;
    this.networkTrigger = 0;
    this.createTrigger = 0;
    this.deleteTrigger = 0;
    this.sizeIndex = 1;
    this.lastAction = '请选择工具栏操作';
    this.sourceIndex = 1;
    this.paletteIndex = 0;
    this.renderingIndex = 1;
    this.weightIndex = 1;
    this.previewTrigger = 0;
    this.previewClicks = 0;
    this.animationActive = false;
  }

  @Builder
  fileActions() {
    Row({ space: 8 }) {
      Button({ type: ButtonType.Normal }) {
        Column({ space: 8 }) {
          SymbolGlyph($r('sys.symbol.ohos_wifi'))
            .fontSize(this.sizes[this.sizeIndex])
            .fontColor([this.connected ? '#047857' : '#64748B'])
            .symbolEffect(new BounceSymbolEffect(), this.networkTrigger)
          Text(this.connected ? '断开网络' : '连接网络')
            .fontSize(14)
            .fontColor('#182431')
        }
      }
      .layoutWeight(1)
      .height(112)
      .backgroundColor('#E8EEF5')
      .accessibilityText(this.connected ? '断开网络' : '连接网络')
      .onClick(() => {
        this.connected = !this.connected;
        this.networkTrigger++;
        this.lastAction = this.connected ? '已连接网络' : '已断开网络';
      })
      Button({ type: ButtonType.Normal }) {
        Column({ space: 8 }) {
          SymbolGlyph($r('sys.symbol.ohos_folder_badge_plus'))
            .fontSize(this.sizes[this.sizeIndex])
            .fontColor(['#005BBB', '#047857', '#FFFFFF'])
            .renderingStrategy(SymbolRenderingStrategy.MULTIPLE_COLOR)
            .symbolEffect(new BounceSymbolEffect(), this.createTrigger)
          Text('新建文件')
            .fontSize(14)
            .fontColor('#182431')
        }
      }
      .layoutWeight(1)
      .height(112)
      .backgroundColor('#E8EEF5')
      .accessibilityText('新建示例文件')
      .onClick(() => {
        this.fileCount++;
        this.createTrigger++;
        this.lastAction = `新建文件，当前共 ${this.fileCount} 个`;
      })
      Button({ type: ButtonType.Normal }) {
        Column({ space: 8 }) {
          SymbolGlyph($r('sys.symbol.ohos_trash'))
            .fontSize(this.sizes[this.sizeIndex])
            .fontColor([this.fileCount > 0 ? '#B45309' : '#64748B'])
            .symbolEffect(new BounceSymbolEffect(), this.deleteTrigger)
          Text('删除文件')
            .fontSize(14)
            .fontColor('#182431')
        }
      }
      .layoutWeight(1)
      .height(112)
      .backgroundColor('#E8EEF5')
      .enabled(this.fileCount > 0)
      .accessibilityText('删除一个示例文件')
      .onClick(() => {
        if (this.fileCount > 0) {
          this.fileCount--;
          this.deleteTrigger++;
          this.lastAction = `删除文件，剩余 ${this.fileCount} 个`;
        }
      })
    }
    .width('100%')
  }

  aboutToDisappear(): void {
    this.animationActive = false;
  }

  @Builder
  symbolPreview() {
    SampleNote({
      title: '可操作的独立符号',
      detail: '选择资源、颜色和渲染策略，点击主符号观察重复动效与点击计数。工具栏保留自己的固定资源。'
    })
    Column({ space: 10 }) {
      SymbolGlyph(SYMBOL_SOURCES[this.sourceIndex])
        .fontSize(SYMBOL_SIZES[this.sizeIndex])
        .fontColor(SYMBOL_PALETTES[this.paletteIndex])
        .fontWeight(SYMBOL_WEIGHTS[this.weightIndex])
        .renderingStrategy(SYMBOL_RENDERINGS[this.renderingIndex])
        .symbolEffect(new BounceSymbolEffect(), this.previewTrigger)
        .accessibilityText(SYMBOL_NAMES[this.sourceIndex])
        .onClick(() => {
          this.previewClicks++;
          this.previewTrigger++;
          this.lastAction = `点击主符号：${SYMBOL_NAMES[this.sourceIndex]}`;
        })
      Text(SYMBOL_NAMES[this.sourceIndex])
        .fontSize(16)
        .fontColor('#475569')
    }
    .width('100%')
    .height(150)
    .backgroundColor('#F8FAFC')
    .border({ width: 1, color: '#CBD5E1' })
    .borderRadius(12)
    Row({ space: 8 }) {
      SampleMetric({ title: '主符号点击', value: this.previewClicks.toString() })
      SampleMetric({ title: '文件数量', value: this.fileCount.toString() })
      SampleMetric({ title: '网络状态', value: this.connected ? '连接' : '断开' })
    }
    .width('100%')
  }

  @Builder
  symbolOptions() {
    SampleChoices({
      title: '主符号资源',
      options: SYMBOL_NAMES,
      selected: this.sourceIndex,
      onSelect: (index: number) => {
        this.sourceIndex = index;
        this.previewTrigger++;
      }
    })
    SampleChoices({
      title: '主符号颜色数组',
      options: ['蓝 / 绿 / 白', '紫 / 橙 / 白', '深灰 / 红 / 浅灰'],
      selected: this.paletteIndex,
      onSelect: (index: number) => {
        this.paletteIndex = index;
      }
    })
    SampleChoices({
      title: '主符号渲染策略',
      options: ['单色', '多色', '多层透明度'],
      selected: this.renderingIndex,
      onSelect: (index: number) => {
        this.renderingIndex = index;
      }
    })
    SampleChoices({
      title: '主符号字重',
      options: ['Lighter', 'Normal', 'Bold'],
      selected: this.weightIndex,
      onSelect: (index: number) => {
        this.weightIndex = index;
      }
    })
    Button('再次触发主符号弹跳')
      .onClick(() => {
        this.previewTrigger++;
      })
  }

  @Builder
  renderingComparison() {
    SampleNote({
      title: '同一资源的渲染对照',
      detail: '三列均使用多层文件夹资源与当前颜色数组，分别固定为三种渲染策略。'
    })
    Row({ space: 8 }) {
      ForEach([0, 1, 2], (index: number) => {
        Column({ space: 10 }) {
          SymbolGlyph($r('sys.symbol.ohos_folder_badge_plus'))
            .fontSize(48)
            .fontColor(SYMBOL_PALETTES[this.paletteIndex])
            .renderingStrategy(SYMBOL_RENDERINGS[index])
          Text(['单色', '多色', '透明度'][index])
            .fontSize(14)
            .fontColor('#475569')
        }
        .layoutWeight(1)
        .padding({ top: 16, bottom: 16 })
        .backgroundColor('#F1F5F9')
        .borderRadius(8)
      }, (index: number) => index.toString())
    }
    .width('100%')
  }

  @Builder
  weightComparison() {
    SampleNote({
      title: '同一字号的字重对照',
      detail: '三列使用同一回收站符号与同一颜色，便于比较轮廓粗细。'
    })
    Row({ space: 8 }) {
      ForEach([0, 1, 2], (index: number) => {
        Column({ space: 10 }) {
          SymbolGlyph($r('sys.symbol.ohos_trash'))
            .fontSize(48)
            .fontColor(['#005BBB'])
            .fontWeight(SYMBOL_WEIGHTS[index])
          Text(['Lighter', 'Normal', 'Bold'][index])
            .fontSize(14)
            .fontColor('#475569')
        }
        .layoutWeight(1)
        .padding({ top: 16, bottom: 16 })
        .backgroundColor('#F1F5F9')
        .borderRadius(8)
      }, (index: number) => index.toString())
    }
    .width('100%')
  }

  @Builder
  continuousEffect() {
    SampleNote({
      title: '开关控制的层级动效',
      detail: '按钮控制下方文件夹的持续效果；主符号仍由数值触发弹跳，两种控制方式相互独立。'
    })
    Row({ space: 16 }) {
      SymbolGlyph($r('sys.symbol.ohos_folder_badge_plus'))
        .fontSize(64)
        .fontColor(SYMBOL_PALETTES[this.paletteIndex])
        .renderingStrategy(SymbolRenderingStrategy.MULTIPLE_COLOR)
        .symbolEffect(new HierarchicalSymbolEffect(), this.animationActive)
      Column({ space: 8 }) {
        Text(this.animationActive ? '持续动效开关：开' : '持续动效开关：关')
          .fontSize(14)
        Button(this.animationActive ? '停止层级动效' : '开启层级动效')
          .fontSize(14)
          .onClick(() => {
            this.animationActive = !this.animationActive;
          })
      }
      .layoutWeight(1)
    }
    .width('100%')
    .padding(12)
    .backgroundColor('#F8FAFC')
    .borderRadius(8)
  }

  @Builder
  resourceGallery() {
    SampleNote({
      title: '资源选择画廊',
      detail: '直接点击下面的符号卡片可选择主符号，随后使用上方参数观察同一资源的不同外观。'
    })
    Row({ space: 8 }) {
      ForEach(SYMBOL_SOURCES, (source: Resource, index: number) => {
        Button({ type: ButtonType.Normal }) {
          Column({ space: 10 }) {
            SymbolGlyph(source)
              .fontSize(36)
              .fontColor(SYMBOL_PALETTES[this.paletteIndex])
              .renderingStrategy(SYMBOL_RENDERINGS[this.renderingIndex])
            Text(SYMBOL_NAMES[index])
              .fontSize(13)
              .fontColor('#182431')
          }
        }
        .layoutWeight(1)
        .height(104)
        .backgroundColor(index === this.sourceIndex ? '#DBEAFE' : '#F1F5F9')
        .border({ width: 1, color: index === this.sourceIndex ? '#005BBB' : '#CBD5E1' })
        .accessibilityText(`选择${SYMBOL_NAMES[index]}符号`)
        .onClick(() => {
          this.sourceIndex = index;
          this.previewTrigger++;
          this.lastAction = `通过画廊选择：${SYMBOL_NAMES[index]}`;
        })
      }, (source: Resource, index: number) => index.toString())
    }
    .width('100%')
  }

  build() {
    Scroll() {
      Column({ space: 16 }) {
        SampleNote({
          title: 'SymbolGlyph：文件工具栏',
          detail: '点击图标按钮切换网络、增减示例文件。操作后触发对应符号的弹跳，文件数为零时禁用删除。'
        })
        this.symbolPreview()
        this.symbolOptions()
        this.resourceGallery()
        this.fileActions()
        Text(`网络：${this.connected ? '已连接' : '已断开'}；文件：${this.fileCount} 个`)
          .fontSize(18)
        Text(this.lastAction)
          .fontSize(16)
          .fontColor('#475569')
        SampleChoices({
          title: '工具栏符号字号（fp）',
          options: ['24', '36', '48', '64'],
          selected: this.sizeIndex,
          onSelect: (index: number) => {
            this.sizeIndex = index;
          }
        })
        SampleNote({
          title: '操作说明',
          detail: '文件数和网络状态仅保存在本页，用于演示状态驱动的图标颜色、按钮禁用与重复动效。'
        })
        this.renderingComparison()
        this.weightComparison()
        this.continuousEffect()
        Button('重置全部符号场景')
          .onClick(() => this.reset())
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding({ bottom: 24 })
    }
    .width('100%')
    .height('100%')
  }
}
