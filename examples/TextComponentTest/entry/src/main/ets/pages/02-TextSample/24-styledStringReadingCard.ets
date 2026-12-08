// xxx.ets
// 属性字符串示例：综合场景——阅读专栏卡片。
// 本示例组合运用TextStyle（字体颜色、字号、粗细）、DecorationStyle（删除线）、
// LineHeightStyle（行高）、LetterSpacingStyle（字间距）、ParagraphStyle（对齐、缩进）、
// BaselineOffsetStyle（基线偏移）以及GestureStyle（点击事件），
// 模拟阅读专栏的推荐卡片排版效果。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_24_styledStringReadingCard {
  @State subscribeTip: string = '点击“订阅专栏”文字可切换订阅状态';
  @State subscribed: boolean = false;
  controller: TextController = new TextController();
  // 卡片头部：专栏名与作者
  headerString: MutableStyledString = new MutableStyledString('极客专栏 · 方舟开发之旅\n作者：终端软件开发部');
  // 卡片摘要：多段落正文
  bodyString: MutableStyledString = new MutableStyledString(
    '本期介绍方舟运行时的内存管理机制。\n' +
    '方舟运行时采用分代式垃圾回收策略，结合并发标记与增量整理技术，\n' +
    '在保证低停顿的同时维持了较高的分配吞吐量。');
  // 卡片尾部：价格与订阅入口
  footerString: MutableStyledString = new MutableStyledString('\n限时特价￥9.9 原价￥39.9 订阅专栏');

  aboutToAppear(): void {
    this.applyHeaderStyles();
    this.applyBodyStyles();
    this.applyFooterStyles();
    // 拼接三个部分
    this.headerString.appendStyledString(this.bodyString);
    this.headerString.appendStyledString(this.footerString);
    this.controller.setStyledString(this.headerString);
  }

  // 头部样式：专栏名加粗大字号+字间距，作者小字灰色
  private applyHeaderStyles(): void {
    this.headerString.setStyle({
      start: 0,
      length: 12,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.Bold, fontSize: LengthMetrics.vp(20) })
    });
    this.headerString.setStyle({
      start: 0,
      length: 12,
      styledKey: StyledStringKey.LETTER_SPACING,
      styledValue: new LetterSpacingStyle(LengthMetrics.vp(2))
    });
    this.headerString.setStyle({
      start: 14,
      length: 10,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Grey, fontSize: LengthMetrics.vp(13) })
    });
    this.headerString.setStyle({
      start: 14,
      length: 10,
      styledKey: StyledStringKey.BASELINE_OFFSET,
      styledValue: new BaselineOffsetStyle(LengthMetrics.vp(4))
    });
  }

  // 正文样式：首段缩进、两端对齐、28vp行高，关键词标红
  private applyBodyStyles(): void {
    this.bodyString.setStyle({
      start: 0,
      length: this.bodyString.length,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: new ParagraphStyle({
        textAlign: TextAlign.Justify,
        textIndent: LengthMetrics.vp(16)
      })
    });
    this.bodyString.setStyle({
      start: 0,
      length: this.bodyString.length,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(28))
    });
    let keywordStart = this.bodyString.getString(0, this.bodyString.length).indexOf('分代式垃圾回收');
    this.bodyString.setStyle({
      start: keywordStart,
      length: 7,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Red, fontWeight: FontWeight.Bold })
    });
  }

  // 尾部样式：特价格子加大、原价删除线、订阅入口绑定点击事件
  private applyFooterStyles(): void {
    let footerText = this.footerString.getString(0, this.footerString.length);
    let priceStart = footerText.indexOf('9.9');
    let originStart = footerText.indexOf('39.9');
    let subscribeStart = footerText.indexOf('订阅专栏');
    // 限时特价：金色加粗，价格字符基线上移突出
    this.footerString.setStyle({
      start: 1,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: '#FFA500', fontWeight: FontWeight.Bold })
    });
    this.footerString.setStyle({
      start: priceStart,
      length: 3,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontSize: LengthMetrics.vp(28), fontColor: '#FFA500' })
    });
    this.footerString.setStyle({
      start: priceStart,
      length: 3,
      styledKey: StyledStringKey.BASELINE_OFFSET,
      styledValue: new BaselineOffsetStyle(LengthMetrics.vp(6))
    });
    // 原价：灰色加删除线
    this.footerString.setStyle({
      start: originStart,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Grey, fontSize: LengthMetrics.vp(13) })
    });
    this.footerString.setStyle({
      start: originStart,
      length: 4,
      styledKey: StyledStringKey.DECORATION,
      styledValue: new DecorationStyle({ type: TextDecorationType.LineThrough, color: Color.Grey })
    });
    // 订阅专栏：绑定点击与长按手势
    this.footerString.setStyle({
      start: subscribeStart,
      length: 4,
      styledKey: StyledStringKey.GESTURE,
      styledValue: new GestureStyle({
        onClick: () => {
          this.subscribed = !this.subscribed;
          this.subscribeTip = this.subscribed ? '订阅成功，已加入我的专栏' : '已取消订阅';
          this.footerString.setStyle({
            start: subscribeStart,
            length: 4,
            styledKey: StyledStringKey.FONT,
            styledValue: new TextStyle({
              fontColor: this.subscribed ? Color.Green : Color.Blue,
              fontWeight: FontWeight.Bold
            })
          });
          this.controller.setStyledString(this.headerString);
        },
        onLongPress: () => {
          this.subscribeTip = '长按订阅入口，可查看订阅须知';
        }
      })
    });
    this.footerString.setStyle({
      start: subscribeStart,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Blue, fontWeight: FontWeight.Bold })
    });
  }

  build() {
    Column() {
      Text('综合场景：阅读专栏卡片')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.subscribeTip)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示组合样式的卡片
      Column() {
        Text(undefined, { controller: this.controller })
          .width(320)
          .padding(15)
          .borderWidth(1)
          .borderRadius(12)
          .borderColor('#F5DEB3')
          .backgroundColor('#FFFBF0')
      }
      .alignItems(HorizontalAlign.Start)
      .width('100%')
      .margin({ left: 10 })
    }
    .width('100%')
  }
}
