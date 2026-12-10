// xxx.ets
// 属性字符串示例：TextShadowStyle阴影组合与动态切换。
// TextShadowStyle用于设置文本阴影，支持模糊半径radius、阴影类型type、阴影颜色color、
// X轴偏移offsetX、Y轴偏移offsetY等参数；styledValue也可以传入TextShadowStyle数组，
// 为同一段文本叠加多层阴影，实现霓虹灯等视觉效果。
// 本示例通过按钮切换单层阴影、双层阴影与无阴影状态。
@Entry
@Component
struct struct_02_TextSample_13_styledStringTextShadowGroup {
  @State shadowMode: number = 0;
  @State modeText: string = '当前：无阴影';
  @State offsetValue: number = 6;
  controller: TextController = new TextController();
  mutableStyledString: MutableStyledString = new MutableStyledString('星河欲转千帆舞');

  // 单层阴影：橙色柔和投影
  singleShadow: TextShadowStyle = new TextShadowStyle({
    radius: 8,
    type: ShadowType.COLOR,
    color: Color.Orange,
    offsetX: 6,
    offsetY: 6
  });
  // 阴影数组：蓝紫色双层霓虹效果
  shadowGroup: TextShadowStyle[] = [
    new TextShadowStyle({
      radius: 4,
      type: ShadowType.COLOR,
      color: Color.MediumPurple,
      offsetX: 3,
      offsetY: 3
    }),
    new TextShadowStyle({
      radius: 10,
      type: ShadowType.COLOR,
      color: Color.DeepSkyBlue,
      offsetX: -3,
      offsetY: -3
    })
  ];

  aboutToAppear(): void {
    this.controller.setStyledString(this.mutableStyledString);
  }

  // 应用指定阴影模式并刷新显示
  private applyShadow(mode: number): void {
    this.shadowMode = mode;
    if (mode === 0) {
      this.mutableStyledString.clearStyles(0, this.mutableStyledString.length);
      this.modeText = '当前：无阴影';
    } else if (mode === 1) {
      this.mutableStyledString.setStyle({
        start: 0,
        length: this.mutableStyledString.length,
        styledKey: StyledStringKey.TEXT_SHADOW,
        styledValue: this.singleShadow
      });
      this.modeText = '当前：单层橙色柔和阴影';
    } else {
      this.mutableStyledString.setStyle({
        start: 0,
        length: this.mutableStyledString.length,
        styledKey: StyledStringKey.TEXT_SHADOW,
        styledValue: this.shadowGroup
      });
      this.modeText = '当前：蓝紫色双层霓虹阴影';
    }
    this.controller.setStyledString(this.mutableStyledString);
  }

  build() {
    Column() {
      Text('TextShadowStyle阴影组合')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.modeText)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示属性字符串
      Text(undefined, { controller: this.controller })
        .fontSize(32)
        .fontWeight(FontWeight.Bold)
        .margin(30)
      Divider().margin(10)
      Text('阴影X/Y轴偏移量调节（对单层阴影模式生效）：' + this.offsetValue)
        .fontSize(14)
        .margin(5)
      Slider({ value: this.offsetValue, min: -12, max: 12, step: 1 })
        .width('80%')
        .onChange((value: number) => {
          this.offsetValue = value;
          if (this.shadowMode === 1) {
            this.singleShadow = new TextShadowStyle({
              radius: 8,
              type: ShadowType.COLOR,
              color: Color.Orange,
              offsetX: value,
              offsetY: value
            });
            this.applyShadow(1);
          }
        })
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
        Button('无阴影')
          .margin(5)
          .backgroundColor(this.shadowMode === 0 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.applyShadow(0);
          })
        Button('单层阴影')
          .margin(5)
          .backgroundColor(this.shadowMode === 1 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.applyShadow(1);
          })
        Button('双层霓虹')
          .margin(5)
          .backgroundColor(this.shadowMode === 2 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.applyShadow(2);
          })
      }
    }
    .width('100%')
  }
}
