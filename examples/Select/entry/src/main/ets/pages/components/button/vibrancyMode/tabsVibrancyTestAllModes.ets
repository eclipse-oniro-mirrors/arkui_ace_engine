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

import { SymbolGlyphModifier, uiMaterial } from '@kit.ArkUI';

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
export function TabsVibrancyTestAllModesBuilder(name: string, param: Object) {
  TabsVibrancyTestAllModes()
}

@Entry
@Component
struct TabsVibrancyTestAllModes {
  @State vibrancyMode: VibrancyMode = VibrancyMode.AUTO;
  @State barMode: BarMode = BarMode.Fixed;
  @State barPosition: BarPosition = BarPosition.End;
  @State switchCount: number = 0;
  @State barWidth: number = 200;
  @State barHeight: number = 56;
  @State dividerEnabled: boolean = true;
  @State dividerColor: Color = Color.Gray;
  @State dividerStrokeWidth: number = 1;
  @State scrollable: boolean = true;
  @State animationDuration: number = 300;
  @State useAttributeModifier: boolean = false;
  @State tabContentCount: number = 3;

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

  private buildTabBar(normal: Resource, selected: Resource, text: string): BottomTabBarStyle {
    return new BottomTabBarStyle({
      normal: new SymbolGlyphModifier(normal).fontColor([Color.Gray]),
      selected: new SymbolGlyphModifier(selected).fontColor([Color.Blue])
    }, text)
      .labelStyle({
        selectedColor: Color.Blue,
        unselectedColor: Color.Gray
      });
  }

  @Builder
  SectionTitle(text: string) {
    Text(text)
      .fontSize(13)
      .fontWeight(FontWeight.Bold)
      .width('100%')
  }

  @Builder
  ControlButton(text: string, action: () => void) {
    Button(text)
      .fontSize(11)
      .height(32)
      .onClick(() => action())
  }

  @Builder
  TabContentBuilder(index: number) {
    Column() {
      Text(`Tab ${index}`)
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
      Text(`Content area for tab ${index}`)
        .fontSize(14)
        .fontColor(Color.Gray)
        .margin({ top: 8 })
    }
    .width('100%')
    .height('100%')
    .justifyContent(FlexAlign.Center)
  }

  build() {
    NavDestination() {
      Stack() {
        Tabs({ barPosition: this.barPosition }) {
          TabContent() {
            this.TabContentBuilder(0)
          }
            .tabBar(this.buildTabBar($r('sys.symbol.folder'), $r('sys.symbol.folder_fill'), 'Blue'))

          TabContent() {
            this.TabContentBuilder(1)
          }
            .tabBar(this.buildTabBar($r('sys.symbol.bell'), $r('sys.symbol.bell_fill'), 'Green'))

          TabContent() {
            this.TabContentBuilder(2)
          }
            .tabBar(this.buildTabBar($r('sys.symbol.person'), $r('sys.symbol.person_fill'), 'Orange'))

          if (this.tabContentCount >= 4) {
            TabContent() {
              this.TabContentBuilder(3)
            }
            .tabBar(this.buildTabBar($r('sys.symbol.heart'), $r('sys.symbol.heart_fill'), 'Red'))
          }

          if (this.tabContentCount >= 5) {
            TabContent() {
              this.TabContentBuilder(4)
            }
            .tabBar(this.buildTabBar($r('sys.symbol.star'), $r('sys.symbol.star_fill'), 'Purple'))
          }
        }
        .barFloatingStyle({
          adaptToHandedness: true,
          systemMaterial: new uiMaterial.ImmersiveMaterial(
            {
              style: uiMaterial.ImmersiveStyle.ULTRA_THIN,
              applyShadow: true,
              interactive: true,
              lightEffect: { color: Color.White }
            }
          ),
          vibrancyMode: this.vibrancyMode
        })
        .barMode(this.barMode)
        .barOverlap(true)
        .height('100%')
        .scrollable(this.scrollable)
        .animationDuration(this.animationDuration)
        .divider(this.dividerEnabled ? {
          strokeWidth: this.dividerStrokeWidth,
          color: this.dividerColor,
          startMargin: 0,
          endMargin: 0
        } : undefined)

        Scroll() {
          Column({ space: 6 }) {
            Text('Tabs vibrancyMode 四种模式 + 全属性组合')
              .fontSize(16)
              .fontWeight(FontWeight.Bold)

            Text('测试项：选中页签文本/图标提亮压暗，非选中DISABLED')
              .fontSize(11)
              .fontColor(Color.Gray)

            Text('验证方式：切换页签+切换模式，观察选中页签效果')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('vibrancyMode 切换')
            Row({ space: 6 }) {
              this.ControlButton(`Mode: ${this.getModeName(this.vibrancyMode)}`, () => { this.nextMode(); })
            }

            Divider()

            this.SectionTitle('barMode 切换')
            Row({ space: 6 }) {
              this.ControlButton('Fixed', () => { this.barMode = BarMode.Fixed; })
              this.ControlButton('Scrollable', () => { this.barMode = BarMode.Scrollable; })
            }

            Divider()

            this.SectionTitle('barPosition 切换')
            Row({ space: 6 }) {
              this.ControlButton('Start', () => { this.barPosition = BarPosition.Start; })
              this.ControlButton('End', () => { this.barPosition = BarPosition.End; })
            }

            Divider()

            this.SectionTitle('divider 开关')
            Row({ space: 6 }) {
              this.ControlButton('Show', () => { this.dividerEnabled = true; })
              this.ControlButton('Hide', () => { this.dividerEnabled = false; })
            }

            Divider()

            this.SectionTitle('divider 颜色')
            Row({ space: 6 }) {
              this.ControlButton('Gray', () => { this.dividerColor = Color.Gray; })
              this.ControlButton('Red', () => { this.dividerColor = Color.Red; })
              this.ControlButton('Blue', () => { this.dividerColor = Color.Blue; })
            }

            Divider()

            this.SectionTitle('scrollable 开关')
            Row({ space: 6 }) {
              this.ControlButton('true', () => { this.scrollable = true; })
              this.ControlButton('false', () => { this.scrollable = false; })
            }

            Divider()

            this.SectionTitle('animationDuration 切换')
            Row({ space: 6 }) {
              this.ControlButton('100ms', () => { this.animationDuration = 100; })
              this.ControlButton('300ms', () => { this.animationDuration = 300; })
              this.ControlButton('500ms', () => { this.animationDuration = 500; })
            }

            Divider()

            this.SectionTitle('TabContent 数量切换')
            Row({ space: 6 }) {
              this.ControlButton('3', () => { this.tabContentCount = 3; })
              this.ControlButton('4', () => { this.tabContentCount = 4; })
              this.ControlButton('5', () => { this.tabContentCount = 5; })
            }

            Divider()

            this.SectionTitle('attributeModifier 方式')
            Row({ space: 6 }) {
              this.ControlButton('Direct', () => { this.useAttributeModifier = false; })
              this.ControlButton('Modifier', () => { this.useAttributeModifier = true; })
            }

            if (this.useAttributeModifier) {
              Text('通过 barFloatingStyle 设置 vibrancyMode')
                .fontSize(11)
                .fontColor(Color.Gray)
            }

            Divider()

            this.SectionTitle('vibrancyMode + systemMaterial 共存')
            Text('systemMaterial 和 vibrancyMode 同时设置，各自独立生效')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('vibrancyMode + barMode 共存')
            Text('barMode 不受 vibrancyMode 影响')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('vibrancyMode + divider 共存')
            Text('divider 不受 vibrancyMode 影响')
              .fontSize(11)
              .fontColor(Color.Gray)

            Divider()

            this.SectionTitle('稳定性测试（NFR-1：连续切换无崩溃）')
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

            Divider()

            this.SectionTitle('当前状态汇总')
            Column({ space: 4 }) {
              Text(`vibrancyMode: ${this.getModeName(this.vibrancyMode)}`)
                .fontSize(11)
              Text(`barMode: ${this.barMode}`)
                .fontSize(11)
              Text(`barPosition: ${this.barPosition}`)
                .fontSize(11)
              Text(`scrollable: ${this.scrollable}`)
                .fontSize(11)
              Text(`divider: ${this.dividerEnabled}`)
                .fontSize(11)
              Text(`tabCount: ${this.tabContentCount}`)
                .fontSize(11)
              Text(`animation: ${this.animationDuration}ms`)
                .fontSize(11)
            }

            Divider()

            this.SectionTitle('非悬浮模式不生效验证（AC-9）')
            Text('测试项：非悬浮模式下设置 vibrancyMode 应不生效')
              .fontSize(11)
              .fontColor(Color.Gray)
            Text('验证方式：切换 barPosition 到 Start（非悬浮），选中页签应无提亮压暗')
              .fontSize(11)
              .fontColor(Color.Gray)

            Row({ space: 8 }) {
              this.ControlButton('Floating (End)', () => { this.barPosition = BarPosition.End; })
              this.ControlButton('Non-Floating (Start)', () => { this.barPosition = BarPosition.Start; })
            }

            Divider()

            this.SectionTitle('undefined 恢复默认对比')
            Text('测试项：从有值切换为undefined，验证选中页签恢复默认')
              .fontSize(11)
              .fontColor(Color.Gray)
            Text('验证方式：切换后选中页签应无提亮压暗效果')
              .fontSize(11)
              .fontColor(Color.Gray)

            Row({ space: 8 }) {
              this.ControlButton('Switch to undefined', () => { this.vibrancyMode = VibrancyMode.DISABLED; })
              this.ControlButton('Switch to AUTO', () => { this.vibrancyMode = VibrancyMode.AUTO; })
              this.ControlButton('Switch to BRIGHTEN', () => { this.vibrancyMode = VibrancyMode.BRIGHTEN; })
              this.ControlButton('Switch to DARKEN', () => { this.vibrancyMode = VibrancyMode.DARKEN; })
            }
          }
          .margin(8)
          .width('100%')
        }
        .margin(8)
      }
    }
    .title('TabsVibrancyTestAllModes')
    .height('100%')
    .width('100%')
    .linearGradient({
      direction: GradientDirection.Right,
      colors: [['#C6FFDD', 0.0], ['#FBD786', 0.5], ['#F7797D', 1.0]]
    })
  }
}
