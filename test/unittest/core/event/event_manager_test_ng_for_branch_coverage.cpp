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

#include "test/unittest/core/event/event_manager_test_ng.h"

#include "core/components_ng/base/node_sensitive_input.h"
#include "core/components_ng/event/input_event_hub.h"
#include "core/components_ng/gestures/recognizers/click_recognizer.h"
#include "core/components_ng/gestures/recognizers/parallel_recognizer.h"
#include "core/event/pointer_event.h"
#include "test/mock/adapter/ohos/osal/mock_input_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
// The unit of an event handle id in the framework, kept in sync with EVENT_HANDLE of event_manager.cpp.
constexpr int32_t EVENT_HANDLE_UNIT = 100000;
constexpr int32_t POINTER_ID = 10;
constexpr int32_t MISSING_POINTER_ID = 12;
constexpr int64_t SAMPLE_TIME = 1000;

/**
 * A touch target whose dispatch and handle results can be switched for each test step.
 */
class BranchTouchEventTarget final : public MockTouchEventTarget {
public:
    bool DispatchEvent(const TouchEvent& point) override
    {
        return dispatchResult;
    }

    bool HandleEvent(const TouchEvent& point) override
    {
        return handleResult;
    }

    bool dispatchResult = true;
    bool handleResult = true;
};

TimeStamp MakeTimeStamp(int64_t nanoseconds)
{
    return TimeStamp(std::chrono::nanoseconds(nanoseconds));
}

MouseEvent MakeMouseEventAt(int64_t nanoseconds, int32_t displayId = 0)
{
    MouseEvent event;
    event.time = MakeTimeStamp(nanoseconds);
    event.targetDisplayId = displayId;
    return event;
}

DragPointerEvent MakePointerEventAt(int64_t nanoseconds)
{
    DragPointerEvent event;
    event.time = MakeTimeStamp(nanoseconds);
    return event;
}

AxisEvent MakeAxisEvent(AxisAction action)
{
    AxisEvent event;
    event.id = POINTER_ID;
    event.action = action;
    return event;
}

RefPtr<FrameNode> MakeNode(const char* tag, AgentControlMode mode)
{
    auto node = FrameNode::CreateFrameNode(
        tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    node->SetAgentControlMode(mode);
    return node;
}

TouchTestResult MakeAgentTouch(TouchEvent& event)
{
    event.id = POINTER_ID;
    event.sourceType = SourceType::TOUCH;
    event.sourceTool = SourceTool::FINGER;
    event.primitiveSourceTool = SourceTool::FINGER;
    event.isAgent = true;
    return TouchTestResult();
}
} // namespace

class EventManagerTestBranchNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

void EventManagerTestBranchNg::SetUpTestSuite()
{
    MockContainer::SetUp();
    MockContainer::Current()->pipelineContext_ = nullptr;
    MOCK_TASK_EXECUTOR = AceType::MakeRefPtr<MockTaskExecutor>();
}

void EventManagerTestBranchNg::TearDownTestSuite()
{
    MockContainer::TearDown();
}

/**
 * @tc.name: EventManagerBranchTest001
 * @tc.desc: The results of a single event handle are cleared when referees with a strategy exist
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest001, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);

    /**
     * @tc.steps: step1. no referee with a strategy is registered
     * @tc.expected: every result is cleared
     */
    eventManager->axisTouchTestResults_[POINTER_ID] = {};
    eventManager->touchTestResults_[POINTER_ID] = {};
    eventManager->agentTouchStates_[POINTER_ID] = std::make_shared<AgentGestureState>();
    eventManager->downFingerIds_[POINTER_ID] = POINTER_ID;
    eventManager->AxisTouchTestResultsClear(0);
    eventManager->TouchTestResultsClear(0);
    eventManager->DownFingerIdsClear(0);
    EXPECT_TRUE(eventManager->axisTouchTestResults_.empty());
    EXPECT_TRUE(eventManager->touchTestResults_.empty());
    EXPECT_TRUE(eventManager->agentTouchStates_.empty());
    EXPECT_TRUE(eventManager->downFingerIds_.empty());

    /**
     * @tc.steps: step2. two event handles use different referees
     * @tc.expected: only the results of the given event handle are cleared
     */
    auto firstReferee = AceType::MakeRefPtr<GestureReferee>();
    auto secondReferee = AceType::MakeRefPtr<GestureReferee>();
    ASSERT_NE(firstReferee, nullptr);
    ASSERT_NE(secondReferee, nullptr);
    eventManager->postEventRefereeWithStrategyNG_[0] = firstReferee;
    eventManager->postEventRefereeWithStrategyNG_[1] = secondReferee;
    eventManager->axisTouchTestResults_[POINTER_ID] = {};
    eventManager->axisTouchTestResults_[EVENT_HANDLE_UNIT + POINTER_ID] = {};
    eventManager->touchTestResults_[POINTER_ID] = {};
    eventManager->touchTestResults_[EVENT_HANDLE_UNIT + POINTER_ID] = {};
    eventManager->agentTouchStates_[POINTER_ID] = std::make_shared<AgentGestureState>();
    eventManager->agentTouchStates_[EVENT_HANDLE_UNIT + POINTER_ID] = std::make_shared<AgentGestureState>();
    eventManager->downFingerIds_[POINTER_ID] = POINTER_ID;
    eventManager->downFingerIds_[EVENT_HANDLE_UNIT + POINTER_ID] = POINTER_ID;
    eventManager->AxisTouchTestResultsClear(POINTER_ID);
    eventManager->TouchTestResultsClear(POINTER_ID);
    eventManager->DownFingerIdsClear(POINTER_ID);
    EXPECT_EQ(eventManager->axisTouchTestResults_.size(), 1);
    EXPECT_EQ(eventManager->touchTestResults_.size(), 1);
    EXPECT_EQ(eventManager->agentTouchStates_.size(), 1);
    EXPECT_EQ(eventManager->downFingerIds_.size(), 1);
    EXPECT_EQ(eventManager->axisTouchTestResults_.count(EVENT_HANDLE_UNIT + POINTER_ID), 1);
}

/**
 * @tc.name: EventManagerBranchTest002
 * @tc.desc: EraseEventRefereeWithStrategy removes every handle that shares the referee of the event handle
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest002, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto firstReferee = AceType::MakeRefPtr<GestureReferee>();
    auto secondReferee = AceType::MakeRefPtr<GestureReferee>();
    ASSERT_NE(firstReferee, nullptr);
    ASSERT_NE(secondReferee, nullptr);
    eventManager->postEventRefereeWithStrategyNG_[0] = firstReferee;
    eventManager->postEventRefereeWithStrategyNG_[1] = firstReferee;
    eventManager->postEventRefereeWithStrategyNG_[2] = secondReferee;

    /**
     * @tc.steps: step1. the event handle has no referee
     * @tc.expected: nothing is erased
     */
    TouchEvent point;
    point.eventHandleId = 3 * EVENT_HANDLE_UNIT + 5;
    eventManager->EraseEventRefereeWithStrategy(point);
    EXPECT_EQ(eventManager->postEventRefereeWithStrategyNG_.size(), 3);

    /**
     * @tc.steps: step2. the event handle shares its referee with another handle
     * @tc.expected: both handles of that referee are erased and the other referee is kept
     */
    point.eventHandleId = EVENT_HANDLE_UNIT;
    eventManager->EraseEventRefereeWithStrategy(point);
    EXPECT_EQ(eventManager->postEventRefereeWithStrategyNG_.size(), 1);
    EXPECT_EQ(eventManager->postEventRefereeWithStrategyNG_.count(2), 1);
}

/**
 * @tc.name: EventManagerBranchTest003
 * @tc.desc: The latest point of mouse and drag pointer events is picked by the smallest time gap
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest003, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto later = MakeMouseEventAt(SAMPLE_TIME + 100);
    auto farLater = MakeMouseEventAt(SAMPLE_TIME + 200);
    auto nearestLater = MakeMouseEventAt(SAMPLE_TIME + 50);
    auto earlier = MakeMouseEventAt(SAMPLE_TIME - 100);
    auto nearestEarlier = MakeMouseEventAt(SAMPLE_TIME - 3);

    /**
     * @tc.steps: step1. the sample time lies between the events
     * @tc.expected: the event with the smallest gap is returned
     */
    auto result = eventManager->GetMouseLatestPoint(
        { later, farLater, nearestLater, earlier, nearestEarlier }, SAMPLE_TIME);
    EXPECT_EQ(result.time, nearestEarlier.time);
    auto pointerResult = eventManager->GetPointerLatestPoint(
        { MakePointerEventAt(SAMPLE_TIME + 100), MakePointerEventAt(SAMPLE_TIME + 200),
            MakePointerEventAt(SAMPLE_TIME + 50), MakePointerEventAt(SAMPLE_TIME - 100),
            MakePointerEventAt(SAMPLE_TIME - 3) },
        SAMPLE_TIME);
    EXPECT_EQ(pointerResult.time, MakeTimeStamp(SAMPLE_TIME - 3));

    /**
     * @tc.steps: step2. an event matches the sample time exactly, or no event exists
     * @tc.expected: the matching event or a default event is returned
     */
    auto exact = MakeMouseEventAt(SAMPLE_TIME);
    result = eventManager->GetMouseLatestPoint({ exact, later }, SAMPLE_TIME);
    EXPECT_EQ(result.time, exact.time);
    result = eventManager->GetMouseLatestPoint({}, SAMPLE_TIME);
    EXPECT_EQ(result.time, TimeStamp());
    pointerResult = eventManager->GetPointerLatestPoint({ MakePointerEventAt(SAMPLE_TIME) }, SAMPLE_TIME);
    EXPECT_EQ(pointerResult.time, MakeTimeStamp(SAMPLE_TIME));
    pointerResult = eventManager->GetPointerLatestPoint({}, SAMPLE_TIME);
    EXPECT_EQ(pointerResult.time, TimeStamp());

    /**
     * @tc.steps: step3. the history and the current events, or the current events alone, target different displays
     * @tc.expected: the latest current event is returned without interpolation
     */
    std::vector<MouseEvent> history { MakeMouseEventAt(900, 1), MakeMouseEventAt(950, 2) };
    std::vector<MouseEvent> current { MakeMouseEventAt(SAMPLE_TIME, 1) };
    auto resampled = eventManager->GetResampleMouseEvent(history, current, SAMPLE_TIME);
    EXPECT_EQ(resampled.time, current.front().time);
    history = { MakeMouseEventAt(900, 1) };
    current = { MakeMouseEventAt(SAMPLE_TIME, 1), MakeMouseEventAt(SAMPLE_TIME, 2) };
    resampled = eventManager->GetResampleMouseEvent(history, current, SAMPLE_TIME);
    EXPECT_EQ(resampled.time, current.front().time);
}

/**
 * @tc.name: EventManagerBranchTest004
 * @tc.desc: The hover and mouse test results are printed for empty and non-empty results
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest004, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    HoverTestResult hoverResults;
    eventManager->LogPrintLastHoverTestResultsEntry(hoverResults);
    eventManager->LogPrintCurrHoverTestResultsEntry(hoverResults);
    hoverResults.emplace_back(AceType::MakeRefPtr<HoverEventTarget>("hover", POINTER_ID));
    eventManager->LogPrintLastHoverTestResultsEntry(hoverResults);
    eventManager->LogPrintCurrHoverTestResultsEntry(hoverResults);
    eventManager->lastHoverTestResultsMap_[POINTER_ID] = hoverResults;
    eventManager->currHoverTestResultsMap_[POINTER_ID] = hoverResults;
    eventManager->LogPrintLastHoverTestResults();
    eventManager->LogPrintCurrHoverTestResults();
    MouseTestResult mouseResults;
    eventManager->LogPrintCurrMouseTestResultsEntry(mouseResults);
    mouseResults.emplace_back(AceType::MakeRefPtr<MouseEventTarget>("mouse", POINTER_ID));
    eventManager->LogPrintCurrMouseTestResultsEntry(mouseResults);
    EXPECT_EQ(hoverResults.front()->GetNodeId(), POINTER_ID);
}

/**
 * @tc.name: EventManagerBranchTest005
 * @tc.desc: Drag touch event listeners are notified, replaced and removed
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest005, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    int32_t calls = 0;
    TouchEvent event;

    /**
     * @tc.steps: step1. no listener is registered
     * @tc.expected: nothing happens
     */
    eventManager->NotifyDragTouchEventListener(event);

    /**
     * @tc.steps: step2. one listener with and one without a callback are registered
     * @tc.expected: only the listener with a callback is called
     */
    eventManager->RegisterDragTouchEventListener(1, [&calls](const TouchEvent&) { ++calls; });
    eventManager->RegisterDragTouchEventListener(2, nullptr);
    eventManager->NotifyDragTouchEventListener(event);
    EXPECT_EQ(calls, 1);

    /**
     * @tc.steps: step3. an unknown and a registered listener are removed
     * @tc.expected: the registered listener is not called any more
     */
    eventManager->UnRegisterDragTouchEventListener(3);
    eventManager->UnRegisterDragTouchEventListener(1);
    eventManager->NotifyDragTouchEventListener(event);
    EXPECT_EQ(calls, 1);
    EXPECT_EQ(eventManager->dragTouchEventListener_.size(), 1);
}

/**
 * @tc.name: EventManagerBranchTest006
 * @tc.desc: Touchpad interaction listeners need a node and a callback and replace an older listener
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest006, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = MakeNode("touchpad", AgentControlMode::ALLOW);
    ASSERT_NE(node, nullptr);
    int32_t calls = 0;

    /**
     * @tc.steps: step1. a listener without a node and a listener without a callback
     * @tc.expected: both listeners are ignored
     */
    eventManager->AddTouchpadInteractionListenerInner(1, TouchpadInteractionListener {});
    TouchpadInteractionListener listener;
    listener.frameNode = AceType::WeakClaim(AceType::RawPtr(node));
    eventManager->AddTouchpadInteractionListenerInner(1, std::move(listener));
    EXPECT_TRUE(eventManager->touchpadInteractionListeners_.empty());

    /**
     * @tc.steps: step2. a complete listener is registered and then replaced
     * @tc.expected: only the replacing callback is called
     */
    listener.frameNode = AceType::WeakClaim(AceType::RawPtr(node));
    listener.callback = [&calls](const PointF&) { ++calls; };
    eventManager->AddTouchpadInteractionListenerInner(1, std::move(listener));
    TouchpadInteractionListener replacement;
    replacement.frameNode = AceType::WeakClaim(AceType::RawPtr(node));
    replacement.callback = [&calls](const PointF&) { calls += 2; };
    eventManager->AddTouchpadInteractionListenerInner(1, std::move(replacement));
    eventManager->touchpadInteractionListeners_[1].callback(PointF());
    EXPECT_EQ(calls, 2);

    /**
     * @tc.steps: step3. an unknown and the registered listener are unregistered
     * @tc.expected: the registered listener is removed
     */
    eventManager->UnregisterTouchpadInteractionListenerInner(2);
    EXPECT_EQ(eventManager->touchpadInteractionListeners_.size(), 1);
    eventManager->UnregisterTouchpadInteractionListenerInner(1);
    EXPECT_TRUE(eventManager->touchpadInteractionListeners_.empty());
}

/**
 * @tc.name: EventManagerBranchTest007
 * @tc.desc: A single button release keeps the hit node while another button of the pointer is pressed
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest007, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = MakeNode("mouse", AgentControlMode::ALLOW);
    ASSERT_NE(node, nullptr);
    PressMouseInfo leftKey { POINTER_ID, MouseButton::LEFT_BUTTON };
    PressMouseInfo rightKey { POINTER_ID, MouseButton::RIGHT_BUTTON };
    eventManager->pressMouseTestResultsMap_[leftKey] = {};
    eventManager->agentMouseStates_[rightKey] = std::make_shared<AgentGestureState>();
    eventManager->mouseInputHitNodes_[POINTER_ID] = AceType::WeakClaim(AceType::RawPtr(node));

    /**
     * @tc.steps: step1. the right button is still pressed
     * @tc.expected: the results of the left button are dropped and the hit node is kept
     */
    eventManager->DoSingleMouseActionRelease(leftKey);
    EXPECT_TRUE(eventManager->pressMouseTestResultsMap_.empty());
    EXPECT_EQ(eventManager->mouseInputHitNodes_.count(POINTER_ID), 1);

    /**
     * @tc.steps: step2. no other button is pressed
     * @tc.expected: the hit node is removed
     */
    eventManager->agentMouseStates_.clear();
    eventManager->DoSingleMouseActionRelease(leftKey);
    EXPECT_EQ(eventManager->mouseInputHitNodes_.count(POINTER_ID), 0);
}

/**
 * @tc.name: EventManagerBranchTest008
 * @tc.desc: An axis end event releases the axis results depending on the action, the pipeline and the referee
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest008, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto referee = eventManager->refereeNG_;
    ASSERT_NE(referee, nullptr);
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    bool useNewPipeline = container->useNewPipeline_;
    AxisEvent event;
    event.id = POINTER_ID;
    event.time = MakeTimeStamp(SAMPLE_TIME);
    event.sourceTool = SourceTool::TOUCHPAD;

    /**
     * @tc.steps: step1. the axis event begins, or ends a rotation gesture
     * @tc.expected: the axis results are kept
     */
    eventManager->axisTouchTestResults_[POINTER_ID] = {};
    event.action = AxisAction::BEGIN;
    eventManager->ProcessRefereeWithAxisEnd(event, referee);
    event.action = AxisAction::END;
    event.isRotationEvent = true;
    eventManager->ProcessRefereeWithAxisEnd(event, referee);
    EXPECT_EQ(eventManager->axisTouchTestResults_.size(), 1);

    /**
     * @tc.steps: step2. the axis event ends on the new pipeline, with and without a referee
     * @tc.expected: the axis results are removed
     */
    event.isRotationEvent = false;
    container->useNewPipeline_ = true;
    eventManager->ProcessRefereeWithAxisEnd(event, referee);
    EXPECT_TRUE(eventManager->axisTouchTestResults_.empty());
    event.action = AxisAction::NONE;
    eventManager->ProcessRefereeWithAxisEnd(event, nullptr);

    /**
     * @tc.steps: step3. the axis event is cancelled on the old pipeline
     * @tc.expected: the axis results are removed and the event is remembered
     */
    event.action = AxisAction::CANCEL;
    container->useNewPipeline_ = false;
    eventManager->axisTouchTestResults_[POINTER_ID] = {};
    eventManager->ProcessRefereeWithAxisEnd(event, referee);
    EXPECT_TRUE(eventManager->axisTouchTestResults_.empty());
    EXPECT_EQ(eventManager->lastAxisEvent_.action, AxisAction::CANCEL);
    container->useNewPipeline_ = useNewPipeline;

    /**
     * @tc.steps: step4. an axis event of every action is converted to a touch event
     * @tc.expected: the axis action maps to the matching touch type
     */
    EXPECT_EQ(eventManager->ConvertAxisEventToTouchEvent(MakeAxisEvent(AxisAction::BEGIN)).type, TouchType::DOWN);
    EXPECT_EQ(eventManager->ConvertAxisEventToTouchEvent(MakeAxisEvent(AxisAction::UPDATE)).type, TouchType::MOVE);
    EXPECT_EQ(eventManager->ConvertAxisEventToTouchEvent(MakeAxisEvent(AxisAction::END)).type, TouchType::UP);
    EXPECT_EQ(eventManager->ConvertAxisEventToTouchEvent(MakeAxisEvent(AxisAction::CANCEL)).type, TouchType::CANCEL);
    EXPECT_EQ(
        eventManager->ConvertAxisEventToTouchEvent(MakeAxisEvent(AxisAction::NONE)).type, TouchType::UNKNOWN);
}

/**
 * @tc.name: EventManagerBranchTest009
 * @tc.desc: An up event without a matching down event cleans the referee and counts the error
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest009, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    TouchEvent touchEvent;
    touchEvent.id = POINTER_ID;
    touchEvent.type = TouchType::UP;

    /**
     * @tc.steps: step1. the event is falsified or is not an up event
     * @tc.expected: nothing happens
     */
    touchEvent.isFalsified = true;
    eventManager->CheckUpEvent(touchEvent);
    touchEvent.isFalsified = false;
    touchEvent.type = TouchType::MOVE;
    eventManager->CheckUpEvent(touchEvent);
    EXPECT_EQ(eventManager->upEventErrorCnt_, 0);

    /**
     * @tc.steps: step2. a down event was received for the finger
     * @tc.expected: the finger is forgotten
     */
    touchEvent.type = TouchType::UP;
    eventManager->downFingerIds_[POINTER_ID] = POINTER_ID;
    eventManager->CheckUpEvent(touchEvent);
    EXPECT_TRUE(eventManager->downFingerIds_.empty());

    /**
     * @tc.steps: step3. no down event was received, once without and once with an event handle
     * @tc.expected: the error is counted and the second one is reported before it is counted again
     */
    eventManager->CheckUpEvent(touchEvent);
    EXPECT_EQ(eventManager->upEventErrorCnt_, 1);
    eventManager->CheckUpEvent(touchEvent);
    EXPECT_EQ(eventManager->upEventErrorCnt_, 1);
    touchEvent.eventHandleId = EVENT_HANDLE_UNIT;
    touchEvent.isNewReferee = true;
    eventManager->CheckUpEvent(touchEvent);
    EXPECT_EQ(eventManager->postEventRefereeWithStrategyNG_.size(), 1);
}

/**
 * @tc.name: EventManagerBranchTest010
 * @tc.desc: Only recognizers that are neither null, groups nor registered escape to the event manager
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest010, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    eventManager->RegisterEscapeRecognizer(nullptr);
    auto click = AceType::MakeRefPtr<ClickRecognizer>();
    ASSERT_NE(click, nullptr);

    /**
     * @tc.steps: step1. a recognizer is registered twice
     * @tc.expected: the recognizer is registered once
     */
    eventManager->RegisterEscapeRecognizer(click);
    eventManager->RegisterEscapeRecognizer(click);
    EXPECT_EQ(eventManager->escapeRecognizers_.size(), 1);

    /**
     * @tc.steps: step2. a recognizer group is registered
     * @tc.expected: the group is not registered
     */
    auto group = AceType::MakeRefPtr<ParallelRecognizer>(std::vector<RefPtr<NGGestureRecognizer>> { click });
    ASSERT_NE(group, nullptr);
    eventManager->RegisterEscapeRecognizer(group);
    EXPECT_EQ(eventManager->escapeRecognizers_.size(), 1);

    /**
     * @tc.steps: step3. a recognizer that belongs to a group is registered
     * @tc.expected: the recognizer is registered
     */
    auto grouped = AceType::MakeRefPtr<ClickRecognizer>();
    ASSERT_NE(grouped, nullptr);
    auto owner = AceType::MakeRefPtr<ParallelRecognizer>(std::vector<RefPtr<NGGestureRecognizer>> { grouped });
    ASSERT_NE(owner, nullptr);
    eventManager->RegisterEscapeRecognizer(grouped);
    EXPECT_EQ(eventManager->escapeRecognizers_.size(), 2);
}

/**
 * @tc.name: EventManagerBranchTest011
 * @tc.desc: Touch events reach the targets of a finger on both pipelines and are stopped by a target that denies
 *           the agent
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest011, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    bool useNewPipeline = container->useNewPipeline_;
    bool permission = MockInputManager::controlComponentPermissionGranted;
    auto first = AceType::MakeRefPtr<BranchTouchEventTarget>();
    auto second = AceType::MakeRefPtr<BranchTouchEventTarget>();
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    auto hitNode = MakeNode("hit", AgentControlMode::ALLOW);
    auto denyNode = MakeNode("deny", AgentControlMode::DENY);
    ASSERT_NE(hitNode, nullptr);
    ASSERT_NE(denyNode, nullptr);
    second->AttachFrameNode(hitNode);
    eventManager->touchTestResults_[POINTER_ID] = { first, second };
    TouchEvent point;
    point.id = POINTER_ID;
    point.type = TouchType::DOWN;

    /**
     * @tc.steps: step1. the last target refuses the multi container event
     * @tc.expected: the dispatch fails and the node of the target is reported
     */
    second->dispatchResult = false;
    EXPECT_FALSE(eventManager->DispatchMultiContainerEvent(point));

    /**
     * @tc.steps: step2. a target without a node refuses the multi container event
     * @tc.expected: the dispatch fails
     */
    first->dispatchResult = false;
    second->dispatchResult = true;
    second->AttachFrameNode(WeakPtr<NG::FrameNode>());
    EXPECT_FALSE(eventManager->DispatchMultiContainerEvent(point));

    /**
     * @tc.steps: step3. every target accepts the event
     * @tc.expected: the dispatch succeeds
     */
    first->dispatchResult = true;
    EXPECT_TRUE(eventManager->DispatchMultiContainerEvent(point));

    /**
     * @tc.steps: step4. the old pipeline handles an event of the agent whose target denies the agent
     * @tc.expected: the dispatch to the targets stops at the denying target
     */
    container->useNewPipeline_ = false;
    MockInputManager::controlComponentPermissionGranted = true;
    MockInputManager::controlComponentPermissionCache.reset();
    second->AttachFrameNode(denyNode);
    eventManager->agentTouchStates_[POINTER_ID] = std::make_shared<AgentGestureState>();
    point.isAgent = true;
    point.sourceType = SourceType::TOUCH;
    point.sourceTool = SourceTool::FINGER;
    point.primitiveSourceTool = SourceTool::FINGER;
    EXPECT_TRUE(eventManager->DispatchTouchEventToPipelines(point, true));
    eventManager->DispatchTouchEventInOldPipeline(point, true);
    eventManager->DispatchTouchEventInOldPipeline(point, false);
    MockInputManager::controlComponentPermissionGranted = permission;
    MockInputManager::controlComponentPermissionCache.reset();

    /**
     * @tc.steps: step5. the old pipeline handles a human event
     * @tc.expected: the dispatch stops at a target that handles the event and reaches every target otherwise
     */
    point.isAgent = false;
    second->handleResult = false;
    eventManager->DispatchTouchEventInOldPipeline(point, true);
    second->handleResult = true;
    eventManager->DispatchTouchEventInOldPipeline(point, true);

    /**
     * @tc.steps: step6. the new pipeline receives a cancel that starts a drag
     * @tc.expected: the dispatch stops after the recognizers of the drag begin are cleaned
     */
    container->useNewPipeline_ = true;
    point.type = TouchType::CANCEL;
    point.pullType = TouchType::PULL_MOVE;
    EXPECT_FALSE(eventManager->DispatchTouchEventToPipelines(point, true));

    /**
     * @tc.steps: step7. the targets of a pen stylus are cleared without an event handle, with a missing referee
     *           and with a new referee
     * @tc.expected: the agent touch state of the finger is gone
     */
    TouchEvent penEvent;
    penEvent.id = POINTER_ID;
    eventManager->ClearTouchTestTargetForPenStylus(penEvent);
    penEvent.eventHandleId = 2 * EVENT_HANDLE_UNIT;
    penEvent.isNewReferee = false;
    eventManager->ClearTouchTestTargetForPenStylus(penEvent);
    penEvent.isNewReferee = true;
    eventManager->agentTouchStates_[POINTER_ID] = std::make_shared<AgentGestureState>();
    eventManager->downFingerIds_[POINTER_ID] = POINTER_ID;
    eventManager->ClearTouchTestTargetForPenStylus(penEvent);
    EXPECT_TRUE(eventManager->agentTouchStates_.empty());
    container->useNewPipeline_ = useNewPipeline;
}

/**
 * @tc.name: EventManagerBranchTest012
 * @tc.desc: The post event touch test and the phases of a touch event run with and without results
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest012, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto referee = eventManager->refereeNG_;
    ASSERT_NE(referee, nullptr);
    TouchEvent point;
    point.id = POINTER_ID;
    point.type = TouchType::DOWN;
    TouchTestResult targets;

    /**
     * @tc.steps: step1. the node is null, and a node without gestures
     * @tc.expected: the post event touch test reports no target
     */
    TouchRestrict touchRestrict;
    EXPECT_FALSE(eventManager->PostEventTouchTest(point, nullptr, touchRestrict));
    auto node = FrameNode::CreateFrameNode(
        "post", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    EXPECT_FALSE(eventManager->PostEventTouchTest(point, node, touchRestrict));
    EXPECT_EQ(eventManager->postEventTouchTestResults_.count(POINTER_ID), 1);

    /**
     * @tc.steps: step2. the down phase of a touch event and of a post event
     */
    eventManager->ProcessTouchEventDownPhase(point, targets, referee, point.id);
    eventManager->ProcessPostEventDownPhase(point, targets);

    /**
     * @tc.steps: step3. the finish phase runs for an up event while another post event result exists
     * @tc.expected: only the result of the finger is removed
     */
    point.type = TouchType::MOVE;
    eventManager->ProcessPostEventFinishPhase(point);
    eventManager->postEventTouchTestResults_[POINTER_ID + 1] = {};
    point.type = TouchType::UP;
    eventManager->ProcessPostEventFinishPhase(point);
    EXPECT_EQ(eventManager->postEventTouchTestResults_.size(), 1);

    /**
     * @tc.steps: step4. the finish phase runs for the last post event result
     * @tc.expected: no post event result is left
     */
    point.id = POINTER_ID + 1;
    point.type = TouchType::CANCEL;
    eventManager->ProcessPostEventFinishPhase(point);
    EXPECT_TRUE(eventManager->postEventTouchTestResults_.empty());
}

/**
 * @tc.name: EventManagerBranchTest013
 * @tc.desc: The agent touch state follows the touch type, the gesture context and the mouse derived flag
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest013, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    TouchEvent event;
    TouchTestResult targets = MakeAgentTouch(event);
    event.type = TouchType::DOWN;

    /**
     * @tc.steps: step1. a human touch, a stylus mouse mode and a source tool outside of the agent scope
     * @tc.expected: the touch is outside of the agent scope
     */
    event.isAgent = false;
    EXPECT_FALSE(eventManager->IsAgentTouchInScope(event));
    event.isAgent = true;
    EXPECT_TRUE(eventManager->IsAgentTouchInScope(event));
    event.isStylusMouseMode = true;
    EXPECT_FALSE(eventManager->IsAgentTouchInScope(event));
    event.isStylusMouseMode = false;
    event.sourceTool = SourceTool::PEN;
    EXPECT_FALSE(eventManager->IsAgentTouchInScope(event));
    event.sourceTool = SourceTool::FINGER;
    event.primitiveSourceTool = SourceTool::PEN;
    EXPECT_FALSE(eventManager->IsAgentTouchInScope(event));
    event.primitiveSourceTool = SourceTool::FINGER;

    /**
     * @tc.steps: step2. a touch that is not derived from a mouse: a move without a state, a down, a down with
     *           another gesture context, a down with the same context and a move with a state
     * @tc.expected: the state is created on down, replaced when the context differs and its deny flag is cleared
     */
    event.type = TouchType::MOVE;
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_TRUE(eventManager->agentTouchStates_.empty());
    event.type = TouchType::DOWN;
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_EQ(eventManager->agentTouchStates_.size(), 1);
    event.hasSafSessionId = true;
    event.safSessionId = 4;
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_EQ(eventManager->agentTouchStates_.size(), 1);
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_EQ(eventManager->agentTouchStates_.size(), 1);
    event.type = TouchType::MOVE;
    eventManager->agentTouchStates_[POINTER_ID]->hasDeny = true;
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_FALSE(eventManager->agentTouchStates_[POINTER_ID]->hasDeny);
    eventManager->agentTouchStates_.clear();
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_TRUE(eventManager->agentTouchStates_.empty());

    /**
     * @tc.steps: step3. a touch derived from a mouse: a move without a state, a down, a down while the touch is
     *           alive, a move after the touch ended and a down after the touch ended
     * @tc.expected: the state is created on down and replaced once the previous touch ended
     */
    event.sourceType = SourceType::MOUSE;
    event.type = TouchType::MOVE;
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_TRUE(eventManager->agentMouseStates_.empty());
    event.type = TouchType::DOWN;
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_EQ(eventManager->agentMouseStates_.size(), 1);
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_EQ(eventManager->agentMouseStates_.size(), 1);
    eventManager->agentMouseStates_.begin()->second->touchEnded = true;
    event.type = TouchType::MOVE;
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_TRUE(eventManager->agentMouseStates_.begin()->second->touchEnded);
    event.type = TouchType::DOWN;
    eventManager->PrepareAgentTouchState(event, targets);
    EXPECT_FALSE(eventManager->agentMouseStates_.begin()->second->touchEnded);
}

/**
 * @tc.name: EventManagerBranchTest014
 * @tc.desc: An agent touch is delivered depending on the stored state, the node and the control permission
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest014, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    TouchEvent event;
    MakeAgentTouch(event);
    auto allowNode = MakeNode("allow", AgentControlMode::ALLOW);
    auto denyNode = MakeNode("deny", AgentControlMode::DENY);
    ASSERT_NE(allowNode, nullptr);
    ASSERT_NE(denyNode, nullptr);
    bool permission = MockInputManager::controlComponentPermissionGranted;

    /**
     * @tc.steps: step1. a human touch, and an agent touch without a stored state
     * @tc.expected: the human touch is allowed and the agent touch is denied
     */
    event.isAgent = false;
    EXPECT_TRUE(eventManager->IsAgentTouchAllowed(event, denyNode));
    event.isAgent = true;
    EXPECT_FALSE(eventManager->IsAgentTouchAllowed(event, allowNode));

    /**
     * @tc.steps: step2. an agent touch with a stored state
     * @tc.expected: an allowing node and a missing node are allowed, a denying node is denied once the control
     *               component permission is granted
     */
    eventManager->agentTouchStates_[POINTER_ID] = std::make_shared<AgentGestureState>();
    EXPECT_TRUE(eventManager->IsAgentTouchAllowed(event, allowNode));
    EXPECT_TRUE(eventManager->IsAgentTouchAllowed(event, nullptr));
    // the control component permission is granted by default, without it every node is allowed
    MockInputManager::controlComponentPermissionGranted = false;
    MockInputManager::controlComponentPermissionCache.reset();
    EXPECT_TRUE(eventManager->IsAgentTouchAllowed(event, denyNode));
    // the node snapshot frozen without the permission is dropped so that the node is judged again
    eventManager->agentTouchStates_[POINTER_ID] = std::make_shared<AgentGestureState>();
    MockInputManager::controlComponentPermissionGranted = true;
    MockInputManager::controlComponentPermissionCache.reset();
    // a denying node is denied only if the deny decision of this environment applies
    EXPECT_EQ(eventManager->IsAgentTouchAllowed(event, denyNode),
        !eventManager->agentTouchStates_[POINTER_ID]->hasDeny);
    // the second call takes the hasDeny short cut of the state
    EXPECT_EQ(eventManager->IsAgentTouchAllowed(event, denyNode),
        !eventManager->agentTouchStates_[POINTER_ID]->hasDeny);
    MockInputManager::controlComponentPermissionGranted = permission;
    MockInputManager::controlComponentPermissionCache.reset();

    /**
     * @tc.steps: step3. a touch derived from a mouse without a stored mouse state
     * @tc.expected: the touch is denied
     */
    event.sourceType = SourceType::MOUSE;
    EXPECT_FALSE(eventManager->IsAgentTouchAllowed(event, allowNode));
}

/**
 * @tc.name: EventManagerBranchTest015
 * @tc.desc: The agent touch state and the hit node are erased when a touch ends
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest015, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = MakeNode("hit", AgentControlMode::ALLOW);
    ASSERT_NE(node, nullptr);
    TouchEvent point;
    point.id = POINTER_ID;
    point.type = TouchType::MOVE;
    eventManager->touchInputHitNodes_[POINTER_ID] = AceType::WeakClaim(AceType::RawPtr(node));

    /**
     * @tc.steps: step1. a move event
     * @tc.expected: nothing is erased
     */
    eventManager->EraseAgentTouchState(point);
    EXPECT_EQ(eventManager->touchInputHitNodes_.count(POINTER_ID), 1);

    /**
     * @tc.steps: step2. an up event without and with a stored touch state
     * @tc.expected: the hit node is erased in both cases and the state with it
     */
    point.type = TouchType::UP;
    eventManager->EraseAgentTouchState(point);
    EXPECT_EQ(eventManager->touchInputHitNodes_.count(POINTER_ID), 0);
    eventManager->agentTouchStates_[POINTER_ID] = std::make_shared<AgentGestureState>();
    eventManager->EraseAgentTouchState(point);
    EXPECT_TRUE(eventManager->agentTouchStates_.empty());

    /**
     * @tc.steps: step3. an up event derived from a mouse without a stored mouse state, with a touch that is still
     *           alive and with a mouse gesture that already ended
     * @tc.expected: the state is kept until the mouse gesture ended and the hit node follows the state
     */
    point.sourceType = SourceType::MOUSE;
    point.originalId = 0;
    PressMouseInfo key { POINTER_ID, MouseButton::LEFT_BUTTON };
    eventManager->mouseInputHitNodes_[POINTER_ID] = AceType::WeakClaim(AceType::RawPtr(node));
    eventManager->EraseAgentTouchState(point);
    EXPECT_EQ(eventManager->mouseInputHitNodes_.count(POINTER_ID), 0);
    eventManager->agentMouseStates_[key] = std::make_shared<AgentGestureState>();
    eventManager->EraseAgentTouchState(point);
    EXPECT_EQ(eventManager->agentMouseStates_.size(), 1);
    EXPECT_TRUE(eventManager->agentMouseStates_[key]->touchEnded);
    eventManager->agentMouseStates_[key]->mouseEnded = true;
    eventManager->EraseAgentTouchState(point);
    EXPECT_TRUE(eventManager->agentMouseStates_.empty());
}

/**
 * @tc.name: EventManagerBranchTest016
 * @tc.desc: A prepared touch event is dispatched with the default referee, with a new referee, without an upper
 *           referee and with a cancel that starts a drag
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest016, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    bool useNewPipeline = container->useNewPipeline_;
    TouchEvent event;
    event.id = POINTER_ID;
    TouchEvent point;
    point.id = POINTER_ID;
    point.type = TouchType::DOWN;
    TouchTestResult targets;

    /**
     * @tc.steps: step1. the event has no event handle
     * @tc.expected: the event is dispatched
     */
    eventManager->touchTestResults_[POINTER_ID] = {};
    EXPECT_TRUE(eventManager->DispatchPreparedTouchEvent(event, point, targets, true));

    /**
     * @tc.steps: step2. the event has an event handle without and with a new referee
     * @tc.expected: the event is dropped without an upper referee and dispatched with a new referee
     */
    event.eventHandleId = 2 * EVENT_HANDLE_UNIT;
    event.isNewReferee = false;
    EXPECT_FALSE(eventManager->DispatchPreparedTouchEvent(event, point, targets, true));
    event.isNewReferee = true;
    EXPECT_TRUE(eventManager->DispatchPreparedTouchEvent(event, point, targets, true));

    /**
     * @tc.steps: step3. the point is a cancel that starts a drag
     * @tc.expected: the dispatch ends after the drag begin cleanup
     */
    container->useNewPipeline_ = true;
    point.type = TouchType::CANCEL;
    point.pullType = TouchType::PULL_MOVE;
    EXPECT_TRUE(eventManager->DispatchPreparedTouchEvent(event, point, targets, true));
    container->useNewPipeline_ = useNewPipeline;
}

/**
 * @tc.name: EventManagerBranchTest017
 * @tc.desc: The agent key state is created on down, shared while the key is pressed and erased on up
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest017, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = MakeNode("key", AgentControlMode::ALLOW);
    ASSERT_NE(node, nullptr);
    std::vector<RefPtr<FrameNode>> nodes { node };
    KeyEvent event(KeyCode::KEY_ENTER, KeyAction::DOWN);

    /**
     * @tc.steps: step1. the key event does not belong to the agent
     * @tc.expected: no state is stored
     */
    eventManager->PrepareAgentKeyEvent(event, nodes);
    EXPECT_TRUE(eventManager->agentKeyStates_.empty());
    EXPECT_TRUE(eventManager->IsAgentKeyAllowed(event, node));

    /**
     * @tc.steps: step2. the agent presses and releases the key
     * @tc.expected: the key is allowed while the state exists
     */
    event.isAgent = true;
    eventManager->PrepareAgentKeyEvent(event, nodes);
    EXPECT_EQ(eventManager->agentKeyStates_.size(), 1);
    EXPECT_NE(eventManager->FindAgentKeyState(event), nullptr);
    EXPECT_TRUE(eventManager->IsAgentKeyAllowed(event, node));
    event.action = KeyAction::UP;
    eventManager->PrepareAgentKeyEvent(event, nodes);
    EXPECT_EQ(eventManager->agentKeyStates_.size(), 1);

    /**
     * @tc.steps: step3. a state without a decision
     * @tc.expected: the key is allowed and the state is kept
     */
    eventManager->agentKeyStates_.front().decision = nullptr;
    EXPECT_TRUE(eventManager->IsAgentKeyAllowed(event, node));
    eventManager->PrepareAgentKeyEvent(event, nodes);
    EXPECT_EQ(eventManager->agentKeyStates_.size(), 1);

    /**
     * @tc.steps: step4. the agent presses the key while a state of another caller exists for the same device
     *           and key code
     * @tc.expected: the stale state is replaced
     */
    EventManager::AgentKeyState stale;
    stale.deviceId = event.deviceId;
    stale.code = event.code;
    stale.callingUid = event.callingUid + 1;
    eventManager->agentKeyStates_.assign(1, stale);
    event.action = KeyAction::DOWN;
    eventManager->PrepareAgentKeyEvent(event, nodes);
    EXPECT_EQ(eventManager->agentKeyStates_.size(), 1);
    EXPECT_NE(eventManager->FindAgentKeyState(event), nullptr);

    /**
     * @tc.steps: step5. a human presses the key
     * @tc.expected: no state is added
     */
    event.isAgent = false;
    eventManager->PrepareAgentKeyEvent(event, nodes);
    EXPECT_EQ(eventManager->agentKeyStates_.size(), 1);

    /**
     * @tc.steps: step6. a human releases another key code
     * @tc.expected: the state is kept
     */
    event.action = KeyAction::UP;
    event.code = KeyCode::KEY_A;
    eventManager->FinishAgentKeyEvent(event);
    EXPECT_EQ(eventManager->agentKeyStates_.size(), 1);

    /**
     * @tc.steps: step7. the agent releases the key with another session, then a human releases the key twice
     * @tc.expected: the state of another session is kept, the human release erases the state
     */
    event.code = KeyCode::KEY_ENTER;
    event.isAgent = true;
    event.hasSafSessionId = true;
    eventManager->FinishAgentKeyEvent(event);
    EXPECT_EQ(eventManager->agentKeyStates_.size(), 1);
    event.isAgent = false;
    eventManager->FinishAgentKeyEvent(event);
    EXPECT_TRUE(eventManager->agentKeyStates_.empty());
    eventManager->FinishAgentKeyEvent(event);
    EXPECT_TRUE(eventManager->agentKeyStates_.empty());
}

/**
 * @tc.name: EventManagerBranchTest018
 * @tc.desc: A late touch event rechecks the touch test when the referee still tracks a gesture
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest018, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto referee = eventManager->refereeNG_;
    ASSERT_NE(referee, nullptr);
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        V2::BUTTON_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto click = AceType::MakeRefPtr<ClickRecognizer>();
    ASSERT_NE(click, nullptr);
    click->AttachFrameNode(frameNode);
    TouchEvent touchPoint;
    touchPoint.id = POINTER_ID;
    touchPoint.type = TouchType::MOVE;
    touchPoint.sourceType = SourceType::TOUCH;
    touchPoint.time = MakeTimeStamp(3000000000);
    eventManager->lastEventTime_ = MakeTimeStamp(0);
    TouchRestrict touchRestrict;
    Offset offset;

    /**
     * @tc.steps: step1. the event is late but the referee is ready
     * @tc.expected: nothing is rechecked
     */
    eventManager->CheckRefereeStateAndReTouchTest(touchPoint, frameNode, touchRestrict, offset, 1.0f, false);
    EXPECT_TRUE(referee->QueryAllDone());

    /**
     * @tc.steps: step2. the referee tracks a gesture of the finger and the previous result is appended
     * @tc.expected: the gesture is cancelled and the previous result is appended to the new result
     */
    click->BeginReferee(POINTER_ID, POINTER_ID);
    referee->AddGestureToScope(POINTER_ID, { click });
    eventManager->touchTestResults_[POINTER_ID] = { click };
    eventManager->CheckRefereeStateAndReTouchTest(touchPoint, frameNode, touchRestrict, offset, 1.0f, true);
    EXPECT_NE(eventManager->touchTestResults_.find(POINTER_ID), eventManager->touchTestResults_.end());

    /**
     * @tc.steps: step3. the referee tracks a gesture of the finger and the previous result is not appended
     * @tc.expected: the gesture is cancelled and the previous result is replaced by the new touch test
     */
    click->BeginReferee(POINTER_ID, POINTER_ID);
    referee->AddGestureToScope(POINTER_ID, { click });
    eventManager->CheckRefereeStateAndReTouchTest(touchPoint, frameNode, touchRestrict, offset, 1.0f, false);
    EXPECT_NE(eventManager->touchTestResults_.find(POINTER_ID), eventManager->touchTestResults_.end());

    /**
     * @tc.steps: step4. the event handle has no upper referee, and then uses a new referee
     * @tc.expected: the recheck stops without a referee and is skipped with the ready new referee
     */
    click->BeginReferee(POINTER_ID, POINTER_ID);
    referee->AddGestureToScope(POINTER_ID, { click });
    touchPoint.eventHandleId = 2 * EVENT_HANDLE_UNIT;
    touchPoint.isNewReferee = false;
    eventManager->CheckRefereeStateAndReTouchTest(touchPoint, frameNode, touchRestrict, offset, 1.0f, false);
    touchPoint.isNewReferee = true;
    eventManager->CheckRefereeStateAndReTouchTest(touchPoint, frameNode, touchRestrict, offset, 1.0f, false);
    EXPECT_NE(eventManager->postEventRefereeWithStrategyNG_.count(2), 0);

    /**
     * @tc.steps: step5. the event handle shares the default referee
     * @tc.expected: the gesture of the default referee is cancelled
     */
    touchPoint.eventHandleId = EVENT_HANDLE_UNIT;
    touchPoint.isNewReferee = false;
    eventManager->CheckRefereeStateAndReTouchTest(touchPoint, frameNode, touchRestrict, offset, 1.0f, false);
    EXPECT_EQ(eventManager->postEventRefereeWithStrategyNG_[1], referee);
}

/**
 * @tc.name: EventManagerBranchTest019
 * @tc.desc: The referee cleanup before a post event touch test depends on the results, the fingers and the
 *           gestures of the referee
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest019, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto referee = eventManager->refereeNG_;
    ASSERT_NE(referee, nullptr);
    auto otherReferee = AceType::MakeRefPtr<GestureReferee>();
    ASSERT_NE(otherReferee, nullptr);
    auto click = AceType::MakeRefPtr<ClickRecognizer>();
    ASSERT_NE(click, nullptr);
    TouchEvent touchPoint;
    touchPoint.id = POINTER_ID;

    /**
     * @tc.steps: step1. no result and no finger is stored
     * @tc.expected: the referee is cleaned completely
     */
    eventManager->CleanRefereeBeforeTouchTestForPost(touchPoint, referee);
    EXPECT_TRUE(eventManager->downFingerIds_.empty());

    /**
     * @tc.steps: step2. a touch result belongs to the referee and a finger of the event handle is down
     * @tc.expected: the referee and the finger are kept
     */
    eventManager->postEventRefereeWithStrategyNG_[0] = referee;
    eventManager->touchTestResults_[POINTER_ID] = {};
    eventManager->downFingerIds_[POINTER_ID] = POINTER_ID;
    eventManager->CleanRefereeBeforeTouchTestForPost(touchPoint, referee);
    EXPECT_EQ(eventManager->downFingerIds_.size(), 1);

    /**
     * @tc.steps: step3. the touch result belongs to another referee
     * @tc.expected: the referee is cleaned and the finger is kept
     */
    eventManager->postEventRefereeWithStrategyNG_[0] = otherReferee;
    eventManager->CleanRefereeBeforeTouchTestForPost(touchPoint, referee);
    EXPECT_EQ(eventManager->downFingerIds_.size(), 1);

    /**
     * @tc.steps: step4. the referee tracks a gesture of the finger
     * @tc.expected: nothing is cleaned
     */
    // a detecting recognizer still counts as done, a pending one does not
    click->OnPending();
    referee->AddGestureToScope(POINTER_ID, { click });
    eventManager->CleanRefereeBeforeTouchTestForPost(touchPoint, referee);
    EXPECT_FALSE(referee->QueryAllDone());
}

/**
 * @tc.name: EventManagerBranchTest020
 * @tc.desc: The touch info dump is switched on and off and printed as text and as json
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest020, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    std::vector<std::string> params { "touch", "-b" };

    /**
     * @tc.steps: step1. the dump is switched on and the collected info is dumped
     * @tc.expected: the dump is in use until it is switched off
     */
    eventManager->DumpTouchInfo(params, false);
    EXPECT_TRUE(eventManager->IsUseDumpTouchInfo());
    params[1] = "-d";
    eventManager->DumpTouchInfo(params, true);
    eventManager->DumpTouchInfo(params, false);
    eventManager->DoDumpTouchInfo(true);
    eventManager->DoDumpTouchInfo(false);
    params[1] = "-e";
    eventManager->DumpTouchInfo(params, false);
    EXPECT_FALSE(eventManager->IsUseDumpTouchInfo());

    /**
     * @tc.steps: step2. the count is printed, an unknown option and a single parameter are passed
     * @tc.expected: nothing changes
     */
    params[1] = "-c";
    eventManager->DumpTouchInfo(params, false);
    params[1] = "-z";
    eventManager->DumpTouchInfo(params, false);
    eventManager->DumpTouchInfo({ "touch" }, false);
    EXPECT_FALSE(eventManager->IsUseDumpTouchInfo());
}

/**
 * @tc.name: EventManagerBranchTest021
 * @tc.desc: Event log records, touch delegates and mouse results follow their stored state
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest021, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);

    /**
     * @tc.steps: step1. the latest touch point is picked
     * @tc.expected: the event with the smallest gap is returned
     */
    TouchEvent later;
    later.time = MakeTimeStamp(SAMPLE_TIME + 100);
    TouchEvent earlier;
    earlier.time = MakeTimeStamp(SAMPLE_TIME - 3);
    auto latest = eventManager->GetLatestPoint({ later, earlier }, SAMPLE_TIME);
    EXPECT_EQ(latest.time, earlier.time);
    latest = eventManager->GetLatestPoint({}, SAMPLE_TIME);
    EXPECT_EQ(latest.time, TimeStamp());

    /**
     * @tc.steps: step2. the log records of the received and the consumed events are updated
     * @tc.expected: the last event ids follow the events
     */
    eventManager->CheckAndLogLastReceivedEventInfo(1, true);
    eventManager->CheckAndLogLastConsumedEventInfo(1, true);
    eventManager->lastReceivedEvent_ = { 0, 1 };
    eventManager->lastConsumedEvent_ = { 0, 1 };
    eventManager->CheckAndLogLastReceivedEventInfo(2, false);
    eventManager->CheckAndLogLastConsumedEventInfo(2, false);
    eventManager->CheckAndLogLastReceivedEventInfo(3, false);
    eventManager->CheckAndLogLastConsumedEventInfo(3, false);
    EXPECT_EQ(eventManager->lastReceivedEvent_.eventId, 3);
    EXPECT_EQ(eventManager->lastConsumedEvent_.eventId, 3);

    /**
     * @tc.steps: step3. a touch delegate is added for a new finger and for a finger that already has one, and a
     *           handler with an unknown finger is unregistered
     * @tc.expected: the delegate is stored for the finger and the unknown handler is ignored
     */
    auto handler = eventManager->UpdateTouchDelegate(POINTER_ID, nullptr);
    EXPECT_EQ(handler.touchId, POINTER_ID);
    EXPECT_EQ(eventManager->touchDelegatesMap_[POINTER_ID].size(), 1);
    eventManager->UpdateTouchDelegate(POINTER_ID, nullptr);
    EXPECT_EQ(eventManager->touchDelegatesMap_[POINTER_ID].size(), 1);
    eventManager->UnregisterTouchDelegate(TouchDelegateHdl(-1, TouchDelegatesIter()));
    eventManager->UnregisterTouchDelegate(TouchDelegateHdl(MISSING_POINTER_ID, TouchDelegatesIter()));
    EXPECT_EQ(eventManager->touchDelegatesMap_[POINTER_ID].size(), 1);

    /**
     * @tc.steps: step4. the mouse results of a finger contain the selected node
     * @tc.expected: the flag is only set when a result has the id of the selected node
     */
    bool isMousePressAtSelectedNode = false;
    eventManager->currMouseTestResultsMap_[POINTER_ID] = { AceType::MakeRefPtr<MouseEventTarget>("mouse", 5) };
    eventManager->CheckMouseTestResults(isMousePressAtSelectedNode, 5, POINTER_ID);
    EXPECT_TRUE(isMousePressAtSelectedNode);
    isMousePressAtSelectedNode = false;
    eventManager->CheckMouseTestResults(isMousePressAtSelectedNode, 6, POINTER_ID);
    eventManager->CheckMouseTestResults(isMousePressAtSelectedNode, 5, MISSING_POINTER_ID);
    EXPECT_FALSE(isMousePressAtSelectedNode);

    /**
     * @tc.steps: step5. the end of the post event targets is flushed
     */
    TouchEvent event;
    event.id = POINTER_ID;
    eventManager->PostEventFlushTouchEventEnd(event);
    eventManager->postEventTouchTestResults_[POINTER_ID] = { AceType::MakeRefPtr<MouseEventTarget>("mouse", 5) };
    eventManager->PostEventFlushTouchEventEnd(event);

    /**
     * @tc.steps: step6. a hit test listener exists for one of the hit nodes
     * @tc.expected: only the listener of a hit node with a callback is called
     */
    int32_t listenerCalls = 0;
    eventManager->NotifyHitTestFrameNodeListener(event);
    eventManager->hitTestFrameNodeListener_[7] = [&listenerCalls](const TouchEvent&) { ++listenerCalls; };
    eventManager->hitTestFrameNodeListener_[9] = nullptr;
    eventManager->NotifyHitTestFrameNodeListener(event);
    HitNodeInfos hitInfo;
    hitInfo.hitNodeInfos.push_back(NodeGeneralInfo { 7, "seven" });
    hitInfo.hitNodeInfos.push_back(NodeGeneralInfo { 8, "eight" });
    hitInfo.hitNodeInfos.push_back(NodeGeneralInfo { 9, "nine" });
    eventManager->touchHitTestInfos_[POINTER_ID] = hitInfo;
    eventManager->NotifyHitTestFrameNodeListener(event);
    EXPECT_EQ(listenerCalls, 1);
}

/**
 * @tc.name: EventManagerBranchTest022
 * @tc.desc: With the debug log enabled, the mouse and hover results, the hover nodes and the hit test node infos
 *           are printed
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestBranchNg, EventManagerBranchTest022, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = MakeNode("hover", AgentControlMode::ALLOW);
    ASSERT_NE(node, nullptr);
    TouchEvent event;
    event.id = POINTER_ID;
    event.sourceType = SourceType::TOUCH;
    event.sourceTool = SourceTool::FINGER;
    bool debugEnabled = SystemProperties::debugEnabled_;
    SystemProperties::debugEnabled_ = true;

    /**
     * @tc.steps: step1. no mouse or hover result and no hover node exists
     * @tc.expected: the empty results and the nodes are printed
     */
    eventManager->LogPrintMouseTest();
    eventManager->LogHitTestInfoRecord(event);
    EXPECT_FALSE(eventManager->GetLastHitTestNodeInfosForTouch(false).empty());

    /**
     * @tc.steps: step2. mouse and hover results exist and the previous and the current hover node are set
     * @tc.expected: the results and the nodes are printed
     */
    HoverTestResult hoverResults;
    hoverResults.emplace_back(AceType::MakeRefPtr<HoverEventTarget>("hover", POINTER_ID));
    eventManager->currMouseTestResultsMap_[POINTER_ID] = { AceType::MakeRefPtr<MouseEventTarget>(
        "mouse", POINTER_ID) };
    eventManager->lastHoverTestResultsMap_[POINTER_ID] = hoverResults;
    eventManager->currHoverTestResultsMap_[POINTER_ID] = hoverResults;
    eventManager->lastHoverNode_ = AceType::WeakClaim(AceType::RawPtr(node));
    eventManager->LogPrintMouseTest();
    eventManager->currHoverNode_ = AceType::WeakClaim(AceType::RawPtr(node));
    eventManager->LogPrintMouseTest();

    /**
     * @tc.steps: step3. hit test node infos exist without and with hit nodes
     * @tc.expected: the infos are printed for all hit nodes and for the top most one
     */
    HitNodeInfos hitInfo;
    eventManager->touchHitTestInfos_[POINTER_ID] = hitInfo;
    eventManager->LogHitTestInfoRecord(event);
    hitInfo.hitNodeInfos.push_back(NodeGeneralInfo { 7, "seven" });
    eventManager->touchHitTestInfos_[POINTER_ID] = hitInfo;
    EXPECT_FALSE(eventManager->GetLastHitTestNodeInfosForTouch(true).empty());
    eventManager->LogHitTestInfoRecord(event);
    SystemProperties::debugEnabled_ = debugEnabled;
}
} // namespace OHOS::Ace::NG
