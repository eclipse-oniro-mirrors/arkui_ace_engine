import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例31：选中底板颜色对比。
// 两个容器配置不同 selectedBackgroundColor，对比选中高亮区域颜色差异。
@Entry
@Component
struct SelectedBgComparePage {
  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '选中底板颜色对比', subtitle: 'selectedBackgroundColor' })

      Scroll() {
        Column({ space: 12 }) {
          Text('选中下方文本，对比不同底板颜色的高亮效果')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Column({ space: 6 }) {
            Text('蓝色底板（20%不透明度）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('蓝色底板文本一').fontSize(16)
                Text('蓝色底板文本二').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .caretColor('#007DFF')
            .selectedBackgroundColor('#33007DFF')
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('橙色底板（30%不透明度）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('橙色底板文本一').fontSize(16)
                Text('橙色底板文本二').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .caretColor('#FF8800')
            .selectedBackgroundColor('#4DFF8800')
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('绿色底板（15%不透明度）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('绿色底板文本一').fontSize(16)
                Text('绿色底板文本二').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .caretColor('#00B42A')
            .selectedBackgroundColor('#2600B42A')
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
