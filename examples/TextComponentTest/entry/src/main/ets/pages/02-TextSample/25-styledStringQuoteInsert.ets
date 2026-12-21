// xxx.ets
// 属性字符串示例：insertStyledString动态插入引用块。
// insertStyledString可将携带样式的属性字符串插入到当前属性字符串的指定位置，
// 插入的样式块与原文样式互不干扰，常用于富文本中插入格式化片段。
// 本示例模拟笔记应用：点击按钮在正文中插入一段带段落缩进、灰色斜体、
// 左侧装饰线样式的引用文本块，并支持撤销上一次插入。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_25_styledStringQuoteInsert {
  @State tipText: string = '点击“插入引用块”在指定位置插入带样式的引用文本';
  @State insertCount: number = 0;
  controller: TextController = new TextController();
  // 笔记正文
  noteString: MutableStyledString = new MutableStyledString('阅读笔记：分布式任务调度一章指出，任务分发需要考虑设备能力差异。');
  // 待插入的引用块：灰色斜体+首行缩进+删除线点缀
  quoteString: MutableStyledString = new MutableStyledString('原文摘录：调度器应优先保证高优先级任务在弱设备上的响应体验。', [
    {
      start: 0,
      length: 32,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Grey, fontStyle: FontStyle.Italic })
    },
    {
      start: 0,
      length: 32,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: new ParagraphStyle({ textIndent: LengthMetrics.vp(16) })
    },
    {
      start: 0,
      length: 5,
      styledKey: StyledStringKey.DECORATION,
      styledValue: new DecorationStyle({ type: TextDecorationType.Underline, color: Color.Grey })
    }
  ]);
  // 第二种引用块：蓝色重点标注+段前间距
  quoteString2: MutableStyledString = new MutableStyledString('重点提示：任务分组应结合设备功耗与网络状态动态调整。', [
    {
      start: 0,
      length: 26,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.DeepSkyBlue, fontWeight: FontWeight.Bold })
    },
    {
      start: 0,
      length: 26,
      styledKey: StyledStringKey.PARAGRAPH_STYLE,
      styledValue: new ParagraphStyle({ textIndent: LengthMetrics.vp(24), leadingMargin: LengthMetrics.vp(6) })
    },
    {
      start: 0,
      length: 4,
      styledKey: StyledStringKey.DECORATION,
      styledValue: new DecorationStyle({ type: TextDecorationType.Underline, color: Color.DeepSkyBlue })
    }
  ]);
  // 记录每次插入的位置与长度，用于撤销
  private lastInsertPos: number = -1;
  private lastInsertLength: number = 0;

  aboutToAppear(): void {
    this.controller.setStyledString(this.noteString);
  }

  // 在正文第16个字符处插入引用块
  private insertQuote(quote: MutableStyledString): void {
    let pos = 16;
    this.noteString.insertStyledString(pos, quote);
    this.lastInsertPos = pos;
    this.lastInsertLength = quote.length;
    this.insertCount++;
    this.tipText = '已插入第' + this.insertCount + '个引用块（位置' + pos + '）';
    this.controller.setStyledString(this.noteString);
  }

  // 删除从记录位置起的引用块长度内容，实现撤销
  private undoInsert(): void {
    if (this.lastInsertPos < 0) {
      this.tipText = '当前没有可撤销的引用块';
      return;
    }
    this.noteString.deleteString(this.lastInsertPos, this.lastInsertLength);
    this.lastInsertPos = -1;
    this.lastInsertLength = 0;
    this.insertCount = Math.max(0, this.insertCount - 1);
    this.tipText = '已撤销上一次插入的引用块';
    this.controller.setStyledString(this.noteString);
  }

  build() {
    Column() {
      Text('insertStyledString动态插入引用块')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.tipText)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示笔记内容
      Text(undefined, { controller: this.controller })
        .fontSize(16)
        .width(330)
        .padding(12)
        .borderWidth(1)
        .borderRadius(8)
        .borderColor(Color.LightGray)
      Divider().margin(10)
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
        Button('插入灰色摘录块')
          .margin(5)
          .onClick(() => {
            this.insertQuote(this.quoteString);
          })
        Button('插入蓝色重点块')
          .margin(5)
          .backgroundColor(Color.DeepSkyBlue)
          .onClick(() => {
            this.insertQuote(this.quoteString2);
          })
        Button('撤销上一次')
          .margin(5)
          .backgroundColor(Color.Orange)
          .onClick(() => {
            this.undoInsert();
          })
      }
      Text('灰色摘录块：斜体+缩进+下划线；蓝色重点块：加粗+缩进+段前间距')
        .fontSize(12)
        .fontColor(Color.Grey)
        .margin({ top: 8 })
    }
    .width('100%')
  }
}
