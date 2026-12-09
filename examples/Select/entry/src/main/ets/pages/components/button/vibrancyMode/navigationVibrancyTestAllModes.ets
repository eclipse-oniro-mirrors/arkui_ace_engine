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

import { LengthMetrics } from '@kit.ArkUI';
import { SymbolGlyphModifier, uiMaterial } from '@kit.ArkUI';

function buildMenuSymbol(): Array<NavigationMenuItem> {
  return [
    { value: 'menu1', symbolIcon: new SymbolGlyphModifier($r('sys.symbol.ohos_circle')) },
    { value: 'menu2', symbolIcon: new SymbolGlyphModifier($r('sys.symbol.ohos_star')) },
    { value: 'menu3', symbolIcon: new SymbolGlyphModifier($r('sys.symbol.ohos_folder_badge_plus')) },
  ]
}

function buildMenuIcon(): Array<NavigationMenuItem> {
  return [
    { value: 'icon menu 1', icon: $r('sys.symbol.ohos_circle') },
    { value: 'icon menu 2', icon: $r('sys.symbol.ohos_star') },
  ]
}

function buildMenuMixed(): Array<NavigationMenuItem> {
  return [
    { value: 'symbol menu', symbolIcon: new SymbolGlyphModifier($r('sys.symbol.ohos_circle')) },
    { value: 'icon menu', icon: $r('sys.symbol.ohos_star') },
  ]
}

class NavVibrancyModifier {
  private mode: VibrancyMode;
  constructor(mode: VibrancyMode) { this.mode = mode; }
  getMode(): VibrancyMode { return this.mode; }
}

@Builder
export function NavigationVibrancyTestAllModesBuilder(name: string, param: Object) {
  NavigationVibrancyTestAllModes()
}

@Entry
@Component
struct NavigationVibrancyTestAllModes {
  private stack: NavPathStack = new NavPathStack();
  @State vibrancyMode: VibrancyMode = VibrancyMode.AUTO;
  @State barStyle: BarStyle = BarStyle.STACK;
  @State titleMode: NavigationTitleMode = NavigationTitleMode.Mini;
  @State hideBack: boolean = false;
  @State backgroundColorVal: ResourceColor = Color.Transparent;
  @State blurStyle: BlurStyle = BlurStyle.NONE;
  @State mainTitle: string = 'Main Title';
  @State subTitle: string = 'Sub Title';
  @State paddingStart: LengthMetrics = LengthMetrics.vp(16);
  @State paddingEnd: LengthMetrics = LengthMetrics.vp(16);
  @State enableHoverMode: boolean = false;
  @State switchCount: number = 0;
  @State menuType: number = 0;

  private getModeName(mode: VibrancyMode): string {
    if (mode === VibrancyMode.BRIGHTEN) { return 'BRIGHTEN'; }
    if (mode === VibrancyMode.DARKEN) { return 'DARKEN'; }
    if (mode === VibrancyMode.AUTO) { return 'AUTO'; }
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

  private getMenu(): Array<NavigationMenuItem> {
    if (this.menuType === 1) { return buildMenuIcon(); }
    if (this.menuType === 2) { return buildMenuMixed(); }
    return buildMenuSymbol();
  }

  @Builder
  SectionTitle(text: string) {
    Text(text).fontSize(13).fontWeight(FontWeight.Bold).width('100%')
  }

  @Builder
  ControlButton(text: string, action: () => void) {
    Button(text).fontSize(11).height(32).onClick(() => action())
  }

  @Builder
  StatusRow(label: string, value: string) {
    Row({ space: 4 }) {
      Text(`${label}:`).fontSize(11).fontColor(Color.Gray)
      Text(value).fontSize(11)
    }
  }

  build() {
    NavDestination() {
      Stack() {
        Navigation(this.stack)
          .width('100%')
          .layoutWeight(1)
          .title({ main: this.mainTitle, sub: this.subTitle }, {
            backgroundColor: this.backgroundColorVal,
            backgroundBlurStyle: this.blurStyle,
            systemMaterial: new uiMaterial.ImmersiveMaterial({
              style: uiMaterial.ImmersiveStyle.ULTRA_THIN,
              colorInvert: true,
              interactive: true,
              lightEffect: {}
            }),
            barStyle: this.barStyle,
            paddingStart: this.paddingStart,
            paddingEnd: this.paddingEnd,
            enableHoverMode: this.enableHoverMode,
            vibrancyMode: this.vibrancyMode
          })
          .titleMode(this.titleMode)
          .hideBackButton(this.hideBack)
          .menus(this.getMenu())

        Scroll() {
          Column({ space: 6 }) {
            Text('Navigation vibrancyMode 四种模式 + 全属性组合')
              .fontSize(16)
              .fontWeight(FontWeight.Bold)

            Text('测试项：标题/副标题/返回键/menus(icon/symbolIcon) 提亮压暗')
              .fontSize(11)
              .fontColor(Color.Gray)

            Text('验证方式：观察标题栏元素在不同模式下的提亮/压暗效果')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('1. vibrancyMode 切换')
            Row({ space: 6 }) {
              this.ControlButton(`Mode: ${this.getModeName(this.vibrancyMode)}`, () => { this.nextMode(); })
            }

            Divider()

            this.SectionTitle('2. barStyle 切换（验证与vibrancyMode共存）')
            Row({ space: 6 }) {
              this.ControlButton('STACK', () => { this.barStyle = BarStyle.STACK; })
              this.ControlButton('STANDARD', () => { this.barStyle = BarStyle.STANDARD; })
            }

            Divider()

            this.SectionTitle('3. titleMode 切换')
            Row({ space: 6 }) {
              this.ControlButton('Mini', () => { this.titleMode = NavigationTitleMode.Mini; })
              this.ControlButton('Free', () => { this.titleMode = NavigationTitleMode.Free; })
              this.ControlButton('Full', () => { this.titleMode = NavigationTitleMode.Full; })
            }

            Divider()

            this.SectionTitle('4. hideBackButton 切换（验证返回键提亮压暗）')
            Row({ space: 6 }) {
              this.ControlButton('Show Back', () => { this.hideBack = false; })
              this.ControlButton('Hide Back', () => { this.hideBack = true; })
            }

            Divider()

            this.SectionTitle('5. backgroundColor 切换')
            Row({ space: 6 }) {
              this.ControlButton('Transparent', () => { this.backgroundColorVal = Color.Transparent; })
              this.ControlButton('White', () => { this.backgroundColorVal = Color.White; })
              this.ControlButton('Black', () => { this.backgroundColorVal = Color.Black; })
            }

            Divider()

            this.SectionTitle('6. backgroundBlurStyle 切换')
            Row({ space: 6 }) {
              this.ControlButton('NONE', () => { this.blurStyle = BlurStyle.NONE; })
              this.ControlButton('Thin', () => { this.blurStyle = BlurStyle.Thin; })
              this.ControlButton('Regular', () => { this.blurStyle = BlurStyle.Regular; })
              this.ControlButton('Thick', () => { this.blurStyle = BlurStyle.Thick; })
            }

            Divider()

            this.SectionTitle('7. 标题文本切换')
            Row({ space: 6 }) {
              this.ControlButton('Short', () => { this.mainTitle = 'Hi'; this.subTitle = 'Sub'; })
              this.ControlButton('Long', () => {
                this.mainTitle = 'This is a very long main title text for testing';
                this.subTitle = 'This is a very long sub title text for testing';
              })
              this.ControlButton('Chinese', () => { this.mainTitle = '主标题'; this.subTitle = '副标题'; })
              this.ControlButton('Empty Sub', () => { this.mainTitle = 'Main Only'; this.subTitle = ''; })
            }

            Divider()

            this.SectionTitle('8. paddingStart / paddingEnd')
            Row({ space: 6 }) {
              this.ControlButton('Start 32', () => { this.paddingStart = LengthMetrics.vp(32); })
              this.ControlButton('Start 0', () => { this.paddingStart = LengthMetrics.vp(0); })
              this.ControlButton('End 32', () => { this.paddingEnd = LengthMetrics.vp(32); })
              this.ControlButton('End 0', () => { this.paddingEnd = LengthMetrics.vp(0); })
            }

            Divider()

            this.SectionTitle('9. enableHoverMode 切换')
            Row({ space: 6 }) {
              this.ControlButton('true', () => { this.enableHoverMode = true; })
              this.ControlButton('false', () => { this.enableHoverMode = false; })
            }

            Divider()

            this.SectionTitle('10. menus 类型切换（symbolIcon vs icon vs mixed）')
            Row({ space: 6 }) {
              this.ControlButton('Symbol', () => { this.menuType = 0; })
              this.ControlButton('Icon', () => { this.menuType = 1; })
              this.ControlButton('Mixed', () => { this.menuType = 2; })
            }

            Divider()

            this.SectionTitle('11. vibrancyMode + systemMaterial 共存验证')
            Text('systemMaterial 和 vibrancyMode 同时设置，各自独立生效')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('12. vibrancyMode + backgroundColor 共存验证')
            Text('backgroundColor 不受 vibrancyMode 影响')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('13. vibrancyMode + backgroundBlurStyle 共存验证')
            Text('backgroundBlurStyle 和 vibrancyMode 可同时设置，各自独立生效')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('14. menus icon/symbolIcon 提亮压暗验证')
            Text('menus 中 icon 和 symbolIcon 元素都应受 vibrancyMode 影响')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('15. 返回键提亮压暗验证')
            Text('返回键图标应受 vibrancyMode 影响呈现提亮/压暗效果')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('16. 主标题/副标题提亮压暗验证')
            Text('主标题和副标题文本应受 vibrancyMode 影响呈现提亮/压暗效果')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('17. barStyle STACK vs STANDARD 与 vibrancyMode 交互')
            Text('STACK 模式下材质背景更明显，vibrancyMode 效果更显著')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('18. titleMode 与 vibrancyMode 交互')
            Text('不同 titleMode 下标题栏布局不同，vibrancyMode 效果应一致')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('当前状态汇总')
            Column({ space: 4 }) {
              this.StatusRow('vibrancyMode', this.getModeName(this.vibrancyMode))
              this.StatusRow('barStyle', `${this.barStyle}`)
              this.StatusRow('titleMode', `${this.titleMode}`)
              this.StatusRow('hideBack', `${this.hideBack}`)
              this.StatusRow('blurStyle', `${this.blurStyle}`)
              this.StatusRow('bgColor', `${this.backgroundColorVal}`)
              this.StatusRow('hoverMode', `${this.enableHoverMode}`)
              this.StatusRow('menuType', `${this.menuType}`)
              this.StatusRow('mainTitle', this.mainTitle)
              this.StatusRow('subTitle', this.subTitle)
              this.StatusRow('paddingStart', `${this.paddingStart}`)
              this.StatusRow('paddingEnd', `${this.paddingEnd}`)
            }

            Divider()

            this.SectionTitle('undefined 恢复默认对比')
            Text('测试项：从有值切换为undefined，验证标题栏恢复默认')
              .fontSize(11)
              .fontColor(Color.Gray)
            Text('验证方式：切换后标题栏应无提亮压暗效果')
              .fontSize(11)
              .fontColor(Color.Gray)
            Row({ space: 8 }) {
              this.ControlButton('Switch to undefined', () => { this.vibrancyMode = VibrancyMode.DISABLED; })
              this.ControlButton('Switch to AUTO', () => { this.vibrancyMode = VibrancyMode.AUTO; })
              this.ControlButton('Switch to BRIGHTEN', () => { this.vibrancyMode = VibrancyMode.BRIGHTEN; })
              this.ControlButton('Switch to DARKEN', () => { this.vibrancyMode = VibrancyMode.DARKEN; })
            }

            Divider()

            this.SectionTitle('稳定性测试（NFR-1：连续切换无崩溃/泄漏）')
            Text('验证方式：点击下方按钮自动切换100次，观察是否崩溃')
              .fontSize(11)
              .fontColor(Color.Gray)
            Button(`Auto Switch x100 (total: ${this.switchCount})`)
              .fontSize(12)
              .onClick(() => {
                for (let i = 0; i < 100; i++) {
                  this.nextMode();
                }
                this.switchCount += 100;
              })
            Text(`已切换总次数：${this.switchCount}`)
              .fontSize(11)
              .fontColor(Color.Gray)
          }
          .margin(8)
          .width('100%')
        }
        .margin(8)
      }
    }
    .title('NavigationVibrancyTestAllModes')
    .height('100%')
    .width('100%')
    .linearGradient({
      direction: GradientDirection.Right,
      colors: [['#C6FFDD', 0.0], ['#FBD786', 0.5], ['#F7797D', 1.0]]
    })
  }
}
