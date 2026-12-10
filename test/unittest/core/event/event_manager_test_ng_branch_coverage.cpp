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

#include <chrono>
#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

#include "base/mousestyle/mouse_style.h"
#include "core/components_ng/gestures/recognizers/click_recognizer.h"
#include "core/components_ng/gestures/recognizers/pan_recognizer.h"
#include "core/components_ng/gestures/recognizers/parallel_recognizer.h"
#include "core/components_ng/relaxed_interaction/relaxed_interaction_types.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t BRANCH_FINGER_ID = 5;
constexpr int32_t BRANCH_FINGER_ID_2 = 200005;
constexpr int32_t BRANCH_EVENT_HANDLE = 100000;
constexpr int32_t BRANCH_TOUCH_ID = 30;
constexpr int32_t BRANCH_SCOPE_ID = 77;
constexpr int32_t BRANCH_NODE_BASE = 60001;

TimeStamp MakeTimestamp(uint64_t nanoseconds)
{
    return TimeStamp(std::chrono::nanoseconds(nanoseconds));
}

TouchEvent MakeTouchPoint(int32_t id, TouchType type)
{
    TouchEvent point;
    point.id = id;
    point.type = type;
    point.sourceType = SourceType::TOUCH;
    return point;
}
} // namespace

/**
 * @tc.name: CheckUpEventBranch001
 * @tc.desc: Test CheckUpEvent falsified/non-terminal early returns and matched-id erase.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, CheckUpEventBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Feed a DOWN point and a falsified UP point.
     * @tc.expected: Neither path records referee info nor erases down fingers.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    eventManager->downFingerIds_[1] = 1;
    auto event = MakeTouchPoint(1, TouchType::DOWN);
    eventManager->CheckUpEvent(event);
    EXPECT_EQ(eventManager->downFingerIds_.size(), 1);
    EXPECT_EQ(eventManager->isNewRefereeMap_.size(), 0);

    event.type = TouchType::UP;
    event.isFalsified = true;
    eventManager->CheckUpEvent(event);
    EXPECT_EQ(eventManager->downFingerIds_.size(), 1);
    EXPECT_EQ(eventManager->isNewRefereeMap_.size(), 0);

    /**
     * @tc.steps: step2. Feed a real UP whose finger id was pressed down.
     * @tc.expected: The finger entry is erased and the referee flag recorded.
     */
    event.isFalsified = false;
    eventManager->downFingerIds_[2] = 2;
    eventManager->CheckUpEvent(event);
    EXPECT_EQ(eventManager->downFingerIds_.count(1), 0);
    EXPECT_EQ(eventManager->downFingerIds_.count(2), 1);
    EXPECT_FALSE(eventManager->isNewRefereeMap_[1]);
    EXPECT_EQ(eventManager->upEventErrorCnt_, 0);
}

/**
 * @tc.name: CheckUpEventBranch002
 * @tc.desc: Test CheckUpEvent unmatched UP path with a fresh error counter.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, CheckUpEventBranch002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Feed an UP whose id never went DOWN with cnt starting at 0.
     * @tc.expected: The counter increments to 1 and stale fingers are force-cleared.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    eventManager->downFingerIds_[1] = 1;
    auto event = MakeTouchPoint(9, TouchType::UP);
    event.isNewReferee = true;
    eventManager->CheckUpEvent(event);
    EXPECT_EQ(eventManager->upEventErrorCnt_, 1);
    EXPECT_TRUE(eventManager->isNewRefereeMap_[9]);
    EXPECT_TRUE(eventManager->downFingerIds_.empty());
}

/**
 * @tc.name: CheckUpEventBranch003
 * @tc.desc: Test CheckUpEvent unmatched CANCEL path with a pending error counter.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, CheckUpEventBranch003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Preset the error counter and feed an unmatched CANCEL.
     * @tc.expected: The report path resets the counter which then increments back to 1.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    eventManager->upEventErrorCnt_ = 5;
    auto event = MakeTouchPoint(4, TouchType::CANCEL);
    eventManager->CheckUpEvent(event);
    EXPECT_EQ(eventManager->upEventErrorCnt_, 1);
    EXPECT_TRUE(eventManager->downFingerIds_.empty());
}

/**
 * @tc.name: CheckUpEventBranch004
 * @tc.desc: Test CheckUpEvent with a strategy referee eventHandleId and per-key finger clear.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, CheckUpEventBranch004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Seed fingers in two referee keys and feed an unmatched CANCEL
     *            whose touch id belongs to key 2*EVENT_HANDLE, with isNewReferee.
     * @tc.expected: A referee is created for key 2 and only fingers in that key are cleared.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    eventManager->downFingerIds_[BRANCH_FINGER_ID] = BRANCH_FINGER_ID;
    eventManager->downFingerIds_[BRANCH_FINGER_ID_2] = BRANCH_FINGER_ID_2;
    auto event = MakeTouchPoint(BRANCH_FINGER_ID_2 + 7, TouchType::CANCEL);
    event.isNewReferee = true;
    event.eventHandleId = BRANCH_EVENT_HANDLE * 2;
    eventManager->CheckUpEvent(event);
    EXPECT_EQ(eventManager->upEventErrorCnt_, 1);
    EXPECT_EQ(eventManager->downFingerIds_.count(BRANCH_FINGER_ID_2), 0);
    EXPECT_EQ(eventManager->downFingerIds_.count(BRANCH_FINGER_ID), 1);
    EXPECT_NE(eventManager->postEventRefereeWithStrategyNG_[2], nullptr);
}

/**
 * @tc.name: CheckUpEventBranch005
 * @tc.desc: Test CheckUpEvent stops when the resolved strategy referee is null.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, CheckUpEventBranch005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Feed an unmatched UP with isNewReferee=false and key 2.
     * @tc.expected: The upper-level referee is absent so the function returns early
     *               and keeps the down finger entry.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    eventManager->downFingerIds_[3] = 3;
    auto event = MakeTouchPoint(8, TouchType::UP);
    event.isNewReferee = false;
    event.eventHandleId = BRANCH_EVENT_HANDLE * 2;
    eventManager->CheckUpEvent(event);
    EXPECT_EQ(eventManager->upEventErrorCnt_, 1);
    EXPECT_EQ(eventManager->downFingerIds_.count(3), 1);
}

/**
 * @tc.name: CheckDownEventBranch001
 * @tc.desc: Test CheckDownEvent double-DOWN path with a pending error counter.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, CheckDownEventBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Preset the error counter and repeat a DOWN for a known finger.
     * @tc.expected: The report path resets the counter to 0 then increments to 1 and
     *               the finger entry is refreshed with the newest original id.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    eventManager->downEventErrorCnt_ = 5;
    eventManager->downFingerIds_[BRANCH_FINGER_ID] = 1;
    eventManager->downTargetDisplayIds_[BRANCH_FINGER_ID] = 4;
    auto event = MakeTouchPoint(BRANCH_FINGER_ID, TouchType::DOWN);
    event.originalId = 9;
    event.targetDisplayId = 4;
    eventManager->CheckDownEvent(event);
    EXPECT_EQ(eventManager->downEventErrorCnt_, 1);
    EXPECT_EQ(eventManager->downFingerIds_[BRANCH_FINGER_ID], 9);
    EXPECT_EQ(eventManager->downTargetDisplayIds_[BRANCH_FINGER_ID], 4);
}

/**
 * @tc.name: CheckDownEventBranch002
 * @tc.desc: Test CheckDownEvent inject-down error loop with same original id and display.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, CheckDownEventBranch002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Seed one finger whose original id and display match the new DOWN
     *            and another with a different original id.
     * @tc.expected: The matching sibling triggers the inject report while the new
     *               finger entry is appended with its original id.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    eventManager->downFingerIds_[2] = 9;
    eventManager->downFingerIds_[3] = 11;
    eventManager->downTargetDisplayIds_[2] = 4;
    auto event = MakeTouchPoint(BRANCH_FINGER_ID, TouchType::DOWN);
    event.originalId = 9;
    event.targetDisplayId = 4;
    eventManager->CheckDownEvent(event);
    EXPECT_EQ(eventManager->downEventErrorCnt_, 0);
    EXPECT_EQ(eventManager->downFingerIds_.size(), 3);
    EXPECT_EQ(eventManager->downFingerIds_[BRANCH_FINGER_ID], 9);
    EXPECT_EQ(eventManager->downTargetDisplayIds_[BRANCH_FINGER_ID], 4);
}

/**
 * @tc.name: CheckAndLogTouchWrapperBranch001
 * @tc.desc: Test touch CheckAndLog wrappers for terminal and non-terminal types.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, CheckAndLogTouchWrapperBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Feed DOWN/UP/CANCEL to the received and consumed wrappers.
     * @tc.expected: Terminal types log immediately without touching the last-event info.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    for (auto type : { TouchType::DOWN, TouchType::UP, TouchType::CANCEL }) {
        eventManager->CheckAndLogLastReceivedTouchEventInfo(1, type);
        eventManager->CheckAndLogLastConsumedTouchEventInfo(1, type);
        EXPECT_EQ(eventManager->lastReceivedEvent_.eventId, -1);
        EXPECT_EQ(eventManager->lastConsumedEvent_.eventId, -1);
    }

    /**
     * @tc.steps: step2. Feed MOVE to both wrappers.
     * @tc.expected: The non-terminal path records the event id.
     */
    eventManager->CheckAndLogLastReceivedTouchEventInfo(2, TouchType::MOVE);
    EXPECT_EQ(eventManager->lastReceivedEvent_.eventId, 2);
    eventManager->CheckAndLogLastConsumedTouchEventInfo(3, TouchType::MOVE);
    EXPECT_EQ(eventManager->lastConsumedEvent_.eventId, 3);
}

/**
 * @tc.name: CheckAndLogMouseAxisWrapperBranch001
 * @tc.desc: Test mouse and axis CheckAndLog wrappers for terminal and non-terminal actions.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, CheckAndLogMouseAxisWrapperBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Feed PRESS/RELEASE to the mouse wrappers.
     * @tc.expected: Terminal actions log immediately without updating last-event info.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    for (auto action : { MouseAction::PRESS, MouseAction::RELEASE }) {
        eventManager->CheckAndLogLastReceivedMouseEventInfo(1, action);
        eventManager->CheckAndLogLastConsumedMouseEventInfo(1, action);
        EXPECT_EQ(eventManager->lastReceivedEvent_.eventId, -1);
        EXPECT_EQ(eventManager->lastConsumedEvent_.eventId, -1);
    }
    eventManager->CheckAndLogLastReceivedMouseEventInfo(2, MouseAction::MOVE);
    EXPECT_EQ(eventManager->lastReceivedEvent_.eventId, 2);

    /**
     * @tc.steps: step2. Feed BEGIN/END/CANCEL/UPDATE to the axis wrappers.
     * @tc.expected: Terminal axis actions log immediately while UPDATE records the id.
     */
    for (auto action : { AxisAction::BEGIN, AxisAction::END, AxisAction::CANCEL }) {
        eventManager->CheckAndLogLastReceivedAxisEventInfo(1, action);
        eventManager->CheckAndLogLastConsumedAxisEventInfo(1, action);
        EXPECT_EQ(eventManager->lastReceivedEvent_.eventId, 2);
        EXPECT_EQ(eventManager->lastConsumedEvent_.eventId, -1);
    }
    eventManager->CheckAndLogLastConsumedAxisEventInfo(4, AxisAction::UPDATE);
    EXPECT_EQ(eventManager->lastConsumedEvent_.eventId, 4);
}

/**
 * @tc.name: GetLatestPointBranch001
 * @tc.desc: Test GetLatestPoint with equal, nearest-below and nearest-above timestamps.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, GetLatestPointBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query an empty history.
     * @tc.expected: A default touch point is returned.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto empty = eventManager->GetLatestPoint({}, 25);
    EXPECT_EQ(empty.id, 0);

    /**
     * @tc.steps: step2. Query exact, below and above timestamps.
     * @tc.expected: The exact point returns directly; other queries return the nearest.
     */
    std::vector<TouchEvent> points;
    for (int32_t index = 1; index <= 3; ++index) {
        TouchEvent point;
        point.id = index;
        point.time = MakeTimestamp(static_cast<uint64_t>(index) * 10);
        points.push_back(point);
    }
    EXPECT_EQ(eventManager->GetLatestPoint(points, 20).id, 2);
    EXPECT_EQ(eventManager->GetLatestPoint(points, 25).id, 2);
    EXPECT_EQ(eventManager->GetLatestPoint(points, 35).id, 3);
}

/**
 * @tc.name: GetMouseLatestPointBranch001
 * @tc.desc: Test GetMouseLatestPoint with equal, nearest-below and nearest-above timestamps.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, GetMouseLatestPointBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query an empty history.
     * @tc.expected: A default mouse point is returned.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto empty = eventManager->GetMouseLatestPoint({}, 25);
    EXPECT_EQ(empty.x, 0.0f);

    /**
     * @tc.steps: step2. Query exact, below and above timestamps.
     * @tc.expected: The exact point returns directly; other queries return the nearest.
     */
    std::vector<MouseEvent> events;
    for (int32_t index = 1; index <= 3; ++index) {
        MouseEvent event;
        event.id = index;
        event.x = static_cast<float>(index);
        event.time = MakeTimestamp(static_cast<uint64_t>(index) * 10);
        events.push_back(event);
    }
    EXPECT_EQ(eventManager->GetMouseLatestPoint(events, 20).x, 2.0f);
    EXPECT_EQ(eventManager->GetMouseLatestPoint(events, 25).x, 2.0f);
    EXPECT_EQ(eventManager->GetMouseLatestPoint(events, 35).x, 3.0f);
}

/**
 * @tc.name: GetPointerLatestPointBranch001
 * @tc.desc: Test GetPointerLatestPoint with equal, nearest-below and nearest-above timestamps.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, GetPointerLatestPointBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Query an empty history.
     * @tc.expected: A default pointer point is returned.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto empty = eventManager->GetPointerLatestPoint({}, 25);
    EXPECT_EQ(empty.x, 0.0f);

    /**
     * @tc.steps: step2. Query exact, below and above timestamps.
     * @tc.expected: The exact point returns directly; other queries return the nearest.
     */
    std::vector<DragPointerEvent> events;
    for (int32_t index = 1; index <= 3; ++index) {
        DragPointerEvent event;
        event.x = static_cast<float>(index);
        event.time = MakeTimestamp(static_cast<uint64_t>(index) * 10);
        events.push_back(event);
    }
    EXPECT_EQ(eventManager->GetPointerLatestPoint(events, 20).x, 2.0f);
    EXPECT_EQ(eventManager->GetPointerLatestPoint(events, 25).x, 2.0f);
    EXPECT_EQ(eventManager->GetPointerLatestPoint(events, 35).x, 3.0f);
}

/**
 * @tc.name: TouchpadInteractionListenerBranch001
 * @tc.desc: Test AddTouchpadInteractionListenerInner guards, insert and duplicate replace.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, TouchpadInteractionListenerBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register listeners with a dead node or a null callback.
     * @tc.expected: Both guarded registrations are rejected.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    NG::TouchpadInteractionListener invalid;
    eventManager->AddTouchpadInteractionListenerInner(101, std::move(invalid));
    EXPECT_EQ(eventManager->touchpadInteractionListeners_.size(), 0);
    NG::TouchpadInteractionListener noNode;
    noNode.callback = [](const PointF&) {};
    eventManager->AddTouchpadInteractionListenerInner(102, std::move(noNode));
    EXPECT_EQ(eventManager->touchpadInteractionListeners_.size(), 0);

    /**
     * @tc.steps: step2. Register a live listener twice on the same frame node id.
     * @tc.expected: The second registration replaces the first one.
     */
    auto node = FrameNode::GetOrCreateFrameNode(V2::LOCATION_BUTTON_ETS_TAG, BRANCH_NODE_BASE, nullptr);
    ASSERT_NE(node, nullptr);
    int32_t first = 0;
    NG::TouchpadInteractionListener listener;
    listener.frameNode = node;
    listener.callback = [&first](const PointF&) { ++first; };
    eventManager->AddTouchpadInteractionListenerInner(103, std::move(listener));
    EXPECT_EQ(eventManager->touchpadInteractionListeners_.size(), 1);
    int32_t second = 0;
    NG::TouchpadInteractionListener replaced;
    replaced.frameNode = node;
    replaced.callback = [&second](const PointF&) { ++second; };
    eventManager->AddTouchpadInteractionListenerInner(103, std::move(replaced));
    EXPECT_EQ(eventManager->touchpadInteractionListeners_.size(), 1);
    eventManager->NotifyTouchpadInteraction();
    EXPECT_EQ(first, 0);
    EXPECT_EQ(second, 1);
}

/**
 * @tc.name: TouchpadInteractionListenerBranch002
 * @tc.desc: Test NotifyTouchpadInteraction pruning paths and UnregisterTouchpadInteractionListenerInner.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, TouchpadInteractionListenerBranch002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Seed a dead-node listener and a null-callback listener plus a live one.
     * @tc.expected: Notify prunes the two invalid listeners and delivers the last point.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = FrameNode::GetOrCreateFrameNode(V2::LOCATION_BUTTON_ETS_TAG, BRANCH_NODE_BASE + 1, nullptr);
    ASSERT_NE(node, nullptr);
    eventManager->touchpadInteractionListeners_[110] = NG::TouchpadInteractionListener();
    NG::TouchpadInteractionListener noCallback;
    noCallback.frameNode = node;
    eventManager->touchpadInteractionListeners_[111] = std::move(noCallback);
    float observedX = -1.0f;
    NG::TouchpadInteractionListener live;
    live.frameNode = node;
    live.callback = [&observedX](const PointF& point) { observedX = point.GetX(); };
    eventManager->touchpadInteractionListeners_[112] = std::move(live);
    eventManager->lastMouseEvent_.x = 42.0f;
    eventManager->NotifyTouchpadInteraction();
    EXPECT_FLOAT_EQ(observedX, 42.0f);
    EXPECT_EQ(eventManager->touchpadInteractionListeners_.size(), 1);

    /**
     * @tc.steps: step2. Unregister an unknown id then the live one.
     * @tc.expected: Unknown ids are ignored and the live entry is removed.
     */
    eventManager->UnregisterTouchpadInteractionListenerInner(999);
    EXPECT_EQ(eventManager->touchpadInteractionListeners_.size(), 1);
    eventManager->UnregisterTouchpadInteractionListenerInner(112);
    EXPECT_EQ(eventManager->touchpadInteractionListeners_.size(), 0);
}

/**
 * @tc.name: RegisterEscapeRecognizerBranch001
 * @tc.desc: Test RegisterEscapeRecognizer null, recognizer-group and duplicate rejections.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, RegisterEscapeRecognizerBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Try to register a null recognizer and a recognizer group.
     * @tc.expected: Both are rejected without touching the escape list.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    eventManager->RegisterEscapeRecognizer(nullptr);
    EXPECT_TRUE(eventManager->escapeRecognizers_.empty());
    auto pan = AceType::MakeRefPtr<PanRecognizer>(1, PanDirection { PanDirection::ALL }, 5.0f);
    auto group = AceType::MakeRefPtr<ParallelRecognizer>(std::vector<RefPtr<NGGestureRecognizer>>({ pan }));
    eventManager->RegisterEscapeRecognizer(group);
    EXPECT_TRUE(eventManager->escapeRecognizers_.empty());

    /**
     * @tc.steps: step2. Register a click recognizer twice.
     * @tc.expected: The first registration flags the recognizer escaped-to-manager
     *               without leaving its parent group and the duplicate is deduplicated.
     */
    auto click = AceType::MakeRefPtr<ClickRecognizer>(1, 1);
    auto parent = AceType::MakeRefPtr<ParallelRecognizer>(std::vector<RefPtr<NGGestureRecognizer>>({ click }));
    EXPECT_EQ(parent->GetGroupRecognizer().size(), 1);
    eventManager->RegisterEscapeRecognizer(click);
    EXPECT_EQ(eventManager->escapeRecognizers_.size(), 1);
    EXPECT_TRUE(click->IsEscapedToManager());
    EXPECT_EQ(parent->GetGroupRecognizer().size(), 1);
    eventManager->RegisterEscapeRecognizer(click);
    EXPECT_EQ(eventManager->escapeRecognizers_.size(), 1);
}

/**
 * @tc.name: EscapeRecognizerDispatchBranch001
 * @tc.desc: Test HandleEscapeRecognizer filtering paths and SweepEscapeRecognizers reset.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, EscapeRecognizerDispatchBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Seed a gesture tree plus null, escaped and out-of-tree escapes.
     * @tc.expected: Filtered recognizers are skipped and the in-tree one receives the event.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = FrameNode::GetOrCreateFrameNode(V2::LOCATION_BUTTON_ETS_TAG, BRANCH_NODE_BASE + 2, nullptr);
    ASSERT_NE(node, nullptr);
    auto treeRecognizer = AceType::MakeRefPtr<ClickRecognizer>(1, 1);
    treeRecognizer->AttachFrameNode(node);
    auto treeRoot = AceType::MakeRefPtr<ParallelRecognizer>(
        std::vector<RefPtr<NGGestureRecognizer>>({ treeRecognizer }));
    auto escapedRecognizer = AceType::MakeRefPtr<ClickRecognizer>(1, 1);
    escapedRecognizer->escapedFingerIds_.insert(BRANCH_TOUCH_ID);
    auto outOfTreeRecognizer = AceType::MakeRefPtr<ClickRecognizer>(1, 1);
    eventManager->escapeRecognizers_.push_back(nullptr);
    eventManager->escapeRecognizers_.push_back(escapedRecognizer);
    eventManager->escapeRecognizers_.push_back(outOfTreeRecognizer);
    eventManager->escapeRecognizers_.push_back(treeRecognizer);
    TouchTestResult results;
    results.emplace_back(treeRoot);
    eventManager->touchTestResults_[BRANCH_TOUCH_ID] = std::move(results);
    auto event = MakeTouchPoint(BRANCH_TOUCH_ID, TouchType::MOVE);
    eventManager->HandleEscapeRecognizer(event, false);
    EXPECT_EQ(eventManager->escapeRecognizers_.size(), 4);

    /**
     * @tc.steps: step2. Sweep the escaped recognizers.
     * @tc.expected: Every entry is reset, dropped from the list and escapes are cleared.
     */
    eventManager->SweepEscapeRecognizers();
    EXPECT_TRUE(eventManager->escapeRecognizers_.empty());
    EXPECT_FALSE(treeRecognizer->IsEscapedToManager());
    EXPECT_TRUE(escapedRecognizer->GetEscapedFingerIds().empty());
}

/**
 * @tc.name: PostEventTouchTestBranch001
 * @tc.desc: Test PostEventTouchTest null-node guard and normal hit-test collection.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, PostEventTouchTestBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call with a null ui node.
     * @tc.expected: The call returns false before any collection happens.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    AceEngine::Get().AddContainer(CONTAINER_INSTANCE_ID, MockContainer::container_);
    TouchRestrict touchRestrict;
    auto event = MakeTouchPoint(BRANCH_TOUCH_ID, TouchType::DOWN);
    EXPECT_FALSE(eventManager->PostEventTouchTest(event, nullptr, touchRestrict));
    EXPECT_EQ(eventManager->postEventTouchTestResults_.count(BRANCH_TOUCH_ID), 0);

    /**
     * @tc.steps: step2. Call with a real frame node.
     * @tc.expected: The hit-test result is stored and the return value mirrors its size.
     */
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::LOCATION_BUTTON_ETS_TAG, BRANCH_NODE_BASE + 3, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto ret = eventManager->PostEventTouchTest(event, frameNode, touchRestrict);
    auto iter = eventManager->postEventTouchTestResults_.find(BRANCH_TOUCH_ID);
    ASSERT_NE(iter, eventManager->postEventTouchTestResults_.end());
    EXPECT_EQ(ret, !iter->second.empty());
    EXPECT_TRUE(eventManager->onTouchTestDoneFrameNodeList_.empty());
}

/**
 * @tc.name: PostEventTouchTestBranch002
 * @tc.desc: Test PostEventTouchTest referee query branches with pending gesture scopes.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, PostEventTouchTestBranch002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Seed a pending scope for another touch id.
     * @tc.expected: The current id is all-done but the referee keeps the pending scope.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::LOCATION_BUTTON_ETS_TAG, BRANCH_NODE_BASE + 4, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto pending = AceType::MakeRefPtr<ClickRecognizer>(1, 1);
    pending->refereeState_ = RefereeState::PENDING;
    auto scope = AceType::MakeRefPtr<GestureScope>(BRANCH_SCOPE_ID);
    scope->AddMember(pending);
    eventManager->postEventRefereeNG_->gestureScopes_[BRANCH_SCOPE_ID] = scope;
    TouchRestrict touchRestrict;
    auto event = MakeTouchPoint(BRANCH_TOUCH_ID, TouchType::DOWN);
    eventManager->PostEventTouchTest(event, frameNode, touchRestrict);
    EXPECT_NE(eventManager->postEventRefereeNG_->gestureScopes_.count(BRANCH_SCOPE_ID), 0);

    /**
     * @tc.steps: step2. Seed a pending scope for the same touch id on a fresh manager.
     * @tc.expected: The referee query is not all-done so the scope survives the call.
     */
    auto pendingManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(pendingManager, nullptr);
    auto pendingClick = AceType::MakeRefPtr<ClickRecognizer>(1, 1);
    pendingClick->refereeState_ = RefereeState::PENDING;
    auto sameIdScope = AceType::MakeRefPtr<GestureScope>(BRANCH_TOUCH_ID);
    sameIdScope->AddMember(pendingClick);
    pendingManager->postEventRefereeNG_->gestureScopes_[BRANCH_TOUCH_ID] = sameIdScope;
    pendingManager->PostEventTouchTest(event, frameNode, touchRestrict);
    EXPECT_NE(pendingManager->postEventRefereeNG_->gestureScopes_.count(BRANCH_TOUCH_ID), 0);
}

/**
 * @tc.name: DragTouchEventListenerBranch001
 * @tc.desc: Test drag listener register, notify and unregister paths.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, DragTouchEventListenerBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Notify with no listeners registered.
     * @tc.expected: The call returns early without any dispatch.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto event = MakeTouchPoint(BRANCH_TOUCH_ID, TouchType::MOVE);
    eventManager->NotifyDragTouchEventListener(event);

    /**
     * @tc.steps: step2. Register one live and one null listener then notify.
     * @tc.expected: Only the live callback is invoked; unregistering an unknown id
     *               keeps the map while the registered one is removed.
     */
    int32_t notified = 0;
    eventManager->RegisterDragTouchEventListener(1, [&notified](const TouchEvent&) { ++notified; });
    eventManager->RegisterDragTouchEventListener(2, nullptr);
    eventManager->NotifyDragTouchEventListener(event);
    EXPECT_EQ(notified, 1);
    eventManager->UnRegisterDragTouchEventListener(999);
    EXPECT_EQ(eventManager->dragTouchEventListener_.size(), 2);
    eventManager->UnRegisterDragTouchEventListener(1);
    EXPECT_EQ(eventManager->dragTouchEventListener_.size(), 1);
    eventManager->NotifyDragTouchEventListener(event);
    EXPECT_EQ(notified, 1);
}

/**
 * @tc.name: HitTestInfoRecordBranch001
 * @tc.desc: Test LogHitTestInfoRecord guard paths and ClearHitTestInfoRecord variants.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, HitTestInfoRecordBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Log with a non-finger tool and a short finger record.
     * @tc.expected: The guard rejects the wrong tool; finger records log without changes.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    SystemProperties::debugEnabled_ = true;
    auto event = MakeTouchPoint(BRANCH_TOUCH_ID, TouchType::DOWN);
    event.sourceTool = SourceTool::FINGER;
    auto wrongTool = event;
    wrongTool.sourceTool = SourceTool::MOUSE;
    eventManager->LogHitTestInfoRecord(wrongTool);
    HitNodeInfos infos;
    infos.hitNodeInfos.emplace_back(NodeGeneralInfo { 1, "one" });
    eventManager->touchHitTestInfos_[BRANCH_TOUCH_ID] = infos;
    eventManager->LogHitTestInfoRecord(event);
    EXPECT_EQ(eventManager->touchHitTestInfos_.size(), 1);

    /**
     * @tc.steps: step2. Clear with the wrong pointer count, wrong tool and the right state.
     * @tc.expected: Guarded clears keep the record and the valid clear empties it.
     */
    eventManager->ClearHitTestInfoRecord(event);
    EXPECT_EQ(eventManager->touchHitTestInfos_.size(), 1);
    event.pointers.emplace_back();
    event.sourceTool = SourceTool::MOUSE;
    eventManager->ClearHitTestInfoRecord(event);
    EXPECT_EQ(eventManager->touchHitTestInfos_.size(), 1);
    event.sourceTool = SourceTool::FINGER;
    eventManager->ClearHitTestInfoRecord(event);
    EXPECT_EQ(eventManager->touchHitTestInfos_.size(), 0);
    SystemProperties::debugEnabled_ = false;
}

/**
 * @tc.name: HitTestInfoRecordBranch002
 * @tc.desc: Test LogHitTestInfoRecord long-json chunked logging path.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, HitTestInfoRecordBranch002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Seed many fingers with long tags so the json exceeds 900 chars.
     * @tc.expected: The chunked log loop runs and the records stay untouched.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    SystemProperties::debugEnabled_ = true;
    for (int32_t finger = 0; finger < 10; ++finger) {
        HitNodeInfos record;
        for (int32_t node = 0; node < 12; ++node) {
            record.hitNodeInfos.emplace_back(NodeGeneralInfo { node, std::string(100, 'a') });
        }
        eventManager->touchHitTestInfos_[finger] = record;
    }
    auto event = MakeTouchPoint(BRANCH_TOUCH_ID, TouchType::DOWN);
    event.sourceTool = SourceTool::FINGER;
    eventManager->LogHitTestInfoRecord(event);
    EXPECT_EQ(eventManager->touchHitTestInfos_.size(), 10);
    SystemProperties::debugEnabled_ = false;
}

/**
 * @tc.name: EventManagerMemberGuardBranch001
 * @tc.desc: Test null-member early returns of mouse style, coasting generator and axis notify.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, EventManagerMemberGuardBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Exercise the normal member paths.
     * @tc.expected: The mouse style is DEFAULT and the touchpad begin reports handled.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    eventManager->FlushCursorStyleRequests();
    EXPECT_EQ(eventManager->GetCurrentMouseStyle(), MouseFormat::DEFAULT);
    eventManager->ClearTouchPadEvents();
    AxisEvent axisEvent;
    axisEvent.action = AxisAction::UPDATE;
    eventManager->NotifyAxisEvent(axisEvent, nullptr);
    EXPECT_TRUE(eventManager->OnTouchpadInteractionBegin());
    eventManager->NotifyCoastingAxisEventStop();

    /**
     * @tc.steps: step2. Reset the mouse style manager and the coasting generator.
     * @tc.expected: All guarded calls return early and the null generator still
     *               reports the interaction begin as handled.
     */
    eventManager->mouseStyleManager_ = nullptr;
    eventManager->FlushCursorStyleRequests();
    EXPECT_EQ(eventManager->GetCurrentMouseStyle(), MouseFormat::DEFAULT);
    eventManager->coastingAxisEventGenerator_ = nullptr;
    eventManager->NotifyCoastingAxisEventStop();
    eventManager->NotifyAxisEvent(axisEvent, nullptr);
    EXPECT_TRUE(eventManager->OnTouchpadInteractionBegin());
}

/**
 * @tc.name: ProcessCommandBranch001
 * @tc.desc: Test ProcessCommand overloads and relaxed interaction null-manager guards.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, ProcessCommandBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Run both ProcessCommand overloads without a usable container.
     * @tc.expected: The void overload returns silently and the result overload
     *               reports NO_VALID_CMD without requesting a frame.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    int32_t frameRequested = 0;
    auto requestFrame = [&frameRequested]() { ++frameRequested; };
    eventManager->ProcessCommand(std::string("{}"), requestFrame);
    EXPECT_EQ(frameRequested, 0);
    auto result = eventManager->ProcessCommand(std::string("{}"), requestFrame,
        [](NG::ExecutionState) {});
    EXPECT_EQ(result, NG::ProcessResult::NO_VALID_CMD);
    EXPECT_EQ(frameRequested, 0);

    /**
     * @tc.steps: step2. Flush and clear the relaxed interaction without a manager.
     * @tc.expected: Both calls return early without requesting a frame.
     */
    eventManager->FlushRelaxedInteraction(requestFrame);
    EXPECT_EQ(frameRequested, 0);
    eventManager->ClearRelaxedInteraction(NG::ExecutionState::SUCCESS);
}

/**
 * @tc.name: OutOfRectCallbackBranch001
 * @tc.desc: Test AddRectCallback, HandleOutOfRectCallbacks dispatch matrix and ClearRectCallbacks.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, OutOfRectCallbackBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register inside-rect, null-getter and out-of-rect callbacks.
     * @tc.expected: Inside rects and null getters are skipped; out-of-rect touch fires
     *               and entries with a null touch callback are erased silently.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    int32_t inside = 0;
    int32_t skipped = 0;
    int32_t touchFired = 0;
    int32_t mouseFired = 0;
    eventManager->AddRectCallback(
        [](std::vector<Rect>& rects) { rects.emplace_back(Rect(0.0, 0.0, 10.0, 10.0)); },
        [&inside]() { ++inside; }, nullptr);
    eventManager->AddRectCallback(nullptr, [&skipped]() { ++skipped; }, nullptr);
    eventManager->AddRectCallback(
        [](std::vector<Rect>& rects) { rects.emplace_back(Rect(20.0, 20.0, 5.0, 5.0)); },
        [&touchFired]() { ++touchFired; }, nullptr);
    eventManager->AddRectCallback(
        [](std::vector<Rect>& rects) { rects.emplace_back(Rect(20.0, 20.0, 5.0, 5.0)); },
        nullptr, [&mouseFired]() { ++mouseFired; });
    eventManager->HandleOutOfRectCallbacks(Point(5.0, 5.0, SourceType::TOUCH));
    EXPECT_EQ(inside, 0);
    EXPECT_EQ(skipped, 0);
    EXPECT_EQ(touchFired, 1);
    EXPECT_EQ(mouseFired, 0);

    /**
     * @tc.steps: step2. Register an out-of-rect mouse callback and dispatch as mouse.
     * @tc.expected: The mouse callback fires once and the erased entries stay silent.
     */
    int32_t mouseOnly = 0;
    eventManager->AddRectCallback(
        [](std::vector<Rect>& rects) { rects.emplace_back(Rect(20.0, 20.0, 5.0, 5.0)); },
        nullptr, [&mouseOnly]() { ++mouseOnly; });
    eventManager->HandleOutOfRectCallbacks(Point(5.0, 5.0, SourceType::MOUSE));
    EXPECT_EQ(mouseOnly, 1);
    eventManager->HandleOutOfRectCallbacks(Point(5.0, 5.0, SourceType::TOUCH));
    EXPECT_EQ(touchFired, 1);
    eventManager->ClearRectCallbacks();
    eventManager->HandleOutOfRectCallbacks(Point(5.0, 5.0, SourceType::TOUCH));
    EXPECT_EQ(inside, 0);
}

/**
 * @tc.name: TouchTestResultsClearBranch001
 * @tc.desc: Test TouchTestResultsClear and AxisTouchTestResultsClear referee-key filtering.
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestNg, TouchTestResultsClearBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Bind two referee keys and seed results in both.
     * @tc.expected: Clearing for key 1 drops only entries bound to the same referee.
     */
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto refereeA = AceType::MakeRefPtr<NG::GestureReferee>();
    auto refereeB = AceType::MakeRefPtr<NG::GestureReferee>();
    eventManager->postEventRefereeWithStrategyNG_[0] = refereeA;
    eventManager->postEventRefereeWithStrategyNG_[1] = refereeB;
    eventManager->touchTestResults_[BRANCH_FINGER_ID] = {};
    eventManager->touchTestResults_[BRANCH_EVENT_HANDLE + BRANCH_FINGER_ID] = {};
    eventManager->agentTouchStates_[BRANCH_EVENT_HANDLE + BRANCH_FINGER_ID] = nullptr;
    eventManager->touchInputHitNodes_[BRANCH_EVENT_HANDLE + BRANCH_FINGER_ID] = nullptr;
    eventManager->axisTouchTestResults_[BRANCH_FINGER_ID] = {};
    eventManager->axisTouchTestResults_[BRANCH_EVENT_HANDLE + BRANCH_FINGER_ID] = {};
    eventManager->TouchTestResultsClear(BRANCH_EVENT_HANDLE);
    EXPECT_EQ(eventManager->touchTestResults_.count(BRANCH_FINGER_ID), 1);
    EXPECT_EQ(eventManager->touchTestResults_.count(BRANCH_EVENT_HANDLE + BRANCH_FINGER_ID), 0);
    EXPECT_EQ(eventManager->agentTouchStates_.size(), 0);
    EXPECT_EQ(eventManager->touchInputHitNodes_.size(), 0);
    eventManager->AxisTouchTestResultsClear(BRANCH_EVENT_HANDLE);
    EXPECT_EQ(eventManager->axisTouchTestResults_.count(BRANCH_FINGER_ID), 1);
    EXPECT_EQ(eventManager->axisTouchTestResults_.count(BRANCH_EVENT_HANDLE + BRANCH_FINGER_ID), 0);

    /**
     * @tc.steps: step2. Clear on a manager without strategy referees.
     * @tc.expected: The empty-strategy branch wipes the whole result map.
     */
    auto freshManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(freshManager, nullptr);
    freshManager->touchTestResults_[BRANCH_FINGER_ID] = {};
    freshManager->downFingerIds_[BRANCH_FINGER_ID] = BRANCH_FINGER_ID;
    freshManager->TouchTestResultsClear(BRANCH_EVENT_HANDLE);
    freshManager->DownFingerIdsClear(BRANCH_EVENT_HANDLE);
    EXPECT_TRUE(freshManager->touchTestResults_.empty());
    EXPECT_TRUE(freshManager->downFingerIds_.empty());
}
} // namespace OHOS::Ace::NG
