// xxx.ets
// 属性字符串示例：getParagraphs测算实现长文本展开与收起。
// 可通过MeasureUtils的getParagraphs将属性字符串按约束宽度转换为Paragraph数组，
// 通过Paragraph的getLineCount等接口获取行数信息实现文本测算。
// 本示例先测算长文本在给定宽度下的行数，超过折叠行数时截断内容并附加“展开”入口，
// 点击可切换展开/收起状态。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_22_styledStringExpandCollapse {
  @State isExpanded: boolean = false;
  @State lineCountText: string = '';
  controller: TextController = new TextController();
  // 折叠状态最大显示行数
  private maxLines: number = 3;
  // 约束宽度
  private constraintWidth: LengthMetrics = LengthMetrics.px(300);
  longText: string =
    '方舟编译器是为支持多种编程语言、多种芯片平台的联合编译与运行而设计的统一编程平台。' +
    '它通过编译优化与运行时加速技术，显著提升了应用的执行效率。' +
    '方舟编译器采用多层IR中间表示，支持跨语言的全局优化与统一运行时，' +
    '并与ArkTS语言深度协同，为开发者提供高效的开发与调试体验。';
  fullString: MutableStyledString = new MutableStyledString(this.longText, [
    {
      start: 0,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.DeepSkyBlue, fontWeight: FontWeight.Bold })
    }
  ]);
  // 折叠状态下截取的属性字符串
  collapsedString: MutableStyledString | undefined = undefined;

  aboutToAppear(): void {
    this.updateLayout();
  }

  // 测算属性字符串在约束宽度下的行数
  private measureLines(styledString: StyledString): number {
    let paragraphArr = this.getUIContext().getMeasureUtils()
      .getParagraphs(styledString, { constraintWidth: this.constraintWidth });
    let lines = 0;
    for (let i = 0; i < paragraphArr.length; i++) {
      lines += paragraphArr[i].getLineCount();
    }
    return lines;
  }

  // 测算显示maxLines行时最多可显示的字符数（线性缩减查找）
  private measureVisibleLength(): number {
    let total = this.fullString.length;
    let visible = total;
    for (let len = total; len > 0; len -= 4) {
      let candidate = this.fullString.subStyledString(0, len);
      if (this.measureLines(candidate) <= this.maxLines) {
        visible = len;
        break;
      }
    }
    return visible;
  }

  // 根据展开状态刷新属性字符串
  private updateLayout(): void {
    let totalLines = this.measureLines(this.fullString);
    this.lineCountText = '全文共' + totalLines + '行，约束宽度300px，折叠时最多显示' + this.maxLines + '行';
    if (!this.isExpanded && totalLines > this.maxLines) {
      let visible = this.measureVisibleLength();
      this.collapsedString = this.fullString.subStyledString(0, visible);
      // 附加“展开”入口文字
      let expandHint = new MutableStyledString('……展开', [{
        start: 2,
        length: 2,
        styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({ fontColor: Color.Blue, fontWeight: FontWeight.Bold })
      }]);
      this.collapsedString.appendStyledString(expandHint);
      this.controller.setStyledString(this.collapsedString);
    } else {
      if (this.isExpanded && totalLines > this.maxLines) {
        // 展开状态附加“收起”入口文字
        let collapseHint = new MutableStyledString(' 收起', [{
          start: 1,
          length: 2,
          styledKey: StyledStringKey.FONT,
          styledValue: new TextStyle({ fontColor: Color.Blue, fontWeight: FontWeight.Bold })
        }]);
        let expandedString = this.fullString.subStyledString(0, this.fullString.length);
        expandedString.appendStyledString(collapseHint);
        this.controller.setStyledString(expandedString);
      } else {
        this.controller.setStyledString(this.fullString);
      }
    }
  }

  build() {
    Column() {
      Text('长文本展开与收起测算')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.lineCountText)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示测算后的属性字符串
      Text(undefined, { controller: this.controller })
        .width(300)
        .fontSize(16)
        .lineHeight(24)
        .padding(10)
        .borderWidth(1)
        .borderRadius(8)
        .borderColor(Color.LightGray)
      Divider().margin(10)
      Button(this.isExpanded ? '收起全文' : '展开全文')
        .margin(10)
        .onClick(() => {
          this.isExpanded = !this.isExpanded;
          this.updateLayout();
        })
      Text('折叠行数切换：当前' + this.maxLines + '行')
        .fontSize(14)
        .margin(5)
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
        Button('2行')
          .margin(5)
          .backgroundColor(this.maxLines === 2 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.maxLines = 2;
            this.isExpanded = false;
            this.updateLayout();
          })
        Button('5行')
          .margin(5)
          .backgroundColor(this.maxLines === 5 ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.maxLines = 5;
            this.isExpanded = false;
            this.updateLayout();
          })
      }
    }
    .width('100%')
  }
}
