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

// TextInput 搜索场景：
// 1. 搜索关键词输入与防抖触发
// 2. 搜索历史记录管理
// 3. 输入过程中的联想建议
// 4. 搜索结果反馈
@Entry
@Component
struct SearchScene {
  @State keyword: string = '';
  @State suggestionList: string[] = [];
  @State searchResult: string = '暂无搜索结果';
  @State historyList: string[] = ['ArkTS 基础', 'TextInput 属性', '列表懒加载'];

  private searchTimer: number = -1;

  private allCandidates: string[] = [
    'ArkTS 入门教程', 'ArkTS 状态管理', 'ArkTS 组件生命周期',
    'TextInput 基础用法', 'TextInput 事件处理', 'TextInput 样式定制',
    'List 懒加载', 'Grid 网格布局', 'Swiper 轮播组件'
  ];

  private updateSuggestions(value: string): void {
    if (value.length === 0) {
      this.suggestionList = [];
      return;
    }
    let matched: string[] = [];
    for (let i = 0; i < this.allCandidates.length; i++) {
      if (this.allCandidates[i].indexOf(value) >= 0) {
        matched.push(this.allCandidates[i]);
      }
    }
    this.suggestionList = matched;
  }

  private doSearch(value: string): void {
    let word: string = value.trim();
    if (word.length === 0) {
      this.searchResult = '关键词为空，无法搜索';
      return;
    }
    if (this.historyList.indexOf(word) < 0) {
      this.historyList.unshift(word);
    }
    this.suggestionList = [];
    this.searchResult = '已搜索「' + word + '」，命中 ' +
      this.allCandidates.filter((item: string) => item.indexOf(word) >= 0).length.toString() + ' 条候选';
  }

  build() {
    Scroll() {
      Column() {
        // ---------- 1. 搜索框 ----------
        Text('1. 搜索框与防抖触发')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 16, bottom: 8 })

        Text('停止输入 500ms 后才更新联想，避免每次按键都刷新列表。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        Row({ space: 8 }) {
          TextInput({ text: this.keyword, placeholder: '搜索 ArkTS / 组件关键词' })
            .layoutWeight(1)
            .height(44)
            .backgroundColor('#FFFFFF')
            .borderRadius(22)
            .onChange((value: string) => {
              this.keyword = value;
              if (this.searchTimer >= 0) {
                clearTimeout(this.searchTimer);
              }
              this.searchTimer = setTimeout(() => {
                this.updateSuggestions(this.keyword);
              }, 500);
            })
            .onSubmit(() => {
              this.doSearch(this.keyword);
            })

          Button('搜索')
            .fontSize(14)
            .height(44)
            .backgroundColor('#007DFF')
            .onClick(() => {
              this.doSearch(this.keyword);
            })
        }
        .width('100%')

        // ---------- 2. 联想建议 ----------
        Text('2. 输入联想建议')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('点击建议词直接以该词发起搜索。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        if (this.suggestionList.length === 0) {
          Text('暂无联想词，试试输入 ArkTS 或 List')
            .fontSize(13)
            .fontColor('#99182431')
            .width('100%')
            .padding(12)
            .backgroundColor('#FFFFFF')
            .borderRadius(8)
        } else {
          List() {
            ForEach(this.suggestionList, (item: string) => {
              ListItem() {
                Row() {
                  Text('🔍 ' + item)
                    .fontSize(14)
                    .fontColor('#182431')
                    .layoutWeight(1)
                    .maxLines(1)
                    .textOverflow({ overflow: TextOverflow.Ellipsis })

                  Text('搜索')
                    .fontSize(12)
                    .fontColor('#007DFF')
                }
                .width('100%')
                .padding({ left: 12, right: 12, top: 10, bottom: 10 })
                .backgroundColor('#FFFFFF')
                .borderRadius(8)
                .onClick(() => {
                  this.keyword = item;
                  this.doSearch(item);
                })
              }
            }, (item: string) => item)
          }
          .width('100%')
          .space(8)
        }

        // ---------- 3. 搜索历史 ----------
        Text('3. 搜索历史')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text('搜索成功的关键词自动置顶记录，可单条删除或全部清空。')
          .fontSize(14)
          .fontColor('#66182431')
          .width('100%')
          .margin({ bottom: 8 })

        if (this.historyList.length === 0) {
          Text('暂无搜索历史')
            .fontSize(13)
            .fontColor('#99182431')
            .width('100%')
            .padding(12)
            .backgroundColor('#FFFFFF')
            .borderRadius(8)
        } else {
          Flex({ wrap: FlexWrap.Wrap }) {
            ForEach(this.historyList, (item: string) => {
              Row({ space: 4 }) {
                Text(item)
                  .fontSize(13)
                  .fontColor('#182431')
                  .maxLines(1)

                Text('✕')
                  .fontSize(12)
                  .fontColor('#99182431')
                  .onClick(() => {
                    this.historyList = this.historyList.filter((h: string) => h !== item);
                  })
              }
              .padding({ left: 12, right: 12, top: 6, bottom: 6 })
              .backgroundColor('#FFFFFF')
              .borderRadius(16)
              .margin(6)
              .onClick(() => {
                this.keyword = item;
                this.doSearch(item);
              })
            }, (item: string) => item)
          }
          .width('100%')

          Button('清空全部历史')
            .fontSize(13)
            .height(36)
            .backgroundColor('#999999')
            .margin({ top: 8 })
            .onClick(() => {
              this.historyList = [];
            })
        }

        // ---------- 4. 搜索结果 ----------
        Text('4. 搜索结果反馈')
          .fontSize(18)
          .fontWeight(FontWeight.Bold)
          .width('100%')
          .margin({ top: 24, bottom: 8 })

        Text(this.searchResult)
          .fontSize(14)
          .fontColor('#007DFF')
          .width('100%')
          .padding(12)
          .backgroundColor('#FFFFFF')
          .borderRadius(8)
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
