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
import { DIRECTORY_LINKS, DirectoryLink, LINK_COLORS, CONTENT_WIDTHS } from './SampleData';


@Component
export struct HyperlinkWorkflowSample {
  @State selected: number = 0;
  @State enabledLinks: boolean = true;
  @State draggableLinks: boolean = false;
  @State categoryIndex: number = 0;
  @State colorIndex: number = 0;
  @State widthIndex: number = 2;
  @State paddingIndex: number = 1;
  @State halfRegion: boolean = false;
  @State showAddress: boolean = false;
  @State showDirectoryAddresses: boolean = true;
  @State isHovered: boolean = false;
  @State focusCount: number = 0;
  @State blurCount: number = 0;
  @State hoverCount: number = 0;
  @State eventSequence: number = 0;
  @State events: string[] = [];
  private paddings: number[] = [0, 8, 20];
  private links: DirectoryLink[] = DIRECTORY_LINKS;

  private reset(): void {
    this.selected = 0;
    this.enabledLinks = true;
    this.draggableLinks = false;
    this.categoryIndex = 0;
    this.colorIndex = 0;
    this.widthIndex = 2;
    this.paddingIndex = 1;
    this.halfRegion = false;
    this.showAddress = false;
    this.showDirectoryAddresses = true;
    this.clearEvents();
  }

  @Builder
  directory() {
    ForEach(this.visibleLinks(), (link: DirectoryLink) => {
      Column({ space: 8 }) {
        Hyperlink(link.address, link.title)
          .color('#005BBB')
          .width('100%')
          .padding(8)
          .enabled(this.enabledLinks)
          .draggable(this.draggableLinks)
          .accessibilityText(link.title)
        if (this.showDirectoryAddresses) {
          Text(link.address)
            .fontSize(12)
            .fontColor('#64748B')
            .width('100%')
        }
        Button('用作主链接和图片目标')
          .fontSize(13)
          .onClick(() => {
            this.selected = link.id;
          })
        Text(link.description)
          .fontSize(14)
          .fontColor('#475569')
          .width('100%')
      }
      .width('100%')
      .padding(12)
      .backgroundColor('#F1F5F9')
      .borderRadius(12)
    }, (link: DirectoryLink) => link.address)
  }

  @Builder
  imageEntry() {
    SampleNote({
      title: '图片入口',
      detail: '选择目标后，图片和地址链接会同步更新；点击任一入口由系统处理目标地址。'
    })
    SampleChoices({
      title: '图片目标',
      options: DIRECTORY_LINKS.map((link: DirectoryLink) => link.title),
      selected: this.selected,
      onSelect: (index: number) => {
        this.selected = index;
      }
    })
    Hyperlink(this.links[this.selected].address) {
      Image($r('app.media.startIcon'))
        .width(80)
        .height(80)
        .objectFit(ImageFit.Contain)
    }
    .width(104)
    .height(104)
    .padding(12)
    .enabled(this.enabledLinks)
    .draggable(this.draggableLinks)
    .border({ width: 1, color: '#94A3B8' })
    .accessibilityText(`打开${this.links[this.selected].title}`)
    Text(this.links[this.selected].title)
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Hyperlink(this.links[this.selected].address)
      .color('#005BBB')
      .width('100%')
      .padding(8)
      .enabled(this.enabledLinks)
      .draggable(this.draggableLinks)
  }

  private visibleLinks(): DirectoryLink[] {
    return this.categoryIndex === 0 ? this.links :
      this.links.filter((link: DirectoryLink) => link.category === this.categoryIndex - 1);
  }

  private currentLink(): DirectoryLink {
    return this.links[this.selected];
  }

  private record(event: string): void {
    this.eventSequence++;
    this.events = [`${this.eventSequence}. ${event}`, ...this.events].slice(0, 8);
  }

  private clearEvents(): void {
    this.isHovered = false;
    this.focusCount = 0;
    this.blurCount = 0;
    this.hoverCount = 0;
    this.eventSequence = 0;
    this.events = [];
  }

  @Builder
  directoryOptions() {
    SampleChoices({
      title: '目录分类',
      options: ['全部', '文档与介绍', '源码与示例'],
      selected: this.categoryIndex,
      onSelect: (index: number) => {
        this.categoryIndex = index;
      }
    })
    Text(`当前分类共 ${this.visibleLinks().length} 项；主链接目标：${this.currentLink().title}`)
      .fontSize(14)
      .fontColor('#475569')
    Button(this.showDirectoryAddresses ? '隐藏目录地址' : '显示目录地址')
      .fontSize(14)
      .onClick(() => {
        this.showDirectoryAddresses = !this.showDirectoryAddresses;
      })
  }

  @Builder
  selectedLinkPreview() {
    SampleNote({
      title: '主链接预览',
      detail: '下面的外观、响应区域与焦点统计只作用于主链接；目录和图片入口共享统一启用、拖拽开关。'
    })
    Hyperlink(this.currentLink().address, this.showAddress ? '' : this.currentLink().title)
      .color(LINK_COLORS[this.colorIndex])
      .width(CONTENT_WIDTHS[this.widthIndex])
      .padding(this.paddings[this.paddingIndex])
      .enabled(this.enabledLinks)
      .draggable(this.draggableLinks)
      .focusable(true)
      .accessibilityText(this.currentLink().title)
      .responseRegion({
        x: 0,
        y: 0,
        width: this.halfRegion ? '50%' : '100%',
        height: '100%'
      })
      .backgroundColor(this.isHovered ? '#DBEAFE' : '#F8FAFC')
      .border({ width: 1, color: '#94A3B8' })
      .onFocus(() => {
        this.focusCount++;
        this.record('主链接获得焦点');
      })
      .onBlur(() => {
        this.blurCount++;
        this.record('主链接失去焦点');
      })
      .onHover((hovered: boolean) => {
        this.isHovered = hovered;
        this.hoverCount++;
        this.record(hovered ? '指针进入主链接' : '指针离开主链接');
      })
    Text(this.currentLink().address)
      .fontSize(14)
      .fontColor('#64748B')
      .width('100%')
    Text(this.halfRegion ? '响应区域：边框内左半部分' : '响应区域：整个主链接')
      .fontSize(14)
      .fontColor('#475569')
  }

  @Builder
  attributeOptions() {
    SampleChoices({
      title: '主链接颜色',
      options: ['蓝色', '绿色', '紫色'],
      selected: this.colorIndex,
      onSelect: (index: number) => {
        this.colorIndex = index;
      }
    })
    SampleChoices({
      title: '主链接宽度',
      options: CONTENT_WIDTHS,
      selected: this.widthIndex,
      onSelect: (index: number) => {
        this.widthIndex = index;
      }
    })
    SampleChoices({
      title: '主链接内边距（vp）',
      options: ['0', '8', '20'],
      selected: this.paddingIndex,
      onSelect: (index: number) => {
        this.paddingIndex = index;
      }
    })
    Flex({ wrap: FlexWrap.Wrap }) {
      Button(this.halfRegion ? '使用完整响应区域' : '只响应左半区域')
        .fontSize(14)
        .margin({ right: 8, bottom: 8 })
        .onClick(() => {
          this.halfRegion = !this.halfRegion;
        })
      Button(this.showAddress ? '显示链接标题' : '显示目标地址')
        .fontSize(14)
        .onClick(() => {
          this.showAddress = !this.showAddress;
        })
    }
  }

  @Builder
  imageSizeComparison() {
    SampleNote({
      title: '图片链接的尺寸对照',
      detail: '两个入口使用工程同一张图片并指向当前目标，比较不同图片大小与点击区域。'
    })
    Row({ space: 24 }) {
      Column({ space: 8 }) {
        Hyperlink(this.currentLink().address) {
          Image($r('app.media.startIcon'))
            .width(32)
            .height(32)
            .objectFit(ImageFit.Contain)
        }
        .padding(8)
        .enabled(this.enabledLinks)
        .draggable(this.draggableLinks)
        .border({ width: 1, color: '#94A3B8' })
        .accessibilityText(`通过小图打开${this.currentLink().title}`)
        Text('图片 32vp')
          .fontSize(14)
      }
      Column({ space: 8 }) {
        Hyperlink(this.currentLink().address) {
          Image($r('app.media.startIcon'))
            .width(64)
            .height(64)
            .objectFit(ImageFit.Contain)
        }
        .padding(8)
        .enabled(this.enabledLinks)
        .draggable(this.draggableLinks)
        .border({ width: 1, color: '#94A3B8' })
        .accessibilityText(`通过大图打开${this.currentLink().title}`)
        Text('图片 64vp')
          .fontSize(14)
      }
    }
    .width('100%')
  }

  @Builder
  fixedStateComparison() {
    SampleNote({
      title: '固定状态的独立对照',
      detail: '这四条链接固定启用或拖拽属性，不受上方统一开关影响，目标地址与当前选择保持一致。'
    })
    Text('固定启用与固定禁用')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Hyperlink(this.currentLink().address, '固定启用：可以点击')
      .color('#005BBB')
      .enabled(true)
      .width('100%')
      .padding(12)
      .backgroundColor('#F1F5F9')
    Hyperlink(this.currentLink().address, '固定禁用：点击无响应')
      .color('#005BBB')
      .enabled(false)
      .width('100%')
      .padding(12)
      .backgroundColor('#F1F5F9')
    Text('固定允许与禁止拖拽')
      .fontSize(16)
      .fontWeight(FontWeight.Bold)
    Hyperlink(this.currentLink().address, '允许拖拽：长按并移动')
      .color('#047857')
      .draggable(true)
      .width('100%')
      .padding(12)
      .border({ width: 1, color: '#94A3B8' })
    Hyperlink(this.currentLink().address, '禁止拖拽：用于对照')
      .color('#B45309')
      .draggable(false)
      .width('100%')
      .padding(12)
      .border({ width: 1, color: '#94A3B8' })
  }

  @Builder
  interactionSummary() {
    SampleNote({
      title: '主链接的键盘与鼠标交互',
      detail: '使用键盘焦点和鼠标悬停观察主链接回调。外部网页由系统处理，以下事件不代表网页加载成功。'
    })
    Row({ space: 8 }) {
      SampleMetric({ title: '获得焦点', value: this.focusCount.toString() })
      SampleMetric({ title: '失去焦点', value: this.blurCount.toString() })
      SampleMetric({ title: '悬停变化', value: this.hoverCount.toString() })
    }
    .width('100%')
    SampleEventPanel({ title: '主链接最近交互', events: this.events })
    Button('清空交互统计')
      .fontSize(14)
      .onClick(() => this.clearEvents())
  }

  build() {
    Scroll() {
      Column({ space: 16 }) {
        SampleNote({
          title: 'Hyperlink：开发者资源目录',
          detail: '通过文本或图片入口访问开发资源。可统一禁用链接，或开启拖拽后长按文本链接观察效果。'
        })
        Flex({ wrap: FlexWrap.Wrap }) {
          Button(this.enabledLinks ? '禁用目录与预览' : '启用目录与预览')
            .margin({ right: 8, bottom: 8 })
            .onClick(() => {
              this.enabledLinks = !this.enabledLinks;
            })
          Button(this.draggableLinks ? '关闭拖拽' : '开启拖拽')
            .margin({ right: 8, bottom: 8 })
            .onClick(() => {
              this.draggableLinks = !this.draggableLinks;
            })
          Button('重置目录')
            .onClick(() => this.reset())
        }
        this.directoryOptions()
        this.directory()
        this.selectedLinkPreview()
        this.attributeOptions()
        this.imageEntry()
        this.imageSizeComparison()
        this.fixedStateComparison()
        this.interactionSummary()
      }
      .width('100%')
      .alignItems(HorizontalAlign.Start)
      .padding({ bottom: 24 })
    }
    .width('100%')
    .height('100%')
  }
}
