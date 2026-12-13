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

#include <optional>
#include <vector>

#include "gtest/gtest.h"

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/rect_t.h"
#include "base/geometry/ng/size_t.h"
#include "base/geometry/offset.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/manager/select_content_overlay/selection_container.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_child.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_manager.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/scroll/scroll_edge_effect.h"
#include "core/components_ng/pattern/scrollable/scrollable_pattern.h"
#include "core/components_ng/pattern/text/base_text_select_overlay.h"
#include "core/components_ng/pattern/text/span/span_string.h"
#include "core/event/touch_event.h"
#include "ui/base/event_source.h"
#include "ui/common/window_animation_config.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("selectOverlayRoutingRoot");
const std::string SCROLL_TAG("selectOverlayScrollHost");
const std::string CONTAINER_TAG("selectOverlayRoutingContainer");
const std::string INTER_TAG("selectOverlayIntermediate");
const std::string CHILD_TAG("selectOverlayRoutingChild");
constexpr int32_t TEST_ROOT_NODE_ID = 6301;
constexpr int32_t TEST_SCROLL_ABOVE_NODE_ID = 6302;
constexpr int32_t TEST_CONTAINER_NODE_ID = 6303;
constexpr int32_t TEST_INTER_NODE_ID = 6304;
constexpr int32_t TEST_SCROLL_BELOW_NODE_ID = 6305;
constexpr int32_t TEST_CHILD_NODE_ID_A = 6306;
constexpr int32_t TEST_CHILD_NODE_ID_B = 6307;
constexpr int32_t TEST_CHILD_NODE_ID_INTER = 6308;
constexpr int32_t TEST_CHILD_NODE_ID_SCROLL = 6309;
constexpr int32_t TEST_CHILD_NODE_ID_TOP = 6310;
constexpr int32_t TEST_CHILD_NODE_ID_RIGHT = 6311;
constexpr int32_t TEST_CHILD_NODE_ID_POS_B = 6312;
constexpr int32_t TEST_CHILD_NODE_ID_POS_C = 6313;
constexpr int32_t TEST_CHILD_NODE_ID_NO_GEOMETRY = 6314;
constexpr int32_t TEST_CONTAINER_ID = 6320;
constexpr int32_t TEST_ALT_CONTAINER_ID = 6321;
constexpr int32_t TEST_UNKNOWN_CONTAINER_ID = 6322;
constexpr int32_t TEST_EXPECT_ONE_CALL = 1;
constexpr int32_t TEST_EXPECT_TWO_CALLS = 2;
constexpr int32_t TEST_EXPECT_THREE_CALLS = 3;
constexpr int32_t TEST_EXPECT_FOUR_CALLS = 4;
constexpr int32_t TEST_EXPECT_ZERO_CALL = 0;
constexpr int32_t TEST_SELECT_NONE = -1;
constexpr int32_t TEST_FIXED_START_INDEX = 1;
constexpr int32_t TEST_FIXED_END_INDEX = 5;
constexpr int32_t TEST_BY_POINT_INDEX = 2;
constexpr uint32_t TEST_NO_FLAGS = 0;
constexpr uint32_t TEST_PROPERTY_FLAGS = static_cast<uint32_t>(SelectionContainerPropertyChange::COPY_OPTION) |
    static_cast<uint32_t>(SelectionContainerPropertyChange::SELECTED_BACKGROUND_COLOR);
constexpr float TEST_CHILD_WIDTH = 100.0f;
constexpr float TEST_CHILD_HEIGHT = 50.0f;
constexpr float TEST_POINT_X = 10.0f;
constexpr float TEST_POINT_Y = 10.0f;
constexpr float TEST_POINT_MOVE_X = 20.0f;
constexpr float TEST_POINT_HIGH_Y = 40.0f;
constexpr float TEST_POINT_BELOW_Y = 70.0f;
constexpr float TEST_POINT_ABOVE_Y = -20.0f;
constexpr float TEST_POINT_MID_Y = 30.0f;
constexpr float TEST_POINT_FAR_X = 150.0f;
constexpr float TEST_POSITION_TOP_Y = -30.0f;
constexpr float TEST_POSITION_RIGHT_X = 60.0f;
constexpr float TEST_POSITION_POS_B_X = 50.0f;
constexpr float TEST_POSITION_POS_B_Y = 100.0f;
constexpr float TEST_POSITION_POS_C_X = 200.0f;
constexpr float TEST_GEOMETRY_ZERO = 0.0f;
const std::u16string TEST_SELECTION_TEXT(u"selectionText");

// Concrete scrollable pattern so FindNearestScrollable can resolve an ancestor.
class StubScrollablePattern : public ScrollablePattern {
    DECLARE_ACE_TYPE(StubScrollablePattern, ScrollablePattern);

public:
    StubScrollablePattern() : ScrollablePattern(EdgeEffect::NONE, false) {}
    ~StubScrollablePattern() override = default;

    bool UpdateCurrentOffset(float delta, int32_t source) override
    {
        return true;
    }

    bool IsAtTop() const override
    {
        return true;
    }

    bool IsAtBottom(bool considerRepeat) const override
    {
        return true;
    }

    void UpdateScrollBarOffset() override {}

    bool IsScrollable() const override
    {
        return isScrollable_;
    }

    bool isScrollable_ = true;
};

// Child double holding only a weak host reference, so dropping the node RefPtr
// yields a registered child whose host is gone.
class RoutingSelectionChild : public SelectionContainerChild {
    DECLARE_ACE_TYPE(RoutingSelectionChild, SelectionContainerChild);

public:
    RoutingSelectionChild() = default;
    ~RoutingSelectionChild() override = default;

    void SetHostNode(const RefPtr<FrameNode>& node)
    {
        hostNode_ = node;
    }

    RefPtr<FrameNode> GetHostNode() const override
    {
        return hostNode_.Upgrade();
    }

    void SetSelectionText(const std::u16string& text)
    {
        baseText_ = text;
        selectionText_ = text;
    }

    std::u16string GetSelectionText() override
    {
        return selectionText_;
    }

    std::u16string GetSelectAllText() override
    {
        return baseText_;
    }

    std::optional<RectF> GetFirstHandleRect() override
    {
        return std::nullopt;
    }

    std::optional<RectF> GetSecondHandleRect() override
    {
        return std::nullopt;
    }

    HandleVisibleContentResult GetHandleVisibleContentRect(const RectF&, RectF&, HandleLevelMode) override
    {
        return HandleVisibleContentResult::NEED_CHECK;
    }

    std::optional<RectF> GetAncestorNodeViewPortForChild() override
    {
        return std::nullopt;
    }

    SelectionIndexRange GetSelectionIndexes() const override
    {
        return indexes_;
    }

    int32_t GetSelectionIndexByPoint(const OffsetF& point) override
    {
        return byPointIndex_;
    }

    SelectionIndexRange GetSelectionIndexesByPoints(const OffsetF& firstPoint, const OffsetF& secondPoint) override
    {
        return byPointsIndexes_;
    }

    void SelectTextByIndex(int32_t startIndex, int32_t endIndex) override
    {
        selectTextCount_++;
        lastSelectStart_ = startIndex;
        lastSelectEnd_ = endIndex;
        indexes_ = { startIndex, endIndex };
        if (startIndex < 0 || endIndex < 0) {
            selectionText_.clear();
        } else {
            selectionText_ = baseText_;
        }
    }

    RefPtr<SpanString> GetSelectedSpanString() override
    {
        return nullptr;
    }

    bool CanSelect() const override
    {
        return canSelect_;
    }

    bool HasSelectableText() const override
    {
        return hasSelectableText_;
    }

    bool IsSelectAll() const override
    {
        return isSelectAll_;
    }

    void UpdateSelectionHandleInfo() override
    {
        handleInfoCount_++;
    }

    bool BetweenSelectedPosition(const Offset& globalOffset) override
    {
        return betweenSelected_;
    }

    void ReportSelectionText() override
    {
        reportTextCount_++;
    }

    void StartVibratorByIndexChange(int32_t currentIndex, int32_t preIndex) override
    {
        vibratorCount_++;
    }

    void OnContainerPropertyUpdate(uint32_t flags) override
    {
        propertyFlags_ = flags;
    }

    TextSpanType GetSelectionSpanType() const override
    {
        return spanType_;
    }

    bool canSelect_ = true;
    bool hasSelectableText_ = true;
    bool isSelectAll_ = false;
    bool betweenSelected_ = false;
    TextSpanType spanType_ = TextSpanType::TEXT;
    int32_t selectTextCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleInfoCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t reportTextCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t vibratorCount_ = TEST_EXPECT_ZERO_CALL;
    uint32_t propertyFlags_ = TEST_NO_FLAGS;
    int32_t lastSelectStart_ = TEST_SELECT_NONE;
    int32_t lastSelectEnd_ = TEST_SELECT_NONE;
    int32_t byPointIndex_ = TEST_BY_POINT_INDEX;
    SelectionIndexRange byPointsIndexes_ { TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX };

private:
    WeakPtr<FrameNode> hostNode_;
    std::u16string baseText_;
    std::u16string selectionText_;
    SelectionIndexRange indexes_ { TEST_SELECT_NONE, TEST_SELECT_NONE };
};

// Container double that keeps every SelectionContainer routing method real while pure virtual
// hooks only record invocations.
class RoutingSelectionContainer : public SelectionContainer {
    DECLARE_ACE_TYPE(RoutingSelectionContainer, SelectionContainer);

public:
    RoutingSelectionContainer() = default;
    ~RoutingSelectionContainer() override = default;

    void SetHostNode(const RefPtr<FrameNode>& node)
    {
        hostNode_ = node;
    }

    void SetSelectionText(const std::u16string& text)
    {
        selectionText_ = text;
    }

    RefPtr<FrameNode> GetHostNode() const override
    {
        return hostNode_.Upgrade();
    }

    std::u16string GetSelectionText() override
    {
        return selectionText_;
    }

    void CloseSelectOverlay(bool animation = false, CloseReason reason = CloseReason::CLOSE_REASON_NORMAL) override
    {
        closeCount_++;
    }

    void ProcessOverlay(const OverlayRequest& request) override
    {
        overlayCount_++;
    }

    void SwitchToOverlayMode() override
    {
        switchModeCount_++;
    }

    void ToggleMenu() override
    {
        toggleMenuCount_++;
    }

    void HideMenu(bool noAnimation = false, bool showSubMenu = false) override
    {
        hideMenuCount_++;
    }

    void DisableMenu() override
    {
        disableMenuCount_++;
    }

    void UpdateAISelectMenu() override
    {
        aiMenuCount_++;
    }

    bool IsCurrentMenuVisibile() override
    {
        return menuVisible_;
    }

    void UpdateAllHandlesOffset() override
    {
        allHandlesCount_++;
    }

    void UpdateViewPort() override
    {
        viewPortCount_++;
    }

    void MarkOverlayDirty() override
    {
        overlayDirtyCount_++;
    }

    void UpdateMenuOnWindowSizeChanged(WindowSizeChangeReason type) override
    {
        windowSizeCount_++;
    }

    bool IsShowMouseMenu() override
    {
        return showMouseMenu_;
    }

    bool IsUsingMouse() override
    {
        return usingMouse_;
    }

    void UpdateHandleColor() override
    {
        handleColorCount_++;
    }

    bool SelectOverlayIsOn() override
    {
        return overlayOn_;
    }

    void HandleOnCopy() override
    {
        copyCount_++;
    }

    void HandleOnSelectAll() override
    {
        selectAllCount_++;
    }

    void SaveOldSelectedType() override
    {
        saveOldTypeCount_++;
    }

    bool GetEnableHapticFeedback() const override
    {
        return hapticEnabled_;
    }

    CopyOptions GetCopyOption() const override
    {
        return copyOption_;
    }

    std::optional<Color> GetSelectedBackgroundColor() const override
    {
        return selectedBackground_;
    }

    void OnSelectionRangeChanged(const std::vector<std::u16string>& selectedTexts,
        const std::vector<ChildSelectionInfo>& selectionState = {}) override
    {
        rangeChangedCount_++;
    }

    void OnChildResponseTypeChanged(TextResponseType responseType) override
    {
        responseTypeCount_++;
    }

    void SetSourceType(SourceType sourceType) override
    {
        sourceTypeCount_++;
    }

    void SetMouseMenuOffset(const OffsetF& offset) override
    {
        mouseMenuOffsetCount_++;
    }

    void OnChildSelectedTypeSave() override
    {
        typeSaveCount_++;
    }

    void OnChildSelectionSpanTypeChanged(int32_t childId, const ChildSelectionSummary& oldSummary,
        const ChildSelectionSummary& newSummary) override
    {
        spanChangedCount_++;
    }

    void OnSelectionMovingChildChange(const RefPtr<SelectionContainerChild>& child) override
    {
        movingChangedCount_++;
    }

    void SetSelectionHoldCallback() override
    {
        holdCallbackCount_++;
    }

    void HandleOnCopyFromAI(const RefPtr<SelectionContainerChild>& child) override
    {
        copyAiCount_++;
    }

    void EnableMouseLeftSelectionTracking(const OffsetF& globalPoint) override
    {
        trackEnableCount_++;
    }

    void StopMouseLeftSelectionTracking() override
    {
        trackStopCount_++;
    }

    void TriggerScrollableParentToScroll(const OffsetF& globalPoint, bool isStopAutoScroll) override
    {
        scrollTriggerCount_++;
    }

    bool IsSelectedBindSelectionMenu() const override
    {
        return menuBound_;
    }

    bool menuVisible_ = true;
    bool showMouseMenu_ = true;
    bool usingMouse_ = true;
    bool overlayOn_ = true;
    bool hapticEnabled_ = false;
    bool menuBound_ = true;
    CopyOptions copyOption_ = CopyOptions::Local;
    std::optional<Color> selectedBackground_ = Color::WHITE;
    int32_t closeCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t overlayCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t switchModeCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t toggleMenuCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t hideMenuCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t disableMenuCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t aiMenuCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleColorCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t viewPortCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t overlayDirtyCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t allHandlesCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t windowSizeCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t copyCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t selectAllCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t saveOldTypeCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t rangeChangedCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t responseTypeCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t sourceTypeCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t mouseMenuOffsetCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t typeSaveCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t spanChangedCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t movingChangedCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t holdCallbackCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t copyAiCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t trackEnableCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t trackStopCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t scrollTriggerCount_ = TEST_EXPECT_ZERO_CALL;

private:
    WeakPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
};

RefPtr<FrameNode> MakeChildNode(const std::string& tag, int32_t nodeId, const RectF& paintRect)
{
    auto node = FrameNode::CreateFrameNode(tag, nodeId, AceType::MakeRefPtr<Pattern>());
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    geometryNode->SetFrameSize(SizeF(paintRect.Width(), paintRect.Height()));
    node->SetGeometryNode(geometryNode);
    node->GetRenderContext()->UpdatePaintRect(paintRect);
    return node;
}
} // namespace

class SelectContentOverlayRoutingTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    RefPtr<FrameNode> rootNode_;
    RefPtr<FrameNode> scrollNodeAbove_;
    RefPtr<FrameNode> scrollNodeBelow_;
    RefPtr<FrameNode> interNode_;
    RefPtr<FrameNode> containerNode_;
    RefPtr<FrameNode> childNodeA_;
    RefPtr<FrameNode> childNodeB_;
    RefPtr<FrameNode> childNodeInter_;
    RefPtr<FrameNode> childNodeScroll_;
    RefPtr<RoutingSelectionContainer> container_;
    RefPtr<RoutingSelectionChild> childA_;
    RefPtr<RoutingSelectionChild> childB_;
    RefPtr<RoutingSelectionChild> childInter_;
    RefPtr<RoutingSelectionChild> childScroll_;
    RefPtr<RoutingSelectionChild> hostlessChild_;
    RefPtr<SelectionContainerManager> containerManager_;
};

void SelectContentOverlayRoutingTest::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectContentOverlayRoutingTest::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SelectContentOverlayRoutingTest::SetUp()
{
    rootNode_ = FrameNode::CreateFrameNode(ROOT_TAG, TEST_ROOT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    scrollNodeAbove_ = FrameNode::CreateFrameNode(
        SCROLL_TAG, TEST_SCROLL_ABOVE_NODE_ID, AceType::MakeRefPtr<StubScrollablePattern>());
    rootNode_->AddChild(scrollNodeAbove_);
    containerNode_ = MakeChildNode(CONTAINER_TAG, TEST_CONTAINER_NODE_ID,
        RectF(TEST_GEOMETRY_ZERO, TEST_GEOMETRY_ZERO, TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT));
    scrollNodeAbove_->AddChild(containerNode_);
    scrollNodeBelow_ = FrameNode::CreateFrameNode(
        SCROLL_TAG, TEST_SCROLL_BELOW_NODE_ID, AceType::MakeRefPtr<StubScrollablePattern>());
    containerNode_->AddChild(scrollNodeBelow_);
    interNode_ = FrameNode::CreateFrameNode(INTER_TAG, TEST_INTER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    containerNode_->AddChild(interNode_);

    auto childFrame = RectF(TEST_GEOMETRY_ZERO, TEST_GEOMETRY_ZERO, TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT);
    childNodeA_ = MakeChildNode(CHILD_TAG, TEST_CHILD_NODE_ID_A, childFrame);
    containerNode_->AddChild(childNodeA_);
    childNodeA_->SetSelectionContainerId(TEST_CONTAINER_ID);
    childNodeB_ = MakeChildNode(CHILD_TAG, TEST_CHILD_NODE_ID_B, childFrame);
    containerNode_->AddChild(childNodeB_);
    childNodeInter_ = MakeChildNode(CHILD_TAG, TEST_CHILD_NODE_ID_INTER, childFrame);
    interNode_->AddChild(childNodeInter_);
    childNodeInter_->SetSelectionContainerId(TEST_CONTAINER_ID);
    childNodeScroll_ = MakeChildNode(CHILD_TAG, TEST_CHILD_NODE_ID_SCROLL, childFrame);
    scrollNodeBelow_->AddChild(childNodeScroll_);
    childNodeScroll_->SetSelectionContainerId(TEST_CONTAINER_ID);

    container_ = AceType::MakeRefPtr<RoutingSelectionContainer>();
    container_->SetHostNode(containerNode_);
    childA_ = AceType::MakeRefPtr<RoutingSelectionChild>();
    childA_->SetHostNode(childNodeA_);
    childA_->SetSelectionText(TEST_SELECTION_TEXT);
    childB_ = AceType::MakeRefPtr<RoutingSelectionChild>();
    childB_->SetHostNode(childNodeB_);
    childB_->SetSelectionText(TEST_SELECTION_TEXT);
    childInter_ = AceType::MakeRefPtr<RoutingSelectionChild>();
    childInter_->SetHostNode(childNodeInter_);
    childInter_->SetSelectionText(TEST_SELECTION_TEXT);
    childScroll_ = AceType::MakeRefPtr<RoutingSelectionChild>();
    childScroll_->SetHostNode(childNodeScroll_);
    childScroll_->SetSelectionText(TEST_SELECTION_TEXT);
    hostlessChild_ = AceType::MakeRefPtr<RoutingSelectionChild>();

    auto context = containerNode_->GetContext();
    ASSERT_NE(context, nullptr);
    auto selectOverlayManager = context->GetSelectOverlayManager();
    ASSERT_NE(selectOverlayManager, nullptr);
    containerManager_ = selectOverlayManager->GetSelectionContainerManager();
    ASSERT_NE(containerManager_, nullptr);
}

void SelectContentOverlayRoutingTest::TearDown()
{
    if (containerManager_) {
        containerManager_->UnregisterSelectionContainer(TEST_CONTAINER_ID);
        containerManager_->UnregisterSelectionContainer(TEST_ALT_CONTAINER_ID);
    }
    rootNode_ = nullptr;
    scrollNodeAbove_ = nullptr;
    scrollNodeBelow_ = nullptr;
    interNode_ = nullptr;
    containerNode_ = nullptr;
    childNodeA_ = nullptr;
    childNodeB_ = nullptr;
    childNodeInter_ = nullptr;
    childNodeScroll_ = nullptr;
    container_ = nullptr;
    childA_ = nullptr;
    childB_ = nullptr;
    childInter_ = nullptr;
    childScroll_ = nullptr;
    hostlessChild_ = nullptr;
    containerManager_ = nullptr;
}

/**
 * @tc.name: ChildMenuActionsRouteThroughNodeLookup
 * @tc.desc: Test SelectionContainerChild menu action node lookup branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ChildMenuActionsRouteThroughNodeLookup, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register the container and drive menu actions through the node lookup path.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    childA_->CloseSelectOverlay(false, CloseReason::CLOSE_REASON_NORMAL);
    childA_->DisableMenu();
    childA_->UpdateAISelectMenu();
    childA_->ToggleMenu();
    childA_->HideMenu(true, false);
    childA_->SwitchToOverlayMode();
    childA_->UpdateHandleColor();
    childA_->UpdateViewPort();
    childA_->MarkOverlayDirty();
    childA_->UpdateAllHandlesOffset();
    childA_->UpdateMenuOnWindowSizeChanged(WindowSizeChangeReason::RESIZE);

    /**
     * @tc.steps: step2. Attach the container and repeat the actions through the member path.
     */
    childA_->SetSelectionContainer(container_);
    childA_->CloseSelectOverlay(true, CloseReason::CLOSE_REASON_BACK_PRESSED);
    childA_->DisableMenu();
    childA_->UpdateAISelectMenu();
    childA_->ToggleMenu();
    childA_->HideMenu(false, true);
    childA_->SwitchToOverlayMode();
    childA_->UpdateHandleColor();
    childA_->UpdateViewPort();
    childA_->MarkOverlayDirty();
    childA_->UpdateAllHandlesOffset();
    childA_->UpdateMenuOnWindowSizeChanged(WindowSizeChangeReason::ROTATION);

    /**
     * @tc.expected: both routing paths deliver every action exactly twice.
     */
    EXPECT_EQ(container_->closeCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->disableMenuCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->aiMenuCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->toggleMenuCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->hideMenuCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->switchModeCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->handleColorCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->viewPortCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->overlayDirtyCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->allHandlesCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->windowSizeCount_, TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: ChildOverlayQueriesRouteThroughNodeLookup
 * @tc.desc: Test SelectionContainerChild overlay query node lookup branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ChildOverlayQueriesRouteThroughNodeLookup, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register the container and query overlay states through node lookup.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    EXPECT_TRUE(childA_->IsUsingMouse());
    EXPECT_TRUE(childA_->IsCurrentMenuVisibile());
    EXPECT_TRUE(childA_->IsShowMouseMenu());
    EXPECT_FALSE(childA_->GetIsHandleDragging());
    EXPECT_FALSE(childA_->IsClickAtHandle(GestureEvent()));
    EXPECT_FALSE(childA_->IsTouchAtHandle(TouchEventInfo("")));
    EXPECT_TRUE(childA_->SelectOverlayIsOn());
    EXPECT_FALSE(childA_->HasSelection());
    EXPECT_TRUE(childA_->IsSelectedBindSelectionMenu());
    EXPECT_FALSE(childA_->IsSelectionSessionOwner());

    /**
     * @tc.steps: step2. Attach the container and repeat the queries through the member path.
     */
    childA_->SetSelectionContainer(container_);
    EXPECT_TRUE(childA_->IsUsingMouse());
    EXPECT_TRUE(childA_->IsCurrentMenuVisibile());
    EXPECT_TRUE(childA_->IsShowMouseMenu());
    EXPECT_FALSE(childA_->GetIsHandleDragging());
    EXPECT_FALSE(childA_->IsClickAtHandle(GestureEvent()));
    EXPECT_FALSE(childA_->IsTouchAtHandle(TouchEventInfo("")));
    EXPECT_TRUE(childA_->SelectOverlayIsOn());
    EXPECT_FALSE(childA_->HasSelection());
    EXPECT_TRUE(childA_->IsSelectedBindSelectionMenu());
    EXPECT_FALSE(childA_->IsSelectionSessionOwner());

    /**
     * @tc.steps: step3. Query from a child without any container id.
     */
    EXPECT_FALSE(childB_->IsUsingMouse());
    EXPECT_FALSE(childB_->IsCurrentMenuVisibile());
    EXPECT_FALSE(childB_->IsShowMouseMenu());
    EXPECT_FALSE(childB_->SelectOverlayIsOn());
    EXPECT_FALSE(childB_->HasSelection());
    EXPECT_FALSE(childB_->IsSelectedBindSelectionMenu());
    EXPECT_FALSE(childB_->IsSelectionSessionOwner());

    /**
     * @tc.expected: property queries through the node path return container values.
     */
    EXPECT_EQ(childA_->GetContainerCopyOption().value_or(CopyOptions::None), CopyOptions::Local);
    EXPECT_FALSE(childA_->GetContainerEnableHapticFeedback().value());
    EXPECT_TRUE(childA_->GetContainerSelectedBackgroundColor().has_value());
}

/**
 * @tc.name: ChildSelectionActionsRouteThroughNodeLookup
 * @tc.desc: Test SelectionContainerChild selection action node lookup branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ChildSelectionActionsRouteThroughNodeLookup, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register the container and run selection actions through node lookup.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    EXPECT_TRUE(childA_->HandleOnCopy());
    childA_->HandleOnCopyFromAI();
    EXPECT_TRUE(childA_->HandleOnSelectAll());
    childA_->ResetAllSelection();
    childA_->RecordSelectedChild();
    EXPECT_TRUE(childA_->HasSelection());
    childA_->SyncShiftFlagToContainer(true);
    EXPECT_TRUE(childA_->IsContainerShiftFlagSet());
    childA_->NotifySelectionChanged(TEST_SELECTION_TEXT);
    childA_->SetSelectionHoldCallback();

    /**
     * @tc.steps: step2. Attach the container and repeat the actions through the member path.
     */
    childA_->SetSelectionContainer(container_);
    EXPECT_TRUE(childA_->HandleOnCopy());
    childA_->HandleOnCopyFromAI();
    EXPECT_TRUE(childA_->HandleOnSelectAll());
    childA_->ResetAllSelection();
    childA_->RecordSelectedChild();
    EXPECT_TRUE(childA_->HasSelection());
    childA_->SyncShiftFlagToContainer(false);
    EXPECT_FALSE(childA_->IsContainerShiftFlagSet());
    childA_->NotifySelectionChanged(TEST_SELECTION_TEXT);
    childA_->SetSelectionHoldCallback();
    OverlayRequest request;
    childA_->ProcessOverlay(request);

    /**
     * @tc.steps: step3. Run the same actions from a child without container id.
     */
    EXPECT_FALSE(childB_->HandleOnCopy());
    childB_->HandleOnCopyFromAI();
    EXPECT_FALSE(childB_->HandleOnSelectAll());
    childB_->ResetAllSelection();
    childB_->RecordSelectedChild();
    EXPECT_FALSE(childB_->HasSelection());
    childB_->SyncShiftFlagToContainer(true);
    EXPECT_FALSE(childB_->IsContainerShiftFlagSet());
    childB_->NotifySelectionChanged(TEST_SELECTION_TEXT);

    /**
     * @tc.expected: both routing paths deliver every selection action twice.
     */
    EXPECT_EQ(container_->copyCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->copyAiCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->selectAllCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->holdCallbackCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->rangeChangedCount_, TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: ChildNotifyAndScrollRoutingThroughNodeLookup
 * @tc.desc: Test SelectionContainerChild notify and scroll node lookup branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ChildNotifyAndScrollRoutingThroughNodeLookup, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register the container and drive notify and scroll paths.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    childA_->NotifyResponseTypeChanged(TextResponseType::LONG_PRESS);
    childA_->NotifySourceTypeChanged(SourceType::TOUCH);
    childA_->SetMouseMenuOffset(OffsetF(TEST_POINT_X, TEST_POINT_Y));
    EXPECT_FALSE(childA_->BetweenContainerSelectedPosition(Offset(TEST_POINT_X, TEST_POINT_Y)));
    childA_->NotifySelectedTypeSave();
    childA_->TriggerScrollableParentToScroll(OffsetF(TEST_POINT_X, TEST_POINT_Y), false);
    childA_->StopMouseSelectionTracking(OffsetF(TEST_POINT_X, TEST_POINT_Y));
    childA_->MarkChildSortDirty();
    EXPECT_NO_FATAL_FAILURE(hostlessChild_->MarkChildSortDirty());
    EXPECT_NO_FATAL_FAILURE(hostlessChild_->ProcessMouseLeftSelectionUpdate(
        Offset(TEST_POINT_X, TEST_POINT_Y), OffsetF(TEST_POINT_X, TEST_POINT_Y)));

    /**
     * @tc.steps: step2. Attach the container and repeat the notify paths.
     */
    childA_->SetSelectionContainer(container_);
    childA_->NotifyResponseTypeChanged(TextResponseType::SELECTED_BY_MOUSE);
    childA_->NotifySourceTypeChanged(SourceType::MOUSE);
    childA_->SetMouseMenuOffset(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_Y));
    childA_->NotifySelectedTypeSave();
    childA_->TriggerScrollableParentToScroll(OffsetF(TEST_POINT_X, TEST_POINT_Y), true);
    childA_->StopMouseSelectionTracking(OffsetF(TEST_POINT_X, TEST_POINT_Y));

    /**
     * @tc.steps: step3. Run the notify paths from a child without container id.
     */
    childB_->NotifyResponseTypeChanged(TextResponseType::RIGHT_CLICK);
    childB_->NotifySourceTypeChanged(SourceType::TOUCH);
    childB_->SetMouseMenuOffset(OffsetF(TEST_POINT_X, TEST_POINT_Y));
    EXPECT_FALSE(childB_->BetweenContainerSelectedPosition(Offset(TEST_POINT_X, TEST_POINT_Y)));
    childB_->NotifySelectedTypeSave();
    childB_->MarkChildSortDirty();

    /**
     * @tc.expected: notify and scroll hooks fire for the routed child only.
     */
    EXPECT_EQ(container_->responseTypeCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->sourceTypeCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->mouseMenuOffsetCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->typeSaveCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->scrollTriggerCount_, TEST_EXPECT_FOUR_CALLS);
    EXPECT_EQ(container_->trackStopCount_, TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: ChildManagerSelectionFlowsRouteThroughManager
 * @tc.desc: Test SelectionContainerChild manager selection flow branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ChildManagerSelectionFlowsRouteThroughManager, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register the container and the child, then run a start and update flow.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    container_->RegisterChild(childA_);
    EXPECT_TRUE(childA_->HandleSelectionStart(Offset(TEST_POINT_X, TEST_POINT_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(childA_->IsSelectionSessionOwner());
    EXPECT_TRUE(childA_->HandleSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_TRUE(childA_->ProcessGestureSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_TRUE(childA_->ProcessMouseLeftSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_TRUE(childA_->ProcessGestureSelectionEnd(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));

    /**
     * @tc.steps: step2. Restart the session and close it through the mouse release path.
     */
    EXPECT_TRUE(childA_->HandleSelectionStart(Offset(TEST_POINT_X, TEST_POINT_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(childA_->ProcessMouseLeftRelease(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_TRUE(childA_->HandleSelectionStart(Offset(TEST_POINT_X, TEST_POINT_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(childA_->ExtendSelectionFromFixedAnchor(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_TRUE(childA_->ProcessMouseLeftRelease(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));

    /**
     * @tc.steps: step3. Register the child through its own host node id.
     */
    childA_->RegisterChild();
    childA_->UnregisterChild();

    /**
     * @tc.expected: overlay and tracking hooks observe the full selection flows.
     */
    EXPECT_GT(container_->overlayCount_, TEST_EXPECT_ZERO_CALL);
    EXPECT_GT(container_->trackEnableCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: ChildManagerSelectionFlowsFailWithoutContainer
 * @tc.desc: Test SelectionContainerChild manager flow guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ChildManagerSelectionFlowsFailWithoutContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Point a child at an unregistered container id.
     */
    auto detachedNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_CHILD_NODE_ID_POS_B,
        AceType::MakeRefPtr<Pattern>());
    detachedNode->SetSelectionContainerId(TEST_UNKNOWN_CONTAINER_ID);
    auto detachedChild = AceType::MakeRefPtr<RoutingSelectionChild>();
    detachedChild->SetHostNode(detachedNode);

    /**
     * @tc.steps: step2. Run every manager routed flow against the missing container.
     */
    EXPECT_FALSE(detachedChild->HandleSelectionStart(Offset(TEST_POINT_X, TEST_POINT_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_FALSE(detachedChild->HandleSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(detachedChild->ProcessGestureSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(detachedChild->ProcessGestureSelectionEnd(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(detachedChild->ProcessMouseLeftRelease(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(detachedChild->ProcessMouseLeftSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(detachedChild->ExtendSelectionFromFixedAnchor(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));

    /**
     * @tc.steps: step3. Repeat the flows from a child without host and without container id.
     */
    EXPECT_FALSE(hostlessChild_->HandleSelectionStart(Offset(TEST_POINT_X, TEST_POINT_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_FALSE(hostlessChild_->HandleSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(hostlessChild_->ProcessGestureSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(childB_->HandleSelectionStart(Offset(TEST_POINT_X, TEST_POINT_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_FALSE(childB_->HandleSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(childB_->ProcessGestureSelectionEnd(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(childB_->ProcessMouseLeftRelease(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(childB_->ProcessMouseLeftSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_FALSE(childB_->ExtendSelectionFromFixedAnchor(Offset(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
}

/**
 * @tc.name: ChildSpanTypeChangeLifecycle
 * @tc.desc: Test SelectionContainerChild::NotifyContainerSelectionSpanTypeChanged branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ChildSpanTypeChangeLifecycle, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Report a contributing summary through the node lookup path.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    ChildSelectionSummary summary;
    summary.contributes = true;
    summary.type = TextSpanType::TEXT;
    childA_->NotifyContainerSelectionSpanTypeChanged(summary);
    EXPECT_EQ(container_->spanChangedCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step2. Repeat the same summary, then a non contributing one.
     */
    childA_->NotifyContainerSelectionSpanTypeChanged(summary);
    EXPECT_EQ(container_->spanChangedCount_, TEST_EXPECT_ONE_CALL);
    ChildSelectionSummary cleared;
    childA_->NotifyContainerSelectionSpanTypeChanged(cleared);
    childA_->NotifyContainerSelectionSpanTypeChanged(cleared);
    EXPECT_EQ(container_->spanChangedCount_, TEST_EXPECT_TWO_CALLS);

    /**
     * @tc.steps: step3. Attach the container and report once more through the member path.
     */
    childA_->SetSelectionContainer(container_);
    childA_->NotifyContainerSelectionSpanTypeChanged(summary);
    EXPECT_EQ(container_->spanChangedCount_, TEST_EXPECT_THREE_CALLS);

    /**
     * @tc.expected: the copy payload exposes the current selection text.
     */
    auto payload = childA_->GetSelectionCopyPayload();
    EXPECT_EQ(payload.plainText, TEST_SELECTION_TEXT);
}

/**
 * @tc.name: ChildFindNearestScrollableAcrossAncestors
 * @tc.desc: Test SelectionContainerChild::FindNearestScrollable ancestor branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ChildFindNearestScrollableAcrossAncestors, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register the container so the child resolves it by node id.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);

    /**
     * @tc.steps: step2. Find the scrollable above the container from a direct child.
     */
    auto above = childA_->FindNearestScrollable();
    ASSERT_NE(above.scrollable.Upgrade(), nullptr);
    EXPECT_FALSE(above.isInsideContainer);

    /**
     * @tc.steps: step3. Find the scrollable below the container from a nested child.
     */
    auto below = childScroll_->FindNearestScrollable();
    ASSERT_NE(below.scrollable.Upgrade(), nullptr);
    EXPECT_TRUE(below.isInsideContainer);

    /**
     * @tc.steps: step4. Walk through a plain intermediate node and without any container.
     */
    auto throughInter = childInter_->FindNearestScrollable();
    ASSERT_NE(throughInter.scrollable.Upgrade(), nullptr);
    EXPECT_FALSE(throughInter.isInsideContainer);
    auto withoutContainer = childB_->FindNearestScrollable();
    ASSERT_NE(withoutContainer.scrollable.Upgrade(), nullptr);
    EXPECT_TRUE(withoutContainer.isInsideContainer);
}

/**
 * @tc.name: ContainerSelectionGeometryWithFixedHandle
 * @tc.desc: Test SelectionContainer::HandleSelectionUpdate fixed handle geometry branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerSelectionGeometryWithFixedHandle, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Select both points inside the child with the fixed handle on top.
     */
    container_->RegisterChild(childA_);
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_FIXED_START_INDEX);

    /**
     * @tc.steps: step2. Repeat with the fixed handle declared as the bottom one.
     */
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, false));
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_BY_POINT_INDEX);

    /**
     * @tc.steps: step3. Move both selection points below the child frame.
     */
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_BELOW_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    EXPECT_FALSE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_BELOW_Y)));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_SELECT_NONE);
    EXPECT_EQ(childA_->lastSelectEnd_, TEST_SELECT_NONE);

    /**
     * @tc.expected: index changes during deselection fire the vibrator.
     */
    EXPECT_GT(childA_->vibratorCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: ContainerSelectionBoundaryExtensionCases
 * @tc.desc: Test SelectionContainer::HandleSelectionUpdate boundary geometry branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerSelectionBoundaryExtensionCases, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Extend from inside the child to below its frame.
     */
    container_->RegisterChild(childA_);
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_BELOW_Y)));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_FIXED_START_INDEX);

    /**
     * @tc.steps: step2. Swap the boundary points so the top point moves below the frame.
     */
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_BELOW_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_Y)));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_FIXED_START_INDEX);

    /**
     * @tc.steps: step3. Start inside the child vertically but beyond its right edge, then move below.
     */
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_FAR_X, TEST_POINT_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    EXPECT_FALSE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_FAR_X, TEST_POINT_BELOW_Y)));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_SELECT_NONE);

    /**
     * @tc.steps: step4. Cover the whole child vertically and enter from above.
     */
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_ABOVE_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_BELOW_Y)));
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_ABOVE_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MID_Y)));
}

/**
 * @tc.name: ContainerSelectionVibratorOnEndIndexChange
 * @tc.desc: Test SelectionContainer::HandleSelectionUpdate vibrator index change branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerSelectionVibratorOnEndIndexChange, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Select by points without any fixed index.
     */
    container_->RegisterChild(childA_);
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_Y),
        childA_, TEST_SELECT_NONE, TEST_SELECT_NONE, true));
    childA_->byPointsIndexes_ = { TEST_SELECT_NONE, TEST_FIXED_START_INDEX };
    EXPECT_FALSE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));

    /**
     * @tc.steps: step2. Move the end index only and select again.
     */
    childA_->byPointsIndexes_ = { TEST_SELECT_NONE, TEST_FIXED_END_INDEX };
    EXPECT_FALSE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));

    /**
     * @tc.expected: the vibrator fires once for each real index change.
     */
    EXPECT_EQ(childA_->vibratorCount_, TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: ContainerSelectionEndCommonStates
 * @tc.desc: Test SelectionContainer::ProcessSelectionEndCommon boundary child branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerSelectionEndCommonStates, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Run the end with no session event at all.
     */
    EXPECT_FALSE(container_->ProcessGestureSelectionEnd(SelectionEndEventInfo()));
    EXPECT_FALSE(container_->ProcessMouseLeftRelease(SelectionEndEventInfo()));

    /**
     * @tc.steps: step2. Start with a temporary child and let it expire before ending.
     */
    auto tempChild = AceType::MakeRefPtr<RoutingSelectionChild>();
    tempChild->SetSelectionText(TEST_SELECTION_TEXT);
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_Y),
        tempChild, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    tempChild = nullptr;
    EXPECT_FALSE(container_->ProcessMouseLeftRelease(SelectionEndEventInfo()));

    /**
     * @tc.steps: step3. End a session whose update selected two children.
     */
    container_->RegisterChild(childA_);
    container_->RegisterChild(childB_);
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));

    /**
     * @tc.expected: the end reports the selection and resets the session state.
     */
    EXPECT_TRUE(container_->ProcessGestureSelectionEnd(SelectionEndEventInfo()));
    EXPECT_GT(container_->saveOldTypeCount_, TEST_EXPECT_ZERO_CALL);
    EXPECT_GT(container_->overlayCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: ContainerEventVariantsAndGuards
 * @tc.desc: Test SelectionContainer event entry guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerEventVariantsAndGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Feed null and hostless children into the event variants.
     */
    SelectionStartEventInfo startInfo;
    startInfo.child = nullptr;
    startInfo.startIndex = TEST_FIXED_START_INDEX;
    startInfo.endIndex = TEST_FIXED_END_INDEX;
    EXPECT_FALSE(container_->HandleSelectionStart(startInfo));
    SelectionEndEventInfo endInfo;
    endInfo.child = nullptr;
    EXPECT_FALSE(container_->HandleSelectionUpdate(endInfo));
    endInfo.child = hostlessChild_;
    EXPECT_FALSE(container_->HandleSelectionUpdate(endInfo));
    EXPECT_FALSE(container_->IsSelectionSessionOwner(nullptr));
    EXPECT_FALSE(container_->HandleSelectionStartCommon(nullptr,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));

    /**
     * @tc.steps: step2. Run the offset start variant on a hostless container.
     */
    auto hostlessContainer = AceType::MakeRefPtr<RoutingSelectionContainer>();
    hostlessContainer->SetSelectionText(TEST_SELECTION_TEXT);
    EXPECT_TRUE(hostlessContainer->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    EXPECT_FALSE(hostlessContainer->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));

    /**
     * @tc.steps: step3. Update a hosted container whose fixed child lost its host node.
     */
    container_->RegisterChild(childA_);
    auto detachedNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_CHILD_NODE_ID_NO_GEOMETRY,
        AceType::MakeRefPtr<Pattern>());
    auto detachedChild = AceType::MakeRefPtr<RoutingSelectionChild>();
    detachedChild->SetHostNode(detachedNode);
    detachedChild->SetSelectionText(TEST_SELECTION_TEXT);
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_Y),
        detachedChild, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    detachedNode = nullptr;
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));

    /**
     * @tc.expected: the fixed child keeps owning the session without its host node.
     */
    EXPECT_TRUE(container_->IsSelectionSessionOwner(detachedChild));
}

/**
 * @tc.name: ContainerListMaintenanceWithExpiredChildren
 * @tc.desc: Test SelectionContainer child list maintenance branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerListMaintenanceWithExpiredChildren, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register a temporary child and drop it to create an expired entry.
     */
    auto tempChild = AceType::MakeRefPtr<RoutingSelectionChild>();
    tempChild->SetHostNode(childNodeA_);
    tempChild->SetSelectionText(TEST_SELECTION_TEXT);
    container_->RegisterChild(tempChild);
    tempChild = nullptr;
    EXPECT_TRUE(container_->GetChildList().empty());
    container_->RegisterChild(childA_);
    container_->RegisterChild(childB_);
    EXPECT_EQ(static_cast<int32_t>(container_->GetChildList().size()), TEST_EXPECT_TWO_CALLS);

    /**
     * @tc.steps: step2. Run every list walk with one expired and two live children.
     */
    auto tempSecond = AceType::MakeRefPtr<RoutingSelectionChild>();
    tempSecond->SetHostNode(childNodeInter_);
    tempSecond->SetSelectionText(TEST_SELECTION_TEXT);
    container_->RegisterChild(tempSecond);
    tempSecond = nullptr;
    container_->UnregisterChild(TEST_CHILD_NODE_ID_TOP);
    childA_->isSelectAll_ = true;
    childB_->isSelectAll_ = true;
    EXPECT_TRUE(container_->IsSelectAll());
    EXPECT_TRUE(container_->HasSelectableText());
    container_->CollectAndNotifySelectionChange();
    container_->ReportSelectionText();
    container_->NotifyRegisteredChildrenPropertyUpdate(TEST_PROPERTY_FLAGS);
    EXPECT_EQ(childA_->propertyFlags_, TEST_PROPERTY_FLAGS);
    container_->ResetAllSelection();
    EXPECT_EQ(childA_->lastSelectStart_, TEST_SELECT_NONE);
    EXPECT_EQ(childA_->reportTextCount_, TEST_EXPECT_TWO_CALLS);

    /**
     * @tc.steps: step3. Walk a container with no children at all.
     */
    auto emptyContainer = AceType::MakeRefPtr<RoutingSelectionContainer>();
    emptyContainer->SetHostNode(containerNode_);
    emptyContainer->CollectAndNotifySelectionChange();
    emptyContainer->ReportSelectionText();
    emptyContainer->RefreshChildSortResult();
    emptyContainer->NotifyRegisteredChildrenPropertyUpdate(TEST_PROPERTY_FLAGS);
    EXPECT_FALSE(emptyContainer->IsSelectAll());

    /**
     * @tc.expected: the range notify hook fires for the walked lists.
     */
    EXPECT_GT(container_->rangeChangedCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: ContainerBetweenSelectedPositionAndAnchors
 * @tc.desc: Test SelectionContainer::BetweenSelectedPosition and anchor branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerBetweenSelectedPositionAndAnchors, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register two children that both reject the position.
     */
    container_->RegisterChild(childA_);
    container_->RegisterChild(childB_);
    EXPECT_FALSE(container_->BetweenSelectedPosition(Offset(TEST_POINT_X, TEST_POINT_Y)));

    /**
     * @tc.steps: step2. Flip the second child to accept the position.
     */
    childB_->betweenSelected_ = true;
    EXPECT_TRUE(container_->BetweenSelectedPosition(Offset(TEST_POINT_X, TEST_POINT_Y)));

    /**
     * @tc.steps: step3. Exercise the moving child anchor transitions.
     */
    container_->UpdateSelectionMovingChild(nullptr);
    container_->UpdateSelectionMovingChild(childA_);
    container_->UpdateSelectionMovingChild(childA_);
    container_->UpdateSelectionMovingChild(childB_);
    EXPECT_EQ(container_->movingChangedCount_, TEST_EXPECT_TWO_CALLS);

    /**
     * @tc.steps: step4. Record selections and replace them with another child.
     */
    container_->RecordSelectedChild(childA_);
    container_->RecordSelectedChild(childB_);
    EXPECT_TRUE(container_->HasSelection());
    container_->UpdateSelectionBoundaryChild(childA_);
    EXPECT_EQ(container_->GetSelectionStartChild(), childA_);
}

/**
 * @tc.name: ContainerManagerWrappersWithLiveContainer
 * @tc.desc: Test SelectionContainerManager wrapper branches with live container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerManagerWrappersWithLiveContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Route every wrapper call through a registered container.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    container_->RegisterChild(childA_);
    EXPECT_NO_FATAL_FAILURE(containerManager_->RegisterChild(TEST_CONTAINER_ID, childB_));
    EXPECT_NO_FATAL_FAILURE(containerManager_->MarkChildSortDirty(TEST_CONTAINER_ID));
    EXPECT_NO_FATAL_FAILURE(containerManager_->RefreshChildSortResult(TEST_CONTAINER_ID));
    EXPECT_EQ(static_cast<int32_t>(containerManager_->GetChildList(TEST_CONTAINER_ID).size()),
        TEST_EXPECT_TWO_CALLS);
    SelectionStartEventInfo startInfo;
    startInfo.child = childB_;
    startInfo.localPoint = OffsetF(TEST_POINT_X, TEST_POINT_Y);
    startInfo.startIndex = TEST_FIXED_START_INDEX;
    startInfo.endIndex = TEST_FIXED_END_INDEX;
    EXPECT_TRUE(containerManager_->HandleSelectionStart(TEST_CONTAINER_ID, startInfo));

    /**
     * @tc.steps: step2. Unregister a child whose host id does not match the request.
     */
    EXPECT_NO_FATAL_FAILURE(containerManager_->UnregisterChild(TEST_CONTAINER_ID, TEST_CHILD_NODE_ID_TOP));
    EXPECT_NO_FATAL_FAILURE(containerManager_->UnregisterChild(TEST_CONTAINER_ID, TEST_CHILD_NODE_ID_A));

    /**
     * @tc.steps: step3. Unregister a second container holding an expired child.
     */
    auto altContainer = AceType::MakeRefPtr<RoutingSelectionContainer>();
    altContainer->SetHostNode(containerNode_);
    auto tempChild = AceType::MakeRefPtr<RoutingSelectionChild>();
    tempChild->SetHostNode(childNodeB_);
    tempChild->SetSelectionText(TEST_SELECTION_TEXT);
    altContainer->RegisterChild(tempChild);
    tempChild = nullptr;
    containerManager_->RegisterSelectionContainer(TEST_ALT_CONTAINER_ID, altContainer);
    EXPECT_NO_FATAL_FAILURE(containerManager_->UnregisterSelectionContainer(TEST_ALT_CONTAINER_ID));

    /**
     * @tc.expected: the live container keeps exactly one child after the unregistrations.
     */
    EXPECT_EQ(static_cast<int32_t>(containerManager_->GetChildList(TEST_CONTAINER_ID).size()),
        TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: ContainerSortChildListByPaintPosition
 * @tc.desc: Test SelectionContainer::SortChildList position comparator branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerSortChildListByPaintPosition, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Mount position children with distinct paint offsets.
     */
    auto nodePosB = MakeChildNode(CHILD_TAG, TEST_CHILD_NODE_ID_POS_B,
        RectF(TEST_POSITION_POS_B_X, TEST_POSITION_POS_B_Y, TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT));
    containerNode_->AddChild(nodePosB);
    nodePosB->SetSelectionContainerId(TEST_CONTAINER_ID);
    auto childPosB = AceType::MakeRefPtr<RoutingSelectionChild>();
    childPosB->SetHostNode(nodePosB);
    auto nodePosC = MakeChildNode(CHILD_TAG, TEST_CHILD_NODE_ID_POS_C,
        RectF(TEST_POSITION_POS_C_X, TEST_POSITION_POS_B_Y, TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT));
    containerNode_->AddChild(nodePosC);
    nodePosC->SetSelectionContainerId(TEST_CONTAINER_ID);
    auto childPosC = AceType::MakeRefPtr<RoutingSelectionChild>();
    childPosC->SetHostNode(nodePosC);

    /**
     * @tc.steps: step2. Register the children out of vertical and horizontal order.
     */
    container_->RegisterChild(childPosC);
    container_->RegisterChild(childA_);
    container_->RegisterChild(childPosB);
    auto sortedList = container_->GetChildList();

    /**
     * @tc.expected: the sorted list follows the painted positions.
     */
    ASSERT_EQ(static_cast<int32_t>(sortedList.size()), TEST_EXPECT_THREE_CALLS);
    EXPECT_EQ(sortedList.front().Upgrade()->GetHostNode()->GetId(), TEST_CHILD_NODE_ID_A);
    EXPECT_EQ(sortedList.back().Upgrade()->GetHostNode()->GetId(), TEST_CHILD_NODE_ID_POS_C);
}

/**
 * @tc.name: ContainerSortSelectionBoundarySwapByPosition
 * @tc.desc: Test SelectionContainer::SortSelectionBoundaryChildren swap branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerSortSelectionBoundarySwapByPosition, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Mount boundary children above and to the right of the base child.
     */
    auto nodeTop = MakeChildNode(CHILD_TAG, TEST_CHILD_NODE_ID_TOP,
        RectF(TEST_GEOMETRY_ZERO, TEST_POSITION_TOP_Y, TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT));
    containerNode_->AddChild(nodeTop);
    auto childTop = AceType::MakeRefPtr<RoutingSelectionChild>();
    childTop->SetHostNode(nodeTop);
    auto nodeRight = MakeChildNode(CHILD_TAG, TEST_CHILD_NODE_ID_RIGHT,
        RectF(TEST_POSITION_RIGHT_X, TEST_GEOMETRY_ZERO, TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT));
    containerNode_->AddChild(nodeRight);
    auto childRight = AceType::MakeRefPtr<RoutingSelectionChild>();
    childRight->SetHostNode(nodeRight);

    /**
     * @tc.steps: step2. Sort with missing and hostless boundary children.
     */
    container_->selectionStartChild_ = childA_;
    container_->SortSelectionBoundaryChildren(containerNode_);
    container_->selectionEndChild_ = childA_;
    container_->selectionStartChild_ = nullptr;
    container_->SortSelectionBoundaryChildren(containerNode_);
    container_->selectionStartChild_ = childA_;
    container_->selectionEndChild_ = hostlessChild_;
    container_->SortSelectionBoundaryChildren(containerNode_);

    /**
     * @tc.steps: step3. Sort with swapped and aligned vertical order.
     */
    container_->selectionStartChild_ = childTop;
    container_->selectionEndChild_ = childA_;
    container_->SortSelectionBoundaryChildren(containerNode_);
    EXPECT_EQ(container_->selectionStartChild_.Upgrade(), childTop);
    container_->selectionStartChild_ = childA_;
    container_->selectionEndChild_ = childTop;
    container_->SortSelectionBoundaryChildren(containerNode_);
    EXPECT_EQ(container_->selectionStartChild_.Upgrade(), childTop);

    /**
     * @tc.steps: step4. Sort with swapped and aligned horizontal order.
     */
    container_->selectionStartChild_ = childRight;
    container_->selectionEndChild_ = childA_;
    container_->SortSelectionBoundaryChildren(containerNode_);
    EXPECT_EQ(container_->selectionStartChild_.Upgrade(), childA_);
    EXPECT_EQ(container_->selectionEndChild_.Upgrade(), childRight);
    container_->selectionStartChild_ = childA_;
    container_->selectionEndChild_ = childRight;
    container_->SortSelectionBoundaryChildren(containerNode_);
    EXPECT_EQ(container_->selectionStartChild_.Upgrade(), childA_);
}

/**
 * @tc.name: ContainerSelectionUpdateSkipsOddChildren
 * @tc.desc: Test SelectionContainer::HandleSelectionUpdate child guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayRoutingTest, ContainerSelectionUpdateSkipsOddChildren, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register a child whose host node has lost its geometry.
     */
    auto noGeometryNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_CHILD_NODE_ID_NO_GEOMETRY,
        AceType::MakeRefPtr<Pattern>());
    containerNode_->AddChild(noGeometryNode);
    noGeometryNode->SetSelectionContainerId(TEST_CONTAINER_ID);
    auto noGeometryChild = AceType::MakeRefPtr<RoutingSelectionChild>();
    noGeometryChild->SetHostNode(noGeometryNode);
    noGeometryChild->SetSelectionText(TEST_SELECTION_TEXT);
    container_->RegisterChild(noGeometryChild);
    noGeometryNode->SetGeometryNode(nullptr);

    /**
     * @tc.steps: step2. Start a session and update across all children.
     */
    container_->RegisterChild(childA_);
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_X, TEST_POINT_Y),
        childA_, TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX, true));
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));

    /**
     * @tc.steps: step3. Update again with the selectable child refusing selection.
     */
    childA_->canSelect_ = false;
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_HIGH_Y)));

    /**
     * @tc.expected: the refusing child is deselected while the guard child keeps its text.
     */
    EXPECT_EQ(childA_->lastSelectStart_, TEST_SELECT_NONE);
    EXPECT_FALSE(noGeometryChild->GetSelectionText().empty());
}
} // namespace OHOS::Ace::NG
