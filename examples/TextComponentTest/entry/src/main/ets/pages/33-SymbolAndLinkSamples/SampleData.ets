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

export interface MarqueeCase {
  name: string;
  text: string;
  hint: string;
}

export const MARQUEE_CASES: MarqueeCase[] = [
  {
    name: '英文长句',
    text: 'Running Marquee: OpenHarmony provides a declarative UI framework for application development.',
    hint: '长文本用于观察滚动方向、步长与完整循环。'
  },
  {
    name: '中文通知',
    text: '系统通知：这是一段用于演示跑马灯滚动效果的长文本，请观察文字从容器一侧进入并从另一侧离开。',
    hint: '比较中文文本在不同字号和宽度下的滚动。'
  },
  {
    name: '中英混排',
    text: 'OpenHarmony 开发者活动：ArkUI Sample Gallery，欢迎体验 SymbolGlyph、SymbolSpan、Marquee 和 Hyperlink。',
    hint: '观察中英文与标点组成的完整内容。'
  },
  {
    name: '数字与标点',
    text: '0123456789 | 10:30 - 12:00 | 123.45% | A+B=C | 订单编号：202612040001',
    hint: '数字便于辨认滚动过程中当前位置的变化。'
  },
  {
    name: '重复片段',
    text: '第一段 AAA | 第二段 BBB | 第三段 CCC | 第四段 DDD | 第五段 EEE',
    hint: '利用不同片段标记观察更新前后的滚动位置。'
  },
  {
    name: '短文本',
    text: 'Hi',
    hint: '内容短于容器时，观察其与长文本的滚动差异。'
  },
  {
    name: '单字符',
    text: '字',
    hint: '单字符用于观察极短内容的显示。'
  },
  {
    name: '空文本',
    text: '',
    hint: '空文本用于检查切换后是否保留上一段可见内容。'
  }
];

export interface LinkCase {
  name: string;
  address: string;
  content: string;
  hint: string;
}

export const LINK_CASES: LinkCase[] = [
  {
    name: '示例站点',
    address: 'https://example.com/',
    content: '访问示例站点',
    hint: '沿用官方文档的示例地址，点击后由系统处理链接。'
  },
  {
    name: '官方文档',
    address: 'https://gitcode.com/openharmony/docs',
    content: 'OpenHarmony 文档',
    hint: '文本内容与目标地址分别配置。'
  },
  {
    name: '引擎仓库',
    address: 'https://gitcode.com/openharmony/arkui_ace_engine',
    content: 'ArkUI 引擎源码',
    hint: '切换链接时，同时观察显示文本和下方地址。'
  },
  {
    name: '英文标题',
    address: 'https://example.com/',
    content: 'Go to the developer website',
    hint: '沿用官方示例的英文标题，观察窄容器布局。'
  },
  {
    name: '长标题',
    address: 'https://gitcode.com/openharmony/docs',
    content: '点击阅读 OpenHarmony 应用开发文档，了解 ArkUI 符号、文本滚动和超链接组件的使用方法。',
    hint: '长标题用于观察约束宽度与响应区域。'
  },
  {
    name: '带片段地址',
    address: 'https://example.com/#sample',
    content: '打开示例页面的 sample 片段',
    hint: '记录链接地址包含片段时的系统跳转行为。'
  }
];
