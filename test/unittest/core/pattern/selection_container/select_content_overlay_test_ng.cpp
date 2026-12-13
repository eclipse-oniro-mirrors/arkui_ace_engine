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

#include "gtest/gtest.h"

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/rect_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/manager/select_content_overlay/select_content_overlay_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/event/mouse_event.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("root");
constexpr int32_t TEST_NODE_ID = 4321;
constexpr int32_t TEST_PLAIN_NODE_ID = 5321;
constexpr int32_t TEST_UNMATCHED_ID = 9999;
constexpr float TEST_RECT_X = 10.0f;
constexpr float TEST_RECT_Y = 20.0f;
constexpr float TEST_RECT_WIDTH = 100.0f;
constexpr float TEST_RECT_HEIGHT = 30.0f;
constexpr int32_t TEST_EXPECT_ONE_CALL = 1;
constexpr int32_t TEST_EXPECT_FOUR_CALLS = 4;
constexpr int32_t TEST_EXPECT_ZERO_CALL = 0;

// Callback whose strong reference is dropped as soon as registration finishes, so the
// weak reference captured by registered lambdas expires immediately.
class UnownedCallback : public SelectOverlayCallback {
    DECLARE_ACE_TYPE(UnownedCallback, SelectOverlayCallback);

public:
    UnownedCallback() = default;
    ~UnownedCallback() override = default;
    bool CheckTouchInHostNode(const PointF& touchPoint) override
    {
        return false;
    }
    bool IsRegisterTouchCallback() override
    {
        return true;
    }
    static int32_t aliveCount_;
};

int32_t UnownedCallback::aliveCount_ = 0;

// Holder whose callback side records every callback invocation, with configurable
// registration switches and overlay-info fields.
class RecordingOverlayHolder : public SelectOverlayHolder, public SelectOverlayCallback {
    DECLARE_ACE_TYPE(RecordingOverlayHolder, SelectOverlayHolder, SelectOverlayCallback);

public:
    enum class CallbackMode { SELF, NULLPTR, TEMPORARY };

    RecordingOverlayHolder() = default;
    ~RecordingOverlayHolder() override = default;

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
        if (callbackMode_ == CallbackMode::NULLPTR) {
            return nullptr;
        }
        if (callbackMode_ == CallbackMode::TEMPORARY) {
            return AceType::MakeRefPtr<UnownedCallback>();
        }
        return Claim(this);
    }

    void OnUpdateMenuInfo(SelectMenuInfo& menuInfo, SelectOverlayDirtyFlag dirtyFlag) override
    {
        menuInfo.menuIsShow = menuIsShow_;
    }

    void OnUpdateSelectOverlayInfo(SelectOverlayInfo& overlayInfo, int32_t requestCode) override
    {
        overlayInfo.enableHandleLevel = enableHandleLevel_;
        overlayInfo.handleLevelMode = holderHandleLevelMode_;
        overlayInfo.menuInfo.menuIsShow = menuIsShow_;
        overlayInfo.isUsingMouse = isUsingMouse_;
        overlayInfo.isSingleHandle = isSingleHandle_;
        overlayInfo.recreateOverlay = recreateOverlay_;
    }

    void OnHandleLevelModeChanged(HandleLevelMode mode) override
    {
        levelChangedCount_++;
    }

    bool CheckSwitchToMode(HandleLevelMode mode) override
    {
        return allowSwitchMode_;
    }

    bool CheckRestartHiddenHandleTask(int32_t requestCode) override
    {
        return restartHiddenHandleTask_;
    }

    bool IsRegisterHandleCallback() override
    {
        return registerHandleCallback_;
    }

    bool IsRegisterTouchCallback() override
    {
        return registerTouchCallback_;
    }

    bool CheckTouchInHostNode(const PointF& touchPoint) override
    {
        return false;
    }

    void OnHandleMoveStart(const GestureEvent& event, bool isFirst) override
    {
        handleMoveStartCount_++;
    }

    void OnHandleMove(const RectF& rect, bool isFirst) override
    {
        handleMoveCount_++;
        lastHandledRect_ = rect;
    }

    void OnHandleMoveDone(const RectF& rect, bool isFirst) override
    {
        handleMoveDoneCount_++;
        lastHandledRect_ = rect;
    }

    void OnHandleReverse(bool isReverse) override
    {
        handleReverseCount_++;
    }

    void OnHandleIsHidden() override
    {
        handleIsHiddenCount_++;
    }

    void OnOverlayTouchDown(const TouchEventInfo& event) override
    {
        touchDownCount_++;
    }

    void OnOverlayTouchUp(const TouchEventInfo& event) override
    {
        touchUpCount_++;
    }

    void OnOverlayTouchMove(const TouchEventInfo& event) override
    {
        touchMoveCount_++;
    }

    void OnOverlayClick(const GestureEvent& event, bool isClickCaret) override
    {
        overlayClickCount_++;
    }

    void OnHandleMouseEvent(const MouseInfo& event) override
    {
        mouseEventCount_++;
    }

    void OnMenuItemAction(OptionMenuActionId id, OptionMenuType type) override
    {
        menuItemActionCount_++;
        lastActionId_ = id;
    }

    void OnMenuItemAction(OptionMenuActionId id, OptionMenuType type, const std::string& labelInfo) override
    {
        menuItemActionWithLabelCount_++;
        lastLabelInfo_ = labelInfo;
    }

    void OnCloseOverlay(OptionMenuType menuType, CloseReason reason, RefPtr<OverlayInfo> info) override
    {
        closeOverlayCount_++;
        lastCloseReason_ = reason;
    }

    CallbackMode callbackMode_ = CallbackMode::SELF;
    bool menuIsShow_ = true;
    bool isUsingMouse_ = false;
    bool isSingleHandle_ = false;
    bool recreateOverlay_ = false;
    bool enableHandleLevel_ = true;
    bool allowSwitchMode_ = true;
    bool restartHiddenHandleTask_ = false;
    bool registerHandleCallback_ = true;
    bool registerTouchCallback_ = true;
    HandleLevelMode holderHandleLevelMode_ = HandleLevelMode::OVERLAY;
    int32_t levelChangedCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleMoveStartCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleMoveCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleMoveDoneCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleReverseCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t handleIsHiddenCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t touchDownCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t touchUpCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t touchMoveCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t overlayClickCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t mouseEventCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t menuItemActionCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t menuItemActionWithLabelCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t closeOverlayCount_ = TEST_EXPECT_ZERO_CALL;
    OptionMenuActionId lastActionId_ = OptionMenuActionId::COPY;
    CloseReason lastCloseReason_ = CloseReason::CLOSE_REASON_NORMAL;
    std::string lastLabelInfo_;
    RectF lastHandledRect_;

private:
    RefPtr<FrameNode> owner_;
};

} // namespace

class SelectContentOverlayManagerTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    RefPtr<FrameNode> root_;
    RefPtr<RecordingOverlayHolder> holder_;
    RefPtr<SelectContentOverlayManager> manager_;
};

void SelectContentOverlayManagerTest::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectContentOverlayManagerTest::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SelectContentOverlayManagerTest::SetUp()
{
    root_ = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>(), true);
    holder_ = AceType::MakeRefPtr<RecordingOverlayHolder>();
    holder_->SetOwner(root_);
    manager_ = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    manager_->SetHolder(holder_);
}

void SelectContentOverlayManagerTest::TearDown()
{
    root_ = nullptr;
    holder_ = nullptr;
    manager_ = nullptr;
}

/**
 * @tc.name: ShowWithHolderWithoutCallback
 * @tc.desc: Test SelectContentOverlayManager::Show with holder whose callback is null.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, ShowWithHolderWithoutCallback, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with a holder that provides no callback.
     */
    auto plainNode = AceType::MakeRefPtr<FrameNode>("plain", TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>(), true);
    auto plainHolder = AceType::MakeRefPtr<RecordingOverlayHolder>();
    plainHolder->SetOwner(plainNode);
    plainHolder->callbackMode_ = RecordingOverlayHolder::CallbackMode::NULLPTR;
    manager_->SetHolder(plainHolder);
    manager_->Show(false, 0);

    /**
     * @tc.expected: no handle/touch callback is registered and menu callbacks are empty.
     */
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    EXPECT_FALSE(info->onHandleMoveStart);
    EXPECT_FALSE(info->onTouchDown);
    EXPECT_FALSE(info->menuCallback.onCopy);
    EXPECT_FALSE(info->menuCallback.onAIMenuOption);
}

/**
 * @tc.name: RegisterHandleAndTouchCallbacksDisabled
 * @tc.desc: Test SelectContentOverlayManager::RegisterHandleCallback and RegisterTouchCallback disabled.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, RegisterHandleAndTouchCallbacksDisabled, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with both registration switches disabled.
     */
    holder_->registerHandleCallback_ = false;
    holder_->registerTouchCallback_ = false;
    manager_->Show(false, 0);

    /**
     * @tc.expected: callbacks are not registered.
     */
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    EXPECT_FALSE(info->onHandleMoveStart);
    EXPECT_FALSE(info->onTouchDown);
}

/**
 * @tc.name: InvokeRegisteredHandleCallbacks
 * @tc.desc: Test invoking registered handle callbacks reaches holder callback side.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, InvokeRegisteredHandleCallbacks, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and invoke every registered handle callback.
     */
    manager_->Show(false, 0);
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    GestureEvent gestureEvent;
    RectF handleRect(TEST_RECT_X, TEST_RECT_Y, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    info->onHandleMoveStart(gestureEvent, true);
    info->onHandleMove(handleRect, true);
    info->onHandleMoveDone(handleRect, false);
    info->onHandleReverse(true);
    info->onHandleIsHidden();

    /**
     * @tc.expected: each callback is delivered exactly once.
     */
    EXPECT_EQ(holder_->handleMoveStartCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleMoveCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleMoveDoneCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleReverseCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleIsHiddenCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: InvokeHandleMoveWhenManagerExpired
 * @tc.desc: Test onHandleMove/onHandleMoveDone skip rect revert when manager expired.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, InvokeHandleMoveWhenManagerExpired, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show, keep lambdas, then release the manager.
     */
    manager_->Show(false, 0);
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    auto onHandleMove = info->onHandleMove;
    auto onHandleMoveDone = info->onHandleMoveDone;
    manager_ = nullptr;

    /**
     * @tc.steps: step2. Invoke the kept lambdas after the manager is gone.
     */
    RectF handleRect(TEST_RECT_X, TEST_RECT_Y, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    onHandleMove(handleRect, true);
    onHandleMoveDone(handleRect, false);

    /**
     * @tc.expected: callbacks still reach holder and keep the original rect.
     */
    EXPECT_EQ(holder_->handleMoveCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleMoveDoneCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->lastHandledRect_.ToString(), handleRect.ToString());
}

/**
 * @tc.name: InvokeHandleCallbacksWhenCallbackExpired
 * @tc.desc: Test handle callbacks return early when callback weak reference expired.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, InvokeHandleCallbacksWhenCallbackExpired, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with a temporary callback whose strong reference is released.
     */
    holder_->callbackMode_ = RecordingOverlayHolder::CallbackMode::TEMPORARY;
    manager_->Show(false, 0);
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    ASSERT_EQ(UnownedCallback::aliveCount_, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step2. Invoke every registered handle callback with an expired callback.
     */
    GestureEvent gestureEvent;
    RectF handleRect(TEST_RECT_X, TEST_RECT_Y, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    info->onHandleMoveStart(gestureEvent, true);
    info->onHandleMove(handleRect, true);
    info->onHandleMoveDone(handleRect, false);
    info->onHandleReverse(true);
    info->onHandleIsHidden();

    /**
     * @tc.expected: callbacks return early and the temporary callback stays released.
     */
    EXPECT_EQ(UnownedCallback::aliveCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: InvokeRegisteredTouchCallbacks
 * @tc.desc: Test invoking registered touch callbacks reaches holder callback side.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, InvokeRegisteredTouchCallbacks, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and invoke every registered touch callback.
     */
    manager_->Show(false, 0);
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    TouchEventInfo touchEvent("");
    GestureEvent gestureEvent;
    MouseInfo mouseEvent;
    info->onTouchDown(touchEvent);
    info->onTouchUp(touchEvent);
    info->onTouchMove(touchEvent);
    info->onClick(gestureEvent, false);
    info->onMouseEvent(mouseEvent);

    /**
     * @tc.expected: each callback is delivered exactly once.
     */
    EXPECT_EQ(holder_->touchDownCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->touchUpCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->touchMoveCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->overlayClickCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->mouseEventCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: InvokeTouchCallbacksWhenCallbackExpired
 * @tc.desc: Test touch callbacks return early when callback weak reference expired.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, InvokeTouchCallbacksWhenCallbackExpired, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with a temporary callback whose strong reference is released.
     */
    holder_->callbackMode_ = RecordingOverlayHolder::CallbackMode::TEMPORARY;
    manager_->Show(false, 0);
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    ASSERT_EQ(UnownedCallback::aliveCount_, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step2. Invoke every registered touch callback with an expired callback.
     */
    TouchEventInfo touchEvent("");
    GestureEvent gestureEvent;
    MouseInfo mouseEvent;
    info->onTouchDown(touchEvent);
    info->onTouchUp(touchEvent);
    info->onTouchMove(touchEvent);
    info->onClick(gestureEvent, false);
    info->onMouseEvent(mouseEvent);

    /**
     * @tc.expected: callbacks return early and the temporary callback stays released.
     */
    EXPECT_EQ(UnownedCallback::aliveCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: InvokeMenuCallbacks
 * @tc.desc: Test invoking menu callbacks reaches holder OnMenuItemAction.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, InvokeMenuCallbacks, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and invoke several menu callbacks including the one with label.
     */
    manager_->Show(false, 0);
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    info->menuCallback.onCopy();
    info->menuCallback.onPaste();
    info->menuCallback.onCut();
    info->menuCallback.onTranslate();
    const std::string labelInfo("menuLabel");
    info->menuCallback.onAIMenuOption(labelInfo);

    /**
     * @tc.expected: actions are delivered with the matching action ids.
     */
    EXPECT_EQ(holder_->menuItemActionCount_, TEST_EXPECT_FOUR_CALLS);
    EXPECT_EQ(holder_->menuItemActionWithLabelCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->lastActionId_, OptionMenuActionId::TRANSLATE);
    EXPECT_EQ(holder_->lastLabelInfo_, labelInfo);
}

/**
 * @tc.name: InvokeMenuCallbacksWhenCallbackExpired
 * @tc.desc: Test menu callbacks return early when callback weak reference expired.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, InvokeMenuCallbacksWhenCallbackExpired, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with a temporary callback whose strong reference is released.
     */
    holder_->callbackMode_ = RecordingOverlayHolder::CallbackMode::TEMPORARY;
    manager_->Show(false, 0);
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    ASSERT_EQ(UnownedCallback::aliveCount_, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step2. Invoke menu callbacks with an expired callback.
     */
    info->menuCallback.onCopy();
    info->menuCallback.onPaste();
    info->menuCallback.onCut();
    const std::string labelInfo("menuLabel");
    info->menuCallback.onAIMenuOption(labelInfo);

    /**
     * @tc.expected: callbacks return early and the temporary callback stays released.
     */
    EXPECT_EQ(UnownedCallback::aliveCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: ShowWithMouseMenuHidden
 * @tc.desc: Test SelectContentOverlayManager::Show returns early for hidden mouse menu.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, ShowWithMouseMenuHidden, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with menu hidden while using mouse.
     */
    holder_->menuIsShow_ = false;
    holder_->isUsingMouse_ = true;
    manager_->Show(false, 0);

    /**
     * @tc.expected: no overlay info is created because show returns early.
     */
    auto info = manager_->GetSelectOverlayInfo();
    EXPECT_FALSE(info.has_value());
}

/**
 * @tc.name: ShowWithLegacyCloseCallback
 * @tc.desc: Test SelectContentOverlayManager::Show invokes legacy close callback.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, ShowWithLegacyCloseCallback, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register a legacy close callback and show.
     */
    int32_t closeCallbackCount = TEST_EXPECT_ZERO_CALL;
    LegacyManagerCallbacks callbacks;
    callbacks.closeCallback = [&closeCallbackCount](bool animation, bool closeOthers) {
        closeCallbackCount++;
    };
    manager_->SetLegacyManagerBridge(callbacks);
    manager_->Show(false, 0);

    /**
     * @tc.expected: the legacy close callback is invoked once during show.
     */
    EXPECT_EQ(closeCallbackCount, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: ShowRecreateOverlayWhenRequested
 * @tc.desc: Test SelectContentOverlayManager::Show recreates overlay when requested.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, ShowRecreateOverlayWhenRequested, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show once, then show again with recreate requested.
     */
    manager_->Show(false, 0);
    ASSERT_TRUE(manager_->IsOpen());
    holder_->recreateOverlay_ = true;
    manager_->Show(false, 0);

    /**
     * @tc.expected: the previous overlay is closed for recreate and a new one is opened.
     */
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->lastCloseReason_, CloseReason::CLOSE_REASON_BY_RECREATE);
    EXPECT_TRUE(manager_->IsOpen());
}

/**
 * @tc.name: ShowUpdateExistOverlayWhenSingleHandle
 * @tc.desc: Test SelectContentOverlayManager::Show updates existing overlay for single handle.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, ShowUpdateExistOverlayWhenSingleHandle, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show once, then show again as single-handle overlay.
     */
    manager_->Show(false, 0);
    ASSERT_TRUE(manager_->IsOpen());
    holder_->isSingleHandle_ = true;
    holder_->restartHiddenHandleTask_ = true;
    manager_->Show(false, 0);

    /**
     * @tc.expected: existing overlay is updated in place without closing.
     */
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ZERO_CALL);
    EXPECT_TRUE(manager_->IsOpen());
}

/**
 * @tc.name: SwitchToHandleModeBeforeShow
 * @tc.desc: Test SelectContentOverlayManager::SwitchToHandleMode returns before show.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, SwitchToHandleModeBeforeShow, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Switch handle mode before any overlay is shown.
     */
    manager_->SwitchToHandleMode(HandleLevelMode::OVERLAY);

    /**
     * @tc.expected: switch returns early because overlay info is missing.
     */
    EXPECT_EQ(holder_->levelChangedCount_, TEST_EXPECT_ZERO_CALL);
    EXPECT_FALSE(manager_->IsOpen());
}

/**
 * @tc.name: SwitchToHandleModeSameMode
 * @tc.desc: Test SelectContentOverlayManager::SwitchToHandleMode ignores same mode.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, SwitchToHandleModeSameMode, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with overlay mode, then switch to the same mode.
     */
    manager_->Show(false, 0);
    manager_->SwitchToHandleMode(HandleLevelMode::OVERLAY);

    /**
     * @tc.expected: switch returns early because mode is unchanged.
     */
    EXPECT_EQ(holder_->levelChangedCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: SwitchToHandleModeRejectedWithoutForce
 * @tc.desc: Test SelectContentOverlayManager::SwitchToHandleMode rejected by holder check.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, SwitchToHandleModeRejectedWithoutForce, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show, then switch with force off while the holder rejects it.
     */
    manager_->Show(false, 0);
    holder_->allowSwitchMode_ = false;
    manager_->SwitchToHandleMode(HandleLevelMode::EMBED, false);

    /**
     * @tc.expected: switch returns early without notifying the holder.
     */
    EXPECT_EQ(holder_->levelChangedCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: SwitchToHandleModeWithoutHolderCallback
 * @tc.desc: Test SelectContentOverlayManager::SwitchToHandleMode skips holder callback.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, SwitchToHandleModeWithoutHolderCallback, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show, rebind a callback-less holder, then switch mode.
     */
    manager_->Show(false, 0);
    auto plainNode = AceType::MakeRefPtr<FrameNode>("plain", TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>(), true);
    auto plainHolder = AceType::MakeRefPtr<RecordingOverlayHolder>();
    plainHolder->SetOwner(plainNode);
    plainHolder->callbackMode_ = RecordingOverlayHolder::CallbackMode::NULLPTR;
    plainHolder->enableHandleLevel_ = true;
    manager_->SetHolder(plainHolder);
    manager_->SwitchToHandleMode(HandleLevelMode::EMBED);

    /**
     * @tc.expected: mode switch proceeds without notifying any holder callback.
     */
    EXPECT_EQ(holder_->levelChangedCount_, TEST_EXPECT_ZERO_CALL);
    EXPECT_EQ(plainHolder->levelChangedCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: CloseWithMismatchedOwnerId
 * @tc.desc: Test SelectContentOverlayManager::Close returns false for mismatched id.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, CloseWithMismatchedOwnerId, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show, then close with an id that does not match the owner.
     */
    manager_->Show(false, 0);
    ASSERT_TRUE(manager_->IsOpen());

    /**
     * @tc.expected: close returns false and the overlay stays open.
     */
    EXPECT_FALSE(manager_->CloseInternal(TEST_UNMATCHED_ID, false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_TRUE(manager_->IsOpen());
}

/**
 * @tc.name: CloseBeforeShow
 * @tc.desc: Test SelectContentOverlayManager::Close returns false before show.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, CloseBeforeShow, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Close the owner id without showing any overlay.
     */
    EXPECT_FALSE(manager_->CloseInternal(TEST_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL));

    /**
     * @tc.expected: close returns false and no callback is notified.
     */
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: CloseCurrentWithoutOpenOverlay
 * @tc.desc: Test SelectContentOverlayManager::CloseCurrent returns false without overlay.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, CloseCurrentWithoutOpenOverlay, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Close the current overlay before anything is shown.
     */
    EXPECT_FALSE(manager_->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));

    /**
     * @tc.expected: close returns false and no callback is notified.
     */
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: CloseWithOverlayIdWhenNotOpen
 * @tc.desc: Test SelectContentOverlayManager::CloseWithOverlayId returns when not open.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, CloseWithOverlayIdWhenNotOpen, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Close by overlay id before any overlay is shown.
     */
    manager_->CloseWithOverlayId(TEST_NODE_ID, CloseReason::CLOSE_REASON_NORMAL, false);

    /**
     * @tc.expected: close returns early and no callback is notified.
     */
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: CloseWithOverlayIdOfMenuNode
 * @tc.desc: Test SelectContentOverlayManager::CloseWithOverlayId closes by menu node id.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, CloseWithOverlayIdOfMenuNode, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show an overlay, then close it by the menu node id.
     */
    manager_->Show(false, 0);
    ASSERT_TRUE(manager_->IsOpen());
    auto menuNode = manager_->menuNode_.Upgrade();
    ASSERT_NE(menuNode, nullptr);
    manager_->CloseWithOverlayId(menuNode->GetId(), CloseReason::CLOSE_REASON_NORMAL, false);

    /**
     * @tc.expected: the overlay is closed and the holder callback is notified once.
     */
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: CloseOpenedOverlayWithAnimation
 * @tc.desc: Test SelectContentOverlayManager::Close destroys shown overlay with animation.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerTest, CloseOpenedOverlayWithAnimation, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show an overlay, then close it with animation.
     */
    manager_->Show(false, 0);
    ASSERT_TRUE(manager_->IsOpen());
    EXPECT_TRUE(manager_->CloseInternal(TEST_NODE_ID, true, CloseReason::CLOSE_REASON_NORMAL));

    /**
     * @tc.expected: the holder callback is notified once with the close reason.
     */
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->lastCloseReason_, CloseReason::CLOSE_REASON_NORMAL);
}
} // namespace OHOS::Ace::NG
