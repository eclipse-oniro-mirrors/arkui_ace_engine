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

// Counter 数量列表场景（购物车）：
// 1. 多行商品：每行展示名称、单价与数量计数器，计数范围手动钳制在 [0, 99]
// 2. 底部合计行实时汇总总数量与总价格
@Entry
@Component
struct CounterQuantityList {
  @State quantities: number[] = [1, 2, 0];
  private names: string[] = ['无线耳机', '蓝牙音箱', '移动电源'];
  private prices: number[] = [199, 399, 89];

  private inc(index: number): void {
    if (this.quantities[index] < 99) {
      this.quantities[index]++;
    }
  }

  private dec(index: number): void {
    if (this.quantities[index] > 0) {
      this.quantities[index]--;
    }
  }

  private totalQuantity(): number {
    let total: number = 0;
    for (let i = 0; i < this.quantities.length; i++) {
      total += this.quantities[i];
    }
    return total;
  }

  private totalPrice(): number {
    let total: number = 0;
    for (let i = 0; i < this.quantities.length; i++) {
      total += this.quantities[i] * this.prices[i];
    }
    return total;
  }

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 商品数量列表 ----------
        Text('1. 商品数量列表')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('每行商品使用一个 Counter 调节数量，计数范围手动钳制在 [0, 99]；Counter 组件本身不提供范围约束。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Column() {
          ForEach(this.names, (name: string, index: number) => {
            Row({ space: 12 }) {
              Text(name)
                .fontSize(16)
                .layoutWeight(1)
              Text('¥' + this.prices[index])
                .fontSize(14)
                .fontColor('#66182431')
                .width(70)
              Counter() {
                Text(this.quantities[index].toString())
              }
              .onInc(() => {
                this.inc(index);
              })
              .onDec(() => {
                this.dec(index);
              })
            }
            .width('100%')
            .padding({ top: 8, bottom: 8 })
          }, (name: string, index: number) => name + index.toString())

          Divider()
            .margin({ top: 8, bottom: 8 })

          Row() {
            Text('合计')
              .fontSize(16)
              .fontWeight(FontWeight.Bold)
              .layoutWeight(1)
            Text(this.totalQuantity().toString() + ' 件')
              .fontSize(16)
              .width(70)
            Text('¥' + this.totalPrice().toString())
              .fontSize(16)
              .fontWeight(FontWeight.Bold)
              .fontColor('#E84026')
          }
          .width('100%')
        }
        .backgroundColor('#FFFFFF')
        .borderRadius(8)
        .width('100%')
        .padding(15)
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
