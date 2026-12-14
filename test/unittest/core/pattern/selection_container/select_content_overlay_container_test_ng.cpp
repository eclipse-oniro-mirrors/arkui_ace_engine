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
#include "core/components_ng/pattern/text/base_text_select_overlay.h"
#include "core/components_ng/pattern/text/span/span_string.h"
#include "core/event/touch_event.h"
#include "ui/base/event_source.h"
#include "ui/common/window_animation_config.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string CONTAINER_TAG("selectOverlayContainer");
const std::string CHILD_TAG("selectOverlayChild");
const std::string DETACHED_TAG("selectOverlayDetached");
constexpr int32_t TEST_CONTAINER_NODE_ID = 6101;
constexpr int32_t TEST_CHILD_NODE_ID_A = 6102;
constexpr int32_t TEST_CHILD_NODE_ID_B = 6103;
constexpr int32_t TEST_CHILD_NODE_ID_C = 6104;
constexpr int32_t TEST_DETACHED_NODE_ID = 6105;
constexpr int32_t TEST_CONTAINER_ID = 6106;
constexpr int32_t TEST_UNKNOWN_ID = 6107;
constexpr int32_t TEST_EXPECT_ONE_CALL = 1;
constexpr int32_t TEST_EXPECT_TWO_CALLS = 2;
constexpr int32_t TEST_EXPECT_THREE_CALLS = 3;
constexpr int32_t TEST_EXPECT_ZERO_CALL = 0;
constexpr int32_t TEST_SELECT_NONE = -1;
constexpr int32_t TEST_FIXED_START_INDEX = 1;
constexpr int32_t TEST_FIXED_END_INDEX = 2;
constexpr int32_t TEST_BY_POINTS_START_INDEX = 3;
constexpr int32_t TEST_BY_POINTS_END_INDEX = 7;
constexpr uint32_t TEST_NO_FLAGS = 0;
constexpr uint32_t TEST_PROPERTY_FLAGS = static_cast<uint32_t>(SelectionContainerPropertyChange::COPY_OPTION) |
    static_cast<uint32_t>(SelectionContainerPropertyChange::SELECTED_BACKGROUND_COLOR);
constexpr float TEST_CHILD_WIDTH = 100.0f;
constexpr float TEST_CHILD_HEIGHT = 50.0f;
constexpr float TEST_POINT_INNER_X = 10.0f;
constexpr float TEST_POINT_INNER_Y = 10.0f;
constexpr float TEST_POINT_MOVE_X = 20.0f;
constexpr float TEST_POINT_MOVE_Y = 20.0f;
constexpr float TEST_POINT_RIGHT_X = 150.0f;
constexpr float TEST_POINT_NEAR_Y = 10.2f;
constexpr float TEST_POINT_BELOW_Y = 100.0f;
constexpr float TEST_POINT_ABOVE_Y = -10.0f;
constexpr float TEST_POINT_FURTHER_Y = -20.0f;
constexpr float TEST_GEOMETRY_ZERO = 0.0f;
const std::u16string TEST_SELECTION_TEXT(u"selectionText");

// Child double that serves configurable selection data while all routing logic under test
// keeps running inside SelectionContainerChild.
class RecordingSelectionChild : public SelectionContainerChild {
    DECLARE_ACE_TYPE(RecordingSelectionChild, SelectionContainerChild);

public:
    RecordingSelectionChild() = default;
    ~RecordingSelectionChild() override = default;

    void SetHostNode(const RefPtr<FrameNode>& node)
    {
        hostNode_ = node;
    }

    RefPtr<FrameNode> GetHostNode() const override
    {
        return hostNode_;
    }

    std::u16string GetSelectionText() override
    {
        return selectionText_;
    }

    void SetSelectionText(const std::u16string& text)
    {
        selectionText_ = text;
    }

    std::u16string GetSelectAllText() override
    {
        return selectionText_;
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

    SelectionIndexRange GetSelectionIndexesByPoints(const OffsetF& firstPoint, const OffsetF& secondPoint) override
    {
        lastByPointsFirst_ = firstPoint;
        lastByPointsSecond_ = secondPoint;
        return { TEST_BY_POINTS_START_INDEX, TEST_BY_POINTS_END_INDEX };
    }

    void SelectTextByIndex(int32_t startIndex, int32_t endIndex) override
    {
        selectTextCount_++;
        lastSelectStart_ = startIndex;
        lastSelectEnd_ = endIndex;
        indexes_ = { startIndex, endIndex };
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
    OffsetF lastByPointsFirst_;
    OffsetF lastByPointsSecond_;

private:
    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    SelectionIndexRange indexes_ { TEST_SELECT_NONE, TEST_SELECT_NONE };
};

// Container double that keeps every SelectionContainer routing method real while pure virtual
// hooks only record invocations.
class RecordingSelectionContainer : public SelectionContainer {
    DECLARE_ACE_TYPE(RecordingSelectionContainer, SelectionContainer);

public:
    RecordingSelectionContainer() = default;
    ~RecordingSelectionContainer() override = default;

    void SetHostNode(const RefPtr<FrameNode>& node)
    {
        hostNode_ = node;
    }

    RefPtr<FrameNode> GetHostNode() const override
    {
        return hostNode_;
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
        lastOverlay_ = request;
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
        lastSelectedTextCount_ = static_cast<int32_t>(selectedTexts.size());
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
        lastSpanChildId_ = childId;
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

    void RebuildSelectionSpanTypeByFullScan() override
    {
        fullScanCount_++;
    }

    bool IsSelectedBindSelectionMenu() const override
    {
        return menuBound_;
    }

    bool menuVisible_ = true;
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
    int32_t copyCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t selectAllCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t saveOldTypeCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t rangeChangedCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t lastSelectedTextCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t responseTypeCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t sourceTypeCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t mouseMenuOffsetCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t typeSaveCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t spanChangedCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t lastSpanChildId_ = TEST_SELECT_NONE;
    int32_t movingChangedCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t holdCallbackCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t copyAiCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t trackEnableCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t trackStopCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t scrollTriggerCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t fullScanCount_ = TEST_EXPECT_ZERO_CALL;
    OverlayRequest lastOverlay_;

private:
    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
};
} // namespace

class SelectContentOverlayContainerTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    RefPtr<FrameNode> containerNode_;
    RefPtr<RecordingSelectionContainer> container_;
    RefPtr<FrameNode> childNodeA_;
    RefPtr<FrameNode> childNodeB_;
    RefPtr<RecordingSelectionChild> childA_;
    RefPtr<RecordingSelectionChild> childB_;
    RefPtr<FrameNode> detachedNode_;
    RefPtr<RecordingSelectionChild> detachedChild_;
    RefPtr<SelectionContainerManager> containerManager_;
};

void SelectContentOverlayContainerTest::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectContentOverlayContainerTest::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SelectContentOverlayContainerTest::SetUp()
{
    containerNode_ = FrameNode::CreateFrameNode(CONTAINER_TAG, TEST_CONTAINER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    container_ = AceType::MakeRefPtr<RecordingSelectionContainer>();
    container_->SetHostNode(containerNode_);

    childNodeA_ = FrameNode::CreateFrameNode(CHILD_TAG, TEST_CHILD_NODE_ID_A, AceType::MakeRefPtr<Pattern>());
    containerNode_->AddChild(childNodeA_);
    childNodeA_->SetSelectionContainerId(TEST_CONTAINER_ID);
    auto geometryNodeA = AceType::MakeRefPtr<GeometryNode>();
    geometryNodeA->SetFrameSize(SizeF(TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT));
    childNodeA_->SetGeometryNode(geometryNodeA);
    childA_ = AceType::MakeRefPtr<RecordingSelectionChild>();
    childA_->SetHostNode(childNodeA_);
    childA_->SetSelectionText(TEST_SELECTION_TEXT);

    childNodeB_ = FrameNode::CreateFrameNode(CHILD_TAG, TEST_CHILD_NODE_ID_B, AceType::MakeRefPtr<Pattern>());
    containerNode_->AddChild(childNodeB_);
    auto geometryNodeB = AceType::MakeRefPtr<GeometryNode>();
    geometryNodeB->SetFrameSize(SizeF(TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT));
    childNodeB_->SetGeometryNode(geometryNodeB);
    childB_ = AceType::MakeRefPtr<RecordingSelectionChild>();
    childB_->SetHostNode(childNodeB_);
    childB_->SetSelectionText(TEST_SELECTION_TEXT);

    detachedNode_ = FrameNode::CreateFrameNode(DETACHED_TAG, TEST_DETACHED_NODE_ID, AceType::MakeRefPtr<Pattern>());
    detachedNode_->SetSelectionContainerId(TEST_CONTAINER_ID);
    detachedChild_ = AceType::MakeRefPtr<RecordingSelectionChild>();
    detachedChild_->SetHostNode(detachedNode_);

    auto context = containerNode_->GetContext();
    ASSERT_NE(context, nullptr);
    auto selectOverlayManager = context->GetSelectOverlayManager();
    ASSERT_NE(selectOverlayManager, nullptr);
    containerManager_ = selectOverlayManager->GetSelectionContainerManager();
    ASSERT_NE(containerManager_, nullptr);
}

void SelectContentOverlayContainerTest::TearDown()
{
    if (containerManager_) {
        containerManager_->UnregisterSelectionContainer(TEST_CONTAINER_ID);
    }
    containerNode_ = nullptr;
    container_ = nullptr;
    childNodeA_ = nullptr;
    childNodeB_ = nullptr;
    childA_ = nullptr;
    childB_ = nullptr;
    detachedNode_ = nullptr;
    detachedChild_ = nullptr;
    containerManager_ = nullptr;
}

/**
 * @tc.name: SelectionChildOverlayQueriesRouteToAttachedContainer
 * @tc.desc: Test SelectionContainerChild overlay queries with attached container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildOverlayQueriesRouteToAttachedContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query overlay states with the container attached to the child.
     */
    childA_->SetSelectionContainer(container_);

    /**
     * @tc.expected: every query returns the value configured on the attached container.
     */
    EXPECT_TRUE(childA_->IsUsingMouse());
    EXPECT_TRUE(childA_->SelectOverlayIsOn());
    EXPECT_TRUE(childA_->IsCurrentMenuVisibile());
    EXPECT_TRUE(childA_->IsSelectedBindSelectionMenu());
    EXPECT_EQ(childA_->GetContainerCopyOption().value_or(CopyOptions::None), CopyOptions::Local);
    EXPECT_FALSE(childA_->GetContainerEnableHapticFeedback().value());
    EXPECT_TRUE(childA_->GetContainerSelectedBackgroundColor().has_value());
}

/**
 * @tc.name: SelectionChildOverlayQueriesFallBackWithoutContainer
 * @tc.desc: Test SelectionContainerChild overlay queries without attached container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildOverlayQueriesFallBackWithoutContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query overlay states from a child whose host node has no container id.
     */
    EXPECT_FALSE(childB_->IsUsingMouse());
    EXPECT_FALSE(childB_->SelectOverlayIsOn());
    EXPECT_FALSE(childB_->IsCurrentMenuVisibile());
    EXPECT_FALSE(childB_->IsShowMouseMenu());
    EXPECT_FALSE(childB_->GetIsHandleDragging());
    EXPECT_FALSE(childB_->IsSelectedBindSelectionMenu());
    EXPECT_FALSE(childB_->HasSelection());
    EXPECT_FALSE(childB_->BetweenContainerSelectedPosition(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y)));

    /**
     * @tc.expected: property queries fall back to their default values.
     */
    EXPECT_EQ(childB_->GetContainerCopyOption().value_or(CopyOptions::None), CopyOptions::InApp);
    EXPECT_TRUE(childB_->GetContainerEnableHapticFeedback().value_or(false));
    EXPECT_FALSE(childB_->GetContainerSelectedBackgroundColor().has_value());
}

/**
 * @tc.name: SelectionChildOverlayActionsRouteToAttachedContainer
 * @tc.desc: Test SelectionContainerChild overlay actions with attached container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildOverlayActionsRouteToAttachedContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Trigger overlay actions with the container attached to the child.
     */
    childA_->SetSelectionContainer(container_);
    OverlayRequest request;
    request.animation = true;
    childA_->CloseSelectOverlay(true, CloseReason::CLOSE_REASON_NORMAL);
    childA_->DisableMenu();
    childA_->UpdateAISelectMenu();
    childA_->SwitchToOverlayMode();
    childA_->ToggleMenu();
    childA_->HideMenu(true, true);
    childA_->UpdateHandleColor();
    childA_->UpdateAllHandlesOffset();
    childA_->UpdateViewPort();
    childA_->MarkOverlayDirty();
    childA_->StopMouseSelectionTracking(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    childA_->UpdateMenuOnWindowSizeChanged(WindowSizeChangeReason::RESIZE);
    childA_->ProcessOverlay(request);
    childA_->SetMouseMenuOffset(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    childA_->SetSelectionHoldCallback();

    /**
     * @tc.expected: each action is delivered to the attached container exactly once.
     */
    EXPECT_EQ(container_->closeCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->disableMenuCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->aiMenuCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->switchModeCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->toggleMenuCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->hideMenuCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->handleColorCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->mouseMenuOffsetCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->holdCallbackCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->overlayCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_TRUE(container_->lastOverlay_.animation);
}

/**
 * @tc.name: SelectionChildOverlayActionsWithoutContainerAreSafe
 * @tc.desc: Test SelectionContainerChild overlay actions without attached container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildOverlayActionsWithoutContainerAreSafe, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Trigger the same overlay actions from a child without any container.
     */
    OverlayRequest request;
    EXPECT_NO_FATAL_FAILURE(childB_->CloseSelectOverlay(true, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_NO_FATAL_FAILURE(childB_->DisableMenu());
    EXPECT_NO_FATAL_FAILURE(childB_->UpdateAISelectMenu());
    EXPECT_NO_FATAL_FAILURE(childB_->SwitchToOverlayMode());
    EXPECT_NO_FATAL_FAILURE(childB_->ToggleMenu());
    EXPECT_NO_FATAL_FAILURE(childB_->HideMenu(true, true));
    EXPECT_NO_FATAL_FAILURE(childB_->UpdateHandleColor());
    EXPECT_NO_FATAL_FAILURE(childB_->UpdateAllHandlesOffset());
    EXPECT_NO_FATAL_FAILURE(childB_->UpdateViewPort());
    EXPECT_NO_FATAL_FAILURE(childB_->MarkOverlayDirty());
    EXPECT_NO_FATAL_FAILURE(childB_->StopMouseSelectionTracking(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_NO_FATAL_FAILURE(childB_->UpdateMenuOnWindowSizeChanged(WindowSizeChangeReason::RESIZE));
    EXPECT_NO_FATAL_FAILURE(childB_->ProcessOverlay(request));
    EXPECT_NO_FATAL_FAILURE(childB_->SetMouseMenuOffset(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_NO_FATAL_FAILURE(childB_->SetSelectionHoldCallback());

    /**
     * @tc.expected: the child keeps its own state untouched.
     */
    EXPECT_EQ(childB_->reportTextCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: SelectionChildSelectionEventsRouteToAttachedContainer
 * @tc.desc: Test SelectionContainerChild selection events with attached container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildSelectionEventsRouteToAttachedContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Start a session and drive every selection event through the attached container.
     */
    container_->RegisterChild(childA_);
    childA_->SetSelectionContainer(container_);
    EXPECT_TRUE(childA_->HandleSelectionStart(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(container_->IsSelectionSessionOwner(childA_));
    EXPECT_TRUE(childA_->HandleSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_TRUE(childA_->ProcessGestureSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_TRUE(childA_->ProcessGestureSelectionEnd(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_EQ(container_->overlayCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step2. Restart the session and finish with the mouse path.
     */
    EXPECT_TRUE(childA_->HandleSelectionStart(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(childA_->ProcessMouseLeftRelease(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_TRUE(childA_->HandleSelectionStart(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(childA_->ProcessMouseLeftSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_EQ(container_->trackEnableCount_, TEST_EXPECT_ONE_CALL);
    childA_->StopMouseSelectionTracking(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    EXPECT_TRUE(childA_->IsSelectionSessionOwner());
    EXPECT_TRUE(childA_->ExtendSelectionFromFixedAnchor(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
}

/**
 * @tc.name: SelectionChildSelectionEventsWithoutContainerIdReturnFalse
 * @tc.desc: Test SelectionContainerChild selection events without container id.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildSelectionEventsWithoutContainerIdReturnFalse, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Drive every selection event from a child whose host node has no container id.
     */
    EXPECT_FALSE(childB_->HandleSelectionStart(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_FALSE(childB_->HandleSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(childB_->ProcessGestureSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(childB_->ProcessGestureSelectionEnd(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(childB_->ProcessMouseLeftRelease(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(childB_->ProcessMouseLeftSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(childB_->ExtendSelectionFromFixedAnchor(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(childB_->IsSelectionSessionOwner());
}

/**
 * @tc.name: SelectionChildSelectionEventsWithoutHostNodeReturnFalse
 * @tc.desc: Test SelectionContainerChild selection events without host node.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildSelectionEventsWithoutHostNodeReturnFalse, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Drive selection events from a child that has no host node.
     */
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    EXPECT_FALSE(hostlessChild->HandleSelectionStart(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_FALSE(hostlessChild->HandleSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(hostlessChild->ProcessGestureSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(hostlessChild->ProcessGestureSelectionEnd(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(hostlessChild->ProcessMouseLeftRelease(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(hostlessChild->IsSelectionSessionOwner());
    EXPECT_FALSE(hostlessChild->ExtendSelectionFromFixedAnchor(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_NO_FATAL_FAILURE(hostlessChild->RegisterChild());
    EXPECT_NO_FATAL_FAILURE(hostlessChild->UnregisterChild());
    EXPECT_NO_FATAL_FAILURE(hostlessChild->MarkChildSortDirty());
    EXPECT_NO_FATAL_FAILURE(hostlessChild->FindNearestScrollable());
}

/**
 * @tc.name: SelectionChildSelectionEventsRouteThroughContainerManager
 * @tc.desc: Test SelectionContainerChild selection events through container manager.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildSelectionEventsRouteThroughContainerManager, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register the container in the manager and drive events without direct attachment.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    container_->RegisterChild(childA_);
    EXPECT_TRUE(childA_->HandleSelectionStart(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(childA_->HandleSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_TRUE(childA_->ProcessGestureSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_TRUE(childA_->ProcessGestureSelectionEnd(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_TRUE(childA_->IsSelectionSessionOwner());
    EXPECT_TRUE(childA_->HandleSelectionStart(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(childA_->ProcessMouseLeftRelease(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(childA_->ProcessMouseLeftRelease(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));

    /**
     * @tc.steps: step2. Point the node to an id without a registered container.
     */
    childA_->GetHostNode()->SetSelectionContainerId(TEST_UNKNOWN_ID);
    EXPECT_FALSE(childA_->HandleSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(childA_->ProcessGestureSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    childA_->GetHostNode()->SetSelectionContainerId(TEST_CONTAINER_ID);
}

/**
 * @tc.name: SelectionChildSelectionEventsWithoutRegisteredContainer
 * @tc.desc: Test SelectionContainerChild selection events without registered container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildSelectionEventsWithoutRegisteredContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Drive gesture events whose id resolves to no registered container.
     */
    EXPECT_FALSE(detachedChild_->HandleSelectionStart(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y),
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_FALSE(detachedChild_->ProcessGestureSelectionUpdate(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(detachedChild_->ProcessGestureSelectionEnd(Offset(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y),
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(detachedChild_->IsSelectionSessionOwner());
}

/**
 * @tc.name: SelectionChildRegisterAndUnregisterAcrossContainerStates
 * @tc.desc: Test SelectionContainerChild RegisterChild and UnregisterChild branch paths.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildRegisterAndUnregisterAcrossContainerStates, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register the container in the manager, then register the child.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    childA_->RegisterChild();
    EXPECT_EQ(childA_->GetSelectionContainer(), container_);
    EXPECT_EQ(container_->GetChildList().size(), static_cast<size_t>(TEST_EXPECT_ONE_CALL));

    /**
     * @tc.steps: step2. Register from a node without container id and from a child without host node.
     */
    childB_->RegisterChild();
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    EXPECT_NO_FATAL_FAILURE(hostlessChild->RegisterChild());
    EXPECT_EQ(container_->GetChildList().size(), static_cast<size_t>(TEST_EXPECT_ONE_CALL));

    /**
     * @tc.steps: step3. Unregister the child through the manager path.
     */
    childA_->UnregisterChild();
    EXPECT_EQ(childA_->GetSelectionContainer(), nullptr);
    EXPECT_TRUE(container_->GetChildList().empty());
    EXPECT_NO_FATAL_FAILURE(childB_->UnregisterChild());
    EXPECT_NO_FATAL_FAILURE(detachedChild_->UnregisterChild());
}

/**
 * @tc.name: SelectionChildMarkChildSortDirtyAcrossContainerStates
 * @tc.desc: Test SelectionContainerChild MarkChildSortDirty branch paths.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildMarkChildSortDirtyAcrossContainerStates, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Mark sort dirty with attached container, without id, and without host node.
     */
    childA_->SetSelectionContainer(container_);
    EXPECT_NO_FATAL_FAILURE(childA_->MarkChildSortDirty());
    EXPECT_NO_FATAL_FAILURE(childB_->MarkChildSortDirty());
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    EXPECT_NO_FATAL_FAILURE(hostlessChild->MarkChildSortDirty());

    /**
     * @tc.steps: step2. Mark sort dirty through the manager after registering the container.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    childA_->SetSelectionText(TEST_SELECTION_TEXT);
    EXPECT_NO_FATAL_FAILURE(container_->RegisterChild(childA_));
    EXPECT_NO_FATAL_FAILURE(detachedChild_->MarkChildSortDirty());
}

/**
 * @tc.name: SelectionChildNotifyCallbacksRouteToAttachedContainer
 * @tc.desc: Test SelectionContainerChild notify callbacks with attached container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildNotifyCallbacksRouteToAttachedContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Notify selection changes through the attached container.
     */
    childA_->SetSelectionContainer(container_);
    childA_->NotifySelectionChanged(TEST_SELECTION_TEXT);
    childA_->NotifyResponseTypeChanged(TextResponseType::LONG_PRESS);
    childA_->NotifySourceTypeChanged(SourceType::TOUCH);
    childA_->NotifySelectedTypeSave();
    childA_->SyncShiftFlagToContainer(true);

    /**
     * @tc.expected: every notification reaches the attached container and the shift flag is synced.
     */
    EXPECT_EQ(container_->rangeChangedCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->lastSelectedTextCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->responseTypeCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->sourceTypeCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->typeSaveCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_TRUE(childA_->IsContainerShiftFlagSet());
    childA_->SyncShiftFlagToContainer(false);
    EXPECT_FALSE(childA_->IsContainerShiftFlagSet());

    /**
     * @tc.steps: step2. Notify through the node lookup path without direct attachment.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    detachedChild_->NotifySelectionChanged(TEST_SELECTION_TEXT);
    detachedChild_->NotifyResponseTypeChanged(TextResponseType::LONG_PRESS);
    detachedChild_->NotifySourceTypeChanged(SourceType::TOUCH);
    detachedChild_->NotifySelectedTypeSave();
    EXPECT_EQ(container_->rangeChangedCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->responseTypeCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->sourceTypeCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->typeSaveCount_, TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: SelectionChildSpanTypeNotificationDeduplicates
 * @tc.desc: Test SelectionContainerChild NotifyContainerSelectionSpanTypeChanged dedupe branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildSpanTypeNotificationDeduplicates, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Report the same summary twice with the container attached.
     */
    ChildSelectionSummary summary;
    summary.contributes = true;
    summary.type = TextSpanType::TEXT;
    childA_->SetSelectionContainer(container_);
    childA_->NotifyContainerSelectionSpanTypeChanged(summary);
    EXPECT_EQ(container_->spanChangedCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->lastSpanChildId_, TEST_CHILD_NODE_ID_A);
    childA_->NotifyContainerSelectionSpanTypeChanged(summary);

    /**
     * @tc.expected: the identical summary is deduplicated.
     */
    EXPECT_EQ(container_->spanChangedCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step2. Report a summary that no longer contributes.
     */
    ChildSelectionSummary cleared;
    cleared.contributes = false;
    childA_->NotifyContainerSelectionSpanTypeChanged(cleared);
    EXPECT_EQ(container_->spanChangedCount_, TEST_EXPECT_TWO_CALLS);
    childB_->NotifyContainerSelectionSpanTypeChanged(summary);
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    EXPECT_NO_FATAL_FAILURE(hostlessChild->NotifyContainerSelectionSpanTypeChanged(summary));
}

/**
 * @tc.name: SelectionChildInputEventQueriesRouteToAttachedContainer
 * @tc.desc: Test SelectionContainerChild input event queries with attached container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildInputEventQueriesRouteToAttachedContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Ask whether the given events hit a handle.
     */
    GestureEvent gestureEvent;
    TouchEventInfo touchEvent("");
    childA_->SetSelectionContainer(container_);
    EXPECT_FALSE(childA_->IsClickAtHandle(gestureEvent));
    EXPECT_FALSE(childA_->IsTouchAtHandle(touchEvent));

    /**
     * @tc.steps: step2. Ask the same without any container bound.
     */
    EXPECT_FALSE(childB_->IsClickAtHandle(gestureEvent));
    EXPECT_FALSE(childB_->IsTouchAtHandle(touchEvent));
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    EXPECT_FALSE(hostlessChild->IsClickAtHandle(gestureEvent));
    EXPECT_FALSE(hostlessChild->IsTouchAtHandle(touchEvent));
}

/**
 * @tc.name: SelectionChildScrollQueriesRouteToAttachedContainer
 * @tc.desc: Test SelectionContainerChild scroll queries with attached container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildScrollQueriesRouteToAttachedContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query scroll state and trigger the parent scroll through the container.
     */
    childA_->SetSelectionContainer(container_);
    EXPECT_FALSE(childA_->IsTriggerParentToScroll());
    EXPECT_FALSE(childA_->HasScrollableParent());
    childA_->TriggerScrollableParentToScroll(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y), false);
    EXPECT_EQ(container_->scrollTriggerCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_NO_FATAL_FAILURE(childA_->FindNearestScrollable());

    /**
     * @tc.steps: step2. Query the same without any container bound.
     */
    EXPECT_FALSE(childB_->IsTriggerParentToScroll());
    EXPECT_FALSE(childB_->HasScrollableParent());
    EXPECT_NO_FATAL_FAILURE(childB_->TriggerScrollableParentToScroll(
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y), false));
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    EXPECT_NO_FATAL_FAILURE(hostlessChild->FindNearestScrollable());
}

/**
 * @tc.name: SelectionChildSelectionActionsRouteToAttachedContainer
 * @tc.desc: Test SelectionContainerChild selection actions with attached container.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionChildSelectionActionsRouteToAttachedContainer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Reset the selection and record the child through the attached container.
     */
    container_->RegisterChild(childA_);
    childA_->SetSelectionContainer(container_);
    childA_->ResetAllSelection();
    EXPECT_EQ(childA_->lastSelectStart_, TEST_SELECT_NONE);
    EXPECT_EQ(childA_->reportTextCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->rangeChangedCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->GetSelectionStartChild(), nullptr);

    /**
     * @tc.steps: step2. Record the child as selected and trigger menu actions.
     */
    childA_->RecordSelectedChild();
    EXPECT_EQ(container_->GetSelectionStartChild(), childA_);
    EXPECT_EQ(container_->GetSelectionEndChild(), childA_);
    childA_->HandleOnCopy();
    childA_->HandleOnCopyFromAI();
    childA_->HandleOnSelectAll();
    EXPECT_EQ(container_->copyCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->copyAiCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->selectAllCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step3. Run the same actions without any container bound.
     */
    EXPECT_NO_FATAL_FAILURE(childB_->ResetAllSelection());
    EXPECT_NO_FATAL_FAILURE(childB_->RecordSelectedChild());
    EXPECT_NO_FATAL_FAILURE(childB_->HandleOnCopy());
    EXPECT_NO_FATAL_FAILURE(childB_->HandleOnCopyFromAI());
    EXPECT_NO_FATAL_FAILURE(childB_->HandleOnSelectAll());
}

/**
 * @tc.name: SelectionContainerRegisterChildRejectsInvalidInput
 * @tc.desc: Test SelectionContainer RegisterChild guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerRegisterChildRejectsInvalidInput, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register a null child and a child without host node.
     */
    EXPECT_NO_FATAL_FAILURE(container_->RegisterChild(nullptr));
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    container_->RegisterChild(hostlessChild);
    EXPECT_TRUE(container_->GetChildList().empty());

    /**
     * @tc.steps: step2. Register a valid child twice and sweep an expired entry.
     */
    container_->RegisterChild(childA_);
    EXPECT_EQ(container_->GetChildList().size(), static_cast<size_t>(TEST_EXPECT_ONE_CALL));
    container_->RegisterChild(childA_);
    EXPECT_EQ(container_->GetChildList().size(), static_cast<size_t>(TEST_EXPECT_ONE_CALL));
    container_->registeredChildList_.emplace_back();
    container_->RegisterChild(childB_);
    EXPECT_EQ(container_->GetChildList().size(), static_cast<size_t>(TEST_EXPECT_TWO_CALLS));
}

/**
 * @tc.name: SelectionContainerUnregisterChildResetsSessionAnchors
 * @tc.desc: Test SelectionContainer UnregisterChild session anchor branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerUnregisterChildResetsSessionAnchors, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build a session that spans both children.
     */
    container_->RegisterChild(childA_);
    container_->RegisterChild(childB_);
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    EXPECT_EQ(container_->GetSelectionStartChild(), childA_);
    EXPECT_EQ(container_->GetSelectionEndChild(), childB_);

    /**
     * @tc.steps: step2. Unregister the start child, which also owns the fixed anchor.
     */
    container_->UnregisterChild(TEST_CHILD_NODE_ID_A);
    EXPECT_EQ(container_->GetSelectionStartChild(), nullptr);
    EXPECT_FALSE(container_->IsSelectionSessionOwner(childA_));
    EXPECT_EQ(container_->GetChildList().size(), static_cast<size_t>(TEST_EXPECT_ONE_CALL));

    /**
     * @tc.steps: step3. Unregister the end child, which also owns the moving anchor.
     */
    container_->UnregisterChild(TEST_CHILD_NODE_ID_B);
    EXPECT_EQ(container_->GetSelectionMovingChild(), nullptr);
    EXPECT_TRUE(container_->GetChildList().empty());

    /**
     * @tc.steps: step4. Unregister unknown ids and sweep expired entries.
     */
    container_->RegisterChild(childB_);
    container_->registeredChildList_.emplace_back();
    container_->UnregisterChild(TEST_UNKNOWN_ID);
    EXPECT_EQ(container_->GetChildList().size(), static_cast<size_t>(TEST_EXPECT_ONE_CALL));
}

/**
 * @tc.name: SelectionContainerHandleSelectionStartGuards
 * @tc.desc: Test SelectionContainer HandleSelectionStart guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerHandleSelectionStartGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Start from an event without child, without host node, and without container node.
     */
    SelectionStartEventInfo noChild;
    EXPECT_FALSE(container_->HandleSelectionStart(noChild));
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    SelectionStartEventInfo hostlessInfo;
    hostlessInfo.child = hostlessChild;
    hostlessInfo.localPoint = OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y);
    hostlessInfo.startIndex = TEST_FIXED_START_INDEX;
    hostlessInfo.endIndex = TEST_FIXED_END_INDEX;
    EXPECT_FALSE(container_->HandleSelectionStart(hostlessInfo));
    auto orphanContainer = AceType::MakeRefPtr<RecordingSelectionContainer>();
    SelectionStartEventInfo info;
    info.child = childA_;
    info.localPoint = OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y);
    info.startIndex = TEST_FIXED_START_INDEX;
    info.endIndex = TEST_FIXED_END_INDEX;
    EXPECT_FALSE(orphanContainer->HandleSelectionStart(info));

    /**
     * @tc.steps: step2. Start with null start child, then with hosted and hostless children.
     */
    EXPECT_FALSE(container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), nullptr,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(container_->IsSelectionSessionOwner(childA_));
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), hostlessChild,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(container_->IsSelectionSessionOwner(hostlessChild));
}

/**
 * @tc.name: SelectionContainerHandleSelectionUpdateSelectsInRange
 * @tc.desc: Test SelectionContainer HandleSelectionUpdate in-range selection branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerHandleSelectionUpdateSelectsInRange, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Anchor the session and move inside the child.
     */
    container_->RegisterChild(childA_);
    EXPECT_TRUE(container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX));
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));

    /**
     * @tc.expected: the fixed index is paired with the moving index and the change vibrates once.
     */
    EXPECT_EQ(childA_->lastSelectStart_, TEST_FIXED_START_INDEX);
    EXPECT_EQ(childA_->lastSelectEnd_, TEST_BY_POINTS_START_INDEX);
    EXPECT_EQ(childA_->vibratorCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->GetSelectionStartChild(), childA_);
    EXPECT_EQ(childA_->handleInfoCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->rangeChangedCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: SelectionContainerHandleSelectionUpdateClampsPartialRange
 * @tc.desc: Test SelectionContainer HandleSelectionUpdate clamping branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerHandleSelectionUpdateClampsPartialRange, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Move below the child while the anchor stays inside.
     */
    container_->RegisterChild(childA_);
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_INNER_X, TEST_POINT_BELOW_Y));
    EXPECT_TRUE(childA_->lastByPointsSecond_ == OffsetF(TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_FIXED_START_INDEX);

    /**
     * @tc.steps: step2. Anchor beyond the right edge and move below the child.
     */
    container_->HandleSelectionStart(OffsetF(TEST_POINT_RIGHT_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_RIGHT_X, TEST_POINT_BELOW_Y));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_SELECT_NONE);

    /**
     * @tc.steps: step3. Anchor above the child and move below it so the child is fully covered.
     */
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_ABOVE_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_INNER_X, TEST_POINT_BELOW_Y));
    EXPECT_TRUE(childA_->lastByPointsFirst_ == OffsetF(TEST_GEOMETRY_ZERO, TEST_GEOMETRY_ZERO));
    EXPECT_TRUE(childA_->lastByPointsSecond_ == OffsetF(TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_BY_POINTS_START_INDEX);
}

/**
 * @tc.name: SelectionContainerHandleSelectionUpdateClearsOutOfRange
 * @tc.desc: Test SelectionContainer HandleSelectionUpdate out-of-range branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerHandleSelectionUpdateClearsOutOfRange, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Anchor below the child and move back inside, which swaps the boundary points.
     */
    container_->RegisterChild(childA_);
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_BELOW_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y)));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_BY_POINTS_START_INDEX);
    EXPECT_EQ(childA_->lastSelectEnd_, TEST_BY_POINTS_END_INDEX);

    /**
     * @tc.steps: step2. Keep both points above the child.
     */
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_ABOVE_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_INNER_X, TEST_POINT_FURTHER_Y));
    EXPECT_EQ(childA_->lastSelectStart_, TEST_SELECT_NONE);
}

/**
 * @tc.name: SelectionContainerHandleSelectionUpdateSwapsBoundaryPoints
 * @tc.desc: Test SelectionContainer HandleSelectionUpdate swap decision branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerHandleSelectionUpdateSwapsBoundaryPoints, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Anchor on the right and move left with nearly equal heights.
     */
    container_->RegisterChild(childA_);
    container_->HandleSelectionStart(OffsetF(TEST_POINT_RIGHT_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_INNER_X, TEST_POINT_NEAR_Y)));

    /**
     * @tc.expected: the close heights fall back to the x comparison and the points swap.
     */
    EXPECT_FLOAT_EQ(childA_->lastByPointsFirst_.GetX(), TEST_POINT_INNER_X);
    EXPECT_FLOAT_EQ(childA_->lastByPointsFirst_.GetY(), TEST_POINT_NEAR_Y);
}

/**
 * @tc.name: SelectionContainerHandleSelectionUpdateSkipsUnselectableChild
 * @tc.desc: Test SelectionContainer HandleSelectionUpdate skip branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerHandleSelectionUpdateSkipsUnselectableChild,
    TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register selectable, unselectable, and empty children, settle the
     *               sort result, then append a hostless text child directly.
     */
    auto emptyNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_CHILD_NODE_ID_C, AceType::MakeRefPtr<Pattern>());
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    geometryNode->SetFrameSize(SizeF(TEST_CHILD_WIDTH, TEST_CHILD_HEIGHT));
    emptyNode->SetGeometryNode(geometryNode);
    auto emptyChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    emptyChild->SetHostNode(emptyNode);
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    hostlessChild->SetSelectionText(TEST_SELECTION_TEXT);
    container_->RegisterChild(childA_);
    container_->RegisterChild(childB_);
    container_->RegisterChild(emptyChild);
    EXPECT_EQ(container_->GetChildList().size(), static_cast<size_t>(TEST_EXPECT_THREE_CALLS));
    container_->registeredChildList_.push_back(hostlessChild);
    childB_->canSelect_ = false;

    /**
     * @tc.steps: step2. Move across all children.
     */
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    EXPECT_TRUE(container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));

    /**
     * @tc.expected: the unselectable child is cleared, the empty child is skipped, the hostless child reports text.
     */
    EXPECT_EQ(childB_->lastSelectStart_, TEST_SELECT_NONE);
    EXPECT_EQ(emptyChild->handleInfoCount_, TEST_EXPECT_ZERO_CALL);
    EXPECT_EQ(childA_->handleInfoCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->GetSelectionStartChild(), childA_);
    EXPECT_EQ(container_->GetSelectionEndChild(), hostlessChild);
    EXPECT_EQ(container_->lastSelectedTextCount_, TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: SelectionContainerProcessSelectionEndShowsOverlayWhenSelectable
 * @tc.desc: Test SelectionContainer ProcessSelectionEndCommon overlay branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerProcessSelectionEndShowsOverlayWhenSelectable,
    TestSize.Level1)
{
    /**
     * @tc.steps: step1. End a selection without any started session.
     */
    SelectionEndEventInfo endInfo;
    endInfo.child = childA_;
    EXPECT_FALSE(container_->ProcessMouseLeftRelease(endInfo));

    /**
     * @tc.steps: step2. End a gesture session of a selectable child.
     */
    container_->RegisterChild(childA_);
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    EXPECT_TRUE(container_->ProcessGestureSelectionEnd(endInfo, OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_EQ(container_->saveOldTypeCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->overlayCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_TRUE(container_->lastOverlay_.animation);

    /**
     * @tc.steps: step3. End a mouse session of the same child.
     */
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    EXPECT_TRUE(container_->ProcessMouseLeftRelease(endInfo));
    EXPECT_EQ(container_->overlayCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step4. End a session whose child has no selectable text.
     */
    childA_->hasSelectableText_ = false;
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    EXPECT_TRUE(container_->ProcessMouseLeftRelease(endInfo));
    EXPECT_EQ(container_->saveOldTypeCount_, TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: SelectionContainerProcessSelectionEndWithOrphanAnchors
 * @tc.desc: Test SelectionContainer ProcessSelectionEndCommon orphan anchor branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerProcessSelectionEndWithOrphanAnchors, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Select both children, then drop the start anchor before the release.
     */
    SelectionEndEventInfo endInfo;
    endInfo.child = childA_;
    container_->RegisterChild(childA_);
    container_->RegisterChild(childB_);
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    container_->selectionStartChild_.Reset();
    EXPECT_TRUE(container_->ProcessMouseLeftRelease(endInfo));
    EXPECT_EQ(container_->GetSelectionStartChild(), childB_);

    /**
     * @tc.steps: step2. Drop the end anchor before the release.
     */
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    container_->selectionEndChild_.Reset();
    EXPECT_TRUE(container_->ProcessMouseLeftRelease(endInfo));
    EXPECT_EQ(container_->GetSelectionEndChild(), childA_);

    /**
     * @tc.steps: step3. Release with both anchors missing so the fixed child anchors the end.
     */
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    EXPECT_TRUE(container_->ProcessMouseLeftRelease(endInfo));
    EXPECT_EQ(container_->GetSelectionStartChild(), childA_);
    EXPECT_EQ(container_->GetSelectionEndChild(), childA_);
}

/**
 * @tc.name: SelectionContainerPointUpdatesThroughGestureRecognizer
 * @tc.desc: Test SelectionContainer point-based update branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerPointUpdatesThroughGestureRecognizer, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Drive gesture and mouse point updates on a hosted container.
     */
    container_->RegisterChild(childA_);
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    SelectionEndEventInfo endInfo;
    endInfo.child = childA_;
    endInfo.localPoint = OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y);
    EXPECT_TRUE(container_->ProcessGestureSelectionUpdate(endInfo, OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_TRUE(container_->ProcessMouseLeftSelectionUpdate(endInfo, OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_EQ(container_->trackEnableCount_, TEST_EXPECT_ONE_CALL);
    container_->StopMouseSelectionTracking(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    EXPECT_EQ(container_->trackStopCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->scrollTriggerCount_, TEST_EXPECT_THREE_CALLS);

    /**
     * @tc.steps: step2. Drive the same updates on a container without host node.
     */
    auto orphanContainer = AceType::MakeRefPtr<RecordingSelectionContainer>();
    EXPECT_FALSE(orphanContainer->ProcessGestureSelectionUpdate(endInfo,
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_FALSE(orphanContainer->ProcessMouseLeftSelectionUpdate(endInfo,
        OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_NO_FATAL_FAILURE(orphanContainer->StopMouseSelectionTracking(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
}

/**
 * @tc.name: SelectionContainerExtendSelectionFromFixedAnchorGuards
 * @tc.desc: Test SelectionContainer ExtendSelectionFromFixedAnchor guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerExtendSelectionFromFixedAnchorGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Extend without any fixed child.
     */
    SelectionEndEventInfo endInfo;
    endInfo.child = childA_;
    EXPECT_FALSE(container_->ExtendSelectionFromFixedAnchor(endInfo));

    /**
     * @tc.steps: step2. Extend with a fixed child but without a fixed index.
     */
    container_->RegisterChild(childA_);
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_SELECT_NONE, TEST_SELECT_NONE);
    EXPECT_FALSE(container_->ExtendSelectionFromFixedAnchor(endInfo));

    /**
     * @tc.steps: step3. Extend with a valid fixed anchor.
     */
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    EXPECT_TRUE(container_->ExtendSelectionFromFixedAnchor(endInfo));
}

/**
 * @tc.name: SelectionContainerProcessHandleMoveSelectionEndReports
 * @tc.desc: Test SelectionContainer ProcessHandleMoveSelectionEnd branch paths.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerProcessHandleMoveSelectionEndReports, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Finish a handle move without a started session.
     */
    EXPECT_FALSE(container_->ProcessHandleMoveSelectionEnd(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));

    /**
     * @tc.steps: step2. Finish a handle move across two selected children.
     */
    container_->RegisterChild(childA_);
    container_->RegisterChild(childB_);
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->HandleSelectionUpdate(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y));
    EXPECT_TRUE(container_->ProcessHandleMoveSelectionEnd(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
    EXPECT_EQ(childA_->handleInfoCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(childB_->handleInfoCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(childA_->reportTextCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(childB_->reportTextCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step3. Restart a session and drop both anchors before the release.
     */
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childA_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->selectionStartChild_.Reset();
    container_->selectionEndChild_.Reset();
    EXPECT_FALSE(container_->ProcessHandleMoveSelectionEnd(OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y)));
}

/**
 * @tc.name: SelectionContainerResetAllSelectionClearsChildren
 * @tc.desc: Test SelectionContainer ResetAllSelection branch paths.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerResetAllSelectionClearsChildren, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Reset with only an empty-text child registered.
     */
    container_->RegisterChild(childB_);
    childB_->SetSelectionText(u"");
    container_->HandleSelectionStart(OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y), childB_,
        TEST_FIXED_START_INDEX, TEST_FIXED_END_INDEX);
    container_->ResetAllSelection();
    EXPECT_EQ(container_->rangeChangedCount_, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step2. Reset with an additional child that owns selected text.
     */
    container_->RegisterChild(childA_);
    container_->ResetAllSelection();
    EXPECT_EQ(childA_->lastSelectStart_, TEST_SELECT_NONE);
    EXPECT_EQ(childB_->lastSelectStart_, TEST_SELECT_NONE);
    EXPECT_EQ(childA_->reportTextCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(childB_->reportTextCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(container_->rangeChangedCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->GetSelectionStartChild(), nullptr);
}

/**
 * @tc.name: SelectionContainerCollectAndReportSelection
 * @tc.desc: Test SelectionContainer CollectAndNotifySelectionChange and ReportSelectionText.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerCollectAndReportSelection, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register a text child, then settle the sort result before
     *               appending an expired entry and a hostless text child directly.
     */
    childA_->SetSelectionText(TEST_SELECTION_TEXT);
    container_->RegisterChild(childA_);
    EXPECT_EQ(container_->GetChildList().size(), static_cast<size_t>(TEST_EXPECT_ONE_CALL));
    container_->registeredChildList_.emplace_back();
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    hostlessChild->SetSelectionText(TEST_SELECTION_TEXT);
    container_->registeredChildList_.push_back(hostlessChild);

    /**
     * @tc.steps: step2. Collect the selection change and report the selection text.
     */
    container_->CollectAndNotifySelectionChange();
    EXPECT_EQ(container_->rangeChangedCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(container_->lastSelectedTextCount_, TEST_EXPECT_TWO_CALLS);
    container_->ReportSelectionText();
    EXPECT_EQ(childA_->reportTextCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_NO_FATAL_FAILURE(container_->RecordSelectedChild(nullptr));
    EXPECT_EQ(container_->GetSelectionStartChild(), nullptr);

    /**
     * @tc.steps: step3. Push a property update to every registered child.
     */
    container_->NotifyRegisteredChildrenPropertyUpdate(TEST_PROPERTY_FLAGS);
    EXPECT_EQ(childA_->propertyFlags_, TEST_PROPERTY_FLAGS);
}

/**
 * @tc.name: SelectionContainerSelectionQueriesAcrossChildren
 * @tc.desc: Test SelectionContainer IsSelectAll and HasSelectableText branch paths.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerSelectionQueriesAcrossChildren, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query with children that have no selectable text.
     */
    childA_->hasSelectableText_ = false;
    childB_->hasSelectableText_ = false;
    container_->RegisterChild(childA_);
    container_->RegisterChild(childB_);
    EXPECT_FALSE(container_->IsSelectAll());
    EXPECT_FALSE(container_->HasSelectableText());

    /**
     * @tc.steps: step2. Query with a mix of selectable children.
     */
    childA_->hasSelectableText_ = true;
    childA_->isSelectAll_ = false;
    childB_->hasSelectableText_ = true;
    childB_->isSelectAll_ = true;
    EXPECT_FALSE(container_->IsSelectAll());
    EXPECT_TRUE(container_->HasSelectableText());
    childA_->isSelectAll_ = true;
    EXPECT_TRUE(container_->IsSelectAll());

    /**
     * @tc.steps: step3. Query the selected position across children.
     */
    childB_->betweenSelected_ = true;
    EXPECT_TRUE(container_->BetweenSelectedPosition(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y)));
    childB_->betweenSelected_ = false;
    EXPECT_FALSE(container_->BetweenSelectedPosition(Offset(TEST_POINT_INNER_X, TEST_POINT_INNER_Y)));
}

/**
 * @tc.name: SelectionContainerSortHelpersGuardInvalidInput
 * @tc.desc: Test SelectionContainer sort and boundary helper guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerSortHelpersGuardInvalidInput, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Refresh the sort result on an empty container.
     */
    EXPECT_TRUE(container_->GetChildList().empty());

    /**
     * @tc.steps: step2. Sort with a hostless child, an expired entry, and a hosted child.
     */
    auto hostlessChild = AceType::MakeRefPtr<RecordingSelectionChild>();
    container_->registeredChildList_.push_back(hostlessChild);
    container_->registeredChildList_.emplace_back();
    container_->RegisterChild(childA_);
    EXPECT_EQ(container_->GetChildList().size(), static_cast<size_t>(TEST_EXPECT_ONE_CALL));

    /**
     * @tc.steps: step3. Update the moving child and the boundary child.
     */
    EXPECT_NO_FATAL_FAILURE(container_->UpdateSelectionMovingChild(nullptr));
    container_->UpdateSelectionMovingChild(childA_);
    container_->UpdateSelectionMovingChild(childA_);
    EXPECT_EQ(container_->movingChangedCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_NO_FATAL_FAILURE(container_->UpdateSelectionBoundaryChild(nullptr));
    EXPECT_EQ(container_->GetSelectionStartChild(), nullptr);
    container_->UpdateSelectionBoundaryChild(childA_);
    EXPECT_EQ(container_->GetSelectionStartChild(), childA_);

    /**
     * @tc.steps: step4. Sort boundary children with missing anchors and coincident ones.
     */
    EXPECT_NO_FATAL_FAILURE(container_->SortSelectionBoundaryChildren(nullptr));
    EXPECT_NO_FATAL_FAILURE(container_->SortSelectionBoundaryChildren(containerNode_));
    container_->selectionStartChild_ = hostlessChild;
    EXPECT_NO_FATAL_FAILURE(container_->SortSelectionBoundaryChildren(containerNode_));
    container_->UpdateSelectionBoundaryChild(childB_);
    container_->selectionEndChild_ = childA_;
    EXPECT_NO_FATAL_FAILURE(container_->SortSelectionBoundaryChildren(containerNode_));
    EXPECT_EQ(container_->GetSelectionStartChild(), childB_);
    EXPECT_EQ(container_->GetSelectionEndChild(), childA_);
}

/**
 * @tc.name: SelectionContainerManagerRegistersAndClearsContainers
 * @tc.desc: Test SelectionContainerManager container lifecycle branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerManagerRegistersAndClearsContainers, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register a null container, then the real container with a child.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, nullptr);
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    childA_->RegisterChild();
    EXPECT_EQ(childA_->GetSelectionContainer(), container_);

    /**
     * @tc.steps: step2. Unregister the container so the child is detached.
     */
    containerManager_->UnregisterSelectionContainer(TEST_CONTAINER_ID);
    EXPECT_EQ(childA_->GetSelectionContainer(), nullptr);

    /**
     * @tc.steps: step3. Register a container that expires before the next lookup.
     */
    auto tempContainer = AceType::MakeRefPtr<RecordingSelectionContainer>();
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, tempContainer);
    tempContainer = nullptr;
    EXPECT_EQ(containerManager_->GetSelectionContainer(TEST_CONTAINER_ID), nullptr);

    /**
     * @tc.steps: step4. Unregister a container that holds an expired child entry.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    container_->registeredChildList_.emplace_back();
    containerManager_->UnregisterSelectionContainer(TEST_CONTAINER_ID);
}

/**
 * @tc.name: SelectionContainerManagerRoutesSelectionEvents
 * @tc.desc: Test SelectionContainerManager selection event routing branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerManagerRoutesSelectionEvents, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Route events against an unknown container id.
     */
    SelectionStartEventInfo startInfo;
    startInfo.child = childA_;
    startInfo.localPoint = OffsetF(TEST_POINT_INNER_X, TEST_POINT_INNER_Y);
    startInfo.startIndex = TEST_FIXED_START_INDEX;
    startInfo.endIndex = TEST_FIXED_END_INDEX;
    SelectionEndEventInfo endInfo;
    endInfo.child = childA_;
    endInfo.localPoint = OffsetF(TEST_POINT_MOVE_X, TEST_POINT_MOVE_Y);
    EXPECT_FALSE(containerManager_->HandleSelectionStart(TEST_UNKNOWN_ID, startInfo));
    EXPECT_FALSE(containerManager_->HandleSelectionUpdate(TEST_UNKNOWN_ID, endInfo));
    EXPECT_FALSE(containerManager_->ProcessGestureSelectionEnd(TEST_UNKNOWN_ID, endInfo));
    EXPECT_FALSE(containerManager_->ProcessMouseLeftRelease(TEST_UNKNOWN_ID, endInfo));

    /**
     * @tc.steps: step2. Route events against the registered container.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    container_->RegisterChild(childA_);
    EXPECT_TRUE(containerManager_->HandleSelectionStart(TEST_CONTAINER_ID, startInfo));
    EXPECT_TRUE(container_->IsSelectionSessionOwner(childA_));
    EXPECT_TRUE(containerManager_->HandleSelectionUpdate(TEST_CONTAINER_ID, endInfo));
    EXPECT_TRUE(containerManager_->ProcessGestureSelectionEnd(TEST_CONTAINER_ID, endInfo));
}

/**
 * @tc.name: SelectionContainerManagerChildListLifecycle
 * @tc.desc: Test SelectionContainerManager child list operation branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayContainerTest, SelectionContainerManagerChildListLifecycle, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Operate the child list against an unknown container id.
     */
    EXPECT_NO_FATAL_FAILURE(containerManager_->RegisterChild(TEST_UNKNOWN_ID, childA_));
    EXPECT_TRUE(container_->GetChildList().empty());
    EXPECT_NO_FATAL_FAILURE(containerManager_->UnregisterChild(TEST_UNKNOWN_ID, TEST_CHILD_NODE_ID_A));
    EXPECT_TRUE(containerManager_->GetChildList(TEST_UNKNOWN_ID).empty());
    EXPECT_NO_FATAL_FAILURE(containerManager_->MarkChildSortDirty(TEST_UNKNOWN_ID));
    EXPECT_NO_FATAL_FAILURE(containerManager_->RefreshChildSortResult(TEST_UNKNOWN_ID));

    /**
     * @tc.steps: step2. Register the container and the child, then unregister by node id.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    childA_->RegisterChild();
    EXPECT_EQ(containerManager_->GetChildList(TEST_CONTAINER_ID).size(), static_cast<size_t>(TEST_EXPECT_ONE_CALL));
    container_->registeredChildList_.emplace_back();
    containerManager_->UnregisterChild(TEST_CONTAINER_ID, TEST_CHILD_NODE_ID_A);
    EXPECT_TRUE(containerManager_->GetChildList(TEST_CONTAINER_ID).empty());
    EXPECT_EQ(childA_->GetSelectionContainer(), nullptr);

    /**
     * @tc.steps: step3. Mark sort dirty and refresh on the registered container.
     */
    containerManager_->RegisterSelectionContainer(TEST_CONTAINER_ID, container_);
    EXPECT_NO_FATAL_FAILURE(containerManager_->MarkChildSortDirty(TEST_CONTAINER_ID));
    EXPECT_NO_FATAL_FAILURE(containerManager_->RefreshChildSortResult(TEST_CONTAINER_ID));
}
} // namespace OHOS::Ace::NG
