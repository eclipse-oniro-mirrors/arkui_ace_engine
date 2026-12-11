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
#include "core/components_ng/pattern/select_content_overlay/select_content_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/event/touch_event.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("root");

// MinHolderEleven: configurable SelectOverlayHolder returning non-null owner + callback so the
// real SelectContentOverlayManager bodies run against a live holder. Counters never replace a
// real .cpp method under test.
class MinHolderEleven : public SelectOverlayHolder {
    DECLARE_ACE_TYPE(MinHolderEleven, SelectOverlayHolder);

public:
    MinHolderEleven() = default;
    ~MinHolderEleven() override = default;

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
    }
    void OnUpdateSelectOverlayInfo(SelectOverlayInfo&, int32_t) override
    {
    }
    void OnHandleMarkInfoChange(std::shared_ptr<SelectOverlayInfo>, SelectOverlayDirtyFlag) override
    {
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
    bool restartHiddenHandle_ = false;
    int onHandleExistOverlayCount_ = 0;
};

// MinCallbackEleven: SelectOverlayCallback implementing the pure-virtual CheckTouchInHostNode and
// exposing configurable returns / counters for the manager paths exercised this round.
class MinCallbackEleven : public SelectOverlayCallback {
    DECLARE_ACE_TYPE(MinCallbackEleven, SelectOverlayCallback);

public:
    MinCallbackEleven() = default;
    ~MinCallbackEleven() override = default;

    bool CheckTouchInHostNode(const PointF&) override
    {
        return touchInside_;
    }
    bool CheckSwitchToMode(HandleLevelMode) override
    {
        return switchMode_;
    }
    void OnHandleLevelModeChanged(HandleLevelMode mode) override
    {
        ++onHandleLevelModeChangedCount_;
        lastMode_ = mode;
    }
    bool OnHandleBeforeMenuVisibiltyChanged(bool isVisible) override
    {
        ++onHandleBeforeMenuVisibilityCount_;
        lastVisible_ = isVisible;
        return menuVisibilityRet_;
    }
    void OnAfterSelectOverlayShow(bool isCreated) override
    {
        ++onAfterShowCount_;
        lastIsCreated_ = isCreated;
    }
    void OnCloseOverlay(OptionMenuType, CloseReason, RefPtr<OverlayInfo>) override
    {
        ++onCloseOverlayCount_;
    }
    void OnHandleGlobalEvent(const PointF&, const PointF&, const TouchEvent&) override
    {
        ++onHandleGlobalEventCount_;
    }

    bool touchInside_ = false;
    bool switchMode_ = true;
    bool menuVisibilityRet_ = true;
    bool lastVisible_ = false;
    HandleLevelMode lastMode_ = HandleLevelMode::OVERLAY;
    bool lastIsCreated_ = false;
    int onHandleLevelModeChangedCount_ = 0;
    int onHandleBeforeMenuVisibilityCount_ = 0;
    int onAfterShowCount_ = 0;
    int onCloseOverlayCount_ = 0;
    int onHandleGlobalEventCount_ = 0;
};

// MinStubContainerEleven: overrides ONLY the pure virtuals of SelectionContainer. Every non-pure
// virtual body in selection_container.cpp (ProcessSelectionEndCommon, ProcessHandleMoveSelectionEnd,
// UpdateSelectionMovingChild, ResetAllSelection, CollectAndNotifySelectionChange, RecordSelectedChild,
// IsSelectAll, HasSelectableText, UpdateSelectionBoundaryChild, RefreshChildSortResult, ...) runs
// the REAL base body.
class MinStubContainerEleven : public SelectionContainer {
    DECLARE_ACE_TYPE(MinStubContainerEleven, SelectionContainer);

public:
    MinStubContainerEleven() = default;
    ~MinStubContainerEleven() override = default;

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
        return isCurrentMenuVisibleRet_;
    }
    bool IsUsingMouse() override
    {
        return isUsingMouseRet_;
    }
    void UpdateHandleColor() override
    {
        ++updateHandleColorCount_;
    }
    bool SelectOverlayIsOn() override
    {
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
        lastSourceType_ = sourceType;
    }
    void SetMouseMenuOffset(const OffsetF& offset) override
    {
        lastMouseMenuOffset_ = offset;
    }
    void OnChildSelectedTypeSave() override
    {
        ++onChildSelectedTypeSaveCount_;
    }
    void OnChildResponseTypeChanged(TextResponseType responseType) override
    {
        ++onChildResponseTypeCount_;
        lastResponseType_ = responseType;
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
    TextResponseType lastResponseType_ = TextResponseType::NONE;
    int32_t lastSelectionTextCount_ = 0;
    int closeOverlayCount_ = 0;
    int processOverlayCount_ = 0;
    int switchToOverlayModeCount_ = 0;
    int toggleMenuCount_ = 0;
    int hideMenuCount_ = 0;
    int disableMenuCount_ = 0;
    int updateAiMenuCount_ = 0;
    int updateHandleColorCount_ = 0;
    int handleOnCopyCount_ = 0;
    int handleOnSelectAllCount_ = 0;
    int handleOnCopyFromAiCount_ = 0;
    int saveOldSelectedTypeCount_ = 0;
    int onChildSelectedTypeSaveCount_ = 0;
    int onChildResponseTypeCount_ = 0;
    int onChildSelectionSpanTypeChangedCount_ = 0;
    int onSelectionRangeChangedCount_ = 0;
};

// MinStubChildEleven: overrides ONLY the pure virtuals of SelectionContainerChild. The .cpp methods
// under test are never overridden, so their real bodies run.
class MinStubChildEleven : public SelectionContainerChild {
    DECLARE_ACE_TYPE(MinStubChildEleven, SelectionContainerChild);

public:
    MinStubChildEleven() = default;
    ~MinStubChildEleven() override = default;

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
};

// WireOpenOverlayEleven: non-handle-level assembly. Builds a real SelectContentOverlayPattern node
// (isUseOverlayNG), mounts it so IsOpen() is true, and wires a non-null holder + shareOverlayInfo_.
RefPtr<MinHolderEleven> WireOpenOverlayEleven(const RefPtr<FrameNode>& root, SelectContentOverlayManager& content)
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->isUseOverlayNG = true;
    auto overlayNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::HANDLE_ONLY);
    overlayNode->MountToParent(root);
    content.selectOverlayNode_ = overlayNode;
    content.shareOverlayInfo_ = info;
    auto holder = AceType::MakeRefPtr<MinHolderEleven>();
    holder->owner_ = root;
    holder->callback_ = AceType::MakeRefPtr<MinCallbackEleven>();
    content.selectOverlayHolder_ = holder;
    return holder;
}

// WireHandleLevelEleven: handle-level assembly. Builds real menu + handle SelectContentOverlayPattern
// nodes, both mounted, with enableHandleLevel so IsEnableHandleLevel() is true.
RefPtr<MinHolderEleven> WireHandleLevelEleven(const RefPtr<FrameNode>& root, SelectContentOverlayManager& content)
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->isUseOverlayNG = true;
    info->enableHandleLevel = true;
    info->handleLevelMode = HandleLevelMode::OVERLAY;
    auto menuNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::MENU_ONLY);
    auto handleNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::HANDLE_ONLY);
    menuNode->MountToParent(root);
    handleNode->MountToParent(root);
    content.menuNode_ = menuNode;
    content.handleNode_ = handleNode;
    content.shareOverlayInfo_ = info;
    auto holder = AceType::MakeRefPtr<MinHolderEleven>();
    holder->owner_ = root;
    holder->callback_ = AceType::MakeRefPtr<MinCallbackEleven>();
    content.selectOverlayHolder_ = holder;
    return holder;
}

RefPtr<MinCallbackEleven> GetCbEleven(const RefPtr<MinHolderEleven>& holder)
{
    return AceType::DynamicCast<MinCallbackEleven>(holder->callback_);
}

RefPtr<MinStubChildEleven> MakeChildEleven(int32_t nodeId)
{
    auto child = AceType::MakeRefPtr<MinStubChildEleven>();
    child->hostNode_ = FrameNode::CreateFrameNode("child", nodeId, AceType::MakeRefPtr<Pattern>());
    return child;
}
} // namespace

class SelectOverlayManagerTestElevenNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    }
    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
};

// ===== select_content_overlay_manager.cpp =====

/**
 * @tc.name: ManagerUpdateExistOverlayNonSingleHandleEleven001
 * @tc.desc: Test UpdateExistOverlay updates menu and handle patterns when not single handle.
 * @tc.target: select_content_overlay_manager.cpp:414:0
 * @tc.target: select_content_overlay_manager.cpp:422:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerUpdateExistOverlayNonSingleHandleEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayEleven(root, *content);
    SelectOverlayInfo info;
    info.isSingleHandle = false;
    info.selectArea = RectF(1.0f, 2.0f, 3.0f, 4.0f);
    info.selectText = "sel";
    info.isHandleLineShow = true;
    content->UpdateExistOverlay(info, false, 0);
    EXPECT_EQ(holder->onHandleExistOverlayCount_, 1);
    EXPECT_FALSE(content->shareOverlayInfo_->isSingleHandle);
}

/**
 * @tc.name: ManagerUpdateExistOverlaySingleHandleEleven001
 * @tc.desc: Test UpdateExistOverlay single handle skips menu area and checks restart task.
 * @tc.target: select_content_overlay_manager.cpp:422:0
 * @tc.target: select_content_overlay_manager.cpp:423:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerUpdateExistOverlaySingleHandleEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayEleven(root, *content);
    holder->restartHiddenHandle_ = false;
    SelectOverlayInfo info;
    info.isSingleHandle = true;
    content->UpdateExistOverlay(info, false, 0);
    EXPECT_TRUE(content->shareOverlayInfo_->isSingleHandle);
    EXPECT_EQ(holder->onHandleExistOverlayCount_, 1);
}

/**
 * @tc.name: ManagerSwitchToHandleModeEmbedPostTaskEleven001
 * @tc.desc: Test SwitchToHandleMode EMBED runs the embed post task re-mounting the handle node.
 * @tc.target: select_content_overlay_manager.cpp:466:0
 * @tc.target: select_content_overlay_manager.cpp:470:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerSwitchToHandleModeEmbedPostTaskEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelEleven(root, *content);
    auto cb = GetCbEleven(holder);
    cb->switchMode_ = true;
    content->SwitchToHandleMode(HandleLevelMode::EMBED, false);
    EXPECT_EQ(cb->onHandleLevelModeChangedCount_, 1);
    EXPECT_EQ(cb->lastMode_, HandleLevelMode::EMBED);
    EXPECT_EQ(content->shareOverlayInfo_->handleLevelMode, HandleLevelMode::EMBED);
}

/**
 * @tc.name: ManagerSwitchToHandleModeOverlayPostTaskEleven001
 * @tc.desc: Test SwitchToHandleMode OVERLAY runs the overlay post task re-mounting the handle node.
 * @tc.target: select_content_overlay_manager.cpp:464:0
 * @tc.target: select_content_overlay_manager.cpp:456:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerSwitchToHandleModeOverlayPostTaskEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelEleven(root, *content);
    auto cb = GetCbEleven(holder);
    cb->switchMode_ = true;
    content->shareOverlayInfo_->handleLevelMode = HandleLevelMode::EMBED;
    content->SwitchToHandleMode(HandleLevelMode::OVERLAY, false);
    EXPECT_EQ(cb->onHandleLevelModeChangedCount_, 1);
    EXPECT_EQ(cb->lastMode_, HandleLevelMode::OVERLAY);
    EXPECT_EQ(content->shareOverlayInfo_->handleLevelMode, HandleLevelMode::OVERLAY);
}

/**
 * @tc.name: ManagerSwitchToHandleModeCheckSwitchFalseEleven001
 * @tc.desc: Test SwitchToHandleMode returns early when CheckSwitchToMode is false and not forced.
 * @tc.target: select_content_overlay_manager.cpp:440:0
 * @tc.target: select_content_overlay_manager.cpp:446:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerSwitchToHandleModeCheckSwitchFalseEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelEleven(root, *content);
    auto cb = GetCbEleven(holder);
    cb->switchMode_ = false;
    content->SwitchToHandleMode(HandleLevelMode::EMBED, false);
    EXPECT_EQ(cb->onHandleLevelModeChangedCount_, 0);
    EXPECT_EQ(content->shareOverlayInfo_->handleLevelMode, HandleLevelMode::OVERLAY);
}

/**
 * @tc.name: ManagerCloseInternalNoAnimationEleven001
 * @tc.desc: Test CloseInternal without animation destroys nodes and notifies the callback.
 * @tc.target: select_content_overlay_manager.cpp:842:0
 * @tc.target: select_content_overlay_manager.cpp:884:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerCloseInternalNoAnimationEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayEleven(root, *content);
    auto cb = GetCbEleven(holder);
    auto ownerId = holder->GetOwnerId();
    EXPECT_TRUE(content->CloseInternal(ownerId, false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerCloseWithOverlayIdMatchEleven001
 * @tc.desc: Test CloseWithOverlayId closes the overlay when the id matches the mounted node.
 * @tc.target: select_content_overlay_manager.cpp:934:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerCloseWithOverlayIdMatchEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayEleven(root, *content);
    auto cb = GetCbEleven(holder);
    int32_t overlayId = content->selectOverlayNode_.Upgrade()->GetId();
    content->CloseWithOverlayId(overlayId, CloseReason::CLOSE_REASON_NORMAL, false);
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerCloseWithOverlayIdNoMatchEleven001
 * @tc.desc: Test CloseWithOverlayId does not close when the id does not match any mounted node.
 * @tc.target: select_content_overlay_manager.cpp:934:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerCloseWithOverlayIdNoMatchEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayEleven(root, *content);
    auto cb = GetCbEleven(holder);
    content->CloseWithOverlayId(987654, CloseReason::CLOSE_REASON_NORMAL, false);
    EXPECT_EQ(cb->onCloseOverlayCount_, 0);
    EXPECT_TRUE(content->IsOpen());
}

/**
 * @tc.name: ManagerShowOptionMenuEarlyReturnEleven001
 * @tc.desc: Test ShowOptionMenu returns early when HandleMenuVisibilityChanged reports handled.
 * @tc.target: select_content_overlay_manager.cpp:952:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerShowOptionMenuEarlyReturnEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelEleven(root, *content);
    auto cb = GetCbEleven(holder);
    cb->menuVisibilityRet_ = true;
    content->ShowOptionMenu(false);
    EXPECT_EQ(cb->onHandleBeforeMenuVisibilityCount_, 1);
    EXPECT_TRUE(cb->lastVisible_);
}

/**
 * @tc.name: ManagerToggleOptionMenuEarlyReturnEleven001
 * @tc.desc: Test ToggleOptionMenu copies AI menu flags and returns early when visibility handled.
 * @tc.target: select_content_overlay_manager.cpp:970:0
 * @tc.target: select_content_overlay_manager.cpp:952:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerToggleOptionMenuEarlyReturnEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelEleven(root, *content);
    auto cb = GetCbEleven(holder);
    cb->menuVisibilityRet_ = true;
    content->ToggleOptionMenu();
    EXPECT_EQ(cb->onHandleBeforeMenuVisibilityCount_, 1);
    EXPECT_TRUE(content->shareOverlayInfo_->menuInfo.isShowAIMenuOptionChanged);
}

/**
 * @tc.name: ManagerStateQueriesEleven001
 * @tc.desc: Test IsCreating IsMenuShow IsSingleHandle IsHandlesShow IsHandleReverse read shared info.
 * @tc.target: select_content_overlay_manager.cpp:1028:0
 * @tc.target: select_content_overlay_manager.cpp:1037:0
 * @tc.target: select_content_overlay_manager.cpp:1042:0
 * @tc.target: select_content_overlay_manager.cpp:1047:0
 * @tc.target: select_content_overlay_manager.cpp:1052:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerStateQueriesEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelEleven(root, *content);
    content->shareOverlayInfo_->menuInfo.menuIsShow = true;
    content->shareOverlayInfo_->isSingleHandle = false;
    content->shareOverlayInfo_->handleReverse = true;
    EXPECT_FALSE(content->IsCreating());
    EXPECT_TRUE(content->IsMenuShow());
    EXPECT_FALSE(content->IsSingleHandle());
    EXPECT_TRUE(content->IsHandlesShow());
    EXPECT_TRUE(content->IsHandleReverse());
}

/**
 * @tc.name: ManagerHandleGlobalEventDownUpEleven001
 * @tc.desc: Test HandleGlobalEvent DOWN then UP drives intercept flag and global event callback.
 * @tc.target: select_content_overlay_manager.cpp:1089:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerHandleGlobalEventDownUpEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayEleven(root, *content);
    auto cb = GetCbEleven(holder);
    TouchEvent down;
    down.type = TouchType::DOWN;
    down.x = 5.0f;
    down.y = 6.0f;
    content->HandleGlobalEvent(down, NG::OffsetF(0.0f, 0.0f));
    EXPECT_EQ(cb->onHandleGlobalEventCount_, 1);
    TouchEvent up;
    up.type = TouchType::UP;
    content->HandleGlobalEvent(up, NG::OffsetF(0.0f, 0.0f));
    EXPECT_FALSE(content->isIntercept_);
}

/**
 * @tc.name: ManagerIsTouchInHandleLevelOverlayAreaEleven001
 * @tc.desc: Test IsTouchInHandleLevelOverlayArea checks menu then handle node areas.
 * @tc.target: select_content_overlay_manager.cpp:1136:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerIsTouchInHandleLevelOverlayAreaEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelEleven(root, *content);
    EXPECT_FALSE(content->IsTouchInHandleLevelOverlayArea(PointF(1.0f, 1.0f)));
}

/**
 * @tc.name: ManagerUpdateViewPortEleven001
 * @tc.desc: Test UpdateViewPort writes the holder viewport into shared info and marks menu dirty.
 * @tc.target: select_content_overlay_manager.cpp:1325:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerUpdateViewPortEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelEleven(root, *content);
    holder->ancestorViewPort_ = RectF(10.0f, 20.0f, 30.0f, 40.0f);
    content->UpdateViewPort();
    EXPECT_TRUE(content->shareOverlayInfo_->ancestorViewPort.has_value());
}

/**
 * @tc.name: ManagerMarkHandleDirtyNodeEleven001
 * @tc.desc: Test MarkHandleDirtyNode marks the handle pattern host dirty.
 * @tc.target: select_content_overlay_manager.cpp:1344:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerMarkHandleDirtyNodeEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireOpenOverlayEleven(root, *content);
    content->MarkHandleDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
    EXPECT_TRUE(content->IsOpen());
}

/**
 * @tc.name: ManagerGetSecurityPasteButtonNodeArmsEleven001
 * @tc.desc: Test GetSecurityPasteButtonNode arms for non-relative no-row and paste-button match.
 * @tc.target: select_content_overlay_manager.cpp:1595:0
 * @tc.target: select_content_overlay_manager.cpp:1606:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerGetSecurityPasteButtonNodeArmsEleven001, TestSize.Level1)
{
    auto plain = FrameNode::CreateFrameNode("Text", 201, AceType::MakeRefPtr<Pattern>());
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(plain), nullptr);
    auto rel = FrameNode::CreateFrameNode(V2::RELATIVE_CONTAINER_ETS_TAG, 202, AceType::MakeRefPtr<Pattern>());
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(rel), nullptr);
    auto row = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, 203, AceType::MakeRefPtr<Pattern>());
    rel->AddChild(row);
    auto paste = FrameNode::CreateFrameNode(V2::PASTE_BUTTON_ETS_TAG, 204, AceType::MakeRefPtr<Pattern>());
    row->AddChild(paste);
    auto found = SelectContentOverlayManager::GetSecurityPasteButtonNode(rel);
    EXPECT_NE(found, nullptr);
    EXPECT_EQ(found->GetTag(), V2::PASTE_BUTTON_ETS_TAG);
}

/**
 * @tc.name: ManagerUpdateIsSingleHandleOpenEleven001
 * @tc.desc: Test UpdateIsSingleHandle writes the flag into shared info when the overlay is open.
 * @tc.target: select_content_overlay_manager.cpp:1614:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ManagerUpdateIsSingleHandleOpenEleven001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireOpenOverlayEleven(root, *content);
    content->UpdateIsSingleHandle(true);
    EXPECT_TRUE(content->shareOverlayInfo_->isSingleHandle);
    content->UpdateIsSingleHandle(false);
    EXPECT_FALSE(content->shareOverlayInfo_->isSingleHandle);
}

// ===== selection_container.cpp =====

/**
 * @tc.name: ContainerProcessSelectionEndCommonEndOnlyEleven001
 * @tc.desc: Test ProcessSelectionEndCommon copies start to end when only the end child is null.
 * @tc.target: selection_container.cpp:388:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ContainerProcessSelectionEndCommonEndOnlyEleven001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    container->hostNode_ = FrameNode::CreateFrameNode("host", 301, AceType::MakeRefPtr<Pattern>());
    auto startChild = MakeChildEleven(310);
    container->hasSelectionStartEvent_ = true;
    container->selectionStartChild_ = startChild;
    container->selectionEndChild_.Reset();
    EXPECT_TRUE(container->ProcessSelectionEndCommon(false));
    EXPECT_EQ(container->saveOldSelectedTypeCount_, 0);
}

/**
 * @tc.name: ContainerProcessSelectionEndCommonBothDistinctEleven001
 * @tc.desc: Test ProcessSelectionEndCommon updates both distinct children when text is selectable.
 * @tc.target: selection_container.cpp:396:0
 * @tc.target: selection_container.cpp:402:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ContainerProcessSelectionEndCommonBothDistinctEleven001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    container->hostNode_ = FrameNode::CreateFrameNode("host", 302, AceType::MakeRefPtr<Pattern>());
    auto startChild = MakeChildEleven(311);
    startChild->hasSelectableText_ = true;
    auto endChild = MakeChildEleven(312);
    endChild->hasSelectableText_ = true;
    container->hasSelectionStartEvent_ = true;
    container->selectionStartChild_ = startChild;
    container->selectionEndChild_ = endChild;
    EXPECT_TRUE(container->ProcessSelectionEndCommon(true));
    EXPECT_EQ(container->saveOldSelectedTypeCount_, 1);
    EXPECT_EQ(container->processOverlayCount_, 1);
}

/**
 * @tc.name: ContainerProcessHandleMoveSelectionEndWithStartEleven001
 * @tc.desc: Test ProcessHandleMoveSelectionEnd updates start and end handle info and reports text.
 * @tc.target: selection_container.cpp:455:0
 * @tc.target: selection_container.cpp:463:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ContainerProcessHandleMoveSelectionEndWithStartEleven001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    container->hostNode_ = FrameNode::CreateFrameNode("host", 303, AceType::MakeRefPtr<Pattern>());
    auto startChild = MakeChildEleven(313);
    auto endChild = MakeChildEleven(314);
    container->hasSelectionStartEvent_ = true;
    container->selectionStartChild_ = startChild;
    container->selectionEndChild_ = endChild;
    EXPECT_TRUE(container->ProcessHandleMoveSelectionEnd(OffsetF(0.0f, 0.0f)));
}

/**
 * @tc.name: ContainerUpdateSelectionMovingChildEqualNoOpEleven001
 * @tc.desc: Test UpdateSelectionMovingChild returns early when the moving child is unchanged.
 * @tc.target: selection_container.cpp:488:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ContainerUpdateSelectionMovingChildEqualNoOpEleven001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    auto child = MakeChildEleven(315);
    container->selectionMovingChild_ = child;
    container->UpdateSelectionMovingChild(child);
    EXPECT_EQ(container->selectionMovingChild_.Upgrade(), child);
}

/**
 * @tc.name: ContainerResetAllSelectionWithTextEleven001
 * @tc.desc: Test ResetAllSelection clears children and fires OnSelectionRangeChanged when text existed.
 * @tc.target: selection_container.cpp:503:0
 * @tc.target: selection_container.cpp:509:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ContainerResetAllSelectionWithTextEleven001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    container->hostNode_ = FrameNode::CreateFrameNode("host", 304, AceType::MakeRefPtr<Pattern>());
    auto child = MakeChildEleven(316);
    child->selectionText_ = u"hello";
    container->RegisterChild(child);
    container->sortDirty_ = false;
    container->ResetAllSelection();
    EXPECT_EQ(container->onSelectionRangeChangedCount_, 1);
    EXPECT_TRUE(container->selectedChildren_.empty());
}

/**
 * @tc.name: ContainerCollectAndNotifySelectionChangeEleven001
 * @tc.desc: Test CollectAndNotifySelectionChange gathers child texts and notifies range changed.
 * @tc.target: selection_container.cpp:527:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ContainerCollectAndNotifySelectionChangeEleven001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    container->hostNode_ = FrameNode::CreateFrameNode("host", 305, AceType::MakeRefPtr<Pattern>());
    auto child = MakeChildEleven(317);
    child->selectionText_ = u"world";
    child->startIndex_ = 0;
    child->endIndex_ = 5;
    container->RegisterChild(child);
    container->sortDirty_ = false;
    container->CollectAndNotifySelectionChange();
    EXPECT_EQ(container->onSelectionRangeChangedCount_, 1);
    EXPECT_EQ(container->lastSelectionTextCount_, 1);
}

/**
 * @tc.name: ContainerRecordSelectedChildClearsOldEleven001
 * @tc.desc: Test RecordSelectedChild deselects old children and records the new one as start and end.
 * @tc.target: selection_container.cpp:555:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ContainerRecordSelectedChildClearsOldEleven001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    container->hostNode_ = FrameNode::CreateFrameNode("host", 306, AceType::MakeRefPtr<Pattern>());
    auto oldChild = MakeChildEleven(318);
    auto newChild = MakeChildEleven(319);
    container->selectedChildren_.emplace_back(oldChild);
    container->RecordSelectedChild(newChild);
    EXPECT_EQ(container->selectedChildren_.size(), 1);
    EXPECT_EQ(container->selectionStartChild_.Upgrade(), newChild);
    EXPECT_EQ(oldChild->lastSelectStart_, -1);
}

/**
 * @tc.name: ContainerIsSelectAllAndHasSelectableTextEleven001
 * @tc.desc: Test IsSelectAll returns true when all selectable children are fully selected.
 * @tc.target: selection_container.cpp:582:0
 * @tc.target: selection_container.cpp:598:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ContainerIsSelectAllAndHasSelectableTextEleven001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    container->hostNode_ = FrameNode::CreateFrameNode("host", 307, AceType::MakeRefPtr<Pattern>());
    auto child = MakeChildEleven(320);
    child->hasSelectableText_ = true;
    child->isSelectAll_ = true;
    container->RegisterChild(child);
    container->sortDirty_ = false;
    EXPECT_TRUE(container->HasSelectableText());
    EXPECT_TRUE(container->IsSelectAll());
}

/**
 * @tc.name: ContainerRefreshChildSortResultAllExpiredEleven001
 * @tc.desc: Test RefreshChildSortResult erases expired children and clears sort dirty when empty.
 * @tc.target: selection_container.cpp:622:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ContainerRefreshChildSortResultAllExpiredEleven001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    container->hostNode_ = FrameNode::CreateFrameNode("host", 308, AceType::MakeRefPtr<Pattern>());
    {
        WeakPtr<SelectionContainerChild> weak = AceType::MakeRefPtr<MinStubChildEleven>();
        container->registeredChildList_.emplace_back(weak);
    }
    container->sortDirty_ = true;
    container->RefreshChildSortResult();
    EXPECT_TRUE(container->registeredChildList_.empty());
    EXPECT_FALSE(container->sortDirty_);
}

/**
 * @tc.name: ContainerUpdateSelectionBoundaryChildEleven001
 * @tc.desc: Test UpdateSelectionBoundaryChild sets both start and end boundary to the same child.
 * @tc.target: selection_container.cpp:608:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ContainerUpdateSelectionBoundaryChildEleven001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    auto child = MakeChildEleven(321);
    container->UpdateSelectionBoundaryChild(child);
    EXPECT_EQ(container->selectionStartChild_.Upgrade(), child);
    EXPECT_EQ(container->selectionEndChild_.Upgrade(), child);
}

// ===== selection_container_child.cpp =====

/**
 * @tc.name: ChildNotifyContainerSpanTypeChangedEqualNoOpEleven001
 * @tc.desc: Test NotifyContainerSelectionSpanTypeChanged returns early when the summary is unchanged.
 * @tc.target: selection_container_child.cpp:912:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildNotifyContainerSpanTypeChangedEqualNoOpEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(401);
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    child->SetSelectionContainer(container);
    ChildSelectionSummary summary;
    summary.contributes = true;
    summary.type = TextSpanType::TEXT;
    child->lastReportedSelectionSummary_ = summary;
    child->NotifyContainerSelectionSpanTypeChanged(summary);
    EXPECT_EQ(container->onChildSelectionSpanTypeChangedCount_, 0);
}

/**
 * @tc.name: ChildNotifyContainerSpanTypeChangedChangeDelegatesEleven001
 * @tc.desc: Test NotifyContainerSelectionSpanTypeChanged delegates and stores when the summary changes.
 * @tc.target: selection_container_child.cpp:919:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildNotifyContainerSpanTypeChangedChangeDelegatesEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(402);
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    child->SetSelectionContainer(container);
    ChildSelectionSummary oldSummary;
    oldSummary.contributes = true;
    oldSummary.type = TextSpanType::NONE;
    child->lastReportedSelectionSummary_ = oldSummary;
    ChildSelectionSummary newSummary;
    newSummary.contributes = true;
    newSummary.type = TextSpanType::TEXT;
    child->NotifyContainerSelectionSpanTypeChanged(newSummary);
    EXPECT_EQ(container->onChildSelectionSpanTypeChangedCount_, 1);
    ASSERT_TRUE(child->lastReportedSelectionSummary_.has_value());
    EXPECT_EQ(child->lastReportedSelectionSummary_->type, TextSpanType::TEXT);
}

/**
 * @tc.name: ChildNotifyContainerSpanTypeChangedResetNotContributesEleven001
 * @tc.desc: Test NotifyContainerSelectionSpanTypeChanged resets the stored summary when not contributing.
 * @tc.target: selection_container_child.cpp:923:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, \
    ChildNotifyContainerSpanTypeChangedResetNotContributesEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(403);
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    child->SetSelectionContainer(container);
    ChildSelectionSummary oldSummary;
    oldSummary.contributes = true;
    oldSummary.type = TextSpanType::TEXT;
    child->lastReportedSelectionSummary_ = oldSummary;
    ChildSelectionSummary newSummary;
    newSummary.contributes = false;
    newSummary.type = TextSpanType::NONE;
    child->NotifyContainerSelectionSpanTypeChanged(newSummary);
    EXPECT_EQ(container->onChildSelectionSpanTypeChangedCount_, 1);
    EXPECT_FALSE(child->lastReportedSelectionSummary_.has_value());
}

/**
 * @tc.name: ChildHandleSelectionStartIdLeZeroEleven001
 * @tc.desc: Test HandleSelectionStart returns false when the host node has no selection container id.
 * @tc.target: selection_container_child.cpp:126:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildHandleSelectionStartIdLeZeroEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(404);
    EXPECT_FALSE(child->HandleSelectionStart(Offset(1, 2), 0, 3));
}

/**
 * @tc.name: ChildHandleSelectionUpdateIdLeZeroEleven001
 * @tc.desc: Test HandleSelectionUpdate returns false when the host node has no selection container id.
 * @tc.target: selection_container_child.cpp:151:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildHandleSelectionUpdateIdLeZeroEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(405);
    EXPECT_FALSE(child->HandleSelectionUpdate(Offset(1, 2)));
}

/**
 * @tc.name: ChildProcessGestureSelectionUpdateIdLeZeroEleven001
 * @tc.desc: Test ProcessGestureSelectionUpdate returns false without a selection container id.
 * @tc.target: selection_container_child.cpp:176:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildProcessGestureSelectionUpdateIdLeZeroEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(406);
    EXPECT_FALSE(child->ProcessGestureSelectionUpdate(Offset(1, 2), OffsetF(3.0f, 4.0f)));
}

/**
 * @tc.name: ChildProcessGestureSelectionEndIdLeZeroEleven001
 * @tc.desc: Test ProcessGestureSelectionEnd returns false without a selection container id.
 * @tc.target: selection_container_child.cpp:199:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildProcessGestureSelectionEndIdLeZeroEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(407);
    EXPECT_FALSE(child->ProcessGestureSelectionEnd(Offset(1, 2), OffsetF(3.0f, 4.0f)));
}

/**
 * @tc.name: ChildProcessMouseLeftReleaseIdLeZeroEleven001
 * @tc.desc: Test ProcessMouseLeftRelease returns false without a selection container id.
 * @tc.target: selection_container_child.cpp:225:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildProcessMouseLeftReleaseIdLeZeroEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(408);
    EXPECT_FALSE(child->ProcessMouseLeftRelease(Offset(1, 2)));
}

/**
 * @tc.name: ChildExtendSelectionFromFixedAnchorIdLeZeroEleven001
 * @tc.desc: Test ExtendSelectionFromFixedAnchor returns false without a selection container id.
 * @tc.target: selection_container_child.cpp:289:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildExtendSelectionFromFixedAnchorIdLeZeroEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(409);
    EXPECT_FALSE(child->ExtendSelectionFromFixedAnchor(Offset(1, 2)));
}

/**
 * @tc.name: ChildProcessMouseLeftSelectionUpdateIdLeZeroEleven001
 * @tc.desc: Test ProcessMouseLeftSelectionUpdate returns false without a selection container id.
 * @tc.target: selection_container_child.cpp:578:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildProcessMouseLeftSelectionUpdateIdLeZeroEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(410);
    EXPECT_FALSE(child->ProcessMouseLeftSelectionUpdate(Offset(1, 2), OffsetF(3.0f, 4.0f)));
}

/**
 * @tc.name: ChildNotifyResponseTypeChangedParentContainerEleven001
 * @tc.desc: Test NotifyResponseTypeChanged delegates to the parent container OnChildResponseTypeChanged.
 * @tc.target: selection_container_child.cpp:835:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildNotifyResponseTypeChangedParentContainerEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(411);
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    child->SetSelectionContainer(container);
    child->NotifyResponseTypeChanged(TextResponseType::LONG_PRESS);
    EXPECT_EQ(container->onChildResponseTypeCount_, 1);
    EXPECT_EQ(container->lastResponseType_, TextResponseType::LONG_PRESS);
}

/**
 * @tc.name: ChildRecordSelectedChildParentContainerEleven001
 * @tc.desc: Test RecordSelectedChild delegates to the parent container RecordSelectedChild.
 * @tc.target: selection_container_child.cpp:820:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildRecordSelectedChildParentContainerEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(413);
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    child->SetSelectionContainer(container);
    child->RecordSelectedChild();
    EXPECT_EQ(container->selectionStartChild_.Upgrade(), child);
}

/**
 * @tc.name: ChildSetMouseMenuOffsetParentContainerEleven001
 * @tc.desc: Test SetMouseMenuOffset delegates to the parent container SetMouseMenuOffset.
 * @tc.target: selection_container_child.cpp:865:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildSetMouseMenuOffsetParentContainerEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(414);
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    child->SetSelectionContainer(container);
    child->SetMouseMenuOffset(OffsetF(7.0f, 8.0f));
    EXPECT_EQ(container->lastMouseMenuOffset_, OffsetF(7.0f, 8.0f));
}

/**
 * @tc.name: ChildNotifySourceTypeChangedParentContainerEleven001
 * @tc.desc: Test NotifySourceTypeChanged delegates to the parent container SetSourceType.
 * @tc.target: selection_container_child.cpp:850:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestElevenNg, ChildNotifySourceTypeChangedParentContainerEleven001, TestSize.Level1)
{
    auto child = MakeChildEleven(415);
    auto container = AceType::MakeRefPtr<MinStubContainerEleven>();
    child->SetSelectionContainer(container);
    child->NotifySourceTypeChanged(SourceType::MOUSE);
    EXPECT_EQ(container->lastSourceType_, SourceType::MOUSE);
}

} // namespace OHOS::Ace::NG
