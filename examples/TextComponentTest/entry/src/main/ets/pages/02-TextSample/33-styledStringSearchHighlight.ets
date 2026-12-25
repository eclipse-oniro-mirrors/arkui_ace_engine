// xxx.ets
// 属性字符串示例：搜索关键词高亮定位。
// 通过遍历文本查找关键词位置，并使用setStyle为每个匹配区间叠加高亮样式，
// 可实现类似搜索结果高亮的效果；结合GestureStyle可为匹配项绑定点击事件。
// 本示例输入关键词后，正文中所有匹配项被高亮标注，点击任一匹配项可查看其序号位置。
@Entry
@Component
struct struct_02_TextSample_33_styledStringSearchHighlight {
  @State inputContent: string = '';
  @State matchTip: string = '请输入关键词并提交，正文中的匹配项将被高亮';
  @State matchCount: number = 0;
  controller: TextController = new TextController();
  bodyText: string =
    '分布式软总线为多设备协同提供通信底座。软总线的自发现能力让设备间的连接无需人工配置，' +
    '传输层在软总线之上提供可靠的数据通道，开发者基于软总线可以构建跨屏互动体验。';
  bodyString: MutableStyledString = new MutableStyledString(this.bodyText);
  // 匹配区间记录：[start, length]
  private matchRanges: number[][] = [];

  // 清除全部样式后重新高亮匹配项
  private highlightKeyword(keyword: string): void {
    this.bodyString.clearStyles(0, this.bodyString.length);
    this.matchRanges = [];
    this.matchCount = 0;
    if (keyword.length === 0) {
      this.matchTip = '请输入关键词并提交，正文中的匹配项将被高亮';
      this.controller.setStyledString(this.bodyString);
      return;
    }
    // 遍历查找所有匹配位置
    let pos = this.bodyText.indexOf(keyword);
    while (pos >= 0) {
      this.matchRanges.push([pos, keyword.length]);
      pos = this.bodyText.indexOf(keyword, pos + keyword.length);
    }
    this.matchCount = this.matchRanges.length;
    // 为每个匹配项应用高亮样式与点击手势
    for (let i = 0; i < this.matchRanges.length; i++) {
      let range = this.matchRanges[i];
      this.bodyString.setStyle({
        start: range[0],
        length: range[1],
        styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({ fontColor: Color.White, fontWeight: FontWeight.Bold })
      });
      this.bodyString.setStyle({
        start: range[0],
        length: range[1],
        styledKey: StyledStringKey.DECORATION,
        styledValue: new DecorationStyle({ type: TextDecorationType.Underline, color: Color.Red })
      });
      this.bodyString.setStyle({
        start: range[0],
        length: range[1],
        styledKey: StyledStringKey.GESTURE,
        styledValue: new GestureStyle({
          onClick: () => {
            this.matchTip = '已点击第' + (i + 1) + '个匹配项（位置' + range[0] + '）';
          }
        })
      });
    }
    if (this.matchCount > 0) {
      this.matchTip = '共找到' + this.matchCount + '个匹配项，点击可查看位置';
    } else {
      this.matchTip = '未找到匹配项';
    }
    this.controller.setStyledString(this.bodyString);
  }

  aboutToAppear(): void {
    this.controller.setStyledString(this.bodyString);
  }

  build() {
    Column() {
      Text('搜索关键词高亮定位')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.matchTip)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 10 })
      TextInput({ text: this.inputContent, placeholder: '输入关键词，如：软总线' })
        .type(InputType.Normal)
        .width('80%')
        .onChange((value: string) => {
          this.inputContent = value;
        })
        .onSubmit(() => {
          this.highlightKeyword(this.inputContent);
        })
      Divider().margin(10)
      // 显示高亮结果
      Text(undefined, { controller: this.controller })
        .fontSize(16)
        .width(330)
        .padding(12)
        .borderWidth(1)
        .borderRadius(8)
        .borderColor(Color.LightGray)
        .backgroundColor('#FFFFF5')
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
        Button('清除高亮')
          .margin(10)
          .backgroundColor(Color.Orange)
          .onClick(() => {
            this.inputContent = '';
            this.highlightKeyword('');
          })
        Button('示例：软总线')
          .margin(10)
          .backgroundColor(Color.Green)
          .onClick(() => {
            this.inputContent = '软总线';
            this.highlightKeyword('软总线');
          })
      }
    }
    .width('100%')
  }
}
