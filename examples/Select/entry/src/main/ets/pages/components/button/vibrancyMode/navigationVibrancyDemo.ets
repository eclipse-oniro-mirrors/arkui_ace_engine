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

function buildMenu(): Array<NavigationMenuItem> {
  return [
    {
      value: 'menu1',
      symbolIcon: new SymbolGlyphModifier($r('sys.symbol.ohos_circle'))
    },
    {
      value: 'menu2',
      symbolIcon: new SymbolGlyphModifier($r('sys.symbol.ohos_star'))
    },
  ]
}

@Builder
export function NavigationVibrancyDemoBuilder(name: string, param: Object) {
  NavigationVibrancyDemo()
}

@Entry
@Component
struct NavigationVibrancyDemo {
  private stack: NavPathStack = new NavPathStack();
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

  build() {
    NavDestination() {
      Stack() {
        Navigation(this.stack)
          .width('100%')
          .layoutWeight(1)
          .title({ main: 'Main Title', sub: 'Sub Title' }, {
            systemMaterial: new uiMaterial.ImmersiveMaterial({
              style: uiMaterial.ImmersiveStyle.ULTRA_THIN,
              colorInvert: true,
              interactive: true,
              lightEffect: {}
            }),
            barStyle: BarStyle.STACK,
            vibrancyMode: this.vibrancyMode
          })
          .titleMode(NavigationTitleMode.Mini)
          .hideBackButton(false)
          .menus(buildMenu())
        Button(`Switch VibrancyMode (Current: ${this.getModeName(this.vibrancyMode)})`)
          .margin(10)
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
    .title('NavigationVibrancyDemo')
    .height('100%')
    .width('100%')
  }
}
