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
import { router } from '@kit.ArkUI';

@Entry
@Component
struct Index {
  build() {
    Row() {
      Column() {
        Text('BindSheetMaterial')
          .fontSize(24)
          .fontWeight(FontWeight.Bold)
          .margin({ bottom: 20 })

        Text('半模态systemMaterial系统材质功能测试')
          .fontSize(18)
          .fontColor(Color.Gray)
          .margin({ bottom: 30 })

        Button('systemMaterial 示例集合')
          .width('80%')
          .fontSize(18)
          .margin({ bottom: 15 })
          .onClick(() => {
            router.pushUrl({ url: 'pages/materialExamples/Index' })
          })
      }
      .width('100%')
      .justifyContent(FlexAlign.Center)
    }
    .height('100%')
    .backgroundColor(Color.White)
  }
}
