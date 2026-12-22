// xxx.ets
// 属性字符串示例：字重分级排版设计器。
// TextStyle的fontWeight支持100-900九档字重与Lighter/Normal/Bold/Bolder描述值。
// 本示例将同一文案按九档字重依次分段排版，直观对比字重变化，
// 并支持调整字号整体缩放。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_37_styledStringFontWeightScene {
  @State baseSize: number = 18;
  @State activeWeight: number = 400;
  controller: TextController = new TextController();
  // 对比文案
  designText: string = '风华正茂风华正茂风华正茂风华正茂风华正茂风华正茂风华正茂风华正茂风华正茂';
  // 九档字重
  weightValues: number[] = [100, 200, 300, 400, 500, 600, 700, 800, 900];
  // 按九档字重分段应用样式
  designString: MutableStyledString = new MutableStyledString(this.designText, [
    {
      start: 0,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.W100, fontSize: LengthMetrics.vp(18) })
    },
    {
      start: 4,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.W200, fontSize: LengthMetrics.vp(18) })
    },
    {
      start: 8,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.W300, fontSize: LengthMetrics.vp(18) })
    },
    {
      start: 12,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.W400, fontSize: LengthMetrics.vp(18) })
    },
    {
      start: 16,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.W500, fontSize: LengthMetrics.vp(18) })
    },
    {
      start: 20,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.W600, fontSize: LengthMetrics.vp(18) })
    },
    {
      start: 24,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.W700, fontSize: LengthMetrics.vp(18) })
    },
    {
      start: 28,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.W800, fontSize: LengthMetrics.vp(18) })
    },
    {
      start: 32,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.W900, fontSize: LengthMetrics.vp(18) })
    }
  ]);

  aboutToAppear(): void {
    this.controller.setStyledString(this.designString);
  }

  build() {
    Scroll() {
      Column() {
        Text('字重分级排版设计器')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin(15)
        Text('同一文案按W100-W900九档字重依次分段展示')
          .fontSize(14)
          .fontColor(Color.Grey)
          .margin({ bottom: 15 })
        // 显示九档字重对比
        Text(undefined, { controller: this.controller })
          .fontSize(this.baseSize)
          .letterSpacing(2)
          .width(320)
          .padding(12)
          .borderWidth(1)
          .borderRadius(10)
          .borderColor(Color.LightGray)
        // 字重档位说明
        Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
          ForEach(this.weightValues, (weight: number) => {
            Text('W' + weight)
              .fontSize(12)
              .fontColor(weight === this.activeWeight ? Color.White : Color.Black)
              .padding(5)
              .margin(3)
              .borderRadius(6)
              .backgroundColor(weight === this.activeWeight ? Color.DeepSkyBlue : '#EEEEEE')
              .onClick(() => {
                this.activeWeight = weight;
              })
          }, (weight: number) => weight.toString())
        }
        .margin(10)
        Text('当前选中档位：W' + this.activeWeight)
          .fontSize(13)
          .fontColor(Color.Grey)
        Text('整体字号：' + this.baseSize + 'fp')
          .fontSize(14)
          .margin(5)
        Slider({ value: this.baseSize, min: 14, max: 26, step: 1 })
          .width('80%')
          .onChange((value: number) => {
            this.baseSize = value;
          })
      }
      .width('100%')
    }
  }
}
