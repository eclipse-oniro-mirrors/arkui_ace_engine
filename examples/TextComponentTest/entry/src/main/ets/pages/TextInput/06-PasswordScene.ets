/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the 'License');
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an 'AS IS' BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// TextInput 密码场景：
// 1. showPasswordIcon 显示/隐藏密码图标
// 2. 密码强度实时校验
// 3. 两次输入一致性校验
@Entry
@Component
struct PasswordScene {
  @State passwordText: string = '';
  @State confirmPasswordText: string = '';
  @State showPasswordIconOn: boolean = true;
  @State showPasswordIconOn2: boolean = true;

  // 密码强度：0 弱 1 中 2 强
  @State strengthLevel: number = -1;
  @State confirmResult: string = '';

  private checkStrength(pwd: string): number {
    if (pwd.length === 0) {
      return -1;
    }
    let score = 0;
    if (pwd.length >= 8) {
      score += 1;
    }
    if (/[a-z]/.test(pwd) && /[A-Z]/.test(pwd)) {
      score += 1;
    }
    if (/[0-9]/.test(pwd) || /[^a-zA-Z0-9]/.test(pwd)) {
      score += 1;
    }
    return Math.max(score, pwd.length >= 6 ? 1 : 0);
  }

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 密码输入框 ----------
        Text('1. 密码输入框')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('type 为 Password 时内容显示为圆点，默认自带可见性图标。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ placeholder: '请输入密码' })
          .type(InputType.Password)
          .showPasswordIcon(this.showPasswordIconOn)
          .caretColor('#007DFF')
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)

        Row({ space: 8 }) {
          Toggle({ type: ToggleType.Switch, isOn: this.showPasswordIconOn })
            .onChange((isOn: boolean) => {
              this.showPasswordIconOn = isOn;
            })

          Text(this.showPasswordIconOn ? '显示可见性图标' : '隐藏可见性图标')
            .fontSize(14)
            .fontColor('#182431')
        }
        .width('100%')
        .margin({ top: 8 })

        // ---------- 2. 密码强度校验 ----------
        Text('2. 密码强度实时校验')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('输入密码后实时计算强度：长度、大小写、数字与符号。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: this.passwordText, placeholder: '建议 8 位以上，含大小写与数字' })
          .type(InputType.Password)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.passwordText = value;
            this.strengthLevel = this.checkStrength(value);
          })

        Row({ space: 6 }) {
          Text('强度：')
            .fontSize(14)
            .fontColor('#66182431')

          Row({ space: 6 }) {
            ForEach([0, 1, 2], (level: number) => {
              Rect()
                .width(40)
                .height(6)
                .radiusWidth(3)
                .radiusHeight(3)
                .fill(this.strengthLevel >= level ?
                  (this.strengthLevel === 0 ? '#E84026' : this.strengthLevel === 1 ? '#FF9F0A' : '#00B42A') :
                  '#E5E6E8')
            }, (level: number) => level.toString())
          }
          .alignItems(VerticalAlign.Center)

          Text(this.strengthLevel < 0 ? '未输入' : this.strengthLevel === 0 ? '弱' :
            this.strengthLevel === 1 ? '中' : '强')
            .fontSize(14)
            .fontColor(this.strengthLevel === 2 ? '#00B42A' : '#E84026')
            .margin({ left: 8 })
        }
        .width('100%')
        .margin({ top: 12 })

        // ---------- 3. 两次输入一致性 ----------
        Text('3. 两次输入一致性校验')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('确认密码与首次输入比对，实时提示是否一致。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        TextInput({ text: this.confirmPasswordText, placeholder: '请再次输入密码' })
          .type(InputType.Password)
          .showPasswordIcon(this.showPasswordIconOn2)
          .width('100%')
          .height(48)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
          .onChange((value: string) => {
            this.confirmPasswordText = value;
            if (this.confirmPasswordText.length === 0) {
              this.confirmResult = '';
            } else {
              this.confirmResult = this.confirmPasswordText === this.passwordText ?
                '两次输入一致' : '两次输入不一致';
            }
          })

        Text(this.confirmResult)
          .fontSize(14)
          .fontColor(this.confirmResult === '两次输入一致' ? '#00B42A' :
            this.confirmResult.length === 0 ? '#66182431' : '#E84026')
          .width('100%')
          .margin({ top: 8 })

        // ---------- 4. 重置按钮 ----------
        Button('重置全部输入')
          .fontSize(16)
          .width('100%')
          .height(44)
          .backgroundColor('#E84026')
          .margin({ top: 24 })
          .onClick(() => {
            this.passwordText = '';
            this.confirmPasswordText = '';
            this.strengthLevel = -1;
            this.confirmResult = '';
          })
      }
      .width('100%')
      .padding({ left: 16, right: 16, bottom: 32 })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F1F3F5')
    .align(Alignment.Top)
  }
}
