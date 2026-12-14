import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例14：onWillCopy 返回 false 阻止本次跨节点复制。
// 返回 false 时不触发 onCopy，但不影响各 Text 子组件已独立处理的复制事件。
@Entry
@Component
struct CopyInterceptPage {
  @State allowCopy: boolean = true;
  @State selectedParts: string[] = [];
  @State copyResult: string = '';
  @State log: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '复制拦截校验', subtitle: 'onWillCopy 返回 false 阻止复制' })

      Scroll() {
        Column({ space: 12 }) {
          Text('关闭"允许复制"后，onWillCopy 返回 false 将阻止跨节点复制')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          Row({ space: 8 }) {
            Text('允许复制').fontSize(13).fontColor($r('sys.color.font_secondary'))
            Toggle({ type: ToggleType.Switch, isOn: this.allowCopy })
              .onChange((on: boolean) => {
                this.allowCopy = on;
                this.log = on ? '已开启复制' : '已禁止复制，onWillCopy 返回 false';
              })
          }

          SelectionContainer() {
            Column({ space: 10 }) {
              Text(SAMPLE_PARAGRAPHS[0]).fontSize(18).lineHeight(26)
              Text(SAMPLE_PARAGRAPHS[2]).fontSize(18).lineHeight(26)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onWillCopy((value: string) => {
            if (this.allowCopy) {
              this.log = `onWillCopy 返回 true，允许复制`;
              return true;
            } else {
              this.log = `onWillCopy 返回 false，阻止复制`;
              return false;
            }
          })
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10).padding(12).width('100%')

          Column({ space: 6 }) {
            Text('选中分段').fontSize(14).fontWeight(FontWeight.Medium)
            if (this.selectedParts.length === 0) {
              Text('（暂无选中）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            } else {
              ForEach(this.selectedParts, (part: string, index: number) => {
                Text(`[${index + 1}] ${part}`).fontSize(13)
                  .fontColor($r('sys.color.font_secondary')).width('100%')
              }, (part: string, index: number) => `${index}-${part}`)
            }
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.copyResult.length === 0 ? '复制结果：无' : `复制结果：${this.copyResult}`)
              .fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
            if (this.log.length > 0) {
              Text(this.log).fontSize(13).fontColor($r('sys.color.font_secondary')).width('100%')
            }
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
