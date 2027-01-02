import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例62：表格化行列文本的跨节点选中。
// 每个单元格为独立 Text，跨单元格选中时按行从左到右、逐行向下拼接。
interface TableRow {
  id: number;
  name: string;
  dept: string;
  no: string;
}

@Entry
@Component
struct SelectionTableTextPage {
  @State copyResult: string = '';

  private rows: TableRow[] = [
    { id: 1, name: '王强', dept: '框架研发部', no: 'A-1021' },
    { id: 2, name: '刘洋', dept: '测试技术部', no: 'A-1032' },
    { id: 3, name: '陈静', dept: '用户体验部', no: 'A-2043' }
  ];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '表格文本选中', subtitle: '跨单元格按行拼接' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方表格每格为独立 Text，跨单元格选中时按行从左到右拼接')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 8 }) {
              Row({ space: 8 }) {
                Text('姓名').fontSize(13).fontWeight(FontWeight.Medium)
                  .fontColor($r('sys.color.font_secondary')).layoutWeight(1)
                Text('部门').fontSize(13).fontWeight(FontWeight.Medium)
                  .fontColor($r('sys.color.font_secondary')).layoutWeight(2)
                Text('工号').fontSize(13).fontWeight(FontWeight.Medium)
                  .fontColor($r('sys.color.font_secondary')).layoutWeight(1)
              }.width('100%')
              ForEach(this.rows, (item: TableRow) => {
                Row({ space: 8 }) {
                  Text(item.name).fontSize(14).layoutWeight(1)
                  Text(item.dept).fontSize(14).layoutWeight(2)
                  Text(item.no).fontSize(14).layoutWeight(1)
                }
                .width('100%')
                .padding({ top: 6, bottom: 6 })
                .backgroundColor($r('sys.color.background_secondary'))
                .borderRadius(6)
              }, (item: TableRow) => `${item.id}`)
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
