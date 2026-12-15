import { router } from '@kit.ArkUI';
import {
  SelectionContainer,
  SelectionContainerTextJoinStyle
} from '@kit.ArkUI';
import { SampleTitleBar } from '../common/SampleTitleBar';

// 示例17：评论列表跨节点选中。
// 多条评论可跨节点连续选中，适用于批量复制评论内容的场景。
interface CommentItem {
  id: number;
  user: string;
  content: string;
}

@Entry
@Component
struct CommentSelectionPage {
  @State selectedParts: string[] = [];
  @State copyResult: string = '';

  private comments: CommentItem[] = [
    { id: 1, user: '用户A', content: '这个功能非常实用，解决了多段文本选择的痛点。' },
    { id: 2, user: '用户B', content: '跨节点选中后复制的结果拼接很灵活，换行和直接拼接都能配置。' },
    { id: 3, user: '用户C', content: '自定义菜单功能很好，可以根据业务需求添加收藏和分享按钮。' },
    { id: 4, user: '用户D', content: '控制器可以主动关闭菜单和清除选中，交互体验很完整。' },
    { id: 5, user: '用户E', content: '深色模式下手柄和底板颜色自动适配，细节做得很好。' }
  ];

  build() {
    Column({ space: 12 }) {
      SampleTitleBar({ title: '评论列表跨节点选中', subtitle: '多条评论连续选中与复制' })

      Scroll() {
        Column({ space: 12 }) {
          Text('长按下方评论区，跨多条评论选中文本并复制')
            .fontSize(14).fontColor($r('sys.color.font_secondary'))

          SelectionContainer() {
            Column({ space: 10 }) {
              ForEach(this.comments, (comment: CommentItem) => {
                Column({ space: 4 }) {
                  Row({ space: 8 }) {
                    Text(comment.user)
                      .fontSize(13)
                      .fontWeight(FontWeight.Medium)
                      .fontColor($r('sys.color.font_primary'))
                    Text('·')
                      .fontSize(13)
                      .fontColor($r('sys.color.font_secondary'))
                    Text('2小时前')
                      .fontSize(12)
                      .fontColor($r('sys.color.font_secondary'))
                  }
                  Text(comment.content)
                    .fontSize(15)
                    .lineHeight(22)
                }
                .width('100%')
                .alignItems(HorizontalAlign.Start)
                .padding(10)
                .backgroundColor($r('sys.color.background_secondary'))
                .borderRadius(8)
              }, (comment: CommentItem) => `${comment.id}`)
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
          .padding(12)
          .width('100%')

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
