// xxx.ets
// 属性字符串示例：CustomSpan自定义绘制标签徽章。
// CustomSpan提供了将自定义内容嵌入属性字符串的能力，通过onMeasure返回自定义内容的
// 宽高参与文本布局，通过onDraw使用ArkGraphics2D的canvas绘制自定义图形。
// 本示例绘制带圆角背景的热销/新上架标签徽章，并嵌入到商品描述文本中实现混排。
import { drawing } from '@kit.ArkGraphics2D';

// 自定义徽章Span：绘制圆角矩形背景与标签文字
class BadgeSpan extends CustomSpan {
  constructor(text: string, bgColor: drawing.Color, textColor: drawing.Color) {
    super();
    this.text = text;
    this.bgColor = bgColor;
    this.textColor = textColor;
  }

  // 自定义测算：宽度按文字数量估算，高度固定20
  onMeasure(measureInfo: CustomSpanMeasureInfo): CustomSpanMetrics {
    return { width: this.text.length * 16 + 16, height: 20 };
  }

  // 自定义绘制：先绘制圆角背景，再绘制居中文字
  onDraw(context: DrawContext, options: CustomSpanDrawInfo) {
    let canvas = context.canvas;
    let width = this.text.length * 16 + 16;
    let height = 20;
    let top = (options.lineTop + options.lineBottom) / 2 - height / 2;
    // 绘制圆角矩形背景
    let brush = new drawing.Brush();
    brush.setColor(this.bgColor);
    canvas.attachBrush(brush);
    let rect: drawing.Rect = { left: options.x, top: top, right: options.x + width, bottom: top + height };
    let roundRect = new drawing.RoundRect(rect, height / 2, height / 2);
    canvas.drawRoundRect(roundRect);
    // 绘制标签文字
    brush.setColor(this.textColor);
    canvas.attachBrush(brush);
    let font = new drawing.Font();
    font.setSize(14);
    let textBlob = drawing.TextBlob.makeFromString(this.text, font, drawing.TextEncoding.TEXT_ENCODING_UTF8);
    canvas.drawTextBlob(textBlob, options.x + 8, top + height - 5);
    canvas.detachBrush();
  }

  public text: string = '';
  public bgColor: drawing.Color = { alpha: 255, red: 255, green: 77, blue: 79 };
  public textColor: drawing.Color = { alpha: 255, red: 255, green: 255, blue: 255 };
}

@Entry
@Component
struct struct_02_TextSample_19_styledStringCustomSpanBadge {
  controller: TextController = new TextController();

  aboutToAppear(): void {
    // 红色“热销”徽章
    let hotBadge = new BadgeSpan('热销', { alpha: 255, red: 250, green: 81, blue: 81 },
      { alpha: 255, red: 255, green: 255, blue: 255 });
    // 蓝色“新上架”徽章
    let newBadge = new BadgeSpan('新上架', { alpha: 255, red: 0, green: 160, blue: 233 },
      { alpha: 255, red: 255, green: 255, blue: 255 });
    // 金色“限量”徽章
    let limitBadge = new BadgeSpan('限量', { alpha: 255, red: 212, green: 160, blue: 23 },
      { alpha: 255, red: 255, green: 255, blue: 255 });
    // 将徽章与商品文案拼接为图文混排的属性字符串
    let leadText = new MutableStyledString('鸿蒙智能手表');
    leadText.insertStyledString(leadText.length, new StyledString(hotBadge));
    let tailText = new MutableStyledString('支持多设备协同，续航可达14天');
    tailText.insertStyledString(tailText.length, new StyledString(newBadge));
    let endText = new MutableStyledString('现已开售');
    endText.insertStyledString(0, new StyledString(limitBadge));
    leadText.appendStyledString(tailText);
    leadText.appendStyledString(endText);
    leadText.appendStyledString(new MutableStyledString('。'));
    this.controller.setStyledString(leadText);
  }

  build() {
    Column() {
      Text('CustomSpan自定义标签徽章')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text('徽章随文本排版换行，绘制圆角背景与标签文字')
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示含徽章的属性字符串
      Text(undefined, { controller: this.controller })
        .fontSize(18)
        .padding(10)
        .borderWidth(1)
        .borderColor(Color.LightGray)
        .borderRadius(8)
        .width(320)
    }
    .width('100%')
  }
}
