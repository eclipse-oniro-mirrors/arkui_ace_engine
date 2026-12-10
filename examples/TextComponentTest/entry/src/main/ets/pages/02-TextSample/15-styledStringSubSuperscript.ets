// xxx.ets
// 属性字符串示例：上下标与基线偏移组合排版。
// TextStyle的superscript与subscript属性分别用于设置上标与下标样式，
// BaselineOffsetStyle用于设置文本基于基线的偏移量（正值上移、负值下移）。
// 本示例使用这三类样式排版数学公式与化学方程式。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_15_styledStringSubSuperscript {
  controller: TextController = new TextController();
  controller2: TextController = new TextController();
  controller3: TextController = new TextController();
  // 数学公式：勾股定理 a² + b² = c²（使用上标样式）
  mathStyledString: MutableStyledString = new MutableStyledString('a2 + b2 = c2，其中c为斜边', [
    {
      start: 1,
      length: 1,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ superscript: true, fontColor: Color.Red })
    },
    {
      start: 6,
      length: 1,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ superscript: true, fontColor: Color.Red })
    },
    {
      start: 11,
      length: 1,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ superscript: true, fontColor: Color.Red })
    }
  ]);
  // 化学方程式：H₂SO₄（使用下标与基线偏移）
  chemStyledString: MutableStyledString = new MutableStyledString('H2SO4溶液与2种试剂反应', [
    {
      // “H”后的“2”下标
      start: 1,
      length: 1,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ subscript: true, fontColor: Color.Blue })
    },
    {
      // “O”后的“4”下标
      start: 4,
      length: 1,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ subscript: true, fontColor: Color.Blue })
    },
    {
      // 计量“2”下标
      start: 8,
      length: 1,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ subscript: true, fontColor: Color.Blue })
    },
    {
      // “溶液”二字基线上移8px
      start: 5,
      length: 2,
      styledKey: StyledStringKey.BASELINE_OFFSET,
      styledValue: new BaselineOffsetStyle(LengthMetrics.px(8))
    },
    {
      // “反应”二字基线下移8px
      start: 12,
      length: 2,
      styledKey: StyledStringKey.BASELINE_OFFSET,
      styledValue: new BaselineOffsetStyle(LengthMetrics.px(-8))
    }
  ]);
  // 物理单位：m/s²与cm³（上标与下标混排）
  physicsStyledString: MutableStyledString = new MutableStyledString('速度单位m/s2，容积单位cm3', [
    {
      // “m/s”后的“2”上标
      start: 7,
      length: 1,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ superscript: true, fontColor: Color.Green })
    },
    {
      // “cm”后的“3”下标
      start: 15,
      length: 1,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ subscript: true, fontColor: Color.Green })
    }
  ]);

  aboutToAppear(): void {
    this.controller.setStyledString(this.mathStyledString);
    this.controller2.setStyledString(this.chemStyledString);
    this.controller3.setStyledString(this.physicsStyledString);
  }

  build() {
    Column() {
      Text('上下标与基线偏移组合')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text('上标排版数学公式，下标与基线偏移排版化学描述')
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      Text('数学公式：')
        .fontSize(16)
        .width('100%')
        .margin({ left: 10 })
      // 显示数学公式属性字符串
      Text(undefined, { controller: this.controller })
        .fontSize(24)
        .margin(10)
      Divider().margin(10)
      Text('化学描述：')
        .fontSize(16)
        .width('100%')
        .margin({ left: 10 })
      // 显示化学描述属性字符串
      Text(undefined, { controller: this.controller2 })
        .fontSize(24)
        .margin(10)
      Divider().margin(10)
      Text('物理单位：')
        .fontSize(16)
        .width('100%')
        .margin({ left: 10 })
      // 显示物理单位属性字符串
      Text(undefined, { controller: this.controller3 })
        .fontSize(24)
        .margin(10)
    }
    .width('100%')
  }
}
