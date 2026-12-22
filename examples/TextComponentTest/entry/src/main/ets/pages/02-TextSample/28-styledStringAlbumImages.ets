// xxx.ets
// 属性字符串示例：ImageAttachment多图相册分享卡片。
// ImageAttachment可将图片附件附加到属性字符串，多个图片附件可与文字依次拼接，
// 每个附件可独立设置尺寸、对齐与填充模式，实现多图混排布局。
// 本示例构建一个相册分享卡片：顶部大图+两行文字说明，底部三张小图横向排列，
// 点击按钮可切换大图的填充模式。
import { image } from '@kit.ImageKit';
import { LengthMetrics } from '@kit.ArkUI';
import { hilog } from '@kit.PerformanceAnalysisKit';

@Entry
@Component
struct struct_02_TextSample_28_styledStringAlbumImages {
  @State fitMode: number = 0;
  @State fitText: string = '当前：Contain填充';
  imagePixelMap: image.PixelMap | undefined = undefined;
  controller: TextController = new TextController();
  // 相册卡片属性字符串
  albumString: MutableStyledString = new MutableStyledString('秋日徒步记录', [
    {
      start: 0,
      length: 6,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.Bold, fontSize: LengthMetrics.vp(22) })
    },
    {
      start: 0,
      length: 6,
      styledKey: StyledStringKey.LETTER_SPACING,
      styledValue: new LetterSpacingStyle(LengthMetrics.vp(2))
    }
  ]);

  async aboutToAppear() {
    hilog.info(0x0000, 'albumTag', 'aboutToAppear initial imagePixelMap');
    this.imagePixelMap = await this.getPixmapFromMedia($r('app.media.background'));
    if (this.imagePixelMap === undefined) {
      return;
    }
    this.buildAlbum();
  }

  private async getPixmapFromMedia(resource: Resource) {
    try {
      let uint8Array = await this.getUIContext().getHostContext()?.resourceManager?.getMediaContent(resource.id);
      let imageSource = image.createImageSource(uint8Array?.buffer?.slice(0, uint8Array?.buffer?.byteLength));
      let createPixelMap: image.PixelMap = await imageSource.createPixelMap({
        desiredPixelFormat: image.PixelMapFormat.RGBA_8888
      });
      await imageSource.release();
      return createPixelMap;
    } catch (error) {
      hilog.error(0x0000, 'albumTag', `Get Pixmap failed. error code: ${error.code}, error message: ${error.message}`);
    }
    return undefined;
  }

  // 拼接相册卡片：标题、大图、说明、三小图
  private buildAlbum(): void {
    if (this.imagePixelMap === undefined) {
      return;
    }
    let fit = this.fitMode === 1 ? ImageFit.Fill : (this.fitMode === 2 ? ImageFit.Cover : ImageFit.Contain);
    let card = new MutableStyledString('秋日徒步记录', [
      {
        start: 0,
        length: 6,
        styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({ fontWeight: FontWeight.Bold, fontSize: LengthMetrics.vp(22) })
      },
      {
        start: 0,
        length: 6,
        styledKey: StyledStringKey.PARAGRAPH_STYLE,
        styledValue: new ParagraphStyle({ textAlign: TextAlign.Center })
      }
    ]);
    // 换行 + 顶部大图
    card.appendStyledString(new MutableStyledString('\n'));
    card.appendStyledString(new MutableStyledString(new ImageAttachment({
      value: this.imagePixelMap,
      size: { width: 280, height: 120 },
      verticalAlign: ImageSpanAlignment.CENTER,
      objectFit: fit
    })));
    // 图片说明文字
    let caption = new MutableStyledString('\n图1 山谷晨雾  图2 林间小路  图3 落日余晖', [
      {
        start: 0,
        length: 25,
        styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({ fontColor: Color.Grey, fontSize: LengthMetrics.vp(12) })
      }
    ]);
    card.appendStyledString(caption);
    // 三张小图横向排列
    card.appendStyledString(new MutableStyledString('\n'));
    for (let i = 0; i < 3; i++) {
      card.appendStyledString(new MutableStyledString(' '));
      card.appendStyledString(new MutableStyledString(new ImageAttachment({
        value: this.imagePixelMap,
        size: { width: 85, height: 60 },
        verticalAlign: ImageSpanAlignment.BOTTOM,
        objectFit: ImageFit.Cover
      })));
    }
    this.albumString = card;
    this.controller.setStyledString(this.albumString);
  }

  // 切换大图填充模式并重建卡片
  private switchFit(mode: number, desc: string): void {
    this.fitMode = mode;
    this.fitText = '当前：' + desc + '填充';
    this.buildAlbum();
  }

  build() {
    Scroll() {
      Column() {
        Text('ImageAttachment多图相册卡片')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin(15)
        Text(this.fitText)
          .fontSize(14)
          .fontColor(Color.Grey)
          .margin({ bottom: 15 })
        // 显示相册卡片
        Column() {
          Text(undefined, { controller: this.controller })
            .width(330)
            .padding(12)
            .borderWidth(1)
            .borderRadius(12)
            .borderColor('#D2B48C')
            .backgroundColor('#FFF8F0')
        }
        .alignItems(HorizontalAlign.Start)
        .width('100%')
        .margin({ left: 10 })
        Divider().margin(10)
        Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
          Button('Contain')
            .margin(5)
            .backgroundColor(this.fitMode === 0 ? Color.Blue : Color.Gray)
            .onClick(() => {
              this.switchFit(0, 'Contain');
            })
          Button('Fill')
            .margin(5)
            .backgroundColor(this.fitMode === 1 ? Color.Blue : Color.Gray)
            .onClick(() => {
              this.switchFit(1, 'Fill');
            })
          Button('Cover')
            .margin(5)
            .backgroundColor(this.fitMode === 2 ? Color.Blue : Color.Gray)
            .onClick(() => {
              this.switchFit(2, 'Cover');
            })
        }
      }
      .width('100%')
    }
  }
}
