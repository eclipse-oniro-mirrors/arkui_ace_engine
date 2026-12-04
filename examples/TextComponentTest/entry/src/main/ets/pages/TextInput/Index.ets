/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the 'License');
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an 'AS IS' BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import router from '@ohos.router';

interface DemoItem {
  title: string,
  description: string,
  url: string
}

@Entry
@Component
struct TextInputIndex {
  @State visitedIndex: number = -1;

  private demoList: DemoItem[] = [
    {
      title: '01-基础用法',
      description: 'text、placeholder、TextInputController 光标控制',
      url: 'pages/TextInput/01-BasicUsage'
    },
    {
      title: '02-输入类型',
      description: 'InputType 各枚举：普通、邮箱、数字、电话号码',
      url: 'pages/TextInput/02-InputType'
    },
    {
      title: '03-样式设置',
      description: '占位符、字体、光标、背景等样式定制',
      url: 'pages/TextInput/03-StyleSettings'
    },
    {
      title: '04-事件处理',
      description: 'onChange、onSubmit、onEditChange、焦点与粘贴事件',
      url: 'pages/TextInput/04-EventHandling'
    },
    {
      title: '05-属性设置',
      description: 'maxLength、enabled、filter、textAlign 等常用属性',
      url: 'pages/TextInput/05-AttributeSettings'
    },
    {
      title: '06-密码场景',
      description: '密码输入框、显示/隐藏图标、密码强度校验',
      url: 'pages/TextInput/06-PasswordScene'
    },
    {
      title: '07-表单场景',
      description: '登录注册表单，多输入框联动校验与提交',
      url: 'pages/TextInput/07-FormScene'
    },
    {
      title: '08-菜单与复制',
      description: 'copyOption 策略、选中内容与自定义菜单',
      url: 'pages/TextInput/08-CustomMenu'
    },
    {
      title: '09-计数与校验',
      description: 'showCounter 字数统计、常用正则校验场景',
      url: 'pages/TextInput/09-CounterAndValidation'
    }
  ];

  build() {
    Column() {
      Text('TextInput Demo 集合')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .fontColor('#182431')
        .margin({ top: 24, bottom: 8 })

      Text('共 ' + this.demoList.length.toString() + ' 个示例，点击条目跳转')
        .fontSize(14)
        .fontColor('#66182431')
        .margin({ bottom: 16 })

      List({ space: 12 }) {
        ForEach(this.demoList, (item: DemoItem, index: number) => {
          ListItem() {
            Row() {
              Column() {
                Text(item.title)
                  .fontSize(17)
                  .fontWeight(FontWeight.Medium)
                  .fontColor('#182431')
                  .margin({ bottom: 4 })

                Text(item.description)
                  .fontSize(13)
                  .fontColor('#99182431')
                  .maxLines(1)
                  .textOverflow({ overflow: TextOverflow.Ellipsis })
              }
              .alignItems(HorizontalAlign.Start)
              .layoutWeight(1)

              Text(index === this.visitedIndex ? '已访问' : '前往')
                .fontSize(13)
                .fontColor(index === this.visitedIndex ? '#99000000' : '#007DFF')
                .padding({ left: 10, right: 10, top: 4, bottom: 4 })
                .borderRadius(12)
                .backgroundColor(index === this.visitedIndex ? '#F5F5F5' : '#0C007DFF')
            }
            .width('100%')
            .padding(16)
            .borderRadius(12)
            .backgroundColor('#FFFFFF')
            .onClick(() => {
              this.visitedIndex = index;
              router.pushUrl({ url: item.url });
            })
          }
        }, (item: DemoItem) => item.title)
      }
      .width('100%')
      .layoutWeight(1)
      .padding({ left: 16, right: 16 })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F1F3F5')
  }
}
