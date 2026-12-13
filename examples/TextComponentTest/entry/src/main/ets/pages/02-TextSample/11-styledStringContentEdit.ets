// xxx.ets
// 属性字符串示例：MutableStyledString内容编辑接口总览。
// MutableStyledString继承自StyledString，除设置样式外还支持动态编辑文本内容，
// 常用接口包括：insertString（插入文本）、replaceString（替换文本）、deleteString（删除文本）、
// insertStyledString（插入属性字符串）、appendStyledString（拼接属性字符串）、
// replaceStyledString（用属性字符串替换内容）、subStyledString（截取子串）、
// clearStyles（清除样式）、getStyles（查询样式）、getString（获取文本内容）等。
// 本示例通过按钮触发各编辑接口，并实时显示编辑后的文本与样式查询结果。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_11_styledStringContentEdit {
  @State currentText: string = '';
  @State styleInfo: string = '';
  @State lengthInfo: string = '';
  @State rangeStyleInfo: string = '暂未查询';
  controller: TextController = new TextController();
  mutableStyledString: MutableStyledString = new MutableStyledString('开源应用开发指南', [{
    start: 0,
    length: 8,
    styledKey: StyledStringKey.FONT,
    styledValue: new TextStyle({ fontColor: Color.Blue, fontSize: LengthMetrics.vp(18) })
  }]);
  // 待插入的属性字符串：携带绿色加粗样式
  insertingString: MutableStyledString = new MutableStyledString('进阶篇', [{
    start: 0,
    length: 3,
    styledKey: StyledStringKey.FONT,
    styledValue: new TextStyle({ fontColor: Color.Green, fontWeight: FontWeight.Bold })
  }]);
  // 待拼接的属性字符串：携带橙色斜体样式
  appendingString: MutableStyledString = new MutableStyledString('（2025版）', [{
    start: 1,
    length: 4,
    styledKey: StyledStringKey.FONT,
    styledValue: new TextStyle({ fontColor: Color.Orange, fontStyle: FontStyle.Italic })
  }]);

  aboutToAppear(): void {
    this.refreshInfo();
  }

  // 刷新文本、长度与样式查询结果
  private refreshInfo(): void {
    this.currentText = this.mutableStyledString.getString(0, this.mutableStyledString.length);
    this.lengthInfo = '当前长度：' + this.mutableStyledString.length;
    let styles = this.mutableStyledString.getStyles(0, this.mutableStyledString.length);
    if (styles.length > 0) {
      let fontStyle = styles[0].styledValue as TextStyle;
      this.styleInfo = '第1个样式：' + styles[0].styledKey + '，fontColor=' + fontStyle.fontColor;
    } else {
      this.styleInfo = '当前区间无样式';
    }
    this.controller.setStyledString(this.mutableStyledString);
  }

  build() {
    Scroll() {
      Column() {
        Text('MutableStyledString内容编辑接口')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin(15)
        Text(this.lengthInfo)
          .fontSize(14)
          .fontColor(Color.Grey)
        Text(this.styleInfo)
          .fontSize(14)
          .fontColor(Color.Grey)
          .margin({ bottom: 10 })
        // 显示编辑后的属性字符串
        Text(undefined, { controller: this.controller })
          .fontSize(20)
          .margin(10)
        Divider().margin(5)
        Text('编辑结果：' + this.currentText)
          .fontSize(16)
          .margin(10)
        Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Start }) {
          Button('insertString插入')
            .margin(5)
            .onClick(() => {
              this.mutableStyledString.insertString(8, '·实战');
              this.refreshInfo();
            })
          Button('replaceString替换')
            .margin(5)
            .onClick(() => {
              this.mutableStyledString.replaceString(0, 2, '开源');
              this.refreshInfo();
            })
          Button('deleteString删除')
            .margin(5)
            .onClick(() => {
              if (this.mutableStyledString.length > 6) {
                this.mutableStyledString.deleteString(this.mutableStyledString.length - 6, 6);
              }
              this.refreshInfo();
            })
          Button('insertStyledString插入带样式串')
            .margin(5)
            .onClick(() => {
              this.mutableStyledString.insertStyledString(2, this.insertingString);
              this.refreshInfo();
            })
          Button('appendStyledString拼接')
            .margin(5)
            .onClick(() => {
              this.mutableStyledString.appendStyledString(this.appendingString);
              this.refreshInfo();
            })
          Button('subStyledString截取')
            .margin(5)
            .onClick(() => {
              let sub = this.mutableStyledString.subStyledString(0, 4);
              this.mutableStyledString.clearStyles(0, this.mutableStyledString.length);
              this.mutableStyledString = sub;
              this.refreshInfo();
            })
          Button('clearStyles清样式')
            .margin(5)
            .onClick(() => {
              this.mutableStyledString.clearStyles(0, this.mutableStyledString.length);
              this.refreshInfo();
            })
        }
        .width('100%')
        Divider().margin(10)
        Text('区间样式查询：' + this.rangeStyleInfo)
          .fontSize(14)
          .fontColor(Color.Grey)
          .margin({ bottom: 5 })
        Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Start }) {
          Button('查询前半段样式')
            .margin(5)
            .onClick(() => {
              this.queryRangeStyles(0, Math.floor(this.mutableStyledString.length / 2));
            })
        }
        .width('100%')
      }
      .width('100%')
    }
  }

  // 查询指定区间的样式信息并展示
  private queryRangeStyles(start: number, length: number): void {
    let styles = this.mutableStyledString.getStyles(start, length);
    if (styles.length === 0) {
      this.rangeStyleInfo = '区间[' + start + ',' + (start + length) + ')内没有样式';
      return;
    }
    let desc: string = '区间[' + start + ',' + (start + length) + ')内共' + styles.length + '个样式：';
    for (let i = 0; i < styles.length; i++) {
      desc += styles[i].styledKey + ' ';
    }
    this.rangeStyleInfo = desc;
  }
}
