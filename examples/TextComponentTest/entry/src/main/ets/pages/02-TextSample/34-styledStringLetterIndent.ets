// xxx.ets
// 属性字符串示例：ParagraphStyle书信排版。
// 通过ParagraphStyle的textAlign（对齐方式）与textIndent（首行缩进），
// 可实现传统书信的排版格式：称呼顶格、正文每段首行缩进、落款右对齐。
// 本示例以一封书信为载体展示段落样式的组合应用。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_34_styledStringLetterIndent {
  controller: TextController = new TextController();
  // 书信全文
  letterText: string =
    '见字如面：\n' +
    '展信安好。近来工作繁忙，望你按时休息，注意身体。\n' +
    '家中一切安好，父母身体硬朗，你不必挂念。秋深露重，记得添衣。\n' +
    '顺祝冬安。\n' +
    '友人敬上 12月18日';
  // 称呼段落：顶格、行高36
  salutationStyle: ParagraphStyle = new ParagraphStyle({
    textAlign: TextAlign.Start,
    leadingMargin: LengthMetrics.vp(4)
  });
  // 正文段落：首行缩进32vp、两端对齐、段前间距4vp
  bodyParaStyle: ParagraphStyle = new ParagraphStyle({
    textAlign: TextAlign.Justify,
    textIndent: LengthMetrics.vp(32),
    leadingMargin: LengthMetrics.vp(4)
  });
  // 祝福语段落：首行缩进32vp
  wishStyle: ParagraphStyle = new ParagraphStyle({
    textAlign: TextAlign.Start,
    textIndent: LengthMetrics.vp(32),
    leadingMargin: LengthMetrics.vp(4)
  });
  // 落款段落：右对齐、行高28
  signatureStyle: ParagraphStyle = new ParagraphStyle({
    textAlign: TextAlign.End,
    leadingMargin: LengthMetrics.vp(8)
  });
  // 应用段落样式的书信属性字符串
  letterString: MutableStyledString = new MutableStyledString(this.letterText, [
    {
      // “见字如面”：顶格加粗
      start: 0,
      length: 5,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: this.salutationStyle
    },
    {
      start: 0,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.Bold })
    },
    {
      start: 0,
      length: 5,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(36))
    },
    {
      // 第一段正文：缩进+两端对齐
      start: 6,
      length: 22,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: this.bodyParaStyle
    },
    {
      start: 6,
      length: 22,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(30))
    },
    {
      // 第二段正文：缩进+两端对齐
      start: 31,
      length: 30,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: this.bodyParaStyle
    },
    {
      start: 31,
      length: 30,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(30))
    },
    {
      // “顺祝冬安”：祝福语缩进
      start: 62,
      length: 5,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: this.wishStyle
    },
    {
      start: 62,
      length: 5,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(28))
    },
    {
      // 落款：右对齐灰色小字
      start: 68,
      length: 11,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: this.signatureStyle
    },
    {
      start: 68,
      length: 11,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Grey, fontSize: LengthMetrics.vp(13) })
    },
    {
      start: 68,
      length: 11,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(24))
    }
  ]);

  aboutToAppear(): void {
    this.controller.setStyledString(this.letterString);
  }

  build() {
    Column() {
      Text('ParagraphStyle书信排版')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text('称呼顶格、正文缩进、落款右对齐的传统书信格式')
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示书信
      Text(undefined, { controller: this.controller })
        .fontSize(16)
        .width(300)
        .padding(16)
        .borderWidth(1)
        .borderRadius(4)
        .borderColor('#DEB887')
        .backgroundColor('#FFFBF2')
    }
    .width('100%')
  }
}
