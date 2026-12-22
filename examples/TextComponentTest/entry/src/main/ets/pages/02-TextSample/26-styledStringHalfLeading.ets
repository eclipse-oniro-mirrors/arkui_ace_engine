// xxx.ets
// 属性字符串示例：Text组件halfLeading属性与LineHeightStyle行高组合。
// halfLeading用于设置文本行距是否为半行距裁剪（上半行距裁剪），开启后行高较小时
// 文本上下间距更紧凑，常与行高属性配合控制段落疏密。
// 本示例将同一段多行文本分别以默认行高、大行高、大行高+半行距裁剪三种方式展示，
// 直观对比halfLeading开启前后的排版差异。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_26_styledStringHalfLeading {
  @State halfLeadingOn: boolean = false;
  controller: TextController = new TextController();
  controller2: TextController = new TextController();
  controller3: TextController = new TextController();
  paragraph: string = '北国风光千里冰封\n万里雪飘望长城内外\n惟余莽莽大河上下顿失滔滔';
  // 默认行高
  normalString: MutableStyledString = new MutableStyledString(this.paragraph);
  // 行高56vp：上下留白明显
  tallString: MutableStyledString = new MutableStyledString(this.paragraph, [
    {
      start: 0,
      length: this.paragraph.length,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(56))
    }
  ]);
  // 行高56vp + halfLeading裁剪：行距压缩更紧凑
  tallHalfLeadingString: MutableStyledString = new MutableStyledString(this.paragraph, [
    {
      start: 0,
      length: this.paragraph.length,
      styledKey: StyledStringKey.LINE_HEIGHT,
      styledValue: new LineHeightStyle(LengthMetrics.vp(56))
    }
  ]);

  aboutToAppear(): void {
    this.controller.setStyledString(this.normalString);
    this.controller2.setStyledString(this.tallString);
    this.controller3.setStyledString(this.tallHalfLeadingString);
  }

  build() {
    Scroll() {
      Column() {
        Text('halfLeading半行距裁剪对比')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin(15)
        Text('同一段文本分别以默认行高、56vp行高、56vp行高+halfLeading三种方式排版')
          .fontSize(14)
          .fontColor(Color.Grey)
          .margin({ bottom: 15 })
        Text('默认行高：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10 })
        Text(undefined, { controller: this.controller })
          .fontSize(18)
          .borderWidth(1)
          .borderColor(Color.Orange)
          .padding(5)
          .margin(10)
        Text('行高56vp：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10 })
        Text(undefined, { controller: this.controller2 })
          .fontSize(18)
          .borderWidth(1)
          .borderColor(Color.Green)
          .padding(5)
          .margin(10)
        Text('行高56vp + halfLeading(' + this.halfLeadingOn + ')：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 10 })
        // 开启半行距裁剪，行高只作用于下半部分
        Text(undefined, { controller: this.controller3 })
          .fontSize(18)
          .halfLeading(this.halfLeadingOn)
          .borderWidth(1)
          .borderColor(Color.Blue)
          .padding(5)
          .margin(10)
        Button(this.halfLeadingOn ? '关闭halfLeading' : '开启halfLeading')
          .margin(10)
          .backgroundColor(this.halfLeadingOn ? Color.Blue : Color.Gray)
          .onClick(() => {
            this.halfLeadingOn = !this.halfLeadingOn;
          })
        Text('开启后第三个区域的行距明显收紧，上半行距被裁剪')
          .fontSize(12)
          .fontColor(Color.Grey)
          .margin({ bottom: 10 })
      }
      .width('100%')
    }
  }
}
