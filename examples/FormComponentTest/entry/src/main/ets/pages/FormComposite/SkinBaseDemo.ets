/*
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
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

// 美学换肤最基础用例：展示各表单/弹窗类组件的基础状态。
// 仅不设置颜色相关属性（backgroundColor / fontColor / color 等），
// 其余非颜色属性（type / buttonStyle / role / value / width 等）按文档示例正常设置，
// 以便系统自动调色逻辑生效，验证默认换肤效果。

import { AlertDialog, TipsDialog, SelectDialog, ConfirmDialog, PopoverDialog, PopoverOptions, PromptAction } from '@kit.ArkUI';
import router from '@ohos.router';

// 自定义弹窗内容（@CustomDialog 自定义）：标题 + 内容 + 双按钮
@CustomDialog
struct MyCustomDialog {
  controller: CustomDialogController;

  build() {
    Column({ space: 12 }) {
      Text('自定义弹窗标题')
        .fontSize(18)
        .fontWeight(FontWeight.Bold)
      Text('自定义弹窗内容：用于验证换肤效果。')
      Row({ space: 12 }) {
        Button('取消', { buttonStyle: ButtonStyleMode.NORMAL })
          .onClick(() => {
            this.controller.close();
          })
        Button('确定', { buttonStyle: ButtonStyleMode.EMPHASIZED })
          .onClick(() => {
            this.controller.close();
          })
      }
    }
    .padding(20)
  }
}

@Entry
@Component
struct SkinBaseDemo {
  // PromptAction：用于 showDialog / showActionMenu
  private promptAction: PromptAction = this.getUIContext().getPromptAction();

  // 组件式弹窗控制器（@CustomDialog 类型，均通过 CustomDialogController 控制显隐）
  private alertDialogController: CustomDialogController = new CustomDialogController({
    builder: AlertDialog({
      primaryTitle: '主标题',
      secondaryTitle: '副标题',
      content: 'AlertDialog 组件式内容',
      primaryButton: {
        value: '取消',
        action: () => {},
      },
      secondaryButton: {
        value: '删除',
        role: ButtonRole.ERROR,
        action: () => {},
      },
    }),
  });
  private tipsDialogController: CustomDialogController = new CustomDialogController({
    builder: TipsDialog({
      imageRes: $r('sys.media.ohos_ic_public_voice'),
      title: '提示标题',
      content: 'TipsDialog 提示内容',
      primaryButton: {
        value: '取消',
        action: () => {},
      },
      secondaryButton: {
        value: '确定',
        action: () => {},
      },
    }),
  });
  private selectDialogController: CustomDialogController = new CustomDialogController({
    builder: SelectDialog({
      title: 'SelectDialog 标题',
      content: '请选择一项',
      confirm: {
        value: '取消',
        action: () => {},
      },
      radioContent: [
        { title: '选项1', action: () => {} },
        { title: '选项2', action: () => {} },
        { title: '选项3', action: () => {} },
      ],
    }),
  });
  private confirmDialogController: CustomDialogController = new CustomDialogController({
    builder: ConfirmDialog({
      title: 'ConfirmDialog 标题',
      content: '确认内容',
      primaryButton: {
        value: '取消',
        action: () => {},
      },
      secondaryButton: {
        value: '确定',
        role: ButtonRole.ERROR,
        action: () => {},
      },
    }),
  });
  private customDialogController: CustomDialogController = new CustomDialogController({
    builder: MyCustomDialog(),
  });

  // PopoverDialog：visible 控制显隐
  @State isShowPopover: boolean = false;
  private popoverOptions: PopoverOptions = {
    builder: () => {
      this.popoverContentBuilder();
    },
  };

  // bindPopup：show 控制显隐
  @State showPopup: boolean = false;

  @Builder popoverContentBuilder() {
    Column({ space: 8 }) {
      Text('PopoverDialog 内容')
    }
    .padding(16)
  }

  @Builder popoverTargetBuilder() {
    Button('PopoverDialog 目标组件')
      .onClick(() => {
        this.isShowPopover = true;
      })
  }

  build() {
    Scroll() {
      Column({ space: 16 }) {
        Text('美学换肤基础用例')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin({ top: 16, bottom: 8 })

        // ===== 基础组件（非颜色属性正常设置，颜色属性一律不设） =====

        // Button：buttonStyle / role 由系统自动调背景色与文字颜色，换肤时随之变化
        Text('Button')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .alignSelf(ItemAlign.Start)
        Row({ space: 12 }) {
          Button('Emphasized', { buttonStyle: ButtonStyleMode.EMPHASIZED })
          Button('Normal', { buttonStyle: ButtonStyleMode.NORMAL })
          Button('Textual', { buttonStyle: ButtonStyleMode.TEXTUAL })
        }
        Row({ space: 12 }) {
          Button('Error', { buttonStyle: ButtonStyleMode.EMPHASIZED, role: ButtonRole.ERROR })
          Button('Error', { buttonStyle: ButtonStyleMode.NORMAL, role: ButtonRole.ERROR })
        }

        // Slider：OutSet（滑块在外）与 InSet（滑块在内）两种样式，各独占一行
        Text('Slider')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .alignSelf(ItemAlign.Start)
        Text('OutSet')
          .fontSize(12)
          .alignSelf(ItemAlign.Start)
        Row() {
          Slider({
            value: 50,
            min: 0,
            max: 100,
            style: SliderStyle.OutSet,
          })
        }
        .width('90%')
        Text('InSet')
          .fontSize(12)
          .alignSelf(ItemAlign.Start)
        Row() {
          Slider({
            value: 50,
            min: 0,
            max: 100,
            style: SliderStyle.InSet,
          })
        }
        .width('90%')

        // Checkbox
        Text('Checkbox')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .alignSelf(ItemAlign.Start)
        Row({ space: 12 }) {
          Checkbox({ name: 'cb1' }).select(true)
          Checkbox({ name: 'cb2' })
        }

        // Toggle：Switch / Checkbox / Button 三种类型
        Text('Toggle')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .alignSelf(ItemAlign.Start)
        Row({ space: 24 }) {
          Toggle({ type: ToggleType.Switch, isOn: true })
          Toggle({ type: ToggleType.Checkbox, isOn: true })
          Toggle({ type: ToggleType.Button, isOn: true }) {
            Text('Btn')
          }
        }

        // Select
        Text('Select')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .alignSelf(ItemAlign.Start)
        Select([
          { value: '选项1' },
          { value: '选项2' },
          { value: '选项3' },
        ]).selected(0)

        // Radio
        Text('Radio')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .alignSelf(ItemAlign.Start)
        Row({ space: 12 }) {
          Radio({ value: 'radio1', group: 'radioGroup' }).checked(true)
          Radio({ value: 'radio2', group: 'radioGroup' })
        }

        // ===== 弹窗 / 浮层（按钮触发） =====
        Text('弹窗 / 浮层')
          .fontSize(16)
          .fontWeight(FontWeight.Bold)
          .alignSelf(ItemAlign.Start)
          .margin({ top: 8 })

        // showAlertDialog（函数式，primaryButton + secondaryButton，value/action 必填）
        Button('showAlertDialog')
          .onClick(() => {
            this.getUIContext().showAlertDialog({
              title: '标题',
              message: 'showAlertDialog 内容',
              primaryButton: {
                value: '取消',
                action: () => {},
              },
              secondaryButton: {
                value: '确定',
                action: () => {},
              },
            });
          })

        // AlertDialog（组件式，@CustomDialog，需 controller）
        Button('AlertDialog')
          .onClick(() => {
            this.alertDialogController.open();
          })

        // showActionSheet（函数式，title / message / sheets 必填，confirm 为确认按钮）
        Button('showActionSheet')
          .onClick(() => {
            this.getUIContext().showActionSheet({
              title: '标题',
              message: '内容',
              confirm: {
                value: '确认',
                action: () => {},
              },
              sheets: [
                { title: '选项1', action: () => {} },
                { title: '选项2', action: () => {} },
              ],
            });
          })

        // showActionMenu（函数式，buttons 为菜单按钮，text/color 必填，color 用系统资源色跟随换肤）
        Button('showActionMenu')
          .onClick(() => {
            this.promptAction.showActionMenu({
              title: '标题',
              buttons: [
                { text: '取消', color: $r('sys.color.font_primary') },
                { text: '确定', color: $r('sys.color.font_primary') },
              ],
            });
          })

        // showDialog（函数式，不传 buttons 以避免设色）
        Button('showDialog')
          .onClick(() => {
            this.promptAction.showDialog({ title: '标题', message: 'showDialog 内容' });
          })

        // TipsDialog（组件式，imageRes 必填，用系统图标资源）
        Button('TipsDialog')
          .onClick(() => {
            this.tipsDialogController.open();
          })

        // SelectDialog（组件式，title + radioContent 必填）
        Button('SelectDialog')
          .onClick(() => {
            this.selectDialogController.open();
          })

        // ConfirmDialog（组件式，title 必填）
        Button('ConfirmDialog')
          .onClick(() => {
            this.confirmDialogController.open();
          })

        // CustomDialog（@CustomDialog 自定义内容）
        Button('CustomDialog')
          .onClick(() => {
            this.customDialogController.open();
          })

        // PopoverDialog（组件式，targetBuilder 渲染目标组件，点击触发气泡）
        PopoverDialog({
          visible: this.isShowPopover,
          popover: this.popoverOptions,
          targetBuilder: () => {
            this.popoverTargetBuilder();
          },
        })

        // bindPopup（通用属性方法，show 控制显隐）
        Button('bindPopup')
          .onClick(() => {
            this.showPopup = !this.showPopup;
          })
          .bindPopup(this.showPopup, { message: 'bindPopup 气泡内容' })

        // bindTips（通用属性方法，API 19+，悬浮自动显示）
        Button('bindTips')
          .bindTips('Tips')

        Button('返回')
          .onClick(() => {
            router.back();
          })
          .margin({ top: 16, bottom: 24 })
      }
      .width('100%')
      .padding({ left: 16, right: 16 })
      .alignItems(HorizontalAlign.Center)
    }
    .width('100%')
    .height('100%')
    .scrollBar(BarState.Auto)
  }
}
