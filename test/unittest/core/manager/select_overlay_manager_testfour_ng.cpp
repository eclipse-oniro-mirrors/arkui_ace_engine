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

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "gtest/gtest.h"
#define private public
#define protected public

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/manager/post_event/post_event_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/manager/select_content_overlay/select_content_overlay_manager.h"
#include "core/components_ng/manager/select_content_overlay/selection_container.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_child.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_manager.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_ng/pattern/text/text_base.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/text_field/text_field_pattern.h"
#include "core/components_ng/property/property.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("root");
constexpr int32_t NODE_ID = 143;
} // namespace

class SelectOverlayManagerTestFourNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    RefPtr<SelectOverlayManager> selectOverlayManager_;
    RefPtr<SelectOverlayProxy> proxy_;
    RefPtr<FrameNode> root_;
    void Init();
};

void SelectOverlayManagerTestFourNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectOverlayManagerTestFourNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SelectOverlayManagerTestFourNg::Init()
{
    SelectOverlayInfo selectOverlayInfo;
    selectOverlayInfo.singleLineHeight = NODE_ID;
    root_ = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    selectOverlayManager_ = AceType::MakeRefPtr<SelectOverlayManager>(root_);
    ASSERT_NE(selectOverlayManager_, nullptr);
    proxy_ = selectOverlayManager_->CreateAndShowSelectOverlay(selectOverlayInfo, nullptr);
    ASSERT_NE(proxy_, nullptr);
}

// SelectionContainer / SelectionContainerChild are abstract (SelectionEntity subclasses).
// Concrete stubs override the pure virtuals so base methods in the target .cpp files can be
// exercised directly. Independent naming (StubContainerFour / StubChildFour) avoids ODR
// clashes with the testtwo / testthree stubs linked into the same suite. Counters on the
// stub container prove the container iteration / scroll-tracking arms were reached; stub
// children feed the iteration methods with controlled data. #define protected public (top)
// exposes protected members and protected helpers for assertion / precondition setup.
namespace {
class StubContainerFour : public SelectionContainer {
    DECLARE_ACE_TYPE(StubContainerFour, SelectionContainer);
public:
    StubContainerFour() = default;
    ~StubContainerFour() override = default;

    std::u16string GetSelectionText() override { return selectionText_; }
    RefPtr<FrameNode> GetHostNode() const override { return hostNode_; }
    void CloseSelectOverlay(bool, CloseReason) override {}
    void ProcessOverlay(const OverlayRequest&) override { ++processOverlayCount_; }
    void SwitchToOverlayMode() override {}
    void ToggleMenu() override {}
    void HideMenu(bool noAnimation, bool showSubMenu) override
    {
        ++hideMenuCount_;
        hideNoAnim_ = noAnimation;
        hideShowSub_ = showSubMenu;
    }
    void DisableMenu() override { ++disableMenuCount_; }
    void UpdateAISelectMenu() override { ++updateAiMenuCount_; }
    bool IsCurrentMenuVisibile() override
    {
        ++isCurrentMenuVisibleCount_;
        return isCurrentMenuVisibleRet_;
    }
    bool IsUsingMouse() override
    {
        ++isUsingMouseCount_;
        return isUsingMouseRet_;
    }
    void UpdateHandleColor() override { ++updateHandleColorCount_; }
    bool SelectOverlayIsOn() override
    {
        ++selectOverlayIsOnCount_;
        return selectOverlayIsOnRet_;
    }
    void HandleOnCopy() override { ++handleOnCopyCount_; }
    void HandleOnSelectAll() override { ++handleOnSelectAllCount_; }
    bool GetEnableHapticFeedback() const override { return enableHapticRet_; }
    CopyOptions GetCopyOption() const override { return copyOption_; }
    std::optional<Color> GetSelectedBackgroundColor() const override { return selectedBgColor_; }
    void SaveOldSelectedType() override { ++saveOldSelectedTypeCount_; }
    bool GetIsHandleDragging() override
    {
        ++getIsHandleDraggingCount_;
        return getIsHandleDraggingRet_;
    }
    void UpdateAllHandlesOffset() override { ++updateAllHandlesOffsetCount_; }
    void UpdateViewPort() override { ++updateViewPortCount_; }
    void MarkOverlayDirty() override { ++markOverlayDirtyCount_; }
    bool IsShowMouseMenu() override
    {
        ++isShowMouseMenuCount_;
        return isShowMouseMenuRet_;
    }
    void UpdateMenuOnWindowSizeChanged(WindowSizeChangeReason type) override
    {
        ++updateMenuOnSizeChangedCount_;
        lastSizeChangeReason_ = type;
    }
    void HandleOnCopyFromAI(const RefPtr<SelectionContainerChild>& child) override
    {
        ++handleOnCopyFromAiCount_;
        lastAiChild_ = child;
    }
    void OnChildResponseTypeChanged(TextResponseType responseType) override
    {
        ++onChildResponseTypeChangedCount_;
        lastResponseType_ = responseType;
    }
    void SetMouseMenuOffset(const OffsetF& offset) override
    {
        ++setMouseMenuOffsetCount_;
        lastMouseMenuOffset_ = offset;
    }
    bool IsSelectedBindSelectionMenu() const override
    {
        ++isSelectedBindSelectionMenuCount_; // mutable: counting calls in a const getter
        return isSelectedBindSelectionMenuRet_;
    }
    void OnSelectionRangeChanged(const std::vector<std::u16string>& selectedTexts,
        const std::vector<ChildSelectionInfo>&) override
    {
        ++onSelectionRangeChangedCount_;
        lastRangeTextCount_ = static_cast<int>(selectedTexts.size());
    }
    // Round 4 additions: scroll-tracking arms exercised by container stop / gesture-end paths.
    void TriggerScrollableParentToScroll(const OffsetF& globalPoint, bool isStopAutoScroll) override
    {
        ++triggerScrollCount_;
        lastScrollPoint_ = globalPoint;
        lastStopAutoScroll_ = isStopAutoScroll;
    }
    void EnableMouseLeftSelectionTracking(const OffsetF& globalPoint) override
    {
        ++enableMouseTrackingCount_;
        lastTrackingPoint_ = globalPoint;
    }
    void StopMouseLeftSelectionTracking() override { ++stopMouseTrackingCount_; }

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    CopyOptions copyOption_ = CopyOptions::None;
    std::optional<Color> selectedBgColor_ = std::nullopt;
    bool enableHapticRet_ = false;
    bool isCurrentMenuVisibleRet_ = true;
    bool isUsingMouseRet_ = false;
    bool selectOverlayIsOnRet_ = false;
    bool getIsHandleDraggingRet_ = true;
    bool isShowMouseMenuRet_ = true;
    bool isSelectedBindSelectionMenuRet_ = true;
    WindowSizeChangeReason lastSizeChangeReason_;
    TextResponseType lastResponseType_;
    RefPtr<SelectionContainerChild> lastAiChild_;
    OffsetF lastMouseMenuOffset_;
    OffsetF lastScrollPoint_;
    OffsetF lastTrackingPoint_;
    int lastRangeTextCount_ = 0;
    bool hideNoAnim_ = false;
    bool hideShowSub_ = false;
    bool lastStopAutoScroll_ = false;
    int processOverlayCount_ = 0;
    int hideMenuCount_ = 0;
    int disableMenuCount_ = 0;
    int updateAiMenuCount_ = 0;
    int isCurrentMenuVisibleCount_ = 0;
    int isUsingMouseCount_ = 0;
    int updateHandleColorCount_ = 0;
    int selectOverlayIsOnCount_ = 0;
    int handleOnCopyCount_ = 0;
    int handleOnSelectAllCount_ = 0;
    int saveOldSelectedTypeCount_ = 0;
    int getIsHandleDraggingCount_ = 0;
    int updateAllHandlesOffsetCount_ = 0;
    int updateViewPortCount_ = 0;
    int markOverlayDirtyCount_ = 0;
    int isShowMouseMenuCount_ = 0;
    int updateMenuOnSizeChangedCount_ = 0;
    int handleOnCopyFromAiCount_ = 0;
    int onChildResponseTypeChangedCount_ = 0;
    int setMouseMenuOffsetCount_ = 0;
    mutable int isSelectedBindSelectionMenuCount_ = 0;
    int onSelectionRangeChangedCount_ = 0;
    int triggerScrollCount_ = 0;
    int enableMouseTrackingCount_ = 0;
    int stopMouseTrackingCount_ = 0;
};

class StubChildFour : public SelectionContainerChild {
    DECLARE_ACE_TYPE(StubChildFour, SelectionContainerChild);
public:
    StubChildFour() = default;
    ~StubChildFour() override = default;

    std::u16string GetSelectionText() override { return selectionText_; }
    RefPtr<FrameNode> GetHostNode() const override { return hostNode_; }
    std::optional<RectF> GetFirstHandleRect() override { return std::nullopt; }
    std::optional<RectF> GetSecondHandleRect() override { return std::nullopt; }
    HandleVisibleContentResult GetHandleVisibleContentRect(const RectF&, RectF&, HandleLevelMode) override
    {
        return HandleVisibleContentResult::INVISIBLE;
    }
    std::optional<RectF> GetAncestorNodeViewPortForChild() override { return std::nullopt; }
    SelectionIndexRange GetSelectionIndexesByPoints(const OffsetF&, const OffsetF&) override
    {
        return { startIndex_, endIndex_ };
    }
    std::u16string GetSelectAllText() override { return selectAllText_; }
    SelectionIndexRange GetSelectionIndexes() const override { return { startIndex_, endIndex_ }; }
    bool HasSelectableText() const override { return hasSelectableText_; }
    bool IsSelectAll() const override { return isSelectAll_; }
    bool BetweenSelectedPosition(const Offset&) override
    {
        ++betweenSelectedCallCount_;
        return betweenSelectedRet_;
    }
    void SelectTextByIndex(int32_t start, int32_t endIndex) override
    {
        startIndex_ = start;
        endIndex_ = endIndex;
        ++selectTextCount_;
    }
    void OnContainerPropertyUpdate(uint32_t flags) override
    {
        ++onContainerPropertyUpdateCount_;
        lastFlags_ = flags;
    }
    void ReportSelectionText() override { ++reportCount_; }

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    std::u16string selectAllText_;
    int32_t startIndex_ = 5;
    int32_t endIndex_ = 9;
    bool hasSelectableText_ = false;
    bool isSelectAll_ = false;
    bool betweenSelectedRet_ = false;
    uint32_t lastFlags_ = 0;
    int betweenSelectedCallCount_ = 0;
    int onContainerPropertyUpdateCount_ = 0;
    int selectTextCount_ = 0;
    int reportCount_ = 0;
};
} // namespace

// ===== Round 4: selection_container_child.cpp guard arms (selectionContainerId <= 0) =====
// These complement the round-3 parent-delegation (if parentContainer) arms: a fresh host node
// has selectionContainerId_ == 0 (ui_node.h:1395 default), so the business guard bails early.

/**
 * @tc.name: ChildHandleSelectionStartNoContainerId001
 * @tc.desc: Test SelectionContainerChild HandleSelectionStart bails when host has no container id.
 * @tc.target: selection_container_child.cpp:128:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ChildHandleSelectionStartNoContainerId001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFour>();
    child->hostNode_ = host;
    EXPECT_EQ(host->GetSelectionContainerId(), 0);
    auto handled = child->HandleSelectionStart(Offset(1.0f, 2.0f), 1, 5);
    EXPECT_FALSE(handled);
}

/**
 * @tc.name: ChildHandleSelectionUpdateNoContainerId001
 * @tc.desc: Test SelectionContainerChild HandleSelectionUpdate bails when host has no container id.
 * @tc.target: selection_container_child.cpp:153:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ChildHandleSelectionUpdateNoContainerId001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFour>();
    child->hostNode_ = host;
    auto handled = child->HandleSelectionUpdate(Offset(3.0f, 4.0f));
    EXPECT_FALSE(handled);
}

/**
 * @tc.name: ChildProcessGestureSelectionUpdateNoContainerId001
 * @tc.desc: Test SelectionContainerChild ProcessGestureSelectionUpdate bails with no container id.
 * @tc.target: selection_container_child.cpp:176:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ChildProcessGestureSelectionUpdateNoContainerId001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFour>();
    child->hostNode_ = host;
    auto handled = child->ProcessGestureSelectionUpdate(Offset(5.0f, 6.0f), OffsetF(7.0f, 8.0f));
    EXPECT_FALSE(handled);
}

/**
 * @tc.name: ChildProcessGestureSelectionEndNoContainerId001
 * @tc.desc: Test SelectionContainerChild ProcessGestureSelectionEnd bails with no container id.
 * @tc.target: selection_container_child.cpp:201:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ChildProcessGestureSelectionEndNoContainerId001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFour>();
    child->hostNode_ = host;
    auto handled = child->ProcessGestureSelectionEnd(Offset(9.0f, 10.0f), OffsetF(11.0f, 12.0f));
    EXPECT_FALSE(handled);
}

/**
 * @tc.name: ChildProcessMouseLeftReleaseNoContainerId001
 * @tc.desc: Test SelectionContainerChild ProcessMouseLeftRelease bails with no container id.
 * @tc.target: selection_container_child.cpp:227:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ChildProcessMouseLeftReleaseNoContainerId001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFour>();
    child->hostNode_ = host;
    auto handled = child->ProcessMouseLeftRelease(Offset(13.0f, 14.0f));
    EXPECT_FALSE(handled);
}

/**
 * @tc.name: ChildProcessMouseLeftSelectionUpdateNoContainerId001
 * @tc.desc: Test SelectionContainerChild ProcessMouseLeftSelectionUpdate bails with no container id.
 * @tc.target: selection_container_child.cpp:578:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ChildProcessMouseLeftSelectionUpdateNoContainerId001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFour>();
    child->hostNode_ = host;
    auto handled = child->ProcessMouseLeftSelectionUpdate(Offset(15.0f, 16.0f), OffsetF(17.0f, 18.0f));
    EXPECT_FALSE(handled);
}

/**
 * @tc.name: ChildIsContainerShiftFlagSetNoContainerReturnsFalse001
 * @tc.desc: Test SelectionContainerChild IsContainerShiftFlagSet returns false with no parent and no id.
 * @tc.target: selection_container_child.cpp:809:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ChildIsContainerShiftFlagSetNoContainerReturnsFalse001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = AceType::MakeRefPtr<StubChildFour>();
    child->hostNode_ = host;
    EXPECT_FALSE(child->IsContainerShiftFlagSet());
}

// ===== Round 4: selection_container.cpp remaining methods =====

/**
 * @tc.name: ContainerProcessHandleMoveSelectionEndNoStart001
 * @tc.desc: Test SelectionContainer ProcessHandleMoveSelectionEnd returns false when no start event.
 * @tc.target: selection_container.cpp:450:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ContainerProcessHandleMoveSelectionEndNoStart001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerFour>();
    EXPECT_FALSE(container->hasSelectionStartEvent_);
    auto handled = container->ProcessHandleMoveSelectionEnd(OffsetF(1.0f, 2.0f));
    EXPECT_FALSE(handled);
}

/**
 * @tc.name: ContainerUpdateSelectionBoundaryChildSetsBoth001
 * @tc.desc: Test SelectionContainer UpdateSelectionBoundaryChild sets both boundary children.
 * @tc.target: selection_container.cpp:606:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ContainerUpdateSelectionBoundaryChildSetsBoth001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerFour>();
    auto child = AceType::MakeRefPtr<StubChildFour>();
    EXPECT_FALSE(container->GetSelectionStartChild());
    EXPECT_FALSE(container->GetSelectionEndChild());
    container->UpdateSelectionBoundaryChild(child);
    EXPECT_EQ(container->GetSelectionStartChild(), child);
    EXPECT_EQ(container->GetSelectionEndChild(), child);
}

/**
 * @tc.name: ContainerReportSelectionTextIteratesChildren001
 * @tc.desc: Test SelectionContainer ReportSelectionText iterates registered children.
 * @tc.target: selection_container.cpp:541:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ContainerReportSelectionTextIteratesChildren001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerFour>();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<StubChildFour>();
    child->hostNode_ = host;
    RefPtr<SelectionContainerChild> childBase = child;
    container->RegisterChild(childBase); // appends + marks sortDirty_
    container->sortDirty_ = false;       // skip SortChildList geometry path
    EXPECT_EQ(child->reportCount_, 0);
    container->ReportSelectionText();
    EXPECT_EQ(child->reportCount_, 1);
}

/**
 * @tc.name: ContainerProcessGestureSelectionEndTwoArgScroll001
 * @tc.desc: Test SelectionContainer ProcessGestureSelectionEnd(end, point) scrolls then ends.
 * @tc.target: selection_container.cpp:416:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ContainerProcessGestureSelectionEndTwoArgScroll001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerFour>();
    EXPECT_EQ(container->triggerScrollCount_, 0);
    SelectionEndEventInfo eventInfo;
    auto handled = container->ProcessGestureSelectionEnd(eventInfo, OffsetF(1.0f, 2.0f));
    EXPECT_FALSE(handled); // no start event -> ProcessSelectionEndCommon returns false
    EXPECT_EQ(container->triggerScrollCount_, 1);
    EXPECT_TRUE(container->lastStopAutoScroll_);
}

/**
 * @tc.name: ContainerProcessMouseLeftReleaseNoStart001
 * @tc.desc: Test SelectionContainer ProcessMouseLeftRelease returns false when no start event.
 * @tc.target: selection_container.cpp:422:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ContainerProcessMouseLeftReleaseNoStart001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerFour>();
    EXPECT_FALSE(container->hasSelectionStartEvent_);
    SelectionEndEventInfo eventInfo;
    auto handled = container->ProcessMouseLeftRelease(eventInfo);
    EXPECT_FALSE(handled);
}

/**
 * @tc.name: ContainerStopMouseSelectionTrackingCallsScroll001
 * @tc.desc: Test SelectionContainer StopMouseSelectionTracking triggers scroll and stops tracking.
 * @tc.target: selection_container.cpp:442:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ContainerStopMouseSelectionTrackingCallsScroll001, TestSize.Level1)
{
    Init();
    auto container = AceType::MakeRefPtr<StubContainerFour>();
    EXPECT_EQ(container->triggerScrollCount_, 0);
    EXPECT_EQ(container->stopMouseTrackingCount_, 0);
    container->StopMouseSelectionTracking(OffsetF(3.0f, 4.0f));
    EXPECT_EQ(container->triggerScrollCount_, 1);
    EXPECT_EQ(container->stopMouseTrackingCount_, 1);
    EXPECT_TRUE(container->lastStopAutoScroll_);
}

// ===== Round 4: select_content_overlay_manager.cpp handle-level state queries =====
// Direct construction + manual shareOverlayInfo_ / node wiring (mirrors testtwo IsMenuShow001)
// so the handle-level arms of IsOpen / IsCreating / IsHandlesShow / IsSingleHandle are hit.

/**
 * @tc.name: ManagerIsOpenHandleLevelHandleNode001
 * @tc.desc: Test IsOpen returns true on handle-level path when handle node is mounted.
 * @tc.target: select_content_overlay_manager.cpp:1019:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ManagerIsOpenHandleLevelHandleNode001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = true;
    auto handleNode = FrameNode::CreateFrameNode("handle", -1, AceType::MakeRefPtr<Pattern>());
    handleNode->MountToParent(root_);
    content.handleNode_ = handleNode;
    EXPECT_TRUE(content.IsOpen());
}

/**
 * @tc.name: ManagerIsOpenHandleLevelMenuNode001
 * @tc.desc: Test IsOpen returns true on handle-level path when only menu node is mounted.
 * @tc.target: select_content_overlay_manager.cpp:1020:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ManagerIsOpenHandleLevelMenuNode001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = true;
    auto menuNode = FrameNode::CreateFrameNode("menu", -1, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(root_);
    content.menuNode_ = menuNode;
    EXPECT_TRUE(content.IsOpen());
}

/**
 * @tc.name: ManagerIsCreatingHandleLevelHandleUnmounted001
 * @tc.desc: Test IsCreating returns true when handle node exists but is not yet mounted.
 * @tc.target: select_content_overlay_manager.cpp:1032:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ManagerIsCreatingHandleLevelHandleUnmounted001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = true;
    auto handleNode = FrameNode::CreateFrameNode("handle", -1, AceType::MakeRefPtr<Pattern>());
    content.handleNode_ = handleNode; // created but not mounted -> parent null
    EXPECT_FALSE(handleNode->GetParent());
    EXPECT_TRUE(content.IsCreating());
}

/**
 * @tc.name: ManagerIsHandlesShowNotSingleHandle001
 * @tc.desc: Test IsHandlesShow returns true when overlay open and isSingleHandle is false.
 * @tc.target: select_content_overlay_manager.cpp:1047:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ManagerIsHandlesShowNotSingleHandle001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = false;
    content.shareOverlayInfo_->isSingleHandle = false;
    auto overlayNode = FrameNode::CreateFrameNode("overlay", -1, AceType::MakeRefPtr<Pattern>());
    overlayNode->MountToParent(root_);
    content.selectOverlayNode_ = overlayNode;
    EXPECT_TRUE(content.IsHandlesShow());
}

/**
 * @tc.name: ManagerIsSingleHandleFlagTrue001
 * @tc.desc: Test IsSingleHandle returns true when overlay open and isSingleHandle flag is true.
 * @tc.target: select_content_overlay_manager.cpp:1042:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestFourNg, ManagerIsSingleHandleFlagTrue001, TestSize.Level1)
{
    Init();
    SelectContentOverlayManager content(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = false;
    content.shareOverlayInfo_->isSingleHandle = true;
    auto overlayNode = FrameNode::CreateFrameNode("overlay", -1, AceType::MakeRefPtr<Pattern>());
    overlayNode->MountToParent(root_);
    content.selectOverlayNode_ = overlayNode;
    EXPECT_TRUE(content.IsSingleHandle());
}
} // namespace OHOS::Ace::NG
