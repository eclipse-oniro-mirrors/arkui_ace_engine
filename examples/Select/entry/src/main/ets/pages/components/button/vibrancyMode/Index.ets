/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

import { NavList, NavListItem } from '../../../utils/navigationList'

@Builder
export function VibrancyModeIndexBuilder(name: string, param: Object) {
  VibrancyModeIndex()
}

@Entry
@Component
export struct VibrancyModeIndex {
  pathStack: NavPathStack = new NavPathStack()
  paths: NavListItem[] = [
    { name: 'ButtonVibrancyDemo', path: 'ButtonVibrancyDemo' },
    { name: 'NavigationVibrancyDemo', path: 'NavigationVibrancyDemo' },
    { name: 'TabsVibrancyDemo', path: 'TabsVibrancyDemo' },
    { name: 'ButtonVibrancyTestAllModes', path: 'ButtonVibrancyTestAllModes' },
    { name: 'NavigationVibrancyTestAllModes', path: 'NavigationVibrancyTestAllModes' },
    { name: 'TabsVibrancyTestAllModes', path: 'TabsVibrancyTestAllModes' }
  ]

  build() {
    NavDestination() {
      Scroll() {
        NavList({
          pages: this.paths,
          onPathChange: (item: NavListItem) => {
            this.pathStack.pushPath({ name: item.path })
          }
        })
      }
    }
    .title('VibrancyMode')
    .onBackPressed(() => {
      this.pathStack.pop()
      return true
    })
    .onReady((context: NavDestinationContext) => {
      this.pathStack = context.pathStack;
    })
  }
}
