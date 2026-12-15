import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerMenuOptions,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例29：菜单出现/消失时序。
// 专注 onAppear 和 onDisappear 回调，记录菜单生命周期。
@Entry
@Component
struct MenuAppearLogPage {
  @State appearCount: number = 0;
  @State disappearCount: number = 0;
  @State lastEvent: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '菜单出现/消失时序', subtitle: 'onAppear / onDisappear' })

      Scroll() {
        Column({ space: 12 }) {
          Text('长按选中文本弹出菜单，观察菜单出现和消失计数')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('第一段文本：菜单出现时触发 onAppear。').fontSize(18)
              Text('第二段文本：菜单消失时触发 onDisappear。').fontSize(18)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .bindSelectionMenu(
            TextSpanType.TEXT,
            this.menuBuilder,
            TextResponseType.LONG_PRESS,
            {
              onAppear: (text: string) => {
                this.appearCount++;
                this.lastEvent = `onAppear（第${this.appearCount}次）：${text.slice(0, 10)}`;
              },
              onDisappear: () => {
                this.disappearCount++;
                this.lastEvent = `onDisappear（第${this.disappearCount}次）`;
              }
            } as SelectionContainerMenuOptions
          )
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Row({ space: 24 }) {
            Column({ space: 4 }) {
              Text('出现次数').fontSize(12).fontColor($r('sys.color.font_secondary'))
              Text(`${this.appearCount}`).fontSize(20).fontWeight(FontWeight.Bold)
            }
            Column({ space: 4 }) {
              Text('消失次数').fontSize(12).fontColor($r('sys.color.font_secondary'))
              Text(`${this.disappearCount}`).fontSize(20).fontWeight(FontWeight.Bold)
            }
          }.width('100%').justifyContent(FlexAlign.Center)

          Text(`最近事件：${this.lastEvent}`)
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
          MenuItem({ content: '全选' })
        }
      }
      .radius($r('sys.float.ohos_id_corner_radius_card'))
      .clip(true)
    }
  }
}
