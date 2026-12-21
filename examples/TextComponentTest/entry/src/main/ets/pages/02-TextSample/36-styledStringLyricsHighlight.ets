// xxx.ets
// 属性字符串示例：歌词逐行高亮切换。
// 通过replaceStyle可在运行时替换区间样式，实现文本局部样式的动态切换。
// 本示例模拟歌词播放场景：当前行放大加粗并着色，其余行保持灰色；
// 通过“上一行/下一行”按钮切换当前行，样式随行切换实时更新。
import { LengthMetrics } from '@kit.ArkUI';

@Entry
@Component
struct struct_02_TextSample_36_styledStringLyricsHighlight {
  @State currentLine: number = 0;
  @State playTip: string = '当前第1行';
  @State autoPlaying: boolean = false;
  private playTimer: number = -1;
  controller: TextController = new TextController();
  // 歌词全文（按\n分行）
  lyricsText: string =
    '晚风穿过旧街巷\n' +
    '灯火落在青石上\n' +
    '谁把故事轻轻唱\n' +
    '唱给远方的月亮';
  lyricsString: MutableStyledString = new MutableStyledString(this.lyricsText);
  // 每行的[起始位置, 长度]（\n不计入行长）
  lineRanges: number[][] = [[0, 7], [8, 7], [16, 7], [24, 7]];

  // 为指定行应用当前行/非当前行样式
  private refreshLineStyles(): void {
    for (let i = 0; i < this.lineRanges.length; i++) {
      let range = this.lineRanges[i];
      if (i === this.currentLine) {
        // 当前行：放大、加粗、高亮色
        this.lyricsString.replaceStyle({
          start: range[0],
          length: range[1],
          styledKey: StyledStringKey.FONT,
          styledValue: new TextStyle({
            fontSize: LengthMetrics.vp(24),
            fontWeight: FontWeight.Bold,
            fontColor: Color.DeepSkyBlue
          })
        });
      } else {
        // 其余行：灰色常规
        this.lyricsString.replaceStyle({
          start: range[0],
          length: range[1],
          styledKey: StyledStringKey.FONT,
          styledValue: new TextStyle({
            fontSize: LengthMetrics.vp(16),
            fontWeight: FontWeight.Normal,
            fontColor: Color.Grey
          })
        });
      }
    }
    this.controller.setStyledString(this.lyricsString);
    this.playTip = '当前第' + (this.currentLine + 1) + '行';
  }

  aboutToAppear(): void {
    this.refreshLineStyles();
  }

  build() {
    Column() {
      Text('歌词逐行高亮切换')
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin(15)
      Text(this.playTip)
        .fontSize(14)
        .fontColor(Color.Grey)
        .margin({ bottom: 15 })
      // 显示歌词
      Text(undefined, { controller: this.controller })
        .textAlign(TextAlign.Center)
        .width(300)
        .padding(15)
        .borderWidth(1)
        .borderRadius(12)
        .borderColor('#DDA0DD')
        .backgroundColor('#FDF5FF')
      Divider().margin(10)
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
        Button('上一行')
          .margin(5)
          .onClick(() => {
            if (this.currentLine > 0) {
              this.currentLine--;
              this.refreshLineStyles();
            }
          })
        Button('下一行')
          .margin(5)
          .onClick(() => {
            if (this.currentLine < this.lineRanges.length - 1) {
              this.currentLine++;
              this.refreshLineStyles();
            }
          })
        Button('回到开头')
          .margin(5)
          .backgroundColor(Color.Orange)
          .onClick(() => {
            this.currentLine = 0;
            this.refreshLineStyles();
          })
      }
      // 行号指示
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
        ForEach(this.lineRanges, (range: number[], index: number) => {
          Text('第' + (index + 1) + '行')
            .fontSize(13)
            .fontColor(index === this.currentLine ? Color.DeepSkyBlue : Color.Grey)
            .padding(6)
            .margin(4)
            .borderRadius(10)
            .borderWidth(1)
            .borderColor(index === this.currentLine ? Color.DeepSkyBlue : Color.LightGray)
            .onClick(() => {
              this.currentLine = index;
              this.refreshLineStyles();
            })
        }, (range: number[], index: number) => index.toString())
      }
      .margin({ top: 5 })
      // 自动播放：按行自动推进
      Button(this.autoPlaying ? '停止自动播放' : '自动播放')
        .margin(10)
        .backgroundColor(this.autoPlaying ? Color.Red : Color.Green)
        .onClick(() => {
          this.toggleAutoPlay();
        })
    }
    .width('100%')
  }

  // 切换自动播放状态：以playTimer实际存在与否为准，开启前先清理旧定时器，避免叠加
  private toggleAutoPlay(): void {
    if (this.playTimer >= 0) {
      clearInterval(this.playTimer);
      this.playTimer = -1;
      this.autoPlaying = false;
      this.playTip = '已停止自动播放，当前第' + (this.currentLine + 1) + '行';
    } else {
      // 防御性清理：即使标志位异常也确保不存在遗留定时器
      this.playTimer = setInterval(() => {
        this.currentLine = (this.currentLine + 1) % this.lineRanges.length;
        this.refreshLineStyles();
      }, 1500);
      this.autoPlaying = true;
    }
  }

  aboutToDisappear(): void {
    if (this.playTimer >= 0) {
      clearInterval(this.playTimer);
      this.playTimer = -1;
      this.autoPlaying = false;
    }
  }
}
