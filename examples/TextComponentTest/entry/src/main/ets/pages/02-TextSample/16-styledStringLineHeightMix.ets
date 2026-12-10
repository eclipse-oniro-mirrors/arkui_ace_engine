// xxx.ets
// 属性字符串示例：LineHeightStyle行高对比。
// LineHeightStyle用于设置文本行高，不同行高值直接影响多行文本的疏密程度。
// 本示例将三段相同文本分别应用不同行高（28vp、40vp、56vp），直观对比排版效果，
// 并支持通过滑杆动态调节第三段文本的行高。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_16_styledStringLineHeightMix {
  @State dynamicHeight: number = 56;
  controller: TextController = new TextController();
  controller2: TextController = new TextController();
  controller3: TextController = new TextController();
  paragraph: string = '落霞与孤鹜齐飞\n秋水共长天一色\n渔舟唱晚响穷彭蠡之滨';
  // 行高28vp：紧凑排版
  tightString: MutableStyledString = new MutableStyledString(this.paragraph, [
    {
      start: 0,
      length: this.paragraph.length,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(28))
    }
  ]);
  // 行高40vp：常规排版
  normalString: MutableStyledString = new MutableStyledString(this.paragraph, [
    {
      start: 0,
      length: this.paragraph.length,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(40))
    }
  ]);
  // 行高动态可调：通过滑杆实时调节
  dynamicString: MutableStyledString = new MutableStyledString(this.paragraph, [
    {
      start: 0,
      length: this.paragraph.length,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(56))
    }
  ]);

  aboutToAppear(): void {
    this.controller.setStyledString(this.tightString);
    this.controller2.setStyledString(this.normalString);
    this.controller3.setStyledString(this.dynamicString);
  }

  build() {
    Scroll() {
      Column() {
        Text('LineHeightStyle行高对比')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin(15)
        Text('三段相同文本分别应用28vp、40vp与动态行高')
          .fontSize(14)
          .fontColor(Color.Grey)
          .margin({ bottom: 15 })
        Text('行高28vp（紧凑）：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10 })
        Text(undefined, { controller: this.controller })
          .fontSize(16)
          .borderWidth(1)
          .borderColor(Color.Orange)
          .padding(5)
          .margin(10)
        Text('行高40vp（常规）：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10 })
        Text(undefined, { controller: this.controller2 })
          .fontSize(16)
          .borderWidth(1)
          .borderColor(Color.Green)
          .padding(5)
          .margin(10)
        Text('动态行高：' + this.dynamicHeight + 'vp')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10 })
        Text(undefined, { controller: this.controller3 })
          .fontSize(16)
          .borderWidth(1)
          .borderColor(Color.Blue)
          .padding(5)
          .margin(10)
        Slider({ value: this.dynamicHeight, min: 20, max: 80, step: 2 })
          .width('80%')
          .onChange((value: number) => {
            this.dynamicHeight = value;
            this.dynamicString.setStyle({
              start: 0,
              length: this.paragraph.length,
              styledKey: StyledStringKey.LINE_HEIGHT,
              styledValue: new LineHeightStyle(LengthMetrics.vp(value))
            });
            this.controller3.setStyledString(this.dynamicString);
          })
      }
      .width('100%')
    }
  }
}
