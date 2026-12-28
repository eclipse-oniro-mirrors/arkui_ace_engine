/*
 * Copyright (c) 2022-2026 Huawei Device Co., Ltd.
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

// Pulls in the gtest / gmock headers before the access macros below, so the libstdc++ headers they
// include are never compiled with `private` redefined.
#include "test/mock/frameworks/core/common/mock_theme_manager.h"

#define protected public
#define private public
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "water_flow_test_ng.h"
#undef private
#undef protected

#include <string>

#include "interfaces/inner_api/ui_session/param_config.h"
#include "water_flow_pattern_branch_test_base.h"

#include "core/components_ng/pattern/scrollable/header_footer_utils.h"
#include "core/components_ng/pattern/scrollable/scroll_snap_strategy.h"
#include "core/components_ng/pattern/scrollable/scrollable_properties.h"
#include "frameworks/core/components_ng/pattern/waterflow/layout/sliding_window/water_flow_layout_sw.h"
#include "frameworks/core/components_ng/pattern/waterflow/water_flow_sections.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t LAZY_ITEM_COUNT = 40;
// End of a visible window that starts at index 0 and covers the first two items.
constexpr int32_t VISIBLE_WINDOW_END = 2;
// Item counts of the small flows the tests lay out.
constexpr int32_t DUMPED_FLOW_ITEM_COUNT = 2;
constexpr int32_t FITTING_FLOW_ITEM_COUNT = 3;
constexpr int32_t DETACHED_FLOW_ITEM_COUNT = 4;
constexpr int32_t FOCUS_FLOW_ITEM_COUNT = 40;
// The item that ScrollToFocusItem brings into view.
constexpr int32_t FOCUS_TARGET_INDEX = 10;
// The laid-out item whose rect and point lookup the queries test reads.
constexpr int32_t PROBED_ITEM_INDEX = 2;
// Shape of the section the functional-property dump lists.
constexpr int32_t SECTION_ITEM_COUNT = 5;
constexpr int32_t SECTION_CROSS_COUNT = 2;
// A non-zero coordinate correction handed to UpdateFastScroll: only a path that applies it can move
// the target.
constexpr float FAST_SCROLL_CORRECTION = 5.0f;

std::string GetDumpResult()
{
    std::string result;
    for (const auto& desc : DumpLog::GetInstance().description_) {
        result.append(desc);
    }
    return result;
}

ScrollPlaceholderProvider NulloptPlaceholderProvider()
{
    return [](int32_t /* index */) -> std::optional<ScrollPlaceholderOptions> { return std::nullopt; };
}

ScrollSnapStrategy StartSnapStrategy()
{
    ScrollSnapStrategy strategy;
    strategy.align = ScrollSnapAlign::START;
    return strategy;
}

size_t CountOccurrences(const std::string& text, const std::string& needle)
{
    size_t count = 0;
    for (auto pos = text.find(needle); pos != std::string::npos; pos = text.find(needle, pos + needle.size())) {
        ++count;
    }
    return count;
}

} // namespace

// Branch coverage of WaterFlowPattern on the host, first part: entry points on a pattern without a
// host node or without one of its members, the index and state queries, and the dump entry points.
// Each test drives a combination the feature suites do not reach and asserts the neutral result.
class WaterFlowPatternBranchTest : public WaterFlowPatternBranchTestBase {
protected:
    void CreateLazyItems()
    {
        WaterFlowModelNG model = CreateWaterFlow();
        CreateItemsInLazyForEach(LAZY_ITEM_COUNT, [](int32_t /* index */) { return ITEM_MAIN_SIZE; });
        CreateDone();
    }

    // AttachedPatternQueries002 steps 2-3: modifies done and registers key events without an event
    // hub, then queries the sticky header without a layout property.
    void QueriesWithoutHubAndLayoutProperty(const RefPtr<WaterFlowPattern>& pattern)
    {
        /**
         * @tc.steps: step2. drop the event hub.
         * @tc.expected: modify-done and the key event registration return at the missing hub.
         */
        DropEventHub();
        pattern->OnModifyDone();
        pattern->InitOnKeyEvent();
        RestoreDroppedMembers();
        /**
         * @tc.steps: step3. drop the layout property of a node with a sticky header.
         * @tc.expected: the sticky header query reports false.
         */
        pattern->SetSticky(StickyStyle::HEADER);
        pattern->SetEdge(true, MakeColumnNode(50.0f), pattern->BeginEdgeUpdate(true));
        ASSERT_TRUE(pattern->HasStickyHeader());
        DropLayoutProperty();
        EXPECT_FALSE(pattern->HasStickyHeader());
        RestoreDroppedMembers();
    }

    // AttachedPatternQueries002 steps 4-5: queries the rect of a child without a geometry node and
    // updates a fast-scroll state on a pattern laid out top-down.
    void ChildRectAndFastScrollQueries(const RefPtr<WaterFlowPattern>& pattern)
    {
        /**
         * @tc.steps: step4. query the rect of a child that has no geometry node.
         * @tc.expected: an empty rect.
         */
        auto child = MakeColumnNode(ITEM_MAIN_SIZE);
        attachedNode_->AddChild(child);
        auto childGeometry = std::exchange(child->geometryNode_, nullptr);
        pattern->layoutInfo_->startIndex_ = 0;
        pattern->layoutInfo_->endIndex_ = VISIBLE_WINDOW_END;
        EXPECT_EQ(pattern->GetItemRect(0), Rect());
        child->geometryNode_ = std::move(childGeometry);
        /**
         * @tc.steps: step5. update a fast-scroll state with a target on a pattern laid out top-down,
         *            handing over a non-zero coordinate correction.
         * @tc.expected: the update returns at the sliding-window cast, so the correction is not
         *               applied and the target keeps its offset.
         */
        auto state = std::make_shared<WaterFlowFastScrollState>();
        state->targetOffset = 10.0f;
        pattern->fastScrollState_ = state;
        pattern->UpdateFastScroll(FAST_SCROLL_CORRECTION);
        ASSERT_TRUE(state->targetOffset.has_value());
        EXPECT_FLOAT_EQ(*state->targetOffset, 10.0f);
    }

    // DumpAdvanceVisualPropertiesDefaults001 step2: dumps each sticky style through the pattern's
    // setter, then without the functional part.
    void DumpStickyStyleVariants(ParamConfig& config, std::unique_ptr<JsonValue>& json, std::string& text)
    {
        /**
         * @tc.steps: step2. set each sticky style through the pattern's setter and dump after each,
         *            then dump without the functional part.
         * @tc.expected: each style is listed by name, and the functional properties are left out when
         *               not asked for.
         */
        pattern_->SetSticky(StickyStyle::BOTH);
        json = MakeJson();
        pattern_->DumpAdvanceInfo(json, config);
        EXPECT_NE(json->ToString().find("StickyStyle.Header | StickyStyle.Footer"), std::string::npos);
        pattern_->SetSticky(StickyStyle::HEADER);
        json = MakeJson();
        pattern_->DumpAdvanceInfo(json, config);
        text = json->ToString();
        EXPECT_NE(text.find("StickyStyle.Header"), std::string::npos);
        EXPECT_EQ(text.find("StickyStyle.Footer"), std::string::npos);
        pattern_->SetSticky(StickyStyle::FOOTER);
        json = MakeJson();
        pattern_->DumpAdvanceInfo(json, config);
        text = json->ToString();
        EXPECT_NE(text.find("StickyStyle.Footer"), std::string::npos);
        EXPECT_EQ(text.find("StickyStyle.Header"), std::string::npos);
        config.functionalProperties = false;
        json = MakeJson();
        pattern_->DumpAdvanceInfo(json, config);
        text = json->ToString();
        EXPECT_EQ(text.find("CachedCount"), std::string::npos);
    }
};

// ---------------------------------------------------------------------------
// Entry points on a pattern without a host node
// ---------------------------------------------------------------------------

/**
 * @tc.name: BarePatternEntryPoints001
 * @tc.desc: Entry points that read the host first return their neutral value when the pattern is
 *           not attached to any node.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, BarePatternEntryPoints001, TestSize.Level1)
{
    auto bare = MakeBarePattern();
    /**
     * @tc.steps: step1. call host-dependent entry points on an unattached pattern.
     * @tc.expected: no crash; every entry returns its neutral value.
     */
    EXPECT_EQ(bare->GetHost(), nullptr);
    bare->SetScrollPlaceholder(NulloptPlaceholderProvider());
    bare->SweepScrollPlaceholderOutOfRange(0, 1);
    bare->ReconcileScrollPlaceholderItems();
    EXPECT_EQ(bare->GetContentSize(), SizeF());
    EXPECT_FALSE(bare->UpdateCurrentOffset(1.0f, SCROLL_FROM_UPDATE));
    EXPECT_FALSE(bare->IsReverse());
    EXPECT_FALSE(bare->IsVerticalReverse());
    bare->layoutInfo_->startIndex_ = 0;
    bare->layoutInfo_->endIndex_ = VISIBLE_WINDOW_END;
    EXPECT_EQ(bare->GetItemRect(0), Rect());
    EXPECT_FALSE(bare->UpdateStartIndex(0));
    bare->layoutInfo_->isDataValid_ = true;
    EXPECT_FALSE(bare->OnDirtyLayoutWrapperSwap(nullptr, DirtySwapConfig {}));
    bare->MarkDirtyNodeSelf();
    EXPECT_FALSE(bare->NeedRender());
    bare->InitOnKeyEvent();
    bare->PostAsyncLoadTask();
    bare->ScrollToFocusItem(0);
    bare->SetScrollPlaceholder(nullptr);
    /**
     * @tc.steps: step2. call the post-layout event and edge callbacks on the unattached pattern.
     * @tc.expected: each returns at its host check; no footer is stored.
     */
    bare->AddFooter(MakeColumnNode(ITEM_MAIN_SIZE));
    bare->edgeState_.enabled = true;
    bare->AddFooter(MakeColumnNode(ITEM_MAIN_SIZE));
    EXPECT_FALSE(bare->hasFooter());
    bare->PostponedTaskForIgnore(LayoutSafeAreaBundleType::CONTENT_CLIP_SAFE_AREA);
    bare->TriggerPostLayoutEvents();
    bare->FireOnReachStart(nullptr, nullptr);
    bare->FireOnReachEnd(nullptr, nullptr);
}

/**
 * @tc.name: BarePatternEntryPointsWithScrollbarAndEdges001
 * @tc.desc: The scrollbar and edge entry points that bail out on a missing host once the earlier
 *           guards (scrollbar present, edge slots enabled, current generation) are satisfied.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, BarePatternEntryPointsWithScrollbarAndEdges001, TestSize.Level1)
{
    auto bare = MakeBarePattern();
    /**
     * @tc.steps: step1. give the unattached pattern a scrollbar proxy and enabled edge slots.
     * @tc.expected: scrollbar offset update, edge slot sync and edge commit all return early.
     */
    bare->SetScrollBarProxy(AceType::MakeRefPtr<ScrollBarProxy>());
    bare->UpdateScrollBarOffset();
    bare->edgeState_.enabled = true;
    bare->SyncEdgeSlots();
    bare->SetEdge(true, nullptr, bare->BeginEdgeUpdate(true));
    bare->AddFooter(MakeColumnNode(50.0f));
    EXPECT_EQ(bare->edgeState_.header.Upgrade(), nullptr);
    EXPECT_FALSE(bare->hasFooter());
}

/**
 * @tc.name: BarePatternScrollEntryPoints001
 * @tc.desc: Scroll entries that reach their host or data checks on an unattached pattern: page
 *           scrolling is rejected unless scrollable, LAST_ITEM resolves to no data and no host, for a
 *           direct jump and for a smooth scroll alike.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, BarePatternScrollEntryPoints001, TestSize.Level1)
{
    auto bare = MakeBarePattern();
    /**
     * @tc.steps: step1. scroll a page while the content cannot scroll.
     * @tc.expected: ScrollPage returns at the scrollable check.
     */
    bare->ScrollPage(true);
    /**
     * @tc.steps: step2. mark the content scrollable and scroll again; the layout property is missing.
     * @tc.expected: ScrollPage returns at the layout property check.
     */
    bare->layoutInfo_->itemStart_ = false;
    bare->ScrollPage(true);
    /**
     * @tc.steps: step3. resolve LAST_ITEM with and without edge slots enabled.
     * @tc.expected: legacy resolution finds no host, edge resolution finds no data; both fail.
     */
    EXPECT_FALSE(bare->ScrollToTargetIndex(-1));
    bare->edgeState_.enabled = true;
    EXPECT_FALSE(bare->ScrollToTargetIndex(-1));
    /**
     * @tc.steps: step4. smooth-scroll to LAST_ITEM with edge slots enabled.
     * @tc.expected: the edge resolution turns LAST_ITEM into the last data index, of which there is
     *               none without a host; the target stays pending and the call returns at the
     *               missing host.
     */
    bare->ScrollToIndex(LAST_ITEM, true, ScrollAlign::START);
    EXPECT_EQ(bare->targetIndex_, std::optional<int32_t>(-1));
    EXPECT_TRUE(bare->layoutInfo_->duringPositionCalc_);
}

/**
 * @tc.name: BarePatternDumpEntryPoints001
 * @tc.desc: Dump and query entry points tolerate the missing layout property of an unattached pattern.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, BarePatternDumpEntryPoints001, TestSize.Level1)
{
    auto bare = MakeBarePattern();
    auto json = MakeJson();
    ParamConfig config;
    config.dumpMode = TreeDumpMode::PUBLIC_TREE;
    config.functionalProperties = true;
    /**
     * @tc.steps: step1. run every dump / query entry on the unattached pattern.
     * @tc.expected: neutral defaults are returned and nothing is written to the dump log.
     */
    DumpLog::GetInstance().description_.clear();
    bare->CheckScrollable();
    EXPECT_EQ(bare->GetRows(), 0);
    EXPECT_EQ(bare->GetColumns(), 0);
    EXPECT_FALSE(bare->GetScrollSnapStrategy().IsEnabled());
    bare->DumpInfo();
    bare->DumpAdvanceInfo();
    std::shared_ptr<JsonValue> shared = JsonUtil::Create(true);
    bare->DumpSimplifyInfo(shared);
    bare->DumpAdvanceLayoutProperties(*json);
    bare->DumpAdvanceFunctionalProperties(json, config);
    bare->DumpAdvanceInfo(json, config);
    bare->GetEventDumpInfo();
    bare->GetEventDumpInfo(json);
    EXPECT_TRUE(GetDumpResult().empty());
}

/**
 * @tc.name: BarePatternFocusAndAbility001
 * @tc.desc: Focus navigation needs a current focus node and a host; the scroll offset ability is empty
 *           for non-accessibility callers, and the children count is zero without a host.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, BarePatternFocusAndAbility001, TestSize.Level1)
{
    WaterFlowModelNG model = CreateWaterFlow();
    CreateWaterFlowItems(DETACHED_FLOW_ITEM_COUNT);
    CreateDone();
    auto bare = MakeBarePattern();
    /**
     * @tc.steps: step1. ask the unattached pattern for the next focus node.
     * @tc.expected: null without a current focus node, and null with one because there is no host.
     */
    EXPECT_TRUE(bare->GetNextFocusNode(FocusStep::DOWN, nullptr).Upgrade() == nullptr);
    EXPECT_TRUE(bare->GetNextFocusNode(FocusStep::DOWN, frameNode_->GetFocusHub()).Upgrade() == nullptr);
    /**
     * @tc.steps: step2. query the scroll offset ability for non-accessibility callers.
     * @tc.expected: the ability is empty and reports no axis.
     */
    auto ability = bare->GetScrollOffsetAbility(false);
    EXPECT_FALSE(ability.scrollFunc);
    EXPECT_EQ(ability.axis, Axis::NONE);
    /**
     * @tc.steps: step3. ask for the children count of the unattached pattern.
     * @tc.expected: zero.
     */
    EXPECT_EQ(bare->GetChildrenCount(), 0);
}

// ---------------------------------------------------------------------------
// Entry points on an attached pattern without one of its members
// ---------------------------------------------------------------------------

/**
 * @tc.name: AttachedPatternMissingLayoutProperty001
 * @tc.desc: An attached pattern whose node lost its layout property: direction queries return
 *           false, queries return zero and the dump entries return before writing anything.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, AttachedPatternMissingLayoutProperty001, TestSize.Level1)
{
    auto pattern = MakeAttachedPattern();
    ASSERT_NE(pattern->GetHost(), nullptr);
    DropLayoutProperty();
    auto json = MakeJson();
    ParamConfig config;
    config.dumpMode = TreeDumpMode::PUBLIC_TREE;
    config.functionalProperties = true;
    /**
     * @tc.steps: step1. query direction, rows / columns and dump entries.
     * @tc.expected: neutral defaults, nothing is written to the dump log or the layout properties.
     */
    DumpLog::GetInstance().description_.clear();
    EXPECT_FALSE(pattern->IsReverse());
    EXPECT_FALSE(pattern->IsVerticalReverse());
    pattern->CheckScrollable();
    EXPECT_EQ(pattern->GetRows(), 0);
    EXPECT_EQ(pattern->GetColumns(), 0);
    pattern->DumpInfo();
    pattern->DumpAdvanceInfo();
    std::shared_ptr<JsonValue> shared = JsonUtil::Create(true);
    pattern->DumpSimplifyInfo(shared);
    pattern->DumpAdvanceLayoutProperties(*json);
    pattern->DumpAdvanceFunctionalProperties(json, config);
    pattern->DumpAdvanceInfo(json, config);
    pattern->UpdateEdgePositions();
    pattern->OnModifyDone();
    EXPECT_TRUE(GetDumpResult().empty());
    EXPECT_FALSE(json->Contains("ColumnsTemplate"));
    EXPECT_FALSE(json->Contains("ItemMinSize"));
    // The functional dump does not depend on the layout property for its event part.
    EXPECT_TRUE(json->Contains("hasOnScrollIndex"));
    /**
     * @tc.steps: step2. page scroll and the safe-area ignore task on the property-less node.
     * @tc.expected: ScrollPage returns at the layout property check; the ignore task stores the pad
     *               and stops before marking a measure.
     */
    pattern->layoutInfo_->itemStart_ = false;
    pattern->ScrollPage(true);
    ASSERT_FALSE(attachedNode_->IsLayoutDirtyMarked());
    pattern->PostponedTaskForIgnore(LayoutSafeAreaBundleType::CONTENT_CLIP_SAFE_AREA);
    EXPECT_FALSE(attachedNode_->IsLayoutDirtyMarked());
}

/**
 * @tc.name: AttachedPatternMissingPaintProperty001
 * @tc.desc: Once the node owns a layout property but lost its paint property and its geometry node,
 *           modify-done stops at the paint property and page scrolling at the geometry node.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, AttachedPatternMissingPaintProperty001, TestSize.Level1)
{
    auto pattern = MakeAttachedPattern();
    ASSERT_NE(attachedNode_->GetLayoutProperty(), nullptr);
    DropPaintProperty();
    DropGeometryNode();
    auto json = MakeJson();
    ParamConfig config;
    config.dumpMode = TreeDumpMode::PUBLIC_TREE;
    config.functionalProperties = true;
    /**
     * @tc.steps: step1. run modify-done and page scroll, then hand a null layout algorithm to the
     *            content clip transfer.
     * @tc.expected: each returns at its missing paint property / geometry node / algorithm check.
     */
    pattern->layoutInfo_->itemStart_ = false;
    pattern->ScrollPage(true);
    EXPECT_EQ(pattern->layoutInfo_->Offset(), 0.0);
    pattern->OnModifyDone();
    pattern->SetLayoutAlgorithmContentClip(nullptr);
    EXPECT_NE(pattern->CreateLayoutAlgorithm(), nullptr);
    /**
     * @tc.steps: step2. run the functional dump with the layout property present.
     * @tc.expected: the cached count and the reverse flag are written, and the event part follows.
     */
    DumpLog::GetInstance().description_.clear();
    pattern->DumpAdvanceFunctionalProperties(json, config);
    EXPECT_TRUE(json->Contains("CachedCount"));
    EXPECT_TRUE(json->Contains("isReverse"));
    pattern->GetEventDumpInfo();
    pattern->GetEventDumpInfo(json);
    EXPECT_TRUE(json->Contains("hasOnScrollIndex"));
}

/**
 * @tc.name: AttachedPatternMissingEventHub001
 * @tc.desc: Post-layout events, the functional dump and the event dumps stop at the missing event
 *           hub of an attached node.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, AttachedPatternMissingEventHub001, TestSize.Level1)
{
    auto pattern = MakeAttachedPattern();
    DropEventHub();
    auto json = MakeJson();
    /**
     * @tc.steps: step1. fire the post-layout events and the event dumps.
     * @tc.expected: no event is fired and no event field is written.
     */
    DumpLog::GetInstance().description_.clear();
    pattern->TriggerPostLayoutEvents();
    pattern->GetEventDumpInfo();
    pattern->GetEventDumpInfo(json);
    EXPECT_TRUE(GetDumpResult().empty());
    EXPECT_FALSE(json->Contains("hasOnScrollIndex"));
    /**
     * @tc.steps: step2. run the functional dump up to its event part.
     * @tc.expected: the layout part is written and the dump returns at the missing hub.
     */
    pattern->DumpAdvanceFunctionalProperties(json, ParamConfig());
    EXPECT_TRUE(json->Contains("footerType"));
    EXPECT_FALSE(json->Contains("hasOnScrollIndex"));
}

/**
 * @tc.name: AttachedPatternGetItemRectWithoutItem001
 * @tc.desc: GetItemRect reports an empty rect when the host has no child at the index and when the
 *           child has not been measured yet.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, AttachedPatternGetItemRectWithoutItem001, TestSize.Level1)
{
    auto pattern = MakeAttachedPattern();
    pattern->layoutInfo_->startIndex_ = 0;
    pattern->layoutInfo_->endIndex_ = VISIBLE_WINDOW_END;
    /**
     * @tc.steps: step1. query an index without a child.
     * @tc.expected: empty rect.
     */
    EXPECT_EQ(pattern->GetItemRect(0), Rect());
    /**
     * @tc.steps: step2. add a child that has not been measured and query again.
     * @tc.expected: an empty rect, because the child's frame rect is still empty.
     */
    attachedNode_->AddChild(MakeColumnNode(ITEM_MAIN_SIZE));
    EXPECT_EQ(pattern->GetItemRect(0), Rect());
}

/**
 * @tc.name: ScrollToFocusItemWithoutPipeline001
 * @tc.desc: ScrollToFocusItem keeps the scroll request for the next layout and does not flush the host
 *           while the pipeline is gone, and no async load task is queued in that state.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, ScrollToFocusItemWithoutPipeline001, TestSize.Level1)
{
    auto model = CreateWaterFlow();
    CreateWaterFlowItems(FOCUS_FLOW_ITEM_COUNT);
    CreateDone();
    ASSERT_EQ(pattern_->layoutInfo_->jumpIndex_, WaterFlowLayoutInfoBase::EMPTY_JUMP_INDEX);
    /**
     * @tc.steps: step1. scroll the item at index 10 into view by focus and post the async load task
     *            while the pipeline is gone.
     * @tc.expected: the request is recorded for the next layout, the host is not flushed and no
     *               task is queued.
     */
    {
        NoPipelineGuard noPipeline(frameNode_);
        ASSERT_EQ(frameNode_->GetContext(), nullptr);
        pattern_->ScrollToFocusItem(FOCUS_TARGET_INDEX);
        EXPECT_EQ(pattern_->layoutInfo_->jumpIndex_, FOCUS_TARGET_INDEX);
        EXPECT_EQ(pattern_->layoutInfo_->startIndex_, 0);
        pattern_->PostAsyncLoadTask();
    }
    ASSERT_NE(MockPipelineContext::GetCurrent(), nullptr);
    EXPECT_TRUE(MockPipelineContext::GetCurrent()->asyncLoadTasks_.empty());
}

/**
 * @tc.name: AttachedPatternQueries002
 * @tc.desc: Entry points that need the geometry node, the paint property, the event hub or the
 *           layout property return their neutral result on an attached pattern that lost one of them.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, AttachedPatternQueries002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. drop the geometry node, then the paint property.
     * @tc.expected: the content size is empty and no re-render is needed.
     */
    auto pattern = MakeAttachedPattern();
    DropGeometryNode();
    EXPECT_EQ(pattern->GetContentSize(), SizeF());
    EXPECT_FALSE(pattern->NeedRender());
    RestoreDroppedMembers();
    DropPaintProperty();
    EXPECT_FALSE(pattern->NeedRender());
    RestoreDroppedMembers();
    QueriesWithoutHubAndLayoutProperty(pattern);
    ChildRectAndFastScrollQueries(pattern);
}

// ---------------------------------------------------------------------------
// Queries
// ---------------------------------------------------------------------------

/**
 * @tc.name: UnscrollableFlowQueries001
 * @tc.desc: A flow whose content fits into the viewport is not scrollable: page scrolling returns at
 *           the scrollable check, while the axis-dependent queries and the item lookup for a point
 *           still answer.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, UnscrollableFlowQueries001, TestSize.Level1)
{
    auto model = CreateWaterFlow();
    CreateWaterFlowItems(FITTING_FLOW_ITEM_COUNT);
    CreateDone();
    ASSERT_TRUE(pattern_->layoutInfo_->itemStart_);
    ASSERT_TRUE(pattern_->layoutInfo_->offsetEnd_);
    ASSERT_FALSE(pattern_->IsScrollable());
    /**
     * @tc.steps: step1. page-scroll the unscrollable flow.
     * @tc.expected: the call returns at the scrollable check, the offset is unchanged.
     */
    pattern_->ScrollPage(false, false);
    pattern_->ScrollPage(true, true);
    EXPECT_EQ(pattern_->GetTotalOffset(), 0.0f);
    /**
     * @tc.steps: step2. ask for the expanded size of the children of a vertical flow, then run
     *            modify-done without a scroll bar property.
     * @tc.expected: the size is reported for the vertical axis and modify-done leaves the scroll
     *               bar alone.
     */
    auto expandedSize = pattern_->GetChildrenExpandedSize();
    EXPECT_FLOAT_EQ(expandedSize.Width(), WATER_FLOW_WIDTH);
    EXPECT_GT(expandedSize.Height(), 0.0f);
    auto paintProperty = pattern_->GetPaintProperty<ScrollablePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto scrollBar = pattern_->GetScrollBar();
    paintProperty->ResetScrollBarProperty();
    ASSERT_EQ(paintProperty->GetScrollBarProperty(), nullptr);
    pattern_->OnModifyDone();
    EXPECT_EQ(pattern_->GetScrollBar(), scrollBar);
    /**
     * @tc.steps: step3. ask for the item that contains a point inside a laid-out item and for a
     *            point outside every item.
     * @tc.expected: the item's index is returned, then -1.
     */
    auto rect = GetChildRect(frameNode_, PROBED_ITEM_INDEX);
    EXPECT_EQ(pattern_->GetItemIndex(rect.Left() + 1.0f, rect.Top() + 1.0f), PROBED_ITEM_INDEX);
    EXPECT_EQ(pattern_->GetItemIndex(-100.0f, -100.0f), -1);
}

/**
 * @tc.name: HorizontalQueries001
 * @tc.desc: A horizontal WaterFlow swaps rows / columns, expands along the main axis and updates no
 *           vertical edge positions.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, HorizontalQueries001, TestSize.Level1)
{
    auto model = CreateWaterFlow();
    model.SetRowsTemplate("1fr 1fr");
    model.SetLayoutDirection(FlexDirection::ROW);
    CreateWaterFlowItems();
    CreateDone();
    /**
     * @tc.steps: step1. query rows, columns and the expanded size of the horizontal flow.
     * @tc.expected: rows follow the cross count, columns the main count, and the expanded size is
     *               laid out along x.
     */
    EXPECT_EQ(pattern_->GetRows(), pattern_->layoutInfo_->GetCrossCount());
    EXPECT_EQ(pattern_->GetColumns(), pattern_->layoutInfo_->GetMainCount());
    auto expanded = pattern_->GetChildrenExpandedSize();
    EXPECT_FLOAT_EQ(expanded.Width(), pattern_->layoutInfo_->EstimateTotalHeight());
    EXPECT_EQ(expanded.Height(), WATER_FLOW_HEIGHT);
    /**
     * @tc.steps: step2. pin the sticky header to the bottom, update the edge positions and ask
     *            whether it is pinned.
     * @tc.expected: the update returns before the axis is vertical, so the pin flag is untouched;
     *               the query reports false because it does not read the flag.
     */
    pattern_->SetStickyPinBottom(true);
    pattern_->UpdateEdgePositions();
    EXPECT_TRUE(pattern_->edgeState_.stickyPinBottom);
    EXPECT_FALSE(pattern_->IsStickyPinBottom());
    /**
     * @tc.steps: step3. dump the advanced info of the non-reversed flow.
     * @tc.expected: isReverse:false is reported.
     */
    DumpLog::GetInstance().description_.clear();
    pattern_->DumpAdvanceInfo();
    EXPECT_NE(GetDumpResult().find("isReverse:false"), std::string::npos);
}

/**
 * @tc.name: ClearedLayoutInfoQueries001
 * @tc.desc: Entry points that read the layout info return their neutral value on an attached pattern
 *           whose layout info was cleared.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, ClearedLayoutInfoQueries001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. clear the layout info of an attached pattern that snaps and is initialized.
     * @tc.expected: the index query, the snap type and the snap range report neutral values.
     */
    auto pattern = MakeAttachedPattern();
    attachedNode_->GetLayoutProperty<WaterFlowLayoutProperty>()->UpdateScrollSnapStrategy(StartSnapStrategy());
    pattern->isInitialized_ = true;
    auto layoutInfo = std::exchange(pattern->layoutInfo_, nullptr);
    ASSERT_NE(layoutInfo, nullptr);
    EXPECT_EQ(pattern->GetFirstIndex(), -1);
    EXPECT_EQ(pattern->GetSnapType(), SnapType::NONE_SNAP);
    EXPECT_FLOAT_EQ(pattern->GetItemSnapMinOffset(), 0.0f);
    EXPECT_FLOAT_EQ(pattern->GetItemSnapMaxOffset(), 0.0f);
    /**
     * @tc.steps: step2. dump into json and into the dump log.
     * @tc.expected: the layout part is left out, the rest is written.
     */
    auto json = MakeJson();
    pattern->DumpAdvanceVisualProperties(json, ParamConfig());
    pattern->DumpAdvanceFunctionalProperties(json, ParamConfig());
    EXPECT_TRUE(json->Contains("footerType"));
    DumpLog::GetInstance().description_.clear();
    pattern->DumpHeaderFooterStickyInfo();
    EXPECT_FALSE(DumpLog::GetInstance().description_.empty());
    EXPECT_FALSE(json->Contains("footerIndex"));
    /**
     * @tc.steps: step3. commit a placeholder for the node's only child.
     * @tc.expected: the unknown visible window keeps the entry until the built child is seen, then
     *               the entry is dropped.
     */
    attachedNode_->AddChild(MakeColumnNode(50.0f));
    pattern->scrollPlaceholderItems_[0] = WaterFlowPattern::ScrollPlaceholderItemInfo();
    EXPECT_FALSE(pattern->CommitScrollPlaceholderRealBuild(0));
    EXPECT_TRUE(pattern->scrollPlaceholderItems_.empty());
    /**
     * @tc.steps: step4. ask for a placeholder shell while the layout info is gone and the index
     *            already has a child, then switch the layout mode.
     * @tc.expected: no shell is created, because the built index is refused; the switch installs a
     *               fresh layout info.
     */
    pattern->SetScrollPlaceholder(
        [](int32_t /* index */) -> std::optional<ScrollPlaceholderOptions> { return ScrollPlaceholderOptions(); });
    EXPECT_EQ(pattern->CreateScrollPlaceholderShell(0), nullptr);
    pattern->SetLayoutMode(WaterFlowLayoutMode::TOP_DOWN);
    ASSERT_NE(pattern->layoutInfo_, nullptr);
    EXPECT_EQ(pattern->layoutInfo_->Mode(), WaterFlowLayoutMode::TOP_DOWN);
    pattern->layoutInfo_ = std::move(layoutInfo);
}

/**
 * @tc.name: OnRestoreInfoInvalidJson001
 * @tc.desc: Restore information that is not a JSON object is ignored.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, OnRestoreInfoInvalidJson001, TestSize.Level1)
{
    auto model = CreateWaterFlow();
    CreateWaterFlowItems();
    CreateDone();
    /**
     * @tc.steps: step1. restore from a malformed string and from a JSON array.
     * @tc.expected: neither changes the stored offset or the scroll align.
     */
    pattern_->OnRestoreInfo("not json");
    pattern_->OnRestoreInfo("[1, 2, 3]");
    EXPECT_EQ(pattern_->layoutInfo_->restoreOffset_, 0.0);
    EXPECT_EQ(pattern_->layoutInfo_->align_, ScrollAlign::START);
}

// ---------------------------------------------------------------------------
// Dump entry points
// ---------------------------------------------------------------------------

/**
 * @tc.name: ReverseLayoutDump001
 * @tc.desc: The advanced dump reports a reversed layout and the configured item sizes.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, ReverseLayoutDump001, TestSize.Level1)
{
    auto model = CreateWaterFlow();
    model.SetLayoutDirection(FlexDirection::COLUMN_REVERSE);
    model.SetRowsTemplate("1fr 1fr");
    model.SetColumnsTemplate("1fr");
    model.SetItemMinWidth(Dimension(10.0f, DimensionUnit::VP));
    model.SetItemMinHeight(Dimension(20.0f, DimensionUnit::VP));
    model.SetItemMaxWidth(Dimension(500.0f, DimensionUnit::VP));
    model.SetItemMaxHeight(Dimension(600.0f, DimensionUnit::VP));
    CreateWaterFlowItems();
    CreateDone();
    auto json = MakeJson();
    /**
     * @tc.steps: step1. dump the advanced info and the layout properties of the reversed flow.
     * @tc.expected: isReverse:true and both item sizes are reported.
     */
    DumpLog::GetInstance().description_.clear();
    pattern_->DumpAdvanceInfo();
    std::string result = GetDumpResult();
    EXPECT_NE(result.find("isReverse:true"), std::string::npos);
    EXPECT_NE(result.find("ItemMinSize:"), std::string::npos);
    EXPECT_NE(result.find("ItemMaxSize:"), std::string::npos);
    pattern_->DumpAdvanceLayoutProperties(*json);
    EXPECT_TRUE(json->Contains("ItemMinSize"));
    EXPECT_TRUE(json->Contains("ItemMaxSize"));
    EXPECT_TRUE(json->Contains("RowsTemplate"));
}

/**
 * @tc.name: DumpAdvanceInfoNotPublicTree001
 * @tc.desc: A non-public tree dump delegates to the scrollable dump without WaterFlow details.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, DumpAdvanceInfoNotPublicTree001, TestSize.Level1)
{
    auto model = CreateWaterFlow();
    model.SetColumnsTemplate("1fr 1fr");
    CreateWaterFlowItems();
    CreateDone();
    auto json = MakeJson();
    ParamConfig config;
    /**
     * @tc.steps: step1. dump with the default (non-public) tree mode.
     * @tc.expected: no WaterFlow layout property is written.
     */
    pattern_->DumpAdvanceInfo(json, config);
    EXPECT_FALSE(json->Contains("ColumnsTemplate"));
}

/**
 * @tc.name: DumpAdvanceFunctionalPropertiesWithSections001
 * @tc.desc: The public-tree dump with functional and visual properties writes the section table
 *           with cross count, gaps and margin, the sticky style and the edge summary.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, DumpAdvanceFunctionalPropertiesWithSections001, TestSize.Level1)
{
    auto model = CreateWaterFlow();
    CreateWaterFlowItems();
    CreateDone();
    pattern_->SetSticky(StickyStyle::HEADER);
    pattern_->SetEdge(true, MakeColumnNode(50.0f), pattern_->BeginEdgeUpdate(true));
    pattern_->AddFooter(MakeColumnNode(40.0f));
    auto sections = AceType::MakeRefPtr<WaterFlowSections>();
    MarginProperty margin;
    margin.left = CalcLength(4.0f);
    std::vector<WaterFlowSections::Section> sectionVec = { { .itemsCount = SECTION_ITEM_COUNT,
        .crossCount = SECTION_CROSS_COUNT,
        .columnsGap = Dimension(6.0f),
        .rowsGap = Dimension(8.0f),
        .margin = margin } };
    sections->ChangeData(0, 0, sectionVec);
    pattern_->sections_ = sections;
    auto json = MakeJson();
    ParamConfig config;
    config.dumpMode = TreeDumpMode::PUBLIC_TREE;
    config.functionalProperties = true;
    config.visualProperties = true;
    /**
     * @tc.steps: step1. dump the public tree with functional and visual properties.
     * @tc.expected: sections with gaps and margin, the header sticky style and the edge footer
     *               type are written.
     */
    pattern_->DumpAdvanceInfo(json, config);
    std::string text = json->ToString();
    EXPECT_NE(text.find("columnsGap"), std::string::npos);
    EXPECT_NE(text.find("rowsGap"), std::string::npos);
    EXPECT_NE(text.find("crossCount"), std::string::npos);
    EXPECT_NE(text.find("margin"), std::string::npos);
    EXPECT_NE(text.find("StickyStyle.Header"), std::string::npos);
    EXPECT_NE(text.find("\"edge\""), std::string::npos);
    EXPECT_NE(text.find("headerHeight"), std::string::npos);
}

/**
 * @tc.name: DumpSimplifyInfoNotScrollable001
 * @tc.desc: The simplified dump reports a non-scrollable flow as "false" and a scrolled flow as
 *           bidirectional.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, DumpSimplifyInfoNotScrollable001, TestSize.Level1)
{
    auto model = CreateWaterFlow();
    CreateWaterFlowItems(DUMPED_FLOW_ITEM_COUNT);
    CreateDone();
    std::shared_ptr<JsonValue> json = JsonUtil::Create(true);
    /**
     * @tc.steps: step1. dump a flow whose content fits the viewport.
     * @tc.expected: isScrollable is "false".
     */
    pattern_->DumpSimplifyInfo(json);
    EXPECT_NE(json->ToString().find("\"false\""), std::string::npos);
    /**
     * @tc.steps: step2. dump a flow that is scrolled away from the start.
     * @tc.expected: isScrollable is "scrollBidirectional".
     */
    pattern_->layoutInfo_->itemStart_ = false;
    pattern_->layoutInfo_->offsetEnd_ = false;
    json = JsonUtil::Create(true);
    pattern_->DumpSimplifyInfo(json);
    EXPECT_NE(json->ToString().find("scrollBidirectional"), std::string::npos);
}

/**
 * @tc.name: DumpSimplifyInfoScrollDirections001
 * @tc.desc: The simplified dump reports the scroll direction from the current position: backward at
 *           the top, forward at the end and bidirectional in between.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, DumpSimplifyInfoScrollDirections001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. dump a lazy flow at the top.
     * @tc.expected: only scrolling backward is possible.
     */
    CreateLazyItems();
    auto dump = [this]() {
        std::shared_ptr<JsonValue> json = JsonUtil::Create(true);
        pattern_->DumpSimplifyInfo(json);
        return json->ToString();
    };
    EXPECT_NE(dump().find("scrollBackward"), std::string::npos);
    /**
     * @tc.steps: step2. jump to the end and dump again.
     * @tc.expected: only scrolling forward is possible.
     */
    pattern_->ScrollToIndex(LAZY_ITEM_COUNT - 1, false, ScrollAlign::END);
    FlushUITasks();
    EXPECT_NE(dump().find("scrollForward"), std::string::npos);
    /**
     * @tc.steps: step3. scroll back into the content and dump again.
     * @tc.expected: both directions are possible.
     */
    UpdateCurrentOffset(100.0f);
    FlushUITasks();
    EXPECT_NE(dump().find("scrollBidirectional"), std::string::npos);
}

/**
 * @tc.name: DumpAdvanceLayoutPropertiesPartialSizes001
 * @tc.desc: The layout property dump lists only the item size dimensions that are configured.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, DumpAdvanceLayoutPropertiesPartialSizes001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. configure a minimum width and a maximum height only and dump.
     * @tc.expected: the width is listed once and the height is listed once.
     */
    WaterFlowModelNG model = CreateWaterFlow();
    model.SetItemMinWidth(Dimension(10.0f, DimensionUnit::VP));
    model.SetItemMaxHeight(Dimension(600.0f, DimensionUnit::VP));
    CreateWaterFlowItems(DUMPED_FLOW_ITEM_COUNT);
    CreateDone();
    auto json = MakeJson();
    pattern_->DumpAdvanceLayoutProperties(*json);
    std::string text = json->ToString();
    EXPECT_NE(text.find("ItemMinSize"), std::string::npos);
    EXPECT_NE(text.find("ItemMaxSize"), std::string::npos);
    EXPECT_EQ(CountOccurrences(text, "\"width\""), 1u);
    EXPECT_EQ(CountOccurrences(text, "\"height\""), 1u);
    /**
     * @tc.steps: step2. replace both sizes by their other dimension only and dump again.
     * @tc.expected: again one width and one height are listed.
     */
    auto property = frameNode_->GetLayoutProperty<WaterFlowLayoutProperty>();
    ASSERT_NE(property, nullptr);
    ASSERT_NE(property->itemLayoutConstraint_, nullptr);
    property->itemLayoutConstraint_->minSize = CalcSize(std::nullopt, CalcLength(20.0f));
    property->itemLayoutConstraint_->maxSize = CalcSize(CalcLength(500.0f), std::nullopt);
    json = MakeJson();
    pattern_->DumpAdvanceLayoutProperties(*json);
    text = json->ToString();
    EXPECT_NE(text.find("ItemMinSize"), std::string::npos);
    EXPECT_NE(text.find("ItemMaxSize"), std::string::npos);
    EXPECT_EQ(CountOccurrences(text, "\"width\""), 1u);
    EXPECT_EQ(CountOccurrences(text, "\"height\""), 1u);
}

/**
 * @tc.name: DumpAdvanceVisualPropertiesDefaults001
 * @tc.desc: The public-tree dump writes the defaults for a flow without sticky style and footer and
 *           lists a section that only carries an item count.
 * @tc.type: FUNC
 */
HWTEST_F(WaterFlowPatternBranchTest, DumpAdvanceVisualPropertiesDefaults001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. dump a plain flow with a single section that has an item count only.
     * @tc.expected: no sticky style, no footer, no optional section fields.
     */
    WaterFlowModelNG model = CreateWaterFlow();
    CreateWaterFlowItems(DUMPED_FLOW_ITEM_COUNT);
    CreateDone();
    auto sections = AceType::MakeRefPtr<WaterFlowSections>();
    std::vector<WaterFlowSections::Section> sectionVec = { { .itemsCount = 5 } };
    sections->ChangeData(0, 0, sectionVec);
    pattern_->sections_ = sections;
    auto json = MakeJson();
    ParamConfig config;
    config.dumpMode = TreeDumpMode::PUBLIC_TREE;
    config.visualProperties = true;
    config.functionalProperties = true;
    pattern_->DumpAdvanceInfo(json, config);
    std::string text = json->ToString();
    EXPECT_NE(text.find("StickyStyle.None"), std::string::npos);
    EXPECT_NE(text.find("\"footerType\":\"none\""), std::string::npos);
    EXPECT_NE(text.find("\"itemsCount\":5"), std::string::npos);
    EXPECT_EQ(text.find("crossCount"), std::string::npos);
    EXPECT_EQ(text.find("columnsGap"), std::string::npos);
    EXPECT_EQ(text.find("rowsGap"), std::string::npos);
    EXPECT_EQ(text.find("margin"), std::string::npos);
    DumpStickyStyleVariants(config, json, text);
}

} // namespace OHOS::Ace::NG
