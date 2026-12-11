import { router } from '@kit.ArkUI';

// 通用页面顶部标题栏，带返回按钮与副标题说明。
@Component
export struct SampleTitleBar {
  @Prop title: string;
  @Prop subtitle: string = '';

  build() {
    Row({ space: 8 }) {
      Text('‹')
        .fontSize(24)
        .fontColor($r('sys.color.font_primary'))
        .onClick(() => {
          router.back();
        })
        .padding({ left: 4, right: 4 })
      Column({ space: 2 }) {
        Text(this.title)
          .fontSize(18)
          .fontWeight(FontWeight.Medium)
          .fontColor($r('sys.color.font_primary'))
          .maxLines(1)
          .textOverflow({ overflow: TextOverflow.Ellipsis })
        if (this.subtitle.length > 0) {
          Text(this.subtitle)
            .fontSize(12)
            .fontColor($r('sys.color.font_secondary'))
            .maxLines(1)
            .textOverflow({ overflow: TextOverflow.Ellipsis })
        }
      }
      .alignItems(HorizontalAlign.Start)
      .layoutWeight(1)
    }
    .width('100%')
    .height(52)
    .padding({ left: 12, right: 12 })
    .backgroundColor($r('sys.color.background_secondary'))
  }
}
