/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import { SamplePage } from './SamplePage';

// TextArea API 参考 · 示例 11
@Entry
@Component
struct AddressAutoFill {
  @State allowFill: boolean = true;
  @State email: string = '';
  @State address: string = '';

  build() {
    Scroll() {
      SamplePage({
        title: '地址表单自动填充',
        hint: '在已配置自动填充服务和地址资料的设备上，分别点击邮箱和街道地址，查看系统建议。'
      }) {
        Row({ space: 8 }) {
          Text('允许自动填充')
          Toggle({ type: ToggleType.Switch, isOn: this.allowFill })
            .onChange((on: boolean) => {
              this.allowFill = on;
            })
        }

        Text('电子邮箱')
        TextArea({ text: this.email, placeholder: 'name@example.com' })
          .height(64)
          .contentType(ContentType.EMAIL_ADDRESS)
          .enableAutoFill(this.allowFill)
          .onChange((value: string) => {
            this.email = value;
          })

        Text('街道地址')
        TextArea({ text: this.address, placeholder: '街道、楼号及门牌号' })
          .height(100)
          .contentType(ContentType.FULL_STREET_ADDRESS)
          .enableAutoFill(this.allowFill)
          .onChange((value: string) => {
            this.address = value;
          })
        Button('清空表单')
          .enabled(this.email.length > 0 || this.address.length > 0)
          .onClick(() => {
            this.email = '';
            this.address = '';
          })
      }
    }
    .align(Alignment.TopStart)
  }
}
