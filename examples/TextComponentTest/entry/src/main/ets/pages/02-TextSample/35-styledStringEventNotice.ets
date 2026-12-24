// xxx.ets
// 属性字符串示例：日程通知卡片。
// 综合运用TextStyle（字号、颜色、字重）、BaselineOffsetStyle（基线偏移）、
// LineHeightStyle（行高）、ParagraphStyle（对齐、段前间距）构建日程通知场景：
// 日期数字放大、时间标题加粗、地点与备注灰色小字、状态标签着色。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_35_styledStringEventNotice {
  @State joinTip: string = '点击“立即报名”文字切换报名状态';
  @State joined: boolean = false;
  controller: TextController = new TextController();
  // 通知头部：日期数字放大
  headString: MutableStyledString = new MutableStyledString('25 12月 周五\n');
  // 通知主体：日程标题与说明
  bodyString: MutableStyledString = new MutableStyledString('开源开发者沙龙\n', [
    {
      start: 0,
      length: 7,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.Bold, fontSize: LengthMetrics.vp(20) })
    }
  ]);
  detailString: MutableStyledString = new MutableStyledString('时间：19:30-21:00\n地点：市民中心三层报告厅\n备注：现场提供茶点，报名后凭码入场。');
  // 尾部：报名入口
  footerString: MutableStyledString = new MutableStyledString('\n立即报名');
  // “立即报名”在拼接后headString中的绝对偏移
  private joinStart: number = -1;

  aboutToAppear(): void {
    this.applyHeadStyles();
    this.applyDetailStyles();
    // 依次拼接三部分
    this.headString.appendStyledString(this.bodyString);
    this.headString.appendStyledString(this.detailString);
    this.headString.appendStyledString(this.footerString);
    // 拼接完成后基于headString的绝对偏移注册报名入口手势与样式
    this.applyFooterStyles();
    this.controller.setStyledString(this.headString);
  }

  // 头部样式：“25”放大偏移，其余小字灰色
  private applyHeadStyles(): void {
    this.headString.setStyle({
      start: 0,
      length: 2,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontSize: LengthMetrics.vp(40), fontWeight: FontWeight.Bold })
    });
    this.headString.setStyle({
      start: 0,
      length: 2,
      styledKey: StyledStringKey.BASELINE_OFFSET,
      styledValue: new BaselineOffsetStyle(LengthMetrics.vp(8))
    });
    this.headString.setStyle({
      start: 3,
      length: 5,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Grey, fontSize: LengthMetrics.vp(13) })
    });
    this.headString.setStyle({
      start: 0,
      length: 10,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: new ParagraphStyle({ textAlign: TextAlign.Center })
    });
  }

  // 主体样式：标题居中，说明部分行高26
  private applyDetailStyles(): void {
    this.bodyString.setStyle({
      start: 0,
      length: 8,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: new ParagraphStyle({ textAlign: TextAlign.Center, leadingMargin: LengthMetrics.vp(6) })
    });
    this.detailString.setStyle({
      start: 0,
      length: this.detailString.length,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(26))
    });
    this.detailString.setStyle({
      start: 20,
      length: 16,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Grey, fontSize: LengthMetrics.vp(13) })
    });
  }

  // 尾部样式：报名入口手势与文字颜色（注册在拼接后的headString绝对偏移上）
  private applyFooterStyles(): void {
    // 动态计算“立即报名”在headString中的绝对偏移，避免硬编码
    let content = this.headString.getString(0, this.headString.length);
    this.joinStart = content.indexOf('立即报名');
    if (this.joinStart < 0) {
      return;
    }
    this.headString.setStyle({
      start: this.joinStart,
      length: 4,
      styledKey: StyledStringKey.GESTURE,
      styledValue: new GestureStyle({
        onClick: () => {
          this.joined = !this.joined;
          this.joinTip = this.joined ? '报名成功，已添加到我的日程' : '已取消报名';
          // 状态变化后直接更新headString上的报名入口文字颜色并刷新绑定
          this.headString.setStyle({
            start: this.joinStart,
            length: 4,
            styledKey: StyledStringKey.FONT,
            styledValue: new TextStyle({
              fontColor: this.joined ? Color.Green : Color.Blue,
              fontWeight: FontWeight.Bold,
              fontSize: LengthMetrics.vp(18)
            })
          });
          this.controller.setStyledString(this.headString);
        },
        onLongPress: () => {
          this.joinTip = '长按报名入口，可查看活动详情';
        }
      })
    });
    this.headString.setStyle({
      start: this.joinStart,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Blue, fontWeight: FontWeight.Bold, fontSize: LengthMetrics.vp(18) })
    });
    // 报名入口所在段落居中并保留段前间距
    this.headString.setStyle({
      start: this.joinStart - 1,
      length: 5,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: new ParagraphStyle({ textAlign: TextAlign.Center, leadingMargin: LengthMetrics.vp(10) })
    });
  }

  build() {
    Column() {
      Text('日程通知卡片')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.joinTip)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示日程卡片
      Column() {
        Text(undefined, { controller: this.controller })
          .fontSize(15)
          .width(300)
          .padding(15)
          .borderWidth(1)
          .borderRadius(12)
          .borderColor('#87CEEB')
          .backgroundColor('#F0F9FF')
      }
      .alignItems(HorizontalAlign.Start)
      .width('100%')
      .margin({ left: 10 })
    }
    .width('100%')
  }
}
