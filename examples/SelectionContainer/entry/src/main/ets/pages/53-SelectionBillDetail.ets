import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例53：账单明细场景的跨节点选中。
// 名称、金额、日期分属不同 Text，跨节点选中后拼接完整账目信息。
interface BillItem {
  id: number;
  name: string;
  amount: string;
  date: string;
}

@Entry
@Component
struct BillDetailPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  private bills: BillItem[] = [
    { id: 1, name: '房租', amount: '3200.00', date: '2026-01-01' },
    { id: 2, name: '水电燃气', amount: '246.80', date: '2026-01-01' },
    { id: 3, name: '通讯网络', amount: '99.00', date: '2026-01-02' },
    { id: 4, name: '日常餐饮', amount: '612.50', date: '2026-01-02' }
  ];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '账单明细选中', subtitle: '名称与金额行选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方账单每行由名称、金额、日期多个 Text 组成，可跨行连续选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              ForEach(this.bills, (item: BillItem) => {
                Column({ space: 4 }) {
                  Row({ space: 8 }) {
                    Text(item.name).fontSize(15).layoutWeight(1)
                    Text(`¥ ${item.amount}`).fontSize(15).fontWeight(FontWeight.Medium)
                  }.width('100%')
                  Text(`记账日期：${item.date}`).fontSize(12)
                    .fontColor($r('sys.color.font_secondary'))
                }.width('100%')
              }, (item: BillItem) => `${item.id}`)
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
