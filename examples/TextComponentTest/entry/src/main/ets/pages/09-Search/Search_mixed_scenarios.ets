// Search 接口混合场景演示。以本地 Search_examples.ets 的接口用法为参考。
// 将本文件作为页面使用；部分新接口要求对应版本的 HarmonyOS SDK。
// 所有结果均为本地演示数据，不发起网络请求。
// 自定义键盘、选区、主题、预览输入需要在设备上交互验证。

@Entry
@Component
struct SearchMixedScenarios {
  @State scene: number = 0;
  private names: string[] = ['商品搜索', '订单数字键盘', '关键词编辑', '混合长文本', '字号与主题', '输入保护'];

  build() {
    Column({ space: 8 }) {
      Text('Search 接口混合场景').fontSize(24).fontWeight(FontWeight.Bold)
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
        ProductSearchScene()
      } else if (this.scene === 1) {
        OrderKeyboardScene()
      } else if (this.scene === 2) {
        KeywordEditScene()
      } else if (this.scene === 3) {
        MixedTextScene()
      } else if (this.scene === 4) {
        ThemeSearchScene()
      } else {
        ProtectedInputScene()
      }
    }
    .padding(12)
    .width('100%')
    .height('100%')
  }
}
// 场景1：商品搜索。每个输入框有独立控制器、结果和选区。
@Component
struct ProductSearchScene {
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
  @State value0: string = '手机';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = '耳机';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = '平板';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  @State value3: string = '电脑';
  @State result3: string = '';
  @State start3: number = 0;
  @State end3: number = 0;
  private controller3: SearchController = new SearchController();
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('商品搜索').fontSize(22)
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
        // 输入组1：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入商品搜索内容', controller: this.controller0 })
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
            .inputFilter('[a-zA-Z0-9\u4e00-\u9fa5 ]')
            .onWillInsert((info: InsertValue) => {
              const accepted = !this.locked && info.insertValue.indexOf('禁止') < 0;
              if (!accepted) {
                this.status = '输入受保护或包含禁用关键词';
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
                this.value0 = '手机';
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
        // 输入组2：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入商品搜索内容', controller: this.controller1 })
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
            .inputFilter('[a-zA-Z0-9\u4e00-\u9fa5 ]')
            .onWillInsert((info: InsertValue) => {
              const accepted = !this.locked && info.insertValue.indexOf('禁止') < 0;
              if (!accepted) {
                this.status = '输入受保护或包含禁用关键词';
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
                this.value1 = '耳机';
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
        // 输入组3：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入商品搜索内容', controller: this.controller2 })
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
            .inputFilter('[a-zA-Z0-9\u4e00-\u9fa5 ]')
            .onWillInsert((info: InsertValue) => {
              const accepted = !this.locked && info.insertValue.indexOf('禁止') < 0;
              if (!accepted) {
                this.status = '输入受保护或包含禁用关键词';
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
                this.value2 = '平板';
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
        // 输入组4：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 4').fontWeight(FontWeight.Bold)
          Search({ value: this.value3, placeholder: '请输入商品搜索内容', controller: this.controller3 })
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
              const accepted = !this.locked && info.insertValue.indexOf('禁止') < 0;
              if (!accepted) {
                this.status = '输入受保护或包含禁用关键词';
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
                this.value3 = '电脑';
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
// 场景2：订单数字键盘。每个输入框有独立控制器、结果和选区。
@Component
struct OrderKeyboardScene {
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
  @State value0: string = '202612150001';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = '202612150002';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = '202612150003';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  @State value3: string = '202612150004';
  @State result3: string = '';
  @State start3: number = 0;
  @State end3: number = 0;
  private controller3: SearchController = new SearchController();
  @Builder
  numberKeyboard(controller: SearchController) {
    Column({ space: 8 }) {
      Row({ space: 6 }) {
        Button('退格').onClick(() => {
          controller.deleteBackward();
        })
        Button('收起').onClick(() => {
          controller.stopEditing();
        })
      }
      Text('点击数字插入；有选区时替换选中内容')
      Row({ space: 4 }) {
        ForEach(['0', '1', '2', '3', '4', '5', '6', '7', '8', '9'], (digit: string) => {
          Button(digit).fontSize(12).onClick(() => {
            this.insertDigit(controller, digit);
          })
        })
      }
    }.padding(12).backgroundColor('#EEEEEE')
  }

  insertDigit(controller: SearchController, digit: string): void {
    if (this.locked) {
      this.status = '输入保护已开启';
      return;
    }
    if (controller === this.controller0) {
      const start = Math.max(0, Math.min(this.start0, this.value0.length));
      const end = Math.max(start, Math.min(this.end0, this.value0.length));
      const next = this.value0.substring(0, start) + digit + this.value0.substring(end);
      if (next.length <= 18) {
        this.value0 = next;
        this.start0 = start + 1;
        this.end0 = start + 1;
        controller.caretPosition(start + 1);
      }
    }
    if (controller === this.controller1) {
      const start = Math.max(0, Math.min(this.start1, this.value1.length));
      const end = Math.max(start, Math.min(this.end1, this.value1.length));
      const next = this.value1.substring(0, start) + digit + this.value1.substring(end);
      if (next.length <= 18) {
        this.value1 = next;
        this.start1 = start + 1;
        this.end1 = start + 1;
        controller.caretPosition(start + 1);
      }
    }
    if (controller === this.controller2) {
      const start = Math.max(0, Math.min(this.start2, this.value2.length));
      const end = Math.max(start, Math.min(this.end2, this.value2.length));
      const next = this.value2.substring(0, start) + digit + this.value2.substring(end);
      if (next.length <= 18) {
        this.value2 = next;
        this.start2 = start + 1;
        this.end2 = start + 1;
        controller.caretPosition(start + 1);
      }
    }
    if (controller === this.controller3) {
      const start = Math.max(0, Math.min(this.start3, this.value3.length));
      const end = Math.max(start, Math.min(this.end3, this.value3.length));
      const next = this.value3.substring(0, start) + digit + this.value3.substring(end);
      if (next.length <= 18) {
        this.value3 = next;
        this.start3 = start + 1;
        this.end3 = start + 1;
        controller.caretPosition(start + 1);
      }
    }
  }
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('订单数字键盘').fontSize(22)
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
        // 输入组1：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入订单数字键盘内容', controller: this.controller0 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(18)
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
            .inputFilter('[0-9]')
            .customKeyboard(this.numberKeyboard(this.controller0), { supportAvoidance: true })
            .onWillInsert((info: InsertValue) => {
              return !this.locked && /^[0-9]+$/.test(info.insertValue);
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
                this.value0 = '202612150001';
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
        // 输入组2：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入订单数字键盘内容', controller: this.controller1 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(18)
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
            .inputFilter('[0-9]')
            .customKeyboard(this.numberKeyboard(this.controller1), { supportAvoidance: true })
            .onWillInsert((info: InsertValue) => {
              return !this.locked && /^[0-9]+$/.test(info.insertValue);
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
                this.value1 = '202612150002';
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
        // 输入组3：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入订单数字键盘内容', controller: this.controller2 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(18)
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
            .inputFilter('[0-9]')
            .customKeyboard(this.numberKeyboard(this.controller2), { supportAvoidance: true })
            .onWillInsert((info: InsertValue) => {
              return !this.locked && /^[0-9]+$/.test(info.insertValue);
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
                this.value2 = '202612150003';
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
        // 输入组4：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 4').fontWeight(FontWeight.Bold)
          Search({ value: this.value3, placeholder: '请输入订单数字键盘内容', controller: this.controller3 })
            .searchButton('查询')
            .height(this.large ? 64 : 48)
            .width('100%')
            .maxLength(18)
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
            .inputFilter('[0-9]')
            .customKeyboard(this.numberKeyboard(this.controller3), { supportAvoidance: true })
            .onWillInsert((info: InsertValue) => {
              return !this.locked && /^[0-9]+$/.test(info.insertValue);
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
                this.value3 = '202612150004';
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
// 场景3：关键词编辑。每个输入框有独立控制器、结果和选区。
@Component
struct KeywordEditScene {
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
  @State value0: string = 'ArkUI Search';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = 'HarmonyOS 开发';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = '文本 编辑 菜单';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('关键词编辑').fontSize(22)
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
        // 输入组1：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入关键词编辑内容', controller: this.controller0 })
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
            .copyOption(CopyOptions.LocalDevice)
            .onCopy((value: string) => {
              this.record('复制：' + value);
            })
            .onCut((value: string) => {
              this.record('剪切：' + value);
            })
            .selectionMenuHidden(this.locked)
            .editMenuOptions({
              onCreateMenu: (items: Array<TextMenuItem>) => {
                this.record('创建选区菜单');
                return items;
              }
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
                this.value0 = 'ArkUI Search';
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
        // 输入组2：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入关键词编辑内容', controller: this.controller1 })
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
            .copyOption(CopyOptions.LocalDevice)
            .onCopy((value: string) => {
              this.record('复制：' + value);
            })
            .onCut((value: string) => {
              this.record('剪切：' + value);
            })
            .selectionMenuHidden(this.locked)
            .editMenuOptions({
              onCreateMenu: (items: Array<TextMenuItem>) => {
                this.record('创建选区菜单');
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
                this.value1 = 'HarmonyOS 开发';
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
        // 输入组3：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入关键词编辑内容', controller: this.controller2 })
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
              onCreateMenu: (items: Array<TextMenuItem>) => {
                this.record('创建选区菜单');
                return items;
              }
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
                this.value2 = '文本 编辑 菜单';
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
// 场景4：混合长文本。每个输入框有独立控制器、结果和选区。
@Component
struct MixedTextScene {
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
  @State value0: string = 'HarmonyOS 搜索 English 123 长文本用于验证横向滚动和选区定位';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = '中文 English 搜索关键词第二组长文本用于验证选区末尾';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = 'Search 混排测试第三组长文本 0123456789';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('混合长文本').fontSize(22)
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
        // 输入组1：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入混合长文本内容', controller: this.controller0 })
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
            .enableAutoSpacing(true)
            .textDirection(TextDirection.AUTO)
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
                this.value0 = 'HarmonyOS 搜索 English 123 长文本用于验证横向滚动和选区定位';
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
        // 输入组2：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入混合长文本内容', controller: this.controller1 })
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
            .enableAutoSpacing(true)
            .textDirection(TextDirection.AUTO)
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
                this.value1 = '中文 English 搜索关键词第二组长文本用于验证选区末尾';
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
        // 输入组3：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入混合长文本内容', controller: this.controller2 })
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
            .enableAutoSpacing(true)
            .textDirection(TextDirection.AUTO)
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
                this.value2 = 'Search 混排测试第三组长文本 0123456789';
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
// 场景5：字号与主题。每个输入框有独立控制器、结果和选区。
@Component
struct ThemeSearchScene {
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
  @State value0: string = '主题一';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = '主题二';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = '主题三';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('字号与主题').fontSize(22)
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
        // 输入组1：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入字号与主题内容', controller: this.controller0 })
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
            .letterSpacing(this.large ? 2 : 0)
            .decoration({ type: TextDecorationType.Underline, color: Color.Blue })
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
                this.value0 = '主题一';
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
        // 输入组2：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入字号与主题内容', controller: this.controller1 })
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
            .letterSpacing(this.large ? 2 : 0)
            .decoration({ type: TextDecorationType.Underline, color: Color.Blue })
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
                this.value1 = '主题二';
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
        // 输入组3：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入字号与主题内容', controller: this.controller2 })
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
            .letterSpacing(this.large ? 2 : 0)
            .decoration({ type: TextDecorationType.Underline, color: Color.Blue })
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
                this.value2 = '主题三';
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
// 场景6：输入保护。每个输入框有独立控制器、结果和选区。
@Component
struct ProtectedInputScene {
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
  @State value0: string = 'safe_input';
  @State result0: string = '';
  @State start0: number = 0;
  @State end0: number = 0;
  private controller0: SearchController = new SearchController();
  @State value1: string = 'draft_text';
  @State result1: string = '';
  @State start1: number = 0;
  @State end1: number = 0;
  private controller1: SearchController = new SearchController();
  @State value2: string = 'local_query';
  @State result2: string = '';
  @State start2: number = 0;
  @State end2: number = 0;
  private controller2: SearchController = new SearchController();
  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('输入保护').fontSize(22)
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
        // 输入组1：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 1').fontWeight(FontWeight.Bold)
          Search({ value: this.value0, placeholder: '请输入输入保护内容', controller: this.controller0 })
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
            .onWillInsert((info: InsertValue) => {
              return !this.locked && info.insertValue.indexOf('<') < 0;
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
                this.value0 = 'safe_input';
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
        // 输入组2：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 2').fontWeight(FontWeight.Bold)
          Search({ value: this.value1, placeholder: '请输入输入保护内容', controller: this.controller1 })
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
            .onWillInsert((info: InsertValue) => {
              return !this.locked && info.insertValue.indexOf('<') < 0;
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
                this.value1 = 'draft_text';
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
        // 输入组3：编辑、选择、提交共享同一个状态源。
        Column({ space: 8 }) {
          Text('输入组 3').fontWeight(FontWeight.Bold)
          Search({ value: this.value2, placeholder: '请输入输入保护内容', controller: this.controller2 })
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
            .onWillInsert((info: InsertValue) => {
              return !this.locked && info.insertValue.indexOf('<') < 0;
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
                this.value2 = 'local_query';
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
