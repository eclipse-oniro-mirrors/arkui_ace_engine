import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例47：空文本与纯空格 Text 的拼接表现。
// 通过选中分段日志观察空串、纯空格文本在分段中的形态。
@Entry
@Component
struct BlankTextPage {
  @State selectedParts: string[] = [];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '空文本拼接表现', subtitle: '空串与纯空格分段' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方混入空串与纯空格 Text，选中后观察分段日志中的长度信息')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text('第一段正常文本，选中起点。').fontSize(16).width('100%')
              Text('').fontSize(16).width('100%')
              Text('   ').fontSize(16).width('100%')
              Text('第二段正常文本，中间夹有空段。').fontSize(16).width('100%')
              Text('第三段正常文本，选中终点。').fontSize(16).width('100%')
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text(`选中分段数量：${this.selectedParts.length}`).fontSize(14).fontWeight(FontWeight.Medium)
            if (this.selectedParts.length === 0) {
              Text('（暂无选中）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            } else {
              ForEach(this.selectedParts, (part: string, index: number) => {
                Text(`[${index + 1}] "${part}"（长度 ${part.length}）`).fontSize(13)
                  .fontColor($r('sys.color.font_secondary')).width('100%')
              }, (part: string, index: number) => `${index}-${part.length}`)
            }
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
