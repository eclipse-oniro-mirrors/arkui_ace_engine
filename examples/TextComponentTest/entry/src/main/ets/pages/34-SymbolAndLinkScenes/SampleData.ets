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

export interface DocumentRecord {
  id: number;
  title: string;
  count: number;
  owner: string;
  note: string;
}

export interface NoticeRecord {
  title: string;
  text: string;
  hint: string;
}

export interface DirectoryLink {
  id: number;
  title: string;
  address: string;
  description: string;
  category: number;
}

export const SYMBOL_SOURCES: Resource[] = [
  $r('sys.symbol.ohos_wifi'),
  $r('sys.symbol.ohos_folder_badge_plus'),
  $r('sys.symbol.ohos_trash')
];
export const SYMBOL_NAMES: string[] = ['网络', '新建文件夹', '回收站'];
export const SYMBOL_SIZES: number[] = [24, 36, 48, 64];
export const SYMBOL_PALETTES: ResourceColor[][] = [
  ['#005BBB', '#047857', '#FFFFFF'],
  ['#7C3AED', '#D97706', '#FFFFFF'],
  ['#182431', '#DC2626', '#E2E8F0']
];
export const SYMBOL_RENDERINGS: SymbolRenderingStrategy[] = [
  SymbolRenderingStrategy.SINGLE,
  SymbolRenderingStrategy.MULTIPLE_COLOR,
  SymbolRenderingStrategy.MULTIPLE_OPACITY
];
export const SYMBOL_WEIGHTS: FontWeight[] = [FontWeight.Lighter, FontWeight.Normal, FontWeight.Bold];
export const TEXT_ALIGNS: TextAlign[] = [TextAlign.Start, TextAlign.Center, TextAlign.End];
export const PARAGRAPH_LINES: number[] = [1, 2, 4];
export const MARQUEE_STEPS: number[] = [2, 6, 12];
export const MARQUEE_LOOPS: number[] = [1, 3, -1];
export const CONTENT_WIDTHS: string[] = ['65%', '85%', '100%'];
export const LINK_COLORS: ResourceColor[] = ['#005BBB', '#047857', '#7C3AED'];

export const DOCUMENTS: DocumentRecord[] = [
  {
    id: 0,
    title: '设计资料',
    count: 8,
    owner: '设计组',
    note: '包括组件草图、交互说明与颜色方案。请在网络连接后同步最新的设计资料。'
  },
  {
    id: 1,
    title: '开发笔记',
    count: 12,
    owner: '开发组',
    note: '记录 ArkUI 组件使用方式、接口约束与问题定位过程，支持长段落的图文混排观察。'
  },
  {
    id: 2,
    title: '验证记录',
    count: 5,
    owner: '测试组',
    note: '包含操作步骤、设备版本和实际观察结果。完成验证后请及时更新记录。'
  },
  {
    id: 3,
    title: '归档文件',
    count: 0,
    owner: '维护组',
    note: '当前目录为空，可通过示例按钮演示本地计数变化和空目录状态。'
  }
];

export const NOTICES: NoticeRecord[] = [
  {
    title: '活动通知',
    text: '活动通知：OpenHarmony 开发者交流活动即将开始，欢迎前往活动专区查看议程、时间与参与方式。',
    hint: '中文长通知用于观察完整的一轮滚动。'
  },
  {
    title: '服务提醒',
    text: '服务提醒：今晚将进行系统维护，请提前保存工作内容，维护完成后可继续使用文件同步服务。',
    hint: '暂停后可继续播放，也可从头重播本条提醒。'
  },
  {
    title: '版本更新',
    text: '版本更新：本次更新新增符号工具栏、图文状态卡与资源链接目录，欢迎体验并反馈使用感受。',
    hint: '播放中更新内容，用于对照两种文本更新策略。'
  },
  {
    title: '开发者广播',
    text: 'ArkUI Sample Gallery: SymbolGlyph, SymbolSpan, Marquee and Hyperlink are ready for your next application.',
    hint: '英文长句用于比较步长、字号与容器宽度。'
  }
];

export const DIRECTORY_LINKS: DirectoryLink[] = [
  {
    id: 0,
    title: 'OpenHarmony 应用开发文档',
    address: 'https://gitcode.com/openharmony/docs',
    description: '查看组件介绍、接口说明和应用开发指南。',
    category: 0
  },
  {
    id: 1,
    title: 'OpenHarmony 应用示例',
    address: 'https://gitcode.com/openharmony/applications_app_samples',
    description: '浏览官方应用示例，了解组件在应用中的组合使用。',
    category: 1
  },
  {
    id: 2,
    title: 'ArkUI 引擎源码',
    address: 'https://gitcode.com/openharmony/arkui_ace_engine',
    description: '查看 ArkUI 引擎实现及本工程中的组件示例。',
    category: 1
  },
  {
    id: 3,
    title: 'OpenHarmony 项目介绍',
    address: 'https://www.openharmony.cn/',
    description: '了解项目动态、社区活动与贡献方式。',
    category: 0
  }
];
