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
/*
 * 示例6: ContentCover onHeightDidChange/onWidthDidChange/onTypeDidChange
 * 该示例展示bindSheet的CONTENT_COVER全屏模态样式的尺寸变化回调接口。
 * 虽然ContentCover为全屏样式，但这些回调接口仍然可以注册并触发。
 */
@Entry
@Component
struct ContentCoverExample6 {
  @State isShow: boolean = false
  @State heightText: string = '未触发'
  @State widthText: string = '未触发'
  @State typeText: string = '未触发'
  @State callCount: number = 0

  @Builder
  myBuilder() {
    Column() {
      Text('尺寸与形态变化回调')
        .fontSize(24)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 60 })

      Column() {
        Row() {
          Text('onHeightDidChange: ')
            .fontSize(16)
          Text(this.heightText)
            .fontSize(16)
            .fontWeight(FontWeight.Bold)
            .fontColor('#ff1890ff')
        }
        .margin({ top: 10 })

        Row() {
          Text('onWidthDidChange: ')
            .fontSize(16)
          Text(this.widthText)
            .fontSize(16)
            .fontWeight(FontWeight.Bold)
            .fontColor('#ff1890ff')
        }
        .margin({ top: 10 })

        Row() {
          Text('onTypeDidChange: ')
            .fontSize(16)
          Text(this.typeText)
            .fontSize(16)
            .fontWeight(FontWeight.Bold)
            .fontColor('#ff1890ff')
        }
        .margin({ top: 10 })
      }
      .margin({ top: 30 })
      .padding(20)
      .backgroundColor('#ffffffff')
      .borderRadius(16)

      Text('回调总次数: ' + this.callCount)
        .fontSize(16)
        .margin({ top: 20 })
        .fontColor(Color.Gray)

      Button('关闭全屏模态')
        .margin({ top: 30 })
        .fontSize(18)
        .onClick(() => {
          this.isShow = false
        })
    }
    .width('100%')
    .height('100%')
    .justifyContent(FlexAlign.Center)
    .backgroundColor('#ffd5d5d5')
  }

  private getSheetTypeString(type: SheetType): string {
    switch (type) {
      case SheetType.BOTTOM: return 'BOTTOM'
      case SheetType.CENTER: return 'CENTER'
      case SheetType.POPUP: return 'POPUP'
      case SheetType.SIDE: return 'SIDE'
      case SheetType.CONTENT_COVER: return 'CONTENT_COVER'
      default: return 'UNKNOWN'
    }
  }

  build() {
    Column() {
      Text('示例6: ContentCover 尺寸与形态变化回调')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 40, bottom: 20 })

      Text('注册onHeightDidChange、onWidthDidChange、onTypeDidChange\n全屏模态拉起时将触发回调返回尺寸和形态信息')
        .fontSize(16)
        .textAlign(TextAlign.Center)
        .margin({ bottom: 30 })

      Button('显示 ContentCover 全屏模态')
        .fontSize(18)
        .margin(10)
        .onClick(() => {
          this.heightText = '未触发'
          this.widthText = '未触发'
          this.typeText = '未触发'
          this.callCount = 0
          this.isShow = true
        })
        .bindSheet(this.isShow, this.myBuilder(), {
          preferType: SheetType.CONTENT_COVER,
          backgroundColor: '#ffd5d5d5',
          modalTransition: ModalTransition.DEFAULT,
          onHeightDidChange: (height: number) => {
            this.heightText = height + ' px'
            this.callCount++
          },
          onWidthDidChange: (width: number) => {
            this.widthText = width + ' px'
            this.callCount++
          },
          onTypeDidChange: (type: SheetType) => {
            this.typeText = this.getSheetTypeString(type)
            this.callCount++
          },
          onAppear: () => {
            console.info('ContentCoverExample6 onAppear.')
          },
        })
    }
    .justifyContent(FlexAlign.Center)
    .backgroundColor(Color.White)
    .width('100%')
    .height('100%')
  }
}
