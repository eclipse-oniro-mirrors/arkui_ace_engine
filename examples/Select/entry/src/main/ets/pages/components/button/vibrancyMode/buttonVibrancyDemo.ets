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

@Builder
export function ButtonVibrancyDemoBuilder(name: string, param: Object) {
  ButtonVibrancyExample()
}

@Entry
@Component
struct ButtonVibrancyExample {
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
      Column({ space: 20 }) {
        Button('Brighten', { buttonStyle: ButtonStyleMode.NORMAL })
          .vibrancyMode(VibrancyMode.BRIGHTEN)

        Button('Darken', { buttonStyle: ButtonStyleMode.NORMAL })
          .vibrancyMode(VibrancyMode.DARKEN)

        Button('Auto', { buttonStyle: ButtonStyleMode.NORMAL })
          .vibrancyMode(VibrancyMode.AUTO)

        Button(`Current: ${this.getModeName(this.vibrancyMode)} (Click to switch)`,
          { buttonStyle: ButtonStyleMode.NORMAL })
          .vibrancyMode(this.vibrancyMode)
          .onClick(() => {
            this.nextMode();
          })
      }
      .width('100%')
      .height('100%')
      .justifyContent(FlexAlign.Center)
      .linearGradient({
        direction: GradientDirection.Right,
        colors: [['#C6FFDD', 0.0], ['#FBD786', 0.5], ['#F7797D', 1.0]]
      })
    }
    .title('ButtonVibrancyDemo')
    .height('100%')
    .width('100%')
  }
}
