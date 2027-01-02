import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例48：Flex 换行布局内的跨节点选中。
// 标签以流式换行排布，跨标签选中文本按视觉顺序拼接。
@Entry
@Component
struct SelectionInFlexPage {
  @State copyResult: string = '';

  private tagTexts: string[] = [
    '跨节点选中',
    '视觉顺序拼接',
    '自定义菜单',
    '复制校验',
    '控制器清除',
    '手柄颜色',
    '底板颜色',
    '拼接策略'
  ];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: 'Flex 换行选中', subtitle: '标签流式换行布局' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方标签使用 Flex Wrap 换行排布，跨标签选中时按行从左到右拼接')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Flex({
              wrap: FlexWrap.Wrap,
              justifyContent: FlexAlign.Start,
              alignContent: FlexAlign.Center
            }) {
              ForEach(this.tagTexts, (tag: string) => {
                Text(tag)
                  .fontSize(13)
                  .padding({ left: 10, right: 10, top: 6, bottom: 6 })
                  .backgroundColor($r('sys.color.background_secondary'))
                  .borderRadius(14)
                  .margin(4)
              }, (tag: string) => tag)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text('复制结果').fontSize(14).fontWeight(FontWeight.Medium)
            Text(this.copyResult.length === 0 ? '（暂无复制）' : this.copyResult)
              .fontSize(13).fontColor($r('sys.color.font_secondary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
