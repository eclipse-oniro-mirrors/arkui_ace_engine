// xxx.ets
// 属性字符串示例：toHtml与fromHtml实现富文本编辑器。
// StyledString提供toHtml（属性字符串转HTML字符串）与fromHtml（HTML字符串转属性字符串）
// 静态接口，支持<p>、<span>、<br>、<strong>、<b>、<i>、<em>、<u>、<del>、<s>、
// <sup>、<sub>、<a>等标签的双向转换。
// 本示例模拟简易富文本编辑器：编辑内容后可切换加粗、斜体、下划线、删除线样式，
// 并导出HTML查看转换结果，或从HTML内容反向解析还原属性字符串。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_23_styledStringHtmlEditor {
  @State htmlOutput: string = '';
  @State parseTip: string = '等待操作';
  controller: TextController = new TextController();
  // 编辑器当前内容
  editorString: MutableStyledString = new MutableStyledString('轻量级富文本编辑演示文本', [{
    start: 0,
    length: 9,
    styledKey: StyledStringKey.FONT,
    styledValue: new TextStyle({ fontSize: LengthMetrics.vp(18) })
  }]);

  aboutToAppear(): void {
    this.controller.setStyledString(this.editorString);
  }

  // 对选中区间（此处演示为全文）叠加指定装饰样式
  private applyDecoration(type: TextDecorationType): void {
    this.editorString.setStyle({
      start: 0,
      length: this.editorString.length,
      styledKey: StyledStringKey.DECORATION,
      styledValue: new DecorationStyle({ type: type, color: Color.Red })
    });
    this.controller.setStyledString(this.editorString);
  }

  build() {
    Scroll() {
      Column() {
        Text('toHtml与fromHtml富文本编辑器')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin(15)
        // 编辑器内容区域
        Text(undefined, { controller: this.controller })
          .fontSize(18)
          .width('90%')
          .padding(10)
          .borderWidth(1)
          .borderRadius(8)
          .borderColor(Color.LightGray)
          .margin(10)
        // 样式工具栏
        Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
          Button('加粗')
            .margin(4)
            .onClick(() => {
              this.editorString.setStyle({
                start: 0,
                length: this.editorString.length,
                styledKey: StyledStringKey.FONT,
                styledValue: new TextStyle({ fontWeight: FontWeight.Bold })
              });
              this.controller.setStyledString(this.editorString);
            })
          Button('斜体')
            .margin(4)
            .onClick(() => {
              this.editorString.setStyle({
                start: 0,
                length: this.editorString.length,
                styledKey: StyledStringKey.FONT,
                styledValue: new TextStyle({ fontStyle: FontStyle.Italic })
              });
              this.controller.setStyledString(this.editorString);
            })
          Button('下划线')
            .margin(4)
            .onClick(() => {
              this.applyDecoration(TextDecorationType.Underline);
            })
          Button('删除线')
            .margin(4)
            .onClick(() => {
              this.applyDecoration(TextDecorationType.LineThrough);
            })
        }
        .width('100%')
        Divider().margin(10)
        // 导出HTML
        Button('导出HTML')
          .margin(5)
          .onClick(() => {
            this.htmlOutput = StyledString.toHtml(this.editorString);
            this.parseTip = '已导出HTML，可点击“从HTML解析”还原';
          })
        // 从HTML解析回属性字符串
        Button('从HTML解析')
          .margin(5)
          .onClick(async () => {
            if (this.htmlOutput === '') {
              this.parseTip = '请先导出HTML再解析';
              return;
            }
            let parsed = await StyledString.fromHtml(this.htmlOutput);
            this.controller.setStyledString(parsed);
            this.parseTip = '已从HTML解析还原属性字符串';
          })
        Text(this.parseTip)
          .fontSize(14)
          .fontColor(Color.Green)
          .margin(5)
        // HTML输出内容
        Text('HTML内容：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 15 })
        TextArea({ text: this.htmlOutput })
          .width('90%')
          .height(90)
          .margin(10)
          .fontSize(12)
      }
      .width('100%')
    }
  }
}
