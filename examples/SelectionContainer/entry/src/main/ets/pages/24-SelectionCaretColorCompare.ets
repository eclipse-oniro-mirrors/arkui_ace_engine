import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例24：手柄颜色对比。
// 多个 SelectionContainer 配置不同 caretColor，对比选中手柄颜色差异。
@Entry
@Component
struct CaretColorComparePage {
  @State log: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '手柄颜色对比', subtitle: 'caretColor 多色方案' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方三个容器配置不同手柄颜色，选中文本对比效果')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Column({ space: 6 }) {
            Text('蓝色手柄（默认）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('蓝色手柄容器文本一').fontSize(16)
                Text('蓝色手柄容器文本二').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .caretColor('#007DFF')
            .selectedBackgroundColor('#33007DFF')
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('绿色手柄').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('绿色手柄容器文本一').fontSize(16)
                Text('绿色手柄容器文本二').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .caretColor('#00B42A')
            .selectedBackgroundColor('#3300B42A')
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('红色手柄').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('红色手柄容器文本一').fontSize(16)
                Text('红色手柄容器文本二').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .caretColor('#E84026')
            .selectedBackgroundColor('#33E84026')
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
