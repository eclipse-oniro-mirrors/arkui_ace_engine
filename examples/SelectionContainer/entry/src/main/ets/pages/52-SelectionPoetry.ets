import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例52：诗词排版场景。
// 居中短句排版配合 DIRECT 拼接，复制结果不含换行，适合短句内容。
@Entry
@Component
struct PoetryPage {
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '诗词排版选中', subtitle: '居中短句 DIRECT 拼接' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方诗词居中排版，textJoinStyle 为 DIRECT，复制结果各句之间不插入换行')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 8 }) {
              Text('静夜思').fontSize(20).fontWeight(FontWeight.Bold)
                .textAlign(TextAlign.Center).width('100%')
              Text('唐 · 李白').fontSize(13).fontColor($r('sys.color.font_secondary'))
                .textAlign(TextAlign.Center).width('100%')
              Text('床前明月光，').fontSize(17).textAlign(TextAlign.Center).width('100%')
              Text('疑是地上霜。').fontSize(17).textAlign(TextAlign.Center).width('100%')
              Text('举头望明月，').fontSize(17).textAlign(TextAlign.Center).width('100%')
              Text('低头思故乡。').fontSize(17).textAlign(TextAlign.Center).width('100%')
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.DIRECT)
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text('复制结果（无换行拼接）').fontSize(14).fontWeight(FontWeight.Medium)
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
