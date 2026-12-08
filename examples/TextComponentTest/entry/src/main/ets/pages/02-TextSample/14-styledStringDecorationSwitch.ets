// xxx.ets
// 属性字符串示例：DecorationStyle装饰线动态切换。
// DecorationStyle支持装饰线类型type（上划线Underline/下划线Underline/删除线LineThrough）、
// 装饰线颜色color、装饰线样式style（实线SOLID/双线DOUBLE/点线DOTTED/波浪线WAVY等）、
// 装饰线粗细thicknessScale以及多装饰线enableMultiType等参数。
// 本示例通过按钮组合切换装饰线类型与样式，实现促销文案的动态标注效果。
@Entry
@Component
struct struct_02_TextSample_14_styledStringDecorationSwitch {
  @State decoType: TextDecorationType = TextDecorationType.Underline;
  @State decoStyle: TextDecorationStyle = TextDecorationStyle.SOLID;
  @State decoColor: Color = Color.Red;
  controller: TextController = new TextController();
  mutableStyledString: MutableStyledString = new MutableStyledString('限时特惠全场满300减50');

  aboutToAppear(): void {
    this.applyDecoration();
  }

  // 按当前选择应用装饰线样式并刷新显示
  private applyDecoration(): void {
    this.mutableStyledString.setStyle({
      start: 2,
      length: 2,
      styledKey: StyledStringKey.DECORATION,
      styledValue: new DecorationStyle({
        type: this.decoType,
        color: this.decoColor,
        style: this.decoStyle,
        thicknessScale: 2
      })
    });
    this.controller.setStyledString(this.mutableStyledString);
  }

  build() {
    Column() {
      Text('DecorationStyle装饰线切换')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text('“特惠”二字动态切换装饰线类型与样式')
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示属性字符串
      Text(undefined, { controller: this.controller })
        .fontSize(24)
        .margin(15)
      Divider().margin(10)
      Text('装饰线类型：')
        .fontSize(14)
        .width('100%')
        .margin({ left: 10 })
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Start }) {
        Button('下划线')
          .margin(5)
          .backgroundColor(this.decoType === TextDecorationType.Underline ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.decoType = TextDecorationType.Underline;
            this.applyDecoration();
          })
        Button('上划线')
          .margin(5)
          .backgroundColor(this.decoType === TextDecorationType.Overline ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.decoType = TextDecorationType.Overline;
            this.applyDecoration();
          })
        Button('删除线')
          .margin(5)
          .backgroundColor(this.decoType === TextDecorationType.LineThrough ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.decoType = TextDecorationType.LineThrough;
            this.applyDecoration();
          })
      }
      .width('100%')
      Text('装饰线样式：')
        .fontSize(14)
        .width('100%')
        .margin({ left: 10, top: 10 })
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Start }) {
        Button('实线')
          .margin(5)
          .backgroundColor(this.decoStyle === TextDecorationStyle.SOLID ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.decoStyle = TextDecorationStyle.SOLID;
            this.applyDecoration();
          })
        Button('双线')
          .margin(5)
          .backgroundColor(this.decoStyle === TextDecorationStyle.DOUBLE ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.decoStyle = TextDecorationStyle.DOUBLE;
            this.applyDecoration();
          })
        Button('点线')
          .margin(5)
          .backgroundColor(this.decoStyle === TextDecorationStyle.DOTTED ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.decoStyle = TextDecorationStyle.DOTTED;
            this.applyDecoration();
          })
        Button('波浪线')
          .margin(5)
          .backgroundColor(this.decoStyle === TextDecorationStyle.WAVY ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.decoStyle = TextDecorationStyle.WAVY;
            this.applyDecoration();
          })
      }
      .width('100%')
      Text('装饰线颜色：')
        .fontSize(14)
        .width('100%')
        .margin({ left: 10, top: 10 })
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Start }) {
        Button('红')
          .margin(5)
          .backgroundColor(Color.Red)
          .onClick(() => {
            this.decoColor = Color.Red;
            this.applyDecoration();
          })
        Button('蓝')
          .margin(5)
          .backgroundColor(Color.Blue)
          .onClick(() => {
            this.decoColor = Color.Blue;
            this.applyDecoration();
          })
      }
      .width('100%')
    }
    .width('100%')
  }
}
