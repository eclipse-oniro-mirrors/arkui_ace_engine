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

// MinHolderEight: a SelectOverlayHolder whose collaborators are configurable so the real
// SelectContentOverlayManager bodies (BuildSelectOverlayInfo, UpdateStatusInfos,
// RegisterHandleCallback, RegisterTouchCallback, MakeMenuCallback, UpdateSelectOverlayInfoInternal,
// CloseInternal, HandleMenuVisibilityChanged, NotifySelectOverlayShow, ...) run against a
// non-null holder + callback. Counters prove the holder hooks fired; they never replace a real
// .cpp method under test.
class MinHolderEight : public SelectOverlayHolder {
    DECLARE_ACE_TYPE(MinHolderEight, SelectOverlayHolder);
public:
    MinHolderEight() = default;
    ~MinHolderEight() override = default;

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

// MinCallbackEight: a SelectOverlayCallback implementing the pure-virtual CheckTouchInHostNode and
// exposing configurable returns / counters for the manager paths that consult a callback
// (RegisterHandleCallback, RegisterTouchCallback, HandleMenuVisibilityChanged, SetTextSelectionClearPolicy,
// CloseInternal, NotifySelectOverlayShow).
class MinCallbackEight : public SelectOverlayCallback {
    DECLARE_ACE_TYPE(MinCallbackEight, SelectOverlayCallback);
public:
    MinCallbackEight() = default;
    ~MinCallbackEight() override = default;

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
    void OnCloseOverlay(OptionMenuType, CloseReason, RefPtr<OverlayInfo>) override
    {
        ++onCloseOverlayCount_;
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
    int onCloseOverlayCount_ = 0;
};

// MinStubContainerEight: overrides ONLY the pure virtuals of SelectionContainer so every non-pure
// virtual body in selection_container.cpp (UnregisterChild, HandleSelectionStart 4-arg overload,
// ProcessSelectionEndCommon, ProcessHandleMoveSelectionEnd, UpdateSelectionMovingChild,
// SortSelectionBoundaryChildren, ...) runs the REAL base body. Mirrors MinStubContainerSix.
class MinStubContainerEight : public SelectionContainer {
    DECLARE_ACE_TYPE(MinStubContainerEight, SelectionContainer);
public:
    MinStubContainerEight() = default;
    ~MinStubContainerEight() override = default;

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

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    CopyOptions copyOption_ = CopyOptions::None;
    std::optional<Color> selectedBgColor_ = std::nullopt;
    bool enableHapticRet_ = false;
    bool isCurrentMenuVisibleRet_ = true;
    bool isUsingMouseRet_ = false;
    bool selectOverlayIsOnRet_ = false;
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
};

// MinStubChildEight: overrides ONLY the pure virtuals of SelectionContainerChild (mirrors
// MinStubChildSix). The .cpp methods under test are never overridden, so their real bodies run.
class MinStubChildEight : public SelectionContainerChild {
    DECLARE_ACE_TYPE(MinStubChildEight, SelectionContainerChild);
public:
    MinStubChildEight() = default;
    ~MinStubChildEight() override = default;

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

class SelectOverlayManagerTestEightNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

void SelectOverlayManagerTestEightNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectOverlayManagerTestEightNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

// ===== select_content_overlay_manager.cpp: BuildSelectOverlayInfo drives UpdateStatusInfos,
// RegisterHandleCallback, RegisterTouchCallback, MakeMenuCallback(WithInfo),
// UpdateSelectOverlayInfoInternal and GetOwnerDebugInfo in one real call. =====

/**
 * @tc.name: ManagerBuildSelectOverlayInfoFullRunEight001
 * @tc.desc: Test BuildSelectOverlayInfo builds callbacks and runs holder hooks end to end.
 * @tc.target: select_content_overlay_manager.cpp:253:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerBuildSelectOverlayInfoFullRunEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    auto owner = FrameNode::CreateFrameNode("owner", 100, AceType::MakeRefPtr<Pattern>());
    holder->owner_ = owner;
    holder->callback_ = AceType::MakeRefPtr<MinCallbackEight>();
    content.SetHolder(holder);
    auto info = content.BuildSelectOverlayInfo(0);
    EXPECT_TRUE(info.isUseOverlayNG);
    EXPECT_NE(info.menuCallback.onCopy, nullptr);
    EXPECT_NE(info.menuCallback.onPaste, nullptr);
    EXPECT_NE(info.menuCallback.onAIMenuOption, nullptr);
    EXPECT_FALSE(info.firstHandle.isShow);
    EXPECT_FALSE(info.secondHandle.isShow);
    EXPECT_EQ(holder->onUpdateOverlayInfoCount_, 1);
    EXPECT_EQ(holder->onUpdateMenuInfoCount_, 1);
}

/**
 * @tc.name: ManagerUpdateStatusInfosHandlesSetEight001
 * @tc.desc: Test UpdateStatusInfos copies handle infos when holder returns real SelectHandleInfo.
 * @tc.target: select_content_overlay_manager.cpp:261:1
 * @tc.target: select_content_overlay_manager.cpp:266:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerUpdateStatusInfosHandlesSetEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    holder->owner_ = FrameNode::CreateFrameNode("owner", 101, AceType::MakeRefPtr<Pattern>());
    holder->callback_ = AceType::MakeRefPtr<MinCallbackEight>();
    SelectHandleInfo first;
    first.isShow = true;
    SelectHandleInfo second;
    second.isShow = true;
    holder->firstHandle_ = first;
    holder->secondHandle_ = second;
    content.selectOverlayHolder_ = holder;
    SelectOverlayInfo info;
    content.UpdateStatusInfos(info);
    EXPECT_TRUE(info.firstHandle.isShow);
    EXPECT_TRUE(info.secondHandle.isShow);
    EXPECT_EQ(info.callerFrameNode, holder->owner_);
}

/**
 * @tc.name: ManagerRegisterHandleCallbackNotRegisteredSkipsEight001
 * @tc.desc: Test RegisterHandleCallback skips lambda setup when IsRegisterHandleCallback is false.
 * @tc.target: select_content_overlay_manager.cpp:287:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerRegisterHandleCallbackNotRegisteredSkipsEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    auto cb = AceType::MakeRefPtr<MinCallbackEight>();
    cb->registerHandle_ = false;
    holder->callback_ = cb;
    content.selectOverlayHolder_ = holder;
    SelectOverlayInfo info;
    content.RegisterHandleCallback(info);
    EXPECT_EQ(info.onHandleMoveStart, nullptr);
    EXPECT_EQ(info.onHandleMove, nullptr);
    EXPECT_EQ(info.onHandleReverse, nullptr);
}

/**
 * @tc.name: ManagerRegisterTouchCallbackNotRegisteredSkipsEight001
 * @tc.desc: Test RegisterTouchCallback skips lambda setup when IsRegisterTouchCallback is false.
 * @tc.target: select_content_overlay_manager.cpp:337:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerRegisterTouchCallbackNotRegisteredSkipsEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    auto cb = AceType::MakeRefPtr<MinCallbackEight>();
    cb->registerTouch_ = false;
    holder->callback_ = cb;
    content.selectOverlayHolder_ = holder;
    SelectOverlayInfo info;
    content.RegisterTouchCallback(info);
    EXPECT_EQ(info.onTouchDown, nullptr);
    EXPECT_EQ(info.onTouchUp, nullptr);
    EXPECT_EQ(info.onClick, nullptr);
    EXPECT_EQ(info.onMouseEvent, nullptr);
}

/**
 * @tc.name: ManagerUpdateSelectOverlayInfoInternalContainerModalEight001
 * @tc.desc: Test UpdateSelectOverlayInfoInternal converts rects and handles mouse offset when container modal enabled.
 * @tc.target: select_content_overlay_manager.cpp:1363:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerUpdateSelectOverlayInfoInternalContainerModalEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    holder->enableContainerModal_ = true;
    holder->owner_ = FrameNode::CreateFrameNode("owner", 102, AceType::MakeRefPtr<Pattern>());
    content.selectOverlayHolder_ = holder;
    SelectOverlayInfo info;
    info.ancestorViewPort = RectF(10.0f, 20.0f, 30.0f, 40.0f);
    info.selectArea = RectF(1.0f, 2.0f, 3.0f, 4.0f);
    info.firstHandle.isShow = true;
    info.secondHandle.isShow = true;
    info.isUsingMouse = true;
    info.rightClickOffset = OffsetF(5.0f, 6.0f);
    content.UpdateSelectOverlayInfoInternal(info);
    EXPECT_EQ(info.selectArea.GetOffset(), OffsetF(1.0f, 2.0f));
    EXPECT_EQ(info.rightClickOffset, OffsetF(5.0f, 6.0f));
}

/**
 * @tc.name: ManagerRevertRectRelativeToRootBothArmsEight001
 * @tc.desc: Test RevertRectRelativeToRoot returns early for EMBED and adds offset for OVERLAY.
 * @tc.target: select_content_overlay_manager.cpp:1417:1
 * @tc.target: select_content_overlay_manager.cpp:1419:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerRevertRectRelativeToRootBothArmsEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->handleLevelMode = HandleLevelMode::EMBED;
    RectF rect(1.0f, 2.0f, 3.0f, 4.0f);
    content.RevertRectRelativeToRoot(rect);
    EXPECT_EQ(rect.GetOffset(), OffsetF(1.0f, 2.0f));
    content.shareOverlayInfo_->handleLevelMode = HandleLevelMode::OVERLAY;
    RectF rect2(1.0f, 2.0f, 3.0f, 4.0f);
    content.RevertRectRelativeToRoot(rect2);
    EXPECT_EQ(rect2.GetOffset(), OffsetF(1.0f, 2.0f));
}

/**
 * @tc.name: ManagerHandleSelectionEventNotAcceptSkipsEight001
 * @tc.desc: Test HandleSelectionEvent skips reset when the event is not accepted by the filter.
 * @tc.target: select_content_overlay_manager.cpp:1151:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerHandleSelectionEventNotAcceptSkipsEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    HoldSelectionInfo info;
    info.eventFilter = [](SourceType, TouchType) { return false; };
    info.checkTouchInArea = [](const PointF&, bool) { return false; };
    info.resetSelectionCallback = []() {};
    content.SetHoldSelectionCallback(2, info);
    EXPECT_EQ(content.selectionHoldId_, 2);
    TouchEvent touch;
    touch.sourceType = SourceType::TOUCH;
    touch.type = TouchType::DOWN;
    content.HandleSelectionEvent(PointF(1.0f, 1.0f), touch);
    EXPECT_EQ(content.selectionHoldId_, 2);
}

/**
 * @tc.name: ManagerHandleSelectionEventOutsideResetEight001
 * @tc.desc: Test HandleSelectionEvent resets selection when an accepted DOWN lands outside the area.
 * @tc.target: select_content_overlay_manager.cpp:1153:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerHandleSelectionEventOutsideResetEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    bool resetFired = false;
    HoldSelectionInfo info;
    info.checkTouchInArea = [](const PointF&, bool) { return false; };
    info.resetSelectionCallback = [&resetFired]() { resetFired = true; };
    content.SetHoldSelectionCallback(3, info);
    EXPECT_EQ(content.selectionHoldId_, 3);
    TouchEvent touch;
    touch.sourceType = SourceType::MOUSE;
    touch.type = TouchType::DOWN;
    content.HandleSelectionEvent(PointF(50.0f, 50.0f), touch);
    EXPECT_TRUE(resetFired);
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: ManagerSetHoldSelectionCallbackEqualIdSkipsEight001
 * @tc.desc: Test SetHoldSelectionCallback skips when the id equals the current selectionHoldId_.
 * @tc.target: select_content_overlay_manager.cpp:1170:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerSetHoldSelectionCallbackEqualIdSkipsEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    HoldSelectionInfo info;
    info.checkTouchInArea = [](const PointF&, bool) { return false; };
    info.resetSelectionCallback = []() {};
    content.SetHoldSelectionCallback(4, info);
    EXPECT_EQ(content.selectionHoldId_, 4);
    bool secondResetFired = false;
    HoldSelectionInfo info2;
    info2.resetSelectionCallback = [&secondResetFired]() { secondResetFired = true; };
    content.SetHoldSelectionCallback(4, info2);
    EXPECT_FALSE(secondResetFired);
    EXPECT_EQ(content.selectionHoldId_, 4);
}

/**
 * @tc.name: ManagerRemoveHoldSelectionCallbackEqualResetsEight001
 * @tc.desc: Test RemoveHoldSelectionCallback resets state when the id matches selectionHoldId_.
 * @tc.target: select_content_overlay_manager.cpp:1214:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerRemoveHoldSelectionCallbackEqualResetsEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    HoldSelectionInfo info;
    info.checkTouchInArea = [](const PointF&, bool) { return false; };
    info.resetSelectionCallback = []() {};
    content.SetHoldSelectionCallback(6, info);
    EXPECT_EQ(content.selectionHoldId_, 6);
    content.RemoveHoldSelectionCallback(6);
    EXPECT_EQ(content.selectionHoldId_, -1);
    EXPECT_FALSE(content.holdSelectionInfo_.has_value());
}

/**
 * @tc.name: ManagerSetTextSelectionClearPolicyDelegatesEight001
 * @tc.desc: Test SetTextSelectionClearPolicy stores the policy and forwards it to the holder callback.
 * @tc.target: select_content_overlay_manager.cpp:1206:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerSetTextSelectionClearPolicyDelegatesEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    auto cb = AceType::MakeRefPtr<MinCallbackEight>();
    holder->callback_ = cb;
    content.selectOverlayHolder_ = holder;
    content.SetTextSelectionClearPolicy(TextSelectionClearPolicy::CLEAR_SELECTED_TEXT_ON_EXTERNAL_TOUCH);
    EXPECT_EQ(content.textSelectionClearPolicy_.value(),
        TextSelectionClearPolicy::CLEAR_SELECTED_TEXT_ON_EXTERNAL_TOUCH);
    EXPECT_EQ(cb->clearPolicy_, TextSelectionClearPolicy::CLEAR_SELECTED_TEXT_ON_EXTERNAL_TOUCH);
}

/**
 * @tc.name: ManagerMarkInfoChangeViewportNoMenuPatternEight001
 * @tc.desc: Test MarkInfoChange with DIRTY_VIEWPORT runs HandleDirtyViewPort and holder mark-info hook, no menu.
 * @tc.target: select_content_overlay_manager.cpp:548:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerMarkInfoChangeViewportNoMenuPatternEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    holder->callback_ = AceType::MakeRefPtr<MinCallbackEight>();
    content.selectOverlayHolder_ = holder;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    auto overlayNode = FrameNode::CreateFrameNode("overlay", 200, AceType::MakeRefPtr<Pattern>());
    overlayNode->MountToParent(root);
    content.selectOverlayNode_ = overlayNode;
    EXPECT_TRUE(content.IsOpen());
    content.MarkInfoChange(DIRTY_VIEWPORT);
    EXPECT_EQ(holder->onHandleMarkInfoChangeCount_, 1);
    EXPECT_EQ(content.shareOverlayInfo_->containerModalOffset, OffsetF(0.0f, 0.0f));
}

/**
 * @tc.name: ManagerMarkSelectOverlayDirtyMountedNodeEight001
 * @tc.desc: Test MarkSelectOverlayDirty marks the mounted select overlay node when the overlay is open.
 * @tc.target: select_content_overlay_manager.cpp:560:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerMarkSelectOverlayDirtyMountedNodeEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    auto overlayNode = FrameNode::CreateFrameNode("overlay", 201, AceType::MakeRefPtr<Pattern>());
    overlayNode->MountToParent(root);
    content.selectOverlayNode_ = overlayNode;
    EXPECT_TRUE(content.IsOpen());
    content.MarkSelectOverlayDirty(PROPERTY_UPDATE_MEASURE_SELF);
    EXPECT_EQ(overlayNode->GetParent(), root);
    EXPECT_TRUE(content.IsOpen());
}

/**
 * @tc.name: ManagerHandleMenuVisibilityChangedDelegatesEight001
 * @tc.desc: Test HandleMenuVisibilityChanged forwards the visibility to the holder callback.
 * @tc.target: select_content_overlay_manager.cpp:989:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerHandleMenuVisibilityChangedDelegatesEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    auto cb = AceType::MakeRefPtr<MinCallbackEight>();
    cb->menuVisibilityRet_ = true;
    holder->callback_ = cb;
    content.selectOverlayHolder_ = holder;
    EXPECT_TRUE(content.HandleMenuVisibilityChanged(true));
    EXPECT_EQ(cb->onHandleBeforeMenuVisibilityCount_, 1);
    EXPECT_TRUE(cb->lastVisible_);
}

/**
 * @tc.name: ManagerGetSelectOverlayNodeAndShowMenuTypeEight001
 * @tc.desc: Test GetSelectOverlayNode and GetShowMenuType on the handle-level path with a mounted menu node.
 * @tc.target: select_content_overlay_manager.cpp:1077:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerGetSelectOverlayNodeAndShowMenuTypeEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = true;
    content.shareOverlayInfo_->menuInfo.menuType = OptionMenuType::TOUCH_MENU;
    content.shareOverlayInfo_->menuInfo.menuIsShow = true;
    auto menuNode = FrameNode::CreateFrameNode("menu", 202, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(root);
    content.menuNode_ = menuNode;
    EXPECT_TRUE(content.IsEnableHandleLevel());
    EXPECT_TRUE(content.IsOpen());
    EXPECT_EQ(content.GetShowMenuType(), OptionMenuType::TOUCH_MENU);
    auto overlayNode = content.GetSelectOverlayNode();
    EXPECT_EQ(overlayNode, nullptr);
}

/**
 * @tc.name: ManagerCloseInternalMouseNoAnimationEight001
 * @tc.desc: Test CloseInternal clears status and notifies callback on the non-animation mouse path.
 * @tc.target: select_content_overlay_manager.cpp:858:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerCloseInternalMouseNoAnimationEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    auto cb = AceType::MakeRefPtr<MinCallbackEight>();
    holder->owner_ = FrameNode::CreateFrameNode("owner", 300, AceType::MakeRefPtr<Pattern>());
    holder->callback_ = cb;
    content.selectOverlayHolder_ = holder;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->isUsingMouse = true;
    content.shareOverlayInfo_->menuInfo.menuIsShow = false;
    content.shareOverlayInfo_->menuInfo.menuType = OptionMenuType::MOUSE_MENU;
    int32_t ownerId = holder->GetOwnerId();
    EXPECT_TRUE(content.CloseInternal(ownerId, false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content.IsOpen());
    EXPECT_EQ(content.selectOverlayHolder_, nullptr);
}

/**
 * @tc.name: ManagerCloseInternalAnimationArmEight001
 * @tc.desc: Test CloseInternal takes the animation arm and destroys overlay nodes with animation.
 * @tc.target: select_content_overlay_manager.cpp:850:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerCloseInternalAnimationArmEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    auto cb = AceType::MakeRefPtr<MinCallbackEight>();
    holder->owner_ = FrameNode::CreateFrameNode("owner", 301, AceType::MakeRefPtr<Pattern>());
    holder->callback_ = cb;
    content.selectOverlayHolder_ = holder;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->isUsingMouse = false;
    content.shareOverlayInfo_->menuInfo.menuIsShow = false;
    content.shareOverlayInfo_->menuInfo.menuType = OptionMenuType::TOUCH_MENU;
    int32_t ownerId = holder->GetOwnerId();
    EXPECT_TRUE(content.CloseInternal(ownerId, true, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content.IsOpen());
}

/**
 * @tc.name: ManagerIsTouchInNormalSelectOverlayAreaChildrenEight001
 * @tc.desc: Test IsTouchInNormalSelectOverlayArea iterates overlay children and returns false outside.
 * @tc.target: select_content_overlay_manager.cpp:1130:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerIsTouchInNormalSelectOverlayAreaChildrenEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    auto overlayNode = FrameNode::CreateFrameNode("overlay", 400, AceType::MakeRefPtr<Pattern>());
    auto childFrame = FrameNode::CreateFrameNode("overlaychild", 401, AceType::MakeRefPtr<Pattern>());
    childFrame->MountToParent(overlayNode);
    content.selectOverlayNode_ = overlayNode;
    EXPECT_FALSE(content.IsEnableHandleLevel());
    EXPECT_FALSE(content.IsTouchInSelectOverlayArea(PointF(500.0f, 500.0f)));
}


/**
 * @tc.name: ManagerNotifySelectOverlayShowDelegatesEight001
 * @tc.desc: Test NotifySelectOverlayShow forwards to the holder callback and IsStopBackPress delegates.
 * @tc.target: select_content_overlay_manager.cpp:780:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerNotifySelectOverlayShowDelegatesEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    auto cb = AceType::MakeRefPtr<MinCallbackEight>();
    holder->stopBackPress_ = false;
    holder->callback_ = cb;
    content.selectOverlayHolder_ = holder;
    content.NotifySelectOverlayShow(true);
    EXPECT_EQ(cb->onAfterShowCount_, 1);
    EXPECT_TRUE(cb->lastIsCreated_);
    EXPECT_FALSE(content.IsStopBackPress());
}

/**
 * @tc.name: ManagerGetSecurityPasteButtonNodeSuccessEight001
 * @tc.desc: Test GetSecurityPasteButtonNode returns the paste button grandchild of a relative container.
 * @tc.target: select_content_overlay_manager.cpp:1607:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerGetSecurityPasteButtonNodeSuccessEight001, TestSize.Level1)
{
    auto relative = FrameNode::CreateFrameNode(V2::RELATIVE_CONTAINER_ETS_TAG, 500, AceType::MakeRefPtr<Pattern>());
    auto row = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, 501, AceType::MakeRefPtr<Pattern>());
    auto paste = FrameNode::CreateFrameNode(V2::PASTE_BUTTON_ETS_TAG, 502, AceType::MakeRefPtr<Pattern>());
    paste->MountToParent(row);
    row->MountToParent(relative);
    auto result = SelectContentOverlayManager::GetSecurityPasteButtonNode(relative);
    EXPECT_EQ(result, paste);
}

/**
 * @tc.name: ManagerGetOwnerDebugInfoArmsEight001
 * @tc.desc: Test GetOwnerDebugInfo returns Holder NA with no holder and the owner tag/id with an owner.
 * @tc.target: select_content_overlay_manager.cpp:1456:0
 * @tc.target: select_content_overlay_manager.cpp:1461:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerGetOwnerDebugInfoArmsEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    EXPECT_EQ(content.GetOwnerDebugInfo(), "Holder NA");
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    content.selectOverlayHolder_ = holder;
    EXPECT_EQ(content.GetOwnerDebugInfo(), "");
    holder->owner_ = FrameNode::CreateFrameNode("Text", 600, AceType::MakeRefPtr<Pattern>());
    auto info = content.GetOwnerDebugInfo();
    EXPECT_NE(info.find("Text"), std::string::npos);
    EXPECT_NE(info.find("600"), std::string::npos);
}

// ===== selection_container.cpp: real bodies driven through MinStubContainerEight / MinStubChildEight. =====


/**
 * @tc.name: ContainerHandleSelectionStartFourArgEight001
 * @tc.desc: Test the four-arg HandleSelectionStart overload primes the fixed child via the common body.
 * @tc.target: selection_container.cpp:234:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ContainerHandleSelectionStartFourArgEight001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEight>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildEight>();
    child->hostNode_ = host;
    bool ret = container->HandleSelectionStart(OffsetF(1.0f, 2.0f), child, 4, 9, true);
    EXPECT_TRUE(ret);
    auto fixed = container->selectionFixedChild_.Upgrade();
    EXPECT_EQ(AceType::RawPtr(fixed), AceType::RawPtr(child));
    EXPECT_EQ(container->selectionFixedIndex_, 4);
    EXPECT_TRUE(container->hasSelectionStartEvent_);
}

/**
 * @tc.name: ContainerProcessSelectionEndCommonBothNullUsesFixedEight001
 * @tc.desc: Test ProcessSelectionEndCommon uses the fixed child when both boundary children are null.
 * @tc.target: selection_container.cpp:384:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ContainerProcessSelectionEndCommonBothNullUsesFixedEight001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEight>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto child = AceType::MakeRefPtr<MinStubChildEight>();
    child->hostNode_ = host;
    child->hasSelectableText_ = false;
    container->selectionFixedChild_ = child;
    container->hasSelectionStartEvent_ = true;
    EXPECT_FALSE(container->GetSelectionStartChild());
    EXPECT_FALSE(container->GetSelectionEndChild());
    bool ret = container->ProcessSelectionEndCommon(true);
    EXPECT_TRUE(ret);
    EXPECT_EQ(container->GetSelectionStartChild(), child);
    EXPECT_EQ(container->GetSelectionEndChild(), child);
}

/**
 * @tc.name: ContainerProcessSelectionEndCommonStartNullEight001
 * @tc.desc: Test ProcessSelectionEndCommon copies the end child into the start slot when start is null.
 * @tc.target: selection_container.cpp:387:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ContainerProcessSelectionEndCommonStartNullEight001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEight>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto endChild = AceType::MakeRefPtr<MinStubChildEight>();
    endChild->hostNode_ = host;
    endChild->hasSelectableText_ = false;
    container->selectionEndChild_ = endChild;
    container->hasSelectionStartEvent_ = true;
    EXPECT_FALSE(container->GetSelectionStartChild());
    bool ret = container->ProcessSelectionEndCommon(false);
    EXPECT_TRUE(ret);
    EXPECT_EQ(container->GetSelectionStartChild(), endChild);
}

/**
 * @tc.name: ContainerProcessSelectionEndCommonHasTextShowOverlayEight001
 * @tc.desc: Test ProcessSelectionEndCommon saves old type and processes overlay when selectable text exists.
 * @tc.target: selection_container.cpp:403:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ContainerProcessSelectionEndCommonHasTextShowOverlayEight001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEight>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto startChild = AceType::MakeRefPtr<MinStubChildEight>();
    startChild->hostNode_ = host;
    startChild->hasSelectableText_ = true;
    auto endChild = AceType::MakeRefPtr<MinStubChildEight>();
    endChild->hostNode_ = host;
    endChild->hasSelectableText_ = false;
    container->selectionStartChild_ = startChild;
    container->selectionEndChild_ = endChild;
    container->hasSelectionStartEvent_ = true;
    EXPECT_EQ(container->saveOldSelectedTypeCount_, 0);
    EXPECT_EQ(container->processOverlayCount_, 0);
    bool ret = container->ProcessGestureSelectionEnd(SelectionEndEventInfo());
    EXPECT_TRUE(ret);
    EXPECT_EQ(container->saveOldSelectedTypeCount_, 1);
    EXPECT_EQ(container->processOverlayCount_, 1);
    EXPECT_FALSE(container->hasSelectionStartEvent_);
}

/**
 * @tc.name: ContainerProcessHandleMoveSelectionEndWithStartEight001
 * @tc.desc: Test ProcessHandleMoveSelectionEnd updates handle info and reports text when a start event exists.
 * @tc.target: selection_container.cpp:462:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ContainerProcessHandleMoveSelectionEndWithStartEight001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEight>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto startChild = AceType::MakeRefPtr<MinStubChildEight>();
    startChild->hostNode_ = host;
    startChild->selectionText_ = u"sel";
    auto endChild = AceType::MakeRefPtr<MinStubChildEight>();
    endChild->hostNode_ = host;
    container->selectionStartChild_ = startChild;
    container->selectionEndChild_ = endChild;
    container->hasSelectionStartEvent_ = true;
    bool ret = container->ProcessHandleMoveSelectionEnd(OffsetF(2.0f, 3.0f));
    EXPECT_TRUE(ret);
    EXPECT_FALSE(container->hasSelectionStartEvent_);
    EXPECT_EQ(container->selectionStartIndex_, -1);
}

/**
 * @tc.name: ContainerUpdateSelectionMovingChildArmsEight001
 * @tc.desc: Test UpdateSelectionMovingChild skips on equal child and fires OnSelectionMovingChildChange on change.
 * @tc.target: selection_container.cpp:493:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ContainerUpdateSelectionMovingChildArmsEight001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEight>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto childA = AceType::MakeRefPtr<MinStubChildEight>();
    childA->hostNode_ = host;
    auto childB = AceType::MakeRefPtr<MinStubChildEight>();
    childB->hostNode_ = host;
    container->UpdateSelectionMovingChild(childA);
    EXPECT_EQ(container->GetSelectionMovingChild(), childA);
    container->UpdateSelectionMovingChild(childA);
    EXPECT_EQ(container->GetSelectionMovingChild(), childA);
    container->UpdateSelectionMovingChild(childB);
    EXPECT_EQ(container->GetSelectionMovingChild(), childB);
}

/**
 * @tc.name: ContainerSortSelectionBoundaryChildrenNoSwapEight001
 * @tc.desc: Test SortSelectionBoundaryChildren leaves children in place when their origins coincide.
 * @tc.target: selection_container.cpp:720:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ContainerSortSelectionBoundaryChildrenNoSwapEight001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEight>();
    auto host = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    container->hostNode_ = host;
    auto startChild = AceType::MakeRefPtr<MinStubChildEight>();
    startChild->hostNode_ = host;
    auto endChild = AceType::MakeRefPtr<MinStubChildEight>();
    endChild->hostNode_ = host;
    container->selectionStartChild_ = startChild;
    container->selectionEndChild_ = endChild;
    container->SortSelectionBoundaryChildren(host);
    EXPECT_EQ(container->GetSelectionStartChild(), startChild);
    EXPECT_EQ(container->GetSelectionEndChild(), endChild);
}

/**
 * @tc.name: ManagerGetSelectOverlayRootArmsEight001
 * @tc.desc: Test GetSelectOverlayRoot returns rootNode when shareOverlayInfo_ is null and when
 *           the container-modal root is absent (window not CONTAINER_MODAL).
 * @tc.target: select_content_overlay_manager.cpp:797:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ManagerGetSelectOverlayRootArmsEight001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    SelectContentOverlayManager content(root);
    // Arm: no shareOverlayInfo_ -> CHECK_NULL_RETURN yields rootNode directly.
    EXPECT_EQ(content.GetSelectOverlayRoot(), root);
    // Arm: shareOverlayInfo_ set + holder with container modal enabled -> enters the else-if;
    // GetContainerModalRoot returns null (window is not CONTAINER_MODAL) so rootNode stays root.
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    auto holder = AceType::MakeRefPtr<MinHolderEight>();
    holder->enableContainerModal_ = true;
    content.selectOverlayHolder_ = holder;
    EXPECT_EQ(content.GetSelectOverlayRoot(), root);
}

/**
 * @tc.name: ContainerUnregisterChildTargetFoundClearsStateEight001
 * @tc.desc: Test UnregisterChild clears selection anchors and the child back-pointer when the
 *           target child id is found in the registered list.
 * @tc.target: selection_container.cpp:184:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestEightNg, ContainerUnregisterChildTargetFoundClearsStateEight001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEight>();
    auto host = FrameNode::CreateFrameNode("childHost", 200, AceType::MakeRefPtr<Pattern>());
    auto child = AceType::MakeRefPtr<MinStubChildEight>();
    child->hostNode_ = host;
    container->RegisterChild(child);
    child->SetSelectionContainer(container);
    EXPECT_EQ(child->GetSelectionContainer(), container);
    // Pretend an active selection session anchors on this child.
    container->selectionStartChild_ = child;
    container->selectionEndChild_ = child;
    // Unregister by the child's host id -> isTarget arm clears state and the back-pointer.
    container->UnregisterChild(host->GetId());
    EXPECT_FALSE(container->GetSelectionStartChild());
    EXPECT_FALSE(container->GetSelectionEndChild());
    EXPECT_FALSE(child->GetSelectionContainer());
    EXPECT_TRUE(container->GetChildList().empty());
}
} // namespace OHOS::Ace::NG
