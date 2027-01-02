import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例40：Tabs 标签页内的跨节点选中。
// 每个标签页独立一个 SelectionContainer，切换标签后在各页内跨节点选中文本。
@Entry
@Component
struct SelectionInTabsPage {
  @State tabIndex: number = 0;
  @State lastCopied: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: 'Tabs 页内选中', subtitle: '标签页内跨节点选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text(`当前第 ${this.tabIndex + 1} 个标签页，每页一个 SelectionContainer，页内文本可跨节点选中`)
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Tabs({ barPosition: BarPosition.Start }) {
            TabContent() {
              SelectionContainer() {
                Column({ space: 10 }) {
                  Text('待办事项标题：今日待办').fontSize(18).fontWeight(FontWeight.Bold)
                  Text('上午：整理跨节点选中的测试用例清单。').fontSize(16).lineHeight(24)
                  Text('下午：验证标签页内文本的连续选中效果。').fontSize(16).lineHeight(24)
                }.width('100%').padding(12)
              }
              .copyOption(CopyOptions.InApp)
              .onCopy((value: string) => {
                this.lastCopied = `待办页复制：${value}`;
              })
              .width('100%')
            }
            .tabBar('待办')

            TabContent() {
              SelectionContainer() {
                Column({ space: 10 }) {
                  Text('笔记标题：选中文本拼接规则').fontSize(18).fontWeight(FontWeight.Bold)
                  Text('选中文本按照 Text 组件的视觉顺序进行拼接。').fontSize(16).lineHeight(24)
                  Text('拼接方式支持 NEWLINE 与 DIRECT 两种策略。').fontSize(16).lineHeight(24)
                }.width('100%').padding(12)
              }
              .copyOption(CopyOptions.InApp)
              .onCopy((value: string) => {
                this.lastCopied = `笔记页复制：${value}`;
              })
              .width('100%')
            }
            .tabBar('笔记')

            TabContent() {
              SelectionContainer() {
                Column({ space: 10 }) {
                  Text('备忘标题：版本发布提醒').fontSize(18).fontWeight(FontWeight.Bold)
                  Text('本周五将发布新版本，请提前完成自验。').fontSize(16).lineHeight(24)
                  Text('发布后需观察线上选中相关反馈。').fontSize(16).lineHeight(24)
                }.width('100%').padding(12)
              }
              .copyOption(CopyOptions.InApp)
              .onCopy((value: string) => {
                this.lastCopied = `备忘页复制：${value}`;
              })
              .width('100%')
            }
            .tabBar('备忘')
          }
          .height(210)
          .onChange((index: number) => {
            this.tabIndex = index;
          })

          Text(this.lastCopied.length === 0 ? '最近复制：无' : this.lastCopied)
            .fontSize(13).fontColor($r('sys.color.font_primary'))
            .width('100%').padding(12)
            .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
