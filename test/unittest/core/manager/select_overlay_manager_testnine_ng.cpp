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
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/manager/select_content_overlay/selection_container.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_child.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/event/touch_event.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("root");

// MinHolderNine: configurable SelectOverlayHolder so the real SelectContentOverlayManager
// bodies (BuildSelectOverlayInfo, UpdateStatusInfos, RegisterHandleCallback,
// RegisterTouchCallback, MakeMenuCallback, SetHolder, HandleDirtyViewPort, ...) run against a
// non-null holder + callback. Counters prove holder hooks fired; they never replace a real
// .cpp method under test.
class MinHolderNine : public SelectOverlayHolder {
    DECLARE_ACE_TYPE(MinHolderNine, SelectOverlayHolder);
public:
    MinHolderNine() = default;
    ~MinHolderNine() override = default;

    RefPtr<FrameNode> GetOwner() override
    {
        return owner_;
    }
    RefPtr<SelectOverlayCallback> GetCallback() override
    {
        return callback_;
    }
    std::optional<SelectHandleInfo> GetFirstHandleInfo() override
    {
        return firstHandle_;
    }
    std::optional<SelectHandleInfo> GetSecondHandleInfo() override
    {
        return secondHandle_;
    }
    std::optional<RectF> GetAncestorNodeViewPort() override
    {
        return ancestorViewPort_;
    }
    bool IsEnableContainerModal() override
    {
        return enableContainerModal_;
    }
    bool IsStopBackPress() const override
    {
        return stopBackPress_;
    }
    bool GetIsHostNodeEnableSubWindowMenu() const override
    {
        return hostEnableSubWindow_;
    }
    std::string GetSelectedText() override
    {
        return selectedText_;
    }
    RectF GetSelectArea() override
    {
        return selectArea_;
    }
    bool CheckRestartHiddenHandleTask(int32_t) override
    {
        return restartHiddenHandle_;
    }
    void OnUpdateMenuInfo(SelectMenuInfo&, SelectOverlayDirtyFlag) override
    {
        ++onUpdateMenuInfoCount_;
    }
    void OnUpdateSelectOverlayInfo(SelectOverlayInfo&, int32_t) override
    {
        ++onUpdateOverlayInfoCount_;
    }
    void OnHandleMarkInfoChange(std::shared_ptr<SelectOverlayInfo>, SelectOverlayDirtyFlag) override
    {
        ++onHandleMarkInfoChangeCount_;
    }
    void OnHandleExistOverlay(SelectOverlayInfo, int32_t) override
    {
        ++onHandleExistOverlayCount_;
    }
    void IsAIMenuOptionChanged(SelectMenuInfo& menuInfo) override
    {
        menuInfo.isShowAIMenuOptionChanged = true;
    }

    RefPtr<FrameNode> owner_;
    RefPtr<SelectOverlayCallback> callback_;
    std::optional<SelectHandleInfo> firstHandle_;
    std::optional<SelectHandleInfo> secondHandle_;
    std::optional<RectF> ancestorViewPort_;
    std::string selectedText_;
    RectF selectArea_;
    bool enableContainerModal_ = false;
    bool stopBackPress_ = true;
    bool hostEnableSubWindow_ = true;
    bool restartHiddenHandle_ = true;
    int onUpdateMenuInfoCount_ = 0;
    int onUpdateOverlayInfoCount_ = 0;
    int onHandleMarkInfoChangeCount_ = 0;
    int onHandleExistOverlayCount_ = 0;
};

// MinCallbackNine: SelectOverlayCallback implementing the pure-virtual CheckTouchInHostNode and
// exposing configurable returns / counters for every manager path that consults a callback
// (RegisterHandleCallback lambdas, RegisterTouchCallback lambdas, MakeMenuCallback(WithInfo)
// lambdas, HandleGlobalEvent, HandleMenuVisibilityChanged, SetTextSelectionClearPolicy,
// CloseInternal, NotifySelectOverlayShow).
class MinCallbackNine : public SelectOverlayCallback {
    DECLARE_ACE_TYPE(MinCallbackNine, SelectOverlayCallback);
public:
    MinCallbackNine() = default;
    ~MinCallbackNine() override = default;

    bool CheckTouchInHostNode(const PointF&) override
    {
        return touchInside_;
    }
    bool IsRegisterTouchCallback() override
    {
        return registerTouch_;
    }
    bool IsRegisterHandleCallback() override
    {
        return registerHandle_;
    }
    bool CheckSwitchToMode(HandleLevelMode) override
    {
        return switchMode_;
    }
    bool OnHandleBeforeMenuVisibiltyChanged(bool isVisible) override
    {
        ++onHandleBeforeMenuVisibilityCount_;
        lastVisible_ = isVisible;
        return menuVisibilityRet_;
    }
    void OnHandleLevelModeChanged(HandleLevelMode mode) override
    {
        ++onHandleLevelModeChangedCount_;
        lastMode_ = mode;
    }
    void OnAfterSelectOverlayShow(bool isCreated) override
    {
        ++onAfterShowCount_;
        lastIsCreated_ = isCreated;
    }
    void OnMenuItemAction(OptionMenuActionId, OptionMenuType) override
    {
        ++onMenuItemActionCount_;
    }
    void OnMenuItemAction(OptionMenuActionId, OptionMenuType, const std::string&) override
    {
        ++onMenuItemActionWithInfoCount_;
    }
    void OnCloseOverlay(OptionMenuType, CloseReason, RefPtr<OverlayInfo>) override
    {
        ++onCloseOverlayCount_;
    }
    void OnHandleGlobalEvent(const PointF&, const PointF&, const TouchEvent&) override
    {
        ++onHandleGlobalEventCount_;
    }
    void OnOverlayTouchDown(const TouchEventInfo&) override
    {
        ++onOverlayTouchDownCount_;
    }
    void OnOverlayTouchUp(const TouchEventInfo&) override
    {
        ++onOverlayTouchUpCount_;
    }
    void OnOverlayTouchMove(const TouchEventInfo&) override
    {
        ++onOverlayTouchMoveCount_;
    }
    void OnOverlayClick(const GestureEvent&, bool) override
    {
        ++onOverlayClickCount_;
    }
    void OnHandleMouseEvent(const MouseInfo&) override
    {
        ++onHandleMouseEventCount_;
    }
    void OnHandleMoveStart(const GestureEvent&, bool) override
    {
        ++onHandleMoveStartCount_;
    }
    void OnHandleMove(const RectF&, bool) override
    {
        ++onHandleMoveCount_;
    }
    void OnHandleMoveDone(const RectF&, bool) override
    {
        ++onHandleMoveDoneCount_;
    }
    void OnHandleReverse(bool) override
    {
        ++onHandleReverseCount_;
    }
    void OnHandleIsHidden() override
    {
        ++onHandleIsHiddenCount_;
    }

    bool touchInside_ = false;
    bool registerTouch_ = true;
    bool registerHandle_ = true;
    bool switchMode_ = true;
    bool menuVisibilityRet_ = false;
    bool lastVisible_ = false;
    HandleLevelMode lastMode_ = HandleLevelMode::OVERLAY;
    bool lastIsCreated_ = false;
    int onHandleBeforeMenuVisibilityCount_ = 0;
    int onHandleLevelModeChangedCount_ = 0;
    int onAfterShowCount_ = 0;
    int onMenuItemActionCount_ = 0;
    int onMenuItemActionWithInfoCount_ = 0;
    int onCloseOverlayCount_ = 0;
    int onHandleGlobalEventCount_ = 0;
    int onOverlayTouchDownCount_ = 0;
    int onOverlayTouchUpCount_ = 0;
    int onOverlayTouchMoveCount_ = 0;
    int onOverlayClickCount_ = 0;
    int onHandleMouseEventCount_ = 0;
    int onHandleMoveStartCount_ = 0;
    int onHandleMoveCount_ = 0;
    int onHandleMoveDoneCount_ = 0;
    int onHandleReverseCount_ = 0;
    int onHandleIsHiddenCount_ = 0;
};

// MinStubContainerNine: overrides ONLY the pure virtuals of SelectionContainer plus the virtual
// delegation targets exercised through selection_container_child.cpp. Every non-pure virtual
// body in selection_container.cpp (UnregisterChild, HandleSelectionStart, ProcessSelectionEndCommon,
// ResetAllSelection, RecordSelectedChild, IsSelectAll, HasSelectableText, SortChildList,
// SortSelectionBoundaryChildren, ...) runs the REAL base body.
class MinStubContainerNine : public SelectionContainer {
    DECLARE_ACE_TYPE(MinStubContainerNine, SelectionContainer);
public:
    MinStubContainerNine() = default;
    ~MinStubContainerNine() override = default;

    std::u16string GetSelectionText() override
    {
        return selectionText_;
    }
    RefPtr<FrameNode> GetHostNode() const override
    {
        return hostNode_;
    }
    void CloseSelectOverlay(bool, CloseReason) override
    {
        ++closeOverlayCount_;
    }
    void ProcessOverlay(const OverlayRequest&) override
    {
        ++processOverlayCount_;
    }
    void SwitchToOverlayMode() override
    {
        ++switchToOverlayModeCount_;
    }
    void ToggleMenu() override
    {
        ++toggleMenuCount_;
    }
    void HideMenu(bool, bool) override
    {
        ++hideMenuCount_;
    }
    void DisableMenu() override
    {
        ++disableMenuCount_;
    }
    void UpdateAISelectMenu() override
    {
        ++updateAiMenuCount_;
    }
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
    void UpdateHandleColor() override
    {
        ++updateHandleColorCount_;
    }
    bool SelectOverlayIsOn() override
    {
        ++selectOverlayIsOnCount_;
        return selectOverlayIsOnRet_;
    }
    void HandleOnCopy() override
    {
        ++handleOnCopyCount_;
    }
    void HandleOnSelectAll() override
    {
        ++handleOnSelectAllCount_;
    }
    void HandleOnCopyFromAI(const RefPtr<SelectionContainerChild>&) override
    {
        ++handleOnCopyFromAiCount_;
    }
    bool GetEnableHapticFeedback() const override
    {
        return enableHapticRet_;
    }
    CopyOptions GetCopyOption() const override
    {
        return copyOption_;
    }
    std::optional<Color> GetSelectedBackgroundColor() const override
    {
        return selectedBgColor_;
    }
    void SaveOldSelectedType() override
    {
        ++saveOldSelectedTypeCount_;
    }
    void SetSourceType(SourceType sourceType) override
    {
        ++setSourceTypeCount_;
        lastSourceType_ = sourceType;
    }
    void SetMouseMenuOffset(const OffsetF& offset) override
    {
        ++setMouseMenuOffsetCount_;
        lastMouseMenuOffset_ = offset;
    }
    void OnChildSelectedTypeSave() override
    {
        ++onChildSelectedTypeSaveCount_;
    }
    void OnChildSelectionSpanTypeChanged(int32_t, const ChildSelectionSummary&, const ChildSelectionSummary&) override
    {
        ++onChildSelectionSpanTypeChangedCount_;
    }
    void OnSelectionRangeChanged(const std::vector<std::u16string>& texts,
        const std::vector<ChildSelectionInfo>&) override
    {
        ++onSelectionRangeChangedCount_;
        lastSelectionTextCount_ = static_cast<int32_t>(texts.size());
    }

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    CopyOptions copyOption_ = CopyOptions::None;
    std::optional<Color> selectedBgColor_ = std::nullopt;
    bool enableHapticRet_ = false;
    bool isCurrentMenuVisibleRet_ = true;
    bool isUsingMouseRet_ = false;
    bool selectOverlayIsOnRet_ = false;
    SourceType lastSourceType_ = SourceType::TOUCH;
    OffsetF lastMouseMenuOffset_;
    int32_t lastSelectionTextCount_ = 0;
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
    int handleOnCopyFromAiCount_ = 0;
    int saveOldSelectedTypeCount_ = 0;
    int setSourceTypeCount_ = 0;
    int setMouseMenuOffsetCount_ = 0;
    int onChildSelectedTypeSaveCount_ = 0;
    int onChildSelectionSpanTypeChangedCount_ = 0;
    int onSelectionRangeChangedCount_ = 0;
};

// MinStubChildNine: overrides ONLY the pure virtuals of SelectionContainerChild. The .cpp methods
// under test are never overridden, so their real bodies run.
class MinStubChildNine : public SelectionContainerChild {
    DECLARE_ACE_TYPE(MinStubChildNine, SelectionContainerChild);
public:
    MinStubChildNine() = default;
    ~MinStubChildNine() override = default;

    std::u16string GetSelectionText() override
    {
        return selectionText_;
    }
    RefPtr<FrameNode> GetHostNode() const override
    {
        return hostNode_;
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
        return HandleVisibleContentResult::INVISIBLE;
    }
    std::optional<RectF> GetAncestorNodeViewPortForChild() override
    {
        return std::nullopt;
    }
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
    std::u16string GetSelectAllText() override
    {
        return selectAllText_;
    }
    SelectionIndexRange GetSelectionIndexes() const override
    {
        return { startIndex_, endIndex_ };
    }
    bool HasSelectableText() const override
    {
        return hasSelectableText_;
    }
    bool IsSelectAll() const override
    {
        return isSelectAll_;
    }
    bool CanSelect() const override
    {
        return canSelect_;
    }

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
} // namespace

class SelectOverlayManagerTestNineNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

void SelectOverlayManagerTestNineNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectOverlayManagerTestNineNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

// ===== select_content_overlay_manager.cpp: invoke the lambdas wired by BuildSelectOverlayInfo so
// the RegisterHandleCallback / RegisterTouchCallback / MakeMenuCallback(WithInfo) bodies run. =====

/**
 * @tc.name: ManagerBuildInfoInvokeHandleCallbacksNine001
 * @tc.desc: Test invoking handle callbacks built by BuildSelectOverlayInfo reaches the holder callback.
 * @tc.target: select_content_overlay_manager.cpp:293:0
 * @tc.target: select_content_overlay_manager.cpp:301:0
 * @tc.target: select_content_overlay_manager.cpp:311:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerBuildInfoInvokeHandleCallbacksNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderNine>();
    holder->owner_ = FrameNode::CreateFrameNode("owner", 110, AceType::MakeRefPtr<Pattern>());
    auto cb = AceType::MakeRefPtr<MinCallbackNine>();
    cb->registerHandle_ = true;
    holder->callback_ = cb;
    content.SetHolder(holder);
    auto info = content.BuildSelectOverlayInfo(0);
    EXPECT_NE(info.onHandleMoveStart, nullptr);
    EXPECT_NE(info.onHandleMove, nullptr);
    EXPECT_NE(info.onHandleMoveDone, nullptr);
    EXPECT_NE(info.onHandleReverse, nullptr);
    EXPECT_NE(info.onHandleIsHidden, nullptr);
    GestureEvent gesture;
    info.onHandleMoveStart(gesture, true);
    info.onHandleMove(RectF(1.0f, 2.0f, 3.0f, 4.0f), true);
    info.onHandleMoveDone(RectF(1.0f, 2.0f, 3.0f, 4.0f), false);
    info.onHandleReverse(true);
    info.onHandleIsHidden();
    EXPECT_EQ(cb->onHandleMoveStartCount_, 1);
    EXPECT_EQ(cb->onHandleMoveCount_, 1);
    EXPECT_EQ(cb->onHandleMoveDoneCount_, 1);
    EXPECT_EQ(cb->onHandleReverseCount_, 1);
    EXPECT_EQ(cb->onHandleIsHiddenCount_, 1);
}

/**
 * @tc.name: ManagerBuildInfoInvokeTouchCallbacksNine001
 * @tc.desc: Test invoking touch callbacks built by BuildSelectOverlayInfo reaches the holder callback.
 * @tc.target: select_content_overlay_manager.cpp:341:0
 * @tc.target: select_content_overlay_manager.cpp:353:0
 * @tc.target: select_content_overlay_manager.cpp:361:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerBuildInfoInvokeTouchCallbacksNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderNine>();
    holder->owner_ = FrameNode::CreateFrameNode("owner", 111, AceType::MakeRefPtr<Pattern>());
    auto cb = AceType::MakeRefPtr<MinCallbackNine>();
    cb->registerTouch_ = true;
    holder->callback_ = cb;
    content.SetHolder(holder);
    auto info = content.BuildSelectOverlayInfo(0);
    EXPECT_NE(info.onTouchDown, nullptr);
    EXPECT_NE(info.onClick, nullptr);
    EXPECT_NE(info.onMouseEvent, nullptr);
    TouchEventInfo touchInfo("");
    info.onTouchDown(touchInfo);
    info.onTouchUp(touchInfo);
    info.onTouchMove(touchInfo);
    GestureEvent gesture;
    info.onClick(gesture, false);
    MouseInfo mouse;
    info.onMouseEvent(mouse);
    EXPECT_EQ(cb->onOverlayTouchDownCount_, 1);
    EXPECT_EQ(cb->onOverlayTouchUpCount_, 1);
    EXPECT_EQ(cb->onOverlayTouchMoveCount_, 1);
    EXPECT_EQ(cb->onOverlayClickCount_, 1);
    EXPECT_EQ(cb->onHandleMouseEventCount_, 1);
}

/**
 * @tc.name: ManagerBuildInfoInvokeMenuCallbacksNine001
 * @tc.desc: Test invoking menu callbacks built by MakeMenuCallback(WithInfo) reaches the holder callback.
 * @tc.target: select_content_overlay_manager.cpp:374:0
 * @tc.target: select_content_overlay_manager.cpp:391:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerBuildInfoInvokeMenuCallbacksNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderNine>();
    holder->owner_ = FrameNode::CreateFrameNode("owner", 112, AceType::MakeRefPtr<Pattern>());
    auto cb = AceType::MakeRefPtr<MinCallbackNine>();
    holder->callback_ = cb;
    content.SetHolder(holder);
    auto info = content.BuildSelectOverlayInfo(0);
    EXPECT_NE(info.menuCallback.onCopy, nullptr);
    EXPECT_NE(info.menuCallback.onPaste, nullptr);
    EXPECT_NE(info.menuCallback.onAIMenuOption, nullptr);
    info.menuCallback.onCopy();
    info.menuCallback.onPaste();
    info.menuCallback.onCut();
    info.menuCallback.onSelectAll();
    info.menuCallback.onAIMenuOption("label");
    EXPECT_EQ(cb->onMenuItemActionCount_, 4);
    EXPECT_EQ(cb->onMenuItemActionWithInfoCount_, 1);
}

/**
 * @tc.name: ManagerSetHolderFirstAndEqualIdNine001
 * @tc.desc: Test SetHolder binds the first holder and short-circuits when the same owner id is set again.
 * @tc.target: select_content_overlay_manager.cpp:132:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerSetHolderFirstAndEqualIdNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderNine>();
    holder->owner_ = FrameNode::CreateFrameNode("owner", 120, AceType::MakeRefPtr<Pattern>());
    holder->callback_ = AceType::MakeRefPtr<MinCallbackNine>();
    content.SetHolder(holder);
    EXPECT_EQ(content.selectOverlayHolder_, holder);
    EXPECT_TRUE(content.HasHolder(holder->GetOwnerId()));
    content.SetHolder(holder);
    EXPECT_EQ(content.selectOverlayHolder_, holder);
    EXPECT_FALSE(content.HasHolder(99999));
}

/**
 * @tc.name: ManagerSetHolderResetSelectionOnDifferentOwnerNine001
 * @tc.desc: Test SetHolder resets selection and fires the legacy callback when a different owner arrives.
 * @tc.target: select_content_overlay_manager.cpp:126:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerSetHolderResetSelectionOnDifferentOwnerNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holderA = AceType::MakeRefPtr<MinHolderNine>();
    holderA->owner_ = FrameNode::CreateFrameNode("ownerA", 121, AceType::MakeRefPtr<Pattern>());
    holderA->callback_ = AceType::MakeRefPtr<MinCallbackNine>();
    content.SetHolder(holderA);
    bool legacyFired = false;
    content.legacyManagerCallbacks_.selectionResetCallback = [&legacyFired]() { legacyFired = true; };
    content.selectionHoldId_ = 5;
    HoldSelectionInfo holdInfo;
    holdInfo.checkTouchInArea = [](const PointF&, bool) { return false; };
    holdInfo.resetSelectionCallback = []() {};
    content.holdSelectionInfo_ = holdInfo;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    auto holderB = AceType::MakeRefPtr<MinHolderNine>();
    holderB->owner_ = FrameNode::CreateFrameNode("ownerB", 122, AceType::MakeRefPtr<Pattern>());
    holderB->callback_ = AceType::MakeRefPtr<MinCallbackNine>();
    content.SetHolder(holderB);
    EXPECT_TRUE(legacyFired);
    EXPECT_EQ(content.selectionHoldId_, -1);
    EXPECT_EQ(content.selectOverlayHolder_, holderB);
}

/**
 * @tc.name: ManagerSwitchToHandleModeForceChangeNine001
 * @tc.desc: Test SwitchToHandleMode with forceChange skips the mode check and stops at the null handle node.
 * @tc.target: select_content_overlay_manager.cpp:446:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerSwitchToHandleModeForceChangeNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderNine>();
    auto cb = AceType::MakeRefPtr<MinCallbackNine>();
    cb->switchMode_ = false;
    holder->callback_ = cb;
    content.selectOverlayHolder_ = holder;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->handleLevelMode = HandleLevelMode::EMBED;
    content.SwitchToHandleMode(HandleLevelMode::OVERLAY, true);
    EXPECT_EQ(cb->onHandleLevelModeChangedCount_, 1);
    EXPECT_EQ(cb->lastMode_, HandleLevelMode::OVERLAY);
    EXPECT_EQ(content.shareOverlayInfo_->handleLevelMode, HandleLevelMode::OVERLAY);
}

/**
 * @tc.name: ManagerMarkInfoChangeViewportWithViewPortNine001
 * @tc.desc: Test MarkInfoChange with DIRTY_VIEWPORT converts the holder viewport when no menu pattern exists.
 * @tc.target: select_content_overlay_manager.cpp:486:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerMarkInfoChangeViewportWithViewPortNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderNine>();
    holder->ancestorViewPort_ = RectF(10.0f, 20.0f, 30.0f, 40.0f);
    holder->callback_ = AceType::MakeRefPtr<MinCallbackNine>();
    content.selectOverlayHolder_ = holder;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    auto overlayNode = FrameNode::CreateFrameNode("overlay", 200, AceType::MakeRefPtr<Pattern>());
    overlayNode->MountToParent(root);
    content.selectOverlayNode_ = overlayNode;
    EXPECT_TRUE(content.IsOpen());
    content.MarkInfoChange(DIRTY_VIEWPORT);
    EXPECT_EQ(holder->onHandleMarkInfoChangeCount_, 1);
}

/**
 * @tc.name: ManagerFindWindowSceneNonSceneBoardNine001
 * @tc.desc: Test FindWindowScene returns the root node when the container is not a scene-board window.
 * @tc.target: select_content_overlay_manager.cpp:810:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerFindWindowSceneNonSceneBoardNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto target = FrameNode::CreateFrameNode("target", 130, AceType::MakeRefPtr<Pattern>());
    auto result = content.FindWindowScene(target);
    EXPECT_EQ(result, root);
}

/**
 * @tc.name: ManagerIsTouchAtHandleAndHandleLevelAreaNine001
 * @tc.desc: Test IsTouchAtHandle and IsTouchInHandleLevelOverlayArea return false with no handle node pattern.
 * @tc.target: select_content_overlay_manager.cpp:1140:0
 * @tc.target: select_content_overlay_manager.cpp:1302:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerIsTouchAtHandleAndHandleLevelAreaNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = true;
    auto handleNode = FrameNode::CreateFrameNode("handle", 131, AceType::MakeRefPtr<Pattern>());
    content.handleNode_ = handleNode;
    EXPECT_FALSE(content.IsTouchInHandleLevelOverlayArea(PointF(1.0f, 1.0f)));
    EXPECT_FALSE(content.IsTouchAtHandle(PointF(1.0f, 1.0f), PointF(1.0f, 1.0f)));
}

/**
 * @tc.name: ManagerGetContainerModalRootNoContainerModalNine001
 * @tc.desc: Test GetContainerModalRoot returns null when the root window is not container-modal.
 * @tc.target: select_content_overlay_manager.cpp:1428:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerGetContainerModalRootNoContainerModalNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderNine>();
    holder->enableContainerModal_ = true;
    content.selectOverlayHolder_ = holder;
    EXPECT_EQ(content.GetContainerModalRoot(), nullptr);
}

/**
 * @tc.name: ManagerCloseCurrentAndWithOverlayIdNine001
 * @tc.desc: Test CloseCurrent returns false without nodes and CloseWithOverlayId skips when not open or id mismatches.
 * @tc.target: select_content_overlay_manager.cpp:927:0
 * @tc.target: select_content_overlay_manager.cpp:935:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ManagerCloseCurrentAndWithOverlayIdNine001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderNine>();
    holder->owner_ = FrameNode::CreateFrameNode("owner", 140, AceType::MakeRefPtr<Pattern>());
    holder->callback_ = AceType::MakeRefPtr<MinCallbackNine>();
    content.selectOverlayHolder_ = holder;
    EXPECT_FALSE(content.CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    auto overlayNode = FrameNode::CreateFrameNode("overlay", 141, AceType::MakeRefPtr<Pattern>());
    overlayNode->MountToParent(root);
    content.selectOverlayNode_ = overlayNode;
    EXPECT_TRUE(content.IsOpen());
    content.CloseWithOverlayId(99999, CloseReason::CLOSE_REASON_NORMAL, false);
    EXPECT_TRUE(content.IsOpen());
}

// ===== selection_container.cpp: real bodies driven through MinStubContainerNine / MinStubChildNine. =====

/**
 * @tc.name: ContainerResetAllSelectionClearsChildrenNine001
 * @tc.desc: Test ResetAllSelection clears registered children with text and resets selection state.
 * @tc.target: selection_container.cpp:503:0
 * @tc.target: selection_container.cpp:509:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ContainerResetAllSelectionClearsChildrenNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 150, AceType::MakeRefPtr<Pattern>());
    child->selectionText_ = u"hello";
    RefPtr<SelectionContainerChild> baseChild = child;
    container->RegisterChild(baseChild);
    container->selectionStartChild_ = child;
    container->selectionEndChild_ = child;
    container->hasSelectionStartEvent_ = true;
    container->ResetAllSelection();
    EXPECT_EQ(child->selectTextCount_, 1);
    EXPECT_FALSE(container->hasSelectionStartEvent_);
    EXPECT_EQ(container->selectionStartIndex_, -1);
    EXPECT_TRUE(container->selectedChildren_.empty());
}

/**
 * @tc.name: ContainerCollectAndNotifySelectionChangeNine001
 * @tc.desc: Test CollectAndNotifySelectionChange gathers child text and forwards the range to the holder.
 * @tc.target: selection_container.cpp:527:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ContainerCollectAndNotifySelectionChangeNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 151, AceType::MakeRefPtr<Pattern>());
    child->selectionText_ = u"sel";
    RefPtr<SelectionContainerChild> baseChild = child;
    container->RegisterChild(baseChild);
    EXPECT_EQ(container->onSelectionRangeChangedCount_, 0);
    container->CollectAndNotifySelectionChange();
    EXPECT_EQ(container->onSelectionRangeChangedCount_, 1);
    EXPECT_EQ(container->lastSelectionTextCount_, 1);
}

/**
 * @tc.name: ContainerRecordSelectedChildClearsOldNine001
 * @tc.desc: Test RecordSelectedChild clears previously recorded children and records the new boundary.
 * @tc.target: selection_container.cpp:552:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ContainerRecordSelectedChildClearsOldNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto childA = AceType::MakeRefPtr<MinStubChildNine>();
    childA->hostNode_ = FrameNode::CreateFrameNode("childA", 152, AceType::MakeRefPtr<Pattern>());
    auto childB = AceType::MakeRefPtr<MinStubChildNine>();
    childB->hostNode_ = FrameNode::CreateFrameNode("childB", 153, AceType::MakeRefPtr<Pattern>());
    RefPtr<SelectionContainerChild> baseA = childA;
    RefPtr<SelectionContainerChild> baseB = childB;
    container->RegisterChild(baseA);
    container->RegisterChild(baseB);
    container->RecordSelectedChild(childA);
    EXPECT_EQ(container->GetSelectionStartChild(), childA);
    container->RecordSelectedChild(childB);
    EXPECT_EQ(container->GetSelectionStartChild(), childB);
    EXPECT_EQ(container->GetSelectionEndChild(), childB);
    EXPECT_EQ(childA->selectTextCount_, 1);
}

/**
 * @tc.name: ContainerIsSelectAllArmsNine001
 * @tc.desc: Test IsSelectAll returns true when all selectable children are fully selected and false otherwise.
 * @tc.target: selection_container.cpp:579:0
 * @tc.target: selection_container.cpp:586:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ContainerIsSelectAllArmsNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto childAll = AceType::MakeRefPtr<MinStubChildNine>();
    childAll->hostNode_ = FrameNode::CreateFrameNode("childAll", 154, AceType::MakeRefPtr<Pattern>());
    childAll->hasSelectableText_ = true;
    childAll->isSelectAll_ = true;
    RefPtr<SelectionContainerChild> baseAll = childAll;
    container->RegisterChild(baseAll);
    EXPECT_TRUE(container->IsSelectAll());
    childAll->isSelectAll_ = false;
    EXPECT_FALSE(container->IsSelectAll());
    EXPECT_TRUE(container->HasSelectableText());
}

/**
 * @tc.name: ContainerHasSelectableTextAndBoundaryChildNine001
 * @tc.desc: Test HasSelectableText reflects children and UpdateSelectionBoundaryChild sets both boundaries.
 * @tc.target: selection_container.cpp:596:0
 * @tc.target: selection_container.cpp:608:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ContainerHasSelectableTextAndBoundaryChildNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    EXPECT_FALSE(container->HasSelectableText());
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 155, AceType::MakeRefPtr<Pattern>());
    child->hasSelectableText_ = true;
    RefPtr<SelectionContainerChild> baseChild = child;
    container->RegisterChild(baseChild);
    EXPECT_TRUE(container->HasSelectableText());
    container->UpdateSelectionBoundaryChild(child);
    EXPECT_EQ(container->GetSelectionStartChild(), child);
    EXPECT_EQ(container->GetSelectionEndChild(), child);
}

/**
 * @tc.name: ContainerSortChildListAndRefreshNine001
 * @tc.desc: Test RefreshChildSortResult reorders registered children and clears the dirty flag.
 * @tc.target: selection_container.cpp:622:0
 * @tc.target: selection_container.cpp:663:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ContainerSortChildListAndRefreshNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto childA = AceType::MakeRefPtr<MinStubChildNine>();
    childA->hostNode_ = FrameNode::CreateFrameNode("childA", 156, AceType::MakeRefPtr<Pattern>());
    auto childB = AceType::MakeRefPtr<MinStubChildNine>();
    childB->hostNode_ = FrameNode::CreateFrameNode("childB", 157, AceType::MakeRefPtr<Pattern>());
    RefPtr<SelectionContainerChild> baseA = childA;
    RefPtr<SelectionContainerChild> baseB = childB;
    container->RegisterChild(baseA);
    container->RegisterChild(baseB);
    container->sortDirty_ = true;
    auto list = container->GetChildList();
    EXPECT_EQ(list.size(), 2);
    EXPECT_FALSE(container->sortDirty_);
    container->registeredChildList_.clear();
    container->RefreshChildSortResult();
    EXPECT_FALSE(container->sortDirty_);
}

/**
 * @tc.name: ContainerNotifyPropertyUpdateAndBetweenSelectedNine001
 * @tc.desc: Test NotifyRegisteredChildrenPropertyUpdate iterates children and BetweenSelectedPosition scans them.
 * @tc.target: selection_container.cpp:568:0
 * @tc.target: selection_container.cpp:468:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ContainerNotifyPropertyUpdateAndBetweenSelectedNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 158, AceType::MakeRefPtr<Pattern>());
    RefPtr<SelectionContainerChild> baseChild = child;
    container->RegisterChild(baseChild);
    container->NotifyRegisteredChildrenPropertyUpdate(0);
    EXPECT_FALSE(container->BetweenSelectedPosition(Offset(1.0f, 1.0f)));
}

// ===== selection_container_child.cpp: parentContainer delegation arms driven through MinStubChildNine
// with MinStubContainerNine set as the parent. =====

/**
 * @tc.name: ChildHandleOnCopySelectAllCopyFromAIDelegatesNine001
 * @tc.desc: Test HandleOnCopy/HandleOnSelectAll/HandleOnCopyFromAI delegate to the parent container.
 * @tc.target: selection_container_child.cpp:709:0
 * @tc.target: selection_container_child.cpp:724:0
 * @tc.target: selection_container_child.cpp:737:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ChildHandleOnCopySelectAllCopyFromAIDelegatesNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 160, AceType::MakeRefPtr<Pattern>());
    child->SetSelectionContainer(container);
    EXPECT_TRUE(child->HandleOnCopy());
    EXPECT_TRUE(child->HandleOnSelectAll());
    child->HandleOnCopyFromAI();
    EXPECT_EQ(container->handleOnCopyCount_, 1);
    EXPECT_EQ(container->handleOnSelectAllCount_, 1);
    EXPECT_EQ(container->handleOnCopyFromAiCount_, 1);
}

/**
 * @tc.name: ChildSelectOverlayIsOnDelegatesNine001
 * @tc.desc: Test SelectOverlayIsOn delegates to the parent container and returns its value.
 * @tc.target: selection_container_child.cpp:668:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ChildSelectOverlayIsOnDelegatesNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    container->selectOverlayIsOnRet_ = true;
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 161, AceType::MakeRefPtr<Pattern>());
    child->SetSelectionContainer(container);
    EXPECT_TRUE(child->SelectOverlayIsOn());
    EXPECT_EQ(container->selectOverlayIsOnCount_, 1);
}

/**
 * @tc.name: ChildNotifySourceTypeAndMouseMenuOffsetDelegatesNine001
 * @tc.desc: Test NotifySourceTypeChanged and SetMouseMenuOffset delegate to the parent container.
 * @tc.target: selection_container_child.cpp:850:0
 * @tc.target: selection_container_child.cpp:865:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ChildNotifySourceTypeAndMouseMenuOffsetDelegatesNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 162, AceType::MakeRefPtr<Pattern>());
    child->SetSelectionContainer(container);
    child->NotifySourceTypeChanged(SourceType::MOUSE);
    child->SetMouseMenuOffset(OffsetF(5.0f, 6.0f));
    EXPECT_EQ(container->setSourceTypeCount_, 1);
    EXPECT_EQ(container->lastSourceType_, SourceType::MOUSE);
    EXPECT_EQ(container->setMouseMenuOffsetCount_, 1);
    EXPECT_EQ(container->lastMouseMenuOffset_, OffsetF(5.0f, 6.0f));
}

/**
 * @tc.name: ChildIsContainerShiftFlagSetDelegatesNine001
 * @tc.desc: Test IsContainerShiftFlagSet reads the parent container shift flag through delegation.
 * @tc.target: selection_container_child.cpp:809:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ChildIsContainerShiftFlagSetDelegatesNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 163, AceType::MakeRefPtr<Pattern>());
    child->SetSelectionContainer(container);
    EXPECT_FALSE(child->IsContainerShiftFlagSet());
    container->SetShiftFlag(true);
    EXPECT_TRUE(child->IsContainerShiftFlagSet());
}

/**
 * @tc.name: ChildRecordSelectedChildAndNotifySelectedTypeSaveNine001
 * @tc.desc: Test RecordSelectedChild and NotifySelectedTypeSave delegate to the parent container.
 * @tc.target: selection_container_child.cpp:820:0
 * @tc.target: selection_container_child.cpp:893:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ChildRecordSelectedChildAndNotifySelectedTypeSaveNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 164, AceType::MakeRefPtr<Pattern>());
    child->SetSelectionContainer(container);
    child->RecordSelectedChild();
    EXPECT_EQ(container->GetSelectionStartChild(), child);
    child->NotifySelectedTypeSave();
    EXPECT_EQ(container->onChildSelectedTypeSaveCount_, 1);
}

/**
 * @tc.name: ChildNotifyContainerSpanTypeChangedEqualAndChangeNine001
 * @tc.desc: Test NotifyContainerSelectionSpanTypeChanged early-returns on equal summary and delegates on change.
 * @tc.target: selection_container_child.cpp:908:0
 * @tc.target: selection_container_child.cpp:915:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ChildNotifyContainerSpanTypeChangedEqualAndChangeNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 165, AceType::MakeRefPtr<Pattern>());
    child->SetSelectionContainer(container);
    ChildSelectionSummary sameSummary;
    child->NotifyContainerSelectionSpanTypeChanged(sameSummary);
    EXPECT_EQ(container->onChildSelectionSpanTypeChangedCount_, 0);
    ChildSelectionSummary changedSummary;
    changedSummary.contributes = true;
    child->NotifyContainerSelectionSpanTypeChanged(changedSummary);
    EXPECT_EQ(container->onChildSelectionSpanTypeChangedCount_, 1);
}

/**
 * @tc.name: ChildResetAllSelectionAndMarkChildSortDirtyNine001
 * @tc.desc: Test ResetAllSelection and MarkChildSortDirty delegate to the parent container.
 * @tc.target: selection_container_child.cpp:694:0
 * @tc.target: selection_container_child.cpp:752:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ChildResetAllSelectionAndMarkChildSortDirtyNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 166, AceType::MakeRefPtr<Pattern>());
    child->SetSelectionContainer(container);
    container->hasSelectionStartEvent_ = true;
    child->ResetAllSelection();
    EXPECT_FALSE(container->hasSelectionStartEvent_);
    child->MarkChildSortDirty();
    EXPECT_TRUE(container->sortDirty_);
}

/**
 * @tc.name: ChildHasScrollableParentAndTriggerScrollNine001
 * @tc.desc: Test HasScrollableParent, IsTriggerParentToScroll and TriggerScrollableParentToScroll delegate.
 * @tc.target: selection_container_child.cpp:562:0
 * @tc.target: selection_container_child.cpp:549:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestNineNg, ChildHasScrollableParentAndTriggerScrollNine001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerNine>();
    auto child = AceType::MakeRefPtr<MinStubChildNine>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", 167, AceType::MakeRefPtr<Pattern>());
    child->SetSelectionContainer(container);
    child->TriggerScrollableParentToScroll(OffsetF(1.0f, 2.0f), false);
    child->StopMouseSelectionTracking(OffsetF(3.0f, 4.0f));
    EXPECT_FALSE(child->HasScrollableParent());
    EXPECT_FALSE(child->IsTriggerParentToScroll());
}
} // namespace OHOS::Ace::NG
