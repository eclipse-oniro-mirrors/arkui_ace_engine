// xxx.ets
// 属性字符串示例：LetterSpacingStyle字符间距设计。
// LetterSpacingStyle用于设置字符间距，正值增大间距，负值缩小间距，
// 常用于标题、标语等大字号文本的排版设计。
// 本示例分别对标题与标语应用不同字符间距，并通过滑杆动态调节标语间距。
import { LengthMetrics, LengthUnit } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_17_styledStringLetterSpacingScene {
  @State spacingValue: number = 10;
  controller: TextController = new TextController();
  controller2: TextController = new TextController();
  // 标题：8vp字间距，配合加粗大字号
  titleString: MutableStyledString = new MutableStyledString('山河远阔 人间烟火', [
    {
      start: 0,
      length: 9,
      styledKey: StyledStringKey.LETTER_SPACING,
      styledValue: new LetterSpacingStyle(LengthMetrics.vp(8))
    },
    {
      start: 0,
      length: 9,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.Bold, fontSize: LengthMetrics.vp(26) })
    }
  ]);
  // 标语：字间距动态可调
  sloganString: MutableStyledString = new MutableStyledString('无一是你无一不是你', [
    {
      start: 0,
      length: 9,
      styledKey: StyledStringKey.LETTER_SPACING,
      styledValue: new LetterSpacingStyle(LengthMetrics.vp(10))
    }
  ]);

  aboutToAppear(): void {
    this.controller.setStyledString(this.titleString);
    this.controller2.setStyledString(this.sloganString);
  }

  build() {
    Column() {
      Text('LetterSpacingStyle字符间距')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text('标题固定8vp间距，标语间距可通过滑杆动态调节')
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示标题属性字符串
      Text(undefined, { controller: this.controller })
        .margin(15)
      Divider().margin(10)
      // 显示标语属性字符串
      Text(undefined, { controller: this.controller2 })
        .fontSize(18)
        .fontColor(Color.DeepSkyBlue)
        .margin(15)
      Text('标语间距：' + this.spacingValue + 'vp')
        .fontSize(14)
        .margin(5)
      Slider({ value: this.spacingValue, min: -2, max: 24, step: 1 })
        .width('80%')
        .onChange((value: number) => {
          this.spacingValue = value;
          this.sloganString.setStyle({
            start: 0,
            length: this.sloganString.length,
            styledKey: StyledStringKey.LETTER_SPACING,
            styledValue: new LetterSpacingStyle(new LengthMetrics(value, LengthUnit.VP))
          });
          this.controller2.setStyledString(this.sloganString);
        })
      // 负间距演示：文字紧凑排布
      Button('负间距紧凑效果')
        .margin(10)
        .onClick(() => {
          this.spacingValue = -2;
          this.sloganString.setStyle({
            start: 0,
            length: this.sloganString.length,
            styledKey: StyledStringKey.LETTER_SPACING,
            styledValue: new LetterSpacingStyle(LengthMetrics.vp(-2))
          });
          this.controller2.setStyledString(this.sloganString);
        })
      Divider().margin(10)
      Text('常用间距预设：')
        .fontSize(14)
        .width('100%')
        .margin({ left: 10 })
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Start }) {
        Button('标准4vp')
          .margin(5)
          .onClick(() => {
            this.spacingValue = 4;
            this.sloganString.setStyle({
              start: 0,
              length: this.sloganString.length,
              styledKey: StyledStringKey.LETTER_SPACING,
              styledValue: new LetterSpacingStyle(LengthMetrics.vp(4))
            });
            this.controller2.setStyledString(this.sloganString);
          })
        Button('疏朗12vp')
          .margin(5)
          .onClick(() => {
            this.spacingValue = 12;
            this.sloganString.setStyle({
              start: 0,
              length: this.sloganString.length,
              styledKey: StyledStringKey.LETTER_SPACING,
              styledValue: new LetterSpacingStyle(LengthMetrics.vp(12))
            });
            this.controller2.setStyledString(this.sloganString);
          })
      }
      .width('100%')
    }
    .width('100%')
  }
}
