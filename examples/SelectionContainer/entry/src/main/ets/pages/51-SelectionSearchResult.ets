import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例51：搜索结果场景的跨节点选中。
// 多张结果卡片内的标题、摘要、来源文本可跨卡片连续选中。
interface SearchItem {
  id: number;
  title: string;
  snippet: string;
  source: string;
}

@Entry
@Component
struct SearchResultPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  private results: SearchItem[] = [
    {
      id: 1,
      title: '跨节点选中文本 - 特性说明',
      snippet: 'SelectionContainer 支持跨多个 Text 组件进行连续选中，并按视觉顺序拼接。',
      source: '官方文档 · 3 天前'
    },
    {
      id: 2,
      title: '自定义选择菜单实践',
      snippet: '通过 bindSelectionMenu 可以完全自定义选择菜单的内容与行为。',
      source: '开发者社区 · 1 周前'
    },
    {
      id: 3,
      title: '复制拦截与校验',
      snippet: 'onWillCopy 返回 false 可以阻止本次复制并记录拦截原因。',
      source: '技术博客 · 2 周前'
    }
  ];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '搜索结果选中', subtitle: '结果卡片跨项选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方搜索结果卡片中的标题、摘要、来源均可跨卡片连续选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              ForEach(this.results, (item: SearchItem) => {
                Column({ space: 4 }) {
                  Text(item.title).fontSize(16).fontWeight(FontWeight.Medium)
                  Text(item.snippet).fontSize(14).lineHeight(21)
                    .fontColor($r('sys.color.font_secondary'))
                  Text(item.source).fontSize(12).fontColor($r('sys.color.font_secondary'))
                }
                .width('100%')
                .padding(10)
                .backgroundColor($r('sys.color.background_secondary'))
                .borderRadius(8)
              }, (item: SearchItem) => `${item.id}`)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text(`选中分段数量：${this.selectedParts.length}`).fontSize(14).fontWeight(FontWeight.Medium)
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.copyResult.length === 0 ? '复制结果：无' : `复制结果：${this.copyResult}`)
              .fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
