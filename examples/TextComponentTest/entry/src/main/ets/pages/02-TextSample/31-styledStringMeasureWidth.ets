// xxx.ets
// 属性字符串示例：getParagraphs多宽度行数测算。
// MeasureUtils的getParagraphs可将属性字符串按约束宽度转换为Paragraph数组，
// 通过Paragraph的getLineCount获取各段行数。
// 本示例将同一段属性字符串分别置于三档约束宽度（200px/300px/400px）下测算行数，
// 直观展示宽度与换行行数的关系，并显示总行数统计结果。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_31_styledStringMeasureWidth {
  @State statText: string = '测算中…';
  @State customWidth: number = 250;
  @State customLines: number = 0;
  controller: TextController = new TextController();
  controller2: TextController = new TextController();
  controller3: TextController = new TextController();
  measureText: string =
    '夜色渐深灯火可亲，围炉煮茶细语轻谈。窗外风声掠过树梢，屋内暖意驱散寒凉。';
  // 待测算的属性字符串：首两字加粗标色
  measureString: MutableStyledString = new MutableStyledString(this.measureText, [
    {
      start: 0,
      length: 2,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontWeight: FontWeight.Bold, fontColor: Color.DeepSkyBlue })
    }
  ]);

  aboutToAppear(): void {
    this.controller.setStyledString(this.measureString);
    this.controller2.setStyledString(this.measureString);
    this.controller3.setStyledString(this.measureString);
    this.updateStat();
  }

  // 测算属性字符串在指定约束宽度下的总行数
  private measureLines(styledString: StyledString, width: number): number {
    let paragraphArr = this.getUIContext().getMeasureUtils()
      .getParagraphs(styledString, { constraintWidth: LengthMetrics.px(width) });
    let lines = 0;
    for (let i = 0; i < paragraphArr.length; i++) {
      lines += paragraphArr[i].getLineCount();
    }
    return lines;
  }

  // 汇总三档宽度下的行数统计
  private updateStat(): void {
    let lines200 = this.measureLines(this.measureString, 200);
    let lines300 = this.measureLines(this.measureString, 300);
    let lines400 = this.measureLines(this.measureString, 400);
    this.statText = '行数统计：宽200px→' + lines200 + '行，宽300px→' + lines300 + '行，宽400px→' + lines400 + '行';
    this.customLines = this.measureLines(this.measureString, this.customWidth);
  }

  build() {
    Scroll() {
      Column() {
        Text('getParagraphs多宽度行数测算')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin(15)
        Text('同一段文本在三档约束宽度下的实际渲染行数统计')
          .fontSize(14)
          .fontColor(Color.Grey)
          .margin({ bottom: 15 })
        Text(this.statText)
          .fontSize(14)
          .fontColor(Color.Blue)
          .margin({ bottom: 15 })
        Text('约束宽度200px：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10 })
        Text(undefined, { controller: this.controller })
          .fontSize(16)
          .width(200)
          .borderWidth(1)
          .borderColor(Color.Orange)
          .padding(4)
          .margin(10)
        Text('约束宽度300px：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10 })
        Text(undefined, { controller: this.controller2 })
          .fontSize(16)
          .width(300)
          .borderWidth(1)
          .borderColor(Color.Green)
          .padding(4)
          .margin(10)
        Text('约束宽度400px：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10 })
        Text(undefined, { controller: this.controller3 })
          .fontSize(16)
          .width(400)
          .borderWidth(1)
          .borderColor(Color.Blue)
          .padding(4)
          .margin(10)
        Button('重新测算')
          .margin(10)
          .onClick(() => {
            this.updateStat();
          })
        Divider().margin(5)
        Text('自定义宽度测算：' + this.customWidth + 'px 下共 ' + this.customLines + ' 行')
          .fontSize(14)
          .margin(5)
        Slider({ value: this.customWidth, min: 100, max: 400, step: 10 })
          .width('80%')
          .onChange((value: number) => {
            this.customWidth = value;
            this.customLines = this.measureLines(this.measureString, this.customWidth);
          })
        Text('拖动滑杆实时测算不同约束宽度下的行数')
          .fontSize(12)
          .fontColor(Color.Grey)
          .margin(5)
      }
      .width('100%')
    }
  }
}
