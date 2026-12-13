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

#include <deque>
#include <functional>
#include <memory>
#include <optional>
#include <string>

#include "gtest/gtest.h"

#include "test/mock/frameworks/base/subwindow/mock_subwindow.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/point_t.h"
#include "base/geometry/ng/rect_t.h"
#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "base/subwindow/subwindow.h"
#include "base/subwindow/subwindow_manager.h"
#include "core/common/ace_application_info.h"
#include "core/common/ace_engine.h"
#include "core/common/container.h"
#include "core/common/container_scope.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/frame_node_adopted_compensation.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/manager/post_event/post_event_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_content_overlay_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/pattern/container_modal/container_modal_pattern.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"
#include "core/components_ng/pattern/overlay/overlay_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_content_overlay/select_content_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_ng/property/accessibility_property.h"
#include "core/components_ng/property/property.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/event/touch_event.h"
#include "core/gestures/gesture_event.h"
#include "core/pipeline/container_window_manager.h"
#include "core/pipeline/pipeline_base.h"
#include "core/pipeline_ng/ui_task_scheduler.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("lifecycleRoot");
const std::string OWNER_TAG("lifecycleOwner");
const std::string SECOND_OWNER_TAG("lifecycleSecondOwner");
const std::string THIRD_OWNER_TAG("lifecycleThirdOwner");
const std::string CHILD_TAG("lifecycleChild");
const std::string MID_TAG("lifecycleMidNode");
const std::string PHANTOM_TAG("lifecyclePhantomNode");
const std::string MODAL_NODE_TAG("lifecycleModalNode");
const std::string PLAIN_MENU_TAG("lifecyclePlainMenu");
constexpr int32_t TEST_ROOT_NODE_ID = 6401;
constexpr int32_t TEST_OWNER_NODE_ID = 6402;
constexpr int32_t TEST_SECOND_OWNER_NODE_ID = 6403;
constexpr int32_t TEST_THIRD_OWNER_NODE_ID = 6404;
constexpr int32_t TEST_SCENE_NODE_ID = 6405;
constexpr int32_t TEST_CONTAINER_MODAL_NODE_ID = 6407;
constexpr int32_t TEST_TOOLBAR_ITEM_NODE_ID = 6408;
constexpr int32_t TEST_MID_NODE_ID = 6409;
constexpr int32_t TEST_PHANTOM_NODE_ID = 6410;
constexpr int32_t TEST_PLAIN_MENU_NODE_ID = 6412;
constexpr int32_t TEST_PLAIN_CHILD_NODE_ID = 6413;
constexpr int32_t TEST_BUTTON_MENU_NODE_ID = 6414;
constexpr int32_t TEST_RELATIVE_CHILD_NODE_ID = 6417;
constexpr int32_t TEST_ROW_CHILD_NODE_ID = 6418;
constexpr int32_t TEST_PASTE_BUTTON_CHILD_NODE_ID = 6419;
constexpr int32_t TEST_PLAIN_UINODE_ID = 6421;
constexpr int32_t TEST_RICH_OWNER_NODE_ID = 6422;
constexpr int32_t TEST_SIZED_CHILD_NODE_ID = 6426;
constexpr int32_t TEST_MENU_CHILD_NODE_ID = 6427;
constexpr int32_t TEST_PLAIN_NODE_ID = 6429;
constexpr int32_t TEST_REQUEST_CODE = 0;
constexpr int32_t TEST_HOLD_SELECTION_ID = 5;
constexpr int32_t TEST_EXPECT_ONE_CALL = 1;
constexpr int32_t TEST_EXPECT_ZERO_CALL = 0;
constexpr float TEST_POINT_X = 30.0f;
constexpr float TEST_POINT_Y = 20.0f;
constexpr float TEST_POINT_OUTSIDE_X = 90.0f;
constexpr float TEST_POINT_OUTSIDE_Y = 90.0f;
constexpr float TEST_FRAME_WIDTH = 60.0f;
constexpr float TEST_FRAME_HEIGHT = 40.0f;
constexpr float TEST_VIEWPORT_LEFT = 5.0f;
constexpr float TEST_VIEWPORT_TOP = 6.0f;
constexpr float TEST_VIEWPORT_WIDTH = 100.0f;
constexpr float TEST_VIEWPORT_HEIGHT = 50.0f;
constexpr float TEST_MIN_HANDLE_DIAMETER = 0.0f;
constexpr float TEST_ZERO_OFFSET = 0.0f;
constexpr int32_t TEST_SPECIAL_CHILD_NODE_ID = 6431;
constexpr int32_t TEST_SPECIAL_SECOND_CHILD_NODE_ID = 6432;
constexpr int32_t TEST_MENU_ITEM_FOCUS_NODE_ID = 6433;
constexpr int32_t TEST_OPTION_FOCUS_NODE_ID = 6434;
constexpr int32_t TEST_SELECT_MENU_BUTTON_NODE_ID = 6435;
constexpr int32_t TEST_REPLACED_OVERLAY_NODE_ID = 6436;
constexpr int32_t TEST_OTHER_HOLD_SELECTION_ID = 6;
constexpr int32_t TEST_TEXT_SELECTION_HOLDER_ID = 7;
constexpr int32_t TEST_REMOVED_HOLDER_ID = -1;
constexpr int32_t TEST_HANDLE_SLOT_INDEX = 1;
constexpr int32_t TEST_MENU_SLOT_INDEX = 2;
constexpr int32_t TEST_EXPECT_TWO_CALLS = 2;
constexpr int32_t TEST_EXPECT_THREE_CALLS = 3;
constexpr int32_t TEST_EXPECT_FOUR_CALLS = 4;
constexpr int32_t TEST_EXPECT_FIVE_CALLS = 5;
constexpr int32_t TEST_EXPECT_SEVEN_CALLS = 7;
const std::string MENU_BUTTON_TAG("SelectMenuButton");
const std::string WRAPPER_TAG("lifecycleMenuWrapper");
constexpr int32_t TEST_PASTE_FOCUS_NODE_ID = 6437;
constexpr int32_t TEST_FOCUS_PLAIN_PARENT_NODE_ID = 6438;
constexpr int32_t TEST_MARKED_CHILD_NODE_ID = 6439;
constexpr int32_t TEST_FOCUSED_CHILD_NODE_ID = 6440;
constexpr int32_t TEST_SCOPED_ROOT_NODE_ID = 6441;
constexpr int32_t TEST_UNREGISTERED_INSTANCE_ID = 6442;
constexpr int32_t TEST_PLAIN_PARENT_NODE_ID = 6443;
constexpr int32_t TEST_FRAME_CHILD_NODE_ID = 6444;
constexpr int32_t TEST_WRAPPER_NODE_ID = 6445;
constexpr int32_t TEST_MENU_WRAPPER_TARGET_ID = 6446;
constexpr int32_t TEST_STRIPPED_NODE_ID = 6448;
constexpr int32_t TEST_SECOND_MOUNT_NODE_ID = 6449;
constexpr int32_t TEST_UNATTACHED_ROOT_NODE_ID = 6450;
constexpr int32_t TEST_DEAD_OVERLAY_ROOT_NODE_ID = 6452;
constexpr int32_t TEST_SECOND_FOCUSED_CHILD_NODE_ID = 6453;
constexpr int32_t TEST_PLAIN_HANDLE_NODE_ID = 6454;
constexpr int32_t TEST_PLAIN_OVERLAY_NODE_ID = 6455;
constexpr int32_t TEST_TEMP_OVERLAY_NODE_ID = 6456;
const std::string PLAIN_HANDLE_TAG("lifecyclePlainHandle");
const std::string PLAIN_OVERLAY_TAG("lifecyclePlainOverlay");

// Minimal concrete UINode used to walk the non frame child branches.
class PlainUINode : public UINode {
public:
    PlainUINode(const std::string& tag, int32_t nodeId) : UINode(tag, nodeId) {}

    ~PlainUINode() override = default;

    bool IsAtomicNode() const override
    {
        return false;
    }
};

// Task executor that queues posted overlay tasks so a test can change manager state
// between the post and the run.
class QueuedTaskExecutor : public MockTaskExecutor {
public:
    QueuedTaskExecutor() = default;
    ~QueuedTaskExecutor() override = default;

    bool OnPostTask(Task&& task, TaskType type, uint32_t delayTime, const std::string& name,
        PriorityType priorityType = PriorityType::LOW,
        VsyncBarrierOption barrierOption = VsyncBarrierOption::NO_BARRIER) const override
    {
        if (!task) {
            return false;
        }
        tasks_.emplace_back(std::move(task));
        return true;
    }

    bool OnPostTaskWithoutTraceId(Task&& task, TaskType type, uint32_t delayTime, const std::string& name,
        PriorityType priorityType = PriorityType::LOW) const override
    {
        if (!task) {
            return false;
        }
        tasks_.emplace_back(std::move(task));
        return true;
    }

    void FlushAll()
    {
        while (!tasks_.empty()) {
            auto task = std::move(tasks_.front());
            tasks_.pop_front();
            if (task) {
                task();
            }
        }
    }

private:
    mutable std::deque<Task> tasks_;
};

// Holder whose overlay info exposes the lifecycle switches, and whose callback side
// records every notification needed by the assertions below.
class LifecycleRecordingHolder : public SelectOverlayHolder, public SelectOverlayCallback {
    DECLARE_ACE_TYPE(LifecycleRecordingHolder, SelectOverlayHolder, SelectOverlayCallback);

public:
    LifecycleRecordingHolder() = default;
    ~LifecycleRecordingHolder() override = default;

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
        if (nullCallback_) {
            return RefPtr<SelectOverlayCallback>();
        }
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
        overlayInfo.handleLevelMode = handleLevelMode_;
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

    void OnHandleMarkInfoChange(std::shared_ptr<SelectOverlayInfo> info, SelectOverlayDirtyFlag flag) override
    {
        markInfoChangeCount_++;
    }

    std::string GetSelectedText() override
    {
        return "lifecycleSelectedText";
    }

    bool CheckTouchInHostNode(const PointF& touchPoint) override
    {
        return false;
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

    void OnMenuItemAction(OptionMenuActionId id, OptionMenuType type) override
    {
        menuItemActionCount_++;
    }

    void OnMenuItemAction(OptionMenuActionId id, OptionMenuType type, const std::string& labelInfo) override
    {
        menuItemActionCount_++;
    }

    void OnHandleMoveStart(const GestureEvent& event, bool isFirst) override
    {
        handleMoveStartCount_++;
    }

    void OnHandleMove(const RectF& rect, bool isFirst) override
    {
        handleMoveCount_++;
    }

    void OnHandleMoveDone(const RectF& rect, bool isFirst) override
    {
        handleMoveDoneCount_++;
    }

    void OnHandleReverse(bool isReverse) override
    {
        handleReverseCount_++;
    }

    void OnHandleIsHidden() override
    {
        handleHiddenCount_++;
    }

    void OnOverlayClick(const GestureEvent& event, bool isClickCaret) override
    {
        overlayClickCount_++;
    }

    void OnHandleGlobalEvent(const PointF& touchPoint, const PointF& localPoint, const TouchEvent& event) override
    {
        globalEventCount_++;
    }

    void OnHandleLevelModeChanged(HandleLevelMode mode) override
    {
        handleModeChangedCount_++;
    }

    bool CheckSwitchToMode(HandleLevelMode mode) override
    {
        return checkSwitchToMode_;
    }

    bool IsRegisterTouchCallback() override
    {
        return registerTouchCallback_;
    }

    bool CheckRestartHiddenHandleTask(int32_t requestCode) override
    {
        return restartHiddenHandleTask_;
    }

    std::optional<SelectHandleInfo> GetFirstHandleInfo() override
    {
        return firstHandleInfo_;
    }

    std::optional<SelectHandleInfo> GetSecondHandleInfo() override
    {
        return secondHandleInfo_;
    }

    bool menuIsShow_ = true;
    bool isUsingMouse_ = false;
    bool isSingleHandle_ = false;
    bool recreateOverlay_ = false;
    bool useMenuBuilder_ = false;
    bool enableHandleLevel_ = true;
    bool enableSubWindowMenu_ = false;
    bool enableContainerModal_ = false;
    bool stopBackPress_ = false;
    bool checkSwitchToMode_ = true;
    bool registerTouchCallback_ = false;
    bool restartHiddenHandleTask_ = true;
    bool nullCallback_ = false;
    HandleLevelMode handleLevelMode_ = HandleLevelMode::OVERLAY;
    OptionMenuType menuType_ = OptionMenuType::NO_MENU;
    std::optional<RectF> ancestorViewPort_;
    std::optional<SelectHandleInfo> firstHandleInfo_;
    std::optional<SelectHandleInfo> secondHandleInfo_;
    int32_t closeOverlayCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t afterShowCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t markInfoChangeCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t menuItemActionCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleMoveStartCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleMoveCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleMoveDoneCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleReverseCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleHiddenCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t overlayClickCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t globalEventCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleModeChangedCount_ = TEST_EXPECT_ZERO_CALL;

private:
    RefPtr<FrameNode> owner_;
};
} // namespace

// Counters shared with hold-selection and legacy-bridge lambdas; reset by the fixture before each case.
int32_t g_holdResetCount = TEST_EXPECT_ZERO_CALL;
int32_t g_legacyResetCount = TEST_EXPECT_ZERO_CALL;
int32_t g_legacyCloseCount = TEST_EXPECT_ZERO_CALL;

class SelectContentOverlayManagerLifecycleTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    void ShowOverlayAndFlush();

    RefPtr<FrameNode> root_;
    RefPtr<FrameNode> ownerNode_;
    RefPtr<LifecycleRecordingHolder> holder_;
    RefPtr<SelectContentOverlayManager> manager_;
    RefPtr<QueuedTaskExecutor> queuedExecutor_;

private:
    RefPtr<SelectOverlayManager> savedSelectOverlayManager_;
    RefPtr<WindowManager> savedWindowManager_;
    RefPtr<FrameNode> savedPipelineRootNode_;
    WindowModal savedWindowModal_ = WindowModal::NORMAL;
};

void SelectContentOverlayManagerLifecycleTest::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    // Register the mock container so Container::Current() resolves it and every posted
    // overlay task flows through the queueing executor installed per test below.
    AceEngine::Get().AddContainer(Container::CurrentId(), MockContainer::Current());
}

void SelectContentOverlayManagerLifecycleTest::TearDownTestSuite()
{
    AceEngine::Get().RemoveContainer(Container::CurrentId());
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SelectContentOverlayManagerLifecycleTest::SetUp()
{
    g_holdResetCount = TEST_EXPECT_ZERO_CALL;
    g_legacyResetCount = TEST_EXPECT_ZERO_CALL;
    g_legacyCloseCount = TEST_EXPECT_ZERO_CALL;
    root_ = FrameNode::CreateFrameNode(ROOT_TAG, TEST_ROOT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    ownerNode_ = FrameNode::CreateFrameNode(OWNER_TAG, TEST_OWNER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(ownerNode_);
    holder_ = AceType::MakeRefPtr<LifecycleRecordingHolder>();
    holder_->SetOwner(ownerNode_);
    manager_ = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    manager_->SetHolder(holder_);

    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    savedSelectOverlayManager_ = pipeline->selectOverlayManager_;
    savedWindowManager_ = pipeline->windowManager_;
    savedWindowModal_ = pipeline->windowModal_;
    savedPipelineRootNode_ = pipeline->rootNode_;
    // Posted overlay tasks queue up instead of running inline, so a test can mutate
    // manager state between the post and the run; eager tests flush explicitly.
    queuedExecutor_ = AceType::MakeRefPtr<QueuedTaskExecutor>();
    MockContainer::Current()->taskExecutor_ = queuedExecutor_;
    // The mock pipeline runs after-layout tasks inline by default; queue them instead so the
    // focus and accessibility paths can be drained and asserted explicitly.
    pipeline->taskScheduler_->afterLayoutTasks_.clear();
    MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
}

void SelectContentOverlayManagerLifecycleTest::TearDown()
{
    auto pipeline = MockPipelineContext::GetCurrent();
    if (pipeline) {
        pipeline->taskScheduler_->afterLayoutTasks_.clear();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(false);
        pipeline->selectOverlayManager_ = savedSelectOverlayManager_;
        pipeline->windowManager_ = savedWindowManager_;
        pipeline->windowModal_ = savedWindowModal_;
        pipeline->rootNode_ = savedPipelineRootNode_;
    }
    MockContainer::Current()->SetIsSceneBoardWindow(false);
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    root_ = nullptr;
    ownerNode_ = nullptr;
    holder_ = nullptr;
    manager_ = nullptr;
}

void SelectContentOverlayManagerLifecycleTest::ShowOverlayAndFlush()
{
    manager_->Show(false, TEST_REQUEST_CODE);
    queuedExecutor_->FlushAll();
    // Show always registers a menu focus task; drain it so later assertions only observe
    // the tasks their own steps register.
    auto pipeline = MockPipelineContext::GetCurrent();
    if (pipeline) {
        pipeline->taskScheduler_->FlushAfterLayoutTask();
    }
}

/**
 * @tc.name: PostTaskSkipsExpiredManager
 * @tc.desc: Test SelectContentOverlayManager queued mount task exits when its manager expired.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, PostTaskSkipsExpiredManager, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Let a scoped manager show the overlay so its mount task is queued.
     */
    {
        auto scopedHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
        scopedHolder->SetOwner(ownerNode_);
        auto scopedManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
        scopedManager->SetHolder(scopedHolder);
        scopedManager->Show(false, TEST_REQUEST_CODE);
        scopedManager.Reset();
    }

    /**
     * @tc.steps: step2. Flush the queued task; the expired manager guard exits before mounting.
     */
    EXPECT_NO_FATAL_FAILURE(queuedExecutor_->FlushAll());
    EXPECT_EQ(static_cast<int32_t>(root_->GetChildren().size()), TEST_EXPECT_ONE_CALL);
    EXPECT_FALSE(manager_->IsOpen());
}

/**
 * @tc.name: PostTaskSkipsReplacedOverlayNodes
 * @tc.desc: Test SelectContentOverlayManager queued mount task exits when its nodes were replaced.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, PostTaskSkipsReplacedOverlayNodes, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show twice before flushing so the second run replaces both nodes.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    manager_->Show(false, TEST_REQUEST_CODE);
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);

    /**
     * @tc.steps: step2. Flush both queued tasks; the stale task exits at the node guard.
     */
    EXPECT_NO_FATAL_FAILURE(queuedExecutor_->FlushAll());
    EXPECT_EQ(menuNode->GetParent()->GetId(), TEST_ROOT_NODE_ID);
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: SwitchToEmbedModeRemountsHandleToCaller
 * @tc.desc: Test SelectContentOverlayManager embed switch remounts the live handle on the caller.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SwitchToEmbedModeRemountsHandleToCaller, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show in overlay mode; the handle node lands on the main window root.
     */
    ShowOverlayAndFlush();
    auto handleNode = manager_->handleNode_.Upgrade();
    ASSERT_NE(handleNode, nullptr);
    EXPECT_EQ(handleNode->GetParent()->GetId(), TEST_ROOT_NODE_ID);

    /**
     * @tc.steps: step2. Switch to embed mode; the queued task remounts the handle on the caller.
     */
    manager_->SwitchToHandleMode(HandleLevelMode::EMBED, true);
    queuedExecutor_->FlushAll();
    EXPECT_EQ(handleNode->GetParent()->GetId(), TEST_OWNER_NODE_ID);
    EXPECT_EQ(ownerNode_->GetOverlayNode(), handleNode);
}

/**
 * @tc.name: SwitchToOverlayModeTaskSkipsClosedOverlay
 * @tc.desc: Test SelectContentOverlayManager overlay switch task exits when the overlay closed.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SwitchToOverlayModeTaskSkipsClosedOverlay, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show in embed mode, then post the overlay switch task.
     */
    ShowOverlayAndFlush();
    manager_->SwitchToHandleMode(HandleLevelMode::EMBED, true);
    queuedExecutor_->FlushAll();
    auto handleNode = manager_->handleNode_.Upgrade();
    ASSERT_NE(handleNode, nullptr);
    manager_->SwitchToHandleMode(HandleLevelMode::OVERLAY, true);

    /**
     * @tc.steps: step2. Close the overlay, then flush; the closed guard exits before remount.
     */
    manager_->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL);
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_NO_FATAL_FAILURE(queuedExecutor_->FlushAll());
    // The guard skips the remount, so the handle stays where the embed switch left it
    // instead of being reparented onto the main window root.
    auto parentAfterFlush = handleNode->GetParent();
    ASSERT_NE(parentAfterFlush, nullptr);
    EXPECT_EQ(parentAfterFlush->GetId(), TEST_OWNER_NODE_ID);
}

/**
 * @tc.name: SwitchToEmbedModeTaskSkipsClosedOverlay
 * @tc.desc: Test SelectContentOverlayManager embed switch task exits when the overlay closed.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SwitchToEmbedModeTaskSkipsClosedOverlay, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show in overlay mode, then post the embed switch task.
     */
    ShowOverlayAndFlush();
    auto handleNode = manager_->handleNode_.Upgrade();
    ASSERT_NE(handleNode, nullptr);
    manager_->SwitchToHandleMode(HandleLevelMode::EMBED, true);

    /**
     * @tc.steps: step2. Close the overlay, then flush; the closed guard exits before remount.
     */
    manager_->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL);
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_NO_FATAL_FAILURE(queuedExecutor_->FlushAll());
    EXPECT_EQ(handleNode->GetParent(), nullptr);
}

/**
 * @tc.name: HandleLevelEmbedShowMountsHandleToCaller
 * @tc.desc: Test SelectContentOverlayManager embed show mounts the handle on the caller node.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, HandleLevelEmbedShowMountsHandleToCaller, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with the holder configured for embed handle level mode.
     */
    holder_->handleLevelMode_ = HandleLevelMode::EMBED;
    ShowOverlayAndFlush();

    /**
     * @tc.steps: step2. The handle is mounted on the caller while the menu stays on the root.
     */
    auto handleNode = manager_->handleNode_.Upgrade();
    ASSERT_NE(handleNode, nullptr);
    EXPECT_EQ(handleNode->GetParent()->GetId(), TEST_OWNER_NODE_ID);
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    EXPECT_EQ(menuNode->GetParent()->GetId(), TEST_ROOT_NODE_ID);
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: FocusMenuTaskSkipsWithoutMenuNode
 * @tc.desc: Test SelectContentOverlayManager focus request registers nothing without a menu node.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, FocusMenuTaskSkipsWithoutMenuNode, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Ask for a focus task before any menu node exists.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->taskScheduler_->FlushAfterLayoutTask();
    manager_->FocusFirstFocusableChildInMenu();
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
}

/**
 * @tc.name: FocusMenuTaskEarlyReturnVariants
 * @tc.desc: Test SelectContentOverlayManager focus task exits on hidden menus and plain children.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, FocusMenuTaskEarlyReturnVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and attach a context; a plain child keeps the focus lookup null.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    menuNode->AttachContext(AceType::RawPtr(pipeline));
    auto plainChild =
        FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    menuNode->AddChild(plainChild);
    manager_->FocusFirstFocusableChildInMenu();
    EXPECT_FALSE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    pipeline->taskScheduler_->FlushAfterLayoutTask();
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());

    /**
     * @tc.steps: step2. Hide the menu info and register again; the task exits at the show guard.
     */
    manager_->shareOverlayInfo_->menuInfo.menuIsShow = false;
    manager_->FocusFirstFocusableChildInMenu();
    EXPECT_FALSE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    pipeline->taskScheduler_->FlushAfterLayoutTask();
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
}

/**
 * @tc.name: FocusMenuChildTaggedNodes
 * @tc.desc: Test SelectContentOverlayManager focus task resolves paste button and button children.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, FocusMenuChildTaggedNodes, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build a paste button subtree as the first menu child and flush the task.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    menuNode->AttachContext(AceType::RawPtr(pipeline));
    auto relativeNode = FrameNode::CreateFrameNode(
        V2::RELATIVE_CONTAINER_ETS_TAG, TEST_RELATIVE_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto rowNode = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, TEST_ROW_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto pasteNode = FrameNode::CreateFrameNode(
        V2::PASTE_BUTTON_ETS_TAG, TEST_PASTE_BUTTON_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    rowNode->AddChild(pasteNode);
    relativeNode->AddChild(rowNode);
    menuNode->AddChild(relativeNode);
    manager_->FocusFirstFocusableChildInMenu();
    pipeline->taskScheduler_->FlushAfterLayoutTask();
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());

    /**
     * @tc.steps: step2. Swap in a button child; the tag lookup returns the node itself.
     */
    menuNode->RemoveChild(relativeNode);
    auto buttonNode =
        FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, TEST_BUTTON_MENU_NODE_ID, AceType::MakeRefPtr<Pattern>());
    menuNode->AddChild(buttonNode);
    manager_->FocusFirstFocusableChildInMenu();
    pipeline->taskScheduler_->FlushAfterLayoutTask();
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: CloseNotifiesOwnerWhenMenuSelfFocused
 * @tc.desc: Test SelectContentOverlayManager close notifies the owner when the menu is focused.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CloseNotifiesOwnerWhenMenuSelfFocused, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and flag the menu node itself as accessibility focused.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    menuNode->AttachContext(AceType::RawPtr(pipeline));
    menuNode->GetOrCreateAccessibilityProperty()->SetAccessibilityFocusState(true);

    /**
     * @tc.steps: step2. Close the overlay; the focused menu schedules an owner focus task.
     */
    manager_->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL);
    EXPECT_FALSE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_NO_FATAL_FAILURE(pipeline->taskScheduler_->FlushAfterLayoutTask());
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: CloseNotifiesOwnerThroughFocusedChild
 * @tc.desc: Test SelectContentOverlayManager close finds menu focus through a focused child.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CloseNotifiesOwnerThroughFocusedChild, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and flag a menu child node as accessibility focused.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    menuNode->AttachContext(AceType::RawPtr(pipeline));
    auto menuChild = FrameNode::CreateFrameNode(CHILD_TAG, TEST_MENU_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    menuChild->GetOrCreateAccessibilityProperty()->SetAccessibilityFocusState(true);
    menuNode->AddChild(menuChild);

    /**
     * @tc.steps: step2. Close the overlay; the recursion schedules an owner focus task.
     */
    manager_->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL);
    EXPECT_FALSE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_NO_FATAL_FAILURE(pipeline->taskScheduler_->FlushAfterLayoutTask());
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: CloseSkipsOwnerNotifyForRichEditorSelectAll
 * @tc.desc: Test SelectContentOverlayManager close skips the owner notify on rich editor select all.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CloseSkipsOwnerNotifyForRichEditorSelectAll, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show, focus the menu, and swap the holder owner to a rich editor node.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    menuNode->AttachContext(AceType::RawPtr(pipeline));
    menuNode->GetOrCreateAccessibilityProperty()->SetAccessibilityFocusState(true);
    auto richOwner =
        FrameNode::CreateFrameNode(V2::RICH_EDITOR_ETS_TAG, TEST_RICH_OWNER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    holder_->SetOwner(richOwner);

    /**
     * @tc.steps: step2. Close with the select all reason; no owner focus task is scheduled.
     */
    manager_->Close(richOwner->GetId(), false, CloseReason::CLOSE_REASON_SELECT_ALL);
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: NotifyAccessibilityOwnerTaskSkipsExpiredOwner
 * @tc.desc: Test SelectContentOverlayManager owner focus task exits when the owner expired.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, NotifyAccessibilityOwnerTaskSkipsExpiredOwner, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Share the mounted menu node with a manager bound to a scoped owner.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    menuNode->AttachContext(AceType::RawPtr(pipeline));
    WeakPtr<FrameNode> ownerWeak;
    {
        auto scopedOwner =
            FrameNode::CreateFrameNode(SECOND_OWNER_TAG, TEST_SECOND_OWNER_NODE_ID, AceType::MakeRefPtr<Pattern>());
        ownerWeak = AceType::WeakClaim(AceType::RawPtr(scopedOwner));
        auto scopedHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
        scopedHolder->SetOwner(scopedOwner);
        auto scopedManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
        scopedManager->SetHolder(scopedHolder);
        scopedManager->menuNode_ = menuNode;
        scopedManager->NotifyAccessibilityOwner();
        scopedHolder->SetOwner(nullptr);
    }
    EXPECT_EQ(ownerWeak.Upgrade(), nullptr);

    /**
     * @tc.steps: step2. Flush the queued task; the expired owner guard exits before focusing.
     */
    EXPECT_FALSE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_NO_FATAL_FAILURE(pipeline->taskScheduler_->FlushAfterLayoutTask());
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
}

/**
 * @tc.name: TextMenuCallbackUpdatesLiveMenu
 * @tc.desc: Test SelectContentOverlayManager text menu callback reports a live menu update.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, TextMenuCallbackUpdatesLiveMenu, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show without a menu builder so the text menu callback is registered.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    auto plainMenu =
        FrameNode::CreateFrameNode(PLAIN_MENU_TAG, TEST_PLAIN_MENU_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->menuNode_ = plainMenu;
    auto menuCallback = AceApplicationInfo::GetInstance().GetTextMenuInfo().menuOnChangeCallback;
    ASSERT_TRUE(menuCallback);

    /**
     * @tc.steps: step2. Invoke the callback; the live manager reports a successful update.
     */
    EXPECT_TRUE(menuCallback());
}

/**
 * @tc.name: TextMenuCallbackRejectsMissingManagerOrMenu
 * @tc.desc: Test SelectContentOverlayManager text menu callback rejects a missing menu or manager.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, TextMenuCallbackRejectsMissingManagerOrMenu, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show, then drop the menu node; the callback reports a stale menu.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    auto nullMenuCallback = AceApplicationInfo::GetInstance().GetTextMenuInfo().menuOnChangeCallback;
    ASSERT_TRUE(nullMenuCallback);
    manager_->menuNode_.Reset();
    EXPECT_FALSE(nullMenuCallback());

    /**
     * @tc.steps: step2. Drop the manager; the callback reports the expired manager.
     */
    auto deadManagerCallback = AceApplicationInfo::GetInstance().GetTextMenuInfo().menuOnChangeCallback;
    manager_ = nullptr;
    EXPECT_FALSE(deadManagerCallback());
}

/**
 * @tc.name: SetHolderTransfersBetweenOwners
 * @tc.desc: Test SelectContentOverlayManager holder transfer resets selection and rebinds holders.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SetHolderTransfersBetweenOwners, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Arm the legacy bridge and a hold selection callback, then build the next holder.
     */
    LegacyManagerCallbacks legacyCallbacks;
    legacyCallbacks.selectionResetCallback = []() { g_legacyResetCount++; };
    legacyCallbacks.closeCallback = [](bool animation, bool closeByHold) { g_legacyCloseCount++; };
    manager_->SetLegacyManagerBridge(legacyCallbacks);
    HoldSelectionInfo holdInfo;
    holdInfo.resetSelectionCallback = []() { g_holdResetCount++; };
    manager_->SetHoldSelectionCallback(TEST_HOLD_SELECTION_ID, holdInfo);
    auto secondOwner =
        FrameNode::CreateFrameNode(SECOND_OWNER_TAG, TEST_SECOND_OWNER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto secondHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
    secondHolder->SetOwner(secondOwner);

    /**
     * @tc.steps: step2. Transfer to the new holder; selection reset, legacy reset and rebind all fire.
     */
    manager_->SetHolder(secondHolder);
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(g_legacyResetCount, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(g_legacyCloseCount, TEST_EXPECT_ZERO_CALL);
    EXPECT_FALSE(secondHolder->bindManager_.Invalid());
    EXPECT_TRUE(manager_->HasHolder(secondOwner->GetId()));
}

/**
 * @tc.name: SetHolderSameOwnerKeepsCurrentBinding
 * @tc.desc: Test SelectContentOverlayManager keeps the current binding for a same owner holder.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SetHolderSameOwnerKeepsCurrentBinding, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build a second holder bound to the very same owner node.
     */
    auto sameOwnerHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
    sameOwnerHolder->SetOwner(ownerNode_);

    /**
     * @tc.steps: step2. Set the holder; the equal owner id keeps the current binding untouched.
     */
    manager_->SetHolder(sameOwnerHolder);
    EXPECT_TRUE(sameOwnerHolder->bindManager_.Invalid());
    EXPECT_FALSE(holder_->bindManager_.Invalid());
    EXPECT_TRUE(manager_->HasHolder(TEST_OWNER_NODE_ID));
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_ZERO_CALL);
    EXPECT_EQ(g_legacyResetCount, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: IsStopBackPressFollowsHolderLifecycle
 * @tc.desc: Test SelectContentOverlayManager back press decision follows the holder lifecycle.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, IsStopBackPressFollowsHolderLifecycle, TestSize.Level1)
{
    /**
     * @tc.steps: step1. With a holder that allows back press the manager forwards the decision.
     */
    holder_->stopBackPress_ = false;
    EXPECT_FALSE(manager_->IsStopBackPress());

    /**
     * @tc.steps: step2. After the status is cleared the guard returns the safe default.
     */
    manager_->ClearAllStatus();
    EXPECT_TRUE(manager_->IsStopBackPress());
}

/**
 * @tc.name: SceneBoardWindowRootResolution
 * @tc.desc: Test SelectContentOverlayManager window scene root resolution for scene board windows.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SceneBoardWindowRootResolution, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Resolve the scene while scene board is off; the manager root is returned.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    EXPECT_EQ(manager_->FindWindowScene(ownerNode_)->GetId(), TEST_ROOT_NODE_ID);

    /**
     * @tc.steps: step2. With scene board on and no scene tagged ancestor the scene lookup fails.
     */
    MockContainer::Current()->SetIsSceneBoardWindow(true);
    manager_->shareOverlayInfo_->callerFrameNode = ownerNode_;
    EXPECT_EQ(manager_->GetSelectOverlayRoot(), nullptr);

    /**
     * @tc.steps: step3. A null caller fails too, while a scene tagged ancestor resolves.
     */
    manager_->shareOverlayInfo_->callerFrameNode = nullptr;
    EXPECT_EQ(manager_->GetSelectOverlayRoot(), nullptr);
    auto sceneNode = FrameNode::CreateFrameNode(
        std::string(V2::WINDOW_SCENE_ETS_TAG), TEST_SCENE_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(sceneNode);
    auto sceneChild = FrameNode::CreateFrameNode(CHILD_TAG, TEST_MID_NODE_ID, AceType::MakeRefPtr<Pattern>());
    sceneNode->AddChild(sceneChild);
    manager_->shareOverlayInfo_->callerFrameNode = sceneChild;
    auto sceneRoot = manager_->GetSelectOverlayRoot();
    ASSERT_NE(sceneRoot, nullptr);
    EXPECT_EQ(sceneRoot->GetId(), TEST_SCENE_NODE_ID);
}

/**
 * @tc.name: ContainerModalTitleRootPreferred
 * @tc.desc: Test SelectContentOverlayManager prefers the container modal node for title bar owners.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, ContainerModalTitleRootPreferred, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Arrange a container modal node as the first child of the pipeline root.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->windowModal_ = WindowModal::CONTAINER_MODAL;
    pipeline->rootNode_ = root_;
    root_->AttachContext(AceType::RawPtr(pipeline));
    holder_->enableContainerModal_ = true;
    root_->RemoveChild(ownerNode_);
    auto modalNode = FrameNode::CreateFrameNode(
        MODAL_NODE_TAG, TEST_CONTAINER_MODAL_NODE_ID, AceType::MakeRefPtr<ContainerModalPattern>());
    root_->AddChild(modalNode);
    auto toolbarNode = FrameNode::CreateFrameNode(
        V2::TOOLBARITEM_ETS_TAG, TEST_TOOLBAR_ITEM_NODE_ID, AceType::MakeRefPtr<Pattern>());
    modalNode->AddChild(toolbarNode);
    toolbarNode->AddChild(ownerNode_);
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();

    /**
     * @tc.steps: step2. The owner sits on the title bar; the modal node replaces the overlay root.
     */
    auto modalRoot = manager_->GetSelectOverlayRoot();
    ASSERT_NE(modalRoot, nullptr);
    EXPECT_EQ(modalRoot->GetId(), TEST_CONTAINER_MODAL_NODE_ID);
    EXPECT_EQ(manager_->GetContainerModalOffset().GetX(), TEST_ZERO_OFFSET);
    EXPECT_EQ(manager_->GetContainerModalOffset().GetY(), TEST_ZERO_OFFSET);
}

/**
 * @tc.name: ContainerModalOverlayRootFallback
 * @tc.desc: Test SelectContentOverlayManager falls back to the overlay manager root off the title bar.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, ContainerModalOverlayRootFallback, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Arrange a container modal node first child but keep the owner off the title.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->windowModal_ = WindowModal::CONTAINER_MODAL;
    pipeline->rootNode_ = root_;
    root_->AttachContext(AceType::RawPtr(pipeline));
    holder_->enableContainerModal_ = true;
    pipeline->overlayManager_ = AceType::MakeRefPtr<OverlayManager>(root_);
    root_->RemoveChild(ownerNode_);
    auto modalNode = FrameNode::CreateFrameNode(
        MODAL_NODE_TAG, TEST_CONTAINER_MODAL_NODE_ID, AceType::MakeRefPtr<ContainerModalPattern>());
    root_->AddChild(modalNode);
    root_->AddChild(ownerNode_);
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();

    /**
     * @tc.steps: step2. The owner is off the title bar; the overlay root stays the fallback root.
     */
    auto overlayRoot = manager_->GetSelectOverlayRoot();
    ASSERT_NE(overlayRoot, nullptr);
    EXPECT_EQ(overlayRoot->GetId(), TEST_ROOT_NODE_ID);
}

/**
 * @tc.name: AdoptedPointCompensationRevertsConvert
 * @tc.desc: Test SelectContentOverlayManager point conversion reverts adopted child compensation.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, AdoptedPointCompensationRevertsConvert, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Place the owner two levels below the root and mark it adopted.
     */
    auto midNode = FrameNode::CreateFrameNode(MID_TAG, TEST_MID_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(midNode);
    root_->RemoveChild(ownerNode_);
    midNode->AddChild(ownerNode_);
    ownerNode_->SetIsAdopted(true);
    FrameNodeAdoptedCompensation::SetUseAdoptedCompensation(ownerNode_.GetRawPtr(), true);
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    PointF point(TEST_POINT_X, TEST_POINT_Y);

    /**
     * @tc.steps: step2. Convert the point; the compensation reverts without any transform.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(ownerNode_, point, false));
    EXPECT_EQ(point.GetX(), TEST_POINT_X);
    EXPECT_EQ(point.GetY(), TEST_POINT_Y);
}

/**
 * @tc.name: IsTouchAtHandleDecisionArms
 * @tc.desc: Test SelectContentOverlayManager handle touch checks node, pattern and hidden guards.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, IsTouchAtHandleDecisionArms, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Guards for a missing node, a plain node and a pattern-less node.
     */
    auto localPoint = PointF(TEST_POINT_X, TEST_POINT_Y);
    auto globalPoint = PointF(TEST_POINT_X, TEST_POINT_Y);
    EXPECT_FALSE(manager_->IsTouchAtHandle(localPoint, globalPoint));
    auto plainNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->handleNode_ = plainNode;
    EXPECT_FALSE(manager_->IsTouchAtHandle(localPoint, globalPoint));
    auto plainOverlayNode = AceType::MakeRefPtr<SelectOverlayNode>(AceType::MakeRefPtr<Pattern>());
    manager_->handleNode_ = plainOverlayNode;
    EXPECT_FALSE(manager_->IsTouchAtHandle(localPoint, globalPoint));

    /**
     * @tc.steps: step2. A root mounted handle checks the global point region.
     */
    ShowOverlayAndFlush();
    auto handleNode = manager_->handleNode_.Upgrade();
    ASSERT_NE(handleNode, nullptr);
    auto handlePattern = handleNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(handlePattern, nullptr);
    EXPECT_FALSE(manager_->IsTouchAtHandle(localPoint, PointF(TEST_POINT_OUTSIDE_X, TEST_POINT_OUTSIDE_Y)));
    handlePattern->isHiddenHandle_ = true;
    EXPECT_FALSE(manager_->IsTouchAtHandle(localPoint, globalPoint));
    handlePattern->isHiddenHandle_ = false;
    handlePattern->firstHandleRegion_ = RectF(TEST_POINT_X, TEST_POINT_Y, TEST_FRAME_WIDTH, TEST_FRAME_HEIGHT);
    EXPECT_TRUE(manager_->IsTouchAtHandle(localPoint, globalPoint));
}

/**
 * @tc.name: IsTouchAtHandleEmbeddedMatchesLocalRegion
 * @tc.desc: Test SelectContentOverlayManager embedded handle touch checks the local region.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, IsTouchAtHandleEmbeddedMatchesLocalRegion, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show in embed mode so the handle is mounted on the caller node.
     */
    holder_->handleLevelMode_ = HandleLevelMode::EMBED;
    ShowOverlayAndFlush();
    auto handleNode = manager_->handleNode_.Upgrade();
    ASSERT_NE(handleNode, nullptr);
    auto handlePattern = handleNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(handlePattern, nullptr);
    handlePattern->firstHandleRegion_ = RectF(TEST_POINT_X, TEST_POINT_Y, TEST_FRAME_WIDTH, TEST_FRAME_HEIGHT);

    /**
     * @tc.steps: step2. The caller mounted handle matches the local point, not the global one.
     */
    auto localPoint = PointF(TEST_POINT_X, TEST_POINT_Y);
    auto outsideGlobalPoint = PointF(TEST_POINT_OUTSIDE_X, TEST_POINT_OUTSIDE_Y);
    EXPECT_TRUE(manager_->IsTouchAtHandle(localPoint, outsideGlobalPoint));
}

/**
 * @tc.name: TouchAreaNormalOverlayChildren
 * @tc.desc: Test SelectContentOverlayManager normal overlay touch area walks child frames.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, TouchAreaNormalOverlayChildren, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build a plain overlay node with a sized frame child and a non frame child.
     */
    auto plainOverlay = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto sizedChild = FrameNode::CreateFrameNode(CHILD_TAG, TEST_SIZED_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    sizedChild->GetGeometryNode()->SetFrameSize(SizeF(TEST_FRAME_WIDTH, TEST_FRAME_HEIGHT));
    plainOverlay->AddChild(sizedChild);
    plainOverlay->AddChild(AceType::MakeRefPtr<PlainUINode>(CHILD_TAG, TEST_PLAIN_UINODE_ID));
    manager_->selectOverlayNode_ = plainOverlay;
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();

    /**
     * @tc.steps: step2. The sized child covers the inner point while outer points report false.
     */
    EXPECT_TRUE(manager_->IsTouchInNormalSelectOverlayArea(PointF(TEST_POINT_X, TEST_POINT_Y)));
    EXPECT_FALSE(manager_->IsTouchInNormalSelectOverlayArea(PointF(TEST_POINT_OUTSIDE_X, TEST_POINT_OUTSIDE_Y)));
    manager_->selectOverlayNode_.Reset();
    EXPECT_FALSE(manager_->IsTouchInNormalSelectOverlayArea(PointF(TEST_POINT_X, TEST_POINT_Y)));
}

/**
 * @tc.name: HandleLevelTouchAreaMenuRegion
 * @tc.desc: Test SelectContentOverlayManager handle level touch area matches the menu region.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, HandleLevelTouchAreaMenuRegion, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show the handle level overlay and arm the menu node handle region.
     */
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    auto menuPattern = menuNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->firstHandleRegion_ = RectF(TEST_POINT_X, TEST_POINT_Y, TEST_FRAME_WIDTH, TEST_FRAME_HEIGHT);

    /**
     * @tc.steps: step2. The menu region wins over the handle fallback for inner points.
     */
    EXPECT_TRUE(manager_->IsTouchInSelectOverlayArea(PointF(TEST_POINT_X, TEST_POINT_Y)));
    EXPECT_FALSE(manager_->IsTouchInSelectOverlayArea(PointF(TEST_POINT_OUTSIDE_X, TEST_POINT_OUTSIDE_Y)));
}

/**
 * @tc.name: HandleDiameterWithoutTheme
 * @tc.desc: Test SelectContentOverlayManager handle diameter falls back without a theme.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, HandleDiameterWithoutTheme, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query the handle diameter with no text overlay theme installed.
     */
    EXPECT_EQ(manager_->GetHandleDiameter(), TEST_MIN_HANDLE_DIAMETER);
}

/**
 * @tc.name: UpdateViewPortStoresAncestorViewport
 * @tc.desc: Test SelectContentOverlayManager view port update stores the ancestor rect.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, UpdateViewPortStoresAncestorViewport, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show the overlay and arm an ancestor view port on the holder.
     */
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    holder_->ancestorViewPort_ =
        RectF(TEST_VIEWPORT_LEFT, TEST_VIEWPORT_TOP, TEST_VIEWPORT_WIDTH, TEST_VIEWPORT_HEIGHT);

    /**
     * @tc.steps: step2. Update the view port; the shared info stores the ancestor rect.
     */
    manager_->UpdateViewPort();
    ASSERT_TRUE(manager_->shareOverlayInfo_->ancestorViewPort.has_value());
    EXPECT_EQ(manager_->shareOverlayInfo_->ancestorViewPort->GetOffset().GetX(), TEST_VIEWPORT_LEFT);
    EXPECT_EQ(manager_->shareOverlayInfo_->ancestorViewPort->GetOffset().GetY(), TEST_VIEWPORT_TOP);
}

/**
 * @tc.name: HiddenHandleQueryFollowsPattern
 * @tc.desc: Test SelectContentOverlayManager hidden handle query forwards the pattern state.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, HiddenHandleQueryFollowsPattern, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show the overlay and reach the handle pattern through the manager.
     */
    ShowOverlayAndFlush();
    auto handleNode = manager_->handleNode_.Upgrade();
    ASSERT_NE(handleNode, nullptr);
    auto handlePattern = handleNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(handlePattern, nullptr);

    /**
     * @tc.steps: step2. The manager query mirrors the pattern hidden state.
     */
    EXPECT_FALSE(manager_->IsHiddenHandle());
    handlePattern->isHiddenHandle_ = true;
    EXPECT_TRUE(manager_->IsHiddenHandle());
}

/**
 * @tc.name: MarkInfoChangeAndOverlayDirty
 * @tc.desc: Test SelectContentOverlayManager text mark updates the menu and flags the node dirty.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, MarkInfoChangeAndOverlayDirty, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show a normal overlay so the shared node carries the content pattern.
     */
    holder_->enableHandleLevel_ = false;
    ShowOverlayAndFlush();
    EXPECT_TRUE(manager_->IsOpen());
    auto overlayNode = manager_->selectOverlayNode_.Upgrade();
    ASSERT_NE(overlayNode, nullptr);

    /**
     * @tc.steps: step2. Mark the select text; the menu pattern stores it and the holder is notified.
     */
    manager_->MarkInfoChange(DIRTY_SELECT_TEXT);
    auto menuPattern = AceType::DynamicCast<SelectContentOverlayPattern>(overlayNode->GetPattern<Pattern>());
    ASSERT_NE(menuPattern, nullptr);
    EXPECT_EQ(menuPattern->GetSelectInfo(), "lifecycleSelectedText");
    EXPECT_EQ(holder_->markInfoChangeCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step3. Mark the overlay dirty; the shared node is flagged without failure.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->MarkSelectOverlayDirty(PROPERTY_UPDATE_MEASURE_SELF));
}

/**
 * @tc.name: FindSelectOverlaySlotSiblingOrdering
 * @tc.desc: Test SelectContentOverlayManager slot lookup orders siblings and phantom parents.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, FindSelectOverlaySlotSiblingOrdering, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Move the owner under a mid node so the walk finds a real sibling.
     */
    auto midNode = FrameNode::CreateFrameNode(MID_TAG, TEST_MID_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(midNode);
    root_->RemoveChild(ownerNode_);
    midNode->AddChild(ownerNode_);
    const auto& rootChildren = root_->GetChildren();
    auto foundIt = manager_->FindSelectOverlaySlot(root_, rootChildren);
    EXPECT_EQ(foundIt, rootChildren.end());

    /**
     * @tc.steps: step2. A phantom parent that is not a child keeps the slot at the list begin.
     */
    auto phantomNode = FrameNode::CreateFrameNode(PHANTOM_TAG, TEST_PHANTOM_NODE_ID, AceType::MakeRefPtr<Pattern>());
    phantomNode->SetParent(AceType::WeakClaim(AceType::RawPtr(root_)));
    auto thirdOwner =
        FrameNode::CreateFrameNode(THIRD_OWNER_TAG, TEST_THIRD_OWNER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    phantomNode->AddChild(thirdOwner);
    auto phantomHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
    phantomHolder->SetOwner(thirdOwner);
    auto phantomManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    phantomManager->SetHolder(phantomHolder);
    EXPECT_EQ(phantomManager->FindSelectOverlaySlot(root_, rootChildren), rootChildren.begin());
}

/**
 * @tc.name: ShowGuardArmsAndLegacyCloseBridge
 * @tc.desc: Test SelectContentOverlayManager show guards and the legacy close bridge.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, ShowGuardArmsAndLegacyCloseBridge, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with a hidden mouse menu; the early return keeps nodes empty.
     */
    holder_->menuIsShow_ = false;
    holder_->isUsingMouse_ = true;
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_EQ(manager_->selectOverlayNode_.Upgrade(), nullptr);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step2. Arm the legacy close bridge; the next show reports through it.
     */
    holder_->menuIsShow_ = true;
    LegacyManagerCallbacks legacyCallbacks;
    legacyCallbacks.closeCallback = [](bool animation, bool closeByHold) { g_legacyCloseCount++; };
    manager_->SetLegacyManagerBridge(legacyCallbacks);
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_EQ(g_legacyCloseCount, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step3. Without a holder the show guard exits at once.
     */
    manager_->ClearAllStatus();
    EXPECT_NO_FATAL_FAILURE(manager_->Show(false, TEST_REQUEST_CODE));
}

/**
 * @tc.name: OverlayCallbackLambdasDispatchAndExpire
 * @tc.desc: Test SelectContentOverlayManager shared callbacks dispatch while the holder is alive.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, OverlayCallbackLambdasDispatchAndExpire, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show a handle level overlay so the shared info keeps every callback.
     */
    holder_->registerTouchCallback_ = true;
    manager_->Show(false, TEST_REQUEST_CODE);
    auto sharedInfo = manager_->shareOverlayInfo_;
    ASSERT_NE(sharedInfo, nullptr);
    GestureEvent gestureEvent;
    RectF handleRect(TEST_POINT_X, TEST_POINT_Y, TEST_FRAME_WIDTH, TEST_FRAME_HEIGHT);

    /**
     * @tc.steps: step2. Invoke every registered callback while the holder is alive.
     */
    sharedInfo->onHandleMoveStart(gestureEvent, true);
    sharedInfo->onHandleMove(handleRect, true);
    sharedInfo->onHandleMoveDone(handleRect, false);
    sharedInfo->onHandleReverse(true);
    sharedInfo->onHandleIsHidden();
    sharedInfo->onClick(gestureEvent, false);
    sharedInfo->menuCallback.onCopy();
    sharedInfo->menuCallback.onSelectAll();
    sharedInfo->menuCallback.onAIMenuOption("lifecycleLabel");
    EXPECT_EQ(holder_->handleMoveStartCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleMoveCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleMoveDoneCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleReverseCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleHiddenCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->overlayClickCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->menuItemActionCount_, TEST_EXPECT_THREE_CALLS);

    /**
     * @tc.steps: step3. Release the holder; the weak upgrades inside the callbacks miss.
     */
    manager_->ClearAllStatus();
    holder_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(sharedInfo->onHandleMoveStart(gestureEvent, true));
    EXPECT_NO_FATAL_FAILURE(sharedInfo->onHandleMove(handleRect, true));
    EXPECT_NO_FATAL_FAILURE(sharedInfo->onHandleMoveDone(handleRect, false));
    EXPECT_NO_FATAL_FAILURE(sharedInfo->onHandleReverse(true));
    EXPECT_NO_FATAL_FAILURE(sharedInfo->onHandleIsHidden());
    EXPECT_NO_FATAL_FAILURE(sharedInfo->onClick(gestureEvent, false));
    EXPECT_NO_FATAL_FAILURE(sharedInfo->menuCallback.onCopy());
    EXPECT_NO_FATAL_FAILURE(sharedInfo->menuCallback.onAIMenuOption("lifecycleLabel"));
}

/**
 * @tc.name: UpdateExistingOverlayOnSecondShow
 * @tc.desc: Test SelectContentOverlayManager second show updates and recreates the overlay.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, UpdateExistingOverlayOnSecondShow, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show the handle level overlay and flush the mount task.
     */
    ShowOverlayAndFlush();
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step2. Show again as a single handle; the existing overlay updates in place.
     */
    holder_->isSingleHandle_ = true;
    holder_->restartHiddenHandleTask_ = true;
    manager_->Show(false, TEST_REQUEST_CODE);
    queuedExecutor_->FlushAll();
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_TWO_CALLS);

    /**
     * @tc.steps: step3. Show with the recreate flag; the overlay closes and rebuilds.
     */
    holder_->recreateOverlay_ = true;
    manager_->Show(false, TEST_REQUEST_CODE);
    queuedExecutor_->FlushAll();
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_THREE_CALLS);
}

/**
 * @tc.name: SwitchToHandleModeGuardArms
 * @tc.desc: Test SelectContentOverlayManager handle mode switch guards and notify paths.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SwitchToHandleModeGuardArms, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show in overlay mode; a same mode switch returns at the guard.
     */
    ShowOverlayAndFlush();
    manager_->SwitchToHandleMode(HandleLevelMode::OVERLAY, true);
    EXPECT_EQ(holder_->handleModeChangedCount_, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step2. Without force a refused switch keeps the overlay mode.
     */
    holder_->checkSwitchToMode_ = false;
    manager_->SwitchToHandleMode(HandleLevelMode::EMBED, false);
    EXPECT_EQ(holder_->handleModeChangedCount_, TEST_EXPECT_ZERO_CALL);
    EXPECT_EQ(manager_->shareOverlayInfo_->handleLevelMode, HandleLevelMode::OVERLAY);

    /**
     * @tc.steps: step3. Forcing the switch notifies the callback and remounts the handle.
     */
    manager_->SwitchToHandleMode(HandleLevelMode::EMBED, true);
    EXPECT_EQ(holder_->handleModeChangedCount_, TEST_EXPECT_ONE_CALL);
    queuedExecutor_->FlushAll();
    auto handleNode = manager_->handleNode_.Upgrade();
    ASSERT_NE(handleNode, nullptr);
    EXPECT_EQ(handleNode->GetParent()->GetId(), TEST_OWNER_NODE_ID);

    /**
     * @tc.steps: step4. A holder without a callback skips the notify but still switches.
     */
    holder_->nullCallback_ = true;
    manager_->SwitchToHandleMode(HandleLevelMode::OVERLAY, true);
    EXPECT_EQ(holder_->handleModeChangedCount_, TEST_EXPECT_ONE_CALL);
    queuedExecutor_->FlushAll();
    EXPECT_EQ(handleNode->GetParent()->GetId(), TEST_ROOT_NODE_ID);

    /**
     * @tc.steps: step5. A manager without handle nodes stops before the task posts.
     */
    auto scopedHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
    scopedHolder->SetOwner(ownerNode_);
    auto scopedManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    scopedManager->SetHolder(scopedHolder);
    scopedManager->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    scopedManager->shareOverlayInfo_->handleLevelMode = HandleLevelMode::EMBED;
    scopedManager->SwitchToHandleMode(HandleLevelMode::OVERLAY, true);
    EXPECT_EQ(scopedHolder->handleModeChangedCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: OverlayOpenAndCreatingStates
 * @tc.desc: Test SelectContentOverlayManager open and creating states across node combos.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, OverlayOpenAndCreatingStates, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Drive the handle level states with crafted menu and handle nodes.
     */
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    manager_->shareOverlayInfo_->enableHandleLevel = true;
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_FALSE(manager_->IsCreating());
    auto menuNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_SIZED_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto handleNode = FrameNode::CreateFrameNode(MID_TAG, TEST_MID_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->menuNode_ = menuNode;
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_TRUE(manager_->IsCreating());
    manager_->menuNode_.Reset();
    manager_->handleNode_ = handleNode;
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_TRUE(manager_->IsCreating());

    /**
     * @tc.steps: step2. Mounting both nodes opens the overlay and ends the creating state.
     */
    root_->AddChild(menuNode);
    root_->AddChild(handleNode);
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_FALSE(manager_->IsCreating());
    root_->RemoveChild(menuNode);
    root_->RemoveChild(handleNode);
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_TRUE(manager_->IsCreating());

    /**
     * @tc.steps: step3. The normal level states follow the overlay node parent.
     */
    auto plainManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_FALSE(plainManager->IsCreating());
    EXPECT_FALSE(plainManager->IsOpen());
    plainManager->selectOverlayNode_ = handleNode;
    EXPECT_TRUE(plainManager->IsCreating());
    EXPECT_FALSE(plainManager->IsOpen());
    root_->AddChild(handleNode);
    EXPECT_FALSE(plainManager->IsCreating());
    EXPECT_TRUE(plainManager->IsOpen());
    root_->RemoveChild(handleNode);
}

/**
 * @tc.name: CloseEntryGuardsAndOverlayIdMatch
 * @tc.desc: Test SelectContentOverlayManager close entry guards and overlay id matching.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CloseEntryGuardsAndOverlayIdMatch, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Closing without nodes or a holder fails the entry guards.
     */
    EXPECT_FALSE(manager_->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));
    manager_->ClearAllStatus();
    EXPECT_FALSE(manager_->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));

    /**
     * @tc.steps: step2. Rebind and show; closing by the menu identity closes the overlay.
     */
    manager_->SetHolder(holder_);
    ShowOverlayAndFlush();
    auto menuNodeId = manager_->menuNode_.Upgrade()->GetId();
    EXPECT_TRUE(manager_->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_FALSE(manager_->IsOpen());
    manager_->SetHolder(holder_);
    ShowOverlayAndFlush();
    manager_->CloseWithOverlayId(menuNodeId, CloseReason::CLOSE_REASON_NORMAL, false);
    EXPECT_FALSE(manager_->IsOpen());

    /**
     * @tc.steps: step3. A matching plain overlay id closes while a mismatch keeps it open.
     */
    manager_->SetHolder(holder_);
    ShowOverlayAndFlush();
    auto plainNode =
        FrameNode::CreateFrameNode(PLAIN_MENU_TAG, TEST_PLAIN_MENU_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->menuNode_.Reset();
    manager_->selectOverlayNode_ = plainNode;
    manager_->CloseWithOverlayId(TEST_PLAIN_MENU_NODE_ID, CloseReason::CLOSE_REASON_NORMAL, false);
    EXPECT_FALSE(manager_->IsOpen());
    manager_->SetHolder(holder_);
    ShowOverlayAndFlush();
    manager_->menuNode_.Reset();
    manager_->selectOverlayNode_ = plainNode;
    manager_->CloseWithOverlayId(TEST_OWNER_NODE_ID, CloseReason::CLOSE_REASON_NORMAL, false);
    EXPECT_TRUE(manager_->IsOpen());
}

/**
 * @tc.name: GlobalEventInterceptAndOwnerDispatch
 * @tc.desc: Test SelectContentOverlayManager global event intercept and owner dispatch.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, GlobalEventInterceptAndOwnerDispatch, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and arm the menu region around the touch point.
     */
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    auto menuPattern = menuNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(menuPattern, nullptr);
    menuPattern->firstHandleRegion_ = RectF(TEST_POINT_X, TEST_POINT_Y, TEST_FRAME_WIDTH, TEST_FRAME_HEIGHT);
    TouchEvent touchEvent;
    touchEvent.x = TEST_POINT_X;
    touchEvent.y = TEST_POINT_Y;
    OffsetF rootOffset;

    /**
     * @tc.steps: step2. A down inside the region intercepts the following move.
     */
    touchEvent.type = TouchType::DOWN;
    manager_->HandleGlobalEvent(touchEvent, rootOffset);
    touchEvent.type = TouchType::MOVE;
    manager_->HandleGlobalEvent(touchEvent, rootOffset);
    EXPECT_EQ(holder_->globalEventCount_, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step3. The up event releases the intercept and dispatches the move.
     */
    touchEvent.type = TouchType::UP;
    manager_->HandleGlobalEvent(touchEvent, rootOffset);
    touchEvent.type = TouchType::MOVE;
    manager_->HandleGlobalEvent(touchEvent, rootOffset);
    EXPECT_EQ(holder_->globalEventCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step4. Without an owner the dispatch guard skips the callback.
     */
    holder_->SetOwner(nullptr);
    manager_->HandleGlobalEvent(touchEvent, rootOffset);
    EXPECT_EQ(holder_->globalEventCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: HoldSelectionEventResetArms
 * @tc.desc: Test SelectContentOverlayManager hold selection reset follows the open state.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, HoldSelectionEventResetArms, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register a hold callback that rejects every touch area.
     */
    HoldSelectionInfo holdInfo;
    holdInfo.checkTouchInArea = [](const PointF&, bool) { return false; };
    holdInfo.resetSelectionCallback = []() { g_holdResetCount++; };
    manager_->SetHoldSelectionCallback(TEST_HOLD_SELECTION_ID, holdInfo);
    TouchEvent mouseDown;
    mouseDown.type = TouchType::DOWN;
    mouseDown.sourceType = SourceType::MOUSE;
    OffsetF rootOffset;

    /**
     * @tc.steps: step2. While the overlay is open the reset stays suppressed.
     */
    ShowOverlayAndFlush();
    manager_->HandleGlobalEvent(mouseDown, rootOffset);
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step3. Close the overlay; the next accepted event resets the selection.
     */
    manager_->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL);
    manager_->HandleGlobalEvent(mouseDown, rootOffset);
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step4. Without hold info the selection guard exits at once.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->HandleGlobalEvent(mouseDown, rootOffset));
}

/**
 * @tc.name: HoldSelectionCallbackArms
 * @tc.desc: Test SelectContentOverlayManager hold selection callback register and remove guards.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, HoldSelectionCallbackArms, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Registering twice with the same id returns at the guard.
     */
    HoldSelectionInfo trackedInfo;
    trackedInfo.resetSelectionCallback = []() { g_holdResetCount++; };
    manager_->SetHoldSelectionCallback(TEST_HOLD_SELECTION_ID, trackedInfo);
    manager_->SetHoldSelectionCallback(TEST_HOLD_SELECTION_ID, trackedInfo);
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step2. A different id fires the previous reset before rebinding.
     */
    manager_->SetHoldSelectionCallback(TEST_OTHER_HOLD_SELECTION_ID, trackedInfo);
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_ONE_CALL);
    HoldSelectionInfo bareInfo;
    manager_->SetHoldSelectionCallback(TEST_TEXT_SELECTION_HOLDER_ID, bareInfo);

    /**
     * @tc.steps: step3. Removing a mismatched id keeps the hold; a match clears it.
     */
    manager_->RemoveHoldSelectionCallback(TEST_HOLD_SELECTION_ID);
    EXPECT_NO_FATAL_FAILURE(manager_->RemoveHoldSelectionCallback(TEST_TEXT_SELECTION_HOLDER_ID));
    EXPECT_NO_FATAL_FAILURE(manager_->RemoveHoldSelectionCallback(TEST_TEXT_SELECTION_HOLDER_ID));

    /**
     * @tc.steps: step4. Text selection holder ids follow the set and remove guards.
     */
    manager_->SetTextSelectionHolderId(TEST_TEXT_SELECTION_HOLDER_ID);
    manager_->SetTextSelectionHolderId(TEST_TEXT_SELECTION_HOLDER_ID);
    manager_->RemoveTextSelectionHolderId(TEST_OTHER_HOLD_SELECTION_ID);
    manager_->RemoveTextSelectionHolderId(TEST_TEXT_SELECTION_HOLDER_ID);
    EXPECT_EQ(manager_->GetTextSelectionHolderId(), TEST_REMOVED_HOLDER_ID);
}

/**
 * @tc.name: FocusMenuTaggedNodeVariants
 * @tc.desc: Test SelectContentOverlayManager focus walk over tagged first children.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, FocusMenuTaggedNodeVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and request focus; the queued task meets an empty menu.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    manager_->FocusFirstFocusableChildInMenu();
    EXPECT_FALSE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    pipeline->taskScheduler_->FlushAfterLayoutTask();
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());

    /**
     * @tc.steps: step2. Attach and walk a menu item first child.
     */
    menuNode->AttachContext(AceType::RawPtr(pipeline));
    auto menuItemNode = FrameNode::CreateFrameNode(
        V2::MENU_ITEM_ETS_TAG, TEST_MENU_ITEM_FOCUS_NODE_ID, AceType::MakeRefPtr<Pattern>());
    menuNode->AddChild(menuItemNode);
    manager_->FocusFirstFocusableChildInMenu();
    pipeline->taskScheduler_->FlushAfterLayoutTask();
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());

    /**
     * @tc.steps: step3. Swap in an option node and then a select menu button node.
     */
    menuNode->RemoveChild(menuItemNode);
    auto optionNode =
        FrameNode::CreateFrameNode(V2::OPTION_ETS_TAG, TEST_OPTION_FOCUS_NODE_ID, AceType::MakeRefPtr<Pattern>());
    menuNode->AddChild(optionNode);
    manager_->FocusFirstFocusableChildInMenu();
    pipeline->taskScheduler_->FlushAfterLayoutTask();
    menuNode->RemoveChild(optionNode);
    auto menuButtonNode =
        FrameNode::CreateFrameNode(MENU_BUTTON_TAG, TEST_SELECT_MENU_BUTTON_NODE_ID, AceType::MakeRefPtr<Pattern>());
    menuNode->AddChild(menuButtonNode);
    manager_->FocusFirstFocusableChildInMenu();
    pipeline->taskScheduler_->FlushAfterLayoutTask();
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
}

/**
 * @tc.name: FocusMenuTaskSkipsExpiredNodes
 * @tc.desc: Test SelectContentOverlayManager focus task guards for expired nodes and managers.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, FocusMenuTaskSkipsExpiredNodes, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show, queue the focus task, then drop the menu node before it runs.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    RefPtr<FrameNode> menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    manager_->FocusFirstFocusableChildInMenu();
    EXPECT_FALSE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    manager_->menuNode_.Reset();
    root_->RemoveChild(menuNode);
    menuNode.Reset();

    /**
     * @tc.steps: step2. Flush; the expired menu node guard exits before focusing.
     */
    EXPECT_NO_FATAL_FAILURE(pipeline->taskScheduler_->FlushAfterLayoutTask());
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());

    /**
     * @tc.steps: step3. A scoped manager that expires keeps the same guard path.
     */
    RefPtr<FrameNode> plainMenu =
        FrameNode::CreateFrameNode(PLAIN_MENU_TAG, TEST_PLAIN_MENU_NODE_ID, AceType::MakeRefPtr<Pattern>());
    plainMenu->AttachContext(AceType::RawPtr(pipeline));
    {
        auto scopedHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
        scopedHolder->SetOwner(ownerNode_);
        auto scopedManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
        scopedManager->SetHolder(scopedHolder);
        scopedManager->menuNode_ = plainMenu;
        scopedManager->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
        scopedManager->shareOverlayInfo_->menuInfo.menuIsShow = true;
        scopedManager->FocusFirstFocusableChildInMenu();
        scopedManager.Reset();
        scopedHolder.Reset();
    }
    EXPECT_NO_FATAL_FAILURE(pipeline->taskScheduler_->FlushAfterLayoutTask());
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
}

/**
 * @tc.name: NotifyAccessibilityOwnerGuardVariants
 * @tc.desc: Test SelectContentOverlayManager owner notify guards for context, holder and owner.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, NotifyAccessibilityOwnerGuardVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A manager without a holder stops at the holder guard.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto plainMenu =
        FrameNode::CreateFrameNode(PLAIN_MENU_TAG, TEST_PLAIN_MENU_NODE_ID, AceType::MakeRefPtr<Pattern>());
    plainMenu->AttachContext(AceType::RawPtr(pipeline));
    auto scopedManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    scopedManager->menuNode_ = plainMenu;
    EXPECT_NO_FATAL_FAILURE(scopedManager->NotifyAccessibilityOwner());
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());

    /**
     * @tc.steps: step2. A thread fallback context queues the owner notify task.
     */
    auto unattachedMenu =
        FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->menuNode_ = unattachedMenu;
    EXPECT_NO_FATAL_FAILURE(manager_->NotifyAccessibilityOwner());
    EXPECT_FALSE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_NO_FATAL_FAILURE(pipeline->taskScheduler_->FlushAfterLayoutTask());
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());

    /**
     * @tc.steps: step3. A holder without an owner stops at the owner guard.
     */
    unattachedMenu->AttachContext(AceType::RawPtr(pipeline));
    holder_->SetOwner(nullptr);
    EXPECT_NO_FATAL_FAILURE(manager_->NotifyAccessibilityOwner());
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
}

/**
 * @tc.name: MenuPatternDispatchHelpers
 * @tc.desc: Test SelectContentOverlayManager pattern dispatch helpers with live and plain nodes.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, MenuPatternDispatchHelpers, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Dispatch through live menu and handle patterns.
     */
    ShowOverlayAndFlush();
    EXPECT_NO_FATAL_FAILURE(manager_->DisableMenu());
    EXPECT_NO_FATAL_FAILURE(manager_->EnableMenu());
    EXPECT_NO_FATAL_FAILURE(manager_->HideHandle());
    EXPECT_NO_FATAL_FAILURE(manager_->RestartHiddenHandleTask(false));
    EXPECT_NO_FATAL_FAILURE(manager_->CancelHiddenHandleTask());
    EXPECT_NO_FATAL_FAILURE(manager_->SetHandleCircleIsShow(true, true));
    EXPECT_NO_FATAL_FAILURE(manager_->SetIsHandleLineShow(true));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkHandleDirtyNode(PROPERTY_UPDATE_MEASURE_SELF));
    EXPECT_FALSE(manager_->IsHiddenHandle());

    /**
     * @tc.steps: step2. A plain overlay node keeps every dispatch at the cast guard.
     */
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    auto plainNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->selectOverlayNode_ = plainNode;
    EXPECT_NO_FATAL_FAILURE(manager_->DisableMenu());
    EXPECT_NO_FATAL_FAILURE(manager_->HideHandle());
    EXPECT_NO_FATAL_FAILURE(manager_->SetHandleCircleIsShow(true, true));
    EXPECT_NO_FATAL_FAILURE(manager_->SetIsHandleLineShow(true));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkHandleDirtyNode(PROPERTY_UPDATE_MEASURE_SELF));
    EXPECT_FALSE(manager_->IsHiddenHandle());
}

/**
 * @tc.name: MountBeforeSpecialSiblingNodes
 * @tc.desc: Test SelectContentOverlayManager mounts before keyboard and magnifier siblings.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, MountBeforeSpecialSiblingNodes, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Nest the owner under a mid node, then line the root with special siblings.
     */
    auto midNode = FrameNode::CreateFrameNode(MID_TAG, TEST_MID_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(midNode);
    root_->RemoveChild(ownerNode_);
    midNode->AddChild(ownerNode_);
    auto keyboardNode =
        FrameNode::CreateFrameNode(V2::KEYBOARD_ETS_TAG, TEST_SPECIAL_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto magnifierNode = FrameNode::CreateFrameNode(
        std::string(V2::MAGNIFIER_TAG), TEST_SPECIAL_SECOND_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(keyboardNode);
    root_->AddChild(magnifierNode);

    /**
     * @tc.steps: step2. Show; the menu and handle mount before the keyboard node.
     */
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    auto handleNode = manager_->handleNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    ASSERT_NE(handleNode, nullptr);
    const auto& rootChildren = root_->GetChildren();
    int32_t handleIndex = TEST_REMOVED_HOLDER_ID;
    int32_t menuIndex = TEST_REMOVED_HOLDER_ID;
    int32_t cursor = TEST_EXPECT_ZERO_CALL;
    for (const auto& child : rootChildren) {
        if (child->GetId() == handleNode->GetId()) {
            handleIndex = cursor;
        } else if (child->GetId() == menuNode->GetId()) {
            menuIndex = cursor;
        }
        cursor++;
    }
    EXPECT_EQ(handleIndex, TEST_HANDLE_SLOT_INDEX);
    EXPECT_EQ(menuIndex, TEST_MENU_SLOT_INDEX);
    EXPECT_EQ(keyboardNode->GetParent()->GetId(), TEST_ROOT_NODE_ID);
}

/**
 * @tc.name: MountNodeToRootGuardArms
 * @tc.desc: Test SelectContentOverlayManager root mount guards for node types and mouse info.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, MountNodeToRootGuardArms, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Mount a plain node as a handle type; the cast skips the show call.
     */
    auto plainNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    manager_->MountNodeToRoot(plainNode, false, NodeType::HANDLE);
    ASSERT_NE(plainNode->GetParent(), nullptr);
    EXPECT_EQ(plainNode->GetParent()->GetId(), TEST_ROOT_NODE_ID);

    /**
     * @tc.steps: step2. Mount as a touch menu type; the node lands at the end.
     */
    root_->RemoveChild(plainNode);
    manager_->MountNodeToRoot(plainNode, false, NodeType::TOUCH_MENU);
    EXPECT_EQ(root_->GetChildren().back()->GetId(), TEST_PLAIN_NODE_ID);

    /**
     * @tc.steps: step3. A mouse driven info skips the show call entirely.
     */
    root_->RemoveChild(plainNode);
    manager_->shareOverlayInfo_->isUsingMouse = true;
    manager_->MountNodeToRoot(plainNode, false, NodeType::HANDLE);
    EXPECT_EQ(plainNode->GetParent()->GetId(), TEST_ROOT_NODE_ID);
}

/**
 * @tc.name: OverlayTaskNodeAndInfoGuards
 * @tc.desc: Test SelectContentOverlayManager create task guards for replaced nodes and info.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, OverlayTaskNodeAndInfoGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show a normal overlay but swap the node before the task runs.
     */
    holder_->enableHandleLevel_ = false;
    manager_->Show(false, TEST_REQUEST_CODE);
    auto postedNode = manager_->selectOverlayNode_.Upgrade();
    ASSERT_NE(postedNode, nullptr);
    auto otherNode =
        FrameNode::CreateFrameNode(PLAIN_MENU_TAG, TEST_REPLACED_OVERLAY_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->selectOverlayNode_ = otherNode;
    queuedExecutor_->FlushAll();
    EXPECT_EQ(postedNode->GetParent(), nullptr);

    /**
     * @tc.steps: step2. Show again and drop the shared info; the task exits at the guard.
     */
    manager_->selectOverlayNode_ = postedNode;
    manager_->Show(false, TEST_REQUEST_CODE);
    auto secondNode = manager_->selectOverlayNode_.Upgrade();
    ASSERT_NE(secondNode, nullptr);
    manager_->shareOverlayInfo_.reset();
    EXPECT_NO_FATAL_FAILURE(queuedExecutor_->FlushAll());
    EXPECT_EQ(secondNode->GetParent(), nullptr);
}

/**
 * @tc.name: TouchAreaHandleFallbacks
 * @tc.desc: Test SelectContentOverlayManager touch area fallbacks for plain and overlay nodes.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, TouchAreaHandleFallbacks, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Plain menu and handle nodes keep the area lookup false.
     */
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    manager_->shareOverlayInfo_->enableHandleLevel = true;
    auto plainMenu =
        FrameNode::CreateFrameNode(PLAIN_MENU_TAG, TEST_PLAIN_MENU_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->menuNode_ = plainMenu;
    auto plainHandle = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->handleNode_ = plainHandle;
    auto touchPoint = PointF(TEST_POINT_X, TEST_POINT_Y);
    EXPECT_FALSE(manager_->IsTouchInSelectOverlayArea(touchPoint));

    /**
     * @tc.steps: step2. Overlay nodes with empty regions fall through to the handle check.
     */
    auto menuOverlay =
        SelectOverlayNode::CreateSelectOverlayNode(manager_->shareOverlayInfo_, SelectOverlayMode::MENU_ONLY);
    manager_->menuNode_ = menuOverlay;
    auto handleOverlay =
        SelectOverlayNode::CreateSelectOverlayNode(manager_->shareOverlayInfo_, SelectOverlayMode::HANDLE_ONLY);
    manager_->handleNode_ = handleOverlay;
    EXPECT_FALSE(manager_->IsTouchInSelectOverlayArea(touchPoint));
}

/**
 * @tc.name: UpdateToolBarGuards
 * @tc.desc: Test SelectContentOverlayManager toolbar update guards for missing menu nodes.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, UpdateToolBarGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Without a menu node the toolbar update returns early.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->NotifyUpdateToolBar(true, false));

    /**
     * @tc.steps: step2. A plain menu node misses the overlay cast.
     */
    auto plainNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->menuNode_ = plainNode;
    EXPECT_NO_FATAL_FAILURE(manager_->NotifyUpdateToolBar(true, false));
}

/**
 * @tc.name: ConvertPointPassThroughAndRootGuards
 * @tc.desc: Test SelectContentOverlayManager point conversion guards for pass through and roots.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, ConvertPointPassThroughAndRootGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A pass through conversion falls back to the overlay root.
     */
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    PointF point(TEST_POINT_X, TEST_POINT_Y);
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(ownerNode_, point, true));
    EXPECT_EQ(point.GetX(), TEST_POINT_X);
    EXPECT_EQ(point.GetY(), TEST_POINT_Y);

    /**
     * @tc.steps: step2. Converting the root itself leaves the walk stack empty.
     */
    PointF rootPoint(TEST_POINT_X, TEST_POINT_Y);
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(root_, rootPoint, false));
    EXPECT_EQ(rootPoint.GetX(), TEST_POINT_X);
    EXPECT_EQ(rootPoint.GetY(), TEST_POINT_Y);

    /**
     * @tc.steps: step3. A null node returns at the guard.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(nullptr, point, false));

    /**
     * @tc.steps: step4. A nested unadopted child walks the stack without compensation.
     */
    auto midNode = FrameNode::CreateFrameNode(MID_TAG, TEST_MID_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(midNode);
    root_->RemoveChild(ownerNode_);
    midNode->AddChild(ownerNode_);
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(ownerNode_, point, false));
    EXPECT_EQ(point.GetX(), TEST_POINT_X);
    EXPECT_EQ(point.GetY(), TEST_POINT_Y);
    midNode->RemoveChild(ownerNode_);
    root_->AddChild(ownerNode_);
}

/**
 * @tc.name: ContainerModalOffsetLookupArms
 * @tc.desc: Test SelectContentOverlayManager container modal offset lookup guards.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, ContainerModalOffsetLookupArms, TestSize.Level1)
{
    /**
     * @tc.steps: step1. With the modal disabled the offset stays zero.
     */
    EXPECT_EQ(manager_->GetContainerModalOffset().GetX(), TEST_ZERO_OFFSET);

    /**
     * @tc.steps: step2. Enabling the modal without a context keeps the zero offset.
     */
    holder_->enableContainerModal_ = true;
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->windowModal_ = WindowModal::CONTAINER_MODAL;
    EXPECT_EQ(manager_->GetContainerModalOffset().GetX(), TEST_ZERO_OFFSET);

    /**
     * @tc.steps: step3. A cleared manager returns zero at the holder guard.
     */
    manager_->ClearAllStatus();
    EXPECT_EQ(manager_->GetContainerModalOffset().GetX(), TEST_ZERO_OFFSET);
}

/**
 * @tc.name: OwnerDebugInfoAcrossHolderStates
 * @tc.desc: Test SelectContentOverlayManager owner debug info across holder states.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, OwnerDebugInfoAcrossHolderStates, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A live holder and owner render the debug tag and id pair.
     */
    EXPECT_NE(manager_->GetOwnerDebugInfo().find(OWNER_TAG), std::string::npos);

    /**
     * @tc.steps: step2. A holder without an owner renders an empty stream.
     */
    holder_->SetOwner(nullptr);
    EXPECT_TRUE(manager_->GetOwnerDebugInfo().empty());

    /**
     * @tc.steps: step3. Without a holder the debug info reports the missing holder.
     */
    manager_->ClearAllStatus();
    EXPECT_FALSE(manager_->GetOwnerDebugInfo().empty());
}

/**
 * @tc.name: MarkInfoDirtyFlagVariants
 * @tc.desc: Test SelectContentOverlayManager mark info walks the dirty flag variants.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, MarkInfoDirtyFlagVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show a normal overlay carrying the content pattern.
     */
    holder_->enableHandleLevel_ = false;
    ShowOverlayAndFlush();
    EXPECT_TRUE(manager_->IsOpen());

    /**
     * @tc.steps: step2. Walk the menu related dirty flags one by one.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_SELECT_AI_DETECT));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_ALL_MENU_ITEM));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_COPY_ALL_ITEM));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_AI_MENU_ITEM));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_ASK_CELIA));

    /**
     * @tc.steps: step3. The viewport flag first misses and then stores the ancestor rect.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_VIEWPORT));
    holder_->ancestorViewPort_ =
        RectF(TEST_VIEWPORT_LEFT, TEST_VIEWPORT_TOP, TEST_VIEWPORT_WIDTH, TEST_VIEWPORT_HEIGHT);
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_VIEWPORT));
    EXPECT_EQ(holder_->markInfoChangeCount_, TEST_EXPECT_SEVEN_CALLS);
}

/**
 * @tc.name: UpdateViewPortGuard
 * @tc.desc: Test SelectContentOverlayManager view port update guards.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, UpdateViewPortGuard, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Without a menu node the update returns at the guard.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->UpdateViewPort());
    auto plainNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->menuNode_ = plainNode;
    EXPECT_NO_FATAL_FAILURE(manager_->UpdateViewPort());

    /**
     * @tc.steps: step2. A cleared manager stops at the holder guard.
     */
    manager_->ClearAllStatus();
    manager_->menuNode_ = plainNode;
    EXPECT_NO_FATAL_FAILURE(manager_->UpdateViewPort());
}

/**
 * @tc.name: SetHolderLegacyAndNullGuards
 * @tc.desc: Test SelectContentOverlayManager holder guards and the legacy bridge transfer.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SetHolderLegacyAndNullGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A null holder keeps the current binding.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->SetHolder(nullptr));
    EXPECT_TRUE(manager_->HasHolder(TEST_OWNER_NODE_ID));

    /**
     * @tc.steps: step2. Transfer with a bridge that skips the selection reset callback.
     */
    LegacyManagerCallbacks legacyCallbacks;
    legacyCallbacks.closeCallback = [](bool animation, bool closeByHold) { g_legacyCloseCount++; };
    manager_->SetLegacyManagerBridge(legacyCallbacks);
    HoldSelectionInfo holdInfo;
    holdInfo.resetSelectionCallback = []() { g_holdResetCount++; };
    manager_->SetHoldSelectionCallback(TEST_HOLD_SELECTION_ID, holdInfo);
    auto secondOwner =
        FrameNode::CreateFrameNode(SECOND_OWNER_TAG, TEST_SECOND_OWNER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto secondHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
    secondHolder->SetOwner(secondOwner);
    manager_->SetHolder(secondHolder);
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(g_legacyResetCount, TEST_EXPECT_ZERO_CALL);
    EXPECT_TRUE(manager_->HasHolder(TEST_SECOND_OWNER_NODE_ID));
}

/**
 * @tc.name: SetTextSelectionPolicyArms
 * @tc.desc: Test SelectContentOverlayManager text selection policy guards.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SetTextSelectionPolicyArms, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Without a holder the policy update stops at the guard.
     */
    auto policy = TextSelectionClearPolicy::CLEAR_SELECTED_TEXT_ON_EXTERNAL_TOUCH;
    manager_->ClearAllStatus();
    EXPECT_NO_FATAL_FAILURE(manager_->SetTextSelectionClearPolicy(policy));

    /**
     * @tc.steps: step2. A holder without a callback stops at the callback guard.
     */
    manager_->SetHolder(holder_);
    holder_->nullCallback_ = true;
    EXPECT_NO_FATAL_FAILURE(manager_->SetTextSelectionClearPolicy(policy));

    /**
     * @tc.steps: step3. With a callback the policy forwards without failure.
     */
    holder_->nullCallback_ = false;
    EXPECT_NO_FATAL_FAILURE(manager_->SetTextSelectionClearPolicy(policy));
}

/**
 * @tc.name: OverlayManagerLookupBindsHolder
 * @tc.desc: Test SelectContentOverlayManager lookup binds holders into the shared manager.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, OverlayManagerLookupBindsHolder, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Without a select overlay manager the lookup returns null.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->selectOverlayManager_ = nullptr;
    EXPECT_EQ(SelectContentOverlayManager::GetOverlayManager(holder_), nullptr);

    /**
     * @tc.steps: step2. A holderless lookup returns the shared content manager.
     */
    pipeline->selectOverlayManager_ = AceType::MakeRefPtr<SelectOverlayManager>(root_);
    auto contentManager = SelectContentOverlayManager::GetOverlayManager(nullptr);
    ASSERT_NE(contentManager, nullptr);
    EXPECT_FALSE(contentManager->HasHolder(TEST_OWNER_NODE_ID));

    /**
     * @tc.steps: step3. The holder lookup binds the owner into the shared manager.
     */
    auto boundManager = SelectContentOverlayManager::GetOverlayManager(holder_);
    EXPECT_EQ(boundManager, contentManager);
    EXPECT_TRUE(contentManager->HasHolder(TEST_OWNER_NODE_ID));
}

/**
 * @tc.name: CloseSkipsOwnerNotifyWithoutFocus
 * @tc.desc: Test SelectContentOverlayManager close skips the owner notify without focus.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CloseSkipsOwnerNotifyWithoutFocus, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and attach the menu without any focus marks.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    menuNode->AttachContext(AceType::RawPtr(pipeline));

    /**
     * @tc.steps: step2. Close; the unfocused menu schedules no owner focus task.
     */
    manager_->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL);
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: FocusWalkTaggedAndPasteButton
 * @tc.desc: Test SelectContentOverlayManager focus walk recurses and matches the paste button tag.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, FocusWalkTaggedAndPasteButton, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and swap a plain parent carrying a paste button child into the menu.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    menuNode->AttachContext(AceType::RawPtr(pipeline));
    auto plainParent = FrameNode::CreateFrameNode(
        CHILD_TAG, TEST_FOCUS_PLAIN_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto pasteButtonNode = FrameNode::CreateFrameNode(
        V2::PASTE_BUTTON_ETS_TAG, TEST_PASTE_FOCUS_NODE_ID, AceType::MakeRefPtr<Pattern>());
    plainParent->AddChild(pasteButtonNode);
    menuNode->AddChild(plainParent);

    /**
     * @tc.steps: step2. Flush the focus walk; the plain tag recurses into the paste button match.
     */
    manager_->FocusFirstFocusableChildInMenu();
    EXPECT_FALSE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_NO_FATAL_FAILURE(pipeline->taskScheduler_->FlushAfterLayoutTask());
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
}

/**
 * @tc.name: CloseFocusWalkOwnerNotifyVariants
 * @tc.desc: Test SelectContentOverlayManager close focus walk and the owner notify tag guards.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CloseFocusWalkOwnerNotifyVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show, then mix plain and accessibility marked children into the menu.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    ShowOverlayAndFlush();
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    menuNode->AttachContext(AceType::RawPtr(pipeline));
    menuNode->AddChild(AceType::MakeRefPtr<PlainUINode>(CHILD_TAG, TEST_PLAIN_UINODE_ID));
    auto markedChild =
        FrameNode::CreateFrameNode(CHILD_TAG, TEST_MARKED_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    markedChild->accessibilityProperty_ = AceType::MakeRefPtr<AccessibilityProperty>();
    markedChild->accessibilityProperty_->SetAccessibilityFocusState(false);
    menuNode->AddChild(markedChild);
    auto focusedChild =
        FrameNode::CreateFrameNode(CHILD_TAG, TEST_FOCUSED_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    focusedChild->accessibilityProperty_ = AceType::MakeRefPtr<AccessibilityProperty>();
    focusedChild->accessibilityProperty_->SetAccessibilityFocusState(true);
    menuNode->AddChild(focusedChild);

    /**
     * @tc.steps: step2. Close; the focused child makes the walk pass and queues the owner notify.
     */
    manager_->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL);
    EXPECT_FALSE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
    EXPECT_NO_FATAL_FAILURE(pipeline->taskScheduler_->FlushAfterLayoutTask());
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());

    /**
     * @tc.steps: step3. A rich editor owner closed by recreate skips the owner notify.
     */
    auto richOwner =
        FrameNode::CreateFrameNode(V2::RICH_EDITOR_ETS_TAG, TEST_RICH_OWNER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(richOwner);
    holder_->SetOwner(richOwner);
    manager_->SetHolder(holder_);
    ShowOverlayAndFlush();
    auto richMenu = manager_->menuNode_.Upgrade();
    ASSERT_NE(richMenu, nullptr);
    richMenu->AttachContext(AceType::RawPtr(pipeline));
    auto richFocusedChild =
        FrameNode::CreateFrameNode(CHILD_TAG, TEST_SECOND_FOCUSED_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    richFocusedChild->accessibilityProperty_ = AceType::MakeRefPtr<AccessibilityProperty>();
    richFocusedChild->accessibilityProperty_->SetAccessibilityFocusState(true);
    richMenu->AddChild(richFocusedChild);
    manager_->Close(TEST_RICH_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_BY_RECREATE);
    EXPECT_TRUE(pipeline->taskScheduler_->afterLayoutTasks_.empty());
}

/**
 * @tc.name: SetHolderInternalRebindVariants
 * @tc.desc: Test SelectContentOverlayManager internal holder binding unbinds and rebinds.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SetHolderInternalRebindVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Clear the bound holder through the internal setter.
     */
    manager_->SetHolderInternal(nullptr);
    EXPECT_FALSE(manager_->HasHolder(TEST_OWNER_NODE_ID));

    /**
     * @tc.steps: step2. Bind a fresh manager and rebind the shared holder afterwards.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    freshManager->SetHolderInternal(holder_);
    EXPECT_TRUE(freshManager->HasHolder(TEST_OWNER_NODE_ID));
    freshManager->SetHolderInternal(nullptr);
    manager_->SetHolderInternal(holder_);
    EXPECT_TRUE(manager_->HasHolder(TEST_OWNER_NODE_ID));
}

/**
 * @tc.name: RegisterCallbackGuardsWithoutHolder
 * @tc.desc: Test SelectContentOverlayManager callback registrars stop without a holder.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, RegisterCallbackGuardsWithoutHolder, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Without a holder neither registrar touches the overlay info.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    SelectOverlayInfo guardedInfo;
    freshManager->RegisterHandleCallback(guardedInfo);
    freshManager->RegisterTouchCallback(guardedInfo);
    EXPECT_EQ(guardedInfo.onHandleMoveStart, nullptr);
    EXPECT_EQ(guardedInfo.onTouchDown, nullptr);

    /**
     * @tc.steps: step2. With a live callback both registrars fill the shared info lambdas.
     */
    SelectOverlayInfo filledInfo;
    manager_->RegisterHandleCallback(filledInfo);
    EXPECT_NE(filledInfo.onHandleMoveStart, nullptr);
    SelectOverlayInfo touchInfo;
    holder_->registerTouchCallback_ = true;
    manager_->RegisterTouchCallback(touchInfo);
    EXPECT_NE(touchInfo.onTouchDown, nullptr);
}

/**
 * @tc.name: UpdateExistOverlayPatternVariants
 * @tc.desc: Test SelectContentOverlayManager exist overlay update tolerates replaced node patterns.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, UpdateExistOverlayPatternVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show a handle level overlay so menu and handle nodes carry real patterns.
     */
    ShowOverlayAndFlush();
    EXPECT_TRUE(manager_->IsOpen());
    auto realMenu = manager_->menuNode_.Upgrade();
    auto realHandle = manager_->handleNode_.Upgrade();
    ASSERT_NE(realMenu, nullptr);
    ASSERT_NE(realHandle, nullptr);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step2. Replace the menu node so only the handle pattern is refreshed.
     */
    auto plainMenu =
        FrameNode::CreateFrameNode(PLAIN_MENU_TAG, TEST_PLAIN_MENU_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->menuNode_ = plainMenu;
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_TWO_CALLS);

    /**
     * @tc.steps: step3. Restore the menu and replace the handle so only the menu updates.
     */
    manager_->menuNode_ = realMenu;
    auto plainHandle =
        FrameNode::CreateFrameNode(PLAIN_HANDLE_TAG, TEST_PLAIN_HANDLE_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->handleNode_ = plainHandle;
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_THREE_CALLS);

    /**
     * @tc.steps: step4. Restore the handle and refuse the restart of the hidden handle task.
     */
    manager_->handleNode_ = realHandle;
    holder_->isSingleHandle_ = true;
    holder_->restartHiddenHandleTask_ = false;
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_FOUR_CALLS);
    EXPECT_TRUE(manager_->IsOpen());
}

/**
 * @tc.name: HandleInfoDirtyFlagVariants
 * @tc.desc: Test SelectContentOverlayManager dirty handle flags keep optional handle infos.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, HandleInfoDirtyFlagVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show the handle level overlay with both optional handle infos unset.
     */
    ShowOverlayAndFlush();
    EXPECT_TRUE(manager_->IsOpen());
    manager_->MarkInfoChange(DIRTY_FIRST_HANDLE);
    EXPECT_EQ(holder_->markInfoChangeCount_, TEST_EXPECT_ONE_CALL);
    manager_->MarkInfoChange(DIRTY_SECOND_HANDLE);
    EXPECT_EQ(holder_->markInfoChangeCount_, TEST_EXPECT_TWO_CALLS);

    /**
     * @tc.steps: step2. Provide the first handle info so the first handle branch converts it.
     */
    SelectHandleInfo handleInfo;
    holder_->firstHandleInfo_ = handleInfo;
    manager_->MarkInfoChange(DIRTY_FIRST_HANDLE);
    EXPECT_EQ(holder_->markInfoChangeCount_, TEST_EXPECT_THREE_CALLS);

    /**
     * @tc.steps: step3. Provide both handle infos so both branches convert and update together.
     */
    holder_->secondHandleInfo_ = handleInfo;
    manager_->MarkInfoChange(DIRTY_DOUBLE_HANDLE);
    EXPECT_EQ(holder_->markInfoChangeCount_, TEST_EXPECT_FOUR_CALLS);

    /**
     * @tc.steps: step4. Keep only the second handle info so only that handle updates.
     */
    holder_->firstHandleInfo_.reset();
    manager_->MarkInfoChange(DIRTY_SECOND_HANDLE);
    EXPECT_EQ(holder_->markInfoChangeCount_, TEST_EXPECT_FIVE_CALLS);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: MarkInfoChangePatternGuards
 * @tc.desc: Test SelectContentOverlayManager dirty marking skips replaced patterns safely.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, MarkInfoChangePatternGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A fresh manager skips the dirty paths before any overlay exists.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_NO_FATAL_FAILURE(freshManager->MarkSelectOverlayDirty(PROPERTY_UPDATE_MEASURE_SELF));

    /**
     * @tc.steps: step2. Show a shared overlay, then replace the node so both pattern getters miss.
     */
    holder_->enableHandleLevel_ = false;
    ShowOverlayAndFlush();
    EXPECT_TRUE(manager_->IsOpen());
    auto overlayNode = manager_->selectOverlayNode_.Upgrade();
    ASSERT_NE(overlayNode, nullptr);
    auto plainOverlay = FrameNode::CreateFrameNode(
        PLAIN_OVERLAY_TAG, TEST_PLAIN_OVERLAY_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->selectOverlayNode_ = plainOverlay;
    manager_->MarkInfoChange(DIRTY_VIEWPORT);
    EXPECT_EQ(holder_->markInfoChangeCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step3. Let the overlay reference expire so the dirty mark is skipped.
     */
    {
        auto tempOverlay = FrameNode::CreateFrameNode(
            PLAIN_OVERLAY_TAG, TEST_TEMP_OVERLAY_NODE_ID, AceType::MakeRefPtr<Pattern>());
        manager_->selectOverlayNode_ = tempOverlay;
    }
    EXPECT_NO_FATAL_FAILURE(manager_->MarkSelectOverlayDirty(PROPERTY_UPDATE_MEASURE_SELF));
    manager_->selectOverlayNode_ = overlayNode;
}

/**
 * @tc.name: SwitchToHandleModeTaskGuards
 * @tc.desc: Test SelectContentOverlayManager handle mode switch guards and expired tasks.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SwitchToHandleModeTaskGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A fresh manager without a holder still records the requested mode.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    freshManager->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    freshManager->SwitchToHandleMode(HandleLevelMode::EMBED, true);
    EXPECT_EQ(freshManager->shareOverlayInfo_->handleLevelMode, HandleLevelMode::EMBED);

    /**
     * @tc.steps: step2. Without a task executor the switch records the mode without posting.
     */
    ShowOverlayAndFlush();
    MockContainer::Current()->taskExecutor_ = nullptr;
    manager_->SwitchToHandleMode(HandleLevelMode::EMBED, true);
    EXPECT_EQ(holder_->handleModeChangedCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(manager_->shareOverlayInfo_->handleLevelMode, HandleLevelMode::EMBED);
    MockContainer::Current()->taskExecutor_ = queuedExecutor_;

    /**
     * @tc.steps: step3. Expired managers skip both queued handle mode switch tasks.
     */
    auto embedHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
    embedHolder->SetOwner(ownerNode_);
    auto overlayHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
    overlayHolder->SetOwner(ownerNode_);
    overlayHolder->handleLevelMode_ = HandleLevelMode::EMBED;
    {
        auto scopedManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
        scopedManager->SetHolder(embedHolder);
        scopedManager->Show(false, TEST_REQUEST_CODE);
        queuedExecutor_->FlushAll();
        scopedManager->SwitchToHandleMode(HandleLevelMode::EMBED, true);
        scopedManager.Reset();
    }
    {
        auto scopedManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
        scopedManager->SetHolder(overlayHolder);
        scopedManager->Show(false, TEST_REQUEST_CODE);
        queuedExecutor_->FlushAll();
        scopedManager->SwitchToHandleMode(HandleLevelMode::OVERLAY, true);
        scopedManager.Reset();
    }
    EXPECT_NO_FATAL_FAILURE(queuedExecutor_->FlushAll());
    EXPECT_EQ(embedHolder->handleModeChangedCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(overlayHolder->handleModeChangedCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: CreateNormalOverlayTaskGuards
 * @tc.desc: Test SelectContentOverlayManager normal overlay create task stops without an executor.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CreateNormalOverlayTaskGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Without a task executor the create task stops before posting.
     */
    holder_->enableHandleLevel_ = false;
    MockContainer::Current()->taskExecutor_ = nullptr;
    manager_->Show(false, TEST_REQUEST_CODE);
    auto overlayNode = manager_->selectOverlayNode_.Upgrade();
    ASSERT_NE(overlayNode, nullptr);
    EXPECT_TRUE(manager_->IsCreating());
    EXPECT_EQ(overlayNode->GetParent(), nullptr);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ZERO_CALL);
    MockContainer::Current()->taskExecutor_ = queuedExecutor_;

    /**
     * @tc.steps: step2. A scoped manager expires before its queued mount task runs.
     */
    auto scopedHolder = AceType::MakeRefPtr<LifecycleRecordingHolder>();
    scopedHolder->SetOwner(ownerNode_);
    scopedHolder->enableHandleLevel_ = false;
    {
        auto scopedManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
        scopedManager->SetHolder(scopedHolder);
        scopedManager->Show(false, TEST_REQUEST_CODE);
        scopedManager.Reset();
    }
    EXPECT_NO_FATAL_FAILURE(queuedExecutor_->FlushAll());
    EXPECT_EQ(static_cast<int32_t>(root_->GetChildren().size()), TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(scopedHolder->afterShowCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: CreateTaskSkipsReplacedHandleNode
 * @tc.desc: Test SelectContentOverlayManager create task stops when only the handle node is replaced.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CreateTaskSkipsReplacedHandleNode, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show without flushing, then replace only the handle node.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    auto plainHandle =
        FrameNode::CreateFrameNode(PLAIN_HANDLE_TAG, TEST_PLAIN_HANDLE_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->handleNode_ = plainHandle;

    /**
     * @tc.steps: step2. Flush the queued task; the node guard exits before mounting.
     */
    EXPECT_NO_FATAL_FAILURE(queuedExecutor_->FlushAll());
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ZERO_CALL);
    EXPECT_EQ(menuNode->GetParent(), nullptr);
}

/**
 * @tc.name: OverlayRootQueryVariants
 * @tc.desc: Test SelectContentOverlayManager overlay root lookup across missing container states.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, OverlayRootQueryVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A fresh manager resolves its own root before any overlay exists.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_EQ(freshManager->GetSelectOverlayRoot()->GetId(), TEST_ROOT_NODE_ID);
    freshManager->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    EXPECT_EQ(freshManager->GetSelectOverlayRoot()->GetId(), TEST_ROOT_NODE_ID);

    /**
     * @tc.steps: step2. Without a registered container the root falls back to the manager root.
     */
    {
        ContainerScope scope(TEST_UNREGISTERED_INSTANCE_ID);
        EXPECT_EQ(freshManager->GetSelectOverlayRoot()->GetId(), TEST_ROOT_NODE_ID);
        EXPECT_EQ(manager_->GetSelectOverlayRoot()->GetId(), TEST_ROOT_NODE_ID);
    }

    /**
     * @tc.steps: step3. An expired root leaves nothing to mount on.
     */
    RefPtr<SelectContentOverlayManager> deadRootManager;
    {
        auto tempRoot = FrameNode::CreateFrameNode(ROOT_TAG, TEST_SCOPED_ROOT_NODE_ID, AceType::MakeRefPtr<Pattern>());
        deadRootManager = AceType::MakeRefPtr<SelectContentOverlayManager>(tempRoot);
    }
    deadRootManager->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    EXPECT_EQ(deadRootManager->GetSelectOverlayRoot(), nullptr);
    auto unmounted = FrameNode::CreateFrameNode(CHILD_TAG, TEST_SECOND_MOUNT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_NO_FATAL_FAILURE(deadRootManager->MountNodeToRoot(unmounted, false, NodeType::HANDLE));
    EXPECT_EQ(unmounted->GetParent(), nullptr);
}

/**
 * @tc.name: MountNodeToCallerGuards
 * @tc.desc: Test SelectContentOverlayManager caller mount guards and mouse variants.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, MountNodeToCallerGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Fresh and ownerless managers refuse to mount.
     */
    auto plainNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_NO_FATAL_FAILURE(freshManager->MountNodeToCaller(plainNode, false));
    EXPECT_EQ(plainNode->GetParent(), nullptr);
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    holder_->SetOwner(nullptr);
    EXPECT_NO_FATAL_FAILURE(manager_->MountNodeToCaller(plainNode, false));
    EXPECT_EQ(plainNode->GetParent(), nullptr);
    holder_->SetOwner(ownerNode_);

    /**
     * @tc.steps: step2. A stripped node stops before the property updates.
     */
    auto strippedNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_STRIPPED_NODE_ID, AceType::MakeRefPtr<Pattern>());
    strippedNode->layoutProperty_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(manager_->MountNodeToCaller(strippedNode, false));
    EXPECT_EQ(strippedNode->GetParent()->GetId(), TEST_OWNER_NODE_ID);

    /**
     * @tc.steps: step3. Mouse and plain nodes skip the select overlay show.
     */
    manager_->shareOverlayInfo_->isUsingMouse = true;
    EXPECT_NO_FATAL_FAILURE(manager_->MountNodeToCaller(plainNode, false));
    EXPECT_EQ(plainNode->GetParent()->GetId(), TEST_OWNER_NODE_ID);
    manager_->shareOverlayInfo_->isUsingMouse = false;
    EXPECT_NO_FATAL_FAILURE(manager_->MountNodeToCaller(plainNode, false));
    EXPECT_EQ(plainNode->GetParent()->GetId(), TEST_OWNER_NODE_ID);
}

/**
 * @tc.name: SlotAndNotifyGuards
 * @tc.desc: Test SelectContentOverlayManager slot lookup and notify guards.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, SlotAndNotifyGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A fresh manager resolves the slot at the beginning of the root children.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    const auto& children = root_->GetChildren();
    EXPECT_EQ(freshManager->FindSelectOverlaySlot(root_, children), children.begin());

    /**
     * @tc.steps: step2. Notify stops without a holder or a callback.
     */
    EXPECT_NO_FATAL_FAILURE(freshManager->NotifySelectOverlayShow(true));
    holder_->nullCallback_ = true;
    EXPECT_NO_FATAL_FAILURE(manager_->NotifySelectOverlayShow(false));
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step3. With a live callback the notify reaches the holder.
     */
    holder_->nullCallback_ = false;
    manager_->NotifySelectOverlayShow(true);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: CloseMenuShownVariants
 * @tc.desc: Test SelectContentOverlayManager close notify and callback guards.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CloseMenuShownVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A hidden menu overlay closes without the accessibility notify.
     */
    holder_->menuIsShow_ = false;
    ShowOverlayAndFlush();
    EXPECT_TRUE(manager_->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step2. Without a callback the close skips the owner notification.
     */
    manager_->SetHolder(holder_);
    holder_->nullCallback_ = true;
    ShowOverlayAndFlush();
    EXPECT_TRUE(manager_->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
    holder_->nullCallback_ = false;

    /**
     * @tc.steps: step3. A fresh manager clears its empty state safely.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_NO_FATAL_FAILURE(freshManager->ClearAllStatus());
    EXPECT_FALSE(freshManager->IsOpen());
}

/**
 * @tc.name: CloseAnimationVariants
 * @tc.desc: Test SelectContentOverlayManager animation close skips the mouse overlay path.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CloseAnimationVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A mouse overlay closes without the animation destroy path.
     */
    holder_->isUsingMouse_ = true;
    ShowOverlayAndFlush();
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_TRUE(manager_->Close(TEST_OWNER_NODE_ID, true, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step2. The animation destroy skips null and plain nodes.
     */
    auto plainNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_NO_FATAL_FAILURE(manager_->DestroySelectOverlayNodeWithAnimation(nullptr));
    EXPECT_NO_FATAL_FAILURE(manager_->DestroySelectOverlayNodeWithAnimation(plainNode));
    EXPECT_FALSE(manager_->IsOpen());
}

/**
 * @tc.name: CloseCurrentOperandVariants
 * @tc.desc: Test SelectContentOverlayManager close current checks the live overlay nodes.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, CloseCurrentOperandVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Resetting the menu node leaves the handle node to close.
     */
    ShowOverlayAndFlush();
    manager_->menuNode_.Reset();
    EXPECT_TRUE(manager_->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step2. Resetting the handle node leaves the menu node to close.
     */
    manager_->SetHolder(holder_);
    ShowOverlayAndFlush();
    manager_->handleNode_.Reset();
    EXPECT_TRUE(manager_->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_TWO_CALLS);

    /**
     * @tc.steps: step3. Resetting both nodes leaves nothing to close.
     */
    manager_->SetHolder(holder_);
    ShowOverlayAndFlush();
    manager_->menuNode_.Reset();
    manager_->handleNode_.Reset();
    EXPECT_FALSE(manager_->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: DestroyParentAndWrapperVariants
 * @tc.desc: Test SelectContentOverlayManager node destroy walks plain parents and wrappers.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, DestroyParentAndWrapperVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A plain parent keeps the destroy away from frame node fields.
     */
    auto plainParent = AceType::MakeRefPtr<PlainUINode>(CHILD_TAG, TEST_PLAIN_PARENT_NODE_ID);
    auto childNode = FrameNode::CreateFrameNode(CHILD_TAG, TEST_FRAME_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    plainParent->AddChild(childNode);
    EXPECT_NO_FATAL_FAILURE(manager_->DestroySelectOverlayNode(childNode));
    EXPECT_EQ(childNode->GetParent(), nullptr);

    /**
     * @tc.steps: step2. A plain frame node stops after the removal from the root.
     */
    auto plainFrame = FrameNode::CreateFrameNode(CHILD_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(plainFrame);
    EXPECT_NO_FATAL_FAILURE(manager_->DestroySelectOverlayNode(plainFrame));
    EXPECT_EQ(plainFrame->GetParent(), nullptr);

    /**
     * @tc.steps: step3. A menu wrapper node keeps its sub window state unchecked.
     */
    auto wrapperNode = FrameNode::CreateFrameNode(
        WRAPPER_TAG, TEST_WRAPPER_NODE_ID, AceType::MakeRefPtr<MenuWrapperPattern>(TEST_MENU_WRAPPER_TARGET_ID));
    root_->AddChild(wrapperNode);
    EXPECT_NO_FATAL_FAILURE(manager_->DestroySelectOverlayNode(wrapperNode));
    EXPECT_EQ(wrapperNode->GetParent(), nullptr);
}

/**
 * @tc.name: ToggleAndVisibilityGuards
 * @tc.desc: Test SelectContentOverlayManager option menu guards without live patterns.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, ToggleAndVisibilityGuards, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Fresh and callbackless managers report no visibility change.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_FALSE(freshManager->HandleMenuVisibilityChanged(true));
    holder_->nullCallback_ = true;
    EXPECT_FALSE(manager_->HandleMenuVisibilityChanged(true));
    holder_->nullCallback_ = false;

    /**
     * @tc.steps: step2. Fresh managers stop the option menu entry points early.
     */
    EXPECT_NO_FATAL_FAILURE(freshManager->ShowOptionMenu(false));
    EXPECT_NO_FATAL_FAILURE(freshManager->HideOptionMenu(false, false));
    EXPECT_NO_FATAL_FAILURE(freshManager->ToggleOptionMenu());

    /**
     * @tc.steps: step3. A plain menu pattern stops the toggle with a manual overlay info.
     */
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    auto plainMenu =
        FrameNode::CreateFrameNode(PLAIN_MENU_TAG, TEST_PLAIN_MENU_NODE_ID, AceType::MakeRefPtr<Pattern>());
    manager_->selectOverlayNode_ = plainMenu;
    EXPECT_NO_FATAL_FAILURE(manager_->ToggleOptionMenu());
    EXPECT_NO_FATAL_FAILURE(manager_->ShowOptionMenu(false));
    EXPECT_NO_FATAL_FAILURE(manager_->HideOptionMenu(false, false));
}

/**
 * @tc.name: QueryStateGuardVariants
 * @tc.desc: Test SelectContentOverlayManager state queries across manual overlay infos.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, QueryStateGuardVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A fresh manager reports every overlay state closed.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_FALSE(freshManager->IsMenuShow());
    EXPECT_FALSE(freshManager->IsSingleHandle());
    EXPECT_FALSE(freshManager->IsHandlesShow());
    EXPECT_FALSE(freshManager->IsHandleReverse());
    EXPECT_EQ(freshManager->GetShowMenuType(), OptionMenuType::NO_MENU);
    EXPECT_NO_FATAL_FAILURE(freshManager->UpdateIsSingleHandle(true));

    /**
     * @tc.steps: step2. A mounted menu node with a manual info drives every query.
     */
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    manager_->shareOverlayInfo_->enableHandleLevel = true;
    manager_->shareOverlayInfo_->menuInfo.menuIsShow = true;
    manager_->shareOverlayInfo_->isSingleHandle = true;
    manager_->shareOverlayInfo_->handleReverse = true;
    manager_->shareOverlayInfo_->menuInfo.menuType = OptionMenuType::TOUCH_MENU;
    auto mountedMenu =
        FrameNode::CreateFrameNode(PLAIN_MENU_TAG, TEST_PLAIN_MENU_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(mountedMenu);
    manager_->menuNode_ = mountedMenu;
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_TRUE(manager_->IsMenuShow());
    EXPECT_TRUE(manager_->IsSingleHandle());
    EXPECT_FALSE(manager_->IsHandlesShow());
    EXPECT_TRUE(manager_->IsHandleReverse());
    EXPECT_EQ(manager_->GetShowMenuType(), OptionMenuType::TOUCH_MENU);

    /**
     * @tc.steps: step3. The single handle flag flips and stops once closed.
     */
    manager_->UpdateIsSingleHandle(false);
    EXPECT_FALSE(manager_->IsSingleHandle());
    EXPECT_TRUE(manager_->IsHandlesShow());
    manager_->shareOverlayInfo_.reset();
    EXPECT_NO_FATAL_FAILURE(manager_->UpdateIsSingleHandle(true));
    EXPECT_FALSE(manager_->IsOpen());
}

/**
 * @tc.name: TouchInOverlayAreaChildVariants
 * @tc.desc: Test SelectContentOverlayManager touch area walk skips unusable children.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, TouchInOverlayAreaChildVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. A plain overlay node hosts plain and geometryless children.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    auto plainOverlay =
        FrameNode::CreateFrameNode(PLAIN_OVERLAY_TAG, TEST_PLAIN_OVERLAY_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(plainOverlay);
    manager_->selectOverlayNode_ = plainOverlay;
    plainOverlay->AddChild(AceType::MakeRefPtr<PlainUINode>(CHILD_TAG, TEST_PLAIN_UINODE_ID));
    auto frameChild = FrameNode::CreateFrameNode(CHILD_TAG, TEST_FRAME_CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameChild->geometryNode_ = nullptr;
    plainOverlay->AddChild(frameChild);
    PointF point(TEST_POINT_X, TEST_POINT_Y);

    /**
     * @tc.steps: step2. Plain and geometryless children never match the touch area.
     */
    EXPECT_FALSE(freshManager->IsTouchInSelectOverlayArea(point));
    EXPECT_FALSE(manager_->IsTouchInSelectOverlayArea(point));
}

/**
 * @tc.name: HoldSelectionCallbackVariants
 * @tc.desc: Test SelectContentOverlayManager hold selection guards without full callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, HoldSelectionCallbackVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Guards exit for fresh managers and callbackless holders.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    TouchEvent mouseDown;
    mouseDown.type = TouchType::DOWN;
    mouseDown.sourceType = SourceType::MOUSE;
    OffsetF rootOffset;
    EXPECT_NO_FATAL_FAILURE(freshManager->HandleGlobalEvent(mouseDown, rootOffset));
    holder_->nullCallback_ = true;
    EXPECT_NO_FATAL_FAILURE(manager_->HandleGlobalEvent(mouseDown, rootOffset));
    EXPECT_EQ(holder_->globalEventCount_, TEST_EXPECT_ZERO_CALL);
    holder_->nullCallback_ = false;
    PointF point(TEST_POINT_X, TEST_POINT_Y);

    /**
     * @tc.steps: step2. Incomplete hold infos stop the selection guard.
     */
    HoldSelectionInfo noCheckInfo;
    noCheckInfo.resetSelectionCallback = []() { g_holdResetCount++; };
    manager_->SetHoldSelectionCallback(TEST_HOLD_SELECTION_ID, noCheckInfo);
    EXPECT_NO_FATAL_FAILURE(manager_->HandleSelectionEvent(point, mouseDown));
    HoldSelectionInfo noResetInfo;
    noResetInfo.checkTouchInArea = [](const PointF&, bool) { return false; };
    manager_->SetHoldSelectionCallback(TEST_OTHER_HOLD_SELECTION_ID, noResetInfo);
    EXPECT_NO_FATAL_FAILURE(manager_->HandleSelectionEvent(point, mouseDown));

    /**
     * @tc.steps: step3. Rejected events and in-area touches keep the selection.
     */
    HoldSelectionInfo fullInfo;
    fullInfo.checkTouchInArea = [](const PointF&, bool) { return true; };
    fullInfo.resetSelectionCallback = []() { g_holdResetCount++; };
    manager_->SetHoldSelectionCallback(TEST_TEXT_SELECTION_HOLDER_ID, fullInfo);
    TouchEvent touchReject;
    touchReject.type = TouchType::DOWN;
    touchReject.sourceType = SourceType::TOUCH;
    EXPECT_NO_FATAL_FAILURE(manager_->HandleSelectionEvent(point, touchReject));
    EXPECT_NO_FATAL_FAILURE(manager_->HandleSelectionEvent(point, mouseDown));
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step4. Reset guards without hold info or reset callback.
     */
    HoldSelectionInfo resetlessInfo;
    resetlessInfo.checkTouchInArea = [](const PointF&, bool) { return false; };
    manager_->SetHoldSelectionCallback(TEST_HOLD_SELECTION_ID, resetlessInfo);
    EXPECT_NO_FATAL_FAILURE(manager_->ResetSelectionRect());
    EXPECT_NO_FATAL_FAILURE(manager_->RemoveHoldSelectionCallback(TEST_HOLD_SELECTION_ID));
    EXPECT_NO_FATAL_FAILURE(manager_->ResetSelectionRect());
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: ConvertPointPostEventVariants
 * @tc.desc: Test SelectContentOverlayManager point conversion resolves the post event root.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, ConvertPointPostEventVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Without a registered container the pass through falls back.
     */
    PointF point(TEST_POINT_X, TEST_POINT_Y);
    {
        ContainerScope scope(TEST_UNREGISTERED_INSTANCE_ID);
        EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(ownerNode_, point, true));
    }
    EXPECT_FLOAT_EQ(point.GetX(), TEST_POINT_X);
    EXPECT_FLOAT_EQ(point.GetY(), TEST_POINT_Y);

    /**
     * @tc.steps: step2. The post event manager target takes over as the root.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto savedPostEventManager = pipeline->postEventManager_;
    pipeline->postEventManager_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(ownerNode_, point, true));
    auto postManager = AceType::MakeRefPtr<PostEventManager>();
    postManager->targetNode_ = root_;
    pipeline->postEventManager_ = postManager;
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(ownerNode_, point, true));
    pipeline->postEventManager_ = savedPostEventManager;
    EXPECT_FLOAT_EQ(point.GetX(), TEST_POINT_X);

    /**
     * @tc.steps: step3. An expired root stops the conversion.
     */
    RefPtr<SelectContentOverlayManager> deadRootManager;
    {
        auto tempRoot =
            FrameNode::CreateFrameNode(ROOT_TAG, TEST_DEAD_OVERLAY_ROOT_NODE_ID, AceType::MakeRefPtr<Pattern>());
        deadRootManager = AceType::MakeRefPtr<SelectContentOverlayManager>(tempRoot);
    }
    EXPECT_NO_FATAL_FAILURE(deadRootManager->ConvertPointRelativeToNode(ownerNode_, point, false));
    EXPECT_FLOAT_EQ(point.GetY(), TEST_POINT_Y);
}

/**
 * @tc.name: ContainerModalOffsetVariants
 * @tc.desc: Test SelectContentOverlayManager container modal offset and rect reverts.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, ContainerModalOffsetVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. The internal update stops without a holder or the modal knob.
     */
    auto freshManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    SelectOverlayInfo freshInfo;
    EXPECT_NO_FATAL_FAILURE(freshManager->UpdateSelectOverlayInfoInternal(freshInfo));
    SelectOverlayInfo knobInfo;
    EXPECT_NO_FATAL_FAILURE(manager_->UpdateSelectOverlayInfoInternal(knobInfo));

    /**
     * @tc.steps: step2. With the modal knob on, the update converts the info in place.
     */
    holder_->enableContainerModal_ = true;
    SelectOverlayInfo modalInfo;
    EXPECT_NO_FATAL_FAILURE(manager_->UpdateSelectOverlayInfoInternal(modalInfo));
    holder_->enableContainerModal_ = false;
    EXPECT_FLOAT_EQ(modalInfo.containerModalOffset.GetX(), TEST_ZERO_OFFSET);
    EXPECT_FLOAT_EQ(modalInfo.containerModalOffset.GetY(), TEST_ZERO_OFFSET);

    /**
     * @tc.steps: step3. Rect reverts guard the shared info and the embed mode.
     */
    RectF rect(TEST_POINT_X, TEST_POINT_Y, TEST_FRAME_WIDTH, TEST_FRAME_HEIGHT);
    EXPECT_NO_FATAL_FAILURE(freshManager->RevertRectRelativeToRoot(rect));
    manager_->shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    manager_->shareOverlayInfo_->handleLevelMode = HandleLevelMode::EMBED;
    EXPECT_NO_FATAL_FAILURE(manager_->RevertRectRelativeToRoot(rect));
    manager_->shareOverlayInfo_->handleLevelMode = HandleLevelMode::OVERLAY;
    EXPECT_NO_FATAL_FAILURE(manager_->RevertRectRelativeToRoot(rect));
    EXPECT_FLOAT_EQ(rect.GetX(), TEST_POINT_X);
    manager_->shareOverlayInfo_.reset();
}

/**
 * @tc.name: ContainerModalRootLookupVariants
 * @tc.desc: Test SelectContentOverlayManager container modal root and handle touch guards.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerLifecycleTest, ContainerModalRootLookupVariants, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Dead and unattached roots stop the container modal lookup.
     */
    RefPtr<SelectContentOverlayManager> deadRootManager;
    {
        auto tempRoot =
            FrameNode::CreateFrameNode(ROOT_TAG, TEST_DEAD_OVERLAY_ROOT_NODE_ID, AceType::MakeRefPtr<Pattern>());
        deadRootManager = AceType::MakeRefPtr<SelectContentOverlayManager>(tempRoot);
    }
    EXPECT_EQ(deadRootManager->GetContainerModalRoot(), nullptr);
    auto unattachedRoot =
        FrameNode::CreateFrameNode(ROOT_TAG, TEST_UNATTACHED_ROOT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    auto unattachedManager = AceType::MakeRefPtr<SelectContentOverlayManager>(unattachedRoot);
    EXPECT_EQ(unattachedManager->GetContainerModalRoot(), nullptr);

    /**
     * @tc.steps: step2. An attached root with a plain modal child fails the pattern cast.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->windowModal_ = WindowModal::CONTAINER_MODAL;
    pipeline->rootNode_ = root_;
    root_->AttachContext(AceType::RawPtr(pipeline));
    auto attachedManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_EQ(attachedManager->GetContainerModalRoot(), nullptr);

    /**
     * @tc.steps: step3. A real modal pattern needs the overlay manager for off title owners.
     */
    root_->RemoveChild(ownerNode_);
    auto modalNode = FrameNode::CreateFrameNode(
        MODAL_NODE_TAG, TEST_CONTAINER_MODAL_NODE_ID, AceType::MakeRefPtr<ContainerModalPattern>());
    root_->AddChild(modalNode);
    auto savedOverlayManager = pipeline->overlayManager_;
    pipeline->overlayManager_ = nullptr;
    EXPECT_EQ(attachedManager->GetContainerModalRoot(), nullptr);
    EXPECT_EQ(manager_->GetContainerModalRoot(), nullptr);
    pipeline->overlayManager_ = savedOverlayManager;

    /**
     * @tc.steps: step4. Handle touch checks stop for missing nodes and holders.
     */
    auto bareManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    PointF point(TEST_POINT_X, TEST_POINT_Y);
    EXPECT_FALSE(bareManager->IsTouchAtHandle(point, point));
    auto plainHandle =
        FrameNode::CreateFrameNode(PLAIN_HANDLE_TAG, TEST_PLAIN_HANDLE_NODE_ID, AceType::MakeRefPtr<Pattern>());
    bareManager->handleNode_ = plainHandle;
    EXPECT_FALSE(bareManager->IsTouchAtHandle(point, point));
    bareManager->handleNode_ = SelectOverlayNode::CreateSelectOverlayNode(std::make_shared<SelectOverlayInfo>());
    EXPECT_FALSE(bareManager->IsTouchAtHandle(point, point));
}

} // namespace OHOS::Ace::NG
