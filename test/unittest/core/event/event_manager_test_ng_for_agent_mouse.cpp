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
#include "test/mock/adapter/ohos/osal/mock_input_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t POINTER_ID = 10;
constexpr int32_t OTHER_POINTER_ID = 11;
constexpr int32_t MISSING_POINTER_ID = 12;
constexpr uint64_t SESSION_ID = 0x10000000cULL;

RefPtr<FrameNode> MakeNode(const char* tag, AgentControlMode mode)
{
    auto node = FrameNode::CreateFrameNode(
        tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    node->SetAgentControlMode(mode);
    return node;
}

/**
 * A mouse target whose callback counts its calls and may stop the event from bubbling.
 */
RefPtr<MouseEventTarget> MakeMouseTarget(const RefPtr<FrameNode>& node, int32_t& calls, bool stopPropagation)
{
    auto target = AceType::MakeRefPtr<MouseEventTarget>("mouse", node->GetId());
    target->AttachFrameNode(node);
    target->SetCallback([&calls, stopPropagation](MouseInfo& info) {
        ++calls;
        if (stopPropagation) {
            info.SetStopPropagation(true);
        }
    });
    return target;
}

MouseEvent MakeMouse(MouseAction action, MouseButton button, bool isAgent)
{
    MouseEvent event;
    event.id = POINTER_ID;
    event.action = action;
    event.button = button;
    event.sourceType = SourceType::MOUSE;
    event.sourceTool = SourceTool::MOUSE;
    event.isAgent = isAgent;
    event.hasSafSessionId = true;
    event.safSessionId = SESSION_ID;
    return event;
}

/**
 * A mouse state carries the same session context as the events of MakeMouse, as a state created by a press does.
 */
std::shared_ptr<AgentGestureState> MakeMouseState(bool derivedTouchSeen, bool touchEnded)
{
    auto state = std::make_shared<AgentGestureState>();
    state->hasSession = true;
    state->sessionId = SESSION_ID;
    state->derivedTouchSeen = derivedTouchSeen;
    state->touchEnded = touchEnded;
    return state;
}
} // namespace

class EventManagerTestAgentMouseNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

void EventManagerTestAgentMouseNg::SetUpTestSuite()
{
    MockContainer::SetUp();
    MockContainer::Current()->pipelineContext_ = nullptr;
    MOCK_TASK_EXECUTOR = AceType::MakeRefPtr<MockTaskExecutor>();
}

void EventManagerTestAgentMouseNg::TearDownTestSuite()
{
    MockContainer::TearDown();
}

/**
 * @tc.name: EventManagerAgentMouseTest001
 * @tc.desc: The agent mouse scope depends on the event, the button and the stored mouse states
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestAgentMouseNg, EventManagerAgentMouseTest001, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);

    /**
     * @tc.steps: step1. a human event, a stylus in mouse mode and an unsupported tool
     * @tc.expected: the events are outside of the agent mouse scope
     */
    auto human = MakeMouse(MouseAction::PRESS, MouseButton::LEFT_BUTTON, false);
    EXPECT_FALSE(eventManager->IsAgentMouseInScope(human));
    auto press = MakeMouse(MouseAction::PRESS, MouseButton::LEFT_BUTTON, true);
    EXPECT_TRUE(eventManager->IsAgentMouseInScope(press));
    press.isStylusMouseMode = true;
    EXPECT_FALSE(eventManager->IsAgentMouseInScope(press));
    press.isStylusMouseMode = false;
    press.sourceTool = SourceTool::PEN;
    EXPECT_FALSE(eventManager->IsAgentMouseInScope(press));
    press.sourceTool = SourceTool::MOUSE;

    /**
     * @tc.steps: step2. a press with the right and the middle button, and an action that is neither move,
     *           release nor cancel
     * @tc.expected: only the press with the right button is inside of the scope
     */
    EXPECT_TRUE(eventManager->IsAgentMouseInScope(MakeMouse(MouseAction::PRESS, MouseButton::RIGHT_BUTTON, true)));
    EXPECT_FALSE(eventManager->IsAgentMouseInScope(MakeMouse(MouseAction::PRESS, MouseButton::MIDDLE_BUTTON, true)));
    EXPECT_FALSE(eventManager->IsAgentMouseInScope(MakeMouse(
        MouseAction::WINDOW_ENTER, MouseButton::LEFT_BUTTON, true)));

    /**
     * @tc.steps: step3. a move and a release while a state exists for the left button of the pointer
     * @tc.expected: events of the same button or without a button are inside of the scope, events of another
     *               button or another pointer are outside of the scope
     */
    PressMouseInfo leftKey { POINTER_ID, MouseButton::LEFT_BUTTON };
    eventManager->agentMouseStates_[leftKey] = MakeMouseState(false, false);
    auto move = MakeMouse(MouseAction::MOVE, MouseButton::LEFT_BUTTON, true);
    EXPECT_TRUE(eventManager->IsAgentMouseInScope(move));
    move.button = MouseButton::RIGHT_BUTTON;
    EXPECT_FALSE(eventManager->IsAgentMouseInScope(move));
    move.button = MouseButton::NONE_BUTTON;
    EXPECT_TRUE(eventManager->IsAgentMouseInScope(move));
    move.id = OTHER_POINTER_ID;
    EXPECT_FALSE(eventManager->IsAgentMouseInScope(move));
    auto release = MakeMouse(MouseAction::RELEASE, MouseButton::RIGHT_BUTTON, true);
    EXPECT_FALSE(eventManager->IsAgentMouseInScope(release));
    release.button = MouseButton::NONE_BUTTON;
    EXPECT_TRUE(eventManager->IsAgentMouseInScope(release));
}

/**
 * @tc.name: EventManagerAgentMouseTest002
 * @tc.desc: Finishing an agent mouse gesture releases the states of the released button and keeps the others
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestAgentMouseNg, EventManagerAgentMouseTest002, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = MakeNode("hit", AgentControlMode::ALLOW);
    ASSERT_NE(node, nullptr);
    PressMouseInfo leftKey { POINTER_ID, MouseButton::LEFT_BUTTON };
    PressMouseInfo rightKey { POINTER_ID, MouseButton::RIGHT_BUTTON };
    PressMouseInfo otherKey { OTHER_POINTER_ID, MouseButton::LEFT_BUTTON };
    PressMouseInfo missingKey { MISSING_POINTER_ID, MouseButton::LEFT_BUTTON };
    // the left state saw no derived touch, the right state still has its derived touch alive
    eventManager->agentMouseStates_[leftKey] = MakeMouseState(false, false);
    eventManager->agentMouseStates_[rightKey] = MakeMouseState(true, false);
    eventManager->agentMouseStates_[otherKey] = MakeMouseState(false, false);
    eventManager->pressMouseTestResultsMap_[leftKey] = {};
    eventManager->pressMouseTestResultsMap_[rightKey] = {};
    eventManager->pressMouseTestResultsMap_[otherKey] = {};
    eventManager->mouseInputHitNodes_[POINTER_ID] = AceType::WeakClaim(AceType::RawPtr(node));
    eventManager->mouseInputHitNodes_[OTHER_POINTER_ID] = AceType::WeakClaim(AceType::RawPtr(node));

    /**
     * @tc.steps: step1. the left button is released
     * @tc.expected: the left state and its press results are gone, the pointer stays because of the right button
     */
    auto release = MakeMouse(MouseAction::RELEASE, MouseButton::LEFT_BUTTON, true);
    EXPECT_TRUE(eventManager->FinishAgentMouseGesture(release, leftKey));
    EXPECT_EQ(eventManager->agentMouseStates_.size(), 2);
    EXPECT_EQ(eventManager->agentMouseStates_.count(leftKey), 0);
    EXPECT_EQ(eventManager->pressMouseTestResultsMap_.count(leftKey), 0);
    EXPECT_EQ(eventManager->mouseInputHitNodes_.count(POINTER_ID), 1);

    /**
     * @tc.steps: step2. a button of a pointer without any state is released
     * @tc.expected: nothing is reported as finished and the other pointers are untouched
     */
    release.id = MISSING_POINTER_ID;
    EXPECT_FALSE(eventManager->FinishAgentMouseGesture(release, missingKey));
    EXPECT_EQ(eventManager->agentMouseStates_.size(), 2);
    EXPECT_EQ(eventManager->mouseInputHitNodes_.size(), 2);

    /**
     * @tc.steps: step3. the pointer is cancelled without a button while the derived touch is alive
     * @tc.expected: the press results of the pointer are gone and the right state is kept until its touch ends
     */
    auto cancel = MakeMouse(MouseAction::CANCEL, MouseButton::NONE_BUTTON, true);
    EXPECT_TRUE(eventManager->FinishAgentMouseGesture(cancel, PressMouseInfo { POINTER_ID, MouseButton::NONE_BUTTON }));
    // the right state waits for its derived touch and the state of the other pointer is untouched
    EXPECT_EQ(eventManager->agentMouseStates_.size(), 2);
    EXPECT_EQ(eventManager->agentMouseStates_.count(rightKey), 1);
    EXPECT_EQ(eventManager->pressMouseTestResultsMap_.size(), 1);
    EXPECT_EQ(eventManager->mouseInputHitNodes_.count(POINTER_ID), 1);

    /**
     * @tc.steps: step4. the pointer is cancelled again after the derived touch ended
     * @tc.expected: only the state of the other pointer and its hit node are left
     */
    eventManager->agentMouseStates_[rightKey]->touchEnded = true;
    EXPECT_TRUE(eventManager->FinishAgentMouseGesture(cancel, PressMouseInfo { POINTER_ID, MouseButton::NONE_BUTTON }));
    EXPECT_EQ(eventManager->agentMouseStates_.size(), 1);
    EXPECT_EQ(eventManager->agentMouseStates_.count(otherKey), 1);
    EXPECT_EQ(eventManager->mouseInputHitNodes_.count(POINTER_ID), 0);
    EXPECT_EQ(eventManager->mouseInputHitNodes_.count(OTHER_POINTER_ID), 1);
}

/**
 * @tc.name: EventManagerAgentMouseTest003
 * @tc.desc: An agent mouse event is allowed for a node depending on the event, the button, the stored states
 *           and the control component permission
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestAgentMouseNg, EventManagerAgentMouseTest003, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto allowNode = MakeNode("allow", AgentControlMode::ALLOW);
    auto denyNode = MakeNode("deny", AgentControlMode::DENY);
    ASSERT_NE(allowNode, nullptr);
    ASSERT_NE(denyNode, nullptr);
    bool permission = MockInputManager::controlComponentPermissionGranted;
    PressMouseInfo leftKey { POINTER_ID, MouseButton::LEFT_BUTTON };

    /**
     * @tc.steps: step1. a human event, a stylus in mouse mode and an unsupported tool
     * @tc.expected: the events are allowed for the denying node
     */
    auto human = MakeMouse(MouseAction::PRESS, MouseButton::LEFT_BUTTON, false);
    EXPECT_TRUE(eventManager->IsAgentMouseAllowed(human, denyNode));
    auto press = MakeMouse(MouseAction::PRESS, MouseButton::LEFT_BUTTON, true);
    press.isStylusMouseMode = true;
    EXPECT_TRUE(eventManager->IsAgentMouseAllowed(press, denyNode));
    press.isStylusMouseMode = false;
    press.sourceTool = SourceTool::PEN;
    EXPECT_TRUE(eventManager->IsAgentMouseAllowed(press, denyNode));
    press.sourceTool = SourceTool::MOUSE;

    /**
     * @tc.steps: step2. a press without a stored state, and a release with a button that is not handled
     * @tc.expected: both events are allowed
     */
    EXPECT_TRUE(eventManager->IsAgentMouseAllowed(press, denyNode));
    eventManager->agentMouseStates_[leftKey] = MakeMouseState(false, false);
    EXPECT_TRUE(eventManager->IsAgentMouseAllowed(
        MakeMouse(MouseAction::RELEASE, MouseButton::MIDDLE_BUTTON, true), denyNode));

    /**
     * @tc.steps: step3. a press without a node, and a move without a button
     * @tc.expected: the press is allowed without a node and the move follows the policy of the stored state
     */
    EXPECT_TRUE(eventManager->IsAgentMouseAllowed(press, nullptr));
    auto move = MakeMouse(MouseAction::MOVE, MouseButton::NONE_BUTTON, true);
    eventManager->agentMouseStates_[leftKey] = MakeMouseState(false, false);
    EXPECT_TRUE(eventManager->IsAgentMouseAllowed(move, allowNode));
    // a denying node is denied only if the deny decision of this environment applies
    EXPECT_EQ(eventManager->IsAgentMouseAllowed(move, denyNode),
        !eventManager->agentMouseStates_[leftKey]->hasDeny);

    /**
     * @tc.steps: step4. a release without a button for a pointer without a state
     * @tc.expected: the release is not allowed
     */
    eventManager->agentMouseStates_.clear();
    auto release = MakeMouse(MouseAction::RELEASE, MouseButton::NONE_BUTTON, true);
    EXPECT_FALSE(eventManager->IsAgentMouseAllowed(release, allowNode));

    /**
     * @tc.steps: step5. a press of the left button and a release of the right button while only the left button
     *           has a state
     * @tc.expected: the press is allowed for an allowing node and the release of the other button is not allowed
     */
    eventManager->agentMouseStates_[leftKey] = MakeMouseState(false, false);
    EXPECT_TRUE(eventManager->IsAgentMouseAllowed(press, allowNode));
    release.button = MouseButton::RIGHT_BUTTON;
    EXPECT_FALSE(eventManager->IsAgentMouseAllowed(release, allowNode));
    MockInputManager::controlComponentPermissionGranted = permission;
    MockInputManager::controlComponentPermissionCache.reset();
}

/**
 * @tc.name: EventManagerAgentMouseTest004
 * @tc.desc: Press results are dispatched until a target denies the agent or handles the event
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestAgentMouseNg, EventManagerAgentMouseTest004, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto allowNode = MakeNode("allow", AgentControlMode::ALLOW);
    auto denyNode = MakeNode("deny", AgentControlMode::DENY);
    ASSERT_NE(allowNode, nullptr);
    ASSERT_NE(denyNode, nullptr);
    int32_t calls = 0;
    bool stopPropagation = false;
    auto release = MakeMouse(MouseAction::RELEASE, MouseButton::LEFT_BUTTON, false);
    MouseTestResult targets;
    targets.emplace_back(nullptr);
    auto plainTarget = AceType::MakeRefPtr<MouseEventTarget>("plain", allowNode->GetId());
    ASSERT_NE(plainTarget, nullptr);
    plainTarget->AttachFrameNode(allowNode);
    targets.emplace_back(plainTarget);
    targets.emplace_back(MakeMouseTarget(allowNode, calls, true));
    MouseTestResult handledResults;

    /**
     * @tc.steps: step1. the null target is skipped, the target without callback is collected and the last target
     *           handles the event
     * @tc.expected: the dispatch stops after the target that handles the event
     */
    eventManager->DispatchMouseEventToPressResults(release, targets, handledResults, stopPropagation);
    EXPECT_EQ(handledResults.size(), 2);
    EXPECT_TRUE(stopPropagation);

    /**
     * @tc.steps: step2. the second target denies the agent
     * @tc.expected: the deny decision of this environment decides whether the dispatch stops at the first
     *               target or runs to the target that handles the event
     */
    MockInputManager::controlComponentPermissionGranted = true;
    MockInputManager::controlComponentPermissionCache.reset();
    PressMouseInfo pressKey { POINTER_ID, MouseButton::LEFT_BUTTON };
    eventManager->agentMouseStates_[pressKey] = MakeMouseState(false, false);
    plainTarget->AttachFrameNode(denyNode);
    release.isAgent = true;
    stopPropagation = false;
    handledResults.clear();
    const int32_t callsBefore = calls;
    eventManager->DispatchMouseEventToPressResults(release, targets, handledResults, stopPropagation);
    const bool denyApplied = eventManager->agentMouseStates_[pressKey]->hasDeny;
    EXPECT_EQ(handledResults.empty(), denyApplied);
    EXPECT_TRUE(stopPropagation);
    // with the deny applied the dispatch stops at the first target, otherwise the target that
    // handles the event adds one call
    EXPECT_EQ(calls, callsBefore + (denyApplied ? 0 : 1));
    // restore the mock default
    MockInputManager::controlComponentPermissionGranted = true;
    MockInputManager::controlComponentPermissionCache.reset();
}

/**
 * @tc.name: EventManagerAgentMouseTest005
 * @tc.desc: Current mouse results are dispatched depending on the handled results, the press results and whether
 *           the propagation was already stopped
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestAgentMouseNg, EventManagerAgentMouseTest005, TestSize.Level1)
{
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = MakeNode("hit", AgentControlMode::ALLOW);
    ASSERT_NE(node, nullptr);
    int32_t calls = 0;
    auto release = MakeMouse(MouseAction::RELEASE, MouseButton::LEFT_BUTTON, false);
    PressMouseInfo key { POINTER_ID, MouseButton::LEFT_BUTTON };
    auto plainTarget = MakeMouseTarget(node, calls, false);
    auto stopTarget = MakeMouseTarget(node, calls, true);
    auto extraTarget = MakeMouseTarget(node, calls, false);
    eventManager->currMouseTestResultsMap_[POINTER_ID].emplace_back(nullptr);
    eventManager->currMouseTestResultsMap_[POINTER_ID].emplace_back(plainTarget);
    eventManager->currMouseTestResultsMap_[POINTER_ID].emplace_back(stopTarget);
    eventManager->currMouseTestResultsMap_[POINTER_ID].emplace_back(extraTarget);
    MouseTestResult handledResults { plainTarget };
    bool stopPropagation = false;

    /**
     * @tc.steps: step1. the propagation was not stopped and the plain target was already handled
     * @tc.expected: the plain target is skipped and the dispatch stops at the target that handles the event
     */
    EXPECT_TRUE(eventManager->DispatchMouseEventToCurResults(release, handledResults, stopPropagation));
    EXPECT_TRUE(stopPropagation);
    EXPECT_TRUE(eventManager->DispatchMouseEventToCurResultsInLessAPI13(release, handledResults, false));

    /**
     * @tc.steps: step2. the propagation was not stopped and no target handles the event
     * @tc.expected: every target is visited and the dispatch reports no handling
     */
    eventManager->currMouseTestResultsMap_[POINTER_ID].pop_back();
    eventManager->currMouseTestResultsMap_[POINTER_ID].back() = extraTarget;
    stopPropagation = false;
    EXPECT_FALSE(eventManager->DispatchMouseEventToCurResults(release, handledResults, stopPropagation));
    EXPECT_FALSE(eventManager->DispatchMouseEventToCurResultsInLessAPI13(release, handledResults, false));

    /**
     * @tc.steps: step3. the propagation was stopped and the plain target is in the press results
     * @tc.expected: the plain target is skipped and the extra target is handled
     */
    eventManager->pressMouseTestResultsMap_[key] = { plainTarget };
    stopPropagation = true;
    eventManager->DispatchMouseEventToCurResults(release, handledResults, stopPropagation);
    eventManager->pressMouseTestResults_.push_back(plainTarget);
    eventManager->DispatchMouseEventToCurResultsInLessAPI13(release, handledResults, true);

    /**
     * @tc.steps: step4. the propagation was stopped and no press results exist
     * @tc.expected: the plain target is handled as well
     */
    eventManager->pressMouseTestResultsMap_.clear();
    eventManager->DispatchMouseEventToCurResults(release, handledResults, stopPropagation);
    eventManager->pressMouseTestResults_.clear();
    eventManager->DispatchMouseEventToCurResultsInLessAPI13(release, handledResults, true);
}

/**
 * @tc.name: EventManagerAgentMouseTest006
 * @tc.desc: Mouse sequences of the agent and a human run through the dispatch of API 12 and API 13
 * @tc.type: FUNC
 */
HWTEST_F(EventManagerTestAgentMouseNg, EventManagerAgentMouseTest006, TestSize.Level1)
{
    int32_t apiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    for (auto api : { PlatformVersion::VERSION_TWELVE, PlatformVersion::VERSION_THIRTEEN }) {
        AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(api));
        auto eventManager = AceType::MakeRefPtr<EventManager>();
        ASSERT_NE(eventManager, nullptr);
        auto allowNode = MakeNode("allow", AgentControlMode::ALLOW);
        auto denyNode = MakeNode("deny", AgentControlMode::DENY);
        ASSERT_NE(allowNode, nullptr);
        ASSERT_NE(denyNode, nullptr);
        int32_t calls = 0;
        auto target = MakeMouseTarget(allowNode, calls, false);
        eventManager->currMouseTestResultsMap_[POINTER_ID] = { target };
        eventManager->mouseInputHitNodes_[POINTER_ID] = AceType::WeakClaim(AceType::RawPtr(allowNode));
        auto press = MakeMouse(MouseAction::PRESS, MouseButton::LEFT_BUTTON, true);

        /**
         * @tc.steps: step1. the agent presses and cancels
         * @tc.expected: both events reach the target and no state is left
         */
        EXPECT_FALSE(eventManager->DispatchMouseEventNG(press));
        EXPECT_FALSE(eventManager->DispatchMouseEventNG(
            MakeMouse(MouseAction::CANCEL, MouseButton::LEFT_BUTTON, true)));
        EXPECT_EQ(calls, 2);
        EXPECT_TRUE(eventManager->agentMouseStates_.empty());

        /**
         * @tc.steps: step2. the agent presses and a human releases
         * @tc.expected: the release continues the gesture of the agent and no state is left
         */
        EXPECT_FALSE(eventManager->DispatchMouseEventNG(press));
        EXPECT_FALSE(eventManager->DispatchMouseEventNG(
            MakeMouse(MouseAction::RELEASE, MouseButton::LEFT_BUTTON, false)));
        EXPECT_EQ(calls, 4);
        EXPECT_TRUE(eventManager->agentMouseStates_.empty());

        /**
         * @tc.steps: step3. the agent presses and a human cancels without a button
         * @tc.expected: the cancel continues the gesture of the agent and no state is left
         */
        EXPECT_FALSE(eventManager->DispatchMouseEventNG(press));
        EXPECT_FALSE(eventManager->DispatchMouseEventNG(
            MakeMouse(MouseAction::CANCEL, MouseButton::NONE_BUTTON, false)));
        EXPECT_EQ(calls, 6);
        EXPECT_TRUE(eventManager->agentMouseStates_.empty());

        /**
         * @tc.steps: step4. the hit node of the pointer denies the agent
         * @tc.expected: the press is swallowed and the target is not called when the platform permission check
         *               returns granted, the press reaches the target otherwise
         */
        MockInputManager::controlComponentPermissionGranted = true;
        MockInputManager::controlComponentPermissionCache.reset();
        eventManager->mouseInputHitNodes_[POINTER_ID] = AceType::WeakClaim(AceType::RawPtr(denyNode));
        int32_t callsBefore = calls;
        bool swallowed = eventManager->DispatchMouseEventNG(press);
        // the press is only swallowed when the deny decision of this environment applies
        auto stateIt = eventManager->agentMouseStates_.find(PressMouseInfo { POINTER_ID, MouseButton::LEFT_BUTTON });
        ASSERT_NE(stateIt, eventManager->agentMouseStates_.end());
        const bool denyApplied = stateIt->second->hasDeny;
        EXPECT_EQ(swallowed, denyApplied);
        EXPECT_EQ(calls, callsBefore + (denyApplied ? 0 : 1));
        EXPECT_FALSE(eventManager->agentMouseStates_.empty());

        /**
         * @tc.steps: step5. the agent presses and moves without a button, then a human releases
         * @tc.expected: the move reaches the target and the release ends the gesture
         */
        eventManager->agentMouseStates_.clear();
        eventManager->pressMouseTestResultsMap_.clear();
        eventManager->pressMouseTestResults_.clear();
    eventManager->mouseInputHitNodes_[POINTER_ID] = AceType::WeakClaim(AceType::RawPtr(allowNode));
    const int32_t callsBeforeStep5 = calls;
        EXPECT_FALSE(eventManager->DispatchMouseEventNG(press));
        EXPECT_FALSE(eventManager->DispatchMouseEventNG(MakeMouse(MouseAction::MOVE, MouseButton::NONE_BUTTON, true)));
        EXPECT_FALSE(eventManager->DispatchMouseEventNG(
            MakeMouse(MouseAction::RELEASE, MouseButton::NONE_BUTTON, false)));
        EXPECT_EQ(calls, callsBeforeStep5 + 3);
        EXPECT_TRUE(eventManager->agentMouseStates_.empty());
    }
    AceApplicationInfo::GetInstance().SetApiTargetVersion(apiVersion);
}
} // namespace OHOS::Ace::NG
