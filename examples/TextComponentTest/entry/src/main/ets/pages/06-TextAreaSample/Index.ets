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

// 示例来源：OpenHarmony 文档，OpenHarmony-v5.1.0-Release（CC BY 4.0）。
// zh-cn/application-dev/reference/apis-arkui/arkui-ts/ts-basic-components-textarea.md
// https://gitcode.com/openharmony/docs/tree/OpenHarmony-v5.1.0-Release
// 本目录将文档示例改写为交互页面，并按同一参考补充了组合用法。

interface Sample {
  title: string;
  page: string;
}

interface SampleGroup {
  title: string;
  samples: Sample[];
}

const groups: SampleGroup[] = [
  {
    title: '输入与编辑',
    samples: [
      { title: '设置与读取光标', page: 'CaretPosition' },
      { title: '字符上限与计数器', page: 'CharacterCounter' },
      { title: '按范围选中文字', page: 'ProgrammaticSelection' },
      { title: '输入过滤与拒绝回调', page: 'InputFilterSample' },
      { title: '插入和删除回调', page: 'EditingCallbacks' },
      { title: '提交编辑前校验全文', page: 'ChangeValidation' },
      { title: '草稿的编辑状态', page: 'DraftEditing' }
    ]
  },
  {
    title: '键盘与表单',
    samples: [
      { title: '自定义数字键盘', page: 'CustomKeypad' },
      { title: '自定义键盘避让', page: 'KeyboardAvoidance' },
      { title: '回车键与提交', page: 'EnterKey' },
      { title: '地址表单自动填充', page: 'AddressAutoFill' }
    ]
  },
  {
    title: '菜单与内容',
    samples: [
      { title: '为选区添加菜单项', page: 'SelectionMenu' },
      { title: '复制、剪切与粘贴', page: 'ClipboardEvents' },
      { title: '读取内容尺寸和行数', page: 'TextMetrics' },
      { title: '文本滚动与偏移', page: 'ScrollingContent' }
    ]
  },
  {
    title: '排版与样式',
    samples: [
      { title: '长单词的断行', page: 'WordWrapping' },
      { title: '段落折行策略', page: 'ParagraphBreaking' },
      { title: '行间距的度量单位', page: 'LineSpacingSample' },
      { title: '行高、字距和装饰线', page: 'TextDecorationSample' },
      { title: 'OpenType 数字字形', page: 'FontFeatures' },
      { title: '受限高度下的字号', page: 'AdaptiveFont' },
      { title: '非编辑态的文本省略', page: 'EllipsisSample' },
      { title: '占位文本与输入文本', page: 'PlaceholderStyle' },
      { title: '书写方向与段落对齐', page: 'DirectionalAlignment' }
    ]
  }
];

@Entry
@Component
struct TextAreaSamples {
  @Builder
  groupTitle(title: string) {
    Text(title)
      .fontSize(18)
      .fontWeight(FontWeight.Bold)
      .padding({ top: 12, bottom: 4 })
  }

  build() {
    Column({ space: 8 }) {
      Text('TextArea 示例')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
      List({ space: 6 }) {
        ForEach(groups, (group: SampleGroup) => {
          ListItemGroup({ header: this.groupTitle(group.title) }) {
            ForEach(group.samples, (sample: Sample) => {
              ListItem() {
                Button(sample.title, { type: ButtonType.Normal })
                  .width('100%')
                  .borderRadius(8)
                  .onClick(() => {
                    this.getUIContext().getRouter().pushUrl({ url: 'pages/06-TextAreaSample/' + sample.page });
                  })
              }
            }, (sample: Sample) => sample.page)
          }
        }, (group: SampleGroup) => group.title)
      }
      .width('100%')
      .layoutWeight(1)
    }
    .alignItems(HorizontalAlign.Start)
    .width('100%')
    .height('100%')
    .padding(16)
  }
}
