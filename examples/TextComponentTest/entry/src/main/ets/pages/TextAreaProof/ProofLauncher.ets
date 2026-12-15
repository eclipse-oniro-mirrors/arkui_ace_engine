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

import { SelectionType } from './SelectionType';
import { ParagraphHeadings } from './ParagraphHeadings';
import { SearchMarks } from './SearchMarks';
import { LineRhythm } from './LineRhythm';
import { TrackingProof } from './TrackingProof';
import { FormulaNotes } from './FormulaNotes';
import { QuoteBlocks } from './QuoteBlocks';
import { RevisionMarks } from './RevisionMarks';
import { TaskListProof } from './TaskListProof';
import { LabelValues } from './LabelValues';
import { SpotShadow } from './SpotShadow';
import { OutlineProof } from './OutlineProof';
import { SelectedExcerpt } from './SelectedExcerpt';
import { DialogueProof } from './DialogueProof';
import { InlineTerms } from './InlineTerms';
import { TimeCues } from './TimeCues';
import { PairedLines } from './PairedLines';
import { ExcerptWindow } from './ExcerptWindow';

interface Example {
  name: string;
  title: string;
  detail: string;
}

const examples: Example[] = [
  { name: 'SelectionType', title: '选区字形', detail: '选中文字调整字重和字号，收起选区后观察全文。' },
  { name: 'ParagraphHeadings', title: '标题和正文', detail: '把第一行作为标题，其余段落按正文缩进。' },
  { name: 'SearchMarks', title: '匹配词标记', detail: '键入查找词，切换大小写敏感及全部匹配。' },
  { name: 'LineRhythm', title: '长短段落行高', detail: '修改长段落和短段落的行高，改变字数分界观察排版。' },
  { name: 'TrackingProof', title: '中英文字距', detail: '选择英文、数字或选区，调整相应字符的字距。' },
  { name: 'FormulaNotes', title: '公式基线', detail: '在草稿中用 ^ 或 _ 标记后续数字，比较上标与下标。' },
  { name: 'QuoteBlocks', title: '引用段落', detail: '在行首输入 > 标记引用，选择引用的缩进和颜色。' },
  { name: 'RevisionMarks', title: '行内校改', detail: '用 ~~ 标记待删文字，用 ++ 标记新增文字，可对比修订稿与定稿。' },
  { name: 'TaskListProof', title: '勾选清单', detail: '每行用 [ ] 或 [x] 开头，查看待办、已完成或完整清单。' },
  { name: 'LabelValues', title: '键值排版', detail: '每行用分隔符隔开标签和值。切换分隔符，观察未匹配行的显示。' },
  { name: 'SpotShadow', title: '阴影校样', detail: '选中文字比较硬边和柔边阴影。可独立调节阴影距离与模糊半径。' },
  { name: 'OutlineProof', title: '提取大纲', detail: '用一到三级井号标记标题，按所选层级提取草稿大纲。' },
  { name: 'SelectedExcerpt', title: '选区摘录', detail: '选中草稿中的一段生成摘录，按需附上出处和段落编号。' },
  { name: 'DialogueProof', title: '对白角色', detail: '以角色名和冒号区分对白，单独突出某位发言者或所有角色名。' },
  { name: 'InlineTerms', title: '术语对照', detail: '使用方括号标记术语，可保留括号或仅突出术语正文。' },
  { name: 'TimeCues', title: '时间轴字幕', detail: '按行输入分秒时间戳，通过播放位置高亮最近的一条字幕。' },
  { name: 'PairedLines', title: '双语对照', detail: '交替输入原文和译文，切换双语或单语预览。空白行开始新的一组。' },
  { name: 'ExcerptWindow', title: '选区上下文', detail: '选中一个词，调整前后各保留几行，生成带上下文的批注摘录。' }
];

@Component
struct ProofGallery {
  private stack: NavPathStack = new NavPathStack();
  onClose: () => void = () => {};

  @Builder
  destination(name: string) {
    NavDestination() {
      if (name === 'SelectionType') {
        SelectionType()
      } else if (name === 'ParagraphHeadings') {
        ParagraphHeadings()
      } else if (name === 'SearchMarks') {
        SearchMarks()
      } else if (name === 'LineRhythm') {
        LineRhythm()
      } else if (name === 'TrackingProof') {
        TrackingProof()
      } else if (name === 'FormulaNotes') {
        FormulaNotes()
      } else if (name === 'QuoteBlocks') {
        QuoteBlocks()
      } else if (name === 'RevisionMarks') {
        RevisionMarks()
      } else if (name === 'TaskListProof') {
        TaskListProof()
      } else if (name === 'LabelValues') {
        LabelValues()
      } else if (name === 'SpotShadow') {
        SpotShadow()
      } else if (name === 'OutlineProof') {
        OutlineProof()
      } else if (name === 'SelectedExcerpt') {
        SelectedExcerpt()
      } else if (name === 'DialogueProof') {
        DialogueProof()
      } else if (name === 'InlineTerms') {
        InlineTerms()
      } else if (name === 'TimeCues') {
        TimeCues()
      } else if (name === 'PairedLines') {
        PairedLines()
      } else if (name === 'ExcerptWindow') {
        ExcerptWindow()
      }
    }
    .title(examples.find((item: Example) => item.name === name)?.title ?? '')
  }

  build() {
    Navigation(this.stack) {
      Column({ space: 8 }) {
        List({ space: 8 }) {
          ForEach(examples, (item: Example) => {
            ListItem() {
              Column({ space: 4 }) {
                Text(item.title)
                  .fontSize(18)
                  .fontWeight(FontWeight.Medium)
                Text(item.detail)
                  .fontSize(14)
              }
              .alignItems(HorizontalAlign.Start)
              .width('100%')
              .padding(12)
              .onClick(() => this.stack.pushPathByName(item.name, undefined))
              .accessibilityGroup(true)
            }
          }, (item: Example) => item.name)
        }
        .layoutWeight(1)
        Button('返回首页')
          .onClick(() => this.onClose())
      }
      .padding(12)
      .height('100%')
      .width('100%')
    }
    .title('TextArea 草稿排版')
    .titleMode(NavigationTitleMode.Mini)
    .mode(NavigationMode.Stack)
    .navDestination(this.destination)
  }
}

@Component
export struct ProofLauncher {
  @State private opened: boolean = false;

  @Builder
  gallery() {
    ProofGallery({ onClose: () => { this.opened = false; } })
  }

  build() {
    Button('TextArea 草稿排版')
      .onClick(() => { this.opened = true; })
      .bindContentCover($$this.opened, this.gallery)
  }
}
