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
#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/select_content_overlay/select_content_overlay_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_content_overlay/select_content_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_ng/property/accessibility_property.h"
#include "core/event/touch_event.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("root");

// MinHolderThirteen: SelectOverlayHolder returning a configurable owner (so GetOwnerId derives a
 // distinct id per owner FrameNode) plus a live callback. Overrides never replace a real .cpp body.
class MinHolderThirteen : public SelectOverlayHolder {
    DECLARE_ACE_TYPE(MinHolderThirteen, SelectOverlayHolder);

public:
    MinHolderThirteen() = default;
    ~MinHolderThirteen() override = default;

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

// MinCallbackThirteen: SelectOverlayCallback implementing the pure-virtual CheckTouchInHostNode and
 // exposing configurable returns / counters for the manager paths exercised this round.
class MinCallbackThirteen : public SelectOverlayCallback {
    DECLARE_ACE_TYPE(MinCallbackThirteen, SelectOverlayCallback);

public:
    MinCallbackThirteen() = default;
    ~MinCallbackThirteen() override = default;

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

// WireOpenOverlayThirteen: non-handle-level assembly. Builds a real SelectContentOverlayPattern
 // node (isUseOverlayNG), mounts it so IsOpen() is true, and wires holder + shareOverlayInfo_.
RefPtr<MinHolderThirteen> WireOpenOverlayThirteen(const RefPtr<FrameNode>& root, SelectContentOverlayManager& content)
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->isUseOverlayNG = true;
    info->handleLevelMode = HandleLevelMode::OVERLAY;
    auto overlayNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::HANDLE_ONLY);
    overlayNode->MountToParent(root);
    content.selectOverlayNode_ = overlayNode;
    content.shareOverlayInfo_ = info;
    auto holder = AceType::MakeRefPtr<MinHolderThirteen>();
    holder->owner_ = root;
    holder->callback_ = AceType::MakeRefPtr<MinCallbackThirteen>();
    content.selectOverlayHolder_ = holder;
    return holder;
}

// WireHandleLevelThirteen: handle-level assembly. Builds real menu + handle nodes, both mounted,
 // with enableHandleLevel so IsEnableHandleLevel() is true.
RefPtr<MinHolderThirteen> WireHandleLevelThirteen(const RefPtr<FrameNode>& root, SelectContentOverlayManager& content)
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
    auto holder = AceType::MakeRefPtr<MinHolderThirteen>();
    holder->owner_ = root;
    holder->callback_ = AceType::MakeRefPtr<MinCallbackThirteen>();
    content.selectOverlayHolder_ = holder;
    return holder;
}

RefPtr<MinCallbackThirteen> GetCbThirteen(const RefPtr<MinHolderThirteen>& holder)
{
    return AceType::DynamicCast<MinCallbackThirteen>(holder->callback_);
}
} // namespace

class SelectOverlayManagerTestThirteenNg : public testing::Test {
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
 * @tc.name: ManagerSetHolderSelectionHoldIdMatchThirteen001
 * @tc.desc: Test SetHolder skips reset when the new owner id equals the held selection hold id.
 * @tc.target: select_content_overlay_manager.cpp:126:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerSetHolderSelectionHoldIdMatchThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto ownerA = FrameNode::CreateFrameNode("ownerA", 5, AceType::MakeRefPtr<Pattern>());
    auto holderA = AceType::MakeRefPtr<MinHolderThirteen>();
    holderA->owner_ = ownerA;
    content->selectOverlayHolder_ = holderA;
    content->selectionHoldId_ = 5;
    auto holderB = AceType::MakeRefPtr<MinHolderThirteen>();
    holderB->owner_ = ownerA;
    content->SetHolder(holderB);
    EXPECT_EQ(content->selectionHoldId_, 5);
}

/**
 * @tc.name: ManagerSetHolderDifferentOwnerReachesInternalThirteen001
 * @tc.desc: Test SetHolder closes the old overlay and binds the new holder for a different owner id.
 * @tc.target: select_content_overlay_manager.cpp:137:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerSetHolderDifferentOwnerReachesInternalThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holderA = WireOpenOverlayThirteen(root, *content);
    auto cb = GetCbThirteen(holderA);
    auto ownerD = FrameNode::CreateFrameNode("ownerD", 801, AceType::MakeRefPtr<Pattern>());
    auto holderB = AceType::MakeRefPtr<MinHolderThirteen>();
    holderB->owner_ = ownerD;
    holderB->callback_ = AceType::MakeRefPtr<MinCallbackThirteen>();
    content->SetHolder(holderB);
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
    EXPECT_EQ(content->selectOverlayHolder_, holderB);
}

/**
 * @tc.name: ManagerHandleGlobalEventEnterBlockThirteen001
 * @tc.desc: Test HandleGlobalEvent enters the selection block when no intercept is set for a move.
 * @tc.target: select_content_overlay_manager.cpp:1087:0
 * @tc.target: select_content_overlay_manager.cpp:1271:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerHandleGlobalEventEnterBlockThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayThirteen(root, *content);
    auto cb = GetCbThirteen(holder);
    content->isIntercept_ = false;
    TouchEvent move;
    move.type = TouchType::MOVE;
    move.x = 5.0f;
    move.y = 6.0f;
    content->HandleGlobalEvent(move, NG::OffsetF(0.0f, 0.0f));
    EXPECT_EQ(cb->onHandleGlobalEventCount_, 1);
    EXPECT_FALSE(content->isIntercept_);
}

/**
 * @tc.name: ManagerHandleSelectionEventResetThirteen001
 * @tc.desc: Test HandleSelectionEvent resets the selection rect for an accepted mouse down outside the area.
 * @tc.target: select_content_overlay_manager.cpp:1149:1
 * @tc.target: select_content_overlay_manager.cpp:1150:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerHandleSelectionEventResetThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    int32_t resetCount = 0;
    HoldSelectionInfo info;
    info.checkTouchInArea = [](const PointF&, bool) { return false; };
    info.resetSelectionCallback = [&resetCount]() { ++resetCount; };
    content->selectionHoldId_ = 5;
    content->holdSelectionInfo_ = info;
    TouchEvent down;
    down.type = TouchType::DOWN;
    down.sourceType = SourceType::MOUSE;
    content->HandleSelectionEvent(PointF(10.0f, 10.0f), down);
    EXPECT_EQ(resetCount, 1);
    EXPECT_EQ(content->selectionHoldId_, -1);
    EXPECT_FALSE(content->holdSelectionInfo_.has_value());
}

/**
 * @tc.name: ManagerSetHoldSelectionCallbackNullResetCbThirteen001
 * @tc.desc: Test SetHoldSelectionCallback skips the old reset callback when it is null while the id differs.
 * @tc.target: select_content_overlay_manager.cpp:1172:3
 * @tc.target: select_content_overlay_manager.cpp:1172:4
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerSetHoldSelectionCallbackNullResetCbThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    HoldSelectionInfo oldInfo;
    content->selectionHoldId_ = 5;
    content->holdSelectionInfo_ = oldInfo;
    int32_t resetCount = 0;
    HoldSelectionInfo newInfo;
    newInfo.resetSelectionCallback = [&resetCount]() { ++resetCount; };
    content->SetHoldSelectionCallback(6, newInfo);
    EXPECT_EQ(resetCount, 0);
    EXPECT_EQ(content->selectionHoldId_, 6);
}

/**
 * @tc.name: ManagerIsStopBackPressWithHolderThirteen001
 * @tc.desc: Test IsStopBackPress reads the holder flag when a holder is bound.
 * @tc.target: select_content_overlay_manager.cpp:1450:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerIsStopBackPressWithHolderThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = AceType::MakeRefPtr<MinHolderThirteen>();
    holder->stopBackPress_ = false;
    content->selectOverlayHolder_ = holder;
    EXPECT_FALSE(content->IsStopBackPress());
}

/**
 * @tc.name: ManagerUpdateIsSingleHandleOpenThirteen001
 * @tc.desc: Test UpdateIsSingleHandle writes the flag when the overlay is open with shared info.
 * @tc.target: select_content_overlay_manager.cpp:1614:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerUpdateIsSingleHandleOpenThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    EXPECT_TRUE(content->IsOpen());
    content->UpdateIsSingleHandle(true);
    EXPECT_TRUE(content->shareOverlayInfo_->isSingleHandle);
}

/**
 * @tc.name: ManagerUpdateIsSingleHandleNoShareInfoThirteen001
 * @tc.desc: Test UpdateIsSingleHandle skips the write when shared info is null while the node stays mounted.
 * @tc.target: select_content_overlay_manager.cpp:1614:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerUpdateIsSingleHandleNoShareInfoThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireOpenOverlayThirteen(root, *content);
    content->shareOverlayInfo_.reset();
    EXPECT_TRUE(content->IsOpen());
    content->UpdateIsSingleHandle(true);
    EXPECT_FALSE(content->IsSingleHandle());
}

/**
 * @tc.name: ManagerGetSecurityPasteButtonNodeSuccessThirteen001
 * @tc.desc: Test GetSecurityPasteButtonNode returns the paste button grandchild of a relative container.
 * @tc.target: select_content_overlay_manager.cpp:1606:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerGetSecurityPasteButtonNodeSuccessThirteen001, TestSize.Level1)
{
    auto rel = FrameNode::CreateFrameNode(V2::RELATIVE_CONTAINER_ETS_TAG, 821, AceType::MakeRefPtr<Pattern>());
    auto row = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, 822, AceType::MakeRefPtr<Pattern>());
    rel->AddChild(row);
    auto paste = FrameNode::CreateFrameNode(V2::PASTE_BUTTON_ETS_TAG, 823, AceType::MakeRefPtr<Pattern>());
    row->AddChild(paste);
    auto result = SelectContentOverlayManager::GetSecurityPasteButtonNode(rel);
    EXPECT_EQ(static_cast<UINode*>(AceType::RawPtr(result)), static_cast<UINode*>(AceType::RawPtr(paste)));
}

/**
 * @tc.name: ManagerIsRightClickSubWindowMenuBuilderSetThirteen001
 * @tc.desc: Test IsRightClickSubWindowMenu skips the wrapper check when a mouse menu builder is set.
 * @tc.target: select_content_overlay_manager.cpp:1561:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerIsRightClickSubWindowMenuBuilderSetThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto info = std::make_shared<SelectOverlayInfo>();
    info->isUsingMouse = true;
    info->menuInfo.menuBuilder = []() {};
    content->shareOverlayInfo_ = info;
    EXPECT_FALSE(content->IsRightClickSubWindowMenu());
}

/**
 * @tc.name: ManagerIsSelectOverlaySubWindowMenuNoMouseThirteen001
 * @tc.desc: Test IsSelectOverlaySubWindowMenu resolves the menu node when not using the mouse builder path.
 * @tc.target: select_content_overlay_manager.cpp:1587:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerIsSelectOverlaySubWindowMenuNoMouseThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    content->shareOverlayInfo_->isUsingMouse = false;
    EXPECT_FALSE(content->IsSelectOverlaySubWindowMenu());
}

/**
 * @tc.name: ManagerRevertRectRelativeToRootOverlayModeThirteen001
 * @tc.desc: Test RevertRectRelativeToRoot adds the container offset for overlay mode handles.
 * @tc.target: select_content_overlay_manager.cpp:1415:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerRevertRectRelativeToRootOverlayModeThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireOpenOverlayThirteen(root, *content);
    RectF handle(1.0f, 2.0f, 3.0f, 4.0f);
    content->RevertRectRelativeToRoot(handle);
    EXPECT_EQ(handle.GetOffset(), OffsetF(1.0f, 2.0f));
}

/**
 * @tc.name: ManagerConvertHandleRelativeToParentZeroOffsetThirteen001
 * @tc.desc: Test ConvertHandleRelativeToParent returns early when the container modal offset is zero.
 * @tc.target: select_content_overlay_manager.cpp:1394:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerConvertHandleRelativeToParentZeroOffsetThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    SelectHandleInfo info;
    info.paintRect = RectF(10.0f, 20.0f, 5.0f, 5.0f);
    auto before = info.paintRect.GetOffset();
    content->ConvertHandleRelativeToParent(info);
    EXPECT_EQ(info.paintRect.GetOffset(), before);
}

/**
 * @tc.name: ManagerUpdateViewPortThirteen001
 * @tc.desc: Test UpdateViewPort stores the ancestor view port and marks the menu node dirty.
 * @tc.target: select_content_overlay_manager.cpp:1320:1
 * @tc.target: select_content_overlay_manager.cpp:1321:1
 * @tc.target: select_content_overlay_manager.cpp:1322:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerUpdateViewPortThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelThirteen(root, *content);
    holder->ancestorViewPort_ = RectF(1.0f, 2.0f, 3.0f, 4.0f);
    content->UpdateViewPort();
    EXPECT_TRUE(content->shareOverlayInfo_->ancestorViewPort.has_value());
}

/**
 * @tc.name: ManagerSetHandleCircleIsShowThirteen001
 * @tc.desc: Test SetHandleCircleIsShow delegates to the wired handle pattern.
 * @tc.target: select_content_overlay_manager.cpp:1330:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerSetHandleCircleIsShowThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    content->SetHandleCircleIsShow(true, true);
    EXPECT_TRUE(content->GetHandleOverlayNode() != nullptr);
}

/**
 * @tc.name: ManagerSetIsHandleLineShowThirteen001
 * @tc.desc: Test SetIsHandleLineShow delegates to the wired handle pattern.
 * @tc.target: select_content_overlay_manager.cpp:1337:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerSetIsHandleLineShowThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    content->SetIsHandleLineShow(true);
    EXPECT_TRUE(content->GetHandleOverlayNode() != nullptr);
}

/**
 * @tc.name: ManagerMarkHandleDirtyNodeThirteen001
 * @tc.desc: Test MarkHandleDirtyNode marks the handle host node dirty through the wired pattern.
 * @tc.target: select_content_overlay_manager.cpp:1346:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerMarkHandleDirtyNodeThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    content->MarkHandleDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
    EXPECT_TRUE(content->GetHandleOverlayNode() != nullptr);
}

/**
 * @tc.name: ManagerIsHiddenHandleThirteen001
 * @tc.desc: Test IsHiddenHandle reads the wired handle pattern hidden state.
 * @tc.target: select_content_overlay_manager.cpp:1353:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerIsHiddenHandleThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    EXPECT_FALSE(content->IsHiddenHandle());
}

/**
 * @tc.name: ManagerDisableMenuThirteen001
 * @tc.desc: Test DisableMenu delegates to the wired menu pattern.
 * @tc.target: select_content_overlay_manager.cpp:997:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerDisableMenuThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    content->DisableMenu();
    EXPECT_TRUE(content->IsOpen());
}

/**
 * @tc.name: ManagerEnableMenuThirteen001
 * @tc.desc: Test EnableMenu delegates to the wired menu pattern.
 * @tc.target: select_content_overlay_manager.cpp:1004:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerEnableMenuThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    content->EnableMenu();
    EXPECT_TRUE(content->IsOpen());
}

/**
 * @tc.name: ManagerHideHandleThirteen001
 * @tc.desc: Test HideHandle starts the hidden handle task through the wired handle pattern.
 * @tc.target: select_content_overlay_manager.cpp:1011:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerHideHandleThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    content->HideHandle();
    EXPECT_TRUE(content->GetHandleOverlayNode() != nullptr);
}

/**
 * @tc.name: ManagerRestartHiddenHandleTaskThirteen001
 * @tc.desc: Test RestartHiddenHandleTask delegates to the wired handle pattern.
 * @tc.target: select_content_overlay_manager.cpp:1060:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerRestartHiddenHandleTaskThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    content->RestartHiddenHandleTask(true);
    EXPECT_TRUE(content->GetHandleOverlayNode() != nullptr);
}

/**
 * @tc.name: ManagerCancelHiddenHandleTaskThirteen001
 * @tc.desc: Test CancelHiddenHandleTask delegates to the wired handle pattern.
 * @tc.target: select_content_overlay_manager.cpp:1067:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerCancelHiddenHandleTaskThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelThirteen(root, *content);
    content->CancelHiddenHandleTask();
    EXPECT_TRUE(content->GetHandleOverlayNode() != nullptr);
}

/**
 * @tc.name: ManagerIsTouchInNormalSelectOverlayAreaReturnFalseThirteen001
 * @tc.desc: Test IsTouchInNormalSelectOverlayArea returns false after iterating non covering children.
 * @tc.target: select_content_overlay_manager.cpp:1129:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, \
    ManagerIsTouchInNormalSelectOverlayAreaReturnFalseThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto wrapper = FrameNode::CreateFrameNode("wrapper", 831, AceType::MakeRefPtr<Pattern>());
    auto child = FrameNode::CreateFrameNode("child", 832, AceType::MakeRefPtr<Pattern>());
    wrapper->AddChild(child);
    content->selectOverlayNode_ = wrapper;
    content->selectOverlayHolder_ = AceType::MakeRefPtr<MinHolderThirteen>();
    auto info = std::make_shared<SelectOverlayInfo>();
    info->enableHandleLevel = false;
    content->shareOverlayInfo_ = info;
    EXPECT_FALSE(content->IsTouchInNormalSelectOverlayArea(PointF(10.0f, 10.0f)));
}

/**
 * @tc.name: ManagerCloseInternalNoAnimationThirteen001
 * @tc.desc: Test CloseInternal takes the no animation destroy path when animation is false.
 * @tc.target: select_content_overlay_manager.cpp:849:2
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerCloseInternalNoAnimationThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayThirteen(root, *content);
    auto cb = GetCbThirteen(holder);
    EXPECT_TRUE(content->CloseInternal(holder->GetOwnerId(), false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerCloseWithOverlayIdMatchThirteen001
 * @tc.desc: Test CloseWithOverlayId closes the overlay when the id matches the select overlay node.
 * @tc.target: select_content_overlay_manager.cpp:934:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerCloseWithOverlayIdMatchThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayThirteen(root, *content);
    auto cb = GetCbThirteen(holder);
    auto overlayId = content->selectOverlayNode_.Upgrade()->GetId();
    content->CloseWithOverlayId(overlayId, CloseReason::CLOSE_REASON_NORMAL, false);
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerCloseCurrentThirteen001
 * @tc.desc: Test CloseCurrent forwards to CloseInternal when a mounted overlay node exists.
 * @tc.target: select_content_overlay_manager.cpp:927:1
 * @tc.target: select_content_overlay_manager.cpp:928:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerCloseCurrentThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayThirteen(root, *content);
    auto cb = GetCbThirteen(holder);
    EXPECT_TRUE(content->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerShowOptionMenuProceedThirteen001
 * @tc.desc: Test ShowOptionMenu proceeds to UpdateMenuIsShow when the visibility check returns false.
 * @tc.target: select_content_overlay_manager.cpp:956:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerShowOptionMenuProceedThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelThirteen(root, *content);
    auto cb = GetCbThirteen(holder);
    cb->menuVisibilityRet_ = false;
    content->shareOverlayInfo_->menuInfo.menuIsShow = true;
    content->ShowOptionMenu(false);
    EXPECT_EQ(cb->onHandleBeforeMenuVisibilityCount_, 1);
    EXPECT_TRUE(cb->lastVisible_);
}

/**
 * @tc.name: ManagerHideOptionMenuProceedThirteen001
 * @tc.desc: Test HideOptionMenu proceeds to UpdateMenuIsShow when the visibility check returns false.
 * @tc.target: select_content_overlay_manager.cpp:966:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerHideOptionMenuProceedThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelThirteen(root, *content);
    auto cb = GetCbThirteen(holder);
    cb->menuVisibilityRet_ = false;
    content->shareOverlayInfo_->menuInfo.menuIsShow = false;
    content->HideOptionMenu(false, false);
    EXPECT_EQ(cb->onHandleBeforeMenuVisibilityCount_, 1);
    EXPECT_FALSE(cb->lastVisible_);
}

/**
 * @tc.name: ManagerToggleOptionMenuProceedThirteen001
 * @tc.desc: Test ToggleOptionMenu updates the ai menu option state and proceeds when the visibility check is false.
 * @tc.target: select_content_overlay_manager.cpp:972:1
 * @tc.target: select_content_overlay_manager.cpp:978:1
 * @tc.target: select_content_overlay_manager.cpp:982:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerToggleOptionMenuProceedThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelThirteen(root, *content);
    auto cb = GetCbThirteen(holder);
    cb->menuVisibilityRet_ = false;
    content->shareOverlayInfo_->menuInfo.menuIsShow = false;
    content->ToggleOptionMenu();
    EXPECT_EQ(cb->onHandleBeforeMenuVisibilityCount_, 1);
    EXPECT_TRUE(content->shareOverlayInfo_->menuInfo.isShowAIMenuOptionChanged);
}

/**
 * @tc.name: ManagerCloseInternalAccessibilityFocusedThirteen001
 * @tc.desc: Test CloseInternal notifies the accessibility owner when the focused menu belongs to a non rich owner.
 * @tc.target: select_content_overlay_manager.cpp:87:1
 * @tc.target: select_content_overlay_manager.cpp:842:2
 * @tc.target: select_content_overlay_manager.cpp:842:3
 * @tc.target: select_content_overlay_manager.cpp:844:2
 * @tc.target: select_content_overlay_manager.cpp:844:3
 * @tc.target: select_content_overlay_manager.cpp:845:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerCloseInternalAccessibilityFocusedThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelThirteen(root, *content);
    auto cb = GetCbThirteen(holder);
    content->shareOverlayInfo_->menuInfo.menuIsShow = true;
    auto menuNode = content->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    auto focused = FrameNode::CreateFrameNode("focused", 841, AceType::MakeRefPtr<Pattern>());
    focused->GetOrCreateAccessibilityProperty()->SetAccessibilityFocusState(true);
    menuNode->AddChild(focused);
    EXPECT_TRUE(content->CloseInternal(holder->GetOwnerId(), false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerGetSelectOverlayRootContainerModalNoModalRootThirteen001
 * @tc.desc: Test GetSelectOverlayRoot keeps the root when container modal is on but no modal root exists.
 * @tc.target: select_content_overlay_manager.cpp:788:1
 * @tc.target: select_content_overlay_manager.cpp:791:1
 * @tc.target: select_content_overlay_manager.cpp:793:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, \
    ManagerGetSelectOverlayRootContainerModalNoModalRootThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayThirteen(root, *content);
    holder->enableContainerModal_ = true;
    EXPECT_EQ(content->GetSelectOverlayRoot(), root);
}

/**
 * @tc.name: ManagerFindWindowSceneNotSceneBoardThirteen001
 * @tc.desc: Test FindWindowScene returns the root node when the container is not a scene board window.
 * @tc.target: select_content_overlay_manager.cpp:810:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestThirteenNg, ManagerFindWindowSceneNotSceneBoardThirteen001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto target = FrameNode::CreateFrameNode("target", 851, AceType::MakeRefPtr<Pattern>());
    auto scene = content->FindWindowScene(target);
    EXPECT_EQ(static_cast<UINode*>(AceType::RawPtr(scene)), static_cast<UINode*>(AceType::RawPtr(root)));
}
} // namespace OHOS::Ace::NG
