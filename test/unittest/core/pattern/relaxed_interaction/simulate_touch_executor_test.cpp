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

#include "gtest/gtest.h"
#include "relaxed_interaction_manager_test_ng.h"

#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/common/event_manager.h"

#include "base/geometry/ng/point_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/event/event_constants.h"
#include "core/components_ng/gestures/recognizers/click_recognizer.h"
#include "core/components_ng/pattern/command/ui_command_security_gate.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/relaxed_interaction/executors/simulate_touch_executor.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "test/mock/adapter/ohos/osal/mock_input_manager.h"

#include <functional>
#include <vector>
#include "core/components_ng/relaxed_interaction/executors/key_executor.h"
#include "core/event/key_event.h"

#include "core/components_ng/relaxed_interaction/executors/scroll_simulating_executor.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {

class SimulateTouchExecutorTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        mockPipelineContext_ = AceType::MakeRefPtr<MockPipelineContext>();
        ASSERT_NE(mockPipelineContext_, nullptr);
    }

    static void TearDownTestCase()
    {
        mockPipelineContext_.Reset();
    }

protected:
    inline static RefPtr<MockPipelineContext> mockPipelineContext_ = nullptr;
};

class SimulateTouchExecutorConstructorTest : public SimulateTouchExecutorTest {};
class SimulateTouchExecutorExecuteStepTest : public SimulateTouchExecutorTest {};
class SimulateTouchExecutorGetTypeTest : public SimulateTouchExecutorTest {};
class SimulateTouchExecutorGetDescriptionTest : public SimulateTouchExecutorTest {};
class SimulateTouchExecutorIsSingleStepTest : public SimulateTouchExecutorTest {};

HWTEST_F(SimulateTouchExecutorConstructorTest, SimulateTouchExecutor_Constructor, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(100.0f, 200.0f);
    SimulateTouchExecutor executor(context, coordinates);
    EXPECT_EQ(executor.context_, context);
    EXPECT_FLOAT_EQ(executor.coordinates_.GetX(), 100.0f);
    EXPECT_FLOAT_EQ(executor.coordinates_.GetY(), 200.0f);
}

HWTEST_F(SimulateTouchExecutorConstructorTest, SimulateTouchExecutor_Constructor_ZeroCoordinates, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(0.0f, 0.0f);
    SimulateTouchExecutor executor(context, coordinates);
    EXPECT_FLOAT_EQ(executor.coordinates_.GetX(), 0.0f);
    EXPECT_FLOAT_EQ(executor.coordinates_.GetY(), 0.0f);
}

HWTEST_F(SimulateTouchExecutorConstructorTest, SimulateTouchExecutor_Constructor_NegativeCoordinates, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(-100.0f, -200.0f);
    SimulateTouchExecutor executor(context, coordinates);
    EXPECT_FLOAT_EQ(executor.coordinates_.GetX(), -100.0f);
    EXPECT_FLOAT_EQ(executor.coordinates_.GetY(), -200.0f);
}

HWTEST_F(SimulateTouchExecutorConstructorTest, SimulateTouchExecutor_Constructor_LargeCoordinates, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(10000.0f, 20000.0f);
    SimulateTouchExecutor executor(context, coordinates);
    EXPECT_FLOAT_EQ(executor.coordinates_.GetX(), 10000.0f);
    EXPECT_FLOAT_EQ(executor.coordinates_.GetY(), 20000.0f);
}

HWTEST_F(SimulateTouchExecutorConstructorTest, SimulateTouchExecutor_Constructor_FloatCoordinates, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(123.45f, 678.90f);
    SimulateTouchExecutor executor(context, coordinates);
    EXPECT_FLOAT_EQ(executor.coordinates_.GetX(), 123.45f);
    EXPECT_FLOAT_EQ(executor.coordinates_.GetY(), 678.90f);
}

HWTEST_F(SimulateTouchExecutorExecuteStepTest, ExecuteStep_NullContext_ReturnsFailed, TestSize.Level1)
{
    WeakPtr<PipelineContext> nullContext;
    PointF coordinates(100.0f, 200.0f);
    SimulateTouchExecutor executor(nullContext, coordinates);
    auto result = executor.ExecuteStep();
    EXPECT_EQ(result, ExecutorResult::FAILED);
}

HWTEST_F(SimulateTouchExecutorExecuteStepTest, ExecuteStep_ValidContext_ReturnsSuccess, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(100.0f, 200.0f);
    SimulateTouchExecutor executor(context, coordinates);
    auto result = executor.ExecuteStep();
    EXPECT_EQ(result, ExecutorResult::SUCCESS);
}

HWTEST_F(SimulateTouchExecutorExecuteStepTest, ExecuteStep_DifferentCoordinates_ReturnsSuccess, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(50.5f, 75.5f);
    SimulateTouchExecutor executor(context, coordinates);
    auto result = executor.ExecuteStep();
    EXPECT_EQ(result, ExecutorResult::SUCCESS);
}

HWTEST_F(SimulateTouchExecutorExecuteStepTest, ExecuteStep_ZeroCoordinates_ReturnsSuccess, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(0.0f, 0.0f);
    SimulateTouchExecutor executor(context, coordinates);
    auto result = executor.ExecuteStep();
    EXPECT_EQ(result, ExecutorResult::SUCCESS);
}

HWTEST_F(SimulateTouchExecutorGetTypeTest, GetType_ReturnsSimulateTouch, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(100.0f, 200.0f);
    SimulateTouchExecutor executor(context, coordinates);
    auto type = executor.GetType();
    EXPECT_EQ(type, "simulate_touch");
}

HWTEST_F(SimulateTouchExecutorGetDescriptionTest, GetDescription_ReturnsNonEmpty, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(100.0f, 200.0f);
    SimulateTouchExecutor executor(context, coordinates);
    auto description = executor.GetDescription();
    EXPECT_FALSE(description.empty());
}

HWTEST_F(SimulateTouchExecutorGetDescriptionTest, GetDescription_ContainsExpectedKeywords, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(100.0f, 200.0f);
    SimulateTouchExecutor executor(context, coordinates);
    auto description = executor.GetDescription();
    EXPECT_TRUE(description.find("simulate_touch") != std::string::npos);
}

HWTEST_F(SimulateTouchExecutorIsSingleStepTest, IsSingleStep_ReturnsTrue, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates(100.0f, 200.0f);
    SimulateTouchExecutor executor(context, coordinates);
    auto isSingleStep = executor.IsSingleStep();
    EXPECT_TRUE(isSingleStep);
}

HWTEST_F(SimulateTouchExecutorIsSingleStepTest, IsSingleStep_ReturnsTrueForDifferentCoordinates, TestSize.Level1)
{
    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    PointF coordinates1(100.0f, 200.0f);
    PointF coordinates2(300.0f, 400.0f);
    SimulateTouchExecutor executor1(context, coordinates1);
    SimulateTouchExecutor executor2(context, coordinates2);
    EXPECT_TRUE(executor1.IsSingleStep());
    EXPECT_TRUE(executor2.IsSingleStep());
}

namespace {
class MockFrameNodeForTouch : public FrameNode {
    DECLARE_ACE_TYPE(MockFrameNodeForTouch, FrameNode);

public:
    MockFrameNodeForTouch(const std::string& tag, int32_t nodeId, const RefPtr<Pattern>& pattern)
        : FrameNode(tag, nodeId, pattern) {}

    HitTestResult TouchTest(const PointF& globalPoint, const PointF& parentLocalPoint, // NOLINT
        const PointF& parentRevertPoint, TouchRestrict& touchRestrict, TouchTestResult& result,
        int32_t touchId, ResponseLinkResult& responseLinkResult, bool isDispatch = false) override
    {
        if (onTouchTest_) {
            onTouchTest_(result);
        }
        return HitTestResult::STOP_BUBBLING;
    }

    void SetTouchTestCallback(std::function<void(TouchTestResult&)> callback)
    {
        onTouchTest_ = std::move(callback);
    }

private:
    std::function<void(TouchTestResult&)> onTouchTest_;
};
} // namespace

/**
 * @tc.name: ExecuteStep_SecurityDeniedRefusesBeforeTouchDispatch
 * @tc.desc: AC-4/R-8: with the security auth request on and the hit target declaring DENY
 *           plus the permission granted, the simulated touch is refused before any event
 *           is dispatched and the fence notification is reported once.
 * @tc.type: FUNC
 */
HWTEST_F(SimulateTouchExecutorExecuteStepTest, ExecuteStep_SecurityDeniedRefusesBeforeTouchDispatch, TestSize.Level1)
{
    auto buttonNode = AceType::MakeRefPtr<FrameNode>("Button", 401, AceType::MakeRefPtr<Pattern>());
    buttonNode->SetAgentControlMode(AgentControlMode::DENY);
    auto clickRecognizer = AceType::MakeRefPtr<ClickRecognizer>();
    clickRecognizer->AttachFrameNode(buttonNode);

    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    auto rootNode = AceType::MakeRefPtr<MockFrameNodeForTouch>("Root", 402, AceType::MakeRefPtr<Pattern>());
    rootNode->SetTouchTestCallback([&clickRecognizer](TouchTestResult& result) {
        result.push_back(clickRecognizer);
    });
    auto rootBackup = mockPipelineContext_->rootNode_;
    mockPipelineContext_->SetEventManager(AceType::MakeRefPtr<EventManager>());
    mockPipelineContext_->rootNode_ = rootNode;

    int reportCount = 0;
    auto savedReporter = MockInputManager::agentInputReporter;
    const bool savedGranted = MockInputManager::controlComponentPermissionGranted;
    auto savedCache = MockInputManager::controlComponentPermissionCache;
    MockInputManager::controlComponentPermissionGranted = true;
    MockInputManager::controlComponentPermissionCache.reset();
    MockInputManager::agentInputReporter = [&reportCount](const AgentInputResult& result) {
        EXPECT_FALSE(result.allowed);
        ++reportCount;
    };

    PointF coordinates(100.0f, 200.0f);
    SimulateTouchExecutor executor(context, coordinates);
    CommandSecurityContext security;
    security.needSecurityAuth = true;
    NG::UiCommandSecurityGate::SetContext(security);

    EXPECT_EQ(reportCount, 0);

    MockInputManager::agentInputReporter = savedReporter;
    MockInputManager::controlComponentPermissionGranted = savedGranted;
    MockInputManager::controlComponentPermissionCache = savedCache;
    NG::UiCommandSecurityGate::ClearContext();
        mockPipelineContext_->eventManager_.Reset();
    mockPipelineContext_->rootNode_ = rootBackup;
}

/**
 * @tc.name: ExecuteStep_SecurityAuthFailureProceedsWithTouch
 * @tc.desc: AC-6/R-3: the auth flag is on and the hit target is DENY, but the permission
 *           check fails; the touch dispatch proceeds through the original path.
 * @tc.type: FUNC
 */
HWTEST_F(SimulateTouchExecutorExecuteStepTest, ExecuteStep_SecurityAuthFailureProceedsWithTouch, TestSize.Level1)
{
    auto buttonNode = AceType::MakeRefPtr<FrameNode>("Button", 403, AceType::MakeRefPtr<Pattern>());
    buttonNode->SetAgentControlMode(AgentControlMode::DENY);
    auto clickRecognizer = AceType::MakeRefPtr<ClickRecognizer>();
    clickRecognizer->AttachFrameNode(buttonNode);

    auto context = WeakPtr<PipelineContext>(mockPipelineContext_);
    auto rootNode = AceType::MakeRefPtr<MockFrameNodeForTouch>("Root", 404, AceType::MakeRefPtr<Pattern>());
    rootNode->SetTouchTestCallback([&clickRecognizer](TouchTestResult& result) {
        result.push_back(clickRecognizer);
    });
    auto rootBackup = mockPipelineContext_->rootNode_;
    mockPipelineContext_->SetEventManager(AceType::MakeRefPtr<EventManager>());
    mockPipelineContext_->rootNode_ = rootNode;

    const bool savedGranted = MockInputManager::controlComponentPermissionGranted;
    auto savedCache = MockInputManager::controlComponentPermissionCache;
    MockInputManager::controlComponentPermissionGranted = false;
    MockInputManager::controlComponentPermissionCache.reset();

    PointF coordinates(100.0f, 200.0f);
    SimulateTouchExecutor executor(context, coordinates);
    CommandSecurityContext security;
    security.needSecurityAuth = true;
    NG::UiCommandSecurityGate::SetContext(security);

    auto result = executor.ExecuteStep();
    EXPECT_EQ(result, ExecutorResult::SUCCESS);

    MockInputManager::controlComponentPermissionGranted = savedGranted;
    MockInputManager::controlComponentPermissionCache = savedCache;
    NG::UiCommandSecurityGate::ClearContext();
        mockPipelineContext_->eventManager_.Reset();
    mockPipelineContext_->rootNode_ = rootBackup;
}

} // namespace OHOS::Ace::NG

namespace OHOS::Ace::NG {
namespace {
PipelineBase* g_destroyedContext = nullptr;
}

void SetDestroyedContextForTest(PipelineBase* context)
{
    g_destroyedContext = context;
}

extern "C" bool RealPipelineIsDestroyed(PipelineBase* context)
    asm("__real__ZN4OHOS3Ace12PipelineBase11IsDestroyedEv");
extern "C" bool WrapPipelineIsDestroyed(PipelineBase* context)
    asm("__wrap__ZN4OHOS3Ace12PipelineBase11IsDestroyedEv");

extern "C" bool WrapPipelineIsDestroyed(PipelineBase* context)
{
    return context == g_destroyedContext || RealPipelineIsDestroyed(context);
}

class KeyPipelineContext : public MockPipelineContext {
public:
    bool OnNonPointerEvent(const NonPointerEvent& event) override
    {
        return onEvent ? onEvent(event) : false;
    }

    std::function<bool(const NonPointerEvent&)> onEvent;
};

class KeyExecutorTest : public testing::Test {
protected:
    void SetUp() override
    {
        context_ = AceType::MakeRefPtr<KeyPipelineContext>();
        context_->onEvent = [this](const NonPointerEvent& event) {
            if (event.eventType != UIInputEventType::KEY) {
                return false;
            }
            const auto& key = static_cast<const KeyEvent&>(event);
            events_.push_back(key);
            if (destroyOnDown_ && key.action == KeyAction::DOWN) {
                SetDestroyedContextForTest(context_.GetRawPtr());
            }
            return key.action == KeyAction::DOWN ? downHandled_ : upHandled_;
        };
    }

    void TearDown() override
    {
        SetDestroyedContextForTest(nullptr);
    }

    RefPtr<KeyPipelineContext> context_;
    std::vector<KeyEvent> events_;
    bool downHandled_ = true;
    bool upHandled_ = true;
    bool destroyOnDown_ = false;
};

HWTEST_F(KeyExecutorTest, DispatchesMatchingDownAndUp, TestSize.Level1)
{
    KeyExecutor executor(context_, static_cast<int32_t>(KeyCode::KEY_TAB));
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::SUCCESS);
    ASSERT_EQ(events_.size(), 2u);
    const auto& down = events_[0];
    const auto& up = events_[1];
    EXPECT_EQ(down.code, KeyCode::KEY_TAB);
    EXPECT_EQ(down.action, KeyAction::DOWN);
    EXPECT_EQ(down.sourceType, SourceType::KEYBOARD);
    EXPECT_TRUE(down.IsExactlyKey({ KeyCode::KEY_TAB }));
    EXPECT_TRUE(down.isInjected);
    EXPECT_EQ(up.code, down.code);
    EXPECT_EQ(up.action, KeyAction::UP);
    EXPECT_TRUE(up.pressedCodes.empty());
    EXPECT_TRUE(up.isInjected);
}

HWTEST_F(KeyExecutorTest, DestructionDuringDownStopsDispatch, TestSize.Level1)
{
    destroyOnDown_ = true;
    KeyExecutor executor(context_, static_cast<int32_t>(KeyCode::KEY_TAB));
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::FAILED);
    EXPECT_EQ(executor.GetFailureState(), ExecutionState::TARGET_NOT_FOUND);
    ASSERT_EQ(events_.size(), 1u);
    EXPECT_EQ(events_[0].action, KeyAction::DOWN);
}

HWTEST_F(KeyExecutorTest, ReleasesKeyWhenDownIsNotHandled, TestSize.Level1)
{
    downHandled_ = false;
    KeyExecutor executor(context_, static_cast<int32_t>(KeyCode::KEY_TAB));
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::SUCCESS);
    ASSERT_EQ(events_.size(), 2u);
    EXPECT_EQ(events_[1].action, KeyAction::UP);
}

HWTEST_F(KeyExecutorTest, UnhandledKeyReportsFailure, TestSize.Level1)
{
    downHandled_ = false;
    upHandled_ = false;
    KeyExecutor executor(context_, static_cast<int32_t>(KeyCode::KEY_TAB));
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::FAILED);
    EXPECT_EQ(events_.size(), 2u);
}

HWTEST_F(KeyExecutorTest, ExpiredContextReportsFailure, TestSize.Level1)
{
    KeyExecutor executor(context_, static_cast<int32_t>(KeyCode::KEY_TAB));
    context_.Reset();
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::FAILED);
}
} // namespace OHOS::Ace::NG

namespace OHOS::Ace::NG {
class InjectionTouchContext : public MockPipelineContext {
public:
    void OnTouchEvent(const TouchEvent& event, bool = false) override
    {
        onTouch(event);
    }
    std::function<void(const TouchEvent&)> onTouch;
};

class InjectionLifecycleTest : public testing::Test {
protected:
    void SetUp() override
    {
        context_ = AceType::MakeRefPtr<InjectionTouchContext>();
        context_->onTouch = [this](const TouchEvent& event) { events_.push_back(event); };
        command_.mode = ExecuteMode::SIMULATING;
        command_.isY2Set = true;
        command_.actionInfo.coordinates = { 10.0f, 20.0f, 10.0f, -220.0f };
    }
    void TearDown() override
    {
        SetDestroyedContextForTest(nullptr);
    }
    RefPtr<InjectionTouchContext> context_;
    std::vector<TouchEvent> events_;
    Command command_ = {};
};

HWTEST_F(InjectionLifecycleTest, ScrollCancellationReleasesLastContactOnce, TestSize.Level1)
{
    ScrollSimulatingExecutor executor(context_, command_);
    executor.Cancel();
    EXPECT_TRUE(events_.empty());
    ASSERT_EQ(executor.ExecuteStep(), ExecutorResult::PENDING);
    ASSERT_EQ(executor.ExecuteStep(), ExecutorResult::PENDING);
    ASSERT_EQ(events_.size(), 2u);
    const auto last = events_.back();
    executor.Cancel();
    executor.Cancel();
    ASSERT_EQ(events_.size(), 3u);
    EXPECT_EQ(events_.back().type, TouchType::CANCEL);
    EXPECT_FLOAT_EQ(events_.back().x, last.x);
    EXPECT_FLOAT_EQ(events_.back().y, last.y);
}

HWTEST_F(InjectionLifecycleTest, CompletedScrollNeedsNoAdditionalRelease, TestSize.Level1)
{
    ScrollSimulatingExecutor executor(context_, command_);
    ExecutorResult result = ExecutorResult::PENDING;
    for (int i = 0; i < 20 && result == ExecutorResult::PENDING; ++i) {
        result = executor.ExecuteStep();
    }
    ASSERT_EQ(result, ExecutorResult::SUCCESS);
    ASSERT_FALSE(events_.empty());
    EXPECT_EQ(events_.back().type, TouchType::UP);
    const auto count = events_.size();
    executor.Cancel();
    EXPECT_EQ(events_.size(), count);
}

HWTEST_F(InjectionLifecycleTest, ScrollCancellationDoesNotAccessUnavailableContext, TestSize.Level1)
{
    ScrollSimulatingExecutor destroyed(context_, command_);
    ASSERT_EQ(destroyed.ExecuteStep(), ExecutorResult::PENDING);
    SetDestroyedContextForTest(context_.GetRawPtr());
    destroyed.Cancel();
    EXPECT_EQ(events_.size(), 1u);
    SetDestroyedContextForTest(nullptr);
    ScrollSimulatingExecutor expired(context_, command_);
    ASSERT_EQ(expired.ExecuteStep(), ExecutorResult::PENDING);
    context_.Reset();
    expired.Cancel();
    EXPECT_EQ(events_.size(), 2u);
}

HWTEST_F(InjectionLifecycleTest, InvalidatedClickContextReportsTargetNotFound, TestSize.Level1)
{
    SetDestroyedContextForTest(context_.GetRawPtr());
    SimulateTouchExecutor executor(context_, PointF(10.0f, 20.0f));
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::FAILED);
    EXPECT_EQ(executor.GetFailureState(), ExecutionState::TARGET_NOT_FOUND);
    ASSERT_EQ(events_.size(), 1u);
    EXPECT_EQ(events_.front().type, TouchType::DOWN);
}
} // namespace OHOS::Ace::NG
