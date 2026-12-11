import { BackupExtensionAbility, BundleVersion } from '@kit.CoreFileKit';
import { hilog } from '@kit.PerformanceAnalysisKit';

export default class EntryBackupAbility extends BackupExtensionAbility {
  async onBackup(): Promise<void> {
    hilog.info(0x0000, 'SelectionContainer', '%{public}s', 'onBackup');
  }
  async onRestore(bundleVersion: BundleVersion): Promise<void> {
    hilog.info(0x0000, 'SelectionContainer', '%{public}s', 'onRestore');
  }
}
