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
#include <string>

#include "gtest/gtest.h"

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/point_t.h"
#include "base/geometry/ng/rect_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/common/ace_engine.h"
#include "core/common/container.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/select_content_overlay/select_content_overlay_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/event/mouse_event.h"
#include "core/event/touch_event.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("selectOverlayRoot");
const std::string WRAPPER_TAG("selectOverlayWrapper");
const std::string OWNER_TAG("selectOverlayOwner");
const std::string PLAIN_TAG("selectOverlayPlain");
const std::string MOUNT_TAG("selectOverlayMount");
constexpr int32_t TEST_ROOT_NODE_ID = 6201;
constexpr int32_t TEST_WRAPPER_NODE_ID = 6202;
constexpr int32_t TEST_OWNER_NODE_ID = 6203;
constexpr int32_t TEST_PLAIN_NODE_ID = 6204;
constexpr int32_t TEST_MOUNT_NODE_ID_FIRST = 6205;
constexpr int32_t TEST_MOUNT_NODE_ID_SECOND = 6206;
constexpr int32_t TEST_PASTE_ROW_NODE_ID = 6207;
constexpr int32_t TEST_PASTE_BUTTON_NODE_ID = 6208;
constexpr int32_t TEST_RELATIVE_NODE_ID = 6209;
constexpr int32_t TEST_HOLD_ID_FIRST = 6210;
constexpr int32_t TEST_HOLD_ID_SECOND = 6211;
constexpr int32_t TEST_HOLD_ID_THIRD = 6212;
constexpr int32_t TEST_UNKNOWN_OWNER_ID = 6213;
constexpr int32_t TEST_SPECIAL_NODE_ID_KEYBOARD = 6214;
constexpr int32_t TEST_SPECIAL_NODE_ID_MAGNIFIER = 6215;
constexpr int32_t TEST_REQUEST_CODE = 0;
constexpr int32_t TEST_EXPECT_ONE_CALL = 1;
constexpr int32_t TEST_EXPECT_TWO_CALLS = 2;
constexpr int32_t TEST_EXPECT_THREE_CALLS = 3;
constexpr int32_t TEST_EXPECT_FOUR_CALLS = 4;
constexpr int32_t TEST_EXPECT_ELEVEN_CALLS = 11;
constexpr int32_t TEST_EXPECT_ZERO_CALL = 0;
constexpr float TEST_POINT_X = 10.0f;
constexpr float TEST_POINT_Y = 20.0f;
constexpr float TEST_POINT_FAR_X = 500.0f;
constexpr float TEST_POINT_FAR_Y = 500.0f;
constexpr float TEST_ROOT_OFFSET_X = 5.0f;
constexpr float TEST_ROOT_OFFSET_Y = 5.0f;
constexpr float TEST_TOUCH_X = 15.0f;
constexpr float TEST_TOUCH_Y = 25.0f;
constexpr float TEST_RECT_LEFT = 10.0f;
constexpr float TEST_RECT_TOP = 20.0f;
constexpr float TEST_RECT_WIDTH = 100.0f;
constexpr float TEST_RECT_HEIGHT = 30.0f;
constexpr float TEST_HANDLE_WIDTH = 8.0f;
constexpr float TEST_HANDLE_HEIGHT = 24.0f;
constexpr float TEST_GEOMETRY_ZERO = 0.0f;
const std::string TEST_SELECTED_TEXT("selectedText");

// Counters shared with hold-selection lambdas; reset by the fixture before each case.
int32_t g_holdResetCount = TEST_EXPECT_ZERO_CALL;
int32_t g_holdCheckCount = TEST_EXPECT_ZERO_CALL;
bool g_holdTouchInAreaResult = false;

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
};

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
        menuInfo.menuType = menuType_;
    }

    void OnUpdateSelectOverlayInfo(SelectOverlayInfo& overlayInfo, int32_t requestCode) override
    {
        overlayInfo.enableHandleLevel = enableHandleLevel_;
        overlayInfo.handleLevelMode = holderHandleLevelMode_;
        overlayInfo.menuInfo.menuIsShow = menuIsShow_;
        overlayInfo.menuInfo.menuType = menuType_;
        overlayInfo.isUsingMouse = isUsingMouse_;
        overlayInfo.isSingleHandle = isSingleHandle_;
        overlayInfo.recreateOverlay = recreateOverlay_;
        if (useMenuBuilder_) {
            overlayInfo.menuInfo.menuBuilder = []() {};
        }
    }

    void OnHandleLevelModeChanged(HandleLevelMode mode) override
    {
        levelChangedCount_++;
    }

    void OnHandleMarkInfoChange(std::shared_ptr<SelectOverlayInfo> info, SelectOverlayDirtyFlag flag) override
    {
        markInfoCount_++;
    }

    void OnHandleExistOverlay(SelectOverlayInfo info, int32_t requestCode) override
    {
        existOverlayCount_++;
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
        return hostNodeEnableSubWindowMenu_;
    }

    void IsAIMenuOptionChanged(SelectMenuInfo& menuInfo) override
    {
        menuInfo.isShowAIMenuOptionChanged = aiOptionChanged_;
        menuInfo.aiMenuOptionType = aiOptionType_;
        menuInfo.isAskCeliaEnabled = askCeliaEnabled_;
    }

    std::optional<SelectHandleInfo> GetFirstHandleInfo() override
    {
        return MakeHandleInfo(firstHandleEnabled_);
    }

    std::optional<SelectHandleInfo> GetSecondHandleInfo() override
    {
        return MakeHandleInfo(secondHandleEnabled_);
    }

    std::optional<RectF> GetAncestorNodeViewPort() override
    {
        return viewPortEnabled_ ? std::optional<RectF>(viewPortRect_) : std::nullopt;
    }

    RectF GetSelectArea() override
    {
        return selectArea_;
    }

    std::string GetSelectedText() override
    {
        return selectedText_;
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
    }

    void OnMenuItemAction(OptionMenuActionId id, OptionMenuType type, const std::string& labelInfo) override
    {
        menuItemActionWithLabelCount_++;
        lastLabelInfo_ = labelInfo;
    }

    void OnCloseOverlay(OptionMenuType menuType, CloseReason reason, RefPtr<OverlayInfo> info) override
    {
        closeOverlayCount_++;
    }

    void OnAfterSelectOverlayShow(bool isCreated) override
    {
        afterShowCount_++;
    }

    bool OnHandleBeforeMenuVisibiltyChanged(bool isVisible) override
    {
        beforeMenuVisibilityCount_++;
        return beforeMenuVisibilityReturn_;
    }

    void OnHandleGlobalEvent(const PointF& touchPoint, const PointF& localPoint, const TouchEvent& event) override
    {
        globalEventCount_++;
    }

    static std::optional<SelectHandleInfo> MakeHandleInfo(bool enabled)
    {
        if (!enabled) {
            return std::nullopt;
        }
        SelectHandleInfo info;
        info.paintRect = RectF(TEST_RECT_LEFT, TEST_RECT_TOP, TEST_HANDLE_WIDTH, TEST_HANDLE_HEIGHT);
        return info;
    }

    CallbackMode callbackMode_ = CallbackMode::SELF;
    bool menuIsShow_ = true;
    bool isUsingMouse_ = false;
    bool isSingleHandle_ = false;
    bool recreateOverlay_ = false;
    bool useMenuBuilder_ = false;
    bool enableHandleLevel_ = true;
    bool allowSwitchMode_ = true;
    bool restartHiddenHandleTask_ = false;
    bool registerHandleCallback_ = true;
    bool registerTouchCallback_ = true;
    bool enableContainerModal_ = false;
    bool stopBackPress_ = false;
    bool hostNodeEnableSubWindowMenu_ = true;
    bool firstHandleEnabled_ = false;
    bool secondHandleEnabled_ = false;
    bool viewPortEnabled_ = false;
    bool aiOptionChanged_ = false;
    bool askCeliaEnabled_ = false;
    TextDataDetectType aiOptionType_ = TextDataDetectType::INVALID;
    bool beforeMenuVisibilityReturn_ = false;
    OptionMenuType menuType_ = OptionMenuType::NO_MENU;
    HandleLevelMode holderHandleLevelMode_ = HandleLevelMode::OVERLAY;
    RectF selectArea_ = RectF(TEST_RECT_LEFT, TEST_RECT_TOP, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    RectF viewPortRect_ = RectF(TEST_RECT_LEFT, TEST_RECT_TOP, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    std::string selectedText_ = TEST_SELECTED_TEXT;
    int32_t levelChangedCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t markInfoCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t existOverlayCount_ = TEST_EXPECT_ZERO_CALL;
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
    int32_t afterShowCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t beforeMenuVisibilityCount_ = TEST_EXPECT_ZERO_CALL;
    int32_t globalEventCount_ = TEST_EXPECT_ZERO_CALL;
    std::string lastLabelInfo_;
    RectF lastHandledRect_;

private:
    RefPtr<FrameNode> owner_;
};
} // namespace

class SelectContentOverlayManagerStateTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    RefPtr<FrameNode> root_;
    RefPtr<FrameNode> wrapperNode_;
    RefPtr<FrameNode> ownerNode_;
    RefPtr<RecordingOverlayHolder> holder_;
    RefPtr<SelectContentOverlayManager> manager_;
};

void SelectContentOverlayManagerStateTest::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    // Register the mock container so Container::Current() resolves it and every posted
    // overlay task runs synchronously through MockTaskExecutor.
    AceEngine::Get().AddContainer(Container::CurrentId(), MockContainer::Current());
}

void SelectContentOverlayManagerStateTest::TearDownTestSuite()
{
    AceEngine::Get().RemoveContainer(Container::CurrentId());
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SelectContentOverlayManagerStateTest::SetUp()
{
    g_holdResetCount = TEST_EXPECT_ZERO_CALL;
    g_holdCheckCount = TEST_EXPECT_ZERO_CALL;
    g_holdTouchInAreaResult = false;

    root_ = FrameNode::CreateFrameNode(ROOT_TAG, TEST_ROOT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    wrapperNode_ = FrameNode::CreateFrameNode(WRAPPER_TAG, TEST_WRAPPER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(wrapperNode_);
    ownerNode_ = FrameNode::CreateFrameNode(OWNER_TAG, TEST_OWNER_NODE_ID, AceType::MakeRefPtr<Pattern>());
    wrapperNode_->AddChild(ownerNode_);
    holder_ = AceType::MakeRefPtr<RecordingOverlayHolder>();
    holder_->SetOwner(ownerNode_);
    manager_ = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    manager_->SetHolder(holder_);
}

void SelectContentOverlayManagerStateTest::TearDown()
{
    root_ = nullptr;
    wrapperNode_ = nullptr;
    ownerNode_ = nullptr;
    holder_ = nullptr;
    manager_ = nullptr;
}

/**
 * @tc.name: ShowMountsHandleLevelOverlayAndQueries
 * @tc.desc: Test SelectContentOverlayManager::Show handle level overlay mount and query branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, ShowMountsHandleLevelOverlayAndQueries, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show the handle level overlay through the default holder.
     */
    manager_->Show(false, TEST_REQUEST_CODE);

    /**
     * @tc.expected: the overlay is mounted and every state query reflects the open overlay.
     */
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_FALSE(manager_->IsCreating());
    EXPECT_TRUE(manager_->IsMenuShow());
    EXPECT_FALSE(manager_->IsSingleHandle());
    EXPECT_TRUE(manager_->IsHandlesShow());
    EXPECT_FALSE(manager_->IsHandleReverse());
    EXPECT_EQ(manager_->GetShowMenuType(), OptionMenuType::NO_MENU);
    EXPECT_NE(manager_->GetSelectOverlayNode(), nullptr);
    EXPECT_NE(manager_->GetHandleOverlayNode(), nullptr);
    EXPECT_NE(manager_->GetMenuPattern(), nullptr);
    EXPECT_NE(manager_->GetHandlePattern(), nullptr);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: MenuAndHandleTaskControlsAfterShow
 * @tc.desc: Test SelectContentOverlayManager menu and handle task control branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, MenuAndHandleTaskControlsAfterShow, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show once, then drive every menu and handle task control.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_NO_FATAL_FAILURE(manager_->ShowOptionMenu(false));
    EXPECT_NO_FATAL_FAILURE(manager_->HideOptionMenu(false, false));
    EXPECT_NO_FATAL_FAILURE(manager_->ToggleOptionMenu());
    EXPECT_NO_FATAL_FAILURE(manager_->DisableMenu());
    EXPECT_NO_FATAL_FAILURE(manager_->EnableMenu());
    EXPECT_NO_FATAL_FAILURE(manager_->HideHandle());
    EXPECT_NO_FATAL_FAILURE(manager_->RestartHiddenHandleTask(true));
    EXPECT_NO_FATAL_FAILURE(manager_->CancelHiddenHandleTask());
    EXPECT_NO_FATAL_FAILURE(manager_->SetHandleCircleIsShow(true, true));
    EXPECT_NO_FATAL_FAILURE(manager_->SetIsHandleLineShow(true));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkHandleDirtyNode(PROPERTY_UPDATE_MEASURE));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkSelectOverlayDirty(PROPERTY_UPDATE_MEASURE));
    EXPECT_NO_FATAL_FAILURE(manager_->NotifyUpdateToolBar(true, false));
    EXPECT_NO_FATAL_FAILURE(manager_->UpdateIsSingleHandle(true));
    EXPECT_NO_FATAL_FAILURE(manager_->UpdateIsSingleHandle(false));

    /**
     * @tc.expected: each visibility gate consults the callback and reports the visit.
     */
    EXPECT_EQ(holder_->beforeMenuVisibilityCount_, TEST_EXPECT_THREE_CALLS);
    EXPECT_EQ(manager_->IsSingleHandle(), false);
}

/**
 * @tc.name: MarkInfoChangeCoversDirtyFlagBranches
 * @tc.desc: Test SelectContentOverlayManager::MarkInfoChange dirty flag branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, MarkInfoChangeCoversDirtyFlagBranches, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with handle info and viewport data enabled on the holder.
     */
    holder_->firstHandleEnabled_ = true;
    holder_->secondHandleEnabled_ = true;
    holder_->viewPortEnabled_ = true;
    manager_->Show(false, TEST_REQUEST_CODE);

    /**
     * @tc.steps: step2. Push every dirty flag through MarkInfoChange.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_SELECT_AREA));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_SELECT_AI_DETECT));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_ALL_MENU_ITEM));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_COPY_ALL_ITEM));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_AI_MENU_ITEM));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_ASK_CELIA));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_SELECT_TEXT));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_VIEWPORT));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_DOUBLE_HANDLE));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_FIRST_HANDLE));
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_SECOND_HANDLE));

    /**
     * @tc.expected: the holder is notified once per dirty flag.
     */
    EXPECT_EQ(holder_->markInfoCount_, TEST_EXPECT_ELEVEN_CALLS);
}

/**
 * @tc.name: MarkInfoChangeGuardsWithoutOpenOverlay
 * @tc.desc: Test SelectContentOverlayManager::MarkInfoChange guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, MarkInfoChangeGuardsWithoutOpenOverlay, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Push a dirty flag before any overlay is open.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->MarkInfoChange(DIRTY_SELECT_AREA));
    EXPECT_EQ(holder_->markInfoCount_, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step2. Repeat on a manager without any holder attached.
     */
    auto plainManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_NO_FATAL_FAILURE(plainManager->MarkInfoChange(DIRTY_ALL_MENU_ITEM));
    EXPECT_NO_FATAL_FAILURE(plainManager->MarkSelectOverlayDirty(PROPERTY_UPDATE_MEASURE));

    /**
     * @tc.expected: both managers swallow the request without notifications.
     */
    EXPECT_EQ(holder_->markInfoCount_, TEST_EXPECT_ZERO_CALL);
}

/**
 * @tc.name: HoldSelectionCallbackLifecycle
 * @tc.desc: Test SelectContentOverlayManager::SetHoldSelectionCallback replace branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, HoldSelectionCallbackLifecycle, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register a hold selection callback and repeat the same id.
     */
    HoldSelectionInfo firstInfo;
    firstInfo.checkTouchInArea = [](const PointF&, bool) { return g_holdTouchInAreaResult; };
    firstInfo.resetSelectionCallback = []() { g_holdResetCount++; };
    manager_->SetHoldSelectionCallback(TEST_HOLD_ID_FIRST, firstInfo);
    manager_->SetHoldSelectionCallback(TEST_HOLD_ID_FIRST, firstInfo);

    /**
     * @tc.steps: step2. Replace it with a different id, then remove the holder entry.
     */
    HoldSelectionInfo secondInfo;
    secondInfo.checkTouchInArea = [](const PointF&, bool) { return g_holdTouchInAreaResult; };
    secondInfo.resetSelectionCallback = []() { g_holdResetCount++; };
    manager_->SetHoldSelectionCallback(TEST_HOLD_ID_SECOND, secondInfo);
    manager_->RemoveHoldSelectionCallback(TEST_HOLD_ID_THIRD);
    manager_->RemoveHoldSelectionCallback(TEST_HOLD_ID_SECOND);
    EXPECT_NO_FATAL_FAILURE(manager_->RemoveHoldSelectionCallback(TEST_HOLD_ID_SECOND));

    /**
     * @tc.expected: only the replacement of a live callback fires the previous reset.
     */
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: HandleGlobalEventWithHoldSelectionRules
 * @tc.desc: Test SelectContentOverlayManager::HandleGlobalEvent hold selection branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, HandleGlobalEventWithHoldSelectionRules, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register a hold selection rule outside any open overlay.
     */
    HoldSelectionInfo holdInfo;
    holdInfo.checkTouchInArea = [](const PointF&, bool) {
        g_holdCheckCount++;
        return g_holdTouchInAreaResult;
    };
    holdInfo.resetSelectionCallback = []() { g_holdResetCount++; };
    manager_->SetHoldSelectionCallback(TEST_HOLD_ID_FIRST, holdInfo);
    TouchEvent downEvent;
    downEvent.type = TouchType::DOWN;
    downEvent.sourceType = SourceType::MOUSE;
    downEvent.x = TEST_TOUCH_X;
    downEvent.y = TEST_TOUCH_Y;
    manager_->HandleGlobalEvent(downEvent, OffsetF(TEST_ROOT_OFFSET_X, TEST_ROOT_OFFSET_Y));

    /**
     * @tc.steps: step2. Send an up event and re-arm the rule with the overlay open.
     */
    TouchEvent upEvent;
    upEvent.type = TouchType::UP;
    upEvent.sourceType = SourceType::MOUSE;
    manager_->HandleGlobalEvent(upEvent, OffsetF(TEST_ROOT_OFFSET_X, TEST_ROOT_OFFSET_Y));
    manager_->SetHoldSelectionCallback(TEST_HOLD_ID_SECOND, holdInfo);
    manager_->Show(false, TEST_REQUEST_CODE);
    downEvent.x = TEST_POINT_FAR_X;
    downEvent.y = TEST_POINT_FAR_Y;
    manager_->HandleGlobalEvent(downEvent, OffsetF(TEST_ROOT_OFFSET_X, TEST_ROOT_OFFSET_Y));

    /**
     * @tc.expected: the closed overlay resets once and the open one keeps the rule armed.
     */
    EXPECT_EQ(g_holdResetCount, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(g_holdCheckCount, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(holder_->globalEventCount_, TEST_EXPECT_THREE_CALLS);
}

/**
 * @tc.name: RegisteredCallbacksInvokedWithLiveCallback
 * @tc.desc: Test SelectContentOverlayManager registered callback branches with live callback.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, RegisteredCallbacksInvokedWithLiveCallback, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and pull out the built overlay info with callbacks.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    auto handledRect = RectF(TEST_RECT_LEFT, TEST_RECT_TOP, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);

    /**
     * @tc.steps: step2. Invoke every registered handle, touch, and menu callback.
     */
    info->onHandleMoveStart(GestureEvent(), true);
    info->onHandleMove(handledRect, true);
    info->onHandleMoveDone(handledRect, false);
    info->onHandleReverse(true);
    info->onHandleIsHidden();
    info->onTouchDown(TouchEventInfo(""));
    info->onTouchUp(TouchEventInfo(""));
    info->onTouchMove(TouchEventInfo(""));
    info->onClick(GestureEvent(), false);
    info->onMouseEvent(MouseInfo());
    info->menuCallback.onCopy();
    info->menuCallback.onCut();
    info->menuCallback.onPaste();
    info->menuCallback.onSelectAll();
    info->menuCallback.onAIMenuOption(TEST_SELECTED_TEXT);

    /**
     * @tc.expected: every invocation reaches the holder callback.
     */
    EXPECT_EQ(holder_->handleMoveStartCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleMoveCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleMoveDoneCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleReverseCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->handleIsHiddenCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->touchDownCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->touchUpCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->touchMoveCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->overlayClickCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->mouseEventCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->menuItemActionCount_, TEST_EXPECT_FOUR_CALLS);
    EXPECT_EQ(holder_->menuItemActionWithLabelCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->lastHandledRect_, handledRect);
    EXPECT_EQ(holder_->lastLabelInfo_, TEST_SELECTED_TEXT);
}

/**
 * @tc.name: RegisteredCallbacksInvokedAfterCallbackExpired
 * @tc.desc: Test SelectContentOverlayManager registered callback branches after callback expiry.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, RegisteredCallbacksInvokedAfterCallbackExpired, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with a callback that expires right after registration.
     */
    holder_->callbackMode_ = RecordingOverlayHolder::CallbackMode::TEMPORARY;
    manager_->Show(false, TEST_REQUEST_CODE);
    auto info = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(info.has_value());
    auto handledRect = RectF(TEST_RECT_LEFT, TEST_RECT_TOP, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);

    /**
     * @tc.steps: step2. Invoke every registered callback against the expired reference.
     */
    EXPECT_NO_FATAL_FAILURE(info->onHandleMoveStart(GestureEvent(), true));
    EXPECT_NO_FATAL_FAILURE(info->onHandleMove(handledRect, true));
    EXPECT_NO_FATAL_FAILURE(info->onHandleMoveDone(handledRect, false));
    EXPECT_NO_FATAL_FAILURE(info->onHandleReverse(true));
    EXPECT_NO_FATAL_FAILURE(info->onHandleIsHidden());
    EXPECT_NO_FATAL_FAILURE(info->onTouchDown(TouchEventInfo("")));
    EXPECT_NO_FATAL_FAILURE(info->onTouchUp(TouchEventInfo("")));
    EXPECT_NO_FATAL_FAILURE(info->onTouchMove(TouchEventInfo("")));
    EXPECT_NO_FATAL_FAILURE(info->onClick(GestureEvent(), false));
    EXPECT_NO_FATAL_FAILURE(info->onMouseEvent(MouseInfo()));
    EXPECT_NO_FATAL_FAILURE(info->menuCallback.onCopy());
    EXPECT_NO_FATAL_FAILURE(info->menuCallback.onAIMenuOption(TEST_SELECTED_TEXT));

    /**
     * @tc.expected: nothing reaches a live callback and the manager survives.
     */
    EXPECT_TRUE(manager_->IsOpen());
}

/**
 * @tc.name: SwitchHandleModeAcrossModeAndForceBranches
 * @tc.desc: Test SelectContentOverlayManager::SwitchToHandleMode mode and force branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, SwitchHandleModeAcrossModeAndForceBranches, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Switch before any overlay exists.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->SwitchToHandleMode(HandleLevelMode::EMBED, true));
    EXPECT_EQ(holder_->levelChangedCount_, TEST_EXPECT_ZERO_CALL);

    /**
     * @tc.steps: step2. Show, switch to embed and back without force rejection.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    auto handledRect = RectF(TEST_RECT_LEFT, TEST_RECT_TOP, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    manager_->SwitchToHandleMode(HandleLevelMode::EMBED, true);
    EXPECT_NO_FATAL_FAILURE(manager_->RevertRectRelativeToRoot(handledRect));
    manager_->SwitchToHandleMode(HandleLevelMode::OVERLAY, true);
    EXPECT_NO_FATAL_FAILURE(manager_->RevertRectRelativeToRoot(handledRect));
    holder_->allowSwitchMode_ = false;
    manager_->SwitchToHandleMode(HandleLevelMode::EMBED, false);

    /**
     * @tc.expected: accepted switches notify the holder and the rejected one is skipped.
     */
    EXPECT_EQ(holder_->levelChangedCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_TRUE(manager_->IsOpen());

    /**
     * @tc.steps: step3. Switch to the current mode, then switch again without a holder callback.
     */
    manager_->SwitchToHandleMode(HandleLevelMode::OVERLAY, true);
    holder_->callbackMode_ = RecordingOverlayHolder::CallbackMode::NULLPTR;
    EXPECT_NO_FATAL_FAILURE(manager_->SwitchToHandleMode(HandleLevelMode::EMBED, false));

    /**
     * @tc.expected: the same-mode switch is skipped and the null callback suppresses the notification.
     */
    EXPECT_EQ(holder_->levelChangedCount_, TEST_EXPECT_TWO_CALLS);
    auto finalInfo = manager_->GetSelectOverlayInfo();
    ASSERT_TRUE(finalInfo.has_value());
    EXPECT_EQ(finalInfo->handleLevelMode, HandleLevelMode::EMBED);
}

/**
 * @tc.name: CloseOverlaysAcrossHolderAndAnimationStates
 * @tc.desc: Test SelectContentOverlayManager::CloseInternal animation and holder branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, CloseOverlaysAcrossHolderAndAnimationStates, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and close through the overlay id with and without animation.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    auto overlayId = manager_->GetSelectOverlayNode()->GetId();
    manager_->CloseWithOverlayId(overlayId, CloseReason::CLOSE_REASON_NORMAL, false);
    EXPECT_FALSE(manager_->IsOpen());
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);

    manager_->SetHolder(holder_);
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_TRUE(manager_->CloseCurrent(true, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_TWO_CALLS);

    /**
     * @tc.steps: step2. Show and close with a mismatched owner id.
     */
    manager_->SetHolder(holder_);
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_NO_FATAL_FAILURE(manager_->Close(TEST_UNKNOWN_OWNER_ID, false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_TRUE(manager_->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_THREE_CALLS);

    /**
     * @tc.steps: step3. Close on a manager without holder and destroy detached nodes.
     */
    auto plainManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_NO_FATAL_FAILURE(plainManager->Close(TEST_OWNER_NODE_ID, false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_FALSE(plainManager->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));
    EXPECT_NO_FATAL_FAILURE(plainManager->CloseWithOverlayId(overlayId, CloseReason::CLOSE_REASON_NORMAL, false));
    auto detachedNode = FrameNode::CreateFrameNode(PLAIN_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_NO_FATAL_FAILURE(plainManager->DestroySelectOverlayNode(detachedNode));
    EXPECT_NO_FATAL_FAILURE(plainManager->DestroySelectOverlayNodeWithAnimation(detachedNode));
}

/**
 * @tc.name: GuardBranchesWithoutHolder
 * @tc.desc: Test SelectContentOverlayManager guard branches without holder and overlay info.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, GuardBranchesWithoutHolder, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a manager that never receives a holder.
     */
    auto plainManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_NO_FATAL_FAILURE(plainManager->SetTextSelectionClearPolicy(
        TextSelectionClearPolicy::CLEAR_SELECTED_TEXT_ON_EXTERNAL_TOUCH));
    EXPECT_NO_FATAL_FAILURE(plainManager->RemoveHoldSelectionCallback(TEST_HOLD_ID_FIRST));
    EXPECT_NO_FATAL_FAILURE(plainManager->ShowOptionMenu(false));
    EXPECT_NO_FATAL_FAILURE(plainManager->HideOptionMenu(false, false));
    EXPECT_NO_FATAL_FAILURE(plainManager->ToggleOptionMenu());
    EXPECT_NO_FATAL_FAILURE(plainManager->DisableMenu());
    EXPECT_NO_FATAL_FAILURE(plainManager->EnableMenu());
    EXPECT_NO_FATAL_FAILURE(plainManager->HideHandle());
    EXPECT_NO_FATAL_FAILURE(plainManager->RestartHiddenHandleTask(true));
    EXPECT_NO_FATAL_FAILURE(plainManager->CancelHiddenHandleTask());
    EXPECT_NO_FATAL_FAILURE(plainManager->UpdateViewPort());
    EXPECT_NO_FATAL_FAILURE(plainManager->NotifyUpdateToolBar(true, false));
    EXPECT_NO_FATAL_FAILURE(plainManager->MountMenuNodeToSubWindow(nullptr, false, NodeType::RIGHT_CLICK_MENU));
    EXPECT_NO_FATAL_FAILURE(plainManager->UpdateRightClickSubWindowMenuProps(nullptr));
    EXPECT_NO_FATAL_FAILURE(plainManager->SetHandleCircleIsShow(true, true));
    EXPECT_NO_FATAL_FAILURE(plainManager->SetIsHandleLineShow(true));
    EXPECT_NO_FATAL_FAILURE(plainManager->MarkHandleDirtyNode(PROPERTY_UPDATE_MEASURE));
    EXPECT_FALSE(plainManager->IsHiddenHandle());
    EXPECT_FALSE(plainManager->IsEnableSubWindowMenu());
    EXPECT_FALSE(plainManager->IsRightClickSubWindowMenu());
    EXPECT_FALSE(plainManager->IsSelectOverlaySubWindowMenu());
    EXPECT_TRUE(plainManager->IsStopBackPress());

    /**
     * @tc.expected: holder absence yields the documented fallbacks.
     */
    EXPECT_EQ(plainManager->GetOwnerDebugInfo(), std::string("Holder NA"));
    EXPECT_FALSE(plainManager->IsMenuShow());
}

/**
 * @tc.name: TextSelectionHolderIdAndClearPolicyStates
 * @tc.desc: Test SelectContentOverlayManager text selection holder id and clear policy branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, TextSelectionHolderIdAndClearPolicyStates, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Exercise the holder id set and remove branches.
     */
    manager_->SetTextSelectionHolderId(TEST_HOLD_ID_FIRST);
    EXPECT_EQ(manager_->GetTextSelectionHolderId(), TEST_HOLD_ID_FIRST);
    manager_->SetTextSelectionHolderId(TEST_HOLD_ID_FIRST);
    manager_->RemoveTextSelectionHolderId(TEST_HOLD_ID_SECOND);
    EXPECT_EQ(manager_->GetTextSelectionHolderId(), TEST_HOLD_ID_FIRST);
    manager_->RemoveTextSelectionHolderId(TEST_HOLD_ID_FIRST);
    EXPECT_NE(manager_->GetTextSelectionHolderId(), TEST_HOLD_ID_FIRST);

    /**
     * @tc.steps: step2. Push the clear policy through a live callback and a null one.
     */
    manager_->SetTextSelectionClearPolicy(TextSelectionClearPolicy::CLEAR_SELECTED_TEXT_ON_EXTERNAL_TOUCH);
    EXPECT_TRUE(manager_->GetTextSelectionClearPolicy().has_value());
    holder_->callbackMode_ = RecordingOverlayHolder::CallbackMode::NULLPTR;
    EXPECT_NO_FATAL_FAILURE(manager_->SetTextSelectionClearPolicy(
        TextSelectionClearPolicy::KEEP_SELECTED_TEXT_ON_EXTERNAL_TOUCH));
}

/**
 * @tc.name: ConvertPointRelativeToNodeAcrossPassThroughStates
 * @tc.desc: Test SelectContentOverlayManager::ConvertPointRelativeToNode pass through branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, ConvertPointRelativeToNodeAcrossPassThroughStates, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show so the overlay info exists, then convert points for the owner.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    PointF point(TEST_POINT_X, TEST_POINT_Y);
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(nullptr, point, false));
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(ownerNode_, point, false));
    EXPECT_FLOAT_EQ(point.GetX(), TEST_POINT_X);
    EXPECT_FLOAT_EQ(point.GetY(), TEST_POINT_Y);

    /**
     * @tc.steps: step2. Convert with pass through enabled and against the root itself.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(ownerNode_, point, true));
    PointF rootPoint(TEST_POINT_X, TEST_POINT_Y);
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertPointRelativeToNode(root_, rootPoint, false));
    EXPECT_FLOAT_EQ(rootPoint.GetX(), TEST_POINT_X);
    EXPECT_FLOAT_EQ(rootPoint.GetY(), TEST_POINT_Y);
}

/**
 * @tc.name: ContainerModalConversionsWithEnabledHolder
 * @tc.desc: Test SelectContentOverlayManager container modal conversion branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, ContainerModalConversionsWithEnabledHolder, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with container modal and viewport data enabled on the holder.
     */
    holder_->enableContainerModal_ = true;
    holder_->viewPortEnabled_ = true;
    holder_->firstHandleEnabled_ = true;
    holder_->secondHandleEnabled_ = true;
    holder_->isUsingMouse_ = true;
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_NE(manager_->GetSelectOverlayRoot(), nullptr);

    /**
     * @tc.steps: step2. Run every rect and handle conversion against the modal offset.
     */
    auto rect = RectF(TEST_RECT_LEFT, TEST_RECT_TOP, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    auto modalOffset = manager_->GetContainerModalOffset();
    EXPECT_FLOAT_EQ(modalOffset.GetX(), TEST_GEOMETRY_ZERO);
    EXPECT_FLOAT_EQ(modalOffset.GetY(), TEST_GEOMETRY_ZERO);
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertRectRelativeToParent(rect));
    SelectHandleInfo handleInfo;
    EXPECT_NO_FATAL_FAILURE(manager_->ConvertHandleRelativeToParent(handleInfo));
    EXPECT_NO_FATAL_FAILURE(manager_->RevertRectRelativeToRoot(rect));
}

/**
 * @tc.name: TouchAreaChecksAndSecurityPasteButtonSearch
 * @tc.desc: Test SelectContentOverlayManager touch area and paste button search branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, TouchAreaChecksAndSecurityPasteButtonSearch, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and probe the touch area inside and far outside the select area.
     */
    /**
     * @tc.steps: step1. Show and probe the handle level overlay area against a painted handle region.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    auto handleNode = manager_->GetHandleOverlayNode();
    ASSERT_TRUE(handleNode);
    auto handlePattern = handleNode->GetPattern<SelectOverlayPattern>();
    ASSERT_TRUE(handlePattern);
    handlePattern->firstHandleRegion_ = RectF(TEST_POINT_X, TEST_POINT_Y, TEST_HANDLE_WIDTH, TEST_HANDLE_HEIGHT);
    EXPECT_TRUE(manager_->IsTouchInSelectOverlayArea(PointF(TEST_POINT_X, TEST_POINT_Y)));
    EXPECT_FALSE(manager_->IsTouchInSelectOverlayArea(PointF(TEST_POINT_FAR_X, TEST_POINT_FAR_Y)));

    /**
     * @tc.steps: step2. Probe the normal overlay area through the select overlay node.
     */
    EXPECT_TRUE(manager_->CloseCurrent(false, CloseReason::CLOSE_REASON_NORMAL));
    manager_->SetHolder(holder_);
    holder_->enableHandleLevel_ = false;
    manager_->Show(false, TEST_REQUEST_CODE);
    auto selectOverlayNode = manager_->GetSelectOverlayNode();
    ASSERT_TRUE(selectOverlayNode);
    auto selectPattern = selectOverlayNode->GetPattern<SelectOverlayPattern>();
    ASSERT_TRUE(selectPattern);
    selectPattern->firstHandleRegion_ = RectF(TEST_POINT_X, TEST_POINT_Y, TEST_HANDLE_WIDTH, TEST_HANDLE_HEIGHT);
    EXPECT_TRUE(manager_->IsTouchInSelectOverlayArea(PointF(TEST_POINT_X, TEST_POINT_Y)));
    EXPECT_FALSE(manager_->IsTouchInSelectOverlayArea(PointF(TEST_POINT_FAR_X, TEST_POINT_FAR_Y)));
    auto plainManager = AceType::MakeRefPtr<SelectContentOverlayManager>(root_);
    EXPECT_FALSE(plainManager->IsTouchInSelectOverlayArea(PointF(TEST_POINT_X, TEST_POINT_Y)));

    /**
     * @tc.steps: step2. Search the security paste button node in node chains.
     */
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(nullptr), nullptr);
    auto plainNode = FrameNode::CreateFrameNode(PLAIN_TAG, TEST_PLAIN_NODE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(plainNode), nullptr);
    auto relativeNode = FrameNode::CreateFrameNode(
        V2::RELATIVE_CONTAINER_ETS_TAG, TEST_RELATIVE_NODE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_EQ(SelectContentOverlayManager::GetSecurityPasteButtonNode(relativeNode), nullptr);
    auto rowNode = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, TEST_PASTE_ROW_NODE_ID, AceType::MakeRefPtr<Pattern>());
    relativeNode->AddChild(rowNode);
    auto pasteNode = FrameNode::CreateFrameNode(
        V2::PASTE_BUTTON_ETS_TAG, TEST_PASTE_BUTTON_NODE_ID, AceType::MakeRefPtr<Pattern>());
    rowNode->AddChild(pasteNode);
    auto found = SelectContentOverlayManager::GetSecurityPasteButtonNode(relativeNode);
    EXPECT_EQ(found->GetId(), TEST_PASTE_BUTTON_NODE_ID);
}

/**
 * @tc.name: ShowMouseMenuRecreateAndEarlyReturnBranches
 * @tc.desc: Test SelectContentOverlayManager::Show mouse menu recreate and early return branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, ShowMouseMenuRecreateAndEarlyReturnBranches, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show a mouse menu with a custom builder on the normal overlay creation path.
     */
    holder_->isUsingMouse_ = true;
    holder_->useMenuBuilder_ = true;
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_FALSE(manager_->IsCreating());
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step2. Show again with a different menu type to force the recreate path.
     */
    holder_->menuType_ = OptionMenuType::MOUSE_MENU;
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_EQ(holder_->closeOverlayCount_, TEST_EXPECT_ONE_CALL);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_TWO_CALLS);

    /**
     * @tc.steps: step3. Show a hidden mouse menu which returns before any overlay update.
     */
    holder_->menuIsShow_ = false;
    holder_->menuType_ = OptionMenuType::NO_MENU;
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_TRUE(manager_->IsOpen());
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: UpdateExistOverlayOnRepeatedShow
 * @tc.desc: Test SelectContentOverlayManager::UpdateExistOverlay single handle branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, UpdateExistOverlayOnRepeatedShow, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show once and repeat the show with a single handle request.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    holder_->isSingleHandle_ = true;
    holder_->restartHiddenHandleTask_ = true;
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_TRUE(manager_->IsMenuShow());
    EXPECT_EQ(holder_->existOverlayCount_, TEST_EXPECT_ONE_CALL);

    /**
     * @tc.steps: step2. Repeat the show with both handles restored.
     */
    holder_->isSingleHandle_ = false;
    holder_->restartHiddenHandleTask_ = false;
    manager_->Show(false, TEST_REQUEST_CODE);
    EXPECT_EQ(holder_->existOverlayCount_, TEST_EXPECT_TWO_CALLS);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL + TEST_EXPECT_TWO_CALLS);
}

/**
 * @tc.name: ShowOptionMenuBlockedByVisibilityCallback
 * @tc.desc: Test SelectContentOverlayManager::ShowOptionMenu visibility gate branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, ShowOptionMenuBlockedByVisibilityCallback, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show with the visibility gate always rejecting the change.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    holder_->beforeMenuVisibilityReturn_ = true;

    /**
     * @tc.steps: step2. Try every menu visibility entry point.
     */
    EXPECT_NO_FATAL_FAILURE(manager_->ShowOptionMenu(false));
    EXPECT_NO_FATAL_FAILURE(manager_->HideOptionMenu(false, false));
    EXPECT_NO_FATAL_FAILURE(manager_->ToggleOptionMenu());

    /**
     * @tc.expected: each gate consults the callback exactly once.
     */
    EXPECT_EQ(holder_->beforeMenuVisibilityCount_, TEST_EXPECT_THREE_CALLS);
    EXPECT_EQ(holder_->afterShowCount_, TEST_EXPECT_ONE_CALL);
}

/**
 * @tc.name: MountNodeToRootSlotBranchesWithSpecialChildren
 * @tc.desc: Test SelectContentOverlayManager::MountNodeToRoot slot search branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, MountNodeToRootSlotBranchesWithSpecialChildren, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Show and add special tagged children in front of the mount slot.
     */
    manager_->Show(false, TEST_REQUEST_CODE);
    auto keyboardNode = FrameNode::CreateFrameNode(
        V2::KEYBOARD_ETS_TAG, TEST_SPECIAL_NODE_ID_KEYBOARD, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(keyboardNode);
    auto magnifierNode = FrameNode::CreateFrameNode(
        V2::MAGNIFIER_TAG, TEST_SPECIAL_NODE_ID_MAGNIFIER, AceType::MakeRefPtr<Pattern>());
    root_->AddChild(magnifierNode);

    /**
     * @tc.steps: step2. Mount fresh nodes as menu and handle types.
     */
    auto menuMount = FrameNode::CreateFrameNode(MOUNT_TAG, TEST_MOUNT_NODE_ID_FIRST, AceType::MakeRefPtr<Pattern>());
    auto handleMount = FrameNode::CreateFrameNode(MOUNT_TAG, TEST_MOUNT_NODE_ID_SECOND, AceType::MakeRefPtr<Pattern>());
    EXPECT_NO_FATAL_FAILURE(manager_->MountNodeToRoot(menuMount, false, NodeType::TOUCH_MENU));
    EXPECT_NO_FATAL_FAILURE(manager_->MountNodeToRoot(handleMount, false, NodeType::HANDLE));

    /**
     * @tc.expected: both nodes end up parented to the root.
     */
    EXPECT_EQ(menuMount->GetParent()->GetTag(), ROOT_TAG);
    EXPECT_EQ(handleMount->GetParent()->GetTag(), ROOT_TAG);
}

/**
 * @tc.name: GetOverlayManagerRoutesHolders
 * @tc.desc: Test SelectContentOverlayManager::GetOverlayManager holder routing branches.
 * @tc.type: FUNC
 */
HWTEST_F(SelectContentOverlayManagerStateTest, GetOverlayManagerRoutesHolders, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query the shared content overlay manager without a holder.
     */
    auto contentManager = SelectContentOverlayManager::GetOverlayManager();
    EXPECT_NE(contentManager, nullptr);

    /**
     * @tc.steps: step2. Query again with a live holder and then with a plain holder.
     */
    auto routedManager = SelectContentOverlayManager::GetOverlayManager(holder_);
    EXPECT_NE(routedManager, nullptr);
    auto plainHolder = AceType::MakeRefPtr<RecordingOverlayHolder>();
    plainHolder->SetOwner(ownerNode_);
    auto plainManager = SelectContentOverlayManager::GetOverlayManager(plainHolder);
    EXPECT_NE(plainManager, nullptr);

    /**
     * @tc.expected: both queries return the shared manager.
     */
    EXPECT_EQ(routedManager, contentManager);
}
} // namespace OHOS::Ace::NG
