// xxx.ets
// 属性字符串示例：排版参数联动预览面板。
// ParagraphStyle支持对齐方式textAlign、首行缩进textIndent等段落参数，
// LineHeightStyle支持行高设置。通过replaceStyle可在运行时替换区间样式，
// 实现排版参数的实时联动预览。
// 本示例构建一个“排版参数面板”：切换对齐方式与缩进档位时，
// 正文段落的段落样式与行高样式被整体替换，实时预览不同排版组合效果。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_27_styledStringLayoutPanel {
  @State alignMode: number = 0; // 0左 1中 2右 3两端
  @State indentMode: number = 0; // 0无缩进 1缩进8vp 2缩进32vp
  @State lineHeightValue: number = 28;
  @State previewText: string = '当前：左对齐，无缩进，行高28vp';
  controller: TextController = new TextController();
  bodyText: string = '排版参数联动预览：调整下方面板中的对齐方式、首行缩进与行高，观察本段落整体排版效果的变化。段落样式与行高样式通过replaceStyle整体替换。';
  bodyString: MutableStyledString = new MutableStyledString(this.bodyText);

  // 当前对齐方式
  private currentAlign(): TextAlign {
    if (this.alignMode === 1) {
      return TextAlign.Center;
    }
    if (this.alignMode === 2) {
      return TextAlign.End;
    }
    if (this.alignMode === 3) {
      return TextAlign.Justify;
    }
    return TextAlign.Start;
  }

  // 当前缩进值
  private currentIndent(): number {
    if (this.indentMode === 1) {
      return 8;
    }
    if (this.indentMode === 2) {
      return 32;
    }
    return 0;
  }

  // 对齐方式名称
  private currentAlignName(): string {
    if (this.alignMode === 1) {
      return '居中对齐';
    }
    if (this.alignMode === 2) {
      return '右对齐';
    }
    if (this.alignMode === 3) {
      return '两端对齐';
    }
    return '左对齐';
  }

  // 应用当前排版参数组合并刷新
  private applyLayout(): void {
    this.bodyString.replaceStyle({
      start: 0,
      length: this.bodyString.length,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: new ParagraphStyle({
        textAlign: this.currentAlign(),
        textIndent: LengthMetrics.vp(this.currentIndent())
      })
    });
    this.bodyString.replaceStyle({
      start: 0,
      length: this.bodyString.length,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(this.lineHeightValue))
    });
    this.previewText = '当前：' + this.currentAlignName() + '，缩进' + this.currentIndent() +
      'vp，行高' + this.lineHeightValue + 'vp';
    this.controller.setStyledString(this.bodyString);
  }

  aboutToAppear(): void {
    this.applyLayout();
  }

  build() {
    Scroll() {
      Column() {
        Text('排版参数联动预览面板')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin(15)
        Text(this.previewText)
          .fontSize(14)
          .fontColor(Color.Grey)
          .margin({ bottom: 15 })
        // 排版预览区域
        Text(undefined, { controller: this.controller })
          .fontSize(16)
          .width(330)
          .height(150)
          .padding(10)
          .borderWidth(1)
          .borderRadius(8)
          .borderColor(Color.LightGray)
          .backgroundColor('#FAFAFA')
        Divider().margin(10)
        Text('对齐方式：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10 })
        Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Start }) {
          Button('左对齐')
            .margin(4)
            .backgroundColor(this.alignMode === 0 ? Color.Blue : Color.Gray)
            .onClick(() => {
              this.alignMode = 0;
              this.applyLayout();
            })
          Button('居中')
            .margin(4)
            .backgroundColor(this.alignMode === 1 ? Color.Blue : Color.Gray)
            .onClick(() => {
              this.alignMode = 1;
              this.applyLayout();
            })
          Button('右对齐')
            .margin(4)
            .backgroundColor(this.alignMode === 2 ? Color.Blue : Color.Gray)
            .onClick(() => {
              this.alignMode = 2;
              this.applyLayout();
            })
          Button('两端对齐')
            .margin(4)
            .backgroundColor(this.alignMode === 3 ? Color.Blue : Color.Gray)
            .onClick(() => {
              this.alignMode = 3;
              this.applyLayout();
            })
        }
        .width('100%')
        Text('首行缩进：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10, top: 8 })
        Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Start }) {
          Button('无缩进')
            .margin(4)
            .backgroundColor(this.indentMode === 0 ? Color.Blue : Color.Gray)
            .onClick(() => {
              this.indentMode = 0;
              this.applyLayout();
            })
          Button('缩进8vp')
            .margin(4)
            .backgroundColor(this.indentMode === 1 ? Color.Blue : Color.Gray)
            .onClick(() => {
              this.indentMode = 1;
              this.applyLayout();
            })
          Button('缩进32vp')
            .margin(4)
            .backgroundColor(this.indentMode === 2 ? Color.Blue : Color.Gray)
            .onClick(() => {
              this.indentMode = 2;
              this.applyLayout();
            })
        }
        .width('100%')
        Text('行高：' + this.lineHeightValue + 'vp')
          .fontSize(14)
          .margin({ top: 8 })
        Slider({ value: this.lineHeightValue, min: 20, max: 60, step: 2 })
          .width('80%')
          .onChange((value: number) => {
            this.lineHeightValue = value;
            this.applyLayout();
          })
      }
      .width('100%')
    }
  }
}
