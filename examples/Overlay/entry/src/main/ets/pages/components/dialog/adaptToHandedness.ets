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
import { HandednessFollowMode, DialogBaseAlignment, DialogButtonOrientation, DialogResult } from '@ohos.arkui.dialog';
import dialog from '@ohos.arkui.dialog';
import { ComponentContent } from '@ohos.arkui.node';

class PromptDialogParams {
  modeName: string = ''
  onClose: () => void = () => {}

  constructor(modeName: string, onClose: () => void) {
    this.modeName = modeName
    this.onClose = onClose
  }
}

@Builder
function promptDialogBuilder(params: PromptDialogParams) {
  Column({ space: 16 }) {
    Text('openCustomDialog 适手')
      .fontSize(20)
      .fontWeight(FontWeight.Bold)

    Text(`当前模式: ${params.modeName}`)
      .fontSize(14)
      .fontColor('#666666')

    Text('此弹窗通过 promptAction.openCustomDialog 打开，观察偏移方向')
      .fontSize(12)
      .fontColor('#999999')
      .textAlign(TextAlign.Center)

    Button('关闭')
      .width('100%')
      .onClick(() => params.onClose())
  }
  .width('80%')
  .padding(24)
  .backgroundColor(Color.White)
  .borderRadius(16)
}

@Builder
export function AdaptToHandednessBuilder(name: string, param: Object) {
  AdaptToHandednessDemo()
}

@CustomDialog
struct HandednessCustomDialog {
  controller?: CustomDialogController
  modeName: string = ''

  build() {
    Column({ space: 16 }) {
      Text('CustomDialog 适手')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)

      Text(`当前模式: ${this.modeName}`)
        .fontSize(14)
        .fontColor('#666666')

      Text('观察此弹窗的偏移方向是否跟随触发按钮位置或握持手方向')
        .fontSize(12)
        .fontColor('#999999')
        .textAlign(TextAlign.Center)

      Button('关闭')
        .width('100%')
        .onClick(() => {
          if (this.controller != undefined) {
            this.controller.close()
          }
        })
    }
    .width('80%')
    .padding(24)
    .backgroundColor(Color.White)
    .borderRadius(16)
  }
}

@Entry
@Component
struct AdaptToHandednessDemo {
  pathStack: NavPathStack = new NavPathStack()
  @State logMessage: string = '点击下方按钮测试不同适手模式'
  @State logHistory: string[] = []
  @State datePickerResult: string = '未选择'
  @State timePickerResult: string = '未选择'
  @State textPickerResult: string = '未选择'
  @State calendarPickerResult: string = '未选择'
  @State batchCount: number = 0
  @State batchRunning: boolean = false
  private dialogController: CustomDialogController | null = null

  private openCustomDialog(mode: HandednessFollowMode, modeName: string) {
    this.dialogController = new CustomDialogController({
      builder: HandednessCustomDialog({
        modeName: modeName,
      }),
      alignment: DialogAlignment.Center,
      adaptToHandedness: mode,
    })
    this.dialogController.open()
    this.addLog(`CustomDialog 已打开, 模式: ${modeName}`)
  }

  private addLog(msg: string) {
    let time = new Date().toLocaleTimeString()
    let entry = `[${time}] ${msg}`
    this.logMessage = entry
    this.logHistory.unshift(entry)
    if (this.logHistory.length > 20) {
      this.logHistory.splice(20)
    }
  }

  private clearLog() {
    this.logHistory = []
    this.logMessage = '日志已清空'
  }

  private showAlert(mode: HandednessFollowMode, modeName: string) {
    AlertDialog.show({
      title: 'AlertDialog 适手测试',
      message: `当前模式: ${modeName}\n\nNONE: 不做适手适配，弹窗保持当前布局\nFOLLOW_ANCHOR: 弹窗跟随触发组件位置偏移\nFOLLOW_GRIP_HAND: 弹窗跟随握持手方向偏移`,
      alignment: DialogAlignment.Center,
      autoCancel: true,
      adaptToHandedness: mode,
      primaryButton: {
        value: '确定',
        action: () => {
          this.addLog(`AlertDialog ${modeName} 已关闭`)
        }
      },
      secondaryButton: {
        value: '取消',
        action: () => {
          this.addLog(`AlertDialog ${modeName} 用户取消`)
        }
      }
    })
    this.addLog(`AlertDialog 已打开, 模式: ${modeName}`)
  }

  private showActionSheet(mode: HandednessFollowMode, modeName: string) {
    ActionSheet.show({
      title: 'ActionSheet 适手测试',
      message: `当前模式: ${modeName}\n观察列表弹窗是否跟随触发位置或握持手方向偏移`,
      adaptToHandedness: mode,
      sheets: [
        {
          title: '选项一',
          action: () => {
            this.addLog(`ActionSheet ${modeName} 选择了选项一`)
          }
        },
        {
          title: '选项二',
          action: () => {
            this.addLog(`ActionSheet ${modeName} 选择了选项二`)
          }
        },
        {
          title: '选项三',
          action: () => {
            this.addLog(`ActionSheet ${modeName} 选择了选项三`)
          }
        }
      ]
    })
    this.addLog(`ActionSheet 已打开, 模式: ${modeName}`)
  }

  private showPromptDialog(mode: HandednessFollowMode, modeName: string) {
    this.getUIContext().getPromptAction().showDialog({
      title: 'showDialog 适手测试',
      message: `当前模式: ${modeName}\n\n此弹窗通过 promptAction.showDialog 打开`,
      buttons: [
        { text: '确定', color: '#000000' },
        { text: '取消', color: '#000000' }
      ],
      adaptToHandedness: mode,
    }).then((data) => {
      this.addLog(`showDialog ${modeName} 选择了按钮 ${data.index}`)
    }).catch((err: Error) => {
      this.addLog(`showDialog 错误: ${err}`)
    })
    this.addLog(`showDialog 已打开, 模式: ${modeName}`)
  }

  private showPromptActionMenu(mode: HandednessFollowMode, modeName: string) {
    this.getUIContext().getPromptAction().showActionMenu({
      title: 'showActionMenu 适手测试',
      buttons: [
        { text: '选项一', color: '#000000' },
        { text: '选项二', color: '#000000' },
        { text: '选项三', color: '#000000' }
      ],
      adaptToHandedness: mode,
    }).then((data) => {
      this.addLog(`showActionMenu ${modeName} 选择了按钮 ${data.index}`)
    }).catch((err: Error) => {
      this.addLog(`showActionMenu 错误: ${err}`)
    })
    this.addLog(`showActionMenu 已打开, 模式: ${modeName}`)
  }

  private promptContentNode: ComponentContent<PromptDialogParams> | null = null

  private openPromptCustomDialog(mode: HandednessFollowMode, modeName: string) {
    let uiContext = this.getUIContext()
    let promptAction = uiContext.getPromptAction()
    this.promptContentNode = new ComponentContent<PromptDialogParams>(
      uiContext,
      wrapBuilder(promptDialogBuilder),
      new PromptDialogParams(modeName, () => {
        if (this.promptContentNode != null) {
          promptAction.closeCustomDialog(this.promptContentNode)
        }
        this.addLog(`openCustomDialog ${modeName} 已关闭`)
      })
    )
    promptAction.openCustomDialog(this.promptContentNode, {
      alignment: DialogAlignment.Center,
      adaptToHandedness: mode,
    }).then(() => {
      this.addLog(`openCustomDialog 已打开, 模式: ${modeName}`)
    }).catch((err: Error) => {
      this.addLog(`openCustomDialog 错误: ${err}`)
    })
  }

  private presenterContentNode: ComponentContent<PromptDialogParams> | null = null
  private presenterDialogId: number = -1

  private presentFixedDialog(mode: HandednessFollowMode, modeName: string) {
    let presenter = this.getUIContext().getDialogPresenter()
    presenter.present({
      title: 'DialogPresenter 固定样式',
      message: { content: `当前模式: ${modeName}\n\n此弹窗通过 DialogPresenter.present() 打开，使用 DialogStyleOptions 配置。` },
      buttons: [
        {
          value: '确定',
          action: () => {
            this.addLog(`DialogPresenter present ${modeName} 点击了确定`)
          }
        },
        {
          value: '取消',
          action: () => {
            this.addLog(`DialogPresenter present ${modeName} 点击了取消`)
          }
        }
      ],
      buttonDirection: DialogButtonOrientation.HORIZONTAL,
      alignment: DialogBaseAlignment.CENTER,
      adaptToHandedness: mode,
    } as dialog.DialogStyleOptions).then((result: DialogResult) => {
      this.presenterDialogId = result.dialogId
      this.addLog(`DialogPresenter present 已打开, 模式: ${modeName}, ID: ${result.dialogId}`)
    }).catch((err: Error) => {
      this.addLog(`DialogPresenter present 错误: ${err}`)
    })
  }

  private presentSheetDialog(mode: HandednessFollowMode, modeName: string) {
    let presenter = this.getUIContext().getDialogPresenter()
    presenter.present({
      title: 'DialogSheet 适手测试',
      message: { content: `当前模式: ${modeName}\n通过 DialogPresenter.present() 展示 sheets 列表` },
      sheets: [
        { title: '选项一', action: () => { this.addLog(`DialogPresenter sheet ${modeName} 选择了选项一`) } },
        { title: '选项二', action: () => { this.addLog(`DialogPresenter sheet ${modeName} 选择了选项二`) } },
        { title: '选项三', action: () => { this.addLog(`DialogPresenter sheet ${modeName} 选择了选项三`) } },
      ],
      alignment: DialogBaseAlignment.BOTTOM,
      adaptToHandedness: mode,
    } as dialog.DialogStyleOptions).then((result: DialogResult) => {
      this.presenterDialogId = result.dialogId
      this.addLog(`DialogPresenter sheet 已打开, 模式: ${modeName}, ID: ${result.dialogId}`)
    }).catch((err: Error) => {
      this.addLog(`DialogPresenter sheet 错误: ${err}`)
    })
  }

  private presentCustomDialog(mode: HandednessFollowMode, modeName: string) {
    let uiContext = this.getUIContext()
    let presenter = uiContext.getDialogPresenter()
    this.presenterContentNode = new ComponentContent<PromptDialogParams>(
      uiContext,
      wrapBuilder(promptDialogBuilder),
      new PromptDialogParams(modeName, () => {
        if (this.presenterContentNode != null) {
          presenter.dismiss(this.presenterContentNode)
        }
        this.addLog(`DialogPresenter custom ${modeName} 已关闭`)
      })
    )
    presenter.present(this.presenterContentNode, {
      alignment: DialogBaseAlignment.CENTER,
      adaptToHandedness: mode,
    } as dialog.DialogCustomOptions).then((result: DialogResult) => {
      this.presenterDialogId = result.dialogId
      this.addLog(`DialogPresenter custom 已打开, 模式: ${modeName}, ID: ${result.dialogId}`)
    }).catch((err: Error) => {
      this.addLog(`DialogPresenter custom 错误: ${err}`)
    })
  }

  private updatePresenterDialog() {
    if (this.presenterContentNode == null) {
      this.addLog('请先打开 DialogPresenter 自定义弹窗')
      return
    }
    let presenter = this.getUIContext().getDialogPresenter()
    presenter.update(this.presenterContentNode, {
      alignment: DialogBaseAlignment.BOTTOM,
    } as dialog.DialogBaseOptions).then(() => {
      this.addLog('DialogPresenter update 已将弹窗移至底部')
    }).catch((err: Error) => {
      this.addLog(`DialogPresenter update 错误: ${err}`)
    })
  }

  private dismissPresenterDialog() {
    let presenter = this.getUIContext().getDialogPresenter()
    if (this.presenterDialogId >= 0) {
      presenter.dismiss(this.presenterDialogId).then(() => {
        this.addLog(`DialogPresenter dismiss 已关闭, ID: ${this.presenterDialogId}`)
        this.presenterDialogId = -1
      }).catch((err: Error) => {
        this.addLog(`DialogPresenter dismiss 错误: ${err}`)
      })
    } else {
      this.addLog('没有可关闭的 DialogPresenter 弹窗')
    }
  }

  private showDatePicker(mode: HandednessFollowMode, modeName: string) {
    DatePickerDialog.show({
      start: new Date('2020-01-01'),
      end: new Date('2030-12-31'),
      selected: new Date(),
      adaptToHandedness: mode,
      onDateAccept: (value: Date) => {
        this.datePickerResult = value.toLocaleDateString()
        this.addLog(`DatePickerDialog ${modeName} 选择了 ${value.toLocaleDateString()}`)
      },
      onCancel: () => {
        this.addLog(`DatePickerDialog ${modeName} 用户取消`)
      }
    })
    this.addLog(`DatePickerDialog 已打开, 模式: ${modeName}`)
  }

  private showTimePicker(mode: HandednessFollowMode, modeName: string) {
    TimePickerDialog.show({
      selected: new Date(),
      useMilitaryTime: true,
      adaptToHandedness: mode,
      onAccept: (value: TimePickerResult) => {
        let h = value.hour.toString().padStart(2, '0')
        let m = value.minute.toString().padStart(2, '0')
        this.timePickerResult = `${h}:${m}`
        this.addLog(`TimePickerDialog ${modeName} 选择了 ${h}:${m}`)
      },
      onCancel: () => {
        this.addLog(`TimePickerDialog ${modeName} 用户取消`)
      }
    })
    this.addLog(`TimePickerDialog 已打开, 模式: ${modeName}`)
  }

  private showTextPicker(mode: HandednessFollowMode, modeName: string) {
    TextPickerDialog.show({
      range: ['选项一', '选项二', '选项三', '选项四', '选项五'],
      selected: 0,
      onAccept: (value: TextPickerResult) => {
        this.textPickerResult = value.value as string
        this.addLog(`TextPickerDialog ${modeName} 选择了 ${value.value}`)
      },
      onCancel: () => {
        this.addLog(`TextPickerDialog ${modeName} 用户取消`)
      }
    })
    this.addLog(`TextPickerDialog 已打开 (注意: TextPickerDialog.show 不支持 adaptToHandedness), 模式: ${modeName}`)
  }

  private showCalendarPicker(mode: HandednessFollowMode, modeName: string) {
    CalendarPickerDialog.show({
      selected: new Date(),
      adaptToHandedness: mode,
      onAccept: (value: Date) => {
        this.calendarPickerResult = value.toLocaleDateString()
        this.addLog(`CalendarPickerDialog ${modeName} 选择了 ${value.toLocaleDateString()}`)
      },
      onCancel: () => {
        this.addLog(`CalendarPickerDialog ${modeName} 用户取消`)
      }
    })
    this.addLog(`CalendarPickerDialog 已打开, 模式: ${modeName}`)
  }

  private showAlertWithAlignment(mode: HandednessFollowMode, modeName: string, alignment: DialogAlignment,
    alignName: string) {
    AlertDialog.show({
      title: `AlertDialog ${modeName} + ${alignName}`,
      message: `适手模式: ${modeName}\n对齐方式: ${alignName}\n\n观察不同对齐位置下弹窗的适手偏移方向`,
      alignment: alignment,
      autoCancel: true,
      adaptToHandedness: mode,
      primaryButton: {
        value: '确定',
        action: () => {
          this.addLog(`AlertDialog ${modeName}+${alignName} 已关闭`)
        }
      },
      secondaryButton: {
        value: '取消',
        action: () => {
          this.addLog(`AlertDialog ${modeName}+${alignName} 用户取消`)
        }
      }
    })
    this.addLog(`AlertDialog 已打开, ${modeName}+${alignName}`)
  }

  private showActionSheetWithPosition(mode: HandednessFollowMode, modeName: string,
    alignment: DialogAlignment, alignName: string) {
    ActionSheet.show({
      title: `ActionSheet ${modeName} + ${alignName}`,
      message: `适手模式: ${modeName}\n位置: ${alignName}`,
      alignment: alignment,
      adaptToHandedness: mode,
      sheets: [
        { title: '选项一', action: () => this.addLog(`ActionSheet ${modeName}+${alignName} 选了选项一`) },
        { title: '选项二', action: () => this.addLog(`ActionSheet ${modeName}+${alignName} 选了选项二`) },
        { title: '选项三', action: () => this.addLog(`ActionSheet ${modeName}+${alignName} 选了选项三`) },
      ]
    })
    this.addLog(`ActionSheet 已打开, ${modeName}+${alignName}`)
  }

  private runComparisonTest() {
    let modes: HandednessFollowMode[] = [
      HandednessFollowMode.NONE,
      HandednessFollowMode.FOLLOW_ANCHOR,
      HandednessFollowMode.FOLLOW_GRIP_HAND
    ]
    let names: string[] = ['NONE', 'FOLLOW_ANCHOR', 'FOLLOW_GRIP_HAND']
    modes.forEach((m, i) => {
      setTimeout(() => {
        AlertDialog.show({
          title: `对比测试 ${i + 1}/3`,
          message: `适手模式: ${names[i]}\n\n依次弹出三个弹窗，对比观察偏移差异`,
          alignment: DialogAlignment.Center,
          autoCancel: true,
          adaptToHandedness: m,
          primaryButton: {
            value: '下一个',
            action: () => {
              this.addLog(`对比测试 ${names[i]} 已关闭`)
            }
          }
        })
        this.addLog(`对比测试: 打开 ${names[i]} (${i + 1}/3)`)
      }, i * 500)
    })
  }

  private runBatchTest() {
    if (this.batchRunning) {
      this.addLog('批量测试正在进行中')
      return
    }
    this.batchRunning = true
    this.batchCount = 0
    let modes: HandednessFollowMode[] = [
      HandednessFollowMode.NONE,
      HandednessFollowMode.FOLLOW_ANCHOR,
      HandednessFollowMode.FOLLOW_GRIP_HAND
    ]
    let names: string[] = ['NONE', 'FOLLOW_ANCHOR', 'FOLLOW_GRIP_HAND']
    for (let i = 0; i < 9; i++) {
      let modeIndex = i % 3
      setTimeout(() => {
        AlertDialog.show({
          title: `批量 #${i + 1}`,
          message: `模式: ${names[modeIndex]}`,
          alignment: DialogAlignment.Center,
          autoCancel: true,
          adaptToHandedness: modes[modeIndex],
          primaryButton: {
            value: '关闭',
            action: () => {}
          }
        })
        this.batchCount++
        this.addLog(`批量测试 #${i + 1} 模式=${names[modeIndex]}`)
        if (i === 8) {
          this.batchRunning = false
          this.addLog(`批量测试完成, 共 ${this.batchCount} 个`)
        }
      }, i * 400)
    }
  }

  private showAlertWithOffset(mode: HandednessFollowMode, modeName: string) {
    AlertDialog.show({
      title: `偏移+适手 ${modeName}`,
      message: `alignment=Center, offset={dx:80, dy:-60}\nadaptToHandedness=${modeName}\n\n观察偏移与适手叠加效果`,
      alignment: DialogAlignment.Center,
      offset: { dx: 80, dy: -60 },
      autoCancel: true,
      adaptToHandedness: mode,
      primaryButton: {
        value: '确定',
        action: () => {
          this.addLog(`偏移+适手 ${modeName} 已关闭`)
        }
      }
    })
    this.addLog(`偏移+适手 AlertDialog 已打开, 模式: ${modeName}`)
  }

  private showAlertWithSubWindow(mode: HandednessFollowMode, modeName: string) {
    AlertDialog.show({
      title: `子窗口+适手 ${modeName}`,
      message: `showInSubWindow=true\nadaptToHandedness=${modeName}\n\n弹窗在子窗口中显示，观察适手偏移`,
      alignment: DialogAlignment.Center,
      showInSubWindow: true,
      autoCancel: true,
      adaptToHandedness: mode,
      primaryButton: {
        value: '确定',
        action: () => {
          this.addLog(`子窗口+适手 ${modeName} 已关闭`)
        }
      }
    })
    this.addLog(`子窗口+适手 AlertDialog 已打开, 模式: ${modeName}`)
  }

  private showAlertWithHoverMode(mode: HandednessFollowMode, modeName: string) {
    AlertDialog.show({
      title: `悬浮+适手 ${modeName}`,
      message: `enableHoverMode=true\nadaptToHandedness=${modeName}\n\n悬浮模式下观察适手偏移`,
      alignment: DialogAlignment.Center,
      enableHoverMode: true,
      autoCancel: true,
      adaptToHandedness: mode,
      primaryButton: {
        value: '确定',
        action: () => {
          this.addLog(`悬浮+适手 ${modeName} 已关闭`)
        }
      }
    })
    this.addLog(`悬浮+适手 AlertDialog 已打开, 模式: ${modeName}`)
  }

  private openCustomDialogWithAlignment(mode: HandednessFollowMode, modeName: string,
    alignment: DialogAlignment, alignName: string) {
    this.dialogController = new CustomDialogController({
      builder: HandednessCustomDialog({
        modeName: `${modeName}+${alignName}`,
      }),
      alignment: alignment,
      adaptToHandedness: mode,
    })
    this.dialogController.open()
    this.addLog(`CustomDialog 已打开, ${modeName}+${alignName}`)
  }

  private showAlertWithBorder(mode: HandednessFollowMode, modeName: string) {
    AlertDialog.show({
      title: `边框+适手 ${modeName}`,
      message: `borderWidth=3, borderColor=Blue, borderStyle=Dashed, cornerRadius=12\nadaptToHandedness=${modeName}`,
      alignment: DialogAlignment.Center,
      autoCancel: true,
      borderWidth: 3,
      borderColor: Color.Blue,
      borderStyle: BorderStyle.Dashed,
      cornerRadius: 12,
      backgroundColor: Color.White,
      backgroundBlurStyle: BlurStyle.NONE,
      adaptToHandedness: mode,
      primaryButton: {
        value: '确定',
        action: () => {
          this.addLog(`边框+适手 ${modeName} 已关闭`)
        }
      }
    })
    this.addLog(`边框+适手 AlertDialog 已打开, 模式: ${modeName}`)
  }

  private showAlertWithShadow(mode: HandednessFollowMode, modeName: string) {
    AlertDialog.show({
      title: `阴影+适手 ${modeName}`,
      message: `shadow=OUTER_DEFAULT_MD\nbackgroundColor=White, blurStyle=NONE\nadaptToHandedness=${modeName}`,
      alignment: DialogAlignment.Center,
      autoCancel: true,
      shadow: ShadowStyle.OUTER_DEFAULT_MD,
      backgroundColor: Color.White,
      backgroundBlurStyle: BlurStyle.NONE,
      adaptToHandedness: mode,
      primaryButton: {
        value: '确定',
        action: () => {
          this.addLog(`阴影+适手 ${modeName} 已关闭`)
        }
      }
    })
    this.addLog(`阴影+适手 AlertDialog 已打开, 模式: ${modeName}`)
  }

  private showAlertWithMaskColor(mode: HandednessFollowMode, modeName: string) {
    let presenter = this.getUIContext().getDialogPresenter()
    presenter.present({
      title: `遮罩色+适手 ${modeName}`,
      message: { content: `maskColor=半透明绿色\nadaptToHandedness=${modeName}\n\n通过 DialogPresenter.present 展示` },
      maskColor: 0x4D00C853,
      alignment: DialogBaseAlignment.CENTER,
      adaptToHandedness: mode,
      buttons: [
        { value: '确定', action: () => this.addLog(`遮罩色+适手 ${modeName} 已关闭`) }
      ],
    } as dialog.DialogStyleOptions).then((result: DialogResult) => {
      this.addLog(`遮罩色+适手 DialogPresenter 已打开, 模式: ${modeName}`)
    }).catch((err: Error) => {
      this.addLog(`遮罩色+适手 错误: ${err}`)
    })
  }

  private showAlertWithBackground(mode: HandednessFollowMode, modeName: string) {
    AlertDialog.show({
      title: `背景色+适手 ${modeName}`,
      message: `backgroundColor=#FFFDE7, backgroundBlurStyle=NONE\nadaptToHandedness=${modeName}`,
      alignment: DialogAlignment.Center,
      autoCancel: true,
      backgroundColor: 0xFFFDE7,
      backgroundBlurStyle: BlurStyle.NONE,
      adaptToHandedness: mode,
      primaryButton: {
        value: '确定',
        action: () => {
          this.addLog(`背景色+适手 ${modeName} 已关闭`)
        }
      }
    })
    this.addLog(`背景色+适手 AlertDialog 已打开, 模式: ${modeName}`)
  }

  private showAlertWithBlurStyle(mode: HandednessFollowMode, modeName: string) {
    AlertDialog.show({
      title: `模糊+适手 ${modeName}`,
      message: `backgroundBlurStyle=COMPONENT_THICK\nadaptToHandedness=${modeName}`,
      alignment: DialogAlignment.Center,
      autoCancel: true,
      backgroundBlurStyle: BlurStyle.COMPONENT_THICK,
      adaptToHandedness: mode,
      primaryButton: {
        value: '确定',
        action: () => {
          this.addLog(`模糊+适手 ${modeName} 已关闭`)
        }
      }
    })
    this.addLog(`模糊+适手 AlertDialog 已打开, 模式: ${modeName}`)
  }

  private showAlertWithWidth(mode: HandednessFollowMode, modeName: string) {
    AlertDialog.show({
      title: `宽度+适手 ${modeName}`,
      message: `width=200 (窄弹窗)\nadaptToHandedness=${modeName}\n\n观察窄弹窗下适手偏移效果`,
      alignment: DialogAlignment.Center,
      autoCancel: true,
      width: 200,
      adaptToHandedness: mode,
      primaryButton: {
        value: '确定',
        action: () => {
          this.addLog(`宽度+适手 ${modeName} 已关闭`)
        }
      }
    })
    this.addLog(`宽度+适手 AlertDialog 已打开, 模式: ${modeName}`)
  }

  private showAlertWithThreeButtons(mode: HandednessFollowMode, modeName: string) {
    let presenter = this.getUIContext().getDialogPresenter()
    presenter.present({
      title: `三按钮+适手 ${modeName}`,
      message: { content: `buttons 数组包含三个按钮\nbuttonDirection=VERTICAL\nadaptToHandedness=${modeName}` },
      buttonDirection: DialogButtonOrientation.VERTICAL,
      alignment: DialogBaseAlignment.CENTER,
      adaptToHandedness: mode,
      buttons: [
        { value: '按钮一', action: () => this.addLog(`三按钮+适手 ${modeName} 点击了按钮一`) },
        { value: '按钮二', action: () => this.addLog(`三按钮+适手 ${modeName} 点击了按钮二`) },
        { value: '按钮三', action: () => this.addLog(`三按钮+适手 ${modeName} 点击了按钮三`) },
      ],
    } as dialog.DialogStyleOptions).then((result: DialogResult) => {
      this.addLog(`三按钮+适手 DialogPresenter 已打开, 模式: ${modeName}`)
    }).catch((err: Error) => {
      this.addLog(`三按钮+适手 错误: ${err}`)
    })
  }

  private showAlertWithAutoCancelFalse(mode: HandednessFollowMode, modeName: string) {
    AlertDialog.show({
      title: `禁止关闭+适手 ${modeName}`,
      message: `autoCancel=false\n触摸遮罩不关闭，需点击按钮关闭\nadaptToHandedness=${modeName}`,
      alignment: DialogAlignment.Center,
      autoCancel: false,
      adaptToHandedness: mode,
      primaryButton: {
        value: '关闭',
        action: () => {
          this.addLog(`禁止关闭+适手 ${modeName} 已关闭`)
        }
      }
    })
    this.addLog(`禁止关闭+适手 AlertDialog 已打开, 模式: ${modeName}`)
  }

  private showActionSheetWithAutoCancelFalse(mode: HandednessFollowMode, modeName: string) {
    ActionSheet.show({
      title: `禁止关闭+适手 ${modeName}`,
      message: `autoCancel=false\nadaptToHandedness=${modeName}`,
      autoCancel: false,
      adaptToHandedness: mode,
      sheets: [
        { title: '选项一', action: () => this.addLog(`ActionSheet 禁止关闭 ${modeName} 选了选项一`) },
        { title: '选项二', action: () => this.addLog(`ActionSheet 禁止关闭 ${modeName} 选了选项二`) },
      ]
    })
    this.addLog(`禁止关闭+适手 ActionSheet 已打开, 模式: ${modeName}`)
  }

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 16 }) {
          Text('adaptToHandedness 适手适配')
            .fontSize(22)
            .fontWeight(FontWeight.Bold)
            .width('100%')
            .margin({ top: 20 })

          Text('adaptToHandedness 属性控制弹窗是否跟随触发组件位置或握持手方向进行偏移适配，适用于 AlertDialog、CustomDialog、ActionSheet、promptAction（showDialog、showActionMenu、openCustomDialog）、DialogPresenter（present、present custom）等弹窗。')
            .fontSize(13)
            .fontColor('#666666')
            .width('100%')
            .lineHeight(20)

          Divider()

          Text('AlertDialog 适手模式')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showAlert(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showAlert(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showAlert(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('CustomDialog 适手模式')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => {
                this.openCustomDialog(HandednessFollowMode.NONE, 'NONE')
              })
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => {
                this.openCustomDialog(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR')
              })
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => {
                this.openCustomDialog(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND')
              })
          }
          .width('100%')

          Divider()

          Text('ActionSheet 适手模式')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showActionSheet(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showActionSheet(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showActionSheet(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('promptAction.showDialog 适手模式')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showPromptDialog(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showPromptDialog(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showPromptDialog(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('promptAction.showActionMenu 适手模式')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showPromptActionMenu(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showPromptActionMenu(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showPromptActionMenu(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('promptAction.openCustomDialog 适手模式')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.openPromptCustomDialog(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.openPromptCustomDialog(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.openPromptCustomDialog(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('DialogPresenter.present 固定样式弹窗')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.presentFixedDialog(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.presentFixedDialog(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.presentFixedDialog(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('DialogPresenter.present sheets 列表弹窗')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.presentSheetDialog(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.presentSheetDialog(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.presentSheetDialog(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('DialogPresenter.present 自定义弹窗 + update/dismiss')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.presentCustomDialog(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.presentCustomDialog(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.presentCustomDialog(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Row({ space: 8 }) {
            Button('update 移至底部')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.updatePresenterDialog())
            Button('dismiss 关闭')
              .layoutWeight(1)
              .fontSize(13)
              .backgroundColor('#F44336')
              .onClick(() => this.dismissPresenterDialog())
          }
          .width('100%')

          Divider()

          Text('DatePickerDialog 适手模式')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text(`选择结果: ${this.datePickerResult}`)
            .fontSize(12)
            .fontColor('#666666')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showDatePicker(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showDatePicker(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showDatePicker(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('TimePickerDialog 适手模式')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text(`选择结果: ${this.timePickerResult}`)
            .fontSize(12)
            .fontColor('#666666')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showTimePicker(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showTimePicker(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showTimePicker(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('TextPickerDialog (不支持 adaptToHandedness, 仅对照)')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text(`选择结果: ${this.textPickerResult}`)
            .fontSize(12)
            .fontColor('#666666')
            .width('100%')

          Row({ space: 8 }) {
            Button('打开')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showTextPicker(HandednessFollowMode.NONE, 'NONE'))
          }
          .width('100%')

          Divider()

          Text('CalendarDialog 适手模式')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text(`选择结果: ${this.calendarPickerResult}`)
            .fontSize(12)
            .fontColor('#666666')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showCalendarPicker(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showCalendarPicker(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(13)
              .onClick(() => this.showCalendarPicker(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('AlertDialog 适手 + 对齐组合')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text('Top 对齐')
            .fontSize(13)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE+Top')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAlignment(HandednessFollowMode.NONE, 'NONE', DialogAlignment.Top, 'Top'))
            Button('ANCHOR+Top')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAlignment(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR', DialogAlignment.Top, 'Top'))
            Button('GRIP+Top')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAlignment(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND', DialogAlignment.Top, 'Top'))
          }
          .width('100%')

          Text('Center 对齐')
            .fontSize(13)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE+Center')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAlignment(HandednessFollowMode.NONE, 'NONE', DialogAlignment.Center, 'Center'))
            Button('ANCHOR+Center')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAlignment(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR', DialogAlignment.Center, 'Center'))
            Button('GRIP+Center')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAlignment(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND', DialogAlignment.Center, 'Center'))
          }
          .width('100%')

          Text('Bottom 对齐')
            .fontSize(13)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE+Bottom')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAlignment(HandednessFollowMode.NONE, 'NONE', DialogAlignment.Bottom, 'Bottom'))
            Button('ANCHOR+Bottom')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAlignment(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR', DialogAlignment.Bottom, 'Bottom'))
            Button('GRIP+Bottom')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAlignment(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND', DialogAlignment.Bottom, 'Bottom'))
          }
          .width('100%')

          Divider()

          Text('CustomDialog 适手 + 对齐组合')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE+Top')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.openCustomDialogWithAlignment(HandednessFollowMode.NONE, 'NONE', DialogAlignment.Top, 'Top'))
            Button('ANCHOR+Top')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.openCustomDialogWithAlignment(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR', DialogAlignment.Top, 'Top'))
            Button('GRIP+Top')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.openCustomDialogWithAlignment(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND', DialogAlignment.Top, 'Top'))
          }
          .width('100%')

          Row({ space: 8 }) {
            Button('NONE+Bottom')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.openCustomDialogWithAlignment(HandednessFollowMode.NONE, 'NONE', DialogAlignment.Bottom, 'Bottom'))
            Button('ANCHOR+Bottom')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.openCustomDialogWithAlignment(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR', DialogAlignment.Bottom, 'Bottom'))
            Button('GRIP+Bottom')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.openCustomDialogWithAlignment(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND', DialogAlignment.Bottom, 'Bottom'))
          }
          .width('100%')

          Divider()

          Text('ActionSheet 适手 + 对齐组合')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE+Top')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showActionSheetWithPosition(HandednessFollowMode.NONE, 'NONE', DialogAlignment.Top, 'Top'))
            Button('ANCHOR+Top')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showActionSheetWithPosition(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR', DialogAlignment.Top, 'Top'))
            Button('GRIP+Top')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showActionSheetWithPosition(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND', DialogAlignment.Top, 'Top'))
          }
          .width('100%')

          Row({ space: 8 }) {
            Button('NONE+Bottom')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showActionSheetWithPosition(HandednessFollowMode.NONE, 'NONE', DialogAlignment.Bottom, 'Bottom'))
            Button('ANCHOR+Bottom')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showActionSheetWithPosition(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR', DialogAlignment.Bottom, 'Bottom'))
            Button('GRIP+Bottom')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showActionSheetWithPosition(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND', DialogAlignment.Bottom, 'Bottom'))
          }
          .width('100%')

          Divider()

          Text('适手 + offset 偏移叠加')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE+offset')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithOffset(HandednessFollowMode.NONE, 'NONE'))
            Button('ANCHOR+offset')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithOffset(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('GRIP+offset')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithOffset(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('适手 + showInSubWindow 子窗口')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE+子窗口')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithSubWindow(HandednessFollowMode.NONE, 'NONE'))
            Button('ANCHOR+子窗口')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithSubWindow(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('GRIP+子窗口')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithSubWindow(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('适手 + enableHoverMode 悬浮模式')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE+悬浮')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithHoverMode(HandednessFollowMode.NONE, 'NONE'))
            Button('ANCHOR+悬浮')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithHoverMode(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('GRIP+悬浮')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithHoverMode(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('AlertDialog 视觉样式 + 适手')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text('边框 borderWidth/borderColor/borderStyle + cornerRadius')
            .fontSize(12)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithBorder(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithBorder(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithBorder(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Text('阴影 shadow')
            .fontSize(12)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithShadow(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithShadow(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithShadow(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Text('遮罩颜色 maskColor')
            .fontSize(12)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithMaskColor(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithMaskColor(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithMaskColor(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Text('背景色 backgroundColor')
            .fontSize(12)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithBackground(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithBackground(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithBackground(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Text('背景模糊 backgroundBlurStyle')
            .fontSize(12)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithBlurStyle(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithBlurStyle(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithBlurStyle(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Text('固定宽度 width')
            .fontSize(12)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithWidth(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithWidth(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithWidth(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('AlertDialog 按钮配置 + 适手')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text('三按钮 primaryButton + secondaryButton + tertiaryButton')
            .fontSize(12)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithThreeButtons(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithThreeButtons(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithThreeButtons(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('autoCancel=false + 适手')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Text('AlertDialog: 触摸遮罩不关闭')
            .fontSize(12)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAutoCancelFalse(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAutoCancelFalse(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showAlertWithAutoCancelFalse(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Text('ActionSheet: 触摸遮罩不关闭')
            .fontSize(12)
            .fontColor('#888888')
            .width('100%')

          Row({ space: 8 }) {
            Button('NONE')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showActionSheetWithAutoCancelFalse(HandednessFollowMode.NONE, 'NONE'))
            Button('FOLLOW_ANCHOR')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showActionSheetWithAutoCancelFalse(HandednessFollowMode.FOLLOW_ANCHOR, 'FOLLOW_ANCHOR'))
            Button('FOLLOW_GRIP_HAND')
              .layoutWeight(1)
              .fontSize(12)
              .onClick(() => this.showActionSheetWithAutoCancelFalse(HandednessFollowMode.FOLLOW_GRIP_HAND, 'FOLLOW_GRIP_HAND'))
          }
          .width('100%')

          Divider()

          Text('对比测试 & 批量测试')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Button('对比测试: 依次弹出 NONE/ANCHOR/GRIP')
            .width('100%')
            .onClick(() => this.runComparisonTest())

          Text(`批量进度: ${this.batchCount}/9 ${this.batchRunning ? '(进行中)' : '(已完成)'}`)
            .fontSize(12)
            .fontColor('#666666')
            .width('100%')

          Button('批量测试: 9个弹窗轮流切换模式')
            .width('100%')
            .backgroundColor('#FF9800')
            .onClick(() => this.runBatchTest())

          Divider()

          Text('支持 adaptToHandedness 的弹窗类型一览')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Column({ space: 6 }) {
            Row({ space: 8 }) {
              Text('AlertDialog')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('AlertDialog.show() — 警告弹窗，支持三按钮')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('CustomDialog')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('CustomDialogController — 自定义弹窗')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('ActionSheet')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('ActionSheet.show() — 列表选择弹窗')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('showDialog')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('promptAction.showDialog() — 简单按钮弹窗')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('showActionMenu')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('promptAction.showActionMenu() — 菜单选择弹窗')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('openCustomDialog')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('promptAction.openCustomDialog() — ComponentContent 自定义弹窗')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('DialogPresenter')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('getDialogPresenter().present() — 统一弹窗 API')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('DatePickerDialog')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('DatePickerDialog.show() — 日期选择弹窗')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('TimePickerDialog')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('TimePickerDialog.show() — 时间选择弹窗')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('TextPickerDialog')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('TextPickerDialog.show() — 文本选择弹窗')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('CalendarPickerDialog')
                .fontSize(12)
                .fontWeight(FontWeight.Bold)
                .width(140)
              Text('CalendarPickerDialog.show() — 日历选择弹窗')
                .fontSize(11)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')
          }
          .width('100%')
          .padding(12)
          .backgroundColor('#F5F5F5')
          .borderRadius(8)

          Divider()

          Text('模式说明')
            .fontSize(16)
            .fontWeight(FontWeight.Medium)
            .width('100%')

          Column({ space: 8 }) {
            Row({ space: 8 }) {
              Text('NONE')
                .fontSize(13)
                .fontWeight(FontWeight.Bold)
                .width(120)
              Text('不适手适配，弹窗保持当前布局（默认值）')
                .fontSize(12)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('FOLLOW_ANCHOR')
                .fontSize(13)
                .fontWeight(FontWeight.Bold)
                .width(120)
              Text('弹窗跟随触发组件（最后交互的组件）位置偏移，无触发组件时回退到当前布局')
                .fontSize(12)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')

            Row({ space: 8 }) {
              Text('FOLLOW_GRIP_HAND')
                .fontSize(13)
                .fontWeight(FontWeight.Bold)
                .width(120)
              Text('弹窗跟随握持手方向偏移，感知平台不可用时回退到当前布局')
                .fontSize(12)
                .fontColor('#666666')
                .layoutWeight(1)
            }.width('100%')
          }
          .width('100%')
          .padding(12)
          .backgroundColor('#F5F5F5')
          .borderRadius(8)

          Divider()

          Row({ space: 8 }) {
            Text('操作日志')
              .fontSize(14)
              .fontColor(Color.Gray)
              .layoutWeight(1)
            Button('清空')
              .fontSize(11)
              .height(28)
              .onClick(() => this.clearLog())
          }
          .width('100%')

          Text(this.logMessage)
            .fontSize(12)
            .padding(10)
            .width('100%')
            .backgroundColor('#F5F5F5')
            .borderRadius(8)

          Text('历史日志')
            .fontSize(13)
            .fontColor('#999999')
            .width('100%')
            .margin({ top: 8 })

          Column({ space: 4 }) {
            ForEach(this.logHistory, (entry: string, index: number) => {
              Text(entry)
                .fontSize(11)
                .fontColor(index === 0 ? '#333333' : '#888888')
                .width('100%')
            }, (entry: string, index: number) => `${index}_${entry}`)
          }
          .width('100%')
          .padding(8)
          .backgroundColor('#FAFAFA')
          .borderRadius(8)

          Blank()
        }
        .width('100%')
        .padding({ left: 16, right: 16 })
      }
      .width('100%')
      .height('100%')
    }
    .title('adaptToHandedness')
    .onBackPressed(() => {
      this.pathStack.pop()
      return true
    })
    .onReady((context: NavDestinationContext) => {
      this.pathStack = context.pathStack;
    })
  }
}
