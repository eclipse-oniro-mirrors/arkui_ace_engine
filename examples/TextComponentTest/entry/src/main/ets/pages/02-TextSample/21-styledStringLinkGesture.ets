// xxx.ets
// 属性字符串示例：GestureStyle富文本交互。
// GestureStyle用于为属性字符串的指定区间设置onClick（点击）与onLongPress（长按）事件，
// 使文本局部具备交互能力，常用于富文本中的超链接、话题标签等场景。
// 本示例为文本中的链接与话题标签分别绑定点击与长按事件，点击后高亮并记录提示。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_21_styledStringLinkGesture {
  @State tipText: string = '点击文本中的链接或话题试试';
  @State linkColor: ResourceColor = Color.Blue;
  @State tagColor: ResourceColor = Color.Orange;
  controller: TextController = new TextController();
  // 富文本内容：“了解详情”为链接，“#分布式技术#”为话题标签
  richString: MutableStyledString = new MutableStyledString(' HarmonyOS NEXT已发布， 了解详情 或参与 #分布式技术# 话题讨论。');

  // 为链接区间绑定点击/长按手势
  private applyLinkGesture(): void {
    let linkStart = this.richString.getString(0, this.richString.length).indexOf('了解详情');
    let tagStart = this.richString.getString(0, this.richString.length).indexOf('#分布式技术#');
    this.richString.setStyle({
      start: linkStart,
      length: 4,
      styledKey: StyledStringKey.GESTURE,
      styledValue: new GestureStyle({
        onClick: () => {
          this.linkColor = Color.Purple;
          this.tipText = '已点击链接“了解详情”，跳转文档页面';
        },
        onLongPress: () => {
          this.linkColor = Color.Red;
          this.tipText = '已长按链接“了解详情”，弹出菜单';
        }
      })
    });
    this.richString.setStyle({
      start: tagStart,
      length: 7,
      styledKey: StyledStringKey.GESTURE,
      styledValue: new GestureStyle({
        onClick: () => {
          this.tagColor = Color.Green;
          this.tipText = '已点击话题“#分布式技术#”，进入话题广场';
        },
        onLongPress: () => {
          this.tagColor = Color.Brown;
          this.tipText = '已长按话题“#分布式技术#”，复制话题内容';
        }
      })
    });
    // 链接与话题初始样式
    this.richString.setStyle({
      start: linkStart,
      length: 4,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Blue, fontWeight: FontWeight.Bold })
    });
    this.richString.setStyle({
      start: tagStart,
      length: 7,
      styledKey: StyledStringKey.FONT,
      styledValue: new TextStyle({ fontColor: Color.Orange })
    });
    this.controller.setStyledString(this.richString);
  }

  aboutToAppear(): void {
    this.applyLinkGesture();
  }

  build() {
    Column() {
      Text('GestureStyle富文本交互')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.tipText)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示带手势的富文本属性字符串
      Text(undefined, { controller: this.controller })
        .fontSize(18)
        .padding(12)
        .borderWidth(1)
        .borderRadius(8)
        .borderColor(Color.LightGray)
        .width(320)
      Divider().margin(10)
      // 颜色状态实时展示
      Column({ space: 5 }) {
        Text('链接当前颜色')
          .fontSize(14)
        Row()
          .width(40)
          .height(20)
          .borderRadius(4)
          .backgroundColor(this.linkColor)
        Text('话题当前颜色')
          .fontSize(14)
        Row()
          .width(40)
          .height(20)
          .borderRadius(4)
          .backgroundColor(this.tagColor)
      }
      .margin(10)
      Button('重置交互状态')
        .margin(10)
        .onClick(() => {
          this.linkColor = Color.Blue;
          this.tagColor = Color.Orange;
          this.tipText = '点击文本中的链接或话题试试';
          this.applyLinkGesture();
        })
    }
    .width('100%')
  }
}
