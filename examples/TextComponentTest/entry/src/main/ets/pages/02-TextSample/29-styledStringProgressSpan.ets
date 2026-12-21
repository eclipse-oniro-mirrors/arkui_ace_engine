// xxx.ets
// 属性字符串示例：CustomSpan动态进度条绘制。
// CustomSpan通过onMeasure参与布局测算、onDraw绘制自定义内容。
// 当自定义内容需要变化时，修改内部状态后刷新Text组件即可触发重新绘制。
// 本示例在属性字符串中嵌入一个圆角进度条Span，通过滑杆与按钮驱动进度值变化，
// 并实时绘制进度条与百分比文字。
import { drawing } from '@kit.ArkGraphics2D';

// 自定义进度条Span：绘制圆角背景槽与前景进度及百分比
class ProgressSpan extends CustomSpan {
  constructor(percent: number, totalWidth: number) {
    super();
    this.percent = percent;
    this.totalWidth = totalWidth;
  }

  // 自定义测算：进度条总宽度与固定高度
  onMeasure(measureInfo: CustomSpanMeasureInfo): CustomSpanMetrics {
    return { width: this.totalWidth, height: 24 };
  }

  // 自定义绘制：背景槽 + 前景进度 + 百分比文字
  onDraw(context: DrawContext, options: CustomSpanDrawInfo) {
    let canvas = context.canvas;
    let height = 24;
    let top = (options.lineTop + options.lineBottom) / 2 - height / 2;
    // 绘制灰色圆角背景槽
    let trackRect: drawing.Rect = {
      left: options.x,
      top: top,
      right: options.x + this.totalWidth,
      bottom: top + height
    };
    let trackBrush = new drawing.Brush();
    trackBrush.setColor({ alpha: 255, red: 220, green: 220, blue: 220 });
    canvas.attachBrush(trackBrush);
    let trackRound = new drawing.RoundRect(trackRect, height / 2, height / 2);
    canvas.drawRoundRect(trackRound);
    // 按百分比绘制蓝色圆角前景
    let progressWidth = this.totalWidth * this.percent / 100;
    if (progressWidth > 0) {
      let fillRect: drawing.Rect = {
        left: options.x,
        top: top,
        right: options.x + progressWidth,
        bottom: top + height
      };
      let fillBrush = new drawing.Brush();
      fillBrush.setColor({ alpha: 255, red: 22, green: 119, blue: 255 });
      canvas.attachBrush(fillBrush);
      let minRadius = Math.min(progressWidth, height) / 2;
      let fillRound = new drawing.RoundRect(fillRect, minRadius, minRadius);
      canvas.drawRoundRect(fillRound);
      canvas.detachBrush();
    }
    // 绘制百分比文字
    let textBrush = new drawing.Brush();
    textBrush.setColor({ alpha: 255, red: 255, green: 255, blue: 255 });
    canvas.attachBrush(textBrush);
    let font = new drawing.Font();
    font.setSize(13);
    let label = this.percent + '%';
    let textBlob = drawing.TextBlob.makeFromString(label, font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
    canvas.drawTextBlob(textBlob, options.x + this.totalWidth / 2 - 18, top + height - 6);
    canvas.detachBrush();
  }

  public percent: number = 0;
  public totalWidth: number = 160;
}

@Entry
@Component
struct struct_02_TextSample_29_styledStringProgressSpan {
  @State percent: number = 30;
  controller: TextController = new TextController();
  // 任务下载描述文本，进度条Span插入其中
  progressString: MutableStyledString = new MutableStyledString('');

  // 重建含进度条的属性字符串并绑定
  private rebuildProgress(): void {
    let card = new MutableStyledString('正在同步云端数据…\n');
    card.appendStyledString(new MutableStyledString(' '));
    card.appendStyledString(new StyledString(new ProgressSpan(this.percent, 160)));
    card.appendStyledString(new MutableStyledString('\n同步完成后可离线查看文档内容。'));
    this.progressString = card;
    this.controller.setStyledString(this.progressString);
  }

  aboutToAppear(): void {
    this.rebuildProgress();
  }

  build() {
    Column() {
      Text('CustomSpan动态进度条绘制')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text('通过滑杆或按钮驱动进度变化，进度条随刷新重新绘制')
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示含进度条的属性字符串
      Text(undefined, { controller: this.controller })
        .fontSize(16)
        .width(300)
        .padding(12)
        .borderWidth(1)
        .borderRadius(10)
        .borderColor(Color.LightGray)
        .backgroundColor('#F5F7FA')
      Divider().margin(10)
      Text('当前进度：' + this.percent + '%')
        .fontSize(14)
        .margin(5)
      Slider({ value: this.percent, min: 0, max: 100, step: 1 })
        .width('80%')
        .onChange((value: number) => {
          this.percent = value;
          this.rebuildProgress();
        })
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
        Button('完成25%')
          .margin(5)
          .onClick(() => {
            this.percent = 25;
            this.rebuildProgress();
          })
        Button('完成60%')
          .margin(5)
          .onClick(() => {
            this.percent = 60;
            this.rebuildProgress();
          })
        Button('重置0%')
          .margin(5)
          .backgroundColor(Color.Orange)
          .onClick(() => {
            this.percent = 0;
            this.rebuildProgress();
          })
      }
    }
    .width('100%')
  }
}
