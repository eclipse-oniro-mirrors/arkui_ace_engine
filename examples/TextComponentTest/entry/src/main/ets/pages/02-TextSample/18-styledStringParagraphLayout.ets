// xxx.ets
// 属性字符串示例：ParagraphStyle综合段落排版。
// ParagraphStyle支持段落对齐方式textAlign、首行缩进textIndent、最大行数maxLines、
// 溢出处理overflow、断行方式wordBreak以及段前间距leadingMargin等参数。
// 本示例将新闻正文按段落应用不同组合：标题居中加粗、导语首行缩进、
// 正文常规排版、注释行数限制并省略，模拟文章整体排版效果。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_18_styledStringParagraphLayout {
  controller: TextController = new TextController();
  newsContent: string =
    '分布式软总线技术解析\n' +
    '软总线是分布式终端通信的核心底座，为设备间的发现、连接与协同提供统一能力。\n' +
    '通过软总线，多设备可以虚拟化为一个逻辑终端，实现跨设备的任务流转与数据共享，' +
    '开发者无需关注底层传输细节即可构建分布式应用。\n' +
    '附注：软总线支持Wi-Fi、蓝牙等多种通信介质的自适应切换，通信可靠性由传输层保障。';
  // 标题段落：居中对齐、行高48、加粗大字号
  titleStyle: ParagraphStyle = new ParagraphStyle({ textAlign: TextAlign.Center });
  // 导语段落：首行缩进16vp、两端对齐
  introStyle: ParagraphStyle = new ParagraphStyle({
    textAlign: TextAlign.Justify,
    textIndent: LengthMetrics.vp(16)
  });
  // 正文段落：段前间距10vp、两端对齐
  bodyStyle: ParagraphStyle = new ParagraphStyle({
    textAlign: TextAlign.Justify,
    leadingMargin: LengthMetrics.vp(10)
  });
  // 附注段落：最大2行、逐字符断行、超出省略
  noteStyle: ParagraphStyle = new ParagraphStyle({
    maxLines: 2,
    wordBreak: WordBreak.BREAK_ALL,
    overflow: TextOverflow.Ellipsis,
    leadingMargin: LengthMetrics.vp(6)
  });
  // 按段落区间应用组合样式
  newsStyledString: MutableStyledString = new MutableStyledString(this.newsContent, [
    {
      start: 0,
      length: 11,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: this.titleStyle
    },
    {
      start: 0,
      length: 11,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(48))
    },
    {
      start: 0,
      length: 11,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.Bold, fontSize: LengthMetrics.vp(22) })
    },
    {
      start: 12,
      length: 36,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: this.introStyle
    },
    {
      start: 12,
      length: 36,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(32))
    },
    {
      start: 49,
      length: 62,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: this.bodyStyle
    },
    {
      start: 49,
      length: 62,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(28))
    },
    {
      start: 111,
      length: 44,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: this.noteStyle
    },
    {
      start: 111,
      length: 44,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Grey, fontSize: LengthMetrics.vp(12) })
    }
  ]);

  aboutToAppear(): void {
    this.controller.setStyledString(this.newsStyledString);
  }

  build() {
    Column() {
      Text('ParagraphStyle综合段落排版')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text('标题居中、导语缩进、正文两端对齐、附注限2行省略')
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示文章属性字符串
      Text(undefined, { controller: this.controller })
        .width(320)
        .padding(10)
        .borderWidth(1)
        .borderColor(Color.LightGray)
        .borderRadius(8)
        .backgroundColor('#FEFEFE')
    }
    .width('100%')
  }
}
