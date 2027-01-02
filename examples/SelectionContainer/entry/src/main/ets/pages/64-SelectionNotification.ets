import { SelectionContainer } from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例64：通知中心场景的跨节点选中。
// 多条通知的标题、正文、时间戳可跨条目连续选中。
interface Notice {
  id: number;
  title: string;
  body: string;
  time: string;
}

@Entry
@Component
struct SelectionNotificationPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  private notices: Notice[] = [
    {
      id: 1,
      title: '系统升级通知',
      body: '今晚 23:00 至次日凌晨 2:00 进行系统升级，期间服务暂停。',
      time: '09:20'
    },
    {
      id: 2,
      title: '会议提醒',
      body: '下午 15:00 举行跨节点选中方案评审，请提前十分钟入会。',
      time: '10:05'
    },
    {
      id: 3,
      title: '版本发布公告',
      body: '新版本已发布，选中相关能力已同步更新，请查阅发布公告。',
      time: '11:42'
    }
  ];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '通知中心选中', subtitle: '多条通知跨条目选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('下方多条通知的标题、正文与时间戳均可跨条目连续选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              ForEach(this.notices, (item: Notice) => {
                Column({ space: 4 }) {
                  Row({ space: 8 }) {
                    Text(item.title).fontSize(15).fontWeight(FontWeight.Medium).layoutWeight(1)
                    Text(item.time).fontSize(12).fontColor($r('sys.color.font_secondary'))
                  }.width('100%')
                  Text(item.body).fontSize(14).lineHeight(21)
                    .fontColor($r('sys.color.font_secondary'))
                }
                .width('100%')
                .padding(10)
                .backgroundColor($r('sys.color.background_secondary'))
                .borderRadius(8)
              }, (item: Notice) => `${item.id}`)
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
