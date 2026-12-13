import { router } from '@kit.ArkUI';
import { SAMPLE_ENTRIES, SAMPLE_TAG } from '../common/SampleData';

// 示例工程首页：列出全部 SelectionContainer 示例入口，点击跳转到对应页面。
@Entry
@Component
struct Index {
  build() {
    Column({ space: 8 }) {
      Text('SelectionContainer 示例')
        .fontSize(22)
        .fontWeight(FontWeight.Bold)
        .fontColor($r('sys.color.font_primary'))
        .margin({ top: 16, bottom: 4 })

      Text('长按卡片内文本可跨多个 Text 组件进行连续选中')
        .fontSize(13)
        .fontColor($r('sys.color.font_secondary'))
        .margin({ bottom: 8 })

      Scroll() {
        List({ space: 8 }) {
          ForEach(SAMPLE_ENTRIES, (entry: typeof SAMPLE_ENTRIES[0]) => {
            ListItem() {
              this.sampleCard(entry)
            }
            .onClick(() => {
              router.pushUrl({ url: entry.route })
                .then(() => {
                  console.info(`${SAMPLE_TAG} navigate to ${entry.route}`);
                })
                .catch((err: Error) => {
                  console.error(`${SAMPLE_TAG} navigate failed: ${JSON.stringify(err)}`);
                });
            })
          }, (entry: typeof SAMPLE_ENTRIES[0]) => entry.route)
        }
        .padding(12)
      }
      .layoutWeight(1)
      .align(Alignment.Top)
    }
    .width('100%')
    .height('100%')
    .backgroundColor($r('sys.color.background_primary'))
  }

  @Builder
  sampleCard(entry: typeof SAMPLE_ENTRIES[0]) {
    Column({ space: 4 }) {
      Text(entry.title)
        .fontSize(16)
        .fontWeight(FontWeight.Medium)
        .fontColor($r('sys.color.font_primary'))
        .width('100%')
      Text(entry.summary)
        .fontSize(12)
        .fontColor($r('sys.color.font_secondary'))
        .width('100%')
    }
    .width('100%')
    .padding(14)
    .backgroundColor($r('sys.color.background_secondary'))
    .borderRadius(12)
  }
}
