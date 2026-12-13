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

#include "base/geometry/offset.h"
#include "base/geometry/ng/offset_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/select_content_overlay/select_content_overlay_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/manager/select_content_overlay/selection_container.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_child.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_manager.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/event/touch_event.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("root");
constexpr int32_t CONTAINER_ID = 7;

// MinStubContainerSeven: overrides only the pure virtuals of SelectionContainer plus the
// collaborator getters whose delegation arms are observed. The real SelectionContainer
// non-virtual bodies (ProcessMouseLeftRelease, StopMouseSelectionTracking, HandleSelectionStart,
// HasSelection, SetShiftFlag) are NEVER overridden, so when the child's false-arm path delegates
// through GetSelectionContainerFromNode to this container, those real .cpp bodies also run and
// count toward selection_container.cpp coverage. Counters/returns prove the child false-arm
// delegation reached the container; they never replace a real .cpp method under test.
class MinStubContainerSeven : public SelectionContainer {
    DECLARE_ACE_TYPE(MinStubContainerSeven, SelectionContainer);
public:
    MinStubContainerSeven() = default;
    ~MinStubContainerSeven() override = default;

    std::u16string GetSelectionText() override { return selectionText_; }
    RefPtr<FrameNode> GetHostNode() const override { return hostNode_; }
    void CloseSelectOverlay(bool, CloseReason) override { ++closeOverlayCount_; }
    void ProcessOverlay(const OverlayRequest&) override { ++processOverlayCount_; }
    void SwitchToOverlayMode() override { ++switchToOverlayModeCount_; }
    void ToggleMenu() override { ++toggleMenuCount_; }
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

    // non-pure virtuals overridden to observe the child false-arm delegation.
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
    void SetSelectionHoldCallback() override { ++setSelectionHoldCallbackCount_; }
    bool IsSelectedBindSelectionMenu() const override
    {
        ++isSelectedBindSelectionMenuCount_;
        return isSelectedBindSelectionMenuRet_;
    }
    bool BetweenSelectedPosition(const Offset&) override
    {
        ++betweenSelectedPositionCount_;
        return betweenSelectedPositionRet_;
    }
    void OnSelectionRangeChanged(const std::vector<std::u16string>& selectedTexts,
        const std::vector<ChildSelectionInfo>&) override
    {
        ++onSelectionRangeChangedCount_;
        lastRangeTextCount_ = static_cast<int>(selectedTexts.size());
    }
    void TriggerScrollableParentToScroll(const OffsetF& globalPoint, bool isStopAutoScroll) override
    {
        ++triggerScrollCount_;
        lastScrollPoint_ = globalPoint;
        lastStopAutoScroll_ = isStopAutoScroll;
    }
    void StopMouseLeftSelectionTracking() override { ++stopMouseTrackingCount_; }
    void EnableMouseLeftSelectionTracking(const OffsetF& globalPoint) override
    {
        ++enableMouseTrackingCount_;
        lastTrackingPoint_ = globalPoint;
    }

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
    bool betweenSelectedPositionRet_ = true;
    OffsetF lastScrollPoint_;
    OffsetF lastTrackingPoint_;
    bool hideNoAnim_ = false;
    bool hideShowSub_ = false;
    bool lastStopAutoScroll_ = false;
    int lastRangeTextCount_ = 0;
    int closeOverlayCount_ = 0;
    int processOverlayCount_ = 0;
    int switchToOverlayModeCount_ = 0;
    int toggleMenuCount_ = 0;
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
    int setSelectionHoldCallbackCount_ = 0;
    mutable int isSelectedBindSelectionMenuCount_ = 0;
    int betweenSelectedPositionCount_ = 0;
    int onSelectionRangeChangedCount_ = 0;
    int triggerScrollCount_ = 0;
    int stopMouseTrackingCount_ = 0;
    int enableMouseTrackingCount_ = 0;
};

// MinStubChildSeven: overrides only the pure virtuals of SelectionContainerChild (mirrors
// MinStubChildSix). The .cpp methods under test are never overridden, so their real bodies run.
class MinStubChildSeven : public SelectionContainerChild {
    DECLARE_ACE_TYPE(MinStubChildSeven, SelectionContainerChild);
public:
    MinStubChildSeven() = default;
    ~MinStubChildSeven() override = default;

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
    void SelectTextByIndex(int32_t start, int32_t endIndex) override
    {
        lastSelectStart_ = start;
        lastSelectEnd_ = endIndex;
        ++selectTextCount_;
    }
    std::u16string GetSelectAllText() override { return selectAllText_; }
    SelectionIndexRange GetSelectionIndexes() const override { return { startIndex_, endIndex_ }; }
    bool HasSelectableText() const override { return hasSelectableText_; }
    bool IsSelectAll() const override { return isSelectAll_; }
    bool CanSelect() const override { return canSelect_; }

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    std::u16string selectAllText_;
    int32_t startIndex_ = 0;
    int32_t endIndex_ = 5;
    bool hasSelectableText_ = false;
    bool isSelectAll_ = false;
    bool canSelect_ = true;
    int32_t lastSelectStart_ = -999;
    int32_t lastSelectEnd_ = -999;
    int selectTextCount_ = 0;
};

// MinHolderSeven: a SelectOverlayHolder whose GetOwner returns a configured FrameNode so
// SelectContentOverlayManager::SetHolder can observe the selectionHoldId_>0 reset arm.
class MinHolderSeven : public SelectOverlayHolder {
    DECLARE_ACE_TYPE(MinHolderSeven, SelectOverlayHolder);
public:
    RefPtr<FrameNode> GetOwner() override { return owner_; }
    RefPtr<FrameNode> owner_;
};

struct WiredChildSeven {
    RefPtr<MinStubContainerSeven> container;
    RefPtr<MinStubChildSeven> child;
    RefPtr<FrameNode> host;
};

// Wires the child's host node into the mock pipeline and registers the stub container under
// CONTAINER_ID in the pipeline's SelectOverlayManager -> SelectionContainerManager, but does
// NOT call child->SetSelectionContainer. So GetSelectionContainer() returns null and the child
// takes the false arm of `if (parentContainer)`, falling through to GetSelectionContainerFromNode
// which resolves the container via the pipeline chain (selection_container_child.cpp:32-48).
WiredChildSeven MakePipelineWiredChildSeven()
{
    WiredChildSeven p;
    p.container = AceType::MakeRefPtr<MinStubContainerSeven>();
    p.host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    p.host->SetSelectionContainerId(CONTAINER_ID);
    auto pipeline = MockPipelineContext::GetCurrent();
    p.host->AttachContext(AceType::RawPtr(pipeline));
    p.container->hostNode_ = p.host;
    auto selContMgr = pipeline->selectOverlayManager_->GetSelectionContainerManager();
    selContMgr->RegisterSelectionContainer(CONTAINER_ID, p.container);
    p.child = AceType::MakeRefPtr<MinStubChildSeven>();
    p.child->hostNode_ = p.host;
    return p;
}
} // namespace

class SelectOverlayManagerTestSevenNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

void SelectOverlayManagerTestSevenNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectOverlayManagerTestSevenNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

// ===== selection_container_child.cpp: false arm of `if (parentContainer)` for each delegating
// method. The child's selectionContainer_ is left unwired (MakePipelineWiredChildSeven) so the
// false arm runs GetSelectionContainerFromNode(node) -> container via the pipeline chain, then
// delegates to the real container. =====

/**
 * @tc.name: ChildSetSelectionHoldCallbackFallthroughDelegatesSeven001
 * @tc.desc: Test child SetSelectionHoldCallback falls through to the container via the pipeline.
 * @tc.target: selection_container_child.cpp:262:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildSetSelectionHoldCallbackFallthroughDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    EXPECT_EQ(p.container->setSelectionHoldCallbackCount_, 0);
    p.child->SetSelectionHoldCallback();
    EXPECT_EQ(p.container->setSelectionHoldCallbackCount_, 1);
}

/**
 * @tc.name: ChildIsSelectedBindSelectionMenuFallthroughReturnsSeven001
 * @tc.desc: Test child IsSelectedBindSelectionMenu returns the container value via the pipeline fallthrough.
 * @tc.target: selection_container_child.cpp:276:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildIsSelectedBindSelectionMenuFallthroughReturnsSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.container->isSelectedBindSelectionMenuRet_ = true;
    EXPECT_TRUE(p.child->IsSelectedBindSelectionMenu());
    EXPECT_EQ(p.container->isSelectedBindSelectionMenuCount_, 1);
    p.container->isSelectedBindSelectionMenuRet_ = false;
    EXPECT_FALSE(p.child->IsSelectedBindSelectionMenu());
}

/**
 * @tc.name: ChildCloseSelectOverlayFallthroughDelegatesSeven001
 * @tc.desc: Test child CloseSelectOverlay falls through to the container via the pipeline.
 * @tc.target: selection_container_child.cpp:312:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildCloseSelectOverlayFallthroughDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->CloseSelectOverlay(true, CloseReason::CLOSE_REASON_NORMAL);
    EXPECT_EQ(p.container->closeOverlayCount_, 1);
}

/**
 * @tc.name: ChildDisableMenuFallthroughDelegatesSeven001
 * @tc.desc: Test child DisableMenu falls through to the container via the pipeline.
 * @tc.target: selection_container_child.cpp:326:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildDisableMenuFallthroughDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->DisableMenu();
    EXPECT_EQ(p.container->disableMenuCount_, 1);
}

/**
 * @tc.name: ChildUpdateAISelectMenuFallthroughDelegatesSeven001
 * @tc.desc: Test child UpdateAISelectMenu falls through to the container via the pipeline.
 * @tc.target: selection_container_child.cpp:340:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildUpdateAISelectMenuFallthroughDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->UpdateAISelectMenu();
    EXPECT_EQ(p.container->updateAiMenuCount_, 1);
}

/**
 * @tc.name: ChildIsCurrentMenuVisibileFallthroughReturnsSeven001
 * @tc.desc: Test child IsCurrentMenuVisibile returns the container value via the pipeline fallthrough.
 * @tc.target: selection_container_child.cpp:353:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildIsCurrentMenuVisibileFallthroughReturnsSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.container->isCurrentMenuVisibleRet_ = false;
    EXPECT_FALSE(p.child->IsCurrentMenuVisibile());
    EXPECT_EQ(p.container->isCurrentMenuVisibleCount_, 1);
}

/**
 * @tc.name: ChildGetIsHandleDraggingFallthroughReturnsSeven001
 * @tc.desc: Test child GetIsHandleDragging returns the container value via the pipeline fallthrough.
 * @tc.target: selection_container_child.cpp:365:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildGetIsHandleDraggingFallthroughReturnsSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.container->getIsHandleDraggingRet_ = false;
    EXPECT_FALSE(p.child->GetIsHandleDragging());
    EXPECT_EQ(p.container->getIsHandleDraggingCount_, 1);
}

/**
 * @tc.name: ChildUpdateAllHandlesOffsetFallthroughDelegatesSeven001
 * @tc.desc: Test child UpdateAllHandlesOffset falls through to the container via the pipeline.
 * @tc.target: selection_container_child.cpp:401:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildUpdateAllHandlesOffsetFallthroughDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->UpdateAllHandlesOffset();
    EXPECT_EQ(p.container->updateAllHandlesOffsetCount_, 1);
}

/**
 * @tc.name: ChildMarkOverlayDirtyFallthroughDelegatesSeven001
 * @tc.desc: Test child MarkOverlayDirty falls through to the container via the pipeline.
 * @tc.target: selection_container_child.cpp:427:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildMarkOverlayDirtyFallthroughDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->MarkOverlayDirty();
    EXPECT_EQ(p.container->markOverlayDirtyCount_, 1);
}

/**
 * @tc.name: ChildIsShowMouseMenuFallthroughReturnsSeven001
 * @tc.desc: Test child IsShowMouseMenu returns the container value via the pipeline fallthrough.
 * @tc.target: selection_container_child.cpp:440:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildIsShowMouseMenuFallthroughReturnsSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.container->isShowMouseMenuRet_ = false;
    EXPECT_FALSE(p.child->IsShowMouseMenu());
    EXPECT_EQ(p.container->isShowMouseMenuCount_, 1);
}

/**
 * @tc.name: ChildSwitchToOverlayModeFallthroughDelegatesSeven001
 * @tc.desc: Test child SwitchToOverlayMode falls through to the container via the pipeline.
 * @tc.target: selection_container_child.cpp:481:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildSwitchToOverlayModeFallthroughDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->SwitchToOverlayMode();
    EXPECT_EQ(p.container->switchToOverlayModeCount_, 1);
}

/**
 * @tc.name: ChildToggleMenuFallthroughDelegatesSeven001
 * @tc.desc: Test child ToggleMenu falls through to the container via the pipeline.
 * @tc.target: selection_container_child.cpp:495:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildToggleMenuFallthroughDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->ToggleMenu();
    EXPECT_EQ(p.container->toggleMenuCount_, 1);
}

/**
 * @tc.name: ChildHideMenuFallthroughDelegatesSeven001
 * @tc.desc: Test child HideMenu falls through to the container via the pipeline and forwards args.
 * @tc.target: selection_container_child.cpp:509:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildHideMenuFallthroughDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->HideMenu(true, false);
    EXPECT_EQ(p.container->hideMenuCount_, 1);
    EXPECT_TRUE(p.container->hideNoAnim_);
    EXPECT_FALSE(p.container->hideShowSub_);
}

/**
 * @tc.name: ChildIsUsingMouseFallthroughReturnsSeven001
 * @tc.desc: Test child IsUsingMouse returns the container value via the pipeline fallthrough.
 * @tc.target: selection_container_child.cpp:523:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildIsUsingMouseFallthroughReturnsSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.container->isUsingMouseRet_ = true;
    EXPECT_TRUE(p.child->IsUsingMouse());
    EXPECT_EQ(p.container->isUsingMouseCount_, 1);
}

/**
 * @tc.name: ChildStopMouseSelectionTrackingFallthroughScrollsSeven001
 * @tc.desc: Test child StopMouseSelectionTracking falls through; real container body triggers scroll.
 * @tc.target: selection_container_child.cpp:601:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildStopMouseSelectionTrackingFallthroughScrollsSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->StopMouseSelectionTracking(OffsetF(3.0f, 4.0f));
    EXPECT_EQ(p.container->triggerScrollCount_, 1);
    EXPECT_EQ(p.container->stopMouseTrackingCount_, 1);
    EXPECT_TRUE(p.container->lastStopAutoScroll_);
}

/**
 * @tc.name: ChildUpdateHandleColorFallthroughDelegatesSeven001
 * @tc.desc: Test child UpdateHandleColor falls through to the container via the pipeline.
 * @tc.target: selection_container_child.cpp:615:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildUpdateHandleColorFallthroughDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->UpdateHandleColor();
    EXPECT_EQ(p.container->updateHandleColorCount_, 1);
}

/**
 * @tc.name: ChildGetContainerCopyOptionFallthroughReturnsSeven001
 * @tc.desc: Test child GetContainerCopyOption returns the container copy option via the pipeline fallthrough.
 * @tc.target: selection_container_child.cpp:629:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildGetContainerCopyOptionFallthroughReturnsSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.container->copyOption_ = CopyOptions::Local;
    auto opt = p.child->GetContainerCopyOption();
    ASSERT_TRUE(opt.has_value());
    EXPECT_EQ(*opt, CopyOptions::Local);
}

/**
 * @tc.name: ChildGetSelectedBgColorFallthroughReturnsSeven001
 * @tc.desc: Test child GetContainerSelectedBackgroundColor returns the container color via the pipeline fallthrough.
 * @tc.target: selection_container_child.cpp:655:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildGetSelectedBgColorFallthroughReturnsSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.container->selectedBgColor_ = Color::RED;
    auto opt = p.child->GetContainerSelectedBackgroundColor();
    ASSERT_TRUE(opt.has_value());
    EXPECT_EQ(*opt, Color::RED);
}

/**
 * @tc.name: ChildHasSelectionFallthroughEmptyReturnsFalseSeven001
 * @tc.desc: Test child HasSelection falls through and the real container body returns false when empty.
 * @tc.target: selection_container_child.cpp:681:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildHasSelectionFallthroughEmptyReturnsFalseSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    EXPECT_TRUE(p.container->selectedChildren_.empty());
    EXPECT_FALSE(p.container->GetSelectionStartChild());
    EXPECT_FALSE(p.child->HasSelection());
}

/**
 * @tc.name: ChildNotifySelectionChangedFallthroughNotifiesSeven001
 * @tc.desc: Test child NotifySelectionChanged falls through and calls OnSelectionRangeChanged with the child indexes.
 * @tc.target: selection_container_child.cpp:780:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildNotifySelectionChangedFallthroughNotifiesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.child->NotifySelectionChanged(u"hello");
    EXPECT_EQ(p.container->onSelectionRangeChangedCount_, 1);
    EXPECT_EQ(p.container->lastRangeTextCount_, 1);
}

/**
 * @tc.name: ChildSyncShiftFlagFallthroughSetsContainerFlagSeven001
 * @tc.desc: Test child SyncShiftFlagToContainer falls through and the real container SetShiftFlag flips shiftFlag_.
 * @tc.target: selection_container_child.cpp:795:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildSyncShiftFlagFallthroughSetsContainerFlagSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    EXPECT_FALSE(p.container->shiftFlag_);
    p.child->SyncShiftFlagToContainer(true);
    EXPECT_TRUE(p.container->shiftFlag_);
}

/**
 * @tc.name: ChildBetweenSelectedPositionFallthroughReturnsSeven001
 * @tc.desc: Test child BetweenContainerSelectedPosition returns the container value via the pipeline fallthrough.
 * @tc.target: selection_container_child.cpp:880:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildBetweenSelectedPositionFallthroughReturnsSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    p.container->betweenSelectedPositionRet_ = true;
    EXPECT_TRUE(p.child->BetweenContainerSelectedPosition(Offset(1.0f, 2.0f)));
    EXPECT_EQ(p.container->betweenSelectedPositionCount_, 1);
}

/**
 * @tc.name: ChildHandleSelectionStartFallthroughManagerDelegatesSeven001
 * @tc.desc: Test child HandleSelectionStart falls through to the manager which primes the container fixed child.
 * @tc.target: selection_container_child.cpp:139:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildHandleSelectionStartFallthroughManagerDelegatesSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    bool ret = p.child->HandleSelectionStart(Offset(0.0f, 0.0f), 0, 5);
    EXPECT_TRUE(ret);
    auto fixed = p.container->selectionFixedChild_.Upgrade();
    EXPECT_EQ(AceType::RawPtr(fixed), AceType::RawPtr(p.child));
}

/**
 * @tc.name: ChildProcessMouseLeftReleaseFallthroughSeven001
 * @tc.desc: Test child ProcessMouseLeftRelease falls through; real container body returns false with no start.
 * @tc.target: selection_container_child.cpp:236:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ChildProcessMouseLeftReleaseFallthroughSeven001, TestSize.Level1)
{
    auto p = MakePipelineWiredChildSeven();
    EXPECT_FALSE(p.container->hasSelectionStartEvent_);
    bool ret = p.child->ProcessMouseLeftRelease(Offset(1.0f, 1.0f));
    EXPECT_FALSE(ret);
}

// ===== select_content_overlay_manager.cpp: SetHolder reset arm + HandleGlobalEvent arms. =====


/**
 * @tc.name: ManagerHandleGlobalEventDownNoHolderSkipsCallbackSeven001
 * @tc.desc: Test HandleGlobalEvent on DOWN with no holder runs HandleSelectionEvent and skips the owner callback arm.
 * @tc.target: select_content_overlay_manager.cpp:1089:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ManagerHandleGlobalEventDownNoHolderSkipsCallbackSeven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    HoldSelectionInfo info;
    info.checkTouchInArea = [](const PointF&, bool) { return true; };
    info.resetSelectionCallback = []() {};
    content.SetHoldSelectionCallback(1, info);
    EXPECT_EQ(content.selectionHoldId_, 1);
    TouchEvent touch;
    touch.x = 0.0f;
    touch.y = 0.0f;
    touch.sourceType = SourceType::MOUSE;
    touch.type = TouchType::DOWN;
    content.HandleGlobalEvent(touch, OffsetF(0.0f, 0.0f));
    EXPECT_FALSE(content.isIntercept_);
    EXPECT_EQ(content.selectionHoldId_, 1);
}

/**
 * @tc.name: ManagerHandleGlobalEventMoveInterceptSeven001
 * @tc.desc: Test HandleGlobalEvent on a non-DOWN/UP event with isIntercept_ set skips HandleSelectionEvent.
 * @tc.target: select_content_overlay_manager.cpp:1087:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ManagerHandleGlobalEventMoveInterceptSeven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    content.isIntercept_ = true;
    TouchEvent touch;
    touch.x = 0.0f;
    touch.y = 0.0f;
    touch.sourceType = SourceType::TOUCH;
    touch.type = TouchType::MOVE;
    content.HandleGlobalEvent(touch, OffsetF(0.0f, 0.0f));
    EXPECT_TRUE(content.isIntercept_);
}

/**
 * @tc.name: ManagerSetHolderSelectionHoldIdResetFiresSeven001
 * @tc.desc: Test SetHolder fires ResetSelectionRect when the new holder ownerId differs from
 *           the active selectionHoldId_.
 * @tc.target: select_content_overlay_manager.cpp:126:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestSevenNg, ManagerSetHolderSelectionHoldIdResetFiresSeven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto owner = FrameNode::CreateFrameNode("owner", 300, AceType::MakeRefPtr<Pattern>());
    auto holderA = AceType::MakeRefPtr<MinHolderSeven>();
    holderA->owner_ = owner;
    content.selectOverlayHolder_ = holderA;
    bool resetFired = false;
    HoldSelectionInfo info;
    info.resetSelectionCallback = [&resetFired]() { resetFired = true; };
    content.SetHoldSelectionCallback(301, info);
    EXPECT_EQ(content.selectionHoldId_, 301);
    // Same ownerId as prev so SetHolder returns right after the reset arm (no CloseInternal),
    // but ownerId(300) != selectionHoldId_(301) so the reset arm at line 126 fires.
    auto holderB = AceType::MakeRefPtr<MinHolderSeven>();
    holderB->owner_ = owner;
    content.SetHolder(holderB);
    EXPECT_TRUE(resetFired);
    EXPECT_EQ(content.selectionHoldId_, -1);
}
} // namespace OHOS::Ace::NG
