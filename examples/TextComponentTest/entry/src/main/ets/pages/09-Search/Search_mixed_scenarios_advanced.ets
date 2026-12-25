// Search 接口混合进阶场景演示。以本地 Search_mixed_scenarios.ets 的结构为参考。
// 所有结果均为本地演示数据，不发起网络请求，运行在 operate 环境下验证。
// 输入法附加配置、自定义键盘、选区菜单、拖拽预览需要在设备上交互验证。
// 本文件不依赖网络与外部资源，全部状态在组件内部维护。

@Entry
@Component
struct SearchMixedScenariosAdvanced {
  @State scene: number = 0;
  private names: string[] = ['行程规划', '档案管理', '门诊挂号', '物流跟踪', 'operate 控制台', '受保护查询'];

  build() {
    Column({ space: 8 }) {
      Text('Search 接口混合进阶场景').fontSize(24).fontWeight(FontWeight.Bold)
      Row({ space: 4 }) {
        ForEach(this.names, (name: string, index: number) => {
          Button(name)
            .fontSize(11)
            .onClick(() => {
              this.scene = index;
            })
        })
      }
      if (this.scene === 0) {
        TravelPlanScene()
      } else if (this.scene === 1) {
        ArchiveManageScene()
      } else if (this.scene === 2) {
        ClinicRegisterScene()
      } else if (this.scene === 3) {
        ParcelTrackScene()
      } else if (this.scene === 4) {
        OperateConsoleScene()
      } else {
        GuardedQueryScene()
      }
    }
    .padding(12)
    .width('100%')
    .height('100%')
  }
}
// 场景1：行程规划。每个输入框有独立控制器、结果和选区。
@Component
struct TravelPlanScene {
  @State dark: boolean = false;
  @State large: boolean = false;
  @State locked: boolean = false;
  @State status: string = '等待操作';
  @State events: string[] = [];
  private serial: number = 0;

  record(message: string): void {
    this.serial += 1;
    this.events = [this.serial.toString() + ': ' + message, ...this.events].slice(0, 8);
  }
  @State value0: string = '北京南';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = '上海虹桥';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = 'G1021 二等座';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  @State value3: string = '靠窗 静音';
  @State result3: string = '';
  @State start3: number = 0;
  @State end3: number = 0;
  private controller3: SearchController = new SearchController();
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('行程规划').fontSize(22)
        Text(this.status).fontSize(14)
        Row({ space: 8 }) {
          Button('切换主题').onClick(() => {
            this.dark = !this.dark;
          })
          Button('切换字号').onClick(() => {
            this.large = !this.large;
          })
          Button(this.locked ? '解除保护' : '保护输入').onClick(() => {
            this.locked = !this.locked;
          })
        }
        // 输入组1：图标样式、按钮字号与插入拦截混合使用。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入行程出发站', controller: this.controller0 })
            .searchButton('查询', { fontSize: '14vp' })
            .searchIcon({ size: 20, color: this.dark ? '#FFD700' : '#4D7CFF' })
            .stopBackPress(true)
            .enableKeyboardOnFocus(true)
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value0 = value;
              this.result0 = '';
              this.status = '输入组1内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result0 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组1：' + query);
              this.controller0.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start0 = Math.max(0, start);
              this.end0 = Math.max(0, end);
            })
            .inputFilter('[a-zA-Z0-9\u4e00-\u9fa5 ]')
            .onWillInsert((info: InsertValue) => {
              const accepted = !this.locked && info.insertValue.indexOf('危险') < 0;
              if (!accepted) {
                this.status = '行程输入被拦截';
              }
              return accepted;
            })
            .onDidInsert((info: InsertValue) => {
              this.record('已插入：' + info.insertValue);
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller0.setTextSelection(0, this.value0.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller0.caretPosition(this.value0.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value0 = '';
                this.result0 = '';
                this.start0 = 0;
                this.end0 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value0 = '北京南';
                this.result0 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result0 = this.value0.substring(this.start0, this.end0);
            })
          }
          Text('选区：' + this.start0 + ' - ' + this.end0).fontSize(12)
          Text(this.result0).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组2：常驻取消按钮、居中对齐与提交类型混合使用。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入行程到达站', controller: this.controller1 })
            .searchButton('查询')
            .cancelButton({ style: CancelButtonStyle.CONSTANT, icon: { src: $r('sys.media.ohos_ic_public_cancel_filled') } })
            .textAlign(TextAlign.Center)
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .enterKeyType(EnterKeyType.Go)
            .onChange((value: string) => {
              this.value1 = value;
              this.result1 = '';
              this.status = '输入组2内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result1 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组2：' + query);
              this.controller1.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start1 = Math.max(0, start);
              this.end1 = Math.max(0, end);
            })
            .inputFilter('[a-zA-Z0-9\u4e00-\u9fa5 ]')
            .onWillInsert((info: InsertValue) => {
              const accepted = !this.locked && info.insertValue.indexOf('危险') < 0;
              if (!accepted) {
                this.status = '行程输入被拦截';
              }
              return accepted;
            })
            .onDidInsert((info: InsertValue) => {
              this.record('已插入：' + info.insertValue);
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller1.setTextSelection(0, this.value1.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller1.caretPosition(this.value1.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value1 = '';
                this.result1 = '';
                this.start1 = 0;
                this.end1 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value1 = '上海虹桥';
                this.result1 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result1 = this.value1.substring(this.start1, this.end1);
            })
          }
          Text('选区：' + this.start1 + ' - ' + this.end1).fontSize(12)
          Text(this.result1).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组3：字间距、返回键拦截与插入回调混合使用。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入车次与席位', controller: this.controller2 })
            .searchButton('检票')
            .textAlign(TextAlign.Start)
            .stopBackPress(false)
            .letterSpacing(this.large ? 2 : 0)
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Send)
            .onChange((value: string) => {
              this.value2 = value;
              this.result2 = '';
              this.status = '输入组3内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result2 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组3：' + query);
              this.controller2.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start2 = Math.max(0, start);
              this.end2 = Math.max(0, end);
            })
            .inputFilter('[a-zA-Z0-9\u4e00-\u9fa5 ]')
            .onWillInsert((info: InsertValue) => {
              const accepted = !this.locked && info.insertValue.indexOf('危险') < 0;
              if (!accepted) {
                this.status = '行程输入被拦截';
              }
              return accepted;
            })
            .onDidInsert((info: InsertValue) => {
              this.record('已插入：' + info.insertValue);
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller2.setTextSelection(0, this.value2.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller2.caretPosition(this.value2.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value2 = '';
                this.result2 = '';
                this.start2 = 0;
                this.end2 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value2 = 'G1021 二等座';
                this.result2 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result2 = this.value2.substring(this.start2, this.end2);
            })
          }
          Text('选区：' + this.start2 + ' - ' + this.end2).fontSize(12)
          Text(this.result2).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组4：按钮字号、图标样式与插入拦截混合使用。
        Column({ space: 8 }) {
          Text('输入组 4').fontWeight(FontWeight.Bold)
          Search({ value: this.value3, placeholder: '请输入出行备注', controller: this.controller3 })
            .searchButton('保存', { fontSize: '12vp' })
            .searchIcon({ size: 24, color: this.dark ? '#88CCAA' : '#228866' })
            .stopBackPress(true)
            .enableKeyboardOnFocus(true)
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value3 = value;
              this.result3 = '';
              this.status = '输入组4内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result3 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组4：' + query);
              this.controller3.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start3 = Math.max(0, start);
              this.end3 = Math.max(0, end);
            })
            .inputFilter('[a-zA-Z0-9\u4e00-\u9fa5 ]')
            .onWillInsert((info: InsertValue) => {
              const accepted = !this.locked && info.insertValue.indexOf('危险') < 0;
              if (!accepted) {
                this.status = '行程输入被拦截';
              }
              return accepted;
            })
            .onDidInsert((info: InsertValue) => {
              this.record('已插入：' + info.insertValue);
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller3.setTextSelection(0, this.value3.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller3.caretPosition(this.value3.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value3 = '';
                this.result3 = '';
                this.start3 = 0;
                this.end3 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value3 = '靠窗 静音';
                this.result3 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result3 = this.value3.substring(this.start3, this.end3);
            })
          }
          Text('选区：' + this.start3 + ' - ' + this.end3).fontSize(12)
          Text(this.result3).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        Text('最近事件').fontSize(18)
        ForEach(this.events, (event: string) => {
          Text(event).fontSize(12).width('100%')
        })
        Button('清空事件日志').onClick(() => {
          this.events = [];
        })
      }
      .padding(8)
      .width('100%')
    }
    .layoutWeight(1)
  }
}
// 场景2：档案管理。每个输入框有独立控制器、结果和选区。
@Component
struct ArchiveManageScene {
  @State dark: boolean = false;
  @State large: boolean = false;
  @State locked: boolean = false;
  @State status: string = '等待操作';
  @State events: string[] = [];
  private serial: number = 0;

  record(message: string): void {
    this.serial += 1;
    this.events = [this.serial.toString() + ': ' + message, ...this.events].slice(0, 8);
  }
  @State value0: string = 'DA-2026-0001';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = '档案室B区';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = '案卷标题关键词';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('档案管理').fontSize(22)
        Text(this.status).fontSize(14)
        Row({ space: 8 }) {
          Button('切换主题').onClick(() => {
            this.dark = !this.dark;
          })
          Button('切换字号').onClick(() => {
            this.large = !this.large;
          })
          Button(this.locked ? '解除保护' : '保护输入').onClick(() => {
            this.locked = !this.locked;
          })
        }
        // 输入组1：禁止复制、菜单拦截与拖拽混合使用。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入档案编号', controller: this.controller0 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value0 = value;
              this.result0 = '';
              this.status = '输入组1内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result0 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组1：' + query);
              this.controller0.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start0 = Math.max(0, start);
              this.end0 = Math.max(0, end);
            })
            .copyOption(CopyOptions.None)
            .onCopy((value: string) => {
              this.record('复制：' + value);
            })
            .onCut((value: string) => {
              this.record('剪切：' + value);
            })
            .onWillCopy((value: string) => {
              this.record('复制前拦截：' + value);
              return false;
            })
            .selectionMenuHidden(this.locked)
            .editMenuOptions({
              onCreateMenu: (items: Array<TextMenuItem>) => {
                this.record('创建选区菜单：' + items.length + ' 项');
                return items;
              },
              onMenuItemClick: (menuItem: TextMenuItem, textRange: TextRange) => {
                this.record('菜单点击：' + textRange.start + ' - ' + textRange.end);
                if (menuItem.id.equals(TextMenuItemId.COPY)) {
                  this.status = '复制菜单已被拦截';
                  return true;
                }
                return false;
              }
            })
            .draggable(true)
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller0.setTextSelection(0, this.value0.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller0.caretPosition(this.value0.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value0 = '';
                this.result0 = '';
                this.start0 = 0;
                this.end0 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value0 = 'DA-2026-0001';
                this.result0 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result0 = this.value0.substring(this.start0, this.end0);
            })
          }
          Text('选区：' + this.start0 + ' - ' + this.end0).fontSize(12)
          Text(this.result0).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组2：应用内复制与剪切拦截混合使用。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入档案室分区', controller: this.controller1 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value1 = value;
              this.result1 = '';
              this.status = '输入组2内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result1 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组2：' + query);
              this.controller1.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start1 = Math.max(0, start);
              this.end1 = Math.max(0, end);
            })
            .copyOption(CopyOptions.InApp)
            .onCopy((value: string) => {
              this.record('复制：' + value);
            })
            .onCut((value: string) => {
              this.record('剪切：' + value);
            })
            .onWillCut((value: string) => {
              this.record('剪切前拦截：' + value);
              return false;
            })
            .selectionMenuHidden(this.locked)
            .editMenuOptions({
              onCreateMenu: (items: Array<TextMenuItem>) => {
                this.record('创建选区菜单：' + items.length + ' 项');
                return items;
              }
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller1.setTextSelection(0, this.value1.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller1.caretPosition(this.value1.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value1 = '';
                this.result1 = '';
                this.start1 = 0;
                this.end1 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value1 = '档案室B区';
                this.result1 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result1 = this.value1.substring(this.start1, this.end1);
            })
          }
          Text('选区：' + this.start1 + ' - ' + this.end1).fontSize(12)
          Text(this.result1).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组3：本机复制与菜单放行混合使用。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入案卷关键词', controller: this.controller2 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value2 = value;
              this.result2 = '';
              this.status = '输入组3内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result2 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组3：' + query);
              this.controller2.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start2 = Math.max(0, start);
              this.end2 = Math.max(0, end);
            })
            .copyOption(CopyOptions.LocalDevice)
            .onCopy((value: string) => {
              this.record('复制：' + value);
            })
            .onCut((value: string) => {
              this.record('剪切：' + value);
            })
            .selectionMenuHidden(this.locked)
            .editMenuOptions({
              onMenuItemClick: (menuItem: TextMenuItem, textRange: TextRange) => {
                this.record('菜单放行：' + textRange.start + ' - ' + textRange.end);
                return false;
              }
            })
            .draggable(this.locked)
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller2.setTextSelection(0, this.value2.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller2.caretPosition(this.value2.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value2 = '';
                this.result2 = '';
                this.start2 = 0;
                this.end2 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value2 = '案卷标题关键词';
                this.result2 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result2 = this.value2.substring(this.start2, this.end2);
            })
          }
          Text('选区：' + this.start2 + ' - ' + this.end2).fontSize(12)
          Text(this.result2).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        Text('最近事件').fontSize(18)
        ForEach(this.events, (event: string) => {
          Text(event).fontSize(12).width('100%')
        })
        Button('清空事件日志').onClick(() => {
          this.events = [];
        })
      }
      .padding(8)
      .width('100%')
    }
    .layoutWeight(1)
  }
}
// 场景3：门诊挂号。每个输入框有独立控制器、结果和选区。
@Component
struct ClinicRegisterScene {
  @State dark: boolean = false;
  @State large: boolean = false;
  @State locked: boolean = false;
  @State status: string = '等待操作';
  @State events: string[] = [];
  private serial: number = 0;

  record(message: string): void {
    this.serial += 1;
    this.events = [this.serial.toString() + ': ' + message, ...this.events].slice(0, 8);
  }
  @State value0: string = 'A1206';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = 'B3307';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = 'C5809';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  @Builder
  codeKeyboard(controller: SearchController) {
    Column({ space: 8 }) {
      Row({ space: 6 }) {
        Button('退格').onClick(() => {
          controller.deleteBackward();
        })
        Button('收起').onClick(() => {
          controller.stopEditing();
        })
      }
      Text('点击字符插入；有选区时替换选中内容')
      Row({ space: 4 }) {
        ForEach(['0', '1', '2', '3', '4', '5', '6', '7', '8', '9'], (digit: string) => {
          Button(digit).fontSize(12).onClick(() => {
            this.insertChar(controller, digit);
          })
        })
      }
      Row({ space: 4 }) {
        ForEach(['A', 'B', 'C', 'D', 'E', 'F'], (letter: string) => {
          Button(letter).fontSize(12).onClick(() => {
            this.insertChar(controller, letter);
          })
        })
      }
    }.padding(12).backgroundColor('#EEEEEE')
  }

  insertChar(controller: SearchController, ch: string): void {
    if (this.locked) {
      this.status = '输入保护已开启';
      return;
    }
    if (controller === this.controller0) {
      const start = Math.max(0, Math.min(this.start0, this.value0.length));
      const end = Math.max(start, Math.min(this.end0, this.value0.length));
      const next = this.value0.substring(0, start) + ch + this.value0.substring(end);
      if (next.length <= 12) {
        this.value0 = next;
        this.start0 = start + 1;
        this.end0 = start + 1;
        controller.caretPosition(start + 1);
      }
    }
    if (controller === this.controller1) {
      const start = Math.max(0, Math.min(this.start1, this.value1.length));
      const end = Math.max(start, Math.min(this.end1, this.value1.length));
      const next = this.value1.substring(0, start) + ch + this.value1.substring(end);
      if (next.length <= 12) {
        this.value1 = next;
        this.start1 = start + 1;
        this.end1 = start + 1;
        controller.caretPosition(start + 1);
      }
    }
    if (controller === this.controller2) {
      const start = Math.max(0, Math.min(this.start2, this.value2.length));
      const end = Math.max(start, Math.min(this.end2, this.value2.length));
      const next = this.value2.substring(0, start) + ch + this.value2.substring(end);
      if (next.length <= 12) {
        this.value2 = next;
        this.start2 = start + 1;
        this.end2 = start + 1;
        controller.caretPosition(start + 1);
      }
    }
  }
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('门诊挂号').fontSize(22)
        Text(this.status).fontSize(14)
        Row({ space: 8 }) {
          Button('切换主题').onClick(() => {
            this.dark = !this.dark;
          })
          Button('切换字号').onClick(() => {
            this.large = !this.large;
          })
          Button(this.locked ? '解除保护' : '保护输入').onClick(() => {
            this.locked = !this.locked;
          })
        }
        // 输入组1：自定义键盘、插入与删除回调混合使用。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入挂号凭证码', controller: this.controller0 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(12)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value0 = value;
              this.result0 = '';
              this.status = '输入组1内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result0 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组1：' + query);
              this.controller0.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start0 = Math.max(0, start);
              this.end0 = Math.max(0, end);
            })
            .inputFilter('[A-Z0-9]')
            .customKeyboard(this.codeKeyboard(this.controller0), { supportAvoidance: true })
            .onWillInsert((info: InsertValue) => {
              return !this.locked && /^[A-Z0-9]+$/.test(info.insertValue);
            })
            .onWillDelete((info: DeleteValue) => {
              this.record('请求删除：' + info.deleteValue + ' 方向 ' + info.direction);
              return !this.locked;
            })
            .onDidDelete((info: DeleteValue) => {
              this.record('已删除：偏移 ' + info.deleteOffset);
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller0.setTextSelection(0, this.value0.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller0.caretPosition(this.value0.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value0 = '';
                this.result0 = '';
                this.start0 = 0;
                this.end0 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value0 = 'A1206';
                this.result0 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result0 = this.value0.substring(this.start0, this.end0);
            })
          }
          Text('选区：' + this.start0 + ' - ' + this.end0).fontSize(12)
          Text(this.result0).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组2：自定义键盘、插入与删除回调混合使用。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入挂号凭证码', controller: this.controller1 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(12)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value1 = value;
              this.result1 = '';
              this.status = '输入组2内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result1 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组2：' + query);
              this.controller1.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start1 = Math.max(0, start);
              this.end1 = Math.max(0, end);
            })
            .inputFilter('[A-Z0-9]')
            .customKeyboard(this.codeKeyboard(this.controller1), { supportAvoidance: true })
            .onWillInsert((info: InsertValue) => {
              return !this.locked && /^[A-Z0-9]+$/.test(info.insertValue);
            })
            .onWillDelete((info: DeleteValue) => {
              this.record('请求删除：' + info.deleteValue + ' 方向 ' + info.direction);
              return !this.locked;
            })
            .onDidDelete((info: DeleteValue) => {
              this.record('已删除：偏移 ' + info.deleteOffset);
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller1.setTextSelection(0, this.value1.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller1.caretPosition(this.value1.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value1 = '';
                this.result1 = '';
                this.start1 = 0;
                this.end1 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value1 = 'B3307';
                this.result1 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result1 = this.value1.substring(this.start1, this.end1);
            })
          }
          Text('选区：' + this.start1 + ' - ' + this.end1).fontSize(12)
          Text(this.result1).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组3：自定义键盘、插入与删除回调混合使用。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入挂号凭证码', controller: this.controller2 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(12)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value2 = value;
              this.result2 = '';
              this.status = '输入组3内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result2 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组3：' + query);
              this.controller2.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start2 = Math.max(0, start);
              this.end2 = Math.max(0, end);
            })
            .inputFilter('[A-Z0-9]')
            .customKeyboard(this.codeKeyboard(this.controller2), { supportAvoidance: true })
            .onWillInsert((info: InsertValue) => {
              return !this.locked && /^[A-Z0-9]+$/.test(info.insertValue);
            })
            .onWillDelete((info: DeleteValue) => {
              this.record('请求删除：' + info.deleteValue + ' 方向 ' + info.direction);
              return !this.locked;
            })
            .onDidDelete((info: DeleteValue) => {
              this.record('已删除：偏移 ' + info.deleteOffset);
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller2.setTextSelection(0, this.value2.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller2.caretPosition(this.value2.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value2 = '';
                this.result2 = '';
                this.start2 = 0;
                this.end2 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value2 = 'C5809';
                this.result2 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result2 = this.value2.substring(this.start2, this.end2);
            })
          }
          Text('选区：' + this.start2 + ' - ' + this.end2).fontSize(12)
          Text(this.result2).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        Text('最近事件').fontSize(18)
        ForEach(this.events, (event: string) => {
          Text(event).fontSize(12).width('100%')
        })
        Button('清空事件日志').onClick(() => {
          this.events = [];
        })
      }
      .padding(8)
      .width('100%')
    }
    .layoutWeight(1)
  }
}
// 场景4：物流跟踪。每个输入框有独立控制器、结果和选区。
@Component
struct ParcelTrackScene {
  @State dark: boolean = false;
  @State large: boolean = false;
  @State locked: boolean = false;
  @State status: string = '等待操作';
  @State events: string[] = [];
  private serial: number = 0;

  record(message: string): void {
    this.serial += 1;
    this.events = [this.serial.toString() + ': ' + message, ...this.events].slice(0, 8);
  }
  @State value0: string = 'SF20301215001 广东深圳转运中心 English 0123456789 已发出';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = '中文 English 混排运单长文本用于验证滚动与选区末尾定位';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = 'Search mixed 运单第三组 9876543210 派送中';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('物流跟踪').fontSize(22)
        Text(this.status).fontSize(14)
        Row({ space: 8 }) {
          Button('切换主题').onClick(() => {
            this.dark = !this.dark;
          })
          Button('切换字号').onClick(() => {
            this.large = !this.large;
          })
          Button(this.locked ? '解除保护' : '保护输入').onClick(() => {
            this.locked = !this.locked;
          })
        }
        // 输入组1：自动间距、标点压缩与滚动条混合使用。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入物流跟踪内容', controller: this.controller0 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(200)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value0 = value;
              this.result0 = '';
              this.status = '输入组1内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result0 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组1：' + query);
              this.controller0.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start0 = Math.max(0, start);
              this.end0 = Math.max(0, end);
            })
            .enableAutoSpacing(true)
            .textDirection(TextDirection.AUTO)
            .compressLeadingPunctuation(true)
            .scrollBarWidth(2)
            .scrollBarColor('#888888')
            .onContentScroll((x: number, y: number) => {
              this.status = '滚动偏移：' + x.toFixed(1) + ', ' + y.toFixed(1);
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller0.setTextSelection(0, this.value0.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller0.caretPosition(this.value0.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value0 = '';
                this.result0 = '';
                this.start0 = 0;
                this.end0 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value0 = 'SF20301215001 广东深圳转运中心 English 0123456789 已发出';
                this.result0 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result0 = this.value0.substring(this.start0, this.end0);
            })
          }
          Text('选区：' + this.start0 + ' - ' + this.end0).fontSize(12)
          Text(this.result0).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组2：缩进、行高与字体基线混合使用。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入物流跟踪内容', controller: this.controller1 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(200)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value1 = value;
              this.result1 = '';
              this.status = '输入组2内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result1 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组2：' + query);
              this.controller1.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start1 = Math.max(0, start);
              this.end1 = Math.max(0, end);
            })
            .textDirection(TextDirection.LTR)
            .textIndent(5)
            .halfLeading(true)
            .includeFontPadding(true)
            .lineHeight(this.large ? 30 : 20)
            .fallbackLineSpacing(true)
            .onContentScroll((x: number, y: number) => {
              this.status = '滚动偏移：' + x.toFixed(1) + ', ' + y.toFixed(1);
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller1.setTextSelection(0, this.value1.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller1.caretPosition(this.value1.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value1 = '';
                this.result1 = '';
                this.start1 = 0;
                this.end1 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value1 = '中文 English 混排运单长文本用于验证滚动与选区末尾定位';
                this.result1 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result1 = this.value1.substring(this.start1, this.end1);
            })
          }
          Text('选区：' + this.start1 + ' - ' + this.end1).fontSize(12)
          Text(this.result1).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组3：数据识别与拖拽预览混合使用。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入物流跟踪内容', controller: this.controller2 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(200)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value2 = value;
              this.result2 = '';
              this.status = '输入组3内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result2 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组3：' + query);
              this.controller2.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start2 = Math.max(0, start);
              this.end2 = Math.max(0, end);
            })
            .textDirection(TextDirection.AUTO)
            .enableSelectedDataDetector(true)
            .selectedDragPreviewStyle({ color: 'rgba(227, 248, 249, 1)' })
            .draggable(true)
            .onContentScroll((x: number, y: number) => {
              this.status = '滚动偏移：' + x.toFixed(1) + ', ' + y.toFixed(1);
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller2.setTextSelection(0, this.value2.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller2.caretPosition(this.value2.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value2 = '';
                this.result2 = '';
                this.start2 = 0;
                this.end2 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value2 = 'Search mixed 运单第三组 9876543210 派送中';
                this.result2 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result2 = this.value2.substring(this.start2, this.end2);
            })
          }
          Text('选区：' + this.start2 + ' - ' + this.end2).fontSize(12)
          Text(this.result2).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        Text('最近事件').fontSize(18)
        ForEach(this.events, (event: string) => {
          Text(event).fontSize(12).width('100%')
        })
        Button('清空事件日志').onClick(() => {
          this.events = [];
        })
      }
      .padding(8)
      .width('100%')
    }
    .layoutWeight(1)
  }
}
// 场景5：operate 控制台。每个输入框有独立控制器、结果和选区。
@Component
struct OperateConsoleScene {
  @State dark: boolean = false;
  @State large: boolean = false;
  @State locked: boolean = false;
  @State status: string = '等待操作';
  @State events: string[] = [];
  private serial: number = 0;

  record(message: string): void {
    this.serial += 1;
    this.events = [this.serial.toString() + ': ' + message, ...this.events].slice(0, 8);
  }
  @State value0: string = 'operate status check';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = 'cpu mem disk';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = 'restart node-3';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('operate 控制台').fontSize(22)
        Text(this.status).fontSize(14)
        Row({ space: 8 }) {
          Button('切换主题').onClick(() => {
            this.dark = !this.dark;
          })
          Button('切换字号').onClick(() => {
            this.large = !this.large;
          })
          Button(this.locked ? '解除保护' : '保护输入').onClick(() => {
            this.locked = !this.locked;
          })
        }
        // 输入组1：字体缩放、分割线与输入法附加配置混合使用。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入 operate 控制台指令', controller: this.controller0 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value0 = value;
              this.result0 = '';
              this.status = '输入组1内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result0 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组1：' + query);
              this.controller0.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start0 = Math.max(0, start);
              this.end0 = Math.max(0, end);
            })
            .minFontScale(0.85)
            .maxFontScale(2)
            .minFontSize(12)
            .maxFontSize(32)
            .dividerColor(this.dark ? '#556677' : '#CCDDEE')
            .onWillAttachIME((client: IMEClient) => {
              client.setExtraConfig({
                customSettings: {
                  name: 'OperateConsole',
                  id: client.nodeId
                }
              });
              this.record('输入法附加配置已下发');
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller0.setTextSelection(0, this.value0.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller0.caretPosition(this.value0.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value0 = '';
                this.result0 = '';
                this.start0 = 0;
                this.end0 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value0 = 'operate status check';
                this.result0 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result0 = this.value0.substring(this.start0, this.end0);
            })
          }
          Text('选区：' + this.start0 + ' - ' + this.end0).fontSize(12)
          Text(this.result0).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组2：字形特性与删除线装饰混合使用。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入 operate 控制台指令', controller: this.controller1 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value1 = value;
              this.result1 = '';
              this.status = '输入组2内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result1 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组2：' + query);
              this.controller1.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start1 = Math.max(0, start);
              this.end1 = Math.max(0, end);
            })
            .minFontScale(0.85)
            .maxFontScale(2)
            .minFontSize(12)
            .maxFontSize(32)
            .fontFeature('"ss01" on')
            .letterSpacing(this.large ? 2 : 0)
            .decoration({ type: TextDecorationType.LineThrough, color: Color.Blue })
            .dividerColor(this.dark ? '#556677' : '#CCDDEE')
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller1.setTextSelection(0, this.value1.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller1.caretPosition(this.value1.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value1 = '';
                this.result1 = '';
                this.start1 = 0;
                this.end1 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value1 = 'cpu mem disk';
                this.result1 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result1 = this.value1.substring(this.start1, this.end1);
            })
          }
          Text('选区：' + this.start1 + ' - ' + this.end1).fontSize(12)
          Text(this.result1).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组3：文本变更拦截与下划线混合使用。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入 operate 控制台指令', controller: this.controller2 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value2 = value;
              this.result2 = '';
              this.status = '输入组3内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result2 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组3：' + query);
              this.controller2.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start2 = Math.max(0, start);
              this.end2 = Math.max(0, end);
            })
            .minFontScale(0.85)
            .maxFontScale(2)
            .minFontSize(12)
            .maxFontSize(32)
            .decoration({ type: TextDecorationType.Underline, color: Color.Blue })
            .dividerColor(this.dark ? '#556677' : '#CCDDEE')
            .onWillChange((info: EditableTextChangeValue) => {
              this.record('文本变更已放行');
              return true;
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller2.setTextSelection(0, this.value2.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller2.caretPosition(this.value2.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value2 = '';
                this.result2 = '';
                this.start2 = 0;
                this.end2 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value2 = 'restart node-3';
                this.result2 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result2 = this.value2.substring(this.start2, this.end2);
            })
          }
          Text('选区：' + this.start2 + ' - ' + this.end2).fontSize(12)
          Text(this.result2).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        Text('最近事件').fontSize(18)
        ForEach(this.events, (event: string) => {
          Text(event).fontSize(12).width('100%')
        })
        Button('清空事件日志').onClick(() => {
          this.events = [];
        })
      }
      .padding(8)
      .width('100%')
    }
    .layoutWeight(1)
  }
}
// 场景6：受保护查询。每个输入框有独立控制器、结果和选区。
@Component
struct GuardedQueryScene {
  @State dark: boolean = false;
  @State large: boolean = false;
  @State locked: boolean = false;
  @State status: string = '等待操作';
  @State events: string[] = [];
  private serial: number = 0;

  record(message: string): void {
    this.serial += 1;
    this.events = [this.serial.toString() + ': ' + message, ...this.events].slice(0, 8);
  }
  @State value0: string = 'safe_query';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = 'draft_operate';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = 'local_ticket';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('受保护查询').fontSize(22)
        Text(this.status).fontSize(14)
        Row({ space: 8 }) {
          Button('切换主题').onClick(() => {
            this.dark = !this.dark;
          })
          Button('切换字号').onClick(() => {
            this.large = !this.large;
          })
          Button(this.locked ? '解除保护' : '保护输入').onClick(() => {
            this.locked = !this.locked;
          })
        }
        // 输入组1：预览输入、删除拦截与触感反馈混合使用。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入受保护查询内容', controller: this.controller0 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value0 = value;
              this.result0 = '';
              this.status = '输入组1内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result0 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组1：' + query);
              this.controller0.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start0 = Math.max(0, start);
              this.end0 = Math.max(0, end);
            })
            .enablePreviewText(true)
            .enableHapticFeedback(true)
            .onWillInsert((info: InsertValue) => {
              const accepted = !this.locked && info.insertValue.indexOf('<') < 0 && info.insertValue.indexOf('禁止') < 0;
              if (!accepted) {
                this.status = '输入受保护或包含非法字符';
              }
              return accepted;
            })
            .onWillDelete((info: DeleteValue) => {
              this.record('请求删除：' + info.deleteValue);
              return !this.locked;
            })
            .onEditChange((editing: boolean) => {
              this.status = editing ? '正在编辑' : '结束编辑';
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller0.setTextSelection(0, this.value0.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller0.caretPosition(this.value0.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value0 = '';
                this.result0 = '';
                this.start0 = 0;
                this.end0 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value0 = 'safe_query';
                this.result0 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result0 = this.value0.substring(this.start0, this.end0);
            })
            Button('退格一次').onClick(() => {
              if (!this.locked) {
                this.controller0.deleteBackward();
              }
            })
          }
          Text('选区：' + this.start0 + ' - ' + this.end0).fontSize(12)
          Text(this.result0).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组2：预览输入、删除拦截与触感反馈混合使用。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入受保护查询内容', controller: this.controller1 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value1 = value;
              this.result1 = '';
              this.status = '输入组2内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result1 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组2：' + query);
              this.controller1.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start1 = Math.max(0, start);
              this.end1 = Math.max(0, end);
            })
            .enablePreviewText(true)
            .enableHapticFeedback(true)
            .onWillInsert((info: InsertValue) => {
              const accepted = !this.locked && info.insertValue.indexOf('<') < 0 && info.insertValue.indexOf('禁止') < 0;
              if (!accepted) {
                this.status = '输入受保护或包含非法字符';
              }
              return accepted;
            })
            .onWillDelete((info: DeleteValue) => {
              this.record('请求删除：' + info.deleteValue);
              return !this.locked;
            })
            .onEditChange((editing: boolean) => {
              this.status = editing ? '正在编辑' : '结束编辑';
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller1.setTextSelection(0, this.value1.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller1.caretPosition(this.value1.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value1 = '';
                this.result1 = '';
                this.start1 = 0;
                this.end1 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value1 = 'draft_operate';
                this.result1 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result1 = this.value1.substring(this.start1, this.end1);
            })
            Button('收起键盘').onClick(() => {
              this.controller1.stopEditing();
            })
          }
          Text('选区：' + this.start1 + ' - ' + this.end1).fontSize(12)
          Text(this.result1).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        // 输入组3：预览输入、删除拦截与触感反馈混合使用。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入受保护查询内容', controller: this.controller2 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(160)
            .textFont({ size: this.large ? 24 : 16 })
            .placeholderFont({ size: this.large ? 20 : 14 })
            .placeholderColor(this.dark ? Color.Gray : Color.Blue)
            .fontColor(this.dark ? Color.White : Color.Black)
            .backgroundColor(this.dark ? '#333333' : '#F5F5F5')
            .caretStyle({ width: 2, color: this.dark ? Color.Yellow : Color.Blue })
            .selectedBackgroundColor(this.dark ? '#665500' : '#AADDFF')
            .cancelButton({ style: CancelButtonStyle.INPUT })
            .enterKeyType(EnterKeyType.Search)
            .onChange((value: string) => {
              this.value2 = value;
              this.result2 = '';
              this.status = '输入组3内容已更新';
            })
            .onSubmit((value: string) => {
              const query = value.trim();
              this.result2 = query.length === 0 ? '请输入查询内容' : '本地查询：' + query;
              this.record('提交输入组3：' + query);
              this.controller2.stopEditing();
            })
            .onTextSelectionChange((start: number, end: number) => {
              this.start2 = Math.max(0, start);
              this.end2 = Math.max(0, end);
            })
            .enablePreviewText(true)
            .enableHapticFeedback(true)
            .onWillInsert((info: InsertValue) => {
              const accepted = !this.locked && info.insertValue.indexOf('<') < 0 && info.insertValue.indexOf('禁止') < 0;
              if (!accepted) {
                this.status = '输入受保护或包含非法字符';
              }
              return accepted;
            })
            .onWillDelete((info: DeleteValue) => {
              this.record('请求删除：' + info.deleteValue);
              return !this.locked;
            })
            .onEditChange((editing: boolean) => {
              this.status = editing ? '正在编辑' : '结束编辑';
            })
          Row({ space: 6 }) {
            Button('全选').onClick(() => {
              this.controller2.setTextSelection(0, this.value2.length);
            })
            Button('光标末尾').onClick(() => {
              this.controller2.caretPosition(this.value2.length);
            })
            Button('清空').onClick(() => {
              if (!this.locked) {
                this.value2 = '';
                this.result2 = '';
                this.start2 = 0;
                this.end2 = 0;
              }
            })
          }
          Row({ space: 6 }) {
            Button('恢复示例').onClick(() => {
              if (!this.locked) {
                this.value2 = 'local_ticket';
                this.result2 = '';
              }
            })
            Button('读取选中内容').onClick(() => {
              this.result2 = this.value2.substring(this.start2, this.end2);
            })
          }
          Text('选区：' + this.start2 + ' - ' + this.end2).fontSize(12)
          Text(this.result2).fontSize(14)
        }
        .padding(12)
        .border({ width: 1, color: Color.Gray, radius: 8 })
        Text('最近事件').fontSize(18)
        ForEach(this.events, (event: string) => {
          Text(event).fontSize(12).width('100%')
        })
        Button('清空事件日志').onClick(() => {
          this.events = [];
        })
      }
      .padding(8)
      .width('100%')
    }
    .layoutWeight(1)
  }
}
