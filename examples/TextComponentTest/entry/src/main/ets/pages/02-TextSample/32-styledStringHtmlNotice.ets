// xxx.ets
// 属性字符串示例：fromHtml渲染系统公告卡片。
// StyledString.fromHtml可将HTML字符串解析为属性字符串并绑定到Text组件，
// 支持的标签包括<p>、<br>、<b>、<strong>、<i>、<em>、<u>、<s>、<del>、
// <sup>、<sub>、<a>以及部分style属性等。
// 本示例将一段含多种标签的公告HTML渲染为属性字符串，展示富文本公告效果。
@Entry
@Component
struct struct_02_TextSample_32_styledStringHtmlNotice {
  @State renderTip: string = '等待渲染';
  controller: TextController = new TextController();
  // 公告HTML内容：组合使用多种受支持标签
  @State noticeHtml: string =
    '<p><b>系统维护通知</b></p>' +
    '<p>平台将于本周六凌晨进行升级，预计持续 2 小时，期间部分功能暂停访问。</p>' +
    '<p>升级内容：<br>' +
    '<strong>1. 优化搜索响应速度</strong><br>' +
    '<em>2. 新增夜间阅读模式</em><br>' +
    '<u>3. 修复若干已知问题</u><br>' +
    '<s>4. 旧版接口将于本次升级后下线</s></p>' +
    '<p>详情见 <a href="https://www.example.com/notice">帮助中心</a>，' +
    '如有疑问请联系客服<sup>①</sup>。</p>';

  // 渲染HTML公告
  private async renderNotice(): Promise<void> {
    let styledString = await StyledString.fromHtml(this.noticeHtml);
    this.controller.setStyledString(styledString);
    this.renderTip = '已通过fromHtml渲染公告内容';
  }

  aboutToAppear(): void {
    this.renderNotice();
  }

  build() {
    Scroll() {
      Column() {
        Text('fromHtml渲染系统公告卡片')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .margin(15)
        Text('HTML中的b/strong/em/u/s/sup/a等标签转换为对应属性字符串样式')
          .fontSize(14)
          .fontColor(Color.Grey)
          .margin({ bottom: 15 })
        // 渲染公告卡片
        Column() {
          Text(undefined, { controller: this.controller })
            .fontSize(16)
            .width(320)
            .padding(14)
            .borderWidth(1)
            .borderRadius(10)
            .borderColor('#B0C4DE')
            .backgroundColor('#F0F6FF')
        }
        .alignItems(HorizontalAlign.Start)
        .width('100%')
        .margin({ left: 10 })
        Text(this.renderTip)
          .fontSize(13)
          .fontColor(Color.Green)
          .margin(10)
        Divider().margin(5)
        Text('原始HTML（可编辑后重新渲染）：')
          .fontSize(14)
          .width('100%')
          .margin({ left: 15 })
        TextArea({ text: this.noticeHtml, onChange: (value: string) => {
          this.noticeHtml = value;
          this.renderTip = 'HTML已修改，点击“重新渲染”查看效果';
        } })
          .width('90%')
          .height(100)
          .fontSize(11)
          .margin(10)
        Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Center }) {
          Button('重新渲染')
            .margin(5)
            .onClick(() => {
              this.renderNotice();
            })
          Button('恢复默认内容')
            .margin(5)
            .backgroundColor(Color.Orange)
            .onClick(() => {
              this.noticeHtml =
                '<p><b>系统维护通知</b></p>' +
                '<p>平台将于本周六凌晨进行升级，预计持续 2 小时，期间部分功能暂停访问。</p>' +
                '<p>升级内容：<br>' +
                '<strong>1. 优化搜索响应速度</strong><br>' +
                '<em>2. 新增夜间阅读模式</em><br>' +
                '<u>3. 修复若干已知问题</u><br>' +
                '<s>4. 旧版接口将于本次升级后下线</s></p>' +
                '<p>详情见 <a href="https://www.example.com/notice">帮助中心</a>，' +
                '如有疑问请联系客服<sup>①</sup>。</p>';
              this.renderNotice();
            })
        }
      }
      .width('100%')
    }
  }
}
