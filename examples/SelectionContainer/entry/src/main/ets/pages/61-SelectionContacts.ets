import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例61：通讯录条目的跨节点选中。
// 姓名、公司、电话、邮箱分属不同 Text，跨条目选中后拼接完整联系人信息。
interface Contact {
  id: number;
  name: string;
  company: string;
  phone: string;
  email: string;
}

@Entry
@Component
struct SelectionContactsPage {
  @State copyResult: string = '';

  private contacts: Contact[] = [
    {
      id: 1,
      name: '张伟',
      company: '远航软件开发部',
      phone: '138-0022-1036',
      email: 'zhangwei@example.com'
    },
    {
      id: 2,
      name: '李娜',
      company: '星辰设计工作室',
      phone: '139-5566-2048',
      email: 'lina@example.com'
    }
  ];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '通讯录条目选中', subtitle: '联系人字段跨节点选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方联系人卡片包含姓名、公司、电话、邮箱多个 Text，可跨卡片连续选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              ForEach(this.contacts, (item: Contact) => {
                Column({ space: 4 }) {
                  Row({ space: 8 }) {
                    Text('姓名').fontSize(13).fontColor($r('sys.color.font_secondary')).width(40)
                    Text(item.name).fontSize(15).fontWeight(FontWeight.Medium).layoutWeight(1)
                  }.width('100%')
                  Row({ space: 8 }) {
                    Text('公司').fontSize(13).fontColor($r('sys.color.font_secondary')).width(40)
                    Text(item.company).fontSize(14).layoutWeight(1)
                  }.width('100%')
                  Row({ space: 8 }) {
                    Text('电话').fontSize(13).fontColor($r('sys.color.font_secondary')).width(40)
                    Text(item.phone).fontSize(14).layoutWeight(1)
                  }.width('100%')
                  Row({ space: 8 }) {
                    Text('邮箱').fontSize(13).fontColor($r('sys.color.font_secondary')).width(40)
                    Text(item.email).fontSize(14).layoutWeight(1)
                  }.width('100%')
                }
                .width('100%')
                .padding(10)
                .backgroundColor($r('sys.color.background_secondary'))
                .borderRadius(8)
              }, (item: Contact) => `${item.id}`)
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
