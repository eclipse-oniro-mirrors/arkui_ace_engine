import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerMenuOptions,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例2：通过 bindSelectionMenu 绑定完全自定义的选择菜单。
@Entry
@Component
struct BindSelectionMenuPage {
  @State selectedText: string = '（暂无选中）';
  @State menuLog: string = '菜单事件将显示在此处';
  @State customActionLog: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '绑定自定义选择菜单', subtitle: 'bindSelectionMenu' })

      Scroll() {
        Column({ space: 12 }) {
          Text('长按下方区域选择文本，体验自定义菜单项与事件回调')
            .fontSize(14)
            .fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text(SAMPLE_PARAGRAPHS[0]).fontSize(18).lineHeight(26)
              Text(SAMPLE_PARAGRAPHS[1]).fontSize(18).lineHeight(26)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.DIRECT)
          .bindSelectionMenu(
            TextSpanType.TEXT,
            this.menuBuilder,
            TextResponseType.LONG_PRESS,
            {
              onAppear: (text: string) => {
                this.menuLog = `菜单出现：${text}`;
              },
              onDisappear: () => {
                this.menuLog = '菜单消失';
              },
              onMenuShow: (text: string) => {
                this.menuLog = `菜单显示：${text}`;
              },
              onMenuHide: (text: string) => {
                this.menuLog = `菜单隐藏：${text}`;
              }
            } as SelectionContainerMenuOptions
          )
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedText = `选中：${value.join(' | ')}`;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(12)
          .width('100%')

          Column({ space: 6 }) {
            Text('选中内容')
              .fontSize(14)
              .fontWeight(FontWeight.Medium)
            Text(this.selectedText)
              .fontSize(13)
              .fontColor($r('sys.color.font_secondary'))
              .width('100%')
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.menuLog)
              .fontSize(13)
              .fontColor($r('sys.color.font_primary'))
              .width('100%')
            if (this.customActionLog.length > 0) {
              Text(this.customActionLog)
                .fontSize(13)
                .fontColor($r('sys.color.font_secondary'))
                .width('100%')
            }
          }
          .width('100%')
          .padding(12)
          .backgroundColor($r('sys.color.background_secondary'))
          .borderRadius(10)
        }
        .width('100%')
        .padding(12)
      }
      .layoutWeight(1)
    }
    .width('100%')
    .height('100%')
    .backgroundColor($r('sys.color.background_primary'))
  }

  @Builder
  menuBuilder() {
    Column() {
      Menu() {
        MenuItemGroup() {
          MenuItem({ content: '自定义复制' })
            .onClick(() => {
              this.customActionLog = '已执行：自定义复制';
            })
          MenuItem({ content: '自定义分享' })
            .onClick(() => {
              this.customActionLog = '已执行：自定义分享';
            })
          MenuItem({ content: '自定义翻译' })
            .onClick(() => {
              this.customActionLog = '已执行：自定义翻译';
            })
          MenuItem({ content: '清空选中' })
            .onClick(() => {
              this.selectedText = '（暂无选中）';
              this.customActionLog = '已执行：清空选中（展示态）';
            })
        }
      }
      .radius($r('sys.float.corner_radius_card'))
      .clip(true)
    }
  }
}
