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
import { LINK_CASES } from './SampleData';

// Based on the text/image Hyperlink example in OpenHarmony docs; see README.md.
@Component
export struct HyperlinkSample {
  @State caseIndex: number = 0;
  @State colorIndex: number = 0;
  @State widthIndex: number = 2;
  @State paddingIndex: number = 1;
  @State opacityIndex: number = 0;
  @State enabledLink: boolean = true;
  @State draggableLink: boolean = false;
  @State useCustomRegion: boolean = false;
  @State focusCount: number = 0;
  @State blurCount: number = 0;
  @State hoverCount: number = 0;
  @State isHovered: boolean = false;
  @State lastInteraction: string = '尚无交互';
  private colors: ResourceColor[] = ['#005BBB', '#B45309', '#047857', '#7C3AED'];
  private widths: string[] = ['55%', '75%', '100%'];
  private paddings: number[] = [0, 8, 20];
  private opacities: number[] = [1, 0.7, 0.4];

  private reset(): void {
    this.caseIndex = 0;
    this.colorIndex = 0;
    this.widthIndex = 2;
    this.paddingIndex = 1;
    this.opacityIndex = 0;
    this.enabledLink = true;
    this.draggableLink = false;
    this.useCustomRegion = false;
    this.clearEvents();
  }

  private clearEvents(): void {
    this.focusCount = 0;
    this.blurCount = 0;
    this.hoverCount = 0;
    this.isHovered = false;
    this.lastInteraction = '尚无交互';
  }

  @Builder
  preview() {
    SampleNote({
      title: LINK_CASES[this.caseIndex].name,
      detail: LINK_CASES[this.caseIndex].hint
    })
    Hyperlink(LINK_CASES[this.caseIndex].address, LINK_CASES[this.caseIndex].content)
      .color(this.colors[this.colorIndex])
      .width(this.widths[this.widthIndex])
      .padding(this.paddings[this.paddingIndex])
      .opacity(this.opacities[this.opacityIndex])
      .enabled(this.enabledLink)
      .draggable(this.draggableLink)
      .focusable(true)
      .responseRegion({
        x: 0,
        y: 0,
        width: this.useCustomRegion ? '50%' : '100%',
        height: '100%'
      })
      .border({ width: 1, color: '#94A3B8' })
      .backgroundColor(this.isHovered ? '#DBEAFE' : '#F8FAFC')
      .onFocus(() => {
        this.focusCount++;
        this.lastInteraction = '主链接获得焦点';
      })
      .onBlur(() => {
        this.blurCount++;
        this.lastInteraction = '主链接失去焦点';
      })
      .onHover((hovered: boolean) => {
        this.isHovered = hovered;
        this.hoverCount++;
        this.lastInteraction = hovered ? '指针进入主链接' : '指针离开主链接';
      })
    Text('当前目标地址')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Text(LINK_CASES[this.caseIndex].address)
      .fontSize(14)
      .fontColor('#475569')
      .width('100%')
    Text(`启用：${this.enabledLink}；拖拽：${this.draggableLink}`)
      .fontSize(14)
    Text(this.useCustomRegion ? '响应区域：边框内左半区域' : '响应区域：整个组件')
      .fontSize(14)
  }

  @Builder
  controls() {
    SampleChoices({
      title: '链接内容',
      options: LINK_CASES.map((item) => item.name),
      selected: this.caseIndex,
      onSelect: (index: number) => {
        this.caseIndex = index;
      }
    })
    SampleChoices({
      title: '文字颜色',
      options: ['蓝色', '棕色', '绿色', '紫色'],
      selected: this.colorIndex,
      onSelect: (index: number) => {
        this.colorIndex = index;
      }
    })
    SampleChoices({
      title: '组件宽度',
      options: ['55%', '75%', '100%'],
      selected: this.widthIndex,
      onSelect: (index: number) => {
        this.widthIndex = index;
      }
    })
    SampleChoices({
      title: '内边距（vp）',
      options: ['0', '8', '20'],
      selected: this.paddingIndex,
      onSelect: (index: number) => {
        this.paddingIndex = index;
      }
    })
    SampleChoices({
      title: '整体透明度',
      options: ['1', '0.7', '0.4'],
      selected: this.opacityIndex,
      onSelect: (index: number) => {
        this.opacityIndex = index;
      }
    })
    Button(this.enabledLink ? '链接启用：开' : '链接启用：关')
      .onClick(() => {
        this.enabledLink = !this.enabledLink;
      })
    Button(this.draggableLink ? '允许拖拽：开' : '允许拖拽：关')
      .onClick(() => {
        this.draggableLink = !this.draggableLink;
      })
    Button(this.useCustomRegion ? '左半响应区域：开' : '左半响应区域：关')
      .onClick(() => {
        this.useCustomRegion = !this.useCustomRegion;
      })
    Button('重置 Hyperlink')
      .onClick(() => this.reset())
  }

  @Builder
  contentComparison() {
    SampleNote({
      title: '地址和显示内容',
      detail: '同一目标地址分别使用显式标题和省略 content 的写法。'
    })
    Text('显式指定 content')
      .fontSize(16)
    Hyperlink(LINK_CASES[this.caseIndex].address, '点击查看当前链接')
      .color(this.colors[this.colorIndex])
      .width('100%')
      .padding(12)
      .border({ width: 1, color: '#94A3B8' })
    Text('省略 content')
      .fontSize(16)
    Hyperlink(LINK_CASES[this.caseIndex].address)
      .color(this.colors[this.colorIndex])
      .width('100%')
      .padding(12)
      .border({ width: 1, color: '#94A3B8' })
    Text('同一地址的不同标题')
      .fontSize(16)
    Hyperlink('https://example.com/', '示例站点')
      .color('#005BBB')
      .padding(8)
    Hyperlink('https://example.com/', 'Go to the developer website')
      .color('#047857')
      .padding(8)
  }

  @Builder
  imageLink() {
    SampleNote({
      title: '图片形式的超链接',
      detail: '使用工程已有的 startIcon 图片；点击图片由系统处理当前目标地址。'
    })
    Hyperlink(LINK_CASES[this.caseIndex].address) {
      Image($r('app.media.startIcon'))
        .width(120)
        .height(120)
        .objectFit(ImageFit.Contain)
    }
    .width(144)
    .height(144)
    .padding(12)
    .border({ width: 1, color: '#94A3B8' })
    Text('图片子节点与文本链接分别展示，不添加图片下载或自定义资源。')
      .fontSize(14)
      .fontColor('#475569')
  }

  @Builder
  enabledComparison() {
    Text('固定对照：启用与禁用')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Hyperlink('https://example.com/', '启用：可以点击')
      .color('#005BBB')
      .enabled(true)
      .width('100%')
      .padding(12)
      .backgroundColor('#EFF6FF')
    Hyperlink('https://example.com/', '禁用：用于状态对照')
      .color('#005BBB')
      .enabled(false)
      .width('100%')
      .padding(12)
      .backgroundColor('#F1F5F9')
    Text('固定对照：拖拽属性')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Hyperlink('https://example.com/', '长按尝试拖拽此链接')
      .color('#047857')
      .draggable(true)
      .width('100%')
      .padding(12)
      .backgroundColor('#ECFDF5')
    Hyperlink('https://example.com/', '此链接关闭拖拽')
      .color('#047857')
      .draggable(false)
      .width('100%')
      .padding(12)
      .backgroundColor('#F1F5F9')
  }

  @Builder
  eventPanel() {
    SampleNote({
      title: '主链接的焦点与悬停',
      detail: '连接键盘或鼠标后观察；浏览器跳转请在设备上验证。'
    })
    Text(`获得焦点：${this.focusCount}`)
      .fontSize(14)
    Text(`失去焦点：${this.blurCount}`)
      .fontSize(14)
    Text(`悬停变化：${this.hoverCount}`)
      .fontSize(14)
    Text(this.lastInteraction)
      .fontSize(14)
      .fontColor('#005BBB')
    Button('清空交互记录')
      .onClick(() => this.clearEvents())
  }

  build() {
    Scroll() {
      Column({ space: 12 }) {
        SampleNote({
          title: 'Hyperlink',
          detail: '点击示例会交由系统浏览器处理地址；可先观察文本、图片与启用状态。'
        })
        this.preview()
        this.controls()
        this.contentComparison()
        this.imageLink()
        this.enabledComparison()
        this.eventPanel()
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding({ bottom: 24 })
    }
    .width('100%')
    .height('100%')
  }
}
