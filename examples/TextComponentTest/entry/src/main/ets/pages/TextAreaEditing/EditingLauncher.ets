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

import { FocusTransfer } from './FocusTransfer';
import { SubmitQueue } from './SubmitQueue';
import { KeyboardParking } from './KeyboardParking';
import { TabWalk } from './TabWalk';
import { ListFocus } from './ListFocus';
import { KeyboardlessPad } from './KeyboardlessPad';
import { ReviewAndReturn } from './ReviewAndReturn';
import { StopAndSave } from './StopAndSave';
import { CaretParagraphs } from './CaretParagraphs';
import { FocusOnError } from './FocusOnError';
import { SplitAtCaret } from './SplitAtCaret';
import { ProtectedPrefix } from './ProtectedPrefix';
import { ConfirmBeforeLeave } from './ConfirmBeforeLeave';
import { SearchAndResume } from './SearchAndResume';
import { KeyPolicy } from './KeyPolicy';
import { ParallelDrafts } from './ParallelDrafts';
import { TemplateStops } from './TemplateStops';
import { UndoFieldEdits } from './UndoFieldEdits';
import { SelectedIndent } from './SelectedIndent';
import { ImeComposition } from './ImeComposition';
import { ChecklistAdvance } from './ChecklistAdvance';

interface Example {
  name: string;
  title: string;
  detail: string;
}

const examples: Example[] = [
  { name: 'FocusTransfer', title: '送单字段接力', detail: '在地址和备注之间转移焦点。提交地址可直接继续编辑备注。' },
  { name: 'SubmitQueue', title: '连续发送消息', detail: '启用连续输入后，发送会清空输入框并保留编辑态。空白消息会提示补充内容。' },
  { name: 'KeyboardParking', title: '焦点停靠与恢复', detail: '把焦点移到只读摘要，再回到草稿继续输入。观察焦点与编辑态的变化顺序。' },
  { name: 'TabWalk', title: '外接键盘遍历', detail: '使用 Tab 和 Shift+Tab 遍历标题、正文与预览，切换预览能否接收焦点。' },
  { name: 'ListFocus', title: '滚动列表收起键盘', detail: '编辑列表上方的备忘，再滚动条目。开关控制滚动开始时是否清除焦点。' },
  { name: 'KeyboardlessPad', title: '系统键盘与屏内符号', detail: '关闭请求系统键盘后，用屏内按钮在选区插入符号，再切回系统键盘。' },
  { name: 'ReviewAndReturn', title: '校对视图恢复编辑', detail: '编辑多行内容，选中一个范围，再打开校对视图。返回时恢复草稿和选区。' },
  { name: 'StopAndSave', title: '保存、取消与结束编辑', detail: '比较结束编辑、保存和取消的行为，在只读区核对已保存的版本。' },
  { name: 'CaretParagraphs', title: '定位段落继续输入', detail: '添加或删除段落，使用上一段和下一段按钮定位段首，观察光标随内容滚动。' },
  { name: 'FocusOnError', title: '校验后定位错误', detail: '提交路线计划后，把焦点和选区移到第一项校验错误，修正后可再次提交。' },
  { name: 'SplitAtCaret', title: '在光标处拆分字段', detail: '在正文中定位光标或选择分隔符，把前后两部分拆成不同的编辑框。' },
  { name: 'ProtectedPrefix', title: '保护工单前缀', detail: '尝试删除开头的固定编号，或在编号之后输入正文，观察编辑回调是否允许修改。' },
  { name: 'ConfirmBeforeLeave', title: '离开前处理草稿', detail: '在页内离开编辑区时，根据草稿是否修改决定直接退出或显示保存选项。' },
  { name: 'SearchAndResume', title: '查找后继续编辑', detail: '在搜索框里提交关键词，找到后把编辑焦点移回正文并选中匹配项。' },
  { name: 'KeyPolicy', title: '多行提交策略', detail: '比较换行、发送与完成三种回车键；分别观察提交值以及编辑态。' },
  { name: 'ParallelDrafts', title: '切换独立草稿', detail: '在两份草稿之间切换。为每份草稿保存最后的光标位置，再从该处继续编辑。' },
  { name: 'TemplateStops', title: '模板字段跳转', detail: '依次选中模板的占位字段并直接输入替换，从最后一项回到第一项。' },
  { name: 'UndoFieldEdits', title: '分次保存编辑快照', detail: '输入多行内容，在每次结束编辑时记录版本，选择旧版本后回到输入框。' },
  { name: 'SelectedIndent', title: '选中多行缩进', detail: '选中多行后增加或移除缩进。修改后恢复对应的行选区，便于连续调整。' },
  { name: 'ImeComposition', title: '输入法预上屏文本', detail: '用拼音或其他支持组词的输入法输入内容，观察预上屏文本和已提交值。' },
  { name: 'ChecklistAdvance', title: '逐项填写检查表', detail: '逐项输入交接信息。每次提交会跳到下一处空项，全部填完后显示清单。' }
];

@Component
struct EditingGallery {
  private stack: NavPathStack = new NavPathStack();
  onClose: () => void = () => {};

  @Builder
  destination(name: string) {
    NavDestination() {
      if (name === 'FocusTransfer') {
        FocusTransfer()
      } else if (name === 'SubmitQueue') {
        SubmitQueue()
      } else if (name === 'KeyboardParking') {
        KeyboardParking()
      } else if (name === 'TabWalk') {
        TabWalk()
      } else if (name === 'ListFocus') {
        ListFocus()
      } else if (name === 'KeyboardlessPad') {
        KeyboardlessPad()
      } else if (name === 'ReviewAndReturn') {
        ReviewAndReturn()
      } else if (name === 'StopAndSave') {
        StopAndSave()
      } else if (name === 'CaretParagraphs') {
        CaretParagraphs()
      } else if (name === 'FocusOnError') {
        FocusOnError()
      } else if (name === 'SplitAtCaret') {
        SplitAtCaret()
      } else if (name === 'ProtectedPrefix') {
        ProtectedPrefix()
      } else if (name === 'ConfirmBeforeLeave') {
        ConfirmBeforeLeave()
      } else if (name === 'SearchAndResume') {
        SearchAndResume()
      } else if (name === 'KeyPolicy') {
        KeyPolicy()
      } else if (name === 'ParallelDrafts') {
        ParallelDrafts()
      } else if (name === 'TemplateStops') {
        TemplateStops()
      } else if (name === 'UndoFieldEdits') {
        UndoFieldEdits()
      } else if (name === 'SelectedIndent') {
        SelectedIndent()
      } else if (name === 'ImeComposition') {
        ImeComposition()
      } else if (name === 'ChecklistAdvance') {
        ChecklistAdvance()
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
    .title('TextArea 键盘与焦点')
    .titleMode(NavigationTitleMode.Mini)
    .mode(NavigationMode.Stack)
    .navDestination(this.destination)
  }
}

@Component
export struct EditingLauncher {
  @State private opened: boolean = false;

  @Builder
  gallery() {
    EditingGallery({ onClose: () => { this.opened = false; } })
  }

  build() {
    Button('TextArea 键盘与焦点')
      .onClick(() => { this.opened = true; })
      .bindContentCover($$this.opened, this.gallery)
  }
}
