// xxx.ets
// 属性字符串示例：综合场景——社交动态卡片。
// 本示例综合运用TextStyle（@提及蓝字、话题橙字、时间灰字）、DecorationStyle（删除线）、
// ParagraphStyle（缩进、行高）、LetterSpacingStyle（标签间距）、GestureStyle（话题点击）
// 构建一条社交动态卡片：正文+话题标签+配图说明+互动提示。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_38_styledStringSocialPost {
  @State topicTip: string = '点击“开源计划”话题查看动态广场';
  controller: TextController = new TextController();
  // 动态正文
  postText: string = '周末参加了社区组织的编程马拉松，#开源计划# 进展顺利。@小舟 负责的界面模块已全部完成，十分高效。';
  postString: MutableStyledString = new MutableStyledString(this.postText);
  // 配图说明与时间
  captionString: MutableStyledString = new MutableStyledString('\n图：团队在活动现场合影，全程约6小时。');
  timeString: MutableStyledString = new MutableStyledString('\n今天 14:20 · 来自轻量客户端');
  // 被编辑过的旧文案（演示删除线）：拼接在末尾
  oldString: MutableStyledString = new MutableStyledString('\n原定下午茶取消', [
    {
      start: 1,
      length: 7,
      styledKey: StyledStringKey.DECORATION,
      styledValue: new DecorationStyle({ type: TextDecorationType.LineThrough, color: Color.Red })
    }
  ]);

  aboutToAppear(): void {
    this.applyPostStyles();
    this.applyCaptionStyles();
    this.applyTimeStyles();
    // 拼接正文、说明、时间与旧文案
    this.postString.appendStyledString(this.captionString);
    this.postString.appendStyledString(this.timeString);
    this.postString.appendStyledString(this.oldString);
    this.controller.setStyledString(this.postString);
  }

  // 正文样式：话题橙色、提及蓝字、正文段落缩进
  private applyPostStyles(): void {
    let topicStart = this.postText.indexOf('#开源计划#');
    let atStart = this.postText.indexOf('@小舟');
    // 话题标签：橙色加粗+点击手势
    this.postString.setStyle({
      start: topicStart,
      length: 6,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Orange, fontWeight: FontWeight.Bold })
    });
    this.postString.setStyle({
      start: topicStart,
      length: 6,
      styledKey: StyledStringKey.GESTURE,
      styledValue: new GestureStyle({
        onClick: () => {
          this.topicTip = '已进入“开源计划”话题广场';
        },
        onLongPress: () => {
          this.topicTip = '长按话题：复制或收藏该话题';
        }
      })
    });
    // @提及：蓝色加粗
    this.postString.setStyle({
      start: atStart,
      length: 3,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Blue, fontWeight: FontWeight.Bold })
    });
    // 正文段落：首行缩进8vp、行高30
    this.postString.setStyle({
      start: 0,
      length: this.postText.length,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: new ParagraphStyle({ textIndent: LengthMetrics.vp(8) })
    });
    this.postString.setStyle({
      start: 0,
      length: this.postText.length,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(30))
    });
  }

  // 配图说明：灰色小字+字间距
  private applyCaptionStyles(): void {
    this.captionString.setStyle({
      start: 1,
      length: 17,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Grey, fontSize: LengthMetrics.vp(13) })
    });
    this.captionString.setStyle({
      start: 1,
      length: 17,
      styledKey: StyledStringKey.LETTER_SPACING,
      styledValue: new LetterSpacingStyle(LengthMetrics.vp(1))
    });
  }

  // 时间行：浅灰小字
  private applyTimeStyles(): void {
    this.timeString.setStyle({
      start: 1,
      length: 16,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.LightGray, fontSize: LengthMetrics.vp(11) })
    });
  }

  build() {
    Column() {
      Text('综合场景：社交动态卡片')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.topicTip)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示动态卡片
      Column() {
        Text(undefined, { controller: this.controller })
          .fontSize(16)
          .width(320)
          .padding(15)
          .borderWidth(1)
          .borderRadius(12)
          .borderColor('#ADD8E6')
          .backgroundColor('#FAFCFF')
      }
      .alignItems(HorizontalAlign.Start)
      .width('100%')
      .margin({ left: 10 })
      Divider().margin(10)
      Text('卡片要点：话题橙色可点击、@提及蓝色、配图说明灰色带字间距、时间浅灰、旧文案红色删除线')
        .fontSize(12)
        .fontColor(Color.Grey)
        .width('90%')
        .textAlign(TextAlign.Center)
    }
    .width('100%')
  }
}
