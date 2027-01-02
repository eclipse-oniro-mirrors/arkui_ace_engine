import {
  SelectionContainer,
  SelectionContainerMenuOptions
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例55：bindSelectionMenu 响应方式对比。
// 第一个容器通过长按触发菜单，第二个容器通过右键触发菜单。
@Entry
@Component
struct MenuResponseComparePage {
  @State longPressLog: string = '长按容器菜单事件将显示在此处';
  @State rightClickLog: string = '右键容器菜单事件将显示在此处';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '菜单响应方式对比', subtitle: '长按与右键菜单' })

      Scroll() {
        Column({ space: 12 }) {
          Text('两个容器分别使用 LONG_PRESS 与 RIGHT_CLICK 触发自定义菜单')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Column({ space: 6 }) {
            Text('长按触发（TextResponseType.LONG_PRESS）').fontSize(13)
              .fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 8 }) {
                Text('长按容器段落一：长按文本呼出自定义菜单。').fontSize(16).lineHeight(24)
                Text('长按容器段落二：菜单项由 menuBuilder 提供。').fontSize(16).lineHeight(24)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .bindSelectionMenu(
              TextSpanType.TEXT,
              this.longPressBuilder,
              TextResponseType.LONG_PRESS,
              {
                onAppear: (text: string) => {
                  this.longPressLog = `菜单出现：${text}`;
                },
                onDisappear: () => {
                  this.longPressLog = '菜单消失';
                }
              } as SelectionContainerMenuOptions
            )
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('右键触发（TextResponseType.RIGHT_CLICK）').fontSize(13)
              .fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 8 }) {
                Text('右键容器段落一：右键点击文本呼出自定义菜单。').fontSize(16).lineHeight(24)
                Text('右键容器段落二：常见于桌面端使用习惯。').fontSize(16).lineHeight(24)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .bindSelectionMenu(
              TextSpanType.TEXT,
              this.rightClickBuilder,
              TextResponseType.RIGHT_CLICK,
              {
                onAppear: (text: string) => {
                  this.rightClickLog = `菜单出现：${text}`;
                },
                onDisappear: () => {
                  this.rightClickLog = '菜单消失';
                }
              } as SelectionContainerMenuOptions
            )
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text(this.longPressLog).fontSize(13)
              .fontColor($r('sys.color.font_primary')).width('100%')
            Text(this.rightClickLog).fontSize(13)
              .fontColor($r('sys.color.font_primary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }

  @Builder
  longPressBuilder() {
    Menu() {
      MenuItem({ content: '长按-自定义复制' })
        .onClick(() => {
          this.longPressLog = '已执行：长按-自定义复制';
        })
      MenuItem({ content: '长按-自定义全选' })
        .onClick(() => {
          this.longPressLog = '已执行：长按-自定义全选';
        })
    }
  }

  @Builder
  rightClickBuilder() {
    Menu() {
      MenuItem({ content: '右键-自定义复制' })
        .onClick(() => {
          this.rightClickLog = '已执行：右键-自定义复制';
        })
      MenuItem({ content: '右键-自定义分享' })
        .onClick(() => {
          this.rightClickLog = '已执行：右键-自定义分享';
        })
    }
  }
}
