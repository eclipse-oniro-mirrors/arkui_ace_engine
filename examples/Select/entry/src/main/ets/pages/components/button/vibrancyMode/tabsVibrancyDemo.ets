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

@Builder
export function TabsVibrancyDemoBuilder(name: string, param: Object) {
  TabsVibrancyExample()
}

@Entry
@Component
struct TabsVibrancyExample {
  @State vibrancyMode: VibrancyMode = VibrancyMode.AUTO;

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

  build() {
    NavDestination() {
      Stack() {
        Tabs({ barPosition: BarPosition.End }) {
          TabContent()
            .tabBar(this.buildTabBar($r('sys.symbol.folder'), $r('sys.symbol.folder_fill'), 'Blue'))

          TabContent()
            .tabBar(this.buildTabBar($r('sys.symbol.bell'), $r('sys.symbol.bell_fill'), 'Green'))

          TabContent()
            .tabBar(this.buildTabBar($r('sys.symbol.person'), $r('sys.symbol.person_fill'), 'Orange'))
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
        .barOverlap(true)
        .height('100%')
        Button(`Switch VibrancyMode (Current: ${this.getModeName(this.vibrancyMode)})`)
          .onClick(() => {
            this.nextMode();
          })
      }
      .width('100%')
      .height('100%')
      .linearGradient({
        direction: GradientDirection.Right,
        colors: [['#C6FFDD', 0.0], ['#FBD786', 0.5], ['#F7797D', 1.0]]
      })
    }
    .title('TabsVibrancyDemo')
    .height('100%')
    .width('100%')
  }
}
