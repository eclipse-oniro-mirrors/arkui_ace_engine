import { AbilityConstant, ConfigurationConstant, UIAbility, Want } from '@kit.AbilityKit';
import { hilog } from '@kit.PerformanceAnalysisKit';
import { window } from '@kit.ArkUI';

const DOMAIN = 0x0000;

export default class EntryAbility extends UIAbility {
  onCreate(want: Want, launchParam: AbilityConstant.LaunchParam): void {
    this.context.getApplicationContext().setColorMode(ConfigurationConstant.ColorMode.COLOR_MODE_NOT_SET);
    hilog.info(DOMAIN, 'SelectionContainer', '%{public}s', 'onCreate');
  }
  onDestroy(): void {
    hilog.info(DOMAIN, 'SelectionContainer', '%{public}s', 'onDestroy');
  }
  onWindowStageCreate(windowStage: window.WindowStage): void {
    hilog.info(DOMAIN, 'SelectionContainer', '%{public}s', 'onWindowStageCreate');
    windowStage.loadContent('pages/Index', (err) => {
      if (err.code) {
        hilog.error(DOMAIN, 'SelectionContainer', 'Failed to load: %{public}s', JSON.stringify(err));
        return;
      }
      hilog.info(DOMAIN, 'SelectionContainer', '%{public}s', 'load content succeeded');
    });
  }
  onWindowStageDestroy(): void {
    hilog.info(DOMAIN, 'SelectionContainer', '%{public}s', 'onWindowStageDestroy');
  }
  onForeground(): void {
    hilog.info(DOMAIN, 'SelectionContainer', '%{public}s', 'onForeground');
  }
  onBackground(): void {
    hilog.info(DOMAIN, 'SelectionContainer', '%{public}s', 'onBackground');
  }
}
