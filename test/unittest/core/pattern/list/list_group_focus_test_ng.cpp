/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "list_test_ng.h"

#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"
#include "core/components_ng/pattern/list/list_item_layout_property.h"
#include "core/components_ng/pattern/scrollable/scrollable_utils.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/syntax/repeat_virtual_scroll_2_caches.h"
#include "core/components_ng/pattern/list/list_item_group_layout_algorithm.h"
#include "core/components_ng/layout/layout_wrapper_node.h"

#include "core/components_ng/pattern/list/list_item_layout_algorithm.h"
#include "core/components_ng/syntax/repeat_virtual_scroll_node.h"
#include "core/common/resource/resource_parse_utils.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t HEADER_INDEX = 0;
constexpr int32_t FOCUS_GROUP_ITEM_COUNT = 5;
constexpr int32_t NARROW_BAND_LANES = 2;
constexpr int32_t NARROW_BAND_ITEM_COUNT = 16;
constexpr int32_t HORIZONTAL_GROUP_ITEM_COUNT = 4;

void UpdateMockPaintRect(const RefPtr<FrameNode>& node)
{
    auto paint = AceType::DynamicCast<MockRenderContext>(node->GetRenderContext());
    ASSERT_NE(paint, nullptr);
    paint->SetPaintRectWithTransform(node->GetGeometryNode()->GetFrameRect());
}

std::optional<float> GetStickyFocusOffset(const RefPtr<ListPattern>& list, const RefPtr<FrameNode>& target,
    ScrollAlign align, FocusScrollMode mode = FocusScrollMode::ALWAYS)
{
    return list->GetFocusMoveOffset(target, { list->GetAxis(), align, mode, list->IsReverse(),
        list->GetContentStartOffset(), list->GetContentEndOffset() });
}
} // namespace

class ListGroupFocusTestNg : public ListTestNg {
public:
    void CheckHorizontalGroupRecovery(bool rtl);
    void CreateFixedFocusGroup(float headerLength, float footerLength, float targetLength,
        float headerMargin = 0.0f, float leadingSpace = 0.0f);
    void CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle style, float innerMargin = 0.0f);
    void CreateGroupWithHeader(
        int32_t groupNumber, V2::ListItemGroupStyle listItemGroupStyle, int32_t itemNumber = GROUP_ITEM_NUMBER);
    void CreateGroupWithFooter(
        int32_t groupNumber, V2::ListItemGroupStyle listItemGroupStyle, int32_t itemNumber = GROUP_ITEM_NUMBER);
    void CreateGroupOnlySmallItem(
        int32_t groupNumber, V2::ListItemGroupStyle listItemGroupStyle, int32_t itemNumber = GROUP_ITEM_NUMBER);
    void MountCustomStickyBands(const RefPtr<FrameNode>& groupNode, const RefPtr<ListItemGroupPattern>& group,
        const RefPtr<FrameNode>& header, const RefPtr<FrameNode>& footer, RefPtr<CustomNode>& customHeader,
        RefPtr<CustomNode>& customFooter);
};

void ListGroupFocusTestNg::CreateFixedFocusGroup(float headerLength, float footerLength, float targetLength,
    float headerMargin, float leadingSpace)
{
    auto model = CreateList();
    ViewAbstract::SetHeight(CalcLength(100.0f));
    model.SetSticky(V2::StickyStyle::BOTH);
    if (Positive(leadingSpace)) {
        CreateListItem();
        ViewAbstract::SetHeight(CalcLength(leadingSpace));
        ViewStackProcessor::GetInstance()->Pop();
        ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    }
    auto group = CreateListItemGroup();
    group.SetHeader([build = GetRowOrColBuilder(WIDTH, headerLength), headerMargin]() {
        build();
        MarginProperty margin;
        margin.bottom = CalcLength(headerMargin);
        ViewAbstract::SetMargin(margin);
    });
    group.SetFooter(GetRowOrColBuilder(WIDTH, footerLength));
    CreateListItem();
    ViewAbstract::SetHeight(CalcLength(targetLength));
    ViewStackProcessor::GetInstance()->Pop();
    ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    ViewStackProcessor::GetInstance()->Pop();
    ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    CreateListItems(FOCUS_GROUP_ITEM_COUNT);
    CreateDone();
}

void ListGroupFocusTestNg::CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle style, float innerMargin)
{
    auto model = CreateList();
    model.SetLanes(NARROW_BAND_LANES);
    model.SetSticky(style);
    model.SetListItemAlign(V2::ListItemAlign::START);
    auto group = CreateListItemGroup();
    auto band = [buildBand = GetRowOrColBuilder(WIDTH / 4.0f, GROUP_HEADER_LEN),
                    buildChild = GetRowOrColBuilder(20.0f, 20.0f), style, innerMargin]() {
        buildBand();
        if (innerMargin > 0.0f) {
            MarginProperty margin;
            (style == V2::StickyStyle::HEADER ? margin.bottom : margin.top) = CalcLength(innerMargin);
            ViewAbstract::SetMargin(margin);
        }
        buildChild();
        ViewStackProcessor::GetInstance()->Pop();
    };
    if (style == V2::StickyStyle::HEADER) {
        group.SetHeader(std::move(band));
    } else {
        group.SetFooter(std::move(band));
    }
    CreateListItems(NARROW_BAND_ITEM_COUNT);
    CreateDone();
}

void ListGroupFocusTestNg::MountCustomStickyBands(const RefPtr<FrameNode>& groupNode,
    const RefPtr<ListItemGroupPattern>& group, const RefPtr<FrameNode>& header, const RefPtr<FrameNode>& footer,
    RefPtr<CustomNode>& customHeader, RefPtr<CustomNode>& customFooter)
{
    auto* registry = ElementRegister::GetInstance();
    customHeader = CustomNode::CreateCustomNode(registry->MakeUniqueId(), "FocusHeader");
    customFooter = CustomNode::CreateCustomNode(registry->MakeUniqueId(), "FocusFooter");
    // Wrap the laid-out bands without changing the frame IDs in the sticky layout records.
    group->AddHeader(customHeader);
    header->MountToParent(customHeader);
    group->AddFooter(customFooter);
    footer->MountToParent(customFooter);
    ASSERT_EQ(header->GetParentFrameNode(), groupNode);
    ASSERT_EQ(footer->GetParentFrameNode(), groupNode);
    ASSERT_TRUE(group->GetStickyOffset(true).has_value());
    ASSERT_TRUE(group->GetStickyOffset(false).has_value());
    ASSERT_EQ(group->GetStickyOffset(true)->nodeId, header->GetId());
    ASSERT_EQ(group->GetStickyOffset(false)->nodeId, footer->GetId());
}

void ListGroupFocusTestNg::CreateGroupWithHeader(
    int32_t groupNumber, V2::ListItemGroupStyle listItemGroupStyle, int32_t itemNumber)
{
    for (int32_t index = 0; index < groupNumber; index++) {
        auto header = GetRowOrColBuilder(FILL_LENGTH, Dimension(GROUP_HEADER_LEN));
        ListItemGroupModelNG groupModel = CreateListItemGroup(listItemGroupStyle);
        groupModel.SetSpace(Dimension(SPACE));
        groupModel.SetDivider(ITEM_DIVIDER);
        groupModel.SetHeader(std::move(header));
        CreateListItems(itemNumber, static_cast<V2::ListItemStyle>(listItemGroupStyle));
        ViewStackProcessor::GetInstance()->Pop();
        ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    }
}

void ListGroupFocusTestNg::CreateGroupWithFooter(
    int32_t groupNumber, V2::ListItemGroupStyle listItemGroupStyle, int32_t itemNumber)
{
    for (int32_t index = 0; index < groupNumber; index++) {
        auto footer = GetRowOrColBuilder(FILL_LENGTH, Dimension(GROUP_HEADER_LEN));
        ListItemGroupModelNG groupModel = CreateListItemGroup(listItemGroupStyle);
        groupModel.SetSpace(Dimension(SPACE));
        groupModel.SetDivider(ITEM_DIVIDER);
        groupModel.SetFooter(std::move(footer));
        CreateListItems(itemNumber, static_cast<V2::ListItemStyle>(listItemGroupStyle));
        ViewStackProcessor::GetInstance()->Pop();
        ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    }
}

void ListGroupFocusTestNg::CreateGroupOnlySmallItem(
    int32_t groupNumber, V2::ListItemGroupStyle listItemGroupStyle, int32_t itemNumber)
{
    for (int32_t index = 0; index < groupNumber; index++) {
        ListItemGroupModelNG groupModel = CreateListItemGroup(listItemGroupStyle);
        groupModel.SetSpace(Dimension(SPACE));
        CreateListItems(itemNumber, static_cast<V2::ListItemStyle>(listItemGroupStyle));
        ViewStackProcessor::GetInstance()->Pop();
        ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    }
}

HWTEST_F(ListGroupFocusTestNg, FocusStickyInsets001, TestSize.Level1)
{
    ListModelNG model = CreateList();
    model.SetSticky(V2::StickyStyle::HEADER);
    CreateGroupWithHeader(1, V2::ListItemGroupStyle::NONE);
    CreateGroupOnlySmallItem(1, V2::ListItemGroupStyle::NONE);
    CreateGroupWithHeader(GROUP_NUMBER - 2, V2::ListItemGroupStyle::NONE);
    CreateDone();

    auto group = GetChildFrameNode(frameNode_, 0);
    auto nextGroup = GetChildFrameNode(frameNode_, 1);
    ASSERT_NE(group, nullptr);
    ASSERT_NE(nextGroup, nullptr);
    auto header = GetChildFrameNode(group, HEADER_INDEX);
    auto item = GetChildFrameNode(group, HEADER_INDEX + 1);
    auto laterItem = GetChildFrameNode(group, HEADER_INDEX + 2);
    auto nextItem = GetChildFrameNode(nextGroup, 0);
    ASSERT_NE(header, nullptr);
    ASSERT_NE(item, nullptr);
    ASSERT_NE(laterItem, nullptr);
    ASSERT_NE(nextItem, nullptr);
    auto groupPattern = group->GetPattern<ListItemGroupPattern>();
    ASSERT_NE(groupPattern, nullptr);
    ASSERT_TRUE(groupPattern->GetStickyOffset(true));
    EXPECT_EQ(groupPattern->GetStickyOffset(true)->nodeId, header->GetId());
    for (const auto& node : { frameNode_, group, header, item, laterItem }) {
        UpdateMockPaintRect(node);
    }
    const auto laterTop = laterItem->GetTransformRelativeOffset().GetY();
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START), 0.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, laterItem, ScrollAlign::START), GROUP_HEADER_LEN - laterTop);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, laterItem, ScrollAlign::CENTER),
        (HEIGHT - laterItem->GetPaintRectWithTransform().Height()) / 2.0f - laterTop);

    ScrollTo(ITEM_MAIN_SIZE);
    ASSERT_TRUE(groupPattern->GetStickyOffset(true));
    EXPECT_FLOAT_EQ(groupPattern->GetStickyOffset(true)->normalOffset, 0.0f);
    EXPECT_EQ(groupPattern->GetStickyOffset(true)->nodeId, header->GetId());
    for (const auto& node : { frameNode_, group, header, item, nextGroup, nextItem }) {
        UpdateMockPaintRect(node);
    }
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START),
        GROUP_HEADER_LEN - item->GetTransformRelativeOffset().GetY());
    EXPECT_EQ(GetStickyFocusOffset(pattern_, header, ScrollAlign::START), 5.0f);
    ASSERT_TRUE(nextItem->IsActive());
    EXPECT_EQ(GetStickyFocusOffset(pattern_, nextItem, ScrollAlign::START),
        5.0f - nextItem->GetTransformRelativeOffset().GetY());
}

/**
 * @tc.name: FocusStickyInsets002
 * @tc.desc: END uses the normal footer edge; WHEN_NEEDED keeps a currently exposed target.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyInsets002, TestSize.Level1)
{
    ListModelNG model = CreateList();
    model.SetSticky(V2::StickyStyle::FOOTER);
    CreateListItems(GROUP_ITEM_NUMBER);
    CreateGroupWithFooter(GROUP_NUMBER, V2::ListItemGroupStyle::NONE);
    CreateDone();
    ScrollTo(ITEM_MAIN_SIZE);

    auto group = GetChildFrameNode(frameNode_, GROUP_ITEM_NUMBER);
    ASSERT_NE(group, nullptr);
    auto footer = GetChildFrameNode(group, GROUP_ITEM_NUMBER);
    auto item = GetChildFrameNode(group, GROUP_ITEM_NUMBER - 1);
    auto groupPattern = group->GetPattern<ListItemGroupPattern>();
    ASSERT_NE(footer, nullptr);
    ASSERT_NE(item, nullptr);
    ASSERT_NE(groupPattern, nullptr);
    ASSERT_TRUE(groupPattern->GetStickyOffset(false));
    EXPECT_EQ(groupPattern->GetStickyOffset(false)->nodeId, footer->GetId());
    for (const auto& node : { frameNode_, group, item, footer }) {
        UpdateMockPaintRect(node);
    }
    const auto bottom = frameNode_->GetGeometryNode()->GetPaddingSize().Height();
    const auto itemBottom = item->GetTransformRelativeOffset().GetY() + item->GetPaintRectWithTransform().Height();
    const auto toFooter = bottom - GROUP_HEADER_LEN - itemBottom;
    ASSERT_GT(toFooter, 0.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END, FocusScrollMode::WHEN_NEEDED), 0.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END), toFooter);
}

/**
 * @tc.name: FocusStickyInsets003
 * @tc.desc: In horizontal RTL layout START avoids a header that pins at the physical right edge.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyInsets003, TestSize.Level1)
{
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    ListModelNG model = CreateList();
    ViewAbstract::SetWidth(CalcLength(400));
    model.SetListDirection(Axis::HORIZONTAL);
    model.SetSticky(V2::StickyStyle::HEADER);
    CreateGroupWithHeader(GROUP_NUMBER, V2::ListItemGroupStyle::NONE);
    CreateDone();

    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto header = GetChildFrameNode(group, HEADER_INDEX);
    auto item = GetChildFrameNode(group, HEADER_INDEX + GROUP_ITEM_NUMBER);
    ASSERT_NE(header, nullptr);
    ASSERT_NE(item, nullptr);
    ASSERT_TRUE(pattern_->IsReverse());
    for (const auto& node : { frameNode_, group, header, item }) {
        UpdateMockPaintRect(node);
    }
    const auto right = frameNode_->GetGeometryNode()->GetPaddingSize().Width();
    const auto itemRight = item->GetTransformRelativeOffset().GetX() + item->GetPaintRectWithTransform().Width();
    const auto toHeader = right - GROUP_HEADER_LEN - itemRight;
    ASSERT_GT(toHeader, 0.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START), toHeader);
}

/**
 * @tc.name: FocusStickyRowHeader
 * @tc.desc: A left-side header reserves the leading edge for targets in the right-hand lane.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyRowHeader, TestSize.Level1)
{
    CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle::HEADER);
    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto header = GetChildFrameNode(group, HEADER_INDEX);
    auto secondRowRight = GetChildFrameNode(group, HEADER_INDEX + 4);
    auto firstRowRight = GetChildFrameNode(group, HEADER_INDEX + 2);
    ASSERT_NE(header, nullptr);
    ASSERT_NE(secondRowRight, nullptr);
    ASSERT_NE(firstRowRight, nullptr);
    for (const auto& node : { frameNode_, group, header, secondRowRight }) {
        UpdateMockPaintRect(node);
    }
    ASSERT_LE(header->GetGeometryNode()->GetFrameRect().Right(),
        secondRowRight->GetGeometryNode()->GetFrameRect().Left());
    auto groupPattern = group->GetPattern<ListItemGroupPattern>();
    ASSERT_TRUE(groupPattern->GetStickyOffset(true));
    EXPECT_EQ(groupPattern->GetStickyOffset(true)->nodeId, header->GetId());
    const auto secondRowTop = secondRowRight->GetTransformRelativeOffset().GetY();
    EXPECT_EQ(GetStickyFocusOffset(pattern_, secondRowRight, ScrollAlign::START), GROUP_HEADER_LEN - secondRowTop);

    ScrollTo(GROUP_HEADER_LEN - 10.0f);
    for (const auto& node : { frameNode_, group, header, firstRowRight }) {
        UpdateMockPaintRect(node);
    }
    ASSERT_TRUE(groupPattern->GetStickyOffset(true));
    EXPECT_FLOAT_EQ(groupPattern->GetStickyOffset(true)->normalOffset, 0.0f);
    const auto firstRowTop = firstRowRight->GetTransformRelativeOffset().GetY();
    ASSERT_FLOAT_EQ(firstRowTop, 10.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, firstRowRight, ScrollAlign::START, FocusScrollMode::WHEN_NEEDED),
        GROUP_HEADER_LEN - firstRowTop);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, firstRowRight, ScrollAlign::CENTER, FocusScrollMode::WHEN_NEEDED),
        (HEIGHT - firstRowRight->GetPaintRectWithTransform().Height()) / 2.0f - firstRowTop);
    auto headerChild = GetChildFrameNode(header, 0);
    ASSERT_NE(headerChild, nullptr);
    UpdateMockPaintRect(headerChild);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, headerChild, ScrollAlign::START),
        5.0f - headerChild->GetTransformRelativeOffset().GetY());
}

/**
 * @tc.name: FocusStickyRowFooter
 * @tc.desc: A pinned left-side footer reserves the trailing edge for a right-hand target in the last visible row.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyRowFooter, TestSize.Level1)
{
    CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle::FOOTER);
    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto groupPattern = group->GetPattern<ListItemGroupPattern>();
    auto footer = AceType::DynamicCast<FrameNode>(groupPattern->GetFooterNode());
    ASSERT_TRUE(groupPattern->GetStickyOffset(false));
    EXPECT_FLOAT_EQ(groupPattern->GetStickyOffset(false)->normalOffset, 0.0f);
    ASSERT_NE(footer, nullptr);
    EXPECT_EQ(groupPattern->GetStickyOffset(false)->nodeId, footer->GetId());
    auto item = GetChildFrameNode(group, 7);
    ASSERT_NE(item, nullptr);
    for (const auto& node : { frameNode_, group, footer, item }) {
        UpdateMockPaintRect(node);
    }
    ASSERT_LE(footer->GetGeometryNode()->GetFrameRect().Right(), item->GetGeometryNode()->GetFrameRect().Left());
    const auto itemEnd = item->GetTransformRelativeOffset().GetY() + item->GetPaintRectWithTransform().Height();
    ASSERT_FLOAT_EQ(itemEnd, HEIGHT);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END), HEIGHT - GROUP_HEADER_LEN - itemEnd);
    auto footerChild = GetChildFrameNode(footer, 0);
    ASSERT_NE(footerChild, nullptr);
    UpdateMockPaintRect(footerChild);
    const auto childEnd =
        footerChild->GetTransformRelativeOffset().GetY() + footerChild->GetPaintRectWithTransform().Height();
    EXPECT_EQ(GetStickyFocusOffset(pattern_, footerChild, ScrollAlign::END), HEIGHT - 5.0f - childEnd);

    layoutProperty_->UpdateStickyStyle(V2::StickyStyle::NONE);
    frameNode_->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    FlushUITasks();
    for (const auto& node : { frameNode_, group, item }) {
        UpdateMockPaintRect(node);
    }
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END), HEIGHT - 5.0f - itemEnd);
}

/**
 * @tc.name: FocusStickyHeaderPaintBounds
 * @tc.desc: The header's trailing margin participates in layout but does not extend focus avoidance.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyHeaderPaintBounds, TestSize.Level1)
{
    constexpr float innerMargin = 12.0f;
    CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle::HEADER, innerMargin);
    ScrollTo(GROUP_HEADER_LEN + innerMargin - 10.0f);
    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto header = GetChildFrameNode(group, HEADER_INDEX);
    auto item = GetChildFrameNode(group, HEADER_INDEX + 2);
    ASSERT_NE(header, nullptr);
    ASSERT_NE(item, nullptr);
    for (const auto& node : { frameNode_, group, header, item }) {
        UpdateMockPaintRect(node);
    }

    const auto headerEnd = header->GetTransformRelativeOffset().GetY() + header->GetPaintRectWithTransform().Height();
    const auto itemStart = item->GetTransformRelativeOffset().GetY();
    ASSERT_FLOAT_EQ(itemStart, 10.0f);
    ASSERT_GT(headerEnd, itemStart);
    // A layout-only adjustment must not change the mocked painted edge.
    header->GetGeometryNode()->SetSelfAdjust(RectF(0.0f, 7.0f, 0.0f, 9.0f));
    const auto move = GetStickyFocusOffset(pattern_, item, ScrollAlign::START, FocusScrollMode::WHEN_NEEDED);
    ASSERT_TRUE(move.has_value());
    EXPECT_FLOAT_EQ(*move, headerEnd - itemStart);
    int32_t scrollCalls = 0;
    eventHub_->SetOnWillScroll([&scrollCalls](const Dimension& offset, ScrollState, ScrollSource) {
        ++scrollCalls;
        return ScrollFrameResult { .offset = offset };
    });
    EXPECT_TRUE(pattern_->GetScrollOffsetAbility().scrollFunc(*move));
    FlushUITasks();
    eventHub_->SetOnWillScroll(nullptr);
    EXPECT_EQ(scrollCalls, 1);
    for (const auto& node : { frameNode_, group, header, item }) {
        UpdateMockPaintRect(node);
    }
    const auto finalHeaderEnd =
        header->GetTransformRelativeOffset().GetY() + header->GetPaintRectWithTransform().Height();
    EXPECT_FLOAT_EQ(item->GetTransformRelativeOffset().GetY(), finalHeaderEnd);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START, FocusScrollMode::WHEN_NEEDED), 0.0f);
}

/**
 * @tc.name: FocusStickyFooterPaintBounds
 * @tc.desc: END avoids a pinned footer's painted edge and can leave the target in its leading margin.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyFooterPaintBounds, TestSize.Level1)
{
    constexpr float innerMargin = 12.0f;
    CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle::FOOTER, innerMargin);
    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto footer = AceType::DynamicCast<FrameNode>(group->GetPattern<ListItemGroupPattern>()->GetFooterNode());
    auto item = GetChildFrameNode(group, 7);
    ASSERT_NE(footer, nullptr);
    ASSERT_NE(item, nullptr);
    for (const auto& node : { frameNode_, group, footer, item }) {
        UpdateMockPaintRect(node);
    }

    const auto footerStart = footer->GetTransformRelativeOffset().GetY();
    const auto itemEnd = item->GetTransformRelativeOffset().GetY() + item->GetPaintRectWithTransform().Height();
    ASSERT_GT(itemEnd, footerStart);
    const auto move = GetStickyFocusOffset(pattern_, item, ScrollAlign::END);
    ASSERT_TRUE(move.has_value());
    EXPECT_FLOAT_EQ(*move, footerStart - itemEnd);
    EXPECT_TRUE(pattern_->GetScrollOffsetAbility().scrollFunc(*move));
    FlushUITasks();
    for (const auto& node : { frameNode_, group, footer, item }) {
        UpdateMockPaintRect(node);
    }
    const auto finalItemEnd = item->GetTransformRelativeOffset().GetY() + item->GetPaintRectWithTransform().Height();
    EXPECT_FLOAT_EQ(finalItemEnd, footer->GetTransformRelativeOffset().GetY());
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END, FocusScrollMode::WHEN_NEEDED), 0.0f);
}

/**
 * @tc.name: FocusStickyAutoHeader
 * @tc.desc: AUTO reveals a target behind a pinned header even when the original offset is zero.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyAutoHeader, TestSize.Level1)
{
    constexpr float targetStart = 10.0f;
    CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle::HEADER);
    ScrollTo(GROUP_HEADER_LEN - targetStart);
    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto header = GetChildFrameNode(group, HEADER_INDEX);
    auto item = GetChildFrameNode(group, HEADER_INDEX + 2);
    ASSERT_NE(header, nullptr);
    ASSERT_NE(item, nullptr);
    for (const auto& node : { frameNode_, group, header, item }) {
        UpdateMockPaintRect(node);
    }
    const MoveOffsetParam param { .isVertical = true };
    EXPECT_FLOAT_EQ(ScrollableUtils::GetMoveOffset(frameNode_, item, param), 0.0f);
    const auto move = pattern_->TryGetFocusAutoScrollOffset(item, param);
    ASSERT_TRUE(move.has_value());
    EXPECT_FLOAT_EQ(*move, GROUP_HEADER_LEN - targetStart);
    EXPECT_FALSE(pattern_->TryGetFocusAutoScrollOffset(header, param));
    EXPECT_TRUE(pattern_->GetScrollOffsetAbility().scrollFunc(*move));
    FlushUITasks();
    for (const auto& node : { frameNode_, group, header, item }) {
        UpdateMockPaintRect(node);
    }
    EXPECT_FLOAT_EQ(item->GetTransformRelativeOffset().GetY(),
        header->GetTransformRelativeOffset().GetY() + header->GetPaintRectWithTransform().Height());
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, param), 0.0f);
}

/**
 * @tc.name: FocusStickyAutoFooter
 * @tc.desc: AUTO replaces the ordinary offset when the target still overlaps a pinned footer.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyAutoFooter, TestSize.Level1)
{
    CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle::FOOTER);
    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto footer = AceType::DynamicCast<FrameNode>(group->GetPattern<ListItemGroupPattern>()->GetFooterNode());
    auto item = GetChildFrameNode(group, 7);
    ASSERT_NE(footer, nullptr);
    ASSERT_NE(item, nullptr);
    for (const auto& node : { frameNode_, group, footer, item }) {
        UpdateMockPaintRect(node);
    }
    const MoveOffsetParam param { .isVertical = true };
    EXPECT_FLOAT_EQ(ScrollableUtils::GetMoveOffset(frameNode_, item, param), -5.0f);
    const auto move = pattern_->TryGetFocusAutoScrollOffset(item, param);
    ASSERT_TRUE(move.has_value());
    EXPECT_FLOAT_EQ(*move, -GROUP_HEADER_LEN);
}

/**
 * @tc.name: FocusStickyAutoInvalidGeometrySkipsCustomBands
 * @tc.desc: AUTO validates geometry before resolving custom bands and uses ordinary reveal for their descendants.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyAutoInvalidGeometrySkipsCustomBands, TestSize.Level1)
{
    CreateFixedFocusGroup(40.0f, 40.0f, 40.0f);
    ScrollTo(70.0f);
    auto groupNode = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(groupNode, nullptr);
    auto group = groupNode->GetPattern<ListItemGroupPattern>();
    auto header = AceType::DynamicCast<FrameNode>(group->GetHeaderNode());
    auto footer = AceType::DynamicCast<FrameNode>(group->GetFooterNode());
    auto item = GetChildFrameNode(groupNode, HEADER_INDEX + 1);
    for (const auto& node : { frameNode_, groupNode, item, header, footer }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }

    RefPtr<CustomNode> customHeader;
    RefPtr<CustomNode> customFooter;
    MountCustomStickyBands(groupNode, group, header, footer, customHeader, customFooter);
    const MoveOffsetParam param { .isVertical = true };
    ASSERT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, param), 50.0f);
    for (const auto& band : { header, footer }) {
        auto paint = AceType::DynamicCast<MockRenderContext>(band->GetRenderContext());
        ASSERT_NE(paint, nullptr);
        paint->SetPaintRectWithTransform(RectF(0.0f, 0.0f, WIDTH, std::numeric_limits<float>::infinity()));
    }

    int32_t renderCalls = 0;
    const auto render = [&renderCalls](int64_t, bool&) -> RefPtr<UINode> {
        ++renderCalls;
        return nullptr;
    };
    customHeader->SetRenderFunction(render);
    customFooter->SetRenderFunction(render);
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(header, param), std::nullopt);
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(footer, param), std::nullopt);
    EXPECT_EQ(renderCalls, 0);

    for (const auto& band : { header, footer }) {
        UpdateMockPaintRect(band);
        EXPECT_TRUE(ScrollableUtils::GetFocusScrollGeometry(frameNode_, band, Axis::VERTICAL).has_value());
        EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(band, param), std::nullopt);
    }
    EXPECT_EQ(renderCalls, 0);
    EXPECT_EQ(group->GetHeaderNode(), header);
    EXPECT_EQ(group->GetFooterNode(), footer);
    EXPECT_EQ(renderCalls, 2);
}

/**
 * @tc.name: FocusStickyEmptyBaseSafeViewport
 * @tc.desc: Sticky edges cannot turn an empty List focus area into a START or END scroll request.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyEmptyBaseSafeViewport, TestSize.Level1)
{
    CreateFixedFocusGroup(1.0f, 1.0f, 2.0f, 5.0f, 20.0f);
    layoutProperty_->UpdateUserDefinedIdealSize(CalcSize(CalcLength(WIDTH), CalcLength(8.0f)));
    frameNode_->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    FlushUITasks();
    ScrollTo(20.0f);
    auto group = GetChildFrameNode(frameNode_, 1);
    ASSERT_NE(group, nullptr);
    auto item = GetChildFrameNode(group, 1);
    ASSERT_NE(item, nullptr);
    auto focus = item->GetOrCreateFocusHub();
    ASSERT_NE(focus, nullptr);
    for (const auto style : { V2::StickyStyle::NONE, V2::StickyStyle::BOTH }) {
        layoutProperty_->UpdateStickyStyle(style);
        for (const auto align : { ScrollAlign::START, ScrollAlign::END, ScrollAlign::AUTO }) {
            ScrollTo(20.0f);
            for (const auto& node : { frameNode_, group, GetChildFrameNode(group, 0), item,
                     GetChildFrameNode(group, 2) }) {
                ASSERT_NE(node, nullptr);
                UpdateMockPaintRect(node);
            }
            const auto geometry = ScrollableUtils::GetFocusScrollGeometry(frameNode_, item, Axis::VERTICAL);
            ASSERT_TRUE(geometry);
            ASSERT_FLOAT_EQ(geometry->viewportLength, 8.0f);
            ASSERT_FLOAT_EQ(geometry->focusMargin, 5.0f);
            ASSERT_FLOAT_EQ(item->GetTransformRelativeOffset().GetY(), 6.0f);
            ASSERT_FLOAT_EQ(geometry->targetLength, 2.0f);
            pattern_->SetFocusScrollAlign(align, FocusScrollMode::ALWAYS);
            if (align == ScrollAlign::AUTO) {
                const auto offset = pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true });
                if (style == V2::StickyStyle::NONE) {
                    EXPECT_EQ(offset, std::nullopt);
                } else {
                    EXPECT_EQ(offset, -1.0f);
                }
                continue;
            }
            EXPECT_EQ(GetStickyFocusOffset(pattern_, item, align), std::nullopt);
            int32_t calls = 0;
            eventHub_->SetOnWillScroll([&calls](const Dimension& offset, ScrollState, ScrollSource) {
                ++calls;
                return ScrollFrameResult { .offset = offset };
            });
            EXPECT_FALSE(focus->ScrollByOffsetToParent(frameNode_));
            eventHub_->SetOnWillScroll(nullptr);
            EXPECT_EQ(calls, 0);
            EXPECT_DOUBLE_EQ(pattern_->GetTotalOffset(), 20.0);
        }
    }
}

/**
 * @tc.name: FocusStickyMissingLayoutSkipsCustomBands
 * @tc.desc: Resolving alignment for an ordinary ListItem must not render a custom header without a sticky record.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyMissingLayoutSkipsCustomBands, TestSize.Level1)
{
    CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle::HEADER);
    auto groupNode = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(groupNode, nullptr);
    auto group = groupNode->GetPattern<ListItemGroupPattern>();
    auto header = AceType::DynamicCast<FrameNode>(group->GetHeaderNode());
    auto item = GetChildFrameNode(groupNode, 1);
    for (const auto& node : { frameNode_, groupNode, header, item }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }
    auto customHeader = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "FocusHeader");
    group->AddHeader(customHeader);
    header->MountToParent(customHeader);
    group->stickyHeaderOffset_.reset();
    int32_t renderCalls = 0;
    customHeader->SetRenderFunction([&renderCalls](int64_t, bool&) -> RefPtr<UINode> {
        ++renderCalls;
        return nullptr;
    });
    const MoveOffsetParam param { .isVertical = true };
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, param), std::nullopt);
    EXPECT_EQ(renderCalls, 0);
    EXPECT_EQ(group->GetHeaderNode(), header);
    EXPECT_EQ(renderCalls, 1);
}

/**
 * @tc.name: FocusStickyAutoNormalHeader
 * @tc.desc: AUTO uses the normal header edge before the header has started sticking.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyAutoNormalHeader, TestSize.Level1)
{
    auto model = CreateList();
    model.SetSticky(V2::StickyStyle::HEADER);
    auto groupModel = CreateListItemGroup();
    groupModel.SetHeader(GetRowOrColBuilder(WIDTH, GROUP_HEADER_LEN));
    CreateListItems(1);
    CreateListItem();
    ViewAbstract::SetHeight(CalcLength(HEIGHT - GROUP_HEADER_LEN));
    ViewStackProcessor::GetInstance()->Pop();
    ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    CreateListItems(FOCUS_GROUP_ITEM_COUNT);
    CreateDone();

    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto header = GetChildFrameNode(group, HEADER_INDEX);
    auto item = GetChildFrameNode(group, HEADER_INDEX + 2);
    ASSERT_NE(header, nullptr);
    ASSERT_NE(item, nullptr);
    for (const auto& node : { frameNode_, group, header, item }) {
        UpdateMockPaintRect(node);
    }
    const auto& headerOffset = group->GetPattern<ListItemGroupPattern>()->GetStickyOffset(true);
    ASSERT_TRUE(headerOffset.has_value());
    EXPECT_FLOAT_EQ(headerOffset->normalOffset, 0.0f);
    const MoveOffsetParam param { .isVertical = true };
    EXPECT_FLOAT_EQ(ScrollableUtils::GetMoveOffset(frameNode_, item, param), -ITEM_MAIN_SIZE - 5.0f);
    const auto move = pattern_->TryGetFocusAutoScrollOffset(item, param);
    ASSERT_TRUE(move.has_value());
    EXPECT_FLOAT_EQ(*move, -ITEM_MAIN_SIZE);
    EXPECT_TRUE(pattern_->GetScrollOffsetAbility().scrollFunc(*move));
    FlushUITasks();
    EXPECT_FLOAT_EQ(GetChildY(frameNode_, 0) + GetChildY(group, HEADER_INDEX + 2), GROUP_HEADER_LEN);
}

/**
 * @tc.name: FocusStickyAutoBoth
 * @tc.desc: AUTO keeps an oversized target that already covers the available area between both sticky bands.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyAutoBoth, TestSize.Level1)
{
    auto model = CreateList();
    model.SetSticky(V2::StickyStyle::BOTH);
    auto groupModel = CreateListItemGroup();
    groupModel.SetHeader(GetRowOrColBuilder(WIDTH, GROUP_HEADER_LEN));
    groupModel.SetFooter(GetRowOrColBuilder(WIDTH, GROUP_HEADER_LEN));
    CreateListItem();
    ViewAbstract::SetHeight(CalcLength(HEIGHT));
    ViewStackProcessor::GetInstance()->Pop();
    ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    CreateListItems(FOCUS_GROUP_ITEM_COUNT);
    CreateDone();
    ScrollTo(GROUP_HEADER_LEN + GROUP_HEADER_LEN / 2.0f);

    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto groupPattern = group->GetPattern<ListItemGroupPattern>();
    auto header = AceType::DynamicCast<FrameNode>(groupPattern->GetHeaderNode());
    auto footer = AceType::DynamicCast<FrameNode>(groupPattern->GetFooterNode());
    auto item = GetChildFrameNode(group, HEADER_INDEX + 1);
    ASSERT_NE(header, nullptr);
    ASSERT_NE(footer, nullptr);
    ASSERT_NE(item, nullptr);
    for (const auto& node : { frameNode_, group, header, footer, item }) {
        UpdateMockPaintRect(node);
    }
    const auto& headerOffset = groupPattern->GetStickyOffset(true);
    const auto& footerOffset = groupPattern->GetStickyOffset(false);
    ASSERT_TRUE(headerOffset.has_value() && footerOffset.has_value());
    EXPECT_FLOAT_EQ(headerOffset->normalOffset, 0.0f);
    EXPECT_FLOAT_EQ(footerOffset->normalOffset, 0.0f);
    const MoveOffsetParam param { .isVertical = true };
    EXPECT_FLOAT_EQ(ScrollableUtils::GetMoveOffset(frameNode_, item, param), GROUP_HEADER_LEN / 2.0f - 5.0f);
    const auto move = pattern_->TryGetFocusAutoScrollOffset(item, param);
    ASSERT_TRUE(move.has_value());
    EXPECT_FLOAT_EQ(*move, 0.0f);
}

/**
 * @tc.name: FocusStickyCenterWhenNeeded
 * @tc.desc: Test exposure between the sticky bands, but center within the full List content viewport.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyCenterWhenNeeded, TestSize.Level1)
{
    CreateFixedFocusGroup(20.0f, 30.0f, 200.0f);
    ScrollTo(50.0f);
    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto header = GetChildFrameNode(group, 0);
    auto item = GetChildFrameNode(group, 1);
    auto footer = GetChildFrameNode(group, 2);
    for (const auto& node : { frameNode_, group, header, item, footer }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }
    ASSERT_FLOAT_EQ(header->GetTransformRelativeOffset().GetY() + header->GetPaintRectWithTransform().Height(), 20.0f);
    ASSERT_FLOAT_EQ(footer->GetTransformRelativeOffset().GetY(), 70.0f);
    auto paint = AceType::DynamicCast<MockRenderContext>(item->GetRenderContext());
    ASSERT_NE(paint, nullptr);
    auto centerOffset = [group, paint, item, this](float top, float height,
        FocusScrollMode mode = FocusScrollMode::WHEN_NEEDED) {
        const auto localTop = top - group->GetTransformRelativeOffset().GetY();
        paint->SetPaintRectWithTransform(RectF(0.0f, localTop, WIDTH, height));
        return GetStickyFocusOffset(pattern_, item, ScrollAlign::CENTER, mode).value_or(0.0f);
    };

    // Both targets fit in the ordinary safe viewport, but overlap the header or footer.
    EXPECT_FLOAT_EQ(centerOffset(10.0f, 30.0f), 25.0f);
    EXPECT_FLOAT_EQ(centerOffset(50.0f, 30.0f), -15.0f);
    EXPECT_FLOAT_EQ(centerOffset(20.0f, 30.0f), 0.0f);
    // A large target is exposed only when it covers the entire [20, 70] interval.
    EXPECT_FLOAT_EQ(centerOffset(5.0f, 60.0f), 15.0f);
    EXPECT_FLOAT_EQ(centerOffset(10.0f, 60.0f), 0.0f);
    EXPECT_FLOAT_EQ(centerOffset(10.0f, 60.0f, FocusScrollMode::ALWAYS), 10.0f);
}

/**
 * @tc.name: FocusStickyAutoHorizontalRtl
 * @tc.desc: AUTO avoids a horizontal RTL header on the physical trailing side.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyAutoHorizontalRtl, TestSize.Level1)
{
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    auto model = CreateList();
    ViewAbstract::SetWidth(CalcLength(HEIGHT));
    model.SetListDirection(Axis::HORIZONTAL);
    model.SetSticky(V2::StickyStyle::HEADER);
    CreateGroupWithHeader(GROUP_NUMBER, V2::ListItemGroupStyle::NONE);
    CreateDone();
    ScrollTo(GROUP_HEADER_LEN - 10.0f);

    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto header = GetChildFrameNode(group, HEADER_INDEX);
    auto item = GetChildFrameNode(group, HEADER_INDEX + 1);
    ASSERT_NE(header, nullptr);
    ASSERT_NE(item, nullptr);
    for (const auto& node : { frameNode_, group, header, item }) {
        UpdateMockPaintRect(node);
    }
    ASSERT_TRUE(pattern_->IsReverse());
    const auto headerStart = header->GetTransformRelativeOffset().GetX();
    const auto itemEnd = item->GetTransformRelativeOffset().GetX() + item->GetPaintRectWithTransform().Width();
    ASSERT_GT(itemEnd, headerStart);
    const MoveOffsetParam param { .isVertical = false };
    EXPECT_FLOAT_EQ(ScrollableUtils::GetMoveOffset(frameNode_, item, param), 0.0f);
    const auto move = pattern_->TryGetFocusAutoScrollOffset(item, param);
    ASSERT_TRUE(move.has_value());
    EXPECT_FLOAT_EQ(*move, headerStart - itemEnd);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::CENTER, FocusScrollMode::WHEN_NEEDED),
        (HEIGHT + item->GetPaintRectWithTransform().Width()) / 2.0f - itemEnd);
}

/**
 * @tc.name: FocusStickyOffsetPreservedWhenLayoutIsSkipped
 * @tc.desc: A measure-only swap retains the last sticky layout result.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyOffsetPreservedWhenLayoutIsSkipped, TestSize.Level1)
{
    CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle::FOOTER);
    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto groupPattern = group->GetPattern<ListItemGroupPattern>();
    auto before = groupPattern->GetStickyOffset(false);
    ASSERT_TRUE(before);
    EXPECT_FLOAT_EQ(before->normalOffset, 0.0f);

    auto algorithm = AceType::DynamicCast<ListItemGroupLayoutAlgorithm>(groupPattern->CreateLayoutAlgorithm());
    ASSERT_NE(algorithm, nullptr);
    ASSERT_FALSE(algorithm->GetStickyOffset(false));
    auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(group, group->GetGeometryNode(), group->GetLayoutProperty());
    wrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(algorithm, false, true));
    groupPattern->OnDirtyLayoutWrapperSwap(wrapper, { .skipMeasure = false, .skipLayout = true });

    const auto& after = groupPattern->GetStickyOffset(false);
    ASSERT_TRUE(after);
    EXPECT_EQ(after->nodeId, before->nodeId);
    EXPECT_FLOAT_EQ(after->normalOffset, before->normalOffset);
}

/**
 * @tc.name: FocusStickyHeaderPushedByNextGroup
 * @tc.desc: The short last item overlaps the partially pushed header at the ordinary START position.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyHeaderPushedByNextGroup, TestSize.Level1)
{
    auto model = CreateList();
    model.SetSticky(V2::StickyStyle::HEADER);
    auto firstGroup = CreateListItemGroup();
    firstGroup.SetHeader(GetRowOrColBuilder(WIDTH, GROUP_HEADER_LEN));
    CreateListItems(2);
    CreateListItem();
    ViewAbstract::SetHeight(CalcLength(GROUP_HEADER_LEN / 2.0f));
    ViewStackProcessor::GetInstance()->Pop();
    ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    ViewStackProcessor::GetInstance()->Pop();
    ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    CreateGroupWithHeader(2, V2::ListItemGroupStyle::NONE, 4);
    CreateDone();

    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto header = GetChildFrameNode(group, HEADER_INDEX);
    auto item = GetChildFrameNode(group, HEADER_INDEX + 3);
    ASSERT_NE(header, nullptr);
    ASSERT_NE(item, nullptr);
    for (const auto& node : { frameNode_, group, header, item }) {
        UpdateMockPaintRect(node);
    }
    const float itemTop = item->GetTransformRelativeOffset().GetY();
    const auto move = GetStickyFocusOffset(pattern_, item, ScrollAlign::START);
    ASSERT_TRUE(move.has_value());
    EXPECT_FLOAT_EQ(*move, GROUP_HEADER_LEN - itemTop);

    ScrollTo(itemTop - 5.0f);
    const float pushedHeaderEnd = GetChildY(frameNode_, 0) + GetChildY(group, HEADER_INDEX) + GROUP_HEADER_LEN;
    EXPECT_GT(pushedHeaderEnd, 5.0f);
    EXPECT_LT(pushedHeaderEnd, GROUP_HEADER_LEN);
    ScrollTo(0.0f);
    int32_t scrollCalls = 0;
    eventHub_->SetOnWillScroll([&scrollCalls](const Dimension& offset, ScrollState, ScrollSource) {
        ++scrollCalls;
        return ScrollFrameResult { .offset = offset };
    });
    EXPECT_TRUE(pattern_->GetScrollOffsetAbility().scrollFunc(*move));
    FlushUITasks();
    eventHub_->SetOnWillScroll(nullptr);
    EXPECT_EQ(scrollCalls, 1);
    EXPECT_FLOAT_EQ(GetChildY(group, HEADER_INDEX + 3), GetChildY(group, HEADER_INDEX) + GROUP_HEADER_LEN);
}

/**
 * @tc.name: FocusStickyListEndBoundary
 * @tc.desc: At the List end the Group remains below the leading edge, so its header never pins.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyListEndBoundary, TestSize.Level1)
{
    auto model = CreateList();
    model.SetSticky(V2::StickyStyle::HEADER);
    CreateListItems(3);
    CreateGroupWithHeader(1, V2::ListItemGroupStyle::NONE, 1);
    CreateDone();
    auto group = GetChildFrameNode(frameNode_, 3);
    ASSERT_NE(group, nullptr);
    auto header = GetChildFrameNode(group, HEADER_INDEX);
    auto item = GetChildFrameNode(group, HEADER_INDEX + 1);
    ASSERT_NE(header, nullptr);
    ASSERT_NE(item, nullptr);
    auto groupPattern = group->GetPattern<ListItemGroupPattern>();
    ASSERT_TRUE(groupPattern->GetStickyOffset(true));
    EXPECT_EQ(groupPattern->GetStickyOffset(true)->nodeId, header->GetId());
    for (const auto& node : { frameNode_, group, header, item }) {
        UpdateMockPaintRect(node);
    }
    const auto aligned = GROUP_HEADER_LEN - item->GetTransformRelativeOffset().GetY();
    const auto move = GetStickyFocusOffset(pattern_, item, ScrollAlign::START);
    ASSERT_TRUE(move.has_value());
    EXPECT_FLOAT_EQ(*move, aligned);
    EXPECT_TRUE(pattern_->GetScrollOffsetAbility().scrollFunc(*move));
    FlushUITasks();
    ASSERT_TRUE(groupPattern->GetStickyOffset(true));
    EXPECT_EQ(groupPattern->GetStickyOffset(true)->nodeId, header->GetId());
    const auto itemTop = GetChildY(frameNode_, 3) + GetChildY(group, HEADER_INDEX + 1);
    EXPECT_GT(itemTop, GROUP_HEADER_LEN);
    EXPECT_FLOAT_EQ(itemTop + GetChildHeight(group, HEADER_INDEX + 1), HEIGHT);
}

/**
 * @tc.name: FocusStickyGroupOwnsFocusStyle
 * @tc.desc: The Group rectangle already includes its header and footer.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyGroupOwnsFocusStyle, TestSize.Level1)
{
    CreateFixedFocusGroup(20.0f, 15.0f, 30.0f, 0.0f, 10.0f);
    auto group = GetChildFrameNode(frameNode_, 1);
    ASSERT_NE(group, nullptr);
    for (const auto& node : { frameNode_, group, GetChildFrameNode(group, 0), GetChildFrameNode(group, 2) }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }
    auto item = GetChildFrameNode(group, 1);
    ASSERT_NE(item, nullptr);
    UpdateMockPaintRect(item);
    ASSERT_TRUE(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }).has_value());
    for (const auto& band : { GetChildFrameNode(group, 0), GetChildFrameNode(group, 2) }) {
        auto text = FrameNode::CreateFrameNode(
            V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
        text->MountToParent(band);
        text->GetOrCreateFocusHub()->SetFocusable(true);
        UpdateMockPaintRect(text);
        ASSERT_TRUE(ScrollableUtils::GetFocusScrollGeometry(frameNode_, text, Axis::VERTICAL).has_value());
        EXPECT_FALSE(pattern_->TryGetFocusAutoScrollOffset(text, { .isVertical = true }).has_value());
        EXPECT_FLOAT_EQ(GetStickyFocusOffset(pattern_, text, ScrollAlign::CENTER, FocusScrollMode::WHEN_NEEDED)
                            .value_or(0.0f), 0.0f);
        for (auto align : { ScrollAlign::START, ScrollAlign::END }) {
            FocusMoveOffsetParam param { Axis::VERTICAL, align, FocusScrollMode::ALWAYS };
            EXPECT_EQ(GetStickyFocusOffset(pattern_, text, align),
                ScrollableUtils::GetFocusMoveOffset(frameNode_, text, param));
        }
    }
    for (auto align : { ScrollAlign::START, ScrollAlign::END, ScrollAlign::CENTER }) {
        FocusMoveOffsetParam param { Axis::VERTICAL, align, FocusScrollMode::ALWAYS };
        auto expected = ScrollableUtils::GetFocusMoveOffset(frameNode_, group, param);
        ASSERT_TRUE(expected.has_value());
        EXPECT_EQ(GetStickyFocusOffset(pattern_, group, align), expected);
    }
    EXPECT_FALSE(pattern_->TryGetFocusAutoScrollOffset(group, { .isVertical = true }).has_value());
    EXPECT_FLOAT_EQ(GetStickyFocusOffset(pattern_, group, ScrollAlign::CENTER, FocusScrollMode::WHEN_NEEDED)
                        .value_or(0.0f), 0.0f);
}

void ListGroupFocusTestNg::CheckHorizontalGroupRecovery(bool rtl)
{
    AceApplicationInfo::GetInstance().isRightToLeft_ = rtl;
    auto model = CreateList();
    model.SetListDirection(Axis::HORIZONTAL);
    ViewAbstract::SetWidth(CalcLength(300.0f));
    ViewAbstract::SetHeight(CalcLength(60.0f));
    auto groupModel = CreateListItemGroup();
    groupModel.SetFooter(GetRowOrColBuilder(60.0f, 100.0f));
    CreateListItem();
    ViewAbstract::SetWidth(CalcLength(200.0f));
    ViewStackProcessor::GetInstance()->Pop();
    ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    ViewStackProcessor::GetInstance()->Pop();
    ViewStackProcessor::GetInstance()->StopGetAccessRecording();
    CreateListItems(HORIZONTAL_GROUP_ITEM_COUNT);
    CreateDone();
    auto group = GetChildFrameNode(frameNode_, 0);
    ASSERT_NE(group, nullptr);
    auto groupPattern = group->GetPattern<ListItemGroupPattern>();
    ASSERT_NE(groupPattern, nullptr);
    ASSERT_EQ(groupPattern->GetDisplayStartIndexInGroup(), 0);
    ASSERT_EQ(groupPattern->GetDisplayEndIndexInGroup(), 0);
    ASSERT_FLOAT_EQ(groupPattern->GetFooterMainSize(), 100.0f);
    ASSERT_FLOAT_EQ(group->GetGeometryNode()->GetPaddingRect().Height(), 60.0f);
    pattern_->SetFocusScrollAlign(ScrollAlign::CENTER, FocusScrollMode::ALWAYS);
    EXPECT_TRUE(pattern_->CanRecordFocusRecovery(*frameNode_, 0, 0));
    EXPECT_FALSE(pattern_->CanRecordFocusRecovery(*frameNode_, 0, 1));
    pattern_->ResetFocusScrollAlign();
    EXPECT_FALSE(pattern_->CanRecordFocusRecovery(*frameNode_, 0, 0));
}

/**
 * @tc.name: FocusRecoveryHorizontalGroup
 * @tc.desc: A footer wider than the Group's height must not exclude a visible horizontal item.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusRecoveryHorizontalGroup, TestSize.Level1)
{
    CheckHorizontalGroupRecovery(false);
}

/**
 * @tc.name: FocusRecoveryHorizontalGroupRtl
 * @tc.desc: A horizontal Group also uses laid-out items when the List direction is RTL.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusRecoveryHorizontalGroupRtl, TestSize.Level1)
{
    CheckHorizontalGroupRecovery(true);
}

/**
 * @tc.name: FocusStickyFixedTwoCandidates
 * @tc.desc: AUTO chooses END +50 over START +70 and does not search intermediate pushed positions.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyFixedTwoCandidates, TestSize.Level1)
{
    CreateFixedFocusGroup(40.0f, 40.0f, 40.0f);
    ScrollTo(70.0f);
    auto group = GetChildFrameNode(frameNode_, 0);
    auto header = GetChildFrameNode(group, 0);
    auto item = GetChildFrameNode(group, 1);
    auto footer = GetChildFrameNode(group, 2);
    for (const auto& node : { frameNode_, group, header, item, footer }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }
    ASSERT_FLOAT_EQ(item->GetTransformRelativeOffset().GetY(), -30.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START), 70.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END), 50.0f);
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }), 50.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START, FocusScrollMode::WHEN_NEEDED), 70.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END, FocusScrollMode::WHEN_NEEDED), 50.0f);
}

/**
 * @tc.name: FocusStickyFixedMarginIgnoresPushedGain
 * @tc.desc: AUTO prefers START -10 although END -50 would release more space after the Group pushes its header.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyFixedMarginIgnoresPushedGain, TestSize.Level1)
{
    CreateFixedFocusGroup(40.0f, 40.0f, 60.0f, 40.0f);
    ScrollTo(30.0f);
    auto group = GetChildFrameNode(frameNode_, 0);
    auto header = GetChildFrameNode(group, 0);
    auto item = GetChildFrameNode(group, 1);
    auto footer = GetChildFrameNode(group, 2);
    for (const auto& node : { frameNode_, group, header, item, footer }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }
    ASSERT_FLOAT_EQ(item->GetTransformRelativeOffset().GetY(), 50.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START), -10.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END), -50.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::CENTER), -30.0f);
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }), -10.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END, FocusScrollMode::WHEN_NEEDED), -50.0f);

    EXPECT_TRUE(pattern_->GetScrollOffsetAbility().scrollFunc(-10.0f));
    FlushUITasks();
    for (const auto& node : { frameNode_, group, header, item, footer }) {
        UpdateMockPaintRect(node);
    }
    EXPECT_FLOAT_EQ(item->GetTransformRelativeOffset().GetY(), 40.0f);
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }), 0.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END, FocusScrollMode::WHEN_NEEDED), 0.0f);
}

/**
 * @tc.name: FocusStickyFixedEmptyCurrentArea
 * @tc.desc: An empty current area must not suppress improvement in the normal sticky reference area.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyFixedEmptyCurrentArea, TestSize.Level1)
{
    CreateFixedFocusGroup(40.0f, 40.0f, 200.0f, 0.0f, 20.0f);
    auto group = GetChildFrameNode(frameNode_, 1);
    auto header = GetChildFrameNode(group, 0);
    auto item = GetChildFrameNode(group, 1);
    auto footer = GetChildFrameNode(group, 2);
    for (const auto& node : { frameNode_, group, header, item, footer }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }
    ASSERT_FLOAT_EQ(header->GetTransformRelativeOffset().GetY() + header->GetPaintRectWithTransform().Height(), 60.0f);
    ASSERT_FLOAT_EQ(footer->GetTransformRelativeOffset().GetY(), 60.0f);
    ASSERT_FLOAT_EQ(item->GetTransformRelativeOffset().GetY(), 60.0f);
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }), -20.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START, FocusScrollMode::WHEN_NEEDED), -20.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::CENTER, FocusScrollMode::WHEN_NEEDED), -110.0f);
}

/**
 * @tc.name: FocusStickyFixedPointTarget
 * @tc.desc: A point behind a header moves to its inner edge; a point already on the edge remains exposed.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyFixedPointTarget, TestSize.Level1)
{
    CreateFixedFocusGroup(40.0f, 40.0f, 200.0f);
    ScrollTo(50.0f);
    auto group = GetChildFrameNode(frameNode_, 0);
    auto header = GetChildFrameNode(group, 0);
    auto item = GetChildFrameNode(group, 1);
    auto footer = GetChildFrameNode(group, 2);
    for (const auto& node : { frameNode_, group, header, item, footer }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }
    auto paint = AceType::DynamicCast<MockRenderContext>(item->GetRenderContext());
    ASSERT_NE(paint, nullptr);
    paint->SetPaintRectWithTransform(RectF(0.0f, 70.0f, WIDTH, 0.0f));
    ASSERT_FLOAT_EQ(item->GetTransformRelativeOffset().GetY(), 20.0f);
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }), 20.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START, FocusScrollMode::WHEN_NEEDED), 20.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END, FocusScrollMode::WHEN_NEEDED), 40.0f);
    paint->SetPaintRectWithTransform(RectF(0.0f, 90.0f, WIDTH, 0.0f));
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }), 0.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START, FocusScrollMode::WHEN_NEEDED), 0.0f);
}

/**
 * @tc.name: FocusStickyFixedOverlappingReference
 * @tc.desc: Overlapping normal header/footer leave no exposed point and do not create a false AUTO candidate.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyFixedOverlappingReference, TestSize.Level1)
{
    CreateFixedFocusGroup(60.0f, 60.0f, 200.0f);
    ScrollTo(50.0f);
    auto group = GetChildFrameNode(frameNode_, 0);
    auto header = GetChildFrameNode(group, 0);
    auto item = GetChildFrameNode(group, 1);
    auto footer = GetChildFrameNode(group, 2);
    for (const auto& node : { frameNode_, group, header, item, footer }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }
    auto paint = AceType::DynamicCast<MockRenderContext>(item->GetRenderContext());
    ASSERT_NE(paint, nullptr);
    paint->SetPaintRectWithTransform(RectF(0.0f, 100.0f, WIDTH, 0.0f));
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }), 0.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START, FocusScrollMode::WHEN_NEEDED), 0.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START), 10.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END), -10.0f);
    paint->SetPaintRectWithTransform(RectF(0.0f, 70.0f, WIDTH, 20.0f));
    ASSERT_FLOAT_EQ(item->GetTransformRelativeOffset().GetY(), 20.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::CENTER, FocusScrollMode::WHEN_NEEDED), 20.0f);
}

/**
 * @tc.name: FocusStickyFixedReachableOffsets
 * @tc.desc: AUTO scores clipped offsets instead of an unreachable theoretical START or END position.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyFixedReachableOffsets, TestSize.Level1)
{
    CreateFixedFocusGroup(40.0f, 40.0f, 200.0f);
    auto group = GetChildFrameNode(frameNode_, 0);
    auto header = GetChildFrameNode(group, 0);
    auto item = GetChildFrameNode(group, 1);
    auto footer = GetChildFrameNode(group, 2);
    for (const auto& node : { frameNode_, group, header, item, footer }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }
    auto paint = AceType::DynamicCast<MockRenderContext>(item->GetRenderContext());
    ASSERT_NE(paint, nullptr);
    paint->SetPaintRectWithTransform(RectF(0.0f, -30.0f, WIDTH, 40.0f));
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START), 70.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::END), 50.0f);
    // At the List start both positive offsets are unreachable and map to the current position.
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }), 0.0f);
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START, FocusScrollMode::WHEN_NEEDED), 0.0f);
}

/**
 * @tc.name: FocusStickyFixedInvalidRecord
 * @tc.desc: Replaced nodes and non-finite sticky records fall back without consuming an invalid reference area.
 * @tc.type: FUNC
 */
HWTEST_F(ListGroupFocusTestNg, FocusStickyFixedInvalidRecord, TestSize.Level1)
{
    CreateTwoLaneGroupWithNarrowBand(V2::StickyStyle::HEADER);
    ScrollTo(GROUP_HEADER_LEN - 10.0f);
    auto group = GetChildFrameNode(frameNode_, 0);
    auto header = GetChildFrameNode(group, 0);
    auto item = GetChildFrameNode(group, 2);
    for (const auto& node : { frameNode_, group, header, item }) {
        ASSERT_NE(node, nullptr);
        UpdateMockPaintRect(node);
    }
    auto groupPattern = group->GetPattern<ListItemGroupPattern>();
    const auto saved = groupPattern->stickyHeaderOffset_;
    ASSERT_TRUE(saved);
    ASSERT_EQ(saved->nodeId, header->GetId());
    groupPattern->stickyHeaderOffset_->nodeId = header->GetId() == -1 ? -2 : -1;
    ASSERT_NE(groupPattern->stickyHeaderOffset_->nodeId, header->GetId());
    EXPECT_FALSE(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }));
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START), -5.0f);
    groupPattern->stickyHeaderOffset_ = saved;
    groupPattern->stickyHeaderOffset_->normalOffset = std::numeric_limits<float>::quiet_NaN();
    EXPECT_FALSE(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }));
    EXPECT_EQ(GetStickyFocusOffset(pattern_, item, ScrollAlign::START), -5.0f);
    groupPattern->stickyHeaderOffset_ = saved;
    EXPECT_EQ(pattern_->TryGetFocusAutoScrollOffset(item, { .isVertical = true }), GROUP_HEADER_LEN - 10.0f);
}
} // namespace OHOS::Ace::NG
