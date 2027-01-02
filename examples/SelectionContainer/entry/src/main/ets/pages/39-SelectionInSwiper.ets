import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例39：Swiper 页内的跨节点选中。
// 每一页独立一个 SelectionContainer，左右滑动切换后在各页内跨节点选中文本。
@Entry
@Component
struct SelectionInSwiperPage {
  @State pageIndex: number = 0;
  @State lastCopied: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: 'Swiper 页内选中', subtitle: '翻页后各页独立选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text(`当前第 ${this.pageIndex + 1} 页，每页一个 SelectionContainer，页内文本可跨节点选中`)
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Swiper() {
            SelectionContainer() {
              Column({ space: 10 }) {
                Text('第一页标题：晨间新闻').fontSize(18).fontWeight(FontWeight.Bold)
                Text('今日天气晴朗，适合户外活动，气温 12 至 24 摄氏度。').fontSize(16).lineHeight(24)
                Text('晨间交通高峰预计在七点半开始，请提前规划出行路线。').fontSize(16).lineHeight(24)
              }.width('100%').padding(12)
            }
            .copyOption(CopyOptions.InApp)
            .onCopy((value: string) => {
              this.lastCopied = `第1页复制：${value}`;
            })
            .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
            .width('100%')

            SelectionContainer() {
              Column({ space: 10 }) {
                Text('第二页标题：午间快讯').fontSize(18).fontWeight(FontWeight.Bold)
                Text('午间时段将有一次短时降雨，出门请携带雨具。').fontSize(16).lineHeight(24)
                Text('午后风力逐渐增强，户外活动请注意安全。').fontSize(16).lineHeight(24)
              }.width('100%').padding(12)
            }
            .copyOption(CopyOptions.InApp)
            .onCopy((value: string) => {
              this.lastCopied = `第2页复制：${value}`;
            })
            .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
            .width('100%')

            SelectionContainer() {
              Column({ space: 10 }) {
                Text('第三页标题：晚间预报').fontSize(18).fontWeight(FontWeight.Bold)
                Text('晚间气温回落至 8 摄氏度左右，注意添衣保暖。').fontSize(16).lineHeight(24)
                Text('明日早晨局部有雾，驾车出行请保持车距。').fontSize(16).lineHeight(24)
              }.width('100%').padding(12)
            }
            .copyOption(CopyOptions.InApp)
            .onCopy((value: string) => {
              this.lastCopied = `第3页复制：${value}`;
            })
            .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
            .width('100%')
          }
          .indicator(true)
          .height(190)
          .onChange((index: number) => {
            this.pageIndex = index;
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
