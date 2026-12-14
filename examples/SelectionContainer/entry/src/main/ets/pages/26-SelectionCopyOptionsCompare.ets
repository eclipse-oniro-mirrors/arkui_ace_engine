import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例26：复制级别对比。
// 三个容器分别配置 None / InApp / LocalDevice，对比可复制行为。
@Entry
@Component
struct CopyOptionsComparePage {
  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '复制级别对比', subtitle: 'None / InApp / LocalDevice' })

      Scroll() {
        Column({ space: 12 }) {
          Text('三个容器配置不同 copyOption，选中后观察复制行为')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Column({ space: 6 }) {
            Text('None（不可复制）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('None 容器文本一').fontSize(16)
                Text('None 容器文本二').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.None)
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('InApp（应用内复制）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('InApp 容器文本一').fontSize(16)
                Text('InApp 容器文本二').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.InApp)
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')

          Column({ space: 6 }) {
            Text('LocalDevice（跨设备复制）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            SelectionContainer() {
              Column({ space: 6 }) {
                Text('LocalDevice 容器文本一').fontSize(16)
                Text('LocalDevice 容器文本二').fontSize(16)
              }.width('100%')
            }
            .copyOption(CopyOptions.LocalDevice)
            .border({ width: 1, color: $r('sys.color.comp_divider') })
            .borderRadius(8).padding(10).width('100%')
          }.width('100%')
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
