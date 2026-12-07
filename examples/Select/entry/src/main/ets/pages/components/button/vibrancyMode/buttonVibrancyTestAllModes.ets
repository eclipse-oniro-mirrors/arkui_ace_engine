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

import { uiMaterial } from '@kit.ArkUI';

class ButtonVibrancyModifier implements AttributeModifier<ButtonAttribute> {
  private mode: VibrancyMode;

  constructor(mode: VibrancyMode) {
    this.mode = mode;
  }

  applyNormalAttribute(instance: ButtonAttribute): void {
    instance.vibrancyMode(this.mode);
  }
}

@Builder
export function ButtonVibrancyTestAllModesBuilder(name: string, param: Object) {
  ButtonVibrancyTestAllModes()
}

@Entry
@Component
struct ButtonVibrancyTestAllModes {
  @State vibrancyMode: VibrancyMode = VibrancyMode.AUTO;
  @State fontSize: number = 16;
  @State borderRadiusVal: number = 8;
  @State borderWidthVal: number = 1;
  @State borderColorVal: Color = Color.White;
  @State paddingVal: number = 12;
  @State buttonType: ButtonType = ButtonType.Capsule;
  @State buttonStyle: ButtonStyleMode = ButtonStyleMode.NORMAL;
  @State controlSize: ControlSize = ControlSize.NORMAL;
  @State buttonRole: ButtonRole = ButtonRole.NORMAL;
  @State stateEffect: boolean = true;
  @State fontFamilyVal: string = 'sans-serif';
  @State fontWeightVal: FontWeight = FontWeight.Normal;
  @State fontStyleVal: FontStyle = FontStyle.Normal;
  @State fontColorVal: ResourceColor = Color.Black;
  @State backgroundColorVal: ResourceColor = Color.Transparent;
  @State labelAlignVal: TextAlign = TextAlign.Center;
  @State maxLinesVal: number = 1;
  @State minFontScaleVal: number = 0;
  @State maxFontScaleVal: number = 1;
  @State useAttributeModifier: boolean = false;
  @State switchCount: number = 0;
  @State enabledVal: boolean = true;

  private getModeName(mode: VibrancyMode): string {
    if (mode === VibrancyMode.BRIGHTEN) {
      return 'BRIGHTEN';
    }
    if (mode === VibrancyMode.DARKEN) {
      return 'DARKEN';
    }
    if (mode === VibrancyMode.AUTO) {
      return 'AUTO';
    }
    return 'DISABLED';
  }

  private nextMode(): void {
    if (this.vibrancyMode === VibrancyMode.AUTO) {
      this.vibrancyMode = VibrancyMode.BRIGHTEN;
    } else if (this.vibrancyMode === VibrancyMode.BRIGHTEN) {
      this.vibrancyMode = VibrancyMode.DARKEN;
    } else if (this.vibrancyMode === VibrancyMode.DARKEN) {
      this.vibrancyMode = VibrancyMode.DISABLED;
    } else {
      this.vibrancyMode = VibrancyMode.AUTO;
    }
  }

  @Builder
  VibrancyButton(text: string, mode: VibrancyMode) {
    Button({ type: this.buttonType, buttonStyle: this.buttonStyle }) {
      Text(text)
        .fontFamily(this.fontFamilyVal)
        .fontWeight(this.fontWeightVal)
        .fontStyle(this.fontStyleVal)
        .fontColor(this.fontColorVal)
        .fontSize(this.fontSize)
        .maxLines(this.maxLinesVal)
        .textAlign(this.labelAlignVal)
    }
    .vibrancyMode(mode)
    .borderRadius(this.borderRadiusVal)
    .border({ width: this.borderWidthVal, color: this.borderColorVal })
    .padding(this.paddingVal)
    .backgroundColor(this.backgroundColorVal)
    .controlSize(this.controlSize)
    .role(this.buttonRole)
    .stateEffect(this.stateEffect)
    .minFontScale(this.minFontScaleVal)
    .maxFontScale(this.maxFontScaleVal)
    .enabled(this.enabledVal)
  }

  @Builder
  SectionTitle(text: string) {
    Text(text)
      .fontSize(14)
      .fontWeight(FontWeight.Bold)
      .width('100%')
  }

  @Builder
  ControlRow(buttons: Array<[string, () => void]>) {
    Row({ space: 8 }) {
      ForEach(buttons, (item: [string, () => void], index: number) => {
        Button(item[0])
          .fontSize(11)
          .fontColor(index % 3 === 0 ? Color.White : index % 3 === 1 ? Color.Yellow : Color.Green)
          .backgroundColor(index % 3 === 0 ? Color.Black : index % 3 === 1 ? Color.Gray : Color.Gray)
          .onClick(() => item[1]())
      })
    }
  }

  build() {
    NavDestination() {
      Scroll() {
        Column({ space: 12 }) {
          Text('Button vibrancyMode 四种模式 + 全属性组合')
            .fontSize(20)
            .fontWeight(FontWeight.Bold)

          Text('测试项：BRIGHTEN提亮 / DARKEN压暗 / AUTO自动 / DISABLED默认')
            .fontSize(12)
            .fontColor(Color.Gray)

          Text('验证方式：观察按钮文本在不同模式下的提亮/压暗效果，所有样式属性不受影响')
            .fontSize(12)
            .fontColor(Color.Gray)

          Divider()

          this.SectionTitle('1. 固定模式对比')

          Row({ space: 8 }) {
            this.VibrancyButton('Brighten', VibrancyMode.BRIGHTEN)
            this.VibrancyButton('Darken', VibrancyMode.DARKEN)
          }

          Row({ space: 8 }) {
            this.VibrancyButton('Auto', VibrancyMode.AUTO)
            this.VibrancyButton('Disabled', VibrancyMode.DISABLED)
          }

          Divider()

          this.SectionTitle('2. buttonType 切换（Capsule / Circle / Normal）')

          this.ControlRow([
            ['Capsule', () => { this.buttonType = ButtonType.Capsule; }],
            ['Circle', () => { this.buttonType = ButtonType.Circle; }],
            ['Normal', () => { this.buttonType = ButtonType.Normal; }],
          ])

          this.VibrancyButton(`Type: ${this.buttonType}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('3. buttonStyle 切换（NORMAL / EMPHASIZE / TEXT）')

          this.ControlRow([
            ['NORMAL', () => { this.buttonStyle = ButtonStyleMode.NORMAL; }],
            ['EMPHASIZE', () => { this.buttonStyle = ButtonStyleMode.EMPHASIZED; }],
            ['TEXT', () => { this.buttonStyle = ButtonStyleMode.TEXTUAL; }],
          ])

          this.VibrancyButton(`Style: ${this.buttonStyle}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('4. controlSize 切换（SMALL / NORMAL / LARGE）')

          this.ControlRow([
            ['SMALL', () => { this.controlSize = ControlSize.SMALL; }],
            ['NORMAL', () => { this.controlSize = ControlSize.NORMAL; }],
          ])

          this.VibrancyButton(`Size: ${this.controlSize}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('5. role 切换（NORMAL / ERROR）')

          this.ControlRow([
            ['NORMAL', () => { this.buttonRole = ButtonRole.NORMAL; }],
            ['ERROR', () => { this.buttonRole = ButtonRole.ERROR; }],
          ])

          this.VibrancyButton(`Role: ${this.buttonRole}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('6. fontColor 切换（验证不受 vibrancyMode 影响）')

          this.ControlRow([
            ['Red', () => { this.fontColorVal = Color.Red; }],
            ['Blue', () => { this.fontColorVal = Color.Blue; }],
            ['Green', () => { this.fontColorVal = Color.Green; }],
            ['Black', () => { this.fontColorVal = Color.Black; }],
          ])

          this.VibrancyButton(`FontColor: ${this.fontColorVal}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('7. fontWeight 切换')

          this.ControlRow([
            ['Bold', () => { this.fontWeightVal = FontWeight.Bold; }],
            ['Normal', () => { this.fontWeightVal = FontWeight.Normal; }],
            ['Lighter', () => { this.fontWeightVal = FontWeight.Lighter; }],
          ])

          this.VibrancyButton(`Weight: ${this.fontWeightVal}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('8. fontStyle 切换')

          this.ControlRow([
            ['Italic', () => { this.fontStyleVal = FontStyle.Italic; }],
            ['Normal', () => { this.fontStyleVal = FontStyle.Normal; }],
          ])

          this.VibrancyButton(`Style: ${this.fontStyleVal}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('9. fontSize 动态调整')

          Row({ space: 8 }) {
            Button('字号+').fontSize(11).fontColor(Color.White).backgroundColor(Color.Gray).onClick(() => { this.fontSize += 2; })
            Text(`${this.fontSize}`).fontSize(14)
            Button('字号-').fontSize(11).fontColor(Color.White).backgroundColor(Color.Gray).onClick(() => { this.fontSize -= 2; })
          }

          this.VibrancyButton(`FontSize: ${this.fontSize}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('10. borderRadius 动态调整')

          Row({ space: 8 }) {
            Button('圆角+').fontSize(11).fontColor(Color.Yellow).backgroundColor(Color.Black).onClick(() => { this.borderRadiusVal += 4; })
            Text(`${this.borderRadiusVal}`).fontSize(14)
            Button('圆角-').fontSize(11).fontColor(Color.Yellow).backgroundColor(Color.Black).onClick(() => { this.borderRadiusVal -= 4; })
          }

          this.VibrancyButton(`Radius: ${this.borderRadiusVal}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('11. backgroundColor 切换（验证与 vibrancyMode 共存）')

          this.ControlRow([
            ['Transparent', () => { this.backgroundColorVal = Color.Transparent; }],
            ['White', () => { this.backgroundColorVal = Color.White; }],
            ['Black', () => { this.backgroundColorVal = Color.Black; }],
          ])

          this.VibrancyButton(`BgColor: ${this.backgroundColorVal}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('12. fontFamily 切换')

          this.ControlRow([
            ['sans-serif', () => { this.fontFamilyVal = 'sans-serif'; }],
            ['serif', () => { this.fontFamilyVal = 'serif'; }],
            ['monospace', () => { this.fontFamilyVal = 'monospace'; }],
          ])

          this.VibrancyButton(`Font: ${this.fontFamilyVal}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('13. labelAlign 切换')

          this.ControlRow([
            ['Center', () => { this.labelAlignVal = TextAlign.Center; }],
            ['Start', () => { this.labelAlignVal = TextAlign.Start; }],
            ['End', () => { this.labelAlignVal = TextAlign.End; }],
          ])

          this.VibrancyButton(`Align: ${this.labelAlignVal}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('14. maxLines 切换')

          this.ControlRow([
            ['1行', () => { this.maxLinesVal = 1; }],
            ['2行', () => { this.maxLinesVal = 2; }],
            ['3行', () => { this.maxLinesVal = 3; }],
          ])

          this.VibrancyButton(`MaxLines: ${this.maxLinesVal} 长文本测试多行截断效果`, this.vibrancyMode)

          Divider()

          this.SectionTitle('15. minFontScale / maxFontScale 切换')

          Row({ space: 8 }) {
            Button('minScale 0').fontSize(11).fontColor(Color.White).backgroundColor(Color.Blue).onClick(() => { this.minFontScaleVal = 0; })
            Button('minScale 0.5').fontSize(11).fontColor(Color.White).backgroundColor(Color.Blue).onClick(() => { this.minFontScaleVal = 0.5; })
          }

          Row({ space: 8 }) {
            Button('maxScale 1').fontSize(11).fontColor(Color.Green).backgroundColor(Color.Black).onClick(() => { this.maxFontScaleVal = 1; })
            Button('maxScale 2').fontSize(11).fontColor(Color.Green).backgroundColor(Color.Black).onClick(() => { this.maxFontScaleVal = 2; })
          }

          this.VibrancyButton(`Scale: ${this.minFontScaleVal}-${this.maxFontScaleVal}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('16. stateEffect 切换')

          this.ControlRow([
            ['true', () => { this.stateEffect = true; }],
            ['false', () => { this.stateEffect = false; }],
          ])

          this.VibrancyButton(`StateEffect: ${this.stateEffect}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('17. enabled 切换（禁用状态下验证 vibrancyMode）')

          this.ControlRow([
            ['Enabled', () => { this.enabledVal = true; }],
            ['Disabled', () => { this.enabledVal = false; }],
          ])

          this.VibrancyButton(`Enabled: ${this.enabledVal}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('18. attributeModifier 方式设置 vibrancyMode')

          Text('验证方式：通过 AttributeModifier 设置 vibrancyMode，效果应与直接调用一致')
            .fontSize(12)
            .fontColor(Color.Gray)

          this.ControlRow([
            ['Direct', () => { this.useAttributeModifier = false; }],
            ['Modifier', () => { this.useAttributeModifier = true; }],
          ])

          if (this.useAttributeModifier) {
            Button('Modifier - Brighten', { buttonStyle: ButtonStyleMode.NORMAL })
              .attributeModifier(new ButtonVibrancyModifier(VibrancyMode.BRIGHTEN))
              .fontSize(14)

            Button('Modifier - Darken', { buttonStyle: ButtonStyleMode.NORMAL })
              .attributeModifier(new ButtonVibrancyModifier(VibrancyMode.DARKEN))
              .fontSize(14)

            Button('Modifier - Auto', { buttonStyle: ButtonStyleMode.NORMAL })
              .attributeModifier(new ButtonVibrancyModifier(VibrancyMode.AUTO))
              .fontSize(14)

            Button('Modifier - Disabled', { buttonStyle: ButtonStyleMode.NORMAL })
              .attributeModifier(new ButtonVibrancyModifier(VibrancyMode.DISABLED))
              .fontSize(14)
          } else {
            Button('Direct - Brighten', { buttonStyle: ButtonStyleMode.NORMAL })
              .vibrancyMode(VibrancyMode.BRIGHTEN)
              .fontSize(14)

            Button('Direct - Darken', { buttonStyle: ButtonStyleMode.NORMAL })
              .vibrancyMode(VibrancyMode.DARKEN)
              .fontSize(14)

            Button('Direct - Auto', { buttonStyle: ButtonStyleMode.NORMAL })
              .vibrancyMode(VibrancyMode.AUTO)
              .fontSize(14)

            Button('Direct - Disabled', { buttonStyle: ButtonStyleMode.NORMAL })
              .vibrancyMode(VibrancyMode.DISABLED)
              .fontSize(14)
          }

          Divider()

          this.SectionTitle('19. vibrancyMode + systemMaterial 组合')

          Text('验证方式：systemMaterial 和 vibrancyMode 同时设置，各自独立生效')
            .fontSize(12)
            .fontColor(Color.Gray)

          Button('Brighten + Material', { buttonStyle: ButtonStyleMode.NORMAL })
            .vibrancyMode(VibrancyMode.BRIGHTEN)
            .systemMaterial(new uiMaterial.ImmersiveMaterial({
              style: uiMaterial.ImmersiveStyle.ULTRA_THIN,
              colorInvert: true,
              interactive: true,
              lightEffect: {}
            }))
            .fontSize(14)

          Button('Darken + Material', { buttonStyle: ButtonStyleMode.NORMAL })
            .vibrancyMode(VibrancyMode.DARKEN)
            .systemMaterial(new uiMaterial.ImmersiveMaterial({
              style: uiMaterial.ImmersiveStyle.ULTRA_THIN,
              colorInvert: true,
              interactive: true,
              lightEffect: {}
            }))
            .fontSize(14)

          Button('Auto + Material', { buttonStyle: ButtonStyleMode.NORMAL })
            .vibrancyMode(VibrancyMode.AUTO)
            .systemMaterial(new uiMaterial.ImmersiveMaterial({
              style: uiMaterial.ImmersiveStyle.ULTRA_THIN,
              colorInvert: true,
              interactive: true,
              lightEffect: {}
            }))
            .fontSize(14)

          Divider()

          this.SectionTitle('20. labelStyle 组合（textAlign + maxLines + overflow）')

          this.VibrancyButton('labelStyle 测试文本', this.vibrancyMode)

          Divider()

          this.SectionTitle('21. padding / margin 组合')

          Row({ space: 8 }) {
            Button('padding+').fontSize(11).fontColor(Color.White).backgroundColor(Color.Black).onClick(() => { this.paddingVal += 4; })
            Text(`${this.paddingVal}`).fontSize(14)
            Button('padding-').fontSize(11).fontColor(Color.White).backgroundColor(Color.Black).onClick(() => { this.paddingVal -= 4; })
          }

          this.VibrancyButton(`Padding: ${this.paddingVal}`, this.vibrancyMode)

          Divider()

          this.SectionTitle('22. 动态切换 + 全属性联动')

          Text('验证方式：点击下方按钮切换四种模式，观察效果实时更新')
            .fontSize(12)
            .fontColor(Color.Gray)

          Button(`Current: ${this.getModeName(this.vibrancyMode)} (Click to switch)`,
            { type: this.buttonType, buttonStyle: this.buttonStyle })
            .vibrancyMode(this.vibrancyMode)
            .fontSize(this.fontSize)
            .fontWeight(this.fontWeightVal)
            .fontStyle(this.fontStyleVal)
            .fontColor(this.fontColorVal)
            .fontFamily(this.fontFamilyVal)
            .borderRadius(this.borderRadiusVal)
            .border({ width: this.borderWidthVal, color: this.borderColorVal })
            .padding(this.paddingVal)
            .backgroundColor(this.backgroundColorVal)
            .controlSize(this.controlSize)
            .role(this.buttonRole)
            .stateEffect(this.stateEffect)
            .minFontScale(this.minFontScaleVal)
            .maxFontScale(this.maxFontScaleVal)
            .enabled(this.enabledVal)
            .onClick(() => {
              this.nextMode();
            })

          Divider()

          this.SectionTitle('23. 多按钮列表性能测试')

          Text('验证方式：列表中多个按钮设置不同 vibrancyMode，观察渲染性能')
            .fontSize(12)
            .fontColor(Color.Gray)

          ForEach([0, 1, 2, 3, 4, 5, 6, 7], (item: number) => {
            Row({ space: 8 }) {
              Button(`Item ${item} - Brighten`, { buttonStyle: ButtonStyleMode.NORMAL })
                .vibrancyMode(VibrancyMode.BRIGHTEN)
                .fontSize(12)
                .layoutWeight(1)

              Button(`Item ${item} - Darken`, { buttonStyle: ButtonStyleMode.NORMAL })
                .vibrancyMode(VibrancyMode.DARKEN)
                .fontSize(12)
                .layoutWeight(1)
            }
            .width('100%')
          })

          Divider()

          this.SectionTitle('24. vibrancyMode + opacity 组合')

          Row({ space: 8 }) {
            Button('Brighten opacity 1', { buttonStyle: ButtonStyleMode.NORMAL })
              .vibrancyMode(VibrancyMode.BRIGHTEN)
              .opacity(1.0)
              .fontSize(12)

            Button('Brighten opacity 0.5', { buttonStyle: ButtonStyleMode.NORMAL })
              .vibrancyMode(VibrancyMode.BRIGHTEN)
              .opacity(0.5)
              .fontSize(12)

            Button('Brighten opacity 0.3', { buttonStyle: ButtonStyleMode.NORMAL })
              .vibrancyMode(VibrancyMode.BRIGHTEN)
              .opacity(0.3)
              .fontSize(12)
          }

          Divider()

          this.SectionTitle('25. vibrancyMode + scale 组合')

          Row({ space: 8 }) {
            Button('Brighten scale 1', { buttonStyle: ButtonStyleMode.NORMAL })
              .vibrancyMode(VibrancyMode.BRIGHTEN)
              .scale({ x: 1.0, y: 1.0 })
              .fontSize(12)

            Button('Brighten scale 0.8', { buttonStyle: ButtonStyleMode.NORMAL })
              .vibrancyMode(VibrancyMode.BRIGHTEN)
              .scale({ x: 0.8, y: 0.8 })
              .fontSize(12)

            Button('Brighten scale 1.2', { buttonStyle: ButtonStyleMode.NORMAL })
              .vibrancyMode(VibrancyMode.BRIGHTEN)
              .scale({ x: 1.2, y: 1.2 })
              .fontSize(12)
          }

          Divider()

          this.SectionTitle('26. undefined 恢复默认对比')

          Text('测试项：从有值切换为undefined，验证恢复DISABLED默认效果')
            .fontSize(12)
            .fontColor(Color.Gray)

          Text('验证方式：切换后按钮文本应无提亮/压暗效果，与Disabled一致')
            .fontSize(12)
            .fontColor(Color.Gray)

          Row({ space: 10 }) {
            Column({ space: 8 }) {
              Text('Reference:')
                .fontSize(12)
                .fontColor(Color.Gray)
              Button('Disabled', { buttonStyle: ButtonStyleMode.NORMAL })
                .vibrancyMode(VibrancyMode.DISABLED)
                .fontSize(14)
            }

            Column({ space: 8 }) {
              Text('Test:')
                .fontSize(12)
                .fontColor(Color.Gray)
              Button(`Test: ${this.useAttributeModifier ? 'undefined' : this.getModeName(this.vibrancyMode)}`,
                { buttonStyle: ButtonStyleMode.NORMAL })
                .vibrancyMode(this.useAttributeModifier ? undefined : this.vibrancyMode)
                .fontSize(14)
            }
          }

          Button(this.useAttributeModifier ? 'Switch to Auto' : 'Switch to undefined')
            .width('60%')
            .onClick(() => { this.useAttributeModifier = !this.useAttributeModifier; })

          if (this.useAttributeModifier) {
            Text('当前状态：undefined，应等同于DISABLED（无提亮压暗效果）')
              .fontSize(12)
              .fontColor(Color.Red)
          } else {
            Text('当前状态：' + this.getModeName(this.vibrancyMode))
              .fontSize(12)
              .fontColor(Color.Blue)
          }

          Divider()

          this.SectionTitle('27. 稳定性测试（NFR-1：连续切换无崩溃/泄漏）')

          Text('验证方式：点击下方按钮自动切换100次，观察是否崩溃')
            .fontSize(12)
            .fontColor(Color.Gray)

          Button(`Auto Switch x100 (total: ${this.switchCount})`)
            .width('60%')
            .onClick(() => {
              for (let i = 0; i < 100; i++) {
                this.nextMode();
              }
              this.switchCount += 100;
            })

          Text(`已切换总次数：${this.switchCount}`)
            .fontSize(12)
            .fontColor(Color.Gray)
        }
        .width('100%')
        .padding(16)
      }
    }
    .title('ButtonVibrancyTestAllModes')
    .height('100%')
    .width('100%')
    .linearGradient({
      direction: GradientDirection.Right,
      colors: [['#C6FFDD', 0.0], ['#FBD786', 0.5], ['#F7797D', 1.0]]
    })
  }
}
