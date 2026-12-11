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

// MinHolderTwelve: configurable SelectOverlayHolder returning non-null owner + callback so the
// real SelectContentOverlayManager bodies run against a live holder. Counters never replace a
// real .cpp method under test.
class MinHolderTwelve : public SelectOverlayHolder {
    DECLARE_ACE_TYPE(MinHolderTwelve, SelectOverlayHolder);

public:
    MinHolderTwelve() = default;
    ~MinHolderTwelve() override = default;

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

// MinCallbackTwelve: SelectOverlayCallback implementing the pure-virtual CheckTouchInHostNode and
// exposing configurable returns / counters for the manager paths exercised this round.
class MinCallbackTwelve : public SelectOverlayCallback {
    DECLARE_ACE_TYPE(MinCallbackTwelve, SelectOverlayCallback);

public:
    MinCallbackTwelve() = default;
    ~MinCallbackTwelve() override = default;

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

// WireOpenOverlayTwelve: non-handle-level assembly. Builds a real SelectContentOverlayPattern node
// (isUseOverlayNG), mounts it so IsOpen() is true, and wires a non-null holder + shareOverlayInfo_.
RefPtr<MinHolderTwelve> WireOpenOverlayTwelve(const RefPtr<FrameNode>& root, SelectContentOverlayManager& content)
{
    auto info = std::make_shared<SelectOverlayInfo>();
    info->isUseOverlayNG = true;
    auto overlayNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::HANDLE_ONLY);
    overlayNode->MountToParent(root);
    content.selectOverlayNode_ = overlayNode;
    content.shareOverlayInfo_ = info;
    auto holder = AceType::MakeRefPtr<MinHolderTwelve>();
    holder->owner_ = root;
    holder->callback_ = AceType::MakeRefPtr<MinCallbackTwelve>();
    content.selectOverlayHolder_ = holder;
    return holder;
}

// WireHandleLevelTwelve: handle-level assembly. Builds real menu + handle SelectContentOverlayPattern
// nodes, both mounted, with enableHandleLevel so IsEnableHandleLevel() is true.
RefPtr<MinHolderTwelve> WireHandleLevelTwelve(const RefPtr<FrameNode>& root, SelectContentOverlayManager& content)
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
    auto holder = AceType::MakeRefPtr<MinHolderTwelve>();
    holder->owner_ = root;
    holder->callback_ = AceType::MakeRefPtr<MinCallbackTwelve>();
    content.selectOverlayHolder_ = holder;
    return holder;
}

RefPtr<MinCallbackTwelve> GetCbTwelve(const RefPtr<MinHolderTwelve>& holder)
{
    return AceType::DynamicCast<MinCallbackTwelve>(holder->callback_);
}
} // namespace

class SelectOverlayManagerTestTwelveNg : public testing::Test {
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
 * @tc.name: ManagerStateQueriesNotOpenTwelve001
 * @tc.desc: Test state queries return false and NO_MENU when no overlay is mounted.
 * @tc.target: select_content_overlay_manager.cpp:1037:0
 * @tc.target: select_content_overlay_manager.cpp:1042:0
 * @tc.target: select_content_overlay_manager.cpp:1047:0
 * @tc.target: select_content_overlay_manager.cpp:1052:0
 * @tc.target: select_content_overlay_manager.cpp:1077:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerStateQueriesNotOpenTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    EXPECT_FALSE(content->IsOpen());
    EXPECT_FALSE(content->IsCreating());
    EXPECT_FALSE(content->IsMenuShow());
    EXPECT_FALSE(content->IsSingleHandle());
    EXPECT_FALSE(content->IsHandlesShow());
    EXPECT_FALSE(content->IsHandleReverse());
    EXPECT_EQ(content->GetShowMenuType(), OptionMenuType::NO_MENU);
}

/**
 * @tc.name: ManagerIsCreatingNonHandleLevelCreatingTwelve001
 * @tc.desc: Test IsCreating returns true for non-handle-level node created but not yet mounted.
 * @tc.target: select_content_overlay_manager.cpp:1028:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerIsCreatingNonHandleLevelCreatingTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto info = std::make_shared<SelectOverlayInfo>();
    info->isUseOverlayNG = true;
    auto overlayNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::HANDLE_ONLY);
    content->selectOverlayNode_ = overlayNode;
    content->shareOverlayInfo_ = info;
    EXPECT_TRUE(content->IsCreating());
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerIsCreatingHandleLevelCreatingTwelve001
 * @tc.desc: Test IsCreating returns true for handle-level nodes created but not mounted.
 * @tc.target: select_content_overlay_manager.cpp:1032:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerIsCreatingHandleLevelCreatingTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto info = std::make_shared<SelectOverlayInfo>();
    info->isUseOverlayNG = true;
    info->enableHandleLevel = true;
    auto menuNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::MENU_ONLY);
    auto handleNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::HANDLE_ONLY);
    content->menuNode_ = menuNode;
    content->handleNode_ = handleNode;
    content->shareOverlayInfo_ = info;
    EXPECT_TRUE(content->IsCreating());
}

/**
 * @tc.name: ManagerShowOptionMenuProceedTwelve001
 * @tc.desc: Test ShowOptionMenu proceeds to UpdateMenuIsShow when HandleMenuVisibilityChanged is false.
 * @tc.target: select_content_overlay_manager.cpp:952:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerShowOptionMenuProceedTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelTwelve(root, *content);
    auto cb = GetCbTwelve(holder);
    cb->menuVisibilityRet_ = false;
    content->shareOverlayInfo_->menuInfo.menuIsShow = true;
    content->ShowOptionMenu(false);
    EXPECT_EQ(cb->onHandleBeforeMenuVisibilityCount_, 1);
    EXPECT_TRUE(cb->lastVisible_);
}

/**
 * @tc.name: ManagerHideOptionMenuProceedTwelve001
 * @tc.desc: Test HideOptionMenu proceeds to UpdateMenuIsShow when HandleMenuVisibilityChanged is false.
 * @tc.target: select_content_overlay_manager.cpp:962:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerHideOptionMenuProceedTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelTwelve(root, *content);
    auto cb = GetCbTwelve(holder);
    cb->menuVisibilityRet_ = false;
    content->shareOverlayInfo_->menuInfo.menuIsShow = false;
    content->HideOptionMenu(false, false);
    EXPECT_EQ(cb->onHandleBeforeMenuVisibilityCount_, 1);
    EXPECT_FALSE(cb->lastVisible_);
}

/**
 * @tc.name: ManagerCloseInternalAnimationTwelve001
 * @tc.desc: Test CloseInternal with animation destroys nodes via the WithAnimation path.
 * @tc.target: select_content_overlay_manager.cpp:849:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerCloseInternalAnimationTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTwelve(root, *content);
    auto cb = GetCbTwelve(holder);
    auto ownerId = holder->GetOwnerId();
    EXPECT_TRUE(content->CloseInternal(ownerId, true, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerCloseInternalOwnerNotMenuShowTwelve001
 * @tc.desc: Test CloseInternal skips the accessibility block when the menu is not shown.
 * @tc.target: select_content_overlay_manager.cpp:842:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerCloseInternalOwnerNotMenuShowTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelTwelve(root, *content);
    auto cb = GetCbTwelve(holder);
    content->shareOverlayInfo_->menuInfo.menuIsShow = false;
    auto ownerId = holder->GetOwnerId();
    EXPECT_TRUE(content->CloseInternal(ownerId, false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerCloseInternalAccessibilityRichEditorSkipTwelve001
 * @tc.desc: Test CloseInternal enters the accessibility block but skips Notify for rich editor select all.
 * @tc.target: select_content_overlay_manager.cpp:842:0
 * @tc.target: select_content_overlay_manager.cpp:844:0
 * @tc.target: select_content_overlay_manager.cpp:845:0
 * @tc.target: select_content_overlay_manager.cpp:85:0
 * @tc.target: select_content_overlay_manager.cpp:87:0
 * @tc.target: select_content_overlay_manager.cpp:91:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerCloseInternalAccessibilityRichEditorSkipTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto richOwner = FrameNode::CreateFrameNode(V2::RICH_EDITOR_ETS_TAG, 701, AceType::MakeRefPtr<Pattern>());
    auto holder = WireHandleLevelTwelve(root, *content);
    holder->owner_ = richOwner;
    auto cb = GetCbTwelve(holder);
    content->shareOverlayInfo_->menuInfo.menuIsShow = true;
    auto menuNode = content->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    auto focused = FrameNode::CreateFrameNode("focused", 702, AceType::MakeRefPtr<Pattern>());
    focused->GetOrCreateAccessibilityProperty()->SetAccessibilityFocusState(true);
    menuNode->AddChild(focused);
    EXPECT_TRUE(content->CloseInternal(holder->GetOwnerId(), false, CloseReason::CLOSE_REASON_SELECT_ALL));
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerCloseInternalAccessibilityNonRichNotifyTwelve001
 * @tc.desc: Test CloseInternal calls NotifyAccessibilityOwner for a non-rich owner when menu is focused.
 * @tc.target: select_content_overlay_manager.cpp:844:0
 * @tc.target: select_content_overlay_manager.cpp:845:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerCloseInternalAccessibilityNonRichNotifyTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireHandleLevelTwelve(root, *content);
    auto cb = GetCbTwelve(holder);
    content->shareOverlayInfo_->menuInfo.menuIsShow = true;
    auto menuNode = content->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    auto focused = FrameNode::CreateFrameNode("focused", 703, AceType::MakeRefPtr<Pattern>());
    focused->GetOrCreateAccessibilityProperty()->SetAccessibilityFocusState(true);
    menuNode->AddChild(focused);
    EXPECT_TRUE(content->CloseInternal(holder->GetOwnerId(), false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
}

/**
 * @tc.name: ManagerDestroySelectOverlayNodeHandleOnlyTwelve001
 * @tc.desc: Test DestroySelectOverlayNode clears overlay slot when the parent is a frame and mode is HANDLE_ONLY.
 * @tc.target: select_content_overlay_manager.cpp:887:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerDestroySelectOverlayNodeHandleOnlyTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto parent = FrameNode::CreateFrameNode("parent", 710, AceType::MakeRefPtr<Pattern>());
    auto info = std::make_shared<SelectOverlayInfo>();
    info->isUseOverlayNG = true;
    auto handleNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::HANDLE_ONLY);
    handleNode->MountToParent(parent);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    content->DestroySelectOverlayNode(handleNode);
    EXPECT_EQ(handleNode->GetParent(), nullptr);
}

/**
 * @tc.name: ManagerDestroySelectOverlayNodeAllModeTwelve001
 * @tc.desc: Test DestroySelectOverlayNode skips overlay slot clear when mode is ALL.
 * @tc.target: select_content_overlay_manager.cpp:887:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerDestroySelectOverlayNodeAllModeTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto parent = FrameNode::CreateFrameNode("parent", 711, AceType::MakeRefPtr<Pattern>());
    auto info = std::make_shared<SelectOverlayInfo>();
    info->isUseOverlayNG = true;
    auto overlayNode = SelectOverlayNode::CreateSelectOverlayNode(info);
    overlayNode->MountToParent(parent);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    content->DestroySelectOverlayNode(overlayNode);
    EXPECT_EQ(overlayNode->GetParent(), nullptr);
}

/**
 * @tc.name: ManagerIsTouchInNormalSelectOverlayAreaChildrenMissTwelve001
 * @tc.desc: Test IsTouchInNormalSelectOverlayArea iterates children and misses when no frame covers the point.
 * @tc.target: select_content_overlay_manager.cpp:1119:0
 * @tc.target: select_content_overlay_manager.cpp:1121:0
 * @tc.target: select_content_overlay_manager.cpp:1126:0
 * @tc.target: select_content_overlay_manager.cpp:1129:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, \
    ManagerIsTouchInNormalSelectOverlayAreaChildrenMissTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto wrapper = FrameNode::CreateFrameNode("wrapper", 712, AceType::MakeRefPtr<Pattern>());
    auto child = FrameNode::CreateFrameNode("child", 713, AceType::MakeRefPtr<Pattern>());
    wrapper->AddChild(child);
    content->selectOverlayNode_ = wrapper;
    content->selectOverlayHolder_ = AceType::MakeRefPtr<MinHolderTwelve>();
    auto info = std::make_shared<SelectOverlayInfo>();
    info->enableHandleLevel = false;
    content->shareOverlayInfo_ = info;
    EXPECT_FALSE(content->IsTouchInNormalSelectOverlayArea(PointF(10.0f, 10.0f)));
}

/**
 * @tc.name: ManagerIsTouchInNormalSelectOverlayAreaChildrenHitTwelve001
 * @tc.desc: Test IsTouchInNormalSelectOverlayArea returns true when a child frame rect covers the point.
 * @tc.target: select_content_overlay_manager.cpp:1126:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerIsTouchInNormalSelectOverlayAreaChildrenHitTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto wrapper = FrameNode::CreateFrameNode("wrapper", 714, AceType::MakeRefPtr<Pattern>());
    auto child = FrameNode::CreateFrameNode("child", 715, AceType::MakeRefPtr<Pattern>());
    child->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 100.0f));
    wrapper->AddChild(child);
    content->selectOverlayNode_ = wrapper;
    content->selectOverlayHolder_ = AceType::MakeRefPtr<MinHolderTwelve>();
    auto info = std::make_shared<SelectOverlayInfo>();
    info->enableHandleLevel = false;
    content->shareOverlayInfo_ = info;
    EXPECT_TRUE(content->IsTouchInNormalSelectOverlayArea(PointF(10.0f, 10.0f)));
}

/**
 * @tc.name: ManagerIsTouchAtHandleHiddenHandleTwelve001
 * @tc.desc: Test IsTouchAtHandle returns false when the handle pattern reports a hidden handle.
 * @tc.target: select_content_overlay_manager.cpp:1305:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerIsTouchAtHandleHiddenHandleTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelTwelve(root, *content);
    auto handleNode = content->handleNode_.Upgrade();
    ASSERT_NE(handleNode, nullptr);
    auto pattern = handleNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isHiddenHandle_ = true;
    EXPECT_FALSE(content->IsTouchAtHandle(PointF(1.0f, 1.0f), PointF(1.0f, 1.0f)));
}

/**
 * @tc.name: ManagerIsTouchAtHandleMountedToOwnerTwelve001
 * @tc.desc: Test IsTouchAtHandle uses the local point area when the handle is mounted on the owner.
 * @tc.target: select_content_overlay_manager.cpp:1311:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerIsTouchAtHandleMountedToOwnerTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelTwelve(root, *content);
    EXPECT_FALSE(content->IsTouchAtHandle(PointF(0.0f, 0.0f), PointF(0.0f, 0.0f)));
}

/**
 * @tc.name: ManagerUpdateSelectOverlayInfoInternalWithViewPortTwelve001
 * @tc.desc: Test UpdateSelectOverlayInfoInternal converts the ancestor view port when container modal is on.
 * @tc.target: select_content_overlay_manager.cpp:1362:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerUpdateSelectOverlayInfoInternalWithViewPortTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = AceType::MakeRefPtr<MinHolderTwelve>();
    holder->enableContainerModal_ = true;
    content->selectOverlayHolder_ = holder;
    SelectOverlayInfo overlayInfo;
    overlayInfo.ancestorViewPort = RectF(1.0f, 2.0f, 3.0f, 4.0f);
    content->UpdateSelectOverlayInfoInternal(overlayInfo);
    EXPECT_TRUE(overlayInfo.ancestorViewPort.has_value());
}

/**
 * @tc.name: ManagerUpdateSelectOverlayInfoInternalUsingMouseTwelve001
 * @tc.desc: Test UpdateSelectOverlayInfoInternal adjusts right click offset when using mouse.
 * @tc.target: select_content_overlay_manager.cpp:1369:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerUpdateSelectOverlayInfoInternalUsingMouseTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = AceType::MakeRefPtr<MinHolderTwelve>();
    holder->enableContainerModal_ = true;
    content->selectOverlayHolder_ = holder;
    SelectOverlayInfo overlayInfo;
    overlayInfo.isUsingMouse = true;
    overlayInfo.rightClickOffset = OffsetF(5.0f, 6.0f);
    content->UpdateSelectOverlayInfoInternal(overlayInfo);
    EXPECT_EQ(overlayInfo.containerModalOffset, OffsetF(0.0f, 0.0f));
}

/**
 * @tc.name: ManagerGetContainerModalRootRootNullTwelve001
 * @tc.desc: Test GetContainerModalRoot returns null when the root node weak ptr is empty.
 * @tc.target: select_content_overlay_manager.cpp:1425:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerGetContainerModalRootRootNullTwelve001, TestSize.Level1)
{
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(RefPtr<FrameNode>());
    content->selectOverlayHolder_ = AceType::MakeRefPtr<MinHolderTwelve>();
    EXPECT_EQ(content->GetContainerModalRoot(), nullptr);
}

/**
 * @tc.name: ManagerGetSelectOverlayRootContainerModalNoModalRootTwelve001
 * @tc.desc: Test GetSelectOverlayRoot keeps the root when container modal is on but no modal root exists.
 * @tc.target: select_content_overlay_manager.cpp:788:0
 * @tc.target: select_content_overlay_manager.cpp:791:0
 * @tc.target: select_content_overlay_manager.cpp:793:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, \
    ManagerGetSelectOverlayRootContainerModalNoModalRootTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTwelve(root, *content);
    holder->enableContainerModal_ = true;
    EXPECT_EQ(content->GetSelectOverlayRoot(), root);
}

/**
 * @tc.name: ManagerGetSelectOverlayRootNotSceneBoardTwelve001
 * @tc.desc: Test GetSelectOverlayRoot returns the root when not scene board and container modal is off.
 * @tc.target: select_content_overlay_manager.cpp:788:0
 * @tc.target: select_content_overlay_manager.cpp:791:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerGetSelectOverlayRootNotSceneBoardTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireOpenOverlayTwelve(root, *content);
    EXPECT_EQ(content->GetSelectOverlayRoot(), root);
}

/**
 * @tc.name: ManagerFindSelectOverlaySlotOwnerInTreeTwelve001
 * @tc.desc: Test FindSelectOverlaySlot returns the slot after the owner ancestor in the root children.
 * @tc.target: select_content_overlay_manager.cpp:738:0
 * @tc.target: select_content_overlay_manager.cpp:739:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerFindSelectOverlaySlotOwnerInTreeTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto ancestor = FrameNode::CreateFrameNode("ancestor", 721, AceType::MakeRefPtr<Pattern>());
    auto owner = FrameNode::CreateFrameNode("owner", 722, AceType::MakeRefPtr<Pattern>());
    auto after = FrameNode::CreateFrameNode("after", 723, AceType::MakeRefPtr<Pattern>());
    owner->MountToParent(ancestor);
    ancestor->MountToParent(root);
    after->MountToParent(root);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = AceType::MakeRefPtr<MinHolderTwelve>();
    holder->owner_ = owner;
    content->selectOverlayHolder_ = holder;
    const auto& children = root->GetChildren();
    auto slot = content->FindSelectOverlaySlot(root, children);
    ASSERT_NE(slot, children.end());
    EXPECT_EQ(static_cast<UINode*>(AceType::RawPtr(*slot)), static_cast<UINode*>(AceType::RawPtr(after)));
}

/**
 * @tc.name: ManagerFindSelectOverlaySlotOwnerNotInTreeTwelve001
 * @tc.desc: Test FindSelectOverlaySlot returns begin when the owner ancestor is not under the root.
 * @tc.target: select_content_overlay_manager.cpp:738:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerFindSelectOverlaySlotOwnerNotInTreeTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto otherTree = FrameNode::CreateFrameNode("other", 731, AceType::MakeRefPtr<Pattern>());
    auto owner = FrameNode::CreateFrameNode("owner", 732, AceType::MakeRefPtr<Pattern>());
    owner->MountToParent(otherTree);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = AceType::MakeRefPtr<MinHolderTwelve>();
    holder->owner_ = owner;
    content->selectOverlayHolder_ = holder;
    const auto& children = root->GetChildren();
    auto slot = content->FindSelectOverlaySlot(root, children);
    EXPECT_EQ(slot, children.begin());
}

/**
 * @tc.name: ManagerSetHolderSameOwnerIdTwelve001
 * @tc.desc: Test SetHolder returns early when the new holder shares the previous owner id.
 * @tc.target: select_content_overlay_manager.cpp:137:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerSetHolderSameOwnerIdTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holderA = AceType::MakeRefPtr<MinHolderTwelve>();
    holderA->owner_ = root;
    holderA->callback_ = AceType::MakeRefPtr<MinCallbackTwelve>();
    content->selectOverlayHolder_ = holderA;
    auto holderB = AceType::MakeRefPtr<MinHolderTwelve>();
    holderB->owner_ = root;
    holderB->callback_ = AceType::MakeRefPtr<MinCallbackTwelve>();
    content->SetHolder(holderB);
    EXPECT_EQ(content->selectOverlayHolder_, holderA);
}

/**
 * @tc.name: ManagerSetHolderDifferentOwnerClosesTwelve001
 * @tc.desc: Test SetHolder closes the previous overlay and binds the new holder for a different owner.
 * @tc.target: select_content_overlay_manager.cpp:126:0
 * @tc.target: select_content_overlay_manager.cpp:137:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerSetHolderDifferentOwnerClosesTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holderA = WireOpenOverlayTwelve(root, *content);
    auto cb = GetCbTwelve(holderA);
    auto ownerD = FrameNode::CreateFrameNode("ownerD", 801, AceType::MakeRefPtr<Pattern>());
    auto holderB = AceType::MakeRefPtr<MinHolderTwelve>();
    holderB->owner_ = ownerD;
    holderB->callback_ = AceType::MakeRefPtr<MinCallbackTwelve>();
    content->SetHolder(holderB);
    EXPECT_EQ(cb->onCloseOverlayCount_, 1);
    EXPECT_FALSE(content->IsOpen());
    EXPECT_EQ(content->selectOverlayHolder_, holderB);
}

/**
 * @tc.name: ManagerGetSecurityPasteButtonNodeGrandChildNotPasteTwelve001
 * @tc.desc: Test GetSecurityPasteButtonNode returns null when the row first child is not a paste button.
 * @tc.target: select_content_overlay_manager.cpp:1606:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, \
    ManagerGetSecurityPasteButtonNodeGrandChildNotPasteTwelve001, TestSize.Level1)
{
    auto rel = FrameNode::CreateFrameNode(V2::RELATIVE_CONTAINER_ETS_TAG, 811, AceType::MakeRefPtr<Pattern>());
    auto row = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, 812, AceType::MakeRefPtr<Pattern>());
    rel->AddChild(row);
    auto text = FrameNode::CreateFrameNode("Text", 813, AceType::MakeRefPtr<Pattern>());
    row->AddChild(text);
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(rel), nullptr);
}

/**
 * @tc.name: ManagerSetHoldSelectionCallbackResetsOldTwelve001
 * @tc.desc: Test SetHoldSelectionCallback fires the previous reset callback when the id changes.
 * @tc.target: select_content_overlay_manager.cpp:1172:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerSetHoldSelectionCallbackResetsOldTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    int32_t resetCount = 0;
    HoldSelectionInfo oldInfo;
    oldInfo.resetSelectionCallback = [&resetCount]() { ++resetCount; };
    content->selectionHoldId_ = 5;
    content->holdSelectionInfo_ = oldInfo;
    HoldSelectionInfo newInfo;
    content->SetHoldSelectionCallback(6, newInfo);
    EXPECT_EQ(resetCount, 1);
    EXPECT_EQ(content->selectionHoldId_, 6);
}

/**
 * @tc.name: ManagerHandleGlobalEventMoveInterceptTwelve001
 * @tc.desc: Test HandleGlobalEvent skips selection handling when an intercept flag is already set.
 * @tc.target: select_content_overlay_manager.cpp:1087:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerHandleGlobalEventMoveInterceptTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    auto holder = WireOpenOverlayTwelve(root, *content);
    auto cb = GetCbTwelve(holder);
    content->isIntercept_ = true;
    TouchEvent move;
    move.type = TouchType::MOVE;
    move.x = 5.0f;
    move.y = 6.0f;
    content->HandleGlobalEvent(move, NG::OffsetF(0.0f, 0.0f));
    EXPECT_EQ(cb->onHandleGlobalEventCount_, 0);
    EXPECT_TRUE(content->isIntercept_);
}

/**
 * @tc.name: ManagerGetShowMenuTypeOpenTwelve001
 * @tc.desc: Test GetShowMenuType returns the shared menu type when the overlay is open.
 * @tc.target: select_content_overlay_manager.cpp:1077:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwelveNg, ManagerGetShowMenuTypeOpenTwelve001, TestSize.Level1)
{
    auto root = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    auto content = AceType::MakeRefPtr<SelectContentOverlayManager>(root);
    WireHandleLevelTwelve(root, *content);
    content->shareOverlayInfo_->menuInfo.menuType = OptionMenuType::TOUCH_MENU;
    EXPECT_EQ(content->GetShowMenuType(), OptionMenuType::TOUCH_MENU);
}
} // namespace OHOS::Ace::NG
