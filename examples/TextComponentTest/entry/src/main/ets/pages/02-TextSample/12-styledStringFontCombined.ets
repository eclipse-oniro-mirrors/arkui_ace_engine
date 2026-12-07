// xxx.ets
// 属性字符串示例：TextStyle多属性组合展示。
// TextStyle支持的属性包括fontColor（字体颜色）、fontSize（字号）、fontWeight（字体粗细）、
// fontStyle（字体样式）、fontFamily（字体族）、strokeWidth与strokeColor（描边宽度和颜色）、
// superscript与subscript（上标/下标样式）等。
// 本示例在同一个属性字符串上分段组合不同属性，并通过按钮切换整体字号。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_12_styledStringFontCombined {
  @State baseSize: number = 18;
  controller: TextController = new TextController();
  mutableStyledString: MutableStyledString = new MutableStyledString('大江东去浪淘尽千古风流人物', [
    {
      // “大江”二字：加粗+红色
      start: 0,
      length: 2,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({
        fontColor: Color.Red,
        fontWeight: FontWeight.Black,
        fontSize: LengthMetrics.vp(28)
      })
    },
    {
      // “东去”二字：斜体+绿色描边
      start: 2,
      length: 2,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({
        fontStyle: FontStyle.Italic,
        fontColor: Color.White,
        strokeWidth: LengthMetrics.px(2),
        strokeColor: Color.Green
      })
    },
    {
      // “浪淘尽”三字：下标样式+棕色
      start: 4,
      length: 3,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({
        subscript: true,
        fontColor: Color.Brown
      })
    },
    {
      // “千古”二字：上标样式+紫色
      start: 7,
      length: 2,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({
        superscript: true,
        fontColor: Color.Purple
      })
    },
    {
      // “风流人物”：加粗斜体+深蓝
      start: 9,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({
        fontWeight: FontWeight.Bolder,
        fontStyle: FontStyle.Italic,
        fontColor: Color.DeepSkyBlue
      })
    }
  ]);

  aboutToAppear(): void {
    this.controller.setStyledString(this.mutableStyledString);
  }

  build() {
    Column() {
      Text('TextStyle多属性组合')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text('同一段文本分段应用颜色、粗细、斜体、描边、上下标等不同字体属性')
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示属性字符串
      Text(undefined, { controller: this.controller })
        .fontSize(this.baseSize)
        .margin(10)
      Divider().margin(10)
      Text('基础字号：' + this.baseSize + 'fp')
        .fontSize(14)
        .margin(5)
      Slider({ value: this.baseSize, min: 12, max: 32, step: 1 })
        .width('80%')
        .onChange((value: number) => {
          this.baseSize = value;
        })
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
        Button('整体加粗')
          .margin(5)
          .onClick(() => {
            this.mutableStyledString.setStyle({
              start: 0,
              length: this.mutableStyledString.length,
              styledKey: StyledStringKey.FONT,
              styledValue: new TextStyle({ fontWeight: FontWeight.Bold })
            });
            this.controller.setStyledString(this.mutableStyledString);
          })
        Button('恢复默认色')
          .margin(5)
          .onClick(() => {
            this.mutableStyledString.setStyle({
              start: 0,
              length: this.mutableStyledString.length,
              styledKey: StyledStringKey.FONT,
              styledValue: new TextStyle({ fontColor: Color.Black })
            });
            this.controller.setStyledString(this.mutableStyledString);
          })
        Button('设置字体族')
          .margin(5)
          .onClick(() => {
            // 设置系统字体族HarmonyOS Sans
            this.mutableStyledString.setStyle({
              start: 0,
              length: this.mutableStyledString.length,
              styledKey: StyledStringKey.FONT,
              styledValue: new TextStyle({ fontFamily: 'HarmonyOS Sans' })
            });
            this.controller.setStyledString(this.mutableStyledString);
          })
      }
    }
    .width('100%')
  }
}
