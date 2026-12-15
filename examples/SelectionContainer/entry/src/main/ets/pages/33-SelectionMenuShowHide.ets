import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerMenuOptions,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例33：菜单显示/隐藏事件。
// 专注 onMenuShow 和 onMenuHide 回调，与 onAppear/onDisappear 区分。
@Entry
@Component
struct MenuShowHidePage {
  @State showCount: number = 0;
  @State hideCount: number = 0;
  @State lastText: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '菜单显示/隐藏事件', subtitle: 'onMenuShow / onMenuHide' })

      Scroll() {
        Column({ space: 12 }) {
          Text('长按选中文本，onMenuShow/onMenuHide 在菜单显示和隐藏时触发')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('第一段文本：onMenuShow 在菜单可见时触发。').fontSize(18)
              Text('第二段文本：onMenuHide 在菜单隐藏时触发。').fontSize(18)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .bindSelectionMenu(
            TextSpanType.TEXT,
            this.menuBuilder,
            TextResponseType.LONG_PRESS,
            {
              onMenuShow: (text: string) => {
                this.showCount++;
                this.lastText = text.slice(0, 15);
              },
              onMenuHide: (text: string) => {
                this.hideCount++;
                this.lastText = text.slice(0, 15);
              }
            } as SelectionContainerMenuOptions
          )
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Row({ space: 24 }) {
            Column({ space: 4 }) {
              Text('显示次数').fontSize(12).fontColor($r('sys.color.font_secondary'))
              Text(`${this.showCount}`).fontSize(20).fontWeight(FontWeight.Bold)
            }
            Column({ space: 4 }) {
              Text('隐藏次数').fontSize(12).fontColor($r('sys.color.font_secondary'))
              Text(`${this.hideCount}`).fontSize(20).fontWeight(FontWeight.Bold)
            }
          }.width('100%').justifyContent(FlexAlign.Center)

          Text(`最近选中文本：${this.lastText}`)
            .fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }

  @Builder
  menuBuilder() {
    Column() {
      Menu() {
        MenuItemGroup() {
          MenuItem({ content: '复制' })
          MenuItem({ content: '分享' })
        }
      }
      .radius($r('sys.float.ohos_id_corner_radius_card'))
      .clip(true)
    }
  }
}
