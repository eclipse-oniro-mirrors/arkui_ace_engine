/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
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

#include "gtest/gtest.h"

#include "test/mock/frameworks/base/subwindow/mock_subwindow.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/point_t.h"
#include "base/geometry/ng/rect_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "base/subwindow/subwindow.h"
#include "base/subwindow/subwindow_manager.h"
#include "core/common/ace_engine.h"
#include "core/common/container.h"
#include "core/common/container_scope.h"
#include "core/components/select/select_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components/theme/theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/select_content_overlay/select_content_overlay_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/event/touch_event.h"
#include "core/pipeline/container_window_manager.h"
#include "core/pipeline/pipeline_base.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("subWindowRoot");
const std::string WRAPPER_TAG("subWindowWrapper");
const std::string OWNER_TAG("subWindowOwner");
const std::string CHILD_TAG("subWindowChild");
constexpr int32_t TEST_ROOT_NODE_ID = 6301;
constexpr int32_t TEST_OWNER_NODE_ID = 6303;
constexpr int32_t TEST_MENU_NODE_ID = 6304;
constexpr int32_t TEST_MENU_ITEM_NODE_ID = 6305;
constexpr int32_t TEST_PASTE_BUTTON_NODE_ID = 6306;
constexpr int32_t TEST_RELATIVE_NODE_ID = 6307;
constexpr int32_t TEST_ROW_NODE_ID = 6308;
constexpr int32_t TEST_PLAIN_NODE_ID = 6309;
constexpr int32_t TEST_REQUEST_CODE = 0;
constexpr int32_t TEST_INSTANCE_ID = 0;
constexpr int32_t TEST_CONTAINER_ID_ZERO = 0;
constexpr int32_t TEST_INVALID_CONTAINER_ID = -1;
constexpr int32_t TEST_UNREGISTERED_INSTANCE_ID = 6310;
constexpr int32_t TEST_EXPECT_ONE_CALL = 1;
constexpr int32_t TEST_EXPECT_ZERO_CALL = 0;
constexpr float TEST_RECT_LEFT = 10.0f;
constexpr float TEST_RECT_TOP = 20.0f;
constexpr float TEST_RECT_WIDTH = 100.0f;
constexpr float TEST_RECT_HEIGHT = 30.0f;
constexpr float TEST_RIGHT_CLICK_X = 12.0f;
constexpr float TEST_RIGHT_CLICK_Y = 22.0f;
constexpr float TEST_OPTION_CONTENT_ALIGN = 1.0f;

// Keeps a strong reference to the node handed to the mocked sub-window show call, mirroring
// the real sub-window that parents the menu node into its own window tree.
RefPtr<FrameNode> g_subwindowMenuNode;

// Holder whose overlay info exposes the sub-window switches, and whose callback side
// records every notification needed by the assertions below.
class SubWindowRecordingHolder : public SelectOverlayHolder, public SelectOverlayCallback {
    DECLARE_ACE_TYPE(SubWindowRecordingHolder, SelectOverlayHolder, SelectOverlayCallback);

public:
    SubWindowRecordingHolder() = default;
    ~SubWindowRecordingHolder() override = default;

    void SetOwner(const RefPtr<FrameNode>& node)
    {
        owner_ = node;
    }

    RefPtr<FrameNode> GetOwner() override
    {
        return owner_;
    }

    RefPtr<SelectOverlayCallback> GetCallback() override
    {
        return Claim(this);
    }

    void OnUpdateMenuInfo(SelectMenuInfo& menuInfo, SelectOverlayDirtyFlag) override
    {
        menuInfo.menuIsShow = menuIsShow_;
        menuInfo.menuType = menuType_;
    }

    void OnUpdateSelectOverlayInfo(SelectOverlayInfo& overlayInfo, int32_t) override
    {
        overlayInfo.enableHandleLevel = enableHandleLevel_;
        overlayInfo.handleLevelMode = HandleLevelMode::OVERLAY;
        overlayInfo.menuInfo.menuIsShow = menuIsShow_;
        overlayInfo.menuInfo.menuType = menuType_;
        overlayInfo.isUsingMouse = isUsingMouse_;
        overlayInfo.isSingleHandle = isSingleHandle_;
        overlayInfo.recreateOverlay = recreateOverlay_;
        overlayInfo.enableSubWindowMenu = enableSubWindowMenu_;
        if (useMenuBuilder_) {
            overlayInfo.menuInfo.menuBuilder = []() {};
        }
    }

    void OnCloseOverlay(OptionMenuType menuType, CloseReason reason, RefPtr<OverlayInfo> info) override
    {
        closeOverlayCount_++;
    }

    void OnAfterSelectOverlayShow(bool isCreated) override
    {
        afterShowCount_++;
    }

    RectF GetSelectArea() override
    {
        return RectF(TEST_RECT_LEFT, TEST_RECT_TOP, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    }

    std::string GetSelectedText() override
    {
        return "selectedText";
    }

    bool CheckTouchInHostNode(const PointF& touchPoint) override
    {
        return false;
    }

    bool GetIsHostNodeEnableSubWindowMenu() const override
    {
        return hostNodeEnableSubWindowMenu_;
    }

    bool menuIsShow_ = true;
    bool isUsingMouse_ = false;
    bool isSingleHandle_ = false;
    bool recreateOverlay_ = false;
    bool useMenuBuilder_ = false;
    bool enableHandleLevel_ = true;
    bool enableSubWindowMenu_ = false;
    bool hostNodeEnableSubWindowMenu_ = true;
    OptionMenuType menuType_ = OptionMenuType::NO_MENU;
    int32_t closeOverlayCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t afterShowCount_ = TEST_EXPECT_ZERO_CALL;

private:
    RefPtr<FrameNode> owner_;
};
} // namespace

class SelectContentOverlayManagerSubWindowTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    void ArmSubWindowShowResult(bool success);
    void EnableSubWindowMenuPath();

    RefPtr<FrameNode> root_;
    RefPtr<FrameNode> ownerNode_;
    RefPtr<SubWindowRecordingHolder> holder_;
    RefPtr<SelectContentOverlayManager> manager_;

private:
    RefPtr<SelectOverlayManager> savedSelectOverlayManager_;
    RefPtr<WindowManager> savedWindowManager_;
    RefPtr<ThemeManager> savedThemeManager_;
    WindowModal savedWindowModal_ = WindowModal::NORMAL;
};

void SelectContentOverlayManagerSubWindowTest::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    // Register the mock container so Container::Current() resolves it and every posted
    // overlay task runs synchronously through MockTaskExecutor.
    AceEngine::Get().AddContainer(Container::CurrentId(), MockContainer::Current());
}

void SelectContentOverlayManagerSubWindowTest::TearDownTestSuite()
{
    auto subwindow = MockSubwindow::GetSubwindow();
    if (subwindow) {
        ON_CALL(*subwindow, ShowSelectOverlay(_)).WillByDefault(Return(false));
        subwindow->SetIsRosenWindowCreate(false);
    }
    SubwindowManager::GetInstance()->RemoveSubwindow(TEST_INSTANCE_ID, SubwindowType::TYPE_SELECT_MENU);
    AceEngine::Get().RemoveContainer(Container::CurrentId());
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SelectContentOverlayManagerSubWindowTest::SetUp()
{
    root_ = FrameNode::CreateFrameNode(ROOT_TAG, TEST_ROOT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    ownerNode_ = FrameNode::CreateFrameNode(OWNER_TAG, TEST_OWNER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(ownerNode_);
    holder_ = AceType::MakeRefPtr<SubWindowRecordingHolder>();
    holder_->SetOwner(ownerNode_);
    manager_ = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    manager_->SetHolder(holder_);

    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    savedSelectOverlayManager_ = pipeline->selectOverlayManager_;
    savedWindowManager_ = pipeline->windowManager_;
    savedWindowModal_ = pipeline->windowModal_;
    savedThemeManager_ = pipeline->GetThemeManager();
    // Each test starts from a synchronous task executor; deferred tests swap it locally.
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    g_subwindowMenuNode = nullptr;
}

void SelectContentOverlayManagerSubWindowTest::TearDown()
{
    auto pipeline = MockPipelineContext::GetCurrent();
    if (pipeline) {
        pipeline->selectOverlayManager_ = savedSelectOverlayManager_;
        pipeline->windowManager_ = savedWindowManager_;
        pipeline->windowModal_ = savedWindowModal_;
        pipeline->SetThemeManager(savedThemeManager_);
    }
    SubwindowManager::GetInstance()->RemoveSubwindow(TEST_INSTANCE_ID, SubwindowType::TYPE_SELECT_MENU);
    // A successful AddSubwindow also files the mock into instanceSubwindowMap_ under the
    // mocked child container id, and no public API clears it (OnDestroyContainer guards on
    // sub container ids). Drop the entry here, otherwise the manager singleton keeps the
    // mock alive past gmock's exit check and reports a leaked mock object.
    SubwindowManager::GetInstance()->instanceSubwindowMap_.erase(TEST_INSTANCE_ID);
    MockSubwindow::TearDown();
    root_ = nullptr;
    ownerNode_ = nullptr;
    holder_ = nullptr;
    manager_ = nullptr;
}

void SelectContentOverlayManagerSubWindowTest::ArmSubWindowShowResult(bool success)
{
    auto subwindow = Subwindow::CreateSubwindow(TEST_INSTANCE_ID);
    ASSERT_NE(subwindow, nullptr);
    subwindow->SetIsRosenWindowCreate(true);
    // A real sub-window parents the node into its own window tree, keeping it alive; retain
    // the delivered node the same way so it outlives the mount task that posts it.
    ON_CALL(*MockSubwindow::GetSubwindow(), ShowSelectOverlay(_))
        .WillByDefault(Invoke([success](const RefPtr<FrameNode>& overlayNode) {
            g_subwindowMenuNode = overlayNode;
            return success;
        }));
}

void SelectContentOverlayManagerSubWindowTest::EnableSubWindowMenuPath()
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->selectOverlayManager_ = AceType::MakeRefPtr<SelectOverlayManager>(root_);
    TextMenuOptions textMenuOptions;
    textMenuOptions.showMode = TextMenuShowMode::PREFER_WINDOW;
    pipeline->selectOverlayManager_->SetTextMenuOptions(textMenuOptions);
    ON_CALL(*MockContainer::Current(), IsMainWindow()).WillByDefault(Return(true));
    ArmSubWindowShowResult(true);
}

/**
 * @tc.name: SubWindowMenuMountedAndClosed
 * @tc.desc: Test SelectContentOverlayManager touch menu mounting through a live sub-window and closing it.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, SubWindowMenuMountedAndClosed, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Arm the prefer-window menu mode, host support and a successful mock sub-window.
     */
    EnableSubWindowMenuPath();
    holder_->enableSubWindowMenu_ = true;

    /**
     * @tc.steps: step2. Show the handle level overlay; the menu task posts synchronously.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    auto menuPattern = menuNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(menuPattern, nullptr);
    EXPECT_TRUE(menuPattern->GetIsMenuShowInSubWindow());
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);
    auto handleNode = manager_->handleNode_.Upgrade();
    ASSERT_NE(handleNode, nullptr);
    EXPECT_EQ(handleNode->GetParent()->GetId(), TEST_ROOT_NODE_ID);

    /**
     * @tc.steps: step3. Parent the menu node so the destroy path detaches it, then destroy and close.
     */
    menuNode->MountToParent(root_);
    manager_->DestroySelectOverlayNode(menuNode);
    EXPECT_EQ(menuNode->GetParent(), nullptr);
    manager_->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL);
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: SubWindowFallbackMountsToMainWindow
 * @tc.desc: Test SelectContentOverlayManager falls back to the main window when the sub-window rejects the menu.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, SubWindowFallbackMountsToMainWindow, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Enable the sub-window menu path but make the sub-window show call fail.
     */
    EnableSubWindowMenuPath();
    ArmSubWindowShowResult(false);
    holder_->enableSubWindowMenu_ = true;

    /**
     * @tc.steps: step2. Show the overlay; the failed sub-window show falls back to the main window root.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_EQ(manager_->containerId_, TEST_INVALID_CONTAINER_ID);
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    EXPECT_EQ(menuNode->GetParent()->GetId(), TEST_ROOT_NODE_ID);
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: RightClickMenuWrapperPropsInSubWindow
 * @tc.desc: Test SelectContentOverlayManager right click wrapper receives container id and wrapper flag.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, RightClickMenuWrapperPropsInSubWindow, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build a mouse-driven overlay info and a menu wrapper node with one child.
     */
    ArmSubWindowShowResult(true);
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    manager_->shareOverlayInfo_->isUsingMouse = true;
    auto wrapperPattern = AceType::MakeRefPtr<MenuWrapperPattern>(TEST_MENU_NODE_ID);
    auto menuWrapper = FrameNode::CreateFrameNode(WRAPPER_TAG, TEST_MENU_NODE_ID, wrapperPattern);
    auto menuChild = FrameNode::CreateFrameNode(CHILD_TAG, TEST_MENU_ITEM_NODE_ID, AceType::MakeRefPtr<Pattern>());
    menuWrapper->AddChild(menuChild);

    /**
     * @tc.steps: step2. Mount through the sub-window; the wrapper is flagged and its child marked dirty.
     */
    manager_->MountMenuNodeToSubWindow(menuWrapper, false, NodeType::RIGHT_CLICK_MENU);
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);
    EXPECT_TRUE(wrapperPattern->GetIsSelectOverlaySubWindowWrapper());
    EXPECT_EQ(wrapperPattern->GetContainerId(), TEST_CONTAINER_ID_ZERO);
}

/**
 * @tc.name: RightClickMenuPropsWithFloatingWindow
 * @tc.desc: Test SelectContentOverlayManager right click props skip the menu modifier in floating modal windows.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, RightClickMenuPropsWithFloatingWindow, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Configure a container-modal floating window so the modifier branch is skipped.
     */
    ArmSubWindowShowResult(true);
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->windowModal_ = WindowModal::CONTAINER_MODAL;
    auto windowManager = AceType::MakeRefPtr<WindowManager>();
    windowManager->windowGetModeCallback_ = []() { return WindowMode::WINDOW_MODE_FLOATING; };
    pipeline->windowManager_ = windowManager;
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    manager_->shareOverlayInfo_->isUsingMouse = true;
    manager_->shareOverlayInfo_->rightClickOffset = OffsetF(TEST_RIGHT_CLICK_X, TEST_RIGHT_CLICK_Y);
    auto wrapperPattern = AceType::MakeRefPtr<MenuWrapperPattern>(TEST_MENU_NODE_ID);
    auto menuWrapper = FrameNode::CreateFrameNode(WRAPPER_TAG, TEST_MENU_NODE_ID, wrapperPattern);
    auto menuChild = FrameNode::CreateFrameNode(CHILD_TAG, TEST_MENU_ITEM_NODE_ID, AceType::MakeRefPtr<Pattern>());
    menuWrapper->AddChild(menuChild);
    menuWrapper->AttachContext(AceType::RawPtr(pipeline));

    /**
     * @tc.steps: step2. Mount through the sub-window; props update runs to the dirty marking step.
     */
    EXPECT_NO_FATAL_FAILURE(
        manager_->MountMenuNodeToSubWindow(menuWrapper, false, NodeType::RIGHT_CLICK_MENU));
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);
    EXPECT_TRUE(wrapperPattern->GetIsSelectOverlaySubWindowWrapper());
}

/**
 * @tc.name: MountMenuNodeToSubWindowGuardArms
 * @tc.desc: Test SelectContentOverlayManager sub-window mount guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, MountMenuNodeToSubWindowGuardArms, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call without overlay info and with a null node; both guards return early.
     */
    auto plainNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->MountMenuNodeToSubWindow(plainNode, false, NodeType::TOUCH_MENU);
    EXPECT_EQ(manager_->containerId_, TEST_INVALID_CONTAINER_ID);
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    manager_->MountMenuNodeToSubWindow(nullptr, false, NodeType::TOUCH_MENU);
    EXPECT_EQ(manager_->containerId_, TEST_INVALID_CONTAINER_ID);

    /**
     * @tc.steps: step2. Arm a live sub-window; a plain node misses the overlay cast guard.
     */
    ArmSubWindowShowResult(true);
    manager_->MountMenuNodeToSubWindow(plainNode, false, NodeType::TOUCH_MENU);
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);

    /**
     * @tc.steps: step3. Swap to mouse with a menu builder; the overlay node misses the pattern guard.
     */
    manager_->shareOverlayInfo_->isUsingMouse = true;
    manager_->shareOverlayInfo_->menuInfo.menuBuilder = []() {};
    auto plainOverlayNode = AceType::MakeRefPtr<SelectOverlayNode>(AceType::MakeRefPtr<Pattern>());
    manager_->MountMenuNodeToSubWindow(plainOverlayNode, false, NodeType::TOUCH_MENU);
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);

    /**
     * @tc.steps: step4. Fail the sub-window show; the node falls back to the main window root.
     */
    ArmSubWindowShowResult(false);
    manager_->MountMenuNodeToSubWindow(plainNode, false, NodeType::TOUCH_MENU);
    EXPECT_EQ(manager_->containerId_, TEST_INVALID_CONTAINER_ID);
    ASSERT_NE(plainNode->GetParent(), nullptr);
    EXPECT_EQ(plainNode->GetParent()->GetId(), TEST_ROOT_NODE_ID);
}

/**
 * @tc.name: IsEnableSubWindowMenuDecisionArms
 * @tc.desc: Test SelectContentOverlayManager sub-window menu decision branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, IsEnableSubWindowMenuDecisionArms, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Walk the decision chain with info flag, manager, show mode and host toggles.
     */
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    EXPECT_FALSE(manager_->IsEnableSubWindowMenu());
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    manager_->shareOverlayInfo_->enableSubWindowMenu = true;
    EXPECT_FALSE(manager_->IsEnableSubWindowMenu());
    pipeline->selectOverlayManager_ = AceType::MakeRefPtr<SelectOverlayManager>(root_);
    EXPECT_FALSE(manager_->IsEnableSubWindowMenu());
    TextMenuOptions textMenuOptions;
    textMenuOptions.showMode = TextMenuShowMode::PREFER_WINDOW;
    pipeline->selectOverlayManager_->SetTextMenuOptions(textMenuOptions);
    holder_->hostNodeEnableSubWindowMenu_ = false;
    EXPECT_FALSE(manager_->IsEnableSubWindowMenu());

    /**
     * @tc.steps: step2. Enable the host and container flags; the missing caller arm still rejects.
     */
    holder_->hostNodeEnableSubWindowMenu_ = true;
    manager_->shareOverlayInfo_->callerFrameNode = nullptr;
    EXPECT_FALSE(manager_->IsEnableSubWindowMenu());
    manager_->shareOverlayInfo_->callerFrameNode = root_;
    ON_CALL(*MockContainer::Current(), IsMainWindow()).WillByDefault(Return(true));
    EXPECT_TRUE(manager_->IsEnableSubWindowMenu());
}

/**
 * @tc.name: SubWindowMenuQueryHelpers
 * @tc.desc: Test SelectContentOverlayManager sub-window menu query branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, SubWindowMenuQueryHelpers, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query without overlay info and with a mouse builder info.
     */
    EXPECT_FALSE(manager_->IsRightClickSubWindowMenu());
    EXPECT_FALSE(manager_->IsSelectOverlaySubWindowMenu());
    auto info = std::make_shared<SelectOverlayInfo>();
    manager_->shareOverlayInfo_ = info;
    info->isUsingMouse = true;
    info->menuInfo.menuBuilder = []() {};
    EXPECT_FALSE(manager_->IsRightClickSubWindowMenu());

    /**
     * @tc.steps: step2. Swap in a wrapper node and query both helpers again.
     */
    info->menuInfo.menuBuilder = nullptr;
    EXPECT_FALSE(manager_->IsRightClickSubWindowMenu());
    auto wrapperPattern = AceType::MakeRefPtr<MenuWrapperPattern>(TEST_MENU_NODE_ID);
    auto wrapperNode = FrameNode::CreateFrameNode(WRAPPER_TAG, TEST_MENU_NODE_ID, wrapperPattern);
    manager_->selectOverlayNode_ = wrapperNode;
    EXPECT_FALSE(manager_->IsRightClickSubWindowMenu());
    wrapperPattern->SetIsSelectOverlaySubWindowWrapper(true);
    EXPECT_TRUE(manager_->IsRightClickSubWindowMenu());
    EXPECT_FALSE(manager_->IsSelectOverlaySubWindowMenu());

    /**
     * @tc.steps: step3. Query the select overlay helper with a mounted menu pattern.
     */
    info->menuInfo.menuBuilder = []() {};
    EXPECT_FALSE(manager_->IsSelectOverlaySubWindowMenu());
    info->isUsingMouse = false;
    manager_->selectOverlayNode_ = nullptr;
    EXPECT_FALSE(manager_->IsSelectOverlaySubWindowMenu());
    auto overlayNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::MENU_ONLY);
    manager_->menuNode_ = overlayNode;
    auto overlayPattern = overlayNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(overlayPattern, nullptr);
    overlayPattern->SetIsMenuShowInSubWindow(true);
    EXPECT_TRUE(manager_->IsSelectOverlaySubWindowMenu());
}

/**
 * @tc.name: SecurityPasteButtonNodeLookup
 * @tc.desc: Test SelectContentOverlayManager security paste button lookup branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, SecurityPasteButtonNodeLookup, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query a null node and nodes with mismatching tag shapes.
     */
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(nullptr), nullptr);
    auto plainNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(plainNode), nullptr);
    auto relativeNode = FrameNode::CreateFrameNode(
        V2::RELATIVE_CONTAINER_ETS_TAG, TEST_RELATIVE_NODE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(relativeNode), nullptr);
    auto rowNode = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, TEST_ROW_NODE_ID, AceType::MakeRefPtr<Pattern>());
    relativeNode->AddChild(rowNode);
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(relativeNode), nullptr);

    /**
     * @tc.steps: step2. Put a paste button as the first row child and query it back.
     */
    auto pasteButton = FrameNode::CreateFrameNode(
        V2::PASTE_BUTTON_ETS_TAG, TEST_PASTE_BUTTON_NODE_ID, AceType::MakeRefPtr<Pattern>());
    rowNode->AddChild(pasteButton);
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(relativeNode), pasteButton);

    /**
     * @tc.steps: step3. Row first child not a paste button and relative last child not a row still miss.
     */
    auto emptyRow = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, TEST_ROW_NODE_ID, AceType::MakeRefPtr<Pattern>());
    emptyRow->AddChild(plainNode);
    auto otherRelative = FrameNode::CreateFrameNode(
        V2::RELATIVE_CONTAINER_ETS_TAG, TEST_RELATIVE_NODE_ID, AceType::MakeRefPtr<Pattern>());
    otherRelative->AddChild(emptyRow);
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(otherRelative), nullptr);
    relativeNode->AddChild(plainNode);
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(relativeNode), nullptr);
}

/**
 * @tc.name: DestroyNodeWithSubWindowMenuState
 * @tc.desc: Test SelectContentOverlayManager destroy branches for sub-window mounted menu nodes.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, DestroyNodeWithSubWindowMenuState, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register the mock sub-window, then destroy a node shown through it.
     */
    ArmSubWindowShowResult(true);
    SubwindowManager::GetInstance()->AddSelectOverlaySubwindow(
        TEST_INSTANCE_ID, MockSubwindow::GetSubwindow());
    auto info = std::make_shared<SelectOverlayInfo>();
    auto overlayNode = SelectOverlayNode::CreateSelectOverlayNode(info, SelectOverlayMode::MENU_ONLY);
    auto overlayPattern = overlayNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(overlayPattern, nullptr);
    overlayPattern->SetContainerId(TEST_CONTAINER_ID_ZERO);
    overlayPattern->SetIsMenuShowInSubWindow(true);
    overlayNode->MountToParent(root_);
    manager_->DestroySelectOverlayNode(overlayNode);
    EXPECT_EQ(overlayNode->GetParent(), nullptr);

    /**
     * @tc.steps: step2. Destroy a wrapper node flagged as a sub-window select overlay wrapper.
     */
    auto wrapperPattern = AceType::MakeRefPtr<MenuWrapperPattern>(TEST_MENU_NODE_ID);
    auto wrapperNode = FrameNode::CreateFrameNode(WRAPPER_TAG, TEST_MENU_NODE_ID, wrapperPattern);
    wrapperPattern->SetContainerId(TEST_CONTAINER_ID_ZERO);
    wrapperPattern->SetIsSelectOverlaySubWindowWrapper(true);
    wrapperNode->MountToParent(root_);
    manager_->DestroySelectOverlayNode(wrapperNode);
    EXPECT_EQ(wrapperNode->GetParent(), nullptr);

    /**
     * @tc.steps: step3. Destroy an unparented node; the guard returns without touching the sub-window.
     */
    auto orphanNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->DestroySelectOverlayNode(orphanNode);
    EXPECT_EQ(orphanNode->GetParent(), nullptr);
}

/**
 * @tc.name: MouseOverlayTaskMountsRightClickMenu
 * @tc.desc: Test SelectContentOverlayManager mouse overlay task mounts the right click menu in a sub-window.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, MouseOverlayTaskMountsRightClickMenu, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Arm the menu themes, the sub-window path and a mouse driven overlay info.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    pipeline->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_))
        .WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (type == TextOverlayTheme::TypeId()) {
                return AceType::MakeRefPtr<TextOverlayTheme>();
            }
            if (type == IconTheme::TypeId()) {
                return AceType::MakeRefPtr<IconTheme>();
            }
            if (type == SelectTheme::TypeId()) {
                auto selectTheme = AceType::MakeRefPtr<SelectTheme>();
                selectTheme->optionContentNormalAlign_ = TEST_OPTION_CONTENT_ALIGN;
                return selectTheme;
            }
            return AceType::MakeRefPtr<TextOverlayTheme>();
        });
    EnableSubWindowMenuPath();
    holder_->enableSubWindowMenu_ = true;
    holder_->isUsingMouse_ = true;

    /**
     * @tc.steps: step2. Show; the create task mounts the right click menu in the sub-window.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);
    auto overlayNode = manager_->selectOverlayNode_.Upgrade();
    ASSERT_NE(overlayNode, nullptr);
    ASSERT_NE(g_subwindowMenuNode, nullptr);
    EXPECT_EQ(g_subwindowMenuNode->GetId(), overlayNode->GetId());
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: RightClickMenuPropsWindowVariants
 * @tc.desc: Test SelectContentOverlayManager right click props resolve the floating window mode.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, RightClickMenuPropsWindowVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A container modal window without a window manager skips the floating check.
     */
    ArmSubWindowShowResult(true);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->windowModal_ = WindowModal::CONTAINER_MODAL;
    pipeline->windowManager_ = nullptr;
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    manager_->shareOverlayInfo_->isUsingMouse = true;
    auto wrapperPattern = AceType::MakeRefPtr<MenuWrapperPattern>(TEST_MENU_NODE_ID);
    auto menuWrapper = FrameNode::CreateFrameNode(WRAPPER_TAG, TEST_MENU_NODE_ID, wrapperPattern);
    menuWrapper->AddChild(
        FrameNode::CreateFrameNode(CHILD_TAG, TEST_MENU_ITEM_NODE_ID, AceType::MakeRefPtr<Pattern>()));
    EXPECT_NO_FATAL_FAILURE(manager_->MountMenuNodeToSubWindow(menuWrapper, false, NodeType::RIGHT_CLICK_MENU));
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);
    EXPECT_TRUE(wrapperPattern->GetIsSelectOverlaySubWindowWrapper());

    /**
     * @tc.steps: step2. A full screen window is not floating either, so props update off modal.
     */
    auto windowManager = AceType::MakeRefPtr<WindowManager>();
    windowManager->windowGetModeCallback_ = []() { return WindowMode::WINDOW_MODE_FULLSCREEN; };
    pipeline->windowManager_ = windowManager;
    wrapperPattern->SetIsSelectOverlaySubWindowWrapper(false);
    EXPECT_NO_FATAL_FAILURE(manager_->MountMenuNodeToSubWindow(menuWrapper, false, NodeType::RIGHT_CLICK_MENU));
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);
    EXPECT_TRUE(wrapperPattern->GetIsSelectOverlaySubWindowWrapper());
}

/**
 * @tc.name: SubWindowMenuMountGuardVariants
 * @tc.desc: Test SelectContentOverlayManager sub-window mount and right click prop guards.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, SubWindowMenuMountGuardVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. The right click props guard a missing info, node and pipeline in turn.
     */
    auto childWrapperPattern = AceType::MakeRefPtr<MenuWrapperPattern>(TEST_MENU_NODE_ID);
    auto childWrapper = FrameNode::CreateFrameNode(WRAPPER_TAG, TEST_MENU_NODE_ID, childWrapperPattern);
    childWrapper->AddChild(
        FrameNode::CreateFrameNode(CHILD_TAG, TEST_MENU_ITEM_NODE_ID, AceType::MakeRefPtr<Pattern>()));
    auto bareManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_NO_FATAL_FAILURE(bareManager->UpdateRightClickSubWindowMenuProps(childWrapper));
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    EXPECT_NO_FATAL_FAILURE(manager_->UpdateRightClickSubWindowMenuProps(nullptr));
    {
        ContainerScope scope(TEST_UNREGISTERED_INSTANCE_ID);
        EXPECT_NO_FATAL_FAILURE(manager_->UpdateRightClickSubWindowMenuProps(childWrapper));
    }

    /**
     * @tc.steps: step2. A plain node fails the menu wrapper pattern cast under the mouse flag.
     */
    ArmSubWindowShowResult(true);
    manager_->shareOverlayInfo_->isUsingMouse = true;
    auto plainNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->MountMenuNodeToSubWindow(plainNode, false, NodeType::RIGHT_CLICK_MENU);
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);

    /**
     * @tc.steps: step3. A plain node with a menu builder fails the select overlay cast.
     */
    manager_->shareOverlayInfo_->menuInfo.menuBuilder = []() {};
    manager_->MountMenuNodeToSubWindow(plainNode, false, NodeType::RIGHT_CLICK_MENU);
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);

    /**
     * @tc.steps: step4. A childless wrapper stops at the missing menu child.
     */
    manager_->shareOverlayInfo_->menuInfo.menuBuilder = nullptr;
    auto bareWrapperPattern = AceType::MakeRefPtr<MenuWrapperPattern>(TEST_MENU_NODE_ID);
    auto bareWrapper = FrameNode::CreateFrameNode(WRAPPER_TAG, TEST_MENU_NODE_ID, bareWrapperPattern);
    manager_->MountMenuNodeToSubWindow(bareWrapper, false, NodeType::RIGHT_CLICK_MENU);
    EXPECT_EQ(manager_->containerId_, TEST_CONTAINER_ID_ZERO);
    EXPECT_TRUE(bareWrapperPattern->GetIsSelectOverlaySubWindowWrapper());
}

/**
 * @tc.name: SubWindowDecisionAndQueryVariants
 * @tc.desc: Test SelectContentOverlayManager holder free sub-window decisions and right click queries.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerSubWindowTest, SubWindowDecisionAndQueryVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A fresh manager decides without the pipeline overlay manager.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->selectOverlayManager_ = nullptr;
    auto bareManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    bareManager->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    bareManager->shareOverlayInfo_->enableSubWindowMenu = true;
    bareManager->shareOverlayInfo_->callerFrameNode = root_;
    EXPECT_FALSE(bareManager->IsEnableSubWindowMenu());

    /**
     * @tc.steps: step2. An armed overlay manager decides for a holder free manager.
     */
    EnableSubWindowMenuPath();
    EXPECT_TRUE(bareManager->IsEnableSubWindowMenu());
    {
        ContainerScope scope(TEST_UNREGISTERED_INSTANCE_ID);
        EXPECT_FALSE(bareManager->IsEnableSubWindowMenu());
    }

    /**
     * @tc.steps: step3. The right click query walks the overlay node pattern chain.
     */
    bareManager->shareOverlayInfo_->isUsingMouse = true;
    EXPECT_FALSE(bareManager->IsRightClickSubWindowMenu());
    bareManager->selectOverlayNode_ = AceType::MakeRefPtr<SelectOverlayNode>(AceType::MakeRefPtr<Pattern>());
    EXPECT_FALSE(bareManager->IsRightClickSubWindowMenu());
    auto wrapperPattern = AceType::MakeRefPtr<MenuWrapperPattern>(TEST_MENU_NODE_ID);
    auto wrapperNode = FrameNode::CreateFrameNode(WRAPPER_TAG, TEST_MENU_NODE_ID, wrapperPattern);
    bareManager->selectOverlayNode_ = wrapperNode;
    EXPECT_FALSE(bareManager->IsRightClickSubWindowMenu());
    wrapperPattern->SetIsSelectOverlaySubWindowWrapper(true);
    EXPECT_TRUE(bareManager->IsRightClickSubWindowMenu());
}
} // namespace OHOS::Ace::NG
