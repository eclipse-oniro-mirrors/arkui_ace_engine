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

// xxx.ets
@Entry
@Component
struct struct_DataPanel_06_proportionalDisplay {
  // max <= 0 时按values总和比例显示
  public valuesProportional: number[] = [30, 20, 50];
  public valuesNegative: number[] = [-10, 20, -5, 30];
  // 超过9个值，只取前9个
  public valuesExceed: number[] = [10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110];

  build() {
    Column({ space: 15 }) {
      Text('max <= 0: Proportional Display').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.valuesProportional, max: 0, type: DataPanelType.Circle })
        .width(180).height(180)

      Text('Negative Values (treated as 0)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.valuesNegative, max: 100, type: DataPanelType.Circle })
        .width(180).height(180)

      Text('Line: Proportional (max <= 0)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.valuesProportional, max: -1, type: DataPanelType.Line })
        .width('90%').height(20)

      Text('Values Exceed 9 (only first 9 used)').fontSize(9).fontColor(0xCCCCCC).width('90%')
      DataPanel({ values: this.valuesExceed, max: 500, type: DataPanelType.Circle })
        .width(180).height(180)
    }.width('100%').margin({ top: 20 })
  }
}
