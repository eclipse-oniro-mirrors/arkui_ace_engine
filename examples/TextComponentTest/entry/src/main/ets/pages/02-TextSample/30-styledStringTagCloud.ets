// xxx.ets
// 属性字符串示例：GestureStyle标签云交互。
// GestureStyle可为属性字符串的不同区间分别绑定onClick与onLongPress事件，
// 结合setStyle分区间叠加字体样式，可实现整行文本中多个可交互的标签区域。
// 本示例构建一组标签云：每个标签独立响应点击（选中计数+变色）与长按（重置）。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_30_styledStringTagCloud {
  @State tipText: string = '点击标签选中并计数，长按标签取消选中';
  @State selectedCount: number = 0;
  controller: TextController = new TextController();
  // 标签云文本：标签之间以空格分隔
  tagCloudText: string = ' 摄影  旅行  美食  跑步  编程  阅读';
  tagCloudString: MutableStyledString = new MutableStyledString(this.tagCloudText);
  // 标签选中状态：0未选中 1选中
  tagStates: number[] = [0, 0, 0, 0, 0, 0];
  // 标签在字符串中的起始位置与长度
  tagPositions: number[][] = [
    [1, 2], [5, 2], [9, 2], [13, 2], [17, 2], [21, 2]
  ];

  aboutToAppear(): void {
    this.applyTagStyles();
  }

  // 为所有标签应用字体样式与手势
  private applyTagStyles(): void {
    for (let i = 0; i < this.tagPositions.length; i++) {
      let pos = this.tagPositions[i];
      // 标签基础样式：未选中灰色，选中蓝色加粗
      this.tagCloudString.setStyle({
        start: pos[0],
        length: pos[1],
        styledKey: StyledStringKey.FONT,
        styledValue: new TextStyle({
          fontColor: this.tagStates[i] === 1 ? Color.Blue : Color.Grey,
          fontWeight: this.tagStates[i] === 1 ? FontWeight.Bold : FontWeight.Normal,
          fontSize: LengthMetrics.vp(18)
        })
      });
      // 标签手势：点击选中计数，长按取消选中
      this.tagCloudString.setStyle({
        start: pos[0],
        length: pos[1],
        styledKey: StyledStringKey.GESTURE,
        styledValue: new GestureStyle({
          onClick: () => {
            if (this.tagStates[i] === 0) {
              this.tagStates[i] = 1;
              this.selectedCount++;
              this.tipText = '已选中“' + this.tagCloudText.substring(pos[0], pos[0] + pos[1])
                + '”，共选中' + this.selectedCount + '个';
            } else {
              this.tipText = '“' + this.tagCloudText.substring(pos[0], pos[0] + pos[1]) + '”已处于选中状态';
            }
            this.applyTagStyles();
          },
          onLongPress: () => {
            if (this.tagStates[i] === 1) {
              this.tagStates[i] = 0;
              this.selectedCount = Math.max(0, this.selectedCount - 1);
              this.tipText = '已取消“' + this.tagCloudText.substring(pos[0], pos[0] + pos[1]) + '”的选中';
              this.applyTagStyles();
            }
          }
        })
      });
    }
    this.controller.setStyledString(this.tagCloudString);
  }

  // 全部重置
  private resetAll(): void {
    for (let i = 0; i < this.tagStates.length; i++) {
      this.tagStates[i] = 0;
    }
    this.selectedCount = 0;
    this.tipText = '已重置全部标签';
    this.applyTagStyles();
  }

  build() {
    Column() {
      Text('GestureStyle标签云交互')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.tipText)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示标签云
      Text(undefined, { controller: this.controller })
        .fontSize(18)
        .padding(15)
        .borderWidth(1)
        .borderRadius(10)
        .borderColor(Color.LightGray)
        .backgroundColor('#FAFAFA')
      Text('已选中：' + this.selectedCount + ' 个标签')
        .fontSize(14)
        .margin(10)
      Button('重置全部')
        .backgroundColor(Color.Orange)
        .margin(10)
        .onClick(() => {
          this.resetAll();
        })
    }
    .width('100%')
  }
}
