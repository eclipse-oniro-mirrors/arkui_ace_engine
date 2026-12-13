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

import router from '@ohos.router';

interface Categories {
  title: string,
  url: string
}

@Entry
@Component
struct Index {
  private items: Categories[] = [
    { title: '示例01：弹出普通菜单', url: 'pages/MenuDocExamples/DocExample01_BasicMenu' },
    { title: '示例02：弹出自定义菜单', url: 'pages/MenuDocExamples/DocExample02_CustomMenu' },
    { title: '示例03：长按弹出菜单', url: 'pages/MenuDocExamples/DocExample03_LongPress' },
    { title: '示例04：右键弹出指向型菜单', url: 'pages/MenuDocExamples/DocExample04_RightClick' },
    { title: '示例05：长按弹出菜单的截图预览样式', url: 'pages/MenuDocExamples/DocExample05_ImagePreview' },
    { title: '示例06：长按弹出菜单的自定义预览样式', url: 'pages/MenuDocExamples/DocExample06_BuilderPreview' },
    { title: '示例07：设置状态变量弹出菜单', url: 'pages/MenuDocExamples/DocExample07_StateControl' },
    { title: '示例08：设置菜单和预览的动效', url: 'pages/MenuDocExamples/DocExample08_Transition' },
    { title: '示例09：设置symbol类型图标', url: 'pages/MenuDocExamples/DocExample09_SymbolIcon' },
    { title: '示例10：设置一镜到底动效', url: 'pages/MenuDocExamples/DocExample10_HoverScale' },
    { title: '示例11：自定义背景模糊效果参数', url: 'pages/MenuDocExamples/DocExample11_BackgroundBlur' },
    { title: '示例12：自定义背景效果参数', url: 'pages/MenuDocExamples/DocExample12_BackgroundEffect' },
    { title: '示例13：设置一镜到底动效支持抬手打断', url: 'pages/MenuDocExamples/DocExample13_HoverInterruption' },
    { title: '示例14：设置预览图边框圆角半径', url: 'pages/MenuDocExamples/DocExample14_PreviewRadius' },
    { title: '示例15：bindMenu配置生命周期回调', url: 'pages/MenuDocExamples/DocExample15_Lifecycle' },
    { title: '示例16：设置菜单蒙层', url: 'pages/MenuDocExamples/DocExample16_Mask' },
    { title: '示例17：bindMenu设置下拉菜单外描边样式', url: 'pages/MenuDocExamples/DocExample17_Outline' },
    { title: '示例18：bindMenu传入带参数的CustomBuilder', url: 'pages/MenuDocExamples/DocExample18_ParamBuilder' },
    { title: '示例19：根据触发方式弹出不同内容的菜单', url: 'pages/MenuDocExamples/DocExample19_ResponseMenu' },
    { title: '示例20：设置菜单避让软键盘', url: 'pages/MenuDocExamples/DocExample20_KeyboardAvoid' },
    { title: '示例21：设置菜单相对于绑定组件左上角的弹出位置', url: 'pages/MenuDocExamples/DocExample21_AnchorPosition' },
    { title: '示例22：设置菜单的最大高度', url: 'pages/MenuDocExamples/DocExample22_MaxHeight' },
    { title: '示例23：设置菜单与目标组件间距', url: 'pages/MenuDocExamples/DocExample23_TargetSpace' },
    { title: '示例24：Menu组件-设置多级菜单', url: 'pages/MenuDocExamples/DocExample24_MultiLevelMenu' },
    { title: '示例25：Menu组件-设置symbol类型图标', url: 'pages/MenuDocExamples/DocExample25_SymbolMenuItem' },
    { title: '示例26：Menu组件-设置子菜单展开符号', url: 'pages/MenuDocExamples/DocExample26_SubMenuSymbol' },
    { title: '示例27：Menu组件-设置分割线样式', url: 'pages/MenuDocExamples/DocExample27_DividerStyle' },
    { title: '示例28：设置菜单滚动条状态(补充)', url: 'pages/MenuDocExamples/DocExample28_ScrollBar' },
    { title: '示例29：设置菜单颜色模式(补充)', url: 'pages/MenuDocExamples/DocExample29_ColorMode' },
  ]

  build() {
    Column() {
      Text('Menu文档示例移植')
        .fontSize(22)
        .fontWeight(FontWeight.Bold)
        .width('100%')
        .textAlign(TextAlign.Center)
        .margin({ bottom: 10 })
      List({ space: '10vp' }) {
        ForEach(this.items, (item: Categories) => {
          ListItem() {
            Text(item.title).fontSize(14).fontWeight(FontWeight.Bold)
          }
          .width('90%')
          .height('40vp')
          .backgroundColor('#ff53ecd9')
          .borderRadius(10)
          .onClick(() => {
            router.pushUrl({ url: item.url })
          })
        })
      }.alignListItem(ListItemAlign.Center).margin({ top: '10vp' }).width('100%').height('80%')
    }.width('100%').height('100%')
  }
}
