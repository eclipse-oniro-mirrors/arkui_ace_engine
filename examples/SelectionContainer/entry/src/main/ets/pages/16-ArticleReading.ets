import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerController,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例16：文章阅读场景。
// 模拟新闻/文章阅读页，标题、作者、正文、摘要均可跨节点选中。
@Entry
@Component
struct ArticleReadingPage {
  private controller: SelectionContainerController = new SelectionContainerController();
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '文章阅读场景', subtitle: '标题+作者+正文跨节点选中' })

      Scroll() {
        Column({ space: 12 }) {
          Text('长按下方文章区域，可跨标题、作者信息和正文段落连续选中')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer({ controller: this.controller }) {
            Column({ space: 12 }) {
              Text('ArkUI 框架核心架构解析')
                .fontSize(22)
                .fontWeight(FontWeight.Bold)
              Text('作者：张三 · 2026年12月 · ArkUI 技术专栏')
                .fontSize(13)
                .fontColor($r('sys.color.font_secondary'))
              Divider().color($r('sys.color.comp_divider'))
              Text('ArkUI 是 OpenHarmony 的声明式 UI 开发框架，采用 ArkTS 语言，提供丰富的组件和布局能力。')
                .fontSize(16).lineHeight(24)
              Text('框架核心包括组件系统、布局引擎、渲染管线和状态管理四大模块，各模块协同工作实现高效 UI 渲染。')
                .fontSize(16).lineHeight(24)
              Text('组件系统基于 FrameNode + Pattern 架构，将 UI 描述、行为逻辑和渲染状态分离，支持组件复用和懒加载。')
                .fontSize(16).lineHeight(24)
              Text('布局引擎支持线性、弹性、网格、相对定位等多种布局，并通过测量-排列-绘制三阶段完成布局计算。')
                .fontSize(16).lineHeight(24)
              Text('渲染管线采用脏区域标记和按需重绘策略，通过 PipelineContext 调度帧任务，保证 UI 流畅度。')
                .fontSize(16).lineHeight(24)
            }.width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .caretColor('#007DFF')
          .selectedBackgroundColor('#33007DFF')
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(16)
          .width('100%')

          Row({ space: 12 }) {
            Button('清除选中')
              .onClick(() => {
                this.controller.clearTextSelection();
                this.selectedParts = [];
              })
          }.width('100%').justifyContent(FlexAlign.Center)

          Column({ space: 6 }) {
            Text('选中分段').fontSize(14).fontWeight(FontWeight.Medium)
            if (this.selectedParts.length === 0) {
              Text('（暂无选中）').fontSize(13).fontColor($r('sys.color.font_secondary'))
            } else {
              ForEach(this.selectedParts, (part: string, index: number) => {
                Text(`[${index + 1}] ${part}`).fontSize(13)
                  .fontColor($r('sys.color.font_secondary')).width('100%')
              }, (part: string, index: number) => `${index}-${part}`)
            }
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.copyResult.length === 0 ? '复制结果：无' : `复制结果：${this.copyResult}`)
              .fontSize(13).fontColor($r('sys.color.font_primary')).width('100%')
          }
          .width('100%').padding(12)
          .backgroundColor($r('sys.color.background_secondary')).borderRadius(10)
        }.width('100%').padding(12)
      }.layoutWeight(1)
    }.width('100%').height('100%').backgroundColor($r('sys.color.background_primary'))
  }
}
