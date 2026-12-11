import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { common, ConfigurationConstant } from '@kit.AbilityKit';
import { SAMPLE_PARAGRAPHS, SAMPLE_TAG } from '../common/SampleData';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例11：深色模式适配。
// caretColor / selectedBackgroundColor 使用 $r 资源引用，跟随系统深浅色模式切换；
// 同时提供按钮在应用内手动切换浅色 / 深色 / 跟随系统。
@Entry
@Component
struct DarkModeThemePage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';
  @State modeLabel: string = '跟随系统';
  private context?: common.UIAbilityContext;

  aboutToAppear(): void {
    this.context = getContext(this) as common.UIAbilityContext;
  }

  setMode(mode: string): void {
    if (!this.context) {
      return;
    }
    if (mode === 'light') {
      this.context.getApplicationContext().setColorMode(ConfigurationConstant.ColorMode.COLOR_MODE_LIGHT);
      this.modeLabel = '浅色模式';
    } else if (mode === 'dark') {
      this.context.getApplicationContext().setColorMode(ConfigurationConstant.ColorMode.COLOR_MODE_DARK);
      this.modeLabel = '深色模式';
    } else {
      this.context.getApplicationContext().setColorMode(ConfigurationConstant.ColorMode.COLOR_MODE_NOT_SET);
      this.modeLabel = '跟随系统';
    }
  }

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '深色模式与主题色适配', subtitle: '资源引用颜色跟随系统主题' })

      Scroll() {
        Column({ space: 12 }) {
          Row({ space: 12 }) {
            Button('浅色')
              .onClick(() => this.setMode('light'))
            Button('深色')
              .onClick(() => this.setMode('dark'))
            Button('跟随系统')
              .onClick(() => this.setMode('system'))
          }
          .width('100%')
          .justifyContent(FlexAlign.Center)

          Text(`当前模式：${this.modeLabel}（手柄/底板颜色使用 $r 资源，自动适配）`)
            .fontSize(13)
            .fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              Text(SAMPLE_PARAGRAPHS[0]).fontSize(17).lineHeight(24)
              Text(SAMPLE_PARAGRAPHS[1]).fontSize(17).lineHeight(24)
              Text(SAMPLE_PARAGRAPHS[2]).fontSize(17).lineHeight(24)
            }
            .width('100%')
          }
          .copyOption(CopyOptions.InApp)
          .textJoinStyle(SelectionContainerTextJoinStyle.NEWLINE)
          .caretColor($r('sys.color.brand'))
          .selectedBackgroundColor($r('sys.color.brand'))
          .onTextSelectionChange((value: Array<string>) => {
            this.selectedParts = value;
          })
          .onCopy((value: string) => {
            this.copyResult = value;
          })
          .border({ width: 1, color: $r('sys.color.comp_divider') })
          .borderRadius(10)
          .padding(12)
          .width('100%')

          Column({ space: 6 }) {
            Text('选中分段')
              .fontSize(14)
              .fontWeight(FontWeight.Medium)
            if (this.selectedParts.length === 0) {
              Text('（暂无选中）')
                .fontSize(13)
                .fontColor($r('sys.color.font_secondary'))
            } else {
              ForEach(this.selectedParts, (part: string, index: number) => {
                Text(`[${index + 1}] ${part}`)
                  .fontSize(13)
                  .fontColor($r('sys.color.font_secondary'))
                  .width('100%')
              }, (part: string, index: number) => `${index}-${part}`)
            }
            Divider().margin({ top: 4, bottom: 4 })
            Text(this.copyResult.length === 0 ? '复制结果：无' : `复制结果：${this.copyResult}`)
              .fontSize(13)
              .fontColor($r('sys.color.font_primary'))
              .width('100%')
          }
          .width('100%')
          .padding(12)
          .backgroundColor($r('sys.color.background_secondary'))
          .borderRadius(10)
        }
        .width('100%')
        .padding(12)
      }
      .layoutWeight(1)
    }
    .width('100%')
    .height('100%')
    .backgroundColor($r('sys.color.background_primary'))
  }
}
