// xxx.ets
// 属性字符串示例：ImageAttachment聊天图文消息。
// ImageAttachment用于将图片附加到属性字符串中，支持指定图片尺寸size、
// 垂直对齐方式verticalAlign（基线对齐BASELINE/居中CENTER/顶部对齐TOP等）、
// 填充模式objectFit等参数。
// 本示例在聊天消息场景中混排图片与文字，并支持切换图片对齐方式。
import { image } from '@kit.ImageKit';
import { hilog } from '@kit.PerformanceAnalysisKit';

@Entry
@Component
struct struct_02_TextSample_20_styledStringChatImage {
  @State alignMode: number = 0;
  @State fitMode: number = 0;
  @State alignText: string = '当前：基线对齐，Contain填充';
  imagePixelMap: image.PixelMap | undefined = undefined;
  controller: TextController = new TextController();
  // 聊天消息属性字符串：图片前后拼接文字
  chatString: MutableStyledString = new MutableStyledString('周末登山的照片：');

  async aboutToAppear() {
    hilog.info(0x0000, 'chatTag', 'aboutToAppear initial imagePixelMap');
    this.imagePixelMap = await this.getPixmapFromMedia($r('app.media.foreground'));
    if (this.imagePixelMap !== undefined) {
      // 在文字后附加图片附件，再拼接后置文字
      let imageString = new MutableStyledString(new ImageAttachment({
        value: this.imagePixelMap,
        size: { width: 60, height: 60 },
        verticalAlign: ImageSpanAlignment.BASELINE,
        objectFit: ImageFit.Contain
      }));
      this.chatString.appendStyledString(imageString);
      this.chatString.appendStyledString(new MutableStyledString(' 拍摄于南山之巅，风景非常好。'));
      // 消息文字附加下划线装饰
      this.chatString.setStyle({
        start: 0,
        length: 7,
        styledKey: StyledStringKey.DECORATION,
        styledValue: new DecorationStyle({ type: TextDecorationType.Underline, color: Color.Grey })
      });
      this.controller.setStyledString(this.chatString);
    }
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
      hilog.error(0x0000, 'chatTag', `Get Pixmap failed. error code: ${error.code}, error message: ${error.message}`);
    }
    return undefined;
  }

  // 切换图片垂直对齐或填充模式并重建消息
  private rebuildMessage(align: ImageSpanAlignment, fit: ImageFit): void {
    if (this.imagePixelMap === undefined) {
      return;
    }
    this.alignText = '当前：' + this.alignDesc() + '，' + this.fitDesc() + '填充';
    let message = new MutableStyledString('周末登山的照片：');
    let imageString = new MutableStyledString(new ImageAttachment({
      value: this.imagePixelMap,
      size: { width: 60, height: 60 },
      verticalAlign: align,
      objectFit: fit
    }));
    message.appendStyledString(imageString);
    message.appendStyledString(new MutableStyledString(' 拍摄于南山之巅，风景非常好。'));
    message.setStyle({
      start: 0,
      length: 7,
      styledKey: StyledStringKey.DECORATION,
      styledValue: new DecorationStyle({ type: TextDecorationType.Underline, color: Color.Grey })
    });
    this.chatString = message;
    this.controller.setStyledString(this.chatString);
  }

  // 对齐方式描述
  private alignDesc(): string {
    if (this.alignMode === 1) {
      return '居中对齐';
    }
    if (this.alignMode === 2) {
      return '顶部对齐';
    }
    if (this.alignMode === 3) {
      return '底部对齐';
    }
    return '基线对齐';
  }

  // 填充模式描述
  private fitDesc(): string {
    if (this.fitMode === 1) {
      return 'Fill';
    }
    if (this.fitMode === 2) {
      return 'Cover';
    }
    return 'Contain';
  }

  build() {
    Column() {
      Text('ImageAttachment聊天图文消息')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.alignText)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 模拟聊天气泡
      Column() {
        Text(undefined, { controller: this.controller })
          .fontSize(16)
          .padding(10)
          .backgroundColor('#DDEBFF')
          .borderRadius(10)
          .width(300)
      }
      .alignItems(HorizontalAlign.Start)
      .width('100%')
      .margin({ left: 10 })
      Divider().margin(10)
      Text('图片填充模式切换：')
        .fontSize(14)
        .width('100%')
        .margin({ left: 10 })
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Start }) {
        Button('Contain')
          .margin(5)
          .backgroundColor(this.fitMode === 0 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.fitMode = 0;
            this.rebuildMessage(this.currentAlign(), ImageFit.Contain);
          })
        Button('Fill')
          .margin(5)
          .backgroundColor(this.fitMode === 1 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.fitMode = 1;
            this.rebuildMessage(this.currentAlign(), ImageFit.Fill);
          })
        Button('Cover')
          .margin(5)
          .backgroundColor(this.fitMode === 2 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.fitMode = 2;
            this.rebuildMessage(this.currentAlign(), ImageFit.Cover);
          })
      }
      .width('100%')
      Divider().margin(10)
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
        Button('基线对齐')
          .margin(5)
          .backgroundColor(this.alignMode === 0 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.alignMode = 0;
            this.rebuildMessage(ImageSpanAlignment.BASELINE, this.currentFit());
          })
        Button('居中对齐')
          .margin(5)
          .backgroundColor(this.alignMode === 1 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.alignMode = 1;
            this.rebuildMessage(ImageSpanAlignment.CENTER, this.currentFit());
          })
        Button('顶部对齐')
          .margin(5)
          .backgroundColor(this.alignMode === 2 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.alignMode = 2;
            this.rebuildMessage(ImageSpanAlignment.TOP, this.currentFit());
          })
        Button('底部对齐')
          .margin(5)
          .backgroundColor(this.alignMode === 3 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.alignMode = 3;
            this.rebuildMessage(ImageSpanAlignment.BOTTOM, this.currentFit());
          })
      }
    }
    .width('100%')
  }

  // 当前垂直对齐方式
  private currentAlign(): ImageSpanAlignment {
    if (this.alignMode === 1) {
      return ImageSpanAlignment.CENTER;
    }
    if (this.alignMode === 2) {
      return ImageSpanAlignment.TOP;
    }
    if (this.alignMode === 3) {
      return ImageSpanAlignment.BOTTOM;
    }
    return ImageSpanAlignment.BASELINE;
  }

  // 当前填充模式
  private currentFit(): ImageFit {
    if (this.fitMode === 1) {
      return ImageFit.Fill;
    }
    if (this.fitMode === 2) {
      return ImageFit.Cover;
    }
    return ImageFit.Contain;
  }
}
