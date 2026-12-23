/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#include "core/common/event_manager.h"

#include <type_traits>
#include <unordered_set>

#include "base/log/log_wrapper_without_instance.h"
#include "base/mousestyle/mouse_style.h"
#include "base/input_manager/input_manager.h"
#include "base/log/dump_log.h"
#include "base/thread/frame_trace_adapter.h"
#include "core/common/ace_application_info.h"
#include "core/common/container.h"
#include "core/common/reporter/reporter.h"
#include "core/common/xcollie/xcollieInterface.h"
#include "core/components/text_overlay/text_overlay_manager.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/node_sensitive_input.h"
#include "core/components_ng/event/event_constants.h"
#include "core/components_ng/event/error_reporter/general_interaction_error_reporter.h"
#include "core/components_ng/gestures/recognizers/gestures_extra_handler.h"
#include "core/components_ng/gestures/recognizers/recognizer_group.h"
#include "core/components_ng/manager/smart_gesture/smart_gesture_manager.h"
#include "core/components_ng/manager/gesture_debug/gesture_debug_boundary_manager.h"
#include "core/components_ng/manager/interaction_observer/ui_info_collection_manager.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/manager/gesture/active_recognizer_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/relaxed_interaction/base_executor.h"
#include "core/components_ng/pattern/window_scene/helper/window_scene_helper.h"
#include "core/event/focus_axis_event.h"
#include "core/event/crown_event.h"
#include "core/event/coasting_axis_event_generator.h"
#include "core/event/resample_algo.h"
#include "core/components_ng/manager/handedness/handedness_manager.h"
#include "core/pipeline/base/render_node.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "core/components_ng/relaxed_interaction/relaxed_interaction_types.h"
#include "core/components_ng/relaxed_interaction/relaxed_interaction_manager.h"
#include "core/components_ng/event/touch_pad_event_manager.h"

namespace OHOS::Ace {
constexpr int32_t DUMP_DOUBLE_NUMBER = 2;
constexpr int32_t DUMP_START_NUMBER = 3;
constexpr int32_t DUMP_LIMIT_SIZE = 500;
constexpr int64_t EVENT_CLEAR_DURATION = 2000;
constexpr int64_t TRANSLATE_NS_TO_MS = 1000000;
constexpr int32_t MIN_DUMP_SIZE = 1;
constexpr int32_t MAX_DUMP_SIZE = 5;
constexpr int32_t MIN_PARAM_SIZE = 1;
constexpr int32_t COUNT_PARAM_SIZE = 3;
constexpr int32_t EVENT_HANDLE = 100000;
constexpr int32_t POST_ONCE = 1;

void CollectAgentInputNodes(const RefPtr<TouchEventTarget>& target, std::vector<RefPtr<NG::FrameNode>>& nodes,
    std::unordered_set<const TouchEventTarget*>& visited)
{
    CHECK_NULL_VOID(target);
    if (!visited.emplace(AceType::RawPtr(target)).second) {
        return;
    }
    auto group = AceType::DynamicCast<NG::RecognizerGroup>(target);
    if (group) {
        for (const auto& child : group->GetGroupRecognizer()) {
            CollectAgentInputNodes(child, nodes, visited);
        }
    }
    auto recognizer = AceType::DynamicCast<NG::NGGestureRecognizer>(target);
    if (recognizer) {
        for (const auto& bridge : recognizer->GetBridgeObj()) {
            CollectAgentInputNodes(bridge.Upgrade(), nodes, visited);
        }
    }
    auto node = target->GetAttachedNode().Upgrade();
    if (node) {
        nodes.emplace_back(node);
    }
}

void CollectAgentInputNodes(const RefPtr<MouseEventTarget>& target, std::vector<RefPtr<NG::FrameNode>>& nodes,
    std::unordered_set<const TouchEventTarget*>&)
{
    CHECK_NULL_VOID(target);
    auto node = target->GetAttachedNode().Upgrade();
    if (node) {
        nodes.emplace_back(node);
    }
}

void FreezeAgentNode(NG::AgentGestureState& state, const RefPtr<NG::FrameNode>& node)
{
    CHECK_NULL_VOID(node);
    if (state.nodes.count(node->GetId())) {
        return;
    }
    auto compId = node->GetInspectorId().value_or("");
    if (compId.empty()) {
        compId = std::to_string(node->GetId());
    }
    const bool hasControlMode = node->HasAgentControlMode();
    const bool allowed = !InputManager::HasControlComponentPermission() || !hasControlMode ||
        node->GetAgentControlMode() == NG::AgentControlMode::ALLOW;
    state.nodes.emplace(node->GetId(), NG::NodeSnapshot {
        std::move(compId), node->GetTag(), allowed, hasControlMode });
}

void FreezeAgentTargets(const TouchTestResult& targets, NG::AgentGestureState& state)
{
    std::vector<RefPtr<NG::FrameNode>> nodes;
    std::unordered_set<const TouchEventTarget*> visited;
    for (const auto& target : targets) {
        CollectAgentInputNodes(target, nodes, visited);
    }
    for (const auto& node : nodes) {
        FreezeAgentNode(state, node);
    }
}

void FreezeAgentTargets(const MouseTestResult& targets, NG::AgentGestureState& state,
    const RefPtr<NG::FrameNode>& hitNode)
{
    FreezeAgentNode(state, hitNode);
    for (const auto& target : targets) {
        auto node = target ? target->GetAttachedNode().Upgrade() : nullptr;
        FreezeAgentNode(state, node);
    }
}

void RecordAgentDeny(NG::AgentGestureState& state, const NG::NodeSnapshot& snapshot, int32_t nodeId)
{
    state.hasDeny = true;
    state.denyNodeId = nodeId;
    state.denyCompId = snapshot.compId;
    state.denyTag = snapshot.tag;
}

void ReportAgentDeny(const NG::AgentGestureState& state)
{
    if (!state.hasSession || !state.hasDeny || state.denyNodeId == -1) {
        return;
    }
    NG::AgentInputResult result;
    result.sessionId = state.sessionId;
    result.callingUid = state.callingUid;
    result.instanceId = state.instanceId;
    result.nodeId = state.denyNodeId;
    result.compId = state.denyCompId;
    result.tag = state.denyTag;
    result.bundleName = AceApplicationInfo::GetInstance().GetPackageName();
    result.allowed = false;
    result.reason = NG::AGENT_DENY_REASON_COMPONENT_MODE;
    InputManager::ReportAgentInputDecision(result);
}

bool TryDeliverAgentNode(NG::AgentGestureState& state, const RefPtr<NG::FrameNode>& node)
{
    if (state.hasDeny) {
        return false;
    }
    if (!node) {
        return true;
    }
    int32_t nodeId = node->GetId();
    auto it = state.nodes.find(nodeId);
    if (it == state.nodes.end()) {
        FreezeAgentNode(state, node);
        it = state.nodes.find(nodeId);
        if (it == state.nodes.end()) {
            return true;
        }
    }
    if (!it->second.allowed && it->second.hasControlMode) {
        RecordAgentDeny(state, it->second, nodeId);
        ReportAgentDeny(state);
        return false;
    }
    return true;
}

template<typename EventType>
void NotifyAgentInputAttempt(const EventType& event, const RefPtr<NG::FrameNode>& node)
{
    CHECK_NULL_VOID(node);
    NG::NodeSensitiveInputInfo info;
    info.isAgent = event.isAgent;
    if constexpr (std::is_same_v<EventType, TouchEvent>) {
        info.type = NG::NodeSensitiveInputEventType::TOUCH;
        info.touchEvent = &event;
    } else {
        info.type = NG::NodeSensitiveInputEventType::MOUSE;
        info.mouseEvent = &event;
    }
    NG::NotifyNodeSensitiveInput(node, info);
}

bool IsMouseDerivedTouchEvent(const TouchEvent& event)
{
    return event.sourceType == SourceType::MOUSE;
}

PressMouseInfo GetMouseSourceKey(const TouchEvent& event)
{
    auto button = static_cast<MouseButton>(event.originalId - MOUSE_BASE_ID);
    if (button != MouseButton::LEFT_BUTTON && button != MouseButton::RIGHT_BUTTON) {
        button = MouseButton::LEFT_BUTTON;
    }
    return { event.id - event.originalId, button };
}

std::shared_ptr<NG::AgentGestureState> CreateAgentGestureState(const TouchEvent& event, int32_t instanceId)
{
    auto state = std::make_shared<NG::AgentGestureState>();
    state->hasSession = event.hasSafSessionId;
    state->sessionId = event.safSessionId;
    state->agentWindowId = event.agentWindowId;
    state->callingUid = event.callingUid;
    state->instanceId = instanceId;
    return state;
}

std::shared_ptr<NG::AgentGestureState> CreateAgentGestureState(const KeyEvent& event, int32_t instanceId)
{
    auto state = std::make_shared<NG::AgentGestureState>();
    state->hasSession = event.hasSafSessionId;
    state->sessionId = event.safSessionId;
    state->agentWindowId = event.agentWindowId;
    state->callingUid = event.callingUid;
    state->instanceId = instanceId;
    return state;
}

template<typename EventType>
void RestoreAgentGestureIdentity(EventType& event, const NG::AgentGestureState& state)
{
    event.isAgent = true;
    event.agentWindowId = state.agentWindowId;
    event.callingUid = state.callingUid;
    event.hasSafSessionId = state.hasSession;
    event.safSessionId = state.sessionId;
}

template<typename EventType>
bool MatchesAgentGestureContext(const NG::AgentGestureState& state, const EventType& event)
{
    if (!event.isAgent || state.agentWindowId != event.agentWindowId ||
        state.callingUid != event.callingUid || state.hasSession != event.hasSafSessionId) {
        return false;
    }
    return !state.hasSession || state.sessionId == event.safSessionId;
}

template<typename StateMap>
void ResetAgentDenyStates(StateMap& states, const MouseEvent& event)
{
    for (auto& item : states) {
        if (item.first.id == event.id) {
            item.second->hasDeny = false;
        }
    }
}

bool IsAgentControlSourceTool(SourceTool tool)
{
    return tool == SourceTool::UNKNOWN || tool == SourceTool::FINGER || tool == SourceTool::MOUSE;
}

bool IsAgentEnterCode(const KeyEvent& event)
{
    return !event.isRedispatch &&
        (event.code == KeyCode::KEY_ENTER || event.code == KeyCode::KEY_NUMPAD_ENTER);
}

bool IsAgentKeyEvent(const KeyEvent& event)
{
    return event.isAgent && IsAgentEnterCode(event);
}

bool EventManager::IsAgentTouchInScope(const TouchEvent& event)
{
    return event.isAgent && !event.isStylusMouseMode &&
        IsAgentControlSourceTool(event.sourceTool) &&
        IsAgentControlSourceTool(event.primitiveSourceTool);
}

namespace {
const std::string& GetInputLogNodeTag(const std::string& tag)
{
    static const std::unordered_map<std::string, std::string> TAG_ABBREVIATIONS = {
        { V2::STACK_ETS_TAG, "S" }, { V2::COLUMN_ETS_TAG, "C" }, { V2::ROW_ETS_TAG, "R" },
        { V2::FLEX_ETS_TAG, "F" }, { V2::TEXT_ETS_TAG, "T" }, { V2::IMAGE_ETS_TAG, "I" },
        { V2::BUTTON_ETS_TAG, "B" }, { V2::LIST_ETS_TAG, "L" }, { V2::LIST_ITEM_ETS_TAG, "LI" },
        { V2::GRID_ETS_TAG, "G" }, { V2::GRID_ITEM_ETS_TAG, "GI" }, { V2::SCROLL_ETS_TAG, "Sc" },
        { V2::SWIPER_ETS_TAG, "Sw" }, { V2::RELATIVE_CONTAINER_ETS_TAG, "RC" }, { V2::PAGE_ETS_TAG, "P" },
    };
    auto iter = TAG_ABBREVIATIONS.find(tag);
    return iter == TAG_ABBREVIATIONS.end() ? tag : iter->second;
}

const std::string& GetInputLogRecognizerCode(const std::string& type)
{
    static const std::unordered_map<std::string, std::string> RECOGNIZER_CODES = {
        { "ClickRecognizer", "1" }, { "LongPressRecognizer", "2" }, { "PanRecognizer", "3" },
        { "PinchRecognizer", "4" }, { "RotationRecognizer", "5" }, { "SwipeRecognizer", "6" },
    };
    auto iter = RECOGNIZER_CODES.find(type);
    return iter == RECOGNIZER_CODES.end() ? type : iter->second;
}

std::string BuildInputLogRecognizerInfo(
    const std::map<std::string, std::list<NG::TouchTestResultInfo>>& hittedRecognizerInfo)
{
    std::string resultInfo = "TTHRTI:";
    for (const auto& item : hittedRecognizerInfo) {
        resultInfo.append(GetInputLogRecognizerCode(item.first)).append(":");
        bool firstNode = true;
        for (const auto& nodeInfo : item.second) {
            if (!firstNode) {
                resultInfo.append(",");
            }
            resultInfo.append(GetInputLogNodeTag(nodeInfo.tag));
            firstNode = false;
        }
        resultInfo.append(";");
    }
    return resultInfo;
}

void AppendInputLogStateHistory(std::string& log, const std::list<StateRecord>& stateHistory)
{
    for (const auto& state : stateHistory) {
        if (state.procedure.find("Down") != std::string::npos) {
            log += ", prcd: D";
        } else if (state.procedure.find("Move") != std::string::npos) {
            log += ", prcd: M";
        } else {
            log += ", prcd: U";
        }
        log += ", state: " + state.state;
        if (state.extraInfo != "") {
            log += ", extraInfo: " + state.extraInfo;
        }
    }
}
} // namespace

std::function<Offset()> CreateCurrentLocalLocationGetter(const Offset& globalOffset, const Offset& localOffset,
    const WeakPtr<NG::FrameNode>& weakNode, bool needPostEvent, int32_t postEventNodeId)
{
    return [weakNode, needPostEvent, postEventNodeId, globalOffset, localOffset]() -> Offset {
        CHECK_NULL_RETURN(weakNode.Upgrade(), localOffset);
        NG::PointF currentLocalPoint(globalOffset.GetX(), globalOffset.GetY());
        NG::NGGestureRecognizer::Transform(currentLocalPoint, weakNode, true, needPostEvent, postEventNodeId);
        return Offset(currentLocalPoint.GetX(), currentLocalPoint.GetY());
    };
}

std::list<FingerInfo> BuildTouchFingerList(const TouchEvent& touchEvent, const WeakPtr<NG::FrameNode>& weakNode)
{
    std::list<FingerInfo> fingerList;
    for (const auto& point : touchEvent.pointers) {
        NG::PointF localPoint(point.x, point.y);
        NG::NGGestureRecognizer::Transform(localPoint, weakNode, false);
        auto localOffset = Offset(localPoint.GetX(), localPoint.GetY());
        fingerList.emplace_back(FingerInfo { point.originalId, point.operatingHand, Offset(point.x, point.y),
            localOffset, Offset(point.screenX, point.screenY), Offset(point.globalDisplayX, point.globalDisplayY),
            touchEvent.sourceType, touchEvent.sourceTool,
            CreateCurrentLocalLocationGetter(
                Offset(point.x, point.y), localOffset, weakNode, touchEvent.passThrough, touchEvent.postEventNodeId) });
    }
    return fingerList;
}

static bool IsEscapeRecognizerInGestureTree(const RefPtr<NG::NGGestureRecognizer>& recognizer,
    const std::set<NG::NGGestureRecognizer*>& gestureRoots)
{
    CHECK_NULL_RETURN(recognizer, false);
    auto parent = recognizer->GetGestureGroup().Upgrade();
    while (parent) {
        auto group = AceType::DynamicCast<NG::RecognizerGroup>(parent);
        if (group && gestureRoots.find(AceType::RawPtr(group)) != gestureRoots.end()) {
            return true;
        }
        parent = parent->GetGestureGroup().Upgrade();
    }
    return false;
}

void EventManager::TouchTest(const TouchEvent& touchPoint, const RefPtr<RenderNode>& renderNode,
    TouchRestrict& touchRestrict, const Offset& offset, float viewScale, bool needAppend)
{
    ContainerScope scope(instanceId_);

    ACE_FUNCTION_TRACE();
    CHECK_NULL_VOID(renderNode);
    // first clean.
    referee_->CleanGestureScope(touchPoint.id);
    // collect
    TouchTestResult hitTestResult;
    const Point point { touchPoint.x, touchPoint.y, touchPoint.sourceType };
    // For root node, the parent local point is the same as global point.
    renderNode->TouchTest(point, point, touchRestrict, hitTestResult);
    if (needAppend) {
#ifdef OHOS_STANDARD_SYSTEM
        for (auto entry = hitTestResult.begin(); entry != hitTestResult.end(); ++entry) {
            if ((*entry)) {
                (*entry)->SetSubPipelineGlobalOffset(offset, viewScale);
            }
        }
#endif
        TouchTestResult prevHitTestResult = touchTestResults_[touchPoint.id];
        hitTestResult.splice(hitTestResult.end(), prevHitTestResult);
    }
    touchTestResults_[touchPoint.id] = std::move(hitTestResult);
}

void EventManager::TouchTest(const TouchEvent& touchPoint, const RefPtr<NG::FrameNode>& frameNode,
    TouchRestrict& touchRestrict, const Offset& offset, float viewScale, bool needAppend)
{
    ContainerScope scope(instanceId_);

    ACE_FUNCTION_TRACE();
    CHECK_NULL_VOID(frameNode);
    if (!curAccessibilityHoverResults_.empty()) {
        FalsifyHoverCancelEventAndDispatch(touchPoint);
    }
    
    if (lastDownFingerNumber_ == 0 && touchPoint.type == TouchType::DOWN &&
        !needAppend && axisTouchTestResults_.empty()) {
        auto activeRecognizerManager = GetOrCreateActiveRecognizerManager();
        if (activeRecognizerManager) {
            activeRecognizerManager->CheckAndCleanBeforeNewTouch(touchPoint.id);
        }
    }
    
    // collect
    TouchTestResult hitTestResult;
    const NG::PointF point { touchPoint.x, touchPoint.y };
    CheckMousePendingRecognizersState(touchPoint);
    CleanRefereeBeforeTouchTest(touchPoint, needAppend);
    onTouchTestDoneFrameNodeList_.clear();
    ResponseLinkResult responseLinkResult;

    bool isRealTouch =
        (touchPoint.sourceTool == SourceTool::FINGER && !touchPoint.passThrough &&
            touchPoint.convertInfo.first == UIInputEventType::NONE && touchPoint.sourceType == SourceType::TOUCH);
    hitTestRecordInfo_ = { isRealTouch, touchPoint.screenX, touchPoint.screenY, touchPoint.id, touchPoint.time,
        touchPoint.type };
#ifdef GESTURE_DEBUG_BOUNDARY_SUPPORTED
    // Reset all gesture debug boundaries when a new gesture round starts.
    if (SystemProperties::GetGestureDebugBoundaryEnabled() && downFingerIds_.size() == 1) {
        auto& gestureDebugBoundaryManager = GetGestureDebugBoundaryManager();
        CHECK_NULL_VOID(gestureDebugBoundaryManager);
        gestureDebugBoundaryManager->ResetAllGesturesOnNewRound();
    }
#endif
    // For root node, the parent local point is the same as global point.
    touchRestrict.sensitiveInputHitNode.Reset();
    frameNode->TouchTest(point, point, point, touchRestrict, hitTestResult, touchPoint.id, responseLinkResult);
    touchInputHitNodes_[touchPoint.id] = touchRestrict.sensitiveInputHitNode;
    NotifyHitTestFrameNodeListener(touchPoint);
    hitTestRecordInfo_ = std::nullopt;
    if (touchPoint.type == TouchType::DOWN && coastingAxisEventGenerator_) {
        coastingAxisEventGenerator_->NotifyTouchTestResult(hitTestResult, point);
    }
    TouchTestResult savePrevHitTestResult = touchTestResults_[touchPoint.id];
    SetResponseLinkRecognizers(hitTestResult, responseLinkResult, touchPoint.passThrough);
    ExecuteTouchTestDoneCallback(touchPoint, responseLinkResult);
    if (needAppend) {
#ifdef OHOS_STANDARD_SYSTEM
        for (const auto& entry : hitTestResult) {
            if (entry) {
                entry->SetSubPipelineGlobalOffset(offset, viewScale);
            }
        }
#endif
        TouchTestResult prevHitTestResult = touchTestResults_[touchPoint.id];
        hitTestResult.splice(hitTestResult.end(), prevHitTestResult);
    }
    std::list<RefPtr<NG::NGGestureRecognizer>> hitTestRecognizers;
    for (const auto& item : hitTestResult) {
        auto recognizer = AceType::DynamicCast<NG::NGGestureRecognizer>(item);
        if (recognizer) {
            hitTestRecognizers.emplace_back(recognizer);
        }
    }
    SetHittedFrameNode(hitTestRecognizers);
    ProcessTouchTestWithReferee(touchPoint, frameNode, touchRestrict, offset, viewScale, needAppend, hitTestResult);
}

void EventManager::ProcessTouchTestWithReferee(const TouchEvent& touchPoint, const RefPtr<NG::FrameNode>& frameNode,
    TouchRestrict& touchRestrict, const Offset& offset, float viewScale, bool needAppend,
    const TouchTestResult& hitTestResult)
{
    auto currentReferee = refereeNG_;
    int32_t eventHandleId = touchPoint.eventHandleId;
    currentReferee = GetCurrentReferee(touchPoint.isNewReferee, eventHandleId);
    CHECK_NULL_VOID(currentReferee);
    currentReferee->AddGestureToScope(touchPoint.id, hitTestResult);
    touchTestResults_[touchPoint.id] = std::move(hitTestResult);

    CheckRefereeStateAndReTouchTest(touchPoint, frameNode, touchRestrict, offset, viewScale, needAppend);
    auto nodeInfo = GetTouchTestResultInfo(touchPoint, frameNode);
    auto recognizerInfo = GetTouchTestResultRecognizers(touchTestResults_[touchPoint.id]);
    LogTouchTestResult(touchPoint.touchEventId, nodeInfo, recognizerInfo);
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee->UpdateGestureReferee(touchPoint.id);
    }
}

void EventManager::AxisTouchTestResultsClear(int32_t eventHandleId)
{
    if (postEventRefereeWithStrategyNG_.empty()) {
        axisTouchTestResults_.clear();
        return;
    }
    auto referee = postEventRefereeWithStrategyNG_[eventHandleId / EVENT_HANDLE];
    for (auto it = axisTouchTestResults_.begin(); it != axisTouchTestResults_.end();) {
        if (postEventRefereeWithStrategyNG_[it->first / EVENT_HANDLE] == referee) {
            it = axisTouchTestResults_.erase(it);
        } else {
            ++it;
        }
    }
}

void EventManager::TouchTestResultsClear(int32_t eventHandleId)
{
    if (postEventRefereeWithStrategyNG_.empty()) {
        touchTestResults_.clear();
        agentTouchStates_.clear();
        touchInputHitNodes_.clear();
        return;
    }
    auto referee = postEventRefereeWithStrategyNG_[eventHandleId / EVENT_HANDLE];
    for (auto it = touchTestResults_.begin(); it != touchTestResults_.end();) {
        if (postEventRefereeWithStrategyNG_[it->first / EVENT_HANDLE] == referee) {
            agentTouchStates_.erase(it->first);
            touchInputHitNodes_.erase(it->first);
            it = touchTestResults_.erase(it);
        } else {
            ++it;
        }
    }
}

void EventManager::DownFingerIdsClear(int32_t eventHandleId)
{
    if (postEventRefereeWithStrategyNG_.empty()) {
        downFingerIds_.clear();
        return;
    }
    auto referee = postEventRefereeWithStrategyNG_[eventHandleId / EVENT_HANDLE];
    for (auto it = downFingerIds_.begin(); it != downFingerIds_.end();) {
        if (postEventRefereeWithStrategyNG_[it->first / EVENT_HANDLE] == referee) {
            it = downFingerIds_.erase(it);
        } else {
            ++it;
        }
    }
}

void EventManager::CleanRefereeBeforeTouchTestForPost(
    TouchEvent touchPoint, const RefPtr<NG::GestureReferee>& currentReferee)
{
    int32_t key = touchPoint.eventHandleId / EVENT_HANDLE;
    if (activeRecognizerManager_) {
        activeRecognizerManager_->CleanFinishedRecognizersWithStaleFingersForPost(downFingerIds_, currentReferee);
    }
    if (currentReferee->QueryAllDone(touchPoint.id)) {
        currentReferee->CleanGestureScope(touchPoint.id);
        bool isEventHandleResultsEmpty = true;
        for (const auto& result : touchTestResults_) {
            auto iter = postEventRefereeWithStrategyNG_.find(result.first / EVENT_HANDLE);
            if (iter != postEventRefereeWithStrategyNG_.end() && (iter->second == currentReferee)) {
                isEventHandleResultsEmpty = false;
                break;
            }
        }
        if (isEventHandleResultsEmpty && currentReferee->QueryAllDone()) {
            innerEventWin_ = false;
            responseCtrl_->Reset();
            currentReferee->CleanAll();
        }
    }
    bool isEventHandleFingerIdsEmpty = true;
    for (const auto& fingerId : downFingerIds_) {
        if (fingerId.first / EVENT_HANDLE == key) {
            isEventHandleFingerIdsEmpty = false;
            break;
        }
    }
    if (isEventHandleFingerIdsEmpty && currentReferee->QueryAllDone()) {
        FalsifyCancelEventAndDispatch(touchPoint);
        currentReferee->ForceCleanGestureReferee();
        responseCtrl_->Reset();
        currentReferee->CleanAll();
        CleanGestureEventHub();
    }
}

void EventManager::CleanRefereeBeforeTouchTest(TouchEvent touchPoint, bool needAppend)
{
    auto currentReferee = refereeNG_;
    int32_t eventHandleId = touchPoint.eventHandleId;
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee = GetCurrentReferee(touchPoint.isNewReferee, eventHandleId);
        CHECK_NULL_VOID(currentReferee);
    }
    if (currentReferee->CheckEventTypeChange(touchPoint.sourceType)) {
        AxisEvent axisEvent;
        FalsifyCancelEventAndDispatch(axisEvent);
        responseCtrl_->Reset();
        currentReferee->CleanAll(true);
        TouchTestResultsClear(touchPoint.eventHandleId);
        AxisTouchTestResultsClear(touchPoint.eventHandleId);
    }
    currentReferee->CheckSourceTypeChange(touchPoint.sourceType);
    if (touchPoint.eventHandleId / EVENT_HANDLE > 0) {
        CleanRefereeBeforeTouchTestForPost(touchPoint, currentReferee);
        return;
    }
    if (activeRecognizerManager_) {
        activeRecognizerManager_->CleanFinishedRecognizersWithStaleFingers(downFingerIds_, currentReferee);
    }
    if (currentReferee->QueryAllDone(touchPoint.id)) {
        currentReferee->CleanGestureScope(touchPoint.id);
        if (touchTestResults_.empty() && currentReferee->QueryAllDone()) {
            innerEventWin_ = false;
            responseCtrl_->Reset();
            currentReferee->CleanAll();
        }
    }
    if (lastDownFingerNumber_ == 0 && currentReferee->QueryAllDone()) {
        FalsifyCancelEventAndDispatch(touchPoint);
        currentReferee->ForceCleanGestureReferee();
        responseCtrl_->Reset();
        currentReferee->CleanAll();
        CleanGestureEventHub();
    }
}

std::string EventManager::GetTouchTestResultInfo(
    const TouchEvent& touchPoint, [[maybe_unused]] const RefPtr<NG::FrameNode>& frameNode)
{
    auto container = Container::Current();
    CHECK_NULL_RETURN(container, "");
    std::map<int32_t, NG::TouchTestResultInfo> touchTestResultInfo;
    for (const auto& item : touchTestResults_[touchPoint.id]) {
        auto node = item->GetAttachedNode().Upgrade();
        if (!node) {
            continue;
        }
        auto frameNode = node;
        if (!frameNode) {
            continue;
        }
        touchTestResultInfo[frameNode->GetId()] = { frameNode->GetId(), frameNode->GetTag(),
            frameNode->GetInspectorIdValue(""), frameNode->GetGeometryNode()->GetFrameRect().ToString(),
            frameNode->GetDepth() };
    }
    std::string resultInfo = std::string("fId: ").append(std::to_string(touchPoint.id));
    for (const auto& item : touchTestResultInfo) {
        resultInfo.append("{ ").append("T: ").append(GetInputLogNodeTag(item.second.tag));
#ifndef IS_RELEASE_VERSION
        resultInfo.append(", iId: ")
            .append(item.second.inspectorId)
            .append(", R: ")
            .append(item.second.frameRect);
#endif
        resultInfo.append(", D: ").append(std::to_string(item.second.depth)).append(" };");
    }
    if (touchTestResultInfo.empty()) {
        TAG_LOGW_WITHOUT_INSTANCE(AceLogTag::ACE_INPUTKEYFLOW, "Touch test result is empty.");
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
        std::list<std::pair<int32_t, std::string>> dumpList;
        eventTree_.Dump(dumpList, 0, DUMP_START_NUMBER);
        int32_t dumpCount = 0;
        for ([[maybe_unused]] auto& item : dumpList) {
            dumpCount++;
            if (dumpCount > DUMP_LIMIT_SIZE) {
                TAG_LOGW(AceLogTag::ACE_INPUTTRACKING,
                    "EventTreeDumpInfo size is over limit, the following info is dropped!");
                break;
            }
            TAG_LOGD(AceLogTag::ACE_INPUTTRACKING, "EventTreeDumpInfo: " SEC_PLD(%{public}s) ".",
                SEC_PARAM(item.second.c_str()));
        }
        RecordHitEmptyMessage(touchPoint, resultInfo, frameNode);
#endif
        return "";
    }
    return std::string("TTHNI:").append(resultInfo);
}

void EventManager::CheckRefereeStateAndReTouchTest(const TouchEvent& touchPoint, const RefPtr<NG::FrameNode>& frameNode,
    TouchRestrict& touchRestrict, const Offset& offset, float viewScale, bool needAppend)
{
    const NG::PointF point { touchPoint.x, touchPoint.y };
    TouchTestResult savePrevHitTestResult = touchTestResults_[touchPoint.id];
    int64_t currentEventTime = static_cast<int64_t>(touchPoint.time.time_since_epoch().count());
    int64_t lastEventTime = static_cast<int64_t>(lastEventTime_.time_since_epoch().count());
    int64_t duration = static_cast<int64_t>((currentEventTime - lastEventTime) / TRANSLATE_NS_TO_MS);
    auto currentReferee = refereeNG_;
    int32_t eventHandleId = touchPoint.eventHandleId;
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee = GetCurrentReferee(touchPoint.isNewReferee, eventHandleId);
        CHECK_NULL_VOID(currentReferee);
    }
    if (duration >= EVENT_CLEAR_DURATION && !currentReferee->IsReady()) {
        TAG_LOGW(AceLogTag::ACE_INPUTTRACKING, "GestureReferee is not ready, force clean gestureReferee.");
#if !defined(IS_RELEASE_VERSION) && defined(ENABLE_INSPECTOR_EVENT_REPORTING)
        std::list<std::pair<int32_t, std::string>> dumpList;
        eventTree_.Dump(dumpList, 0, DUMP_START_NUMBER);
        for (auto& item : dumpList) {
            TAG_LOGD(AceLogTag::ACE_INPUTTRACKING, "EventTreeDumpInfo: " SEC_PLD(%{public}s) ".",
                SEC_PARAM(item.second.c_str()));
        }
#endif
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
        eventTree_.eventTreeList.clear();
#endif
        FalsifyCancelEventAndDispatch(touchPoint);
        currentReferee->ForceCleanGestureReferee();
        responseCtrl_->Reset();
        currentReferee->CleanAll();
        DownFingerIdsClear(touchPoint.eventHandleId);
        downFingerIds_[touchPoint.id] = touchPoint.originalId;

        TouchTestResult reHitTestResult;
        ResponseLinkResult reResponseLinkResult;
        onTouchTestDoneFrameNodeList_.clear();
        frameNode->TouchTest(point, point, point, touchRestrict,
            reHitTestResult, touchPoint.id, reResponseLinkResult);
        NotifyHitTestFrameNodeListener(touchPoint);
        SetResponseLinkRecognizers(reHitTestResult, reResponseLinkResult, touchPoint.passThrough);
        ExecuteTouchTestDoneCallback(touchPoint, reResponseLinkResult);
        if (!currentReferee->IsReady()) {
            TAG_LOGW(AceLogTag::ACE_INPUTTRACKING,
                "GestureReferee is contaminate by new comming recognizer, force clean gestureReferee.");
            currentReferee->ForceCleanGestureRefereeState();
        }
#ifdef OHOS_STANDARD_SYSTEM
        for (const auto& entry : reHitTestResult) {
            if (entry && needAppend) {
                entry->SetSubPipelineGlobalOffset(offset, viewScale);
            }
        }
#endif
        if (needAppend) {
            reHitTestResult.splice(reHitTestResult.end(), savePrevHitTestResult);
        }
        touchTestResults_[touchPoint.id] = std::move(reHitTestResult);
        const auto& reTouchTestResult = touchTestResults_.find(touchPoint.id);
        if (reTouchTestResult != touchTestResults_.end()) {
            currentReferee->AddGestureToScope(touchPoint.id, reTouchTestResult->second);
        }
    }
}

#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
void EventManager::RecordHitEmptyMessage(
    const TouchEvent& touchPoint, const std::string& resultInfo, const RefPtr<NG::FrameNode>& frameNode)
{
    auto hitEmptyMessage = JsonUtil::Create(true);
    auto container = Container::Current();
    CHECK_NULL_VOID(container);
    uint32_t windowId = 0;
#ifdef WINDOW_SCENE_SUPPORTED
    windowId = static_cast<uint32_t>(NG::WindowSceneHelper::GetWindowIdForWindowScene(frameNode));
#endif
    if (windowId == 0) {
        windowId = container->GetWindowId();
    }
    hitEmptyMessage->Put("windowId", static_cast<int32_t>(windowId));
    auto pipelineContext = container->GetPipelineContext();
    if (pipelineContext) {
        auto window = pipelineContext->GetWindow();
        if (window) {
            hitEmptyMessage->Put("windowName", window->GetWindowName().c_str());
        }
    }
    hitEmptyMessage->Put("resultInfo", resultInfo.c_str());
    hitEmptyMessage->Put("x", touchPoint.x);
    hitEmptyMessage->Put("y", touchPoint.y);
    hitEmptyMessage->Put("currentTime", static_cast<int64_t>(touchPoint.time.time_since_epoch().count()));
    hitEmptyMessage->Put("bundleName", container->GetBundleName().c_str());
    auto frontEnd = container->GetFrontend();
    if (frontEnd) {
        hitEmptyMessage->Put("pageInfo", frontEnd->GetCurrentPageUrl().c_str());
    }
    XcollieInterface::GetInstance().TriggerTimerCount("HIT_EMPTY_WARNING", true, hitEmptyMessage->ToString());
}
#endif

std::string EventManager::GetTouchTestResultRecognizers(const TouchTestResult& result)
{
    std::map<std::string, std::list<NG::TouchTestResultInfo>> hittedRecognizerInfo;
    for (const auto& item : result) {
        if (AceType::InstanceOf<NG::MultiFingersRecognizer>(item) && !AceType::InstanceOf<NG::RecognizerGroup>(item)) {
            auto node = item->GetAttachedNode().Upgrade();
            if (!node) {
                hittedRecognizerInfo.emplace(AceType::TypeName(item), std::list<NG::TouchTestResultInfo>());
                continue;
            }
            auto frameNode = node;
            if (!frameNode) {
                hittedRecognizerInfo.emplace(AceType::TypeName(item), std::list<NG::TouchTestResultInfo>());
                continue;
            }
            hittedRecognizerInfo[AceType::TypeName(item)].emplace_back(NG::TouchTestResultInfo {
                frameNode->GetId(), frameNode->GetTag(), frameNode->GetInspectorIdValue(""), "" });
        }
        auto group = AceType::DynamicCast<NG::RecognizerGroup>(item);
        if (group) {
            group->AddHittedRecognizerType(hittedRecognizerInfo);
        }
    }
    if (!hittedRecognizerInfo.empty()) {
        return BuildInputLogRecognizerInfo(hittedRecognizerInfo);
    } else if (!SystemProperties::GetAceCommercialLogEnabled()) {
        TAG_LOGI(AceLogTag::ACE_INPUTTRACKING, "Hitted recognizer info is empty.");
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
        std::list<std::pair<int32_t, std::string>> dumpList;
        eventTree_.Dump(dumpList, 0, DUMP_START_NUMBER);
        for (auto& item : dumpList) {
            TAG_LOGD(AceLogTag::ACE_INPUTTRACKING, "EventTreeDumpInfo: %{public}s", item.second.c_str());
        }
#endif
    }
    return "";
}

void EventManager::LogTouchTestResult(
    int32_t touchEventId, const std::string& nodeInfo, const std::string& recognizerInfo)
{
    if (nodeInfo.empty() && recognizerInfo.empty()) {
        return;
    }
    std::string resultInfo = nodeInfo;
    if (!recognizerInfo.empty()) {
        if (!resultInfo.empty()) {
            resultInfo.append(", ");
        }
        resultInfo.append(recognizerInfo);
    }
    TAG_LOGI_WITHOUT_INSTANCE(
        AceLogTag::ACE_INPUTKEYFLOW, "ITK ID:%{public}d, %{public}s", touchEventId, resultInfo.c_str());
}

bool EventManager::PostEventTouchTest(
    const TouchEvent& touchPoint, const RefPtr<NG::UINode>& uiNode, TouchRestrict& touchRestrict)
{
    ContainerScope scope(instanceId_);
    ACE_FUNCTION_TRACE();
    CHECK_NULL_RETURN(uiNode, false);
    // collect
    TouchTestResult hitTestResult;
    const NG::PointF point { touchPoint.x, touchPoint.y };
    postEventRefereeNG_->CheckSourceTypeChange(touchPoint.sourceType);
    if (postEventRefereeNG_->QueryAllDone(touchPoint.id)) {
        postEventRefereeNG_->CleanGestureScope(touchPoint.id);
        if (postEventTouchTestResults_.empty() && postEventRefereeNG_->QueryAllDone()) {
            postEventRefereeNG_->CleanAll();
        }
    }
    TAG_LOGI_WITHOUT_INSTANCE(AceLogTag::ACE_INPUTKEYFLOW, "ITK Post Id:%{public}d, fId:%{public}d, T:%{public}d",
        touchPoint.touchEventId, touchPoint.id, (int)touchPoint.type);
    onTouchTestDoneFrameNodeList_.clear();
    ResponseLinkResult responseLinkResult;
    // For root node, the parent local point is the same as global point.
    uiNode->TouchTest(point, point, point, touchRestrict, hitTestResult, touchPoint.id, responseLinkResult);
    for (const auto& item : hitTestResult) {
        item->SetIsPostEventResult(true);
        item->SetIsPostTouchEventResult(true);
        auto group = AceType::DynamicCast<NG::RecognizerGroup>(item);
        if (group) {
            group->SetIsPostEventResultRecursively(true);
            group->SetIsPostTouchEventResultRecursively(true);
            group->SetResponseLinkRecognizersRecursively(responseLinkResult);
            continue;
        }
        auto recognizer = AceType::DynamicCast<NG::NGGestureRecognizer>(item);
        if (recognizer) {
            recognizer->SetResponseLinkRecognizers(responseLinkResult);
        }
    }
    ExecuteTouchTestDoneCallback(touchPoint, responseLinkResult);
    auto result = !hitTestResult.empty();
    auto recognizerInfo = GetTouchTestResultRecognizers(hitTestResult);
    LogTouchTestResult(touchPoint.touchEventId, "", recognizerInfo);
    postEventTouchTestResults_[touchPoint.id] = std::move(hitTestResult);
    return result;
}

void EventManager::TouchTest(
    const AxisEvent& event, const RefPtr<NG::FrameNode>& frameNode, TouchRestrict& touchRestrict)
{
    ContainerScope scope(instanceId_);

    auto currentReferee = refereeNG_;
    int32_t eventHandleId = event.eventHandleId;
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee = GetCurrentReferee(event.isNewReferee, eventHandleId);
        CHECK_NULL_VOID(currentReferee);
    }
    if (currentReferee->CheckSourceTypeChange(event.sourceType, true)) {
        TouchEvent touchEvent = ConvertAxisEventToTouchEvent(event);
        FalsifyCancelEventAndDispatch(touchEvent, event.sourceTool != lastSourceTool_);
        responseCtrl_->Reset();
        currentReferee->CleanAll(true);
        if (event.sourceTool != lastSourceTool_) {
            TouchTestResultsClear(eventHandleId);
            AxisTouchTestResultsClear(eventHandleId);
        }
    }
    ACE_FUNCTION_TRACE();
    CHECK_NULL_VOID(frameNode);
    if (axisTouchTestResults_.empty() && currentReferee->QueryAllDone()) {
        responseCtrl_->Reset();
    }
    touchRestrict.touchEvent = ConvertAxisEventToTouchEvent(event);
    // collect
    const NG::PointF point { event.x, event.y };
    // For root node, the parent local point is the same as global point.
    TouchTestResult hitTestResult;
    ResponseLinkResult responseLinkResult;
    onTouchTestDoneFrameNodeList_.clear();
    frameNode->TouchTest(point, point, point, touchRestrict, hitTestResult, event.id, responseLinkResult);
    SetResponseLinkRecognizers(hitTestResult, responseLinkResult, event.passThrough);
    ExecuteTouchTestDoneCallback(event, responseLinkResult);
    axisTouchTestResults_[event.id] = std::move(hitTestResult);
    auto recognizerInfo = GetTouchTestResultRecognizers(axisTouchTestResults_[event.id]);
    LogTouchTestResult(event.touchEventId, "", recognizerInfo);
}

RefPtr<NG::GestureReferee> EventManager::GetCurrentReferee(bool isNewReferee, int32_t eventHandleId)
{
    auto currentReferee = refereeNG_;
    auto key = eventHandleId / EVENT_HANDLE;
    if (isNewReferee) {
        currentReferee = postEventRefereeWithStrategyNG_[key];
        if (!currentReferee) {
            currentReferee = AceType::MakeRefPtr<NG::GestureReferee>();
            postEventRefereeWithStrategyNG_[key] = currentReferee;
        }
    } else {
        // Post once use referee with refereeNG_, use upper-level referee more than once.
        if (key == POST_ONCE || key == 0) {
            postEventRefereeWithStrategyNG_[key] = refereeNG_;
        } else {
            currentReferee = postEventRefereeWithStrategyNG_[key - 1];
            postEventRefereeWithStrategyNG_[key] = currentReferee;
        }
    }
    return currentReferee;
}

void EventManager::AddTouchDoneFrameNode(const WeakPtr<NG::FrameNode>& frameNode)
{
    onTouchTestDoneFrameNodeList_.emplace_back(frameNode);
}

void EventManager::ExecuteTouchTestDoneCallback(
    const TouchEvent& touchEvent, const ResponseLinkResult& responseLinkRecognizers)
{
    for (const auto& weakNode : onTouchTestDoneFrameNodeList_) {
        auto frameNode = weakNode.Upgrade();
        if (!frameNode) {
            continue;
        }
        auto gestureEventHub = frameNode->GetOrCreateGestureEventHub();
        if (!gestureEventHub) {
            continue;
        }
        auto touchTestDoneCallbackForInner = gestureEventHub->GetOnTouchTestDoneCallbackForInner();
        auto touchTestDoneCallback = gestureEventHub->GetOnTouchTestDoneCallback();
        if (!touchTestDoneCallbackForInner && !touchTestDoneCallback) {
            continue;
        }
        auto info = std::make_shared<BaseGestureEvent>();
        info->SetTimeStamp(touchEvent.time);
        info->SetDeviceId(touchEvent.deviceId);
        info->SetSourceDevice(touchEvent.sourceType);
        info->SetForce(touchEvent.force);
        auto getEventTargetImpl = gestureEventHub->CreateGetEventTargetImpl();
        info->SetTarget(getEventTargetImpl ? getEventTargetImpl().value_or(EventTarget()) : EventTarget());
        info->SetFingerList(BuildTouchFingerList(touchEvent, weakNode));
        if (touchEvent.tiltX.has_value()) {
            info->SetTiltX(touchEvent.tiltX.value());
        }
        if (touchEvent.tiltY.has_value()) {
            info->SetTiltY(touchEvent.tiltY.value());
        }
        if (touchEvent.rollAngle.has_value()) {
            info->SetRollAngle(touchEvent.rollAngle.value());
        }
        info->SetSourceTool(touchEvent.sourceTool);
        info->SetTargetDisplayId(touchEvent.targetDisplayId);
        info->SetPressedKeyCodes(touchEvent.pressedKeyCodes_);
        if (touchTestDoneCallbackForInner) {
            touchTestDoneCallbackForInner(info, responseLinkRecognizers);
        }
        if (touchTestDoneCallback) {
            touchTestDoneCallback(info, responseLinkRecognizers);
        }
    }
}

void EventManager::ExecuteTouchTestDoneCallback(
    const AxisEvent& axisEvent, const ResponseLinkResult& responseLinkRecognizers)
{
    for (const auto& weakNode : onTouchTestDoneFrameNodeList_) {
        auto frameNode = weakNode.Upgrade();
        if (!frameNode) {
            continue;
        }
        auto gestureEventHub = frameNode->GetOrCreateGestureEventHub();
        if (!gestureEventHub) {
            continue;
        }
        auto touchTestDoneCallbackForInner = gestureEventHub->GetOnTouchTestDoneCallbackForInner();
        auto touchTestDoneCallback = gestureEventHub->GetOnTouchTestDoneCallback();
        if (!touchTestDoneCallbackForInner && !touchTestDoneCallback) {
            continue;
        }
        auto info = std::make_shared<BaseGestureEvent>();
        info->SetTimeStamp(axisEvent.time);
        info->SetSourceDevice(axisEvent.sourceType);
        auto getEventTargetImpl = gestureEventHub->CreateGetEventTargetImpl();
        info->SetTarget(getEventTargetImpl ? getEventTargetImpl().value_or(EventTarget()) : EventTarget());
        info->SetSourceTool(axisEvent.sourceTool);
        info->SetHorizontalAxis(axisEvent.horizontalAxis);
        info->SetVerticalAxis(axisEvent.verticalAxis);
        info->SetDeviceId(axisEvent.deviceId);
        info->SetTargetDisplayId(axisEvent.targetDisplayId);
        info->SetPressedKeyCodes(axisEvent.pressedCodes);
        std::list<FingerInfo> fingerList;
        NG::PointF localPoint(axisEvent.x, axisEvent.y);
        NG::NGGestureRecognizer::Transform(localPoint, weakNode, false);
        auto localOffset = Offset(localPoint.GetX(), localPoint.GetY());
        FingerInfo fingerInfo = { axisEvent.originalId, 0, Offset(axisEvent.x, axisEvent.y), localOffset,
            Offset(axisEvent.screenX, axisEvent.screenY), Offset(axisEvent.globalDisplayX, axisEvent.globalDisplayY),
            axisEvent.sourceType, axisEvent.sourceTool,
            CreateCurrentLocalLocationGetter(
                Offset(axisEvent.x, axisEvent.y), localOffset, weakNode, axisEvent.passThrough,
                axisEvent.postEventNodeId) };
        fingerList.emplace_back(fingerInfo);
        info->SetFingerList(fingerList);
        if (touchTestDoneCallbackForInner) {
            touchTestDoneCallbackForInner(info, responseLinkRecognizers);
        }
        if (touchTestDoneCallback) {
            touchTestDoneCallback(info, responseLinkRecognizers);
        }
    }
}

TouchEvent EventManager::ConvertAxisEventToTouchEvent(const AxisEvent& axisEvent)
{
    TouchType type = TouchType::UNKNOWN;
    if (axisEvent.action == AxisAction::BEGIN) {
        type = TouchType::DOWN;
    } else if (axisEvent.action == AxisAction::END) {
        type = TouchType::UP;
    } else if (axisEvent.action == AxisAction::UPDATE) {
        type = TouchType::MOVE;
    } else if (axisEvent.action == AxisAction::CANCEL) {
        type = TouchType::CANCEL;
    } else {
        type = TouchType::UNKNOWN;
    }
    TouchPoint point { .id = axisEvent.id,
        .x = axisEvent.x,
        .y = axisEvent.y,
        .screenX = axisEvent.screenX,
        .screenY = axisEvent.screenY,
        .globalDisplayX = axisEvent.globalDisplayX,
        .globalDisplayY = axisEvent.globalDisplayY,
        .downTime = axisEvent.time,
        .size = 0.0,
        .isPressed = (type == TouchType::DOWN),
        .originalId = axisEvent.id };
    TouchEvent event;
    event.SetId(axisEvent.id)
        .SetX(axisEvent.x)
        .SetY(axisEvent.y)
        .SetScreenX(axisEvent.screenX)
        .SetScreenY(axisEvent.screenY)
        .SetGlobalDisplayX(axisEvent.globalDisplayX)
        .SetGlobalDisplayY(axisEvent.globalDisplayY)
        .SetType(type)
        .SetTime(axisEvent.time)
        .SetSize(0.0)
        .SetDeviceId(axisEvent.deviceId)
        .SetTargetDisplayId(axisEvent.targetDisplayId)
        .SetSourceType(axisEvent.sourceType)
        .SetSourceTool(axisEvent.sourceTool)
        .SetPointerEvent(axisEvent.pointerEvent)
        .SetTouchEventId(axisEvent.touchEventId)
        .SetOriginalId(axisEvent.originalId)
        .SetIsInjected(axisEvent.isInjected);
    event.pointers.emplace_back(std::move(point));
    event.pressedKeyCodes_ = axisEvent.pressedCodes;
    return event;
}

bool EventManager::HasDifferentDirectionGesture()
{
    uint8_t verticalFlag = 0;
    uint8_t horizontalFlag = 0;
    for (const auto& axisResult : axisTouchTestResults_) {
        auto axisRecognizerList = axisResult.second;
        for (const auto& axisRecognizer : axisRecognizerList) {
            if (!axisRecognizer) {
                continue;
            }
            auto axisDirection = axisRecognizer->GetAxisDirection();
            if (axisDirection == Axis::FREE) {
                return true;
            }
            if (axisDirection == Axis::VERTICAL) {
                verticalFlag = 0x1;
            } else if (axisDirection == Axis::HORIZONTAL) {
                horizontalFlag = 0x2;
            }
            if ((verticalFlag | horizontalFlag) == 0x3) {
                return true;
            }
        }
    }
    return (verticalFlag | horizontalFlag) == 0x3;
}

void EventManager::HandleGlobalEvent(const TouchEvent& touchPoint, const RefPtr<TextOverlayManager>& textOverlayManager)
{
    if (touchPoint.type != TouchType::DOWN) {
        return;
    }
    CHECK_NULL_VOID(textOverlayManager);
    auto coordinateOffset = textOverlayManager->GetCoordinateOffset();
    const Point point { touchPoint.x - coordinateOffset.GetX(), touchPoint.y - coordinateOffset.GetY(),
        touchPoint.sourceType };
    auto textOverlayBase = textOverlayManager->GetTextOverlayBase();
    CHECK_NULL_VOID(textOverlayBase);
    auto targetNode = textOverlayManager->GetTargetNode();
    CHECK_NULL_VOID(targetNode);
    for (auto& rect : textOverlayManager->GetTextOverlayRect()) {
        if (rect.IsInRegion(point)) {
            inSelectedRect_ = true;
        }
    }
    for (auto& rect : textOverlayBase->GetSelectedRect()) {
        if (rect.IsInRegion(point)) {
            inSelectedRect_ = true;
        }
    }
    if (!inSelectedRect_) {
        textOverlayManager->PopTextOverlay();
        textOverlayBase->ChangeSelection(0, 0);
        textOverlayBase->MarkIsOverlayShowed(false);
        targetNode->MarkNeedRender();
    }
    inSelectedRect_ = false;
}

void EventManager::HandleGlobalEventNG(const TouchEvent& touchPoint,
    const RefPtr<NG::SelectOverlayManager>& selectOverlayManager, const NG::OffsetF& rootOffset)
{
    CHECK_NULL_VOID(selectOverlayManager);
    auto isMousePressAtSelectedNode = false;
    if (touchPoint.type == TouchType::DOWN &&
        (touchTestResults_.find(touchPoint.id) != touchTestResults_.end() ||
            currMouseTestResultsMap_.find(touchPoint.id) != currMouseTestResultsMap_.end())) {
        int32_t selectedNodeId = -1;
        if (touchPoint.sourceType == SourceType::MOUSE) {
            selectOverlayManager->GetSelectedNodeIdByMouse(selectedNodeId);
        }
        if (!touchTestResults_.empty()) {
            std::vector<std::string> touchTestIds;
            GetTouchTestIds(touchPoint, touchTestIds, isMousePressAtSelectedNode, selectedNodeId);
            selectOverlayManager->SetOnTouchTestResults(touchTestIds);
        } else {
            // When right-click on another component, close the current component selection.
            CheckMouseTestResults(isMousePressAtSelectedNode, selectedNodeId, touchPoint.id);
        }
    }
    selectOverlayManager->HandleGlobalEvent(touchPoint, rootOffset, isMousePressAtSelectedNode);
}

void EventManager::CheckMouseTestResults(bool& isMousePressAtSelectedNode, int32_t selectedNodeId, int32_t fingerId)
{
    for (const auto& result : currMouseTestResultsMap_[fingerId]) {
        TAG_LOGD(AceLogTag::ACE_INPUTTRACKING,
            "HandleGlobalEventNG selectedNodeId: %{public}d mouseTestResult id is: "
            SEC_PLD(%{public}d) ".", selectedNodeId, SEC_PARAM(result->GetNodeId()));
        if (result->GetNodeId() == selectedNodeId) {
            isMousePressAtSelectedNode = true;
        }
    }
}

void EventManager::GetTouchTestIds(const TouchEvent& touchPoint, std::vector<std::string>& touchTestIds,
    bool& isMousePressAtSelectedNode, int32_t selectedNodeId)
{
    const auto& resultList = touchTestResults_[touchPoint.id];
    for (const auto& result : resultList) {
        auto eventTarget = result->GetEventTarget();
        if (eventTarget.has_value()) {
            touchTestIds.emplace_back(eventTarget.value().id);
            if (eventTarget.value().id == std::to_string(selectedNodeId)) {
                TAG_LOGD(AceLogTag::ACE_INPUTTRACKING,
                    "HandleGlobalEventNG selectedNodeId: %{public}d", selectedNodeId);
                isMousePressAtSelectedNode = true;
            }
        }
    }
}

struct RectCallback final {
    RectCallback(std::function<void(std::vector<Rect>&)> rectGetCallback,
        std::function<void()> touchCallback, std::function<void()> mouseCallback)
        : rectGetCallback(std::move(rectGetCallback)), touchCallback(std::move(touchCallback)),
          mouseCallback(std::move(mouseCallback))
    {}
    ~RectCallback() = default;
    std::function<void(std::vector<Rect>&)> rectGetCallback;
    std::function<void()> touchCallback;
    std::function<void()> mouseCallback;
};

struct RectCallbackListImpl {
    std::vector<RectCallback> callbacks;
};

void EventManager::HandleOutOfRectCallbacks(const Point& point)
{
    CHECK_NULL_VOID(rectCallbackListImpl_);
    auto& rectCallbackList = rectCallbackListImpl_->callbacks;
    for (auto iter = rectCallbackList.begin(); iter != rectCallbackList.end();) {
        auto rectCallback = *iter;
        auto rectGetCallback = rectCallback.rectGetCallback;
        if (!rectGetCallback) {
            ++iter;
            continue;
        }
        std::vector<Rect> rectList;
        rectGetCallback(rectList);
        if (std::any_of(rectList.begin(), rectList.end(),
            [point](const Rect& rect) { return rect.IsInRegion(point); })) {
            ++iter;
            continue;
        }
        for ([[maybe_unused]] const auto& rect : rectList) {
            TAG_LOGI(AceLogTag::ACE_INPUTTRACKING, SEC_PLD(,
                "Point(%{public}f, %{public}f) out of Rect-[%{public}f, %{public}f, %{public}f, %{public}f]"),
                SEC_PARAM(point.GetX(), point.GetY(), rect.Left(), rect.Right(), rect.Top(), rect.Bottom()));
        }
        if (point.GetSourceType() == SourceType::TOUCH) {
            if (!rectCallback.touchCallback) {
                ++iter;
                continue;
            }
            rectCallback.touchCallback();
        } else if (point.GetSourceType() == SourceType::MOUSE) {
            if (!rectCallback.mouseCallback) {
                ++iter;
                continue;
            }
            rectCallback.mouseCallback();
        }
        iter = rectCallbackList.erase(iter);
    }
}

void EventManager::TouchTest(
    const AxisEvent& event, const RefPtr<RenderNode>& renderNode, TouchRestrict& touchRestrict)
{
    ContainerScope scope(instanceId_);

    ACE_FUNCTION_TRACE();
    CHECK_NULL_VOID(renderNode);
    // collect
    const Point point { event.x, event.y, event.sourceType };
    // For root node, the parent local point is the same as global point.
    TouchTestResult hitTestResult;
    renderNode->TouchTest(point, point, touchRestrict, hitTestResult);
    axisTouchTestResults_[event.id] = std::move(hitTestResult);
}

void EventManager::FlushTouchEventsBegin(const std::list<TouchEvent>& touchEvents)
{
    for (auto iter = touchEvents.begin(); iter != touchEvents.end(); ++iter) {
        const auto result = touchTestResults_.find((*iter).id);
        if (result != touchTestResults_.end()) {
            for (auto entry = result->second.rbegin(); entry != result->second.rend(); ++entry) {
                (*entry)->OnFlushTouchEventsBegin();
            }
        }
    }
}

void EventManager::FlushTouchEventsEnd(const std::list<TouchEvent>& touchEvents)
{
    bool isResampled = false;
    for (auto iter = touchEvents.begin(); iter != touchEvents.end(); ++iter) {
        const auto result = touchTestResults_.find((*iter).id);
        if (result != touchTestResults_.end()) {
            for (auto entry = result->second.rbegin(); entry != result->second.rend(); ++entry) {
                (*entry)->OnFlushTouchEventsEnd();
            }
            // only when no up received situation, the test result can be found
            if ((*iter).history.size() != 0) {
                // for resample case, the history list must not be empty
                isResampled = true;
            }
        }
    }

    if (!isResampled) {
        // for no-resample case, we do not request a new frame, let the FlushVsync itself to do it as needed.
        return;
    }

    // request new frame for the cases we do the resampling for more than one touch events
    auto container = Container::GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    auto pipeline = container->GetPipelineContext();
    CHECK_NULL_VOID(pipeline);
    // Since we cache the received touch move events and process them in FlushVsync, requesting a new frame
    // when we cache them can not ensure that the frames are continuous afterwhile dure the whole touch access,
    // as there are some situation where no any dirty generated after FlushVsync,  which will not request new frame
    // by FlushVsync itself, this is not friendly for some components, like UIExtension, which relies on the events
    // dispatching on host to resend the touchs to the supplier, so we also need to request a new frame after all
    // resampled touch move events are actually dispatched.
    pipeline->RequestFrame();
}

void EventManager::PostEventFlushTouchEventEnd(const TouchEvent& touchEvent)
{
    const auto result = postEventTouchTestResults_.find(touchEvent.id);
    if (result != postEventTouchTestResults_.end()) {
        for (auto entry = result->second.rbegin(); entry != result->second.rend(); ++entry) {
            (*entry)->OnFlushTouchEventsEnd();
        }
    }
}

void EventManager::CheckDownEvent(const TouchEvent& touchEvent)
{
    auto touchEventFindResult = downFingerIds_.find(touchEvent.id);
    if (touchEvent.type != TouchType::DOWN)
        return;
    isNewRefereeMap_[touchEvent.id] = touchEvent.isNewReferee;
    if (touchEventFindResult != downFingerIds_.end()) {
        TAG_LOGW(AceLogTag::ACE_INPUTTRACKING,
            "InputTracking id:%{public}d, eventManager receive DOWN event twice,"
            " touchEvent id is %{public}d",
            touchEvent.touchEventId, touchEvent.id);
        if (downEventErrorCnt_) {
            std::stringstream oss;
            oss << "id: " << touchEvent.id << ", receive DOWN event twice";
            GeneralInteractionErrorInfo errorInfo { GeneralInteractionErrorType::DOWN_EVENT_ERROR,
                touchEvent.touchEventId, touchEvent.id, oss.str() };
            NG::GeneralInteractionErrorReporter::GetInstance().Submit(errorInfo, instanceId_);
            downEventErrorCnt_ = 0;
        }
        ++downEventErrorCnt_;
        FalsifyCancelEventAndDispatch(touchEvent);
        auto currentReferee = refereeNG_;
        int32_t eventHandleId = touchEvent.eventHandleId;
        if (eventHandleId / EVENT_HANDLE > 0) {
            currentReferee = GetCurrentReferee(touchEvent.isNewReferee, eventHandleId);
            CHECK_NULL_VOID(currentReferee);
        }
        currentReferee->ForceCleanGestureReferee();
        TouchTestResultsClear(eventHandleId);
        DownFingerIdsClear(eventHandleId);
    }
    for (const auto& [id, originalId] : downFingerIds_) {
        if (originalId == touchEvent.originalId && id != touchEvent.id &&
            downTargetDisplayIds_[id] == touchEvent.targetDisplayId) {
            std::stringstream oss;
            oss << "id: " << touchEvent.id << ", targetDisplayId not equal";
            GeneralInteractionErrorInfo errorInfo { GeneralInteractionErrorType::INJECT_DOWN_EVENT_ERROR,
                touchEvent.touchEventId, touchEvent.id, oss.str() };
            NG::GeneralInteractionErrorReporter::GetInstance().Submit(errorInfo, instanceId_);
        }
    }
    downTargetDisplayIds_[touchEvent.id] = touchEvent.targetDisplayId;
    downFingerIds_[touchEvent.id] = touchEvent.originalId;
}

void EventManager::CheckUpEvent(const TouchEvent& touchEvent)
{
    if (touchEvent.isFalsified) {
        return;
    }
    auto touchEventFindResult = downFingerIds_.find(touchEvent.id);
    if (touchEvent.type != TouchType::UP && touchEvent.type != TouchType::CANCEL)
        return;
    isNewRefereeMap_[touchEvent.id] = touchEvent.isNewReferee;
    if (touchEventFindResult == downFingerIds_.end()) {
        TAG_LOGW(AceLogTag::ACE_INPUTTRACKING,
            "InputTracking id:%{public}d, eventManager receive UP/CANCEL event "
            "without receive DOWN event, touchEvent id is %{public}d",
            touchEvent.touchEventId, touchEvent.id);
        if (upEventErrorCnt_) {
            std::stringstream oss;
            oss << "id: " << touchEvent.id << ", receive UP/CANCEL event without receive DOWN event";
            GeneralInteractionErrorInfo errorInfo { GeneralInteractionErrorType::UP_OR_CANCEL_EVENT_ERROR,
                touchEvent.touchEventId, touchEvent.id, oss.str() };
            NG::GeneralInteractionErrorReporter::GetInstance().Submit(errorInfo, instanceId_);
            upEventErrorCnt_ = 0;
        }
        ++upEventErrorCnt_;
        FalsifyCancelEventAndDispatch(touchEvent);
        auto currentReferee = refereeNG_;
        int32_t eventHandleId = touchEvent.eventHandleId;
        if (eventHandleId / EVENT_HANDLE > 0) {
            currentReferee = GetCurrentReferee(touchEvent.isNewReferee, eventHandleId);
            CHECK_NULL_VOID(currentReferee);
        }
        currentReferee->ForceCleanGestureReferee();
        DownFingerIdsClear(eventHandleId);
    } else {
        downFingerIds_.erase(touchEvent.id);
    }
}

RefPtr<NG::PipelineContext> EventManager::GetHandednessMainPipeline(const RefPtr<NG::PipelineContext>& pipeline)
{
    if (instanceId_ < MIN_SUBCONTAINER_ID) {
        return pipeline;
    }
    ContainerScope scope(instanceId_);
    return NG::PipelineContext::GetMainPipelineContext();
}

void EventManager::UpdateHandednessOnTouchDown(const TouchEvent& event)
{
    auto pipeline = NG::PipelineContext::GetContextByContainerId(instanceId_);
    CHECK_NULL_VOID(pipeline);
    auto handednessMgr = pipeline->GetHandednessManager();
    CHECK_NULL_VOID(handednessMgr);
    handednessMgr->ResetResponseSequence();
    auto mainPipeline = GetHandednessMainPipeline(pipeline);
    if (mainPipeline && mainPipeline != pipeline) {
        auto mainMgr = mainPipeline->GetHandednessManager();
        if (mainMgr) {
            mainMgr->ResetResponseSequence();
        }
    }
    const auto& resultIter = touchTestResults_.find(event.id);
    if (resultIter == touchTestResults_.end() || resultIter->second.empty()) {
        return;
    }
    auto frameNode = resultIter->second.front()->GetAttachedNode().Upgrade();
    if (!frameNode) {
        return;
    }
    auto touchPointDisplay = NG::OffsetF(event.screenX, event.screenY);
    handednessMgr->SetLastFocusNodeId(frameNode->GetId(), touchPointDisplay);
    if (mainPipeline && mainPipeline != pipeline) {
        auto mainMgr = mainPipeline->GetHandednessManager();
        if (mainMgr) {
            mainMgr->SetLastFocusNodeId(frameNode->GetId(), touchPointDisplay);
        }
    }
}

void EventManager::UpdateHandednessOnTouchUp(const TouchEvent& event)
{
    auto container = Container::GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    auto pipeline = AceType::DynamicCast<NG::PipelineContext>(container->GetPipelineContext());
    CHECK_NULL_VOID(pipeline);
    auto handednessMgr = pipeline->GetHandednessManager();
    CHECK_NULL_VOID(handednessMgr);
    handednessMgr->SetOperatingHand(event.operatingHand);
}

void EventManager::UpdateHandednessOnGestureAccepted(
    const RefPtr<NG::FrameNode>& frameNode, const NG::OffsetF& touchPointDisplay)
{
    if (!frameNode) {
        return;
    }
    auto pipeline = NG::PipelineContext::GetContextByContainerId(instanceId_);
    CHECK_NULL_VOID(pipeline);
    auto handednessMgr = pipeline->GetHandednessManager();
    CHECK_NULL_VOID(handednessMgr);
    handednessMgr->SetResponseNodeId(frameNode->GetId(), touchPointDisplay);
    auto mainPipeline = GetHandednessMainPipeline(pipeline);
    if (mainPipeline && mainPipeline != pipeline) {
        auto mainMgr = mainPipeline->GetHandednessManager();
        if (mainMgr) {
            mainMgr->SetResponseNodeId(frameNode->GetId(), touchPointDisplay);
        }
    }
}

void EventManager::UpdateDragInfo(TouchEvent& point)
{
    if (point.type == TouchType::PULL_MOVE || point.pullType == TouchType::PULL_MOVE ||
            point.type == TouchType::PULL_IN_WINDOW || point.pullType == TouchType::PULL_IN_WINDOW ||
            point.type == TouchType::PULL_OUT_WINDOW || point.pullType == TouchType::PULL_OUT_WINDOW) {
        isDragging_ = false;
        point.type = TouchType::CANCEL;
        point.pullType = TouchType::PULL_MOVE;
    }
    if (point.type == TouchType::PULL_UP || point.type == TouchType::UP) {
        isDragging_ = false;
        point.type = TouchType::UP;
    }
}

bool EventManager::DispatchMultiContainerEvent(const TouchEvent& point)
{
    bool dispatchSuccess = true;
    const auto iter = touchTestResults_.find(point.id);
    for (auto entry = iter->second.rbegin(); entry != iter->second.rend(); ++entry) {
        if (!(*entry)->DispatchMultiContainerEvent(point)) {
            dispatchSuccess = false;
            if ((*entry)->GetAttachedNode().Upgrade()) {
                TAG_LOGI(AceLogTag::ACE_INPUTTRACKING, "FrameNode %{public}s dispatch multi container event fail.",
                    (*entry)->GetAttachedNode().Upgrade()->GetTag().c_str());
            }
            break;
        }
    }
    return dispatchSuccess;
}

#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
bool EventManager::CheckTouchInfoDump()
{
    NG::EventTouchInfoRecord& eventTouchInfoRecord = GetEventTouchInfoRecord();
    if (eventTouchInfoRecord.dequeMaxCnt_ > 1) {
        SetIsUseDumpTouchInfo(false);
        eventTouchInfoRecord.dequeMaxCnt_ = 0;
        return false;
    }
    return true;
}

void EventManager::AddDumpTouchInfo(const TouchEvent& event)
{
    CHECK_RUN_ON(UI);
    CHECK_NULL_VOID(event.sourceTool != SourceTool::MOUSE && event.sourceTool != SourceTool::TOUCHPAD &&
                    event.convertInfo.first != UIInputEventType::MOUSE);
    if (IsUseDumpTouchInfo()) {
        NG::EventTouchInfoRecord& eventTouchInfoRecord = GetEventTouchInfoRecord();
        auto time = std::chrono::high_resolution_clock::now();
        if (!event.history.empty()) {
            for (const auto& item : event.history) {
                eventTouchInfoRecord.AddTouchPoint(item, time);
                CHECK_EQUAL_VOID(CheckTouchInfoDump(), false);
            }
        } else {
            eventTouchInfoRecord.AddTouchPoint(event, time);
            CheckTouchInfoDump();
        }
    }
    if (touchTimingCallback_ && !event.isFalsified && event.sourceTool == SourceTool::FINGER) {
        auto callback = touchTimingCallback_;
        auto time = std::chrono::high_resolution_clock::now();
        TAG_LOGD_WITHOUT_INSTANCE(AceLogTag::ACE_INPUTKEYFLOW,
            "touchTimingCallback:%{public}d/%{public}d sensorTime:%{public}s receiveTime:%{public}s "
            "dispatchTime:%{public}s", static_cast<int32_t>(event.type), static_cast<int32_t>(event.history.size()),
            std::to_string(event.sensorTime.time_since_epoch().count()).c_str(),
            std::to_string(event.processTime.time_since_epoch().count()).c_str(),
            std::to_string(time.time_since_epoch().count()).c_str()
        );
        if (!event.history.empty()) {
            for (const auto& point : event.history) {
                callback(static_cast<uint64_t>(point.sensorTime.time_since_epoch().count()),
                    static_cast<uint64_t>(point.processTime.time_since_epoch().count()),
                    static_cast<uint64_t>(time.time_since_epoch().count()),
                    static_cast<int32_t>(point.type)
                );
            }
            return;
        }
        callback(static_cast<uint64_t>(event.sensorTime.time_since_epoch().count()),
            static_cast<uint64_t>(event.processTime.time_since_epoch().count()),
            static_cast<uint64_t>(time.time_since_epoch().count()),
            static_cast<int32_t>(event.type)
        );
    }
}
#endif

void EventManager::ProcessTouchEventDownPhase(const TouchEvent& point, const TouchTestResult& targets,
    const RefPtr<NG::GestureReferee>& currentReferee, int32_t touchId)
{
    currentReferee->CleanGestureRefereeState(touchId);
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
    for (const auto& target : targets) {
        AddGestureSnapshot(point.id, 0, target, NG::EventTreeType::TOUCH);
    }
#endif
}

bool EventManager::DispatchTouchEventToPipelines(TouchEvent& point, bool sendOnTouch)
{
    bool dispatchSuccess = DispatchMultiContainerEvent(point);
    // If one gesture recognizer has already been won, other gesture recognizers will still be affected by
    // the event, each recognizer needs to filter the extra events by itself.
    if (dispatchSuccess && Container::IsCurrentUseNewPipeline()) {
        if (point.type == TouchType::CANCEL && point.pullType == TouchType::PULL_MOVE) {
            CleanRecognizersForDragBegin(point);
            lastEventTime_ = point.time;
            lastTouchEventEndTimestamp_ = GetSysTimestamp();
            // Short-circuit: the drag-begin cancel path skips the remaining dispatch steps.
            return false;
        }
        // Need update here: onTouch/Recognizer need update
        DispatchTouchEventAndCheck(point, sendOnTouch);
    }
    DispatchTouchEventInOldPipeline(point, dispatchSuccess);
    return true;
}

namespace {
// First frame node attached to the touch test result list, used as the hit
// node id for interaction observer touch-down notifications.
int32_t GetFirstHitNodeId(const TouchTestResult& hitTestResult)
{
    for (const auto& target : hitTestResult) {
        if (!target) {
            continue;
        }
        auto hitNode = target->GetAttachedNode().Upgrade();
        if (hitNode) {
            return hitNode->GetId();
        }
    }
    return -1;
}

// Always-on delivery for NDK interaction observers: raw touch down/up. Down
// carries the first hit node id when a touch test result exists; up never
// carries one.
void NotifyTouchToInteractionObserver(
    int32_t instanceId, const TouchEvent& point, const TouchTestResult* hitTestResult)
{
    if ((point.type != TouchType::DOWN && point.type != TouchType::UP && point.type != TouchType::CANCEL) ||
        !NG::UIInfoCollectionManager::GetInstance().HasAnyObserver()) {
        return;
    }
    if (point.type == TouchType::CANCEL) {
        // Cancel never reaches observers (the public TOUCH surface is down
        // and up only); it only ends the drag-start timing record.
        NG::UIInfoCollectionManager::GetInstance().NotifyTouchCancelled(instanceId, point.id);
        return;
    }
    int32_t hitNodeId = -1;
    if (point.type == TouchType::DOWN && hitTestResult != nullptr) {
        hitNodeId = GetFirstHitNodeId(*hitTestResult);
    }
    NG::UIInfoCollectionManager::GetInstance().NotifyTouch(
        instanceId, point.type == TouchType::DOWN, point, hitNodeId);
}
} // namespace

void EventManager::PrepareAgentMouseDerivedTouchState(const TouchEvent& point, const TouchTestResult& targets)
{
    const auto key = GetMouseSourceKey(point);
    auto mouseState = agentMouseStates_.find(key);
    const bool isCurrentState = mouseState != agentMouseStates_.end() && !mouseState->second->touchEnded;
    if (!isCurrentState && point.type != TouchType::DOWN) {
        return;
    }
    if (!isCurrentState) {
        if (mouseState != agentMouseStates_.end()) {
            mouseState->second->mouseEnded = true;
            mouseState->second->touchEnded = true;
            agentMouseStates_.erase(mouseState);
        }
        auto state = CreateAgentGestureState(point, instanceId_);
        state->derivedTouchSeen = true;
        mouseState = agentMouseStates_.emplace(key, std::move(state)).first;
    }
    mouseState->second->derivedTouchSeen = true;
    mouseState->second->hasDeny = false;
    FreezeAgentTargets(targets, *mouseState->second);
}

void EventManager::PrepareAgentTouchState(const TouchEvent& point, const TouchTestResult& targets)
{
    if (IsMouseDerivedTouchEvent(point)) {
        PrepareAgentMouseDerivedTouchState(point, targets);
        return;
    }
    auto existing = agentTouchStates_.find(point.id);
    if (point.type != TouchType::DOWN) {
        if (existing != agentTouchStates_.end()) {
            existing->second->hasDeny = false;
        }
        return;
    }
    if (existing != agentTouchStates_.end() && MatchesAgentGestureContext(*existing->second, point)) {
        existing->second->hasDeny = false;
        return;
    }
    if (existing != agentTouchStates_.end()) {
        agentTouchStates_.erase(existing);
    }
    auto state = CreateAgentGestureState(point, instanceId_);
    auto inserted = agentTouchStates_.emplace(point.id, std::move(state));
    FreezeAgentTargets(targets, *inserted.first->second);
}

bool EventManager::DispatchTouchEvent(const TouchEvent& event, bool sendOnTouch)
{
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
    AddDumpTouchInfo(event);
#endif
    if (event.type == TouchType::DOWN) {
        UpdateHandednessOnTouchDown(event);
    } else if (event.type == TouchType::UP) {
        UpdateHandednessOnTouchUp(event);
    }
    if (event.sourceType == SourceType::TOUCH) {
        NG::GestureExtraHandler::NotifiyTouchEvent(event);
    }
    ContainerScope scope(instanceId_);
    TouchEvent point = event;
    UpdateDragInfo(point);
    if (!point.isAgent && (point.type == TouchType::UP || point.type == TouchType::CANCEL)) {
        std::shared_ptr<NG::AgentGestureState> state;
        if (IsMouseDerivedTouchEvent(point)) {
            auto it = agentMouseStates_.find(GetMouseSourceKey(point));
            if (it != agentMouseStates_.end()) {
                state = it->second;
            }
        } else {
            auto it = agentTouchStates_.find(point.id);
            if (it != agentTouchStates_.end()) {
                state = it->second;
            }
        }
        if (state) {
            RestoreAgentGestureIdentity(point, *state);
        }
    }
    const auto iter = touchTestResults_.find(point.id);
    NotifyTouchToInteractionObserver(
        instanceId_, point, iter != touchTestResults_.end() ? &iter->second : nullptr);
    if (iter == touchTestResults_.end()) {
        EraseAgentTouchState(point);
        CheckUpEvent(event);
        lastDownFingerNumber_ = static_cast<int32_t>(downFingerIds_.size());
        return false;
    }
    if (IsAgentTouchInScope(point)) {
        PrepareAgentTouchState(point, iter->second);
        if (point.type != TouchType::DOWN) {
            const bool hasState = IsMouseDerivedTouchEvent(point)
                ? agentMouseStates_.find(GetMouseSourceKey(point)) != agentMouseStates_.end()
                : agentTouchStates_.find(point.id) != agentTouchStates_.end();
            if (!hasState) {
                EraseAgentTouchState(point);
                return true;
            }
        }
    }
    auto hit = touchInputHitNodes_.find(point.id);
    NotifyAgentInputAttempt(point, hit != touchInputHitNodes_.end() ? hit->second.Upgrade() : nullptr);
    ACE_SCOPED_TRACE_COMMERCIAL("DispatchTouchEvent id:%d, pointX=%f pointY=%f type=%d",
        point.id, point.x, point.y, (int)point.type);
    lastTouchEvent_ = event;
    return DispatchPreparedTouchEvent(event, point, iter->second, sendOnTouch);
}

bool EventManager::IsAgentTouchAllowed(const TouchEvent& event, const RefPtr<NG::FrameNode>& node)
{
    if (!IsAgentTouchInScope(event)) {
        return true;
    }
    if (IsMouseDerivedTouchEvent(event)) {
        // Mouse-derived touches consult the owning mouse state of the press.
        auto it = agentMouseStates_.find(GetMouseSourceKey(event));
        if (it == agentMouseStates_.end()) {
            return false;
        }
        return TryDeliverAgentNode(*it->second, node);
    }
    auto it = agentTouchStates_.find(event.id);
    if (it == agentTouchStates_.end()) {
        return false;
    }
    return TryDeliverAgentNode(*it->second, node);
}

EventManager::AgentKeyState* EventManager::FindAgentKeyState(const KeyEvent& event)
{
    for (auto& item : agentKeyStates_) {
        if (item.agentWindowId == event.agentWindowId && item.callingUid == event.callingUid &&
            item.sessionId == event.safSessionId && item.deviceId == event.deviceId && item.code == event.code &&
            item.hasSession == event.hasSafSessionId) {
            return &item;
        }
    }
    return nullptr;
}

void EventManager::PrepareAgentKeyEvent(
    const KeyEvent& event, const std::vector<RefPtr<NG::FrameNode>>& nodes)
{
    if (!IsAgentKeyEvent(event)) {
        return;
    }
    auto state = FindAgentKeyState(event);
    if (event.action == KeyAction::DOWN && !state) {
        for (auto it = agentKeyStates_.begin(); it != agentKeyStates_.end();) {
            if (it->deviceId == event.deviceId && it->code == event.code) {
                it = agentKeyStates_.erase(it);
            } else {
                ++it;
            }
        }
        AgentKeyState newState;
        newState.agentWindowId = event.agentWindowId;
        newState.callingUid = event.callingUid;
        newState.sessionId = event.safSessionId;
        newState.deviceId = event.deviceId;
        newState.code = event.code;
        newState.hasSession = event.hasSafSessionId;
        newState.decision = CreateAgentGestureState(event, instanceId_);
        agentKeyStates_.emplace_back(std::move(newState));
        state = &agentKeyStates_.back();
    }
    if (!state || !state->decision) {
        return;
    }
    state->decision->hasDeny = false;
    for (const auto& node : nodes) {
        FreezeAgentNode(*state->decision, node);
    }
}

bool EventManager::IsAgentKeyAllowed(const KeyEvent& event, const RefPtr<NG::FrameNode>& node)
{
    if (!IsAgentKeyEvent(event)) {
        return true;
    }
    auto state = FindAgentKeyState(event);
    if (!state || !state->decision) {
        return true;
    }
    return TryDeliverAgentNode(*state->decision, node);
}

void EventManager::FinishAgentKeyEvent(const KeyEvent& event)
{
    if (!IsAgentEnterCode(event) || (event.action != KeyAction::UP && event.action != KeyAction::CANCEL)) {
        return;
    }
    if (event.isAgent) {
        for (auto it = agentKeyStates_.begin(); it != agentKeyStates_.end(); ++it) {
            if (it->agentWindowId == event.agentWindowId && it->callingUid == event.callingUid &&
                it->sessionId == event.safSessionId && it->deviceId == event.deviceId && it->code == event.code &&
                it->hasSession == event.hasSafSessionId) {
                agentKeyStates_.erase(it);
                return;
            }
        }
        return;
    }
    for (auto it = agentKeyStates_.begin(); it != agentKeyStates_.end();) {
        if (it->deviceId == event.deviceId && it->code == event.code) {
            it = agentKeyStates_.erase(it);
        } else {
            ++it;
        }
    }
}

bool EventManager::DispatchPreparedTouchEvent(
    const TouchEvent& event, TouchEvent& point, const TouchTestResult& targets, bool sendOnTouch)
{
    auto currentReferee = refereeNG_;
    int32_t eventHandleId = event.eventHandleId;
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee = GetCurrentReferee(event.isNewReferee, eventHandleId);
        CHECK_NULL_RETURN(currentReferee, false);
    }
    if (point.type == TouchType::DOWN) {
        ProcessTouchEventDownPhase(point, targets, currentReferee, event.id);
    }
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
    NG::Reporter::GetInstance().HandleInputEventInspectorReporting(point);
#endif
    if (!DispatchTouchEventToPipelines(point, sendOnTouch)) {
        EraseAgentTouchState(point);
        return true;
    }
    NotifyDragTouchEventListener(point);
    CheckUpEvent(event);
    auto item = touchTestResults_.find(event.id);
    passThroughResult_ = (item != touchTestResults_.end() && !item->second.empty());
    UpdateInfoWhenFinishDispatch(point, sendOnTouch);
    EraseAgentTouchState(point);
    return true;
}

void EventManager::EraseAgentTouchState(const TouchEvent& point)
{
    if (point.type != TouchType::UP && point.type != TouchType::CANCEL) {
        return;
    }
    if (IsMouseDerivedTouchEvent(point)) {
        const auto key = GetMouseSourceKey(point);
        auto it = agentMouseStates_.find(key);
        if (it != agentMouseStates_.end()) {
            it->second->touchEnded = true;
            if (it->second->mouseEnded) {
                agentMouseStates_.erase(it);
                mouseInputHitNodes_.erase(key.id);
            }
        } else {
            mouseInputHitNodes_.erase(key.id);
        }
        return;
    }
    auto it = agentTouchStates_.find(point.id);
    if (it == agentTouchStates_.end()) {
        touchInputHitNodes_.erase(point.id);
        return;
    }
    agentTouchStates_.erase(it);
    touchInputHitNodes_.erase(point.id);
}

void EventManager::UpdateInfoWhenFinishDispatch(const TouchEvent& point, bool sendOnTouch)
{
    auto currentReferee = refereeNG_;
    int32_t eventHandleId = point.eventHandleId;
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee = GetCurrentReferee(point.isNewReferee, eventHandleId);
        CHECK_NULL_VOID(currentReferee);
    }
    if ((point.type == TouchType::UP || point.type == TouchType::CANCEL) && !point.isFalsified) {
        LogTouchTestRecognizerStates(point.id);
        currentReferee->CleanGestureStateVoluntarily(point.id);
        currentReferee->CleanGestureScope(point.id);
        referee_->CleanGestureScope(point.id);
        if (sendOnTouch) {
            touchTestResults_.erase(point.id);
        }
        if (touchTestResults_.empty() && axisTouchTestResults_.empty()) {
            currentReferee->CleanRedundanceScope();
            if (!escapeRecognizers_.empty()) {
                SweepEscapeRecognizers();
            }
        }
    }

    lastEventTime_ = point.time;
    lastTouchEventEndTimestamp_ = GetSysTimestamp();
    lastDownFingerNumber_ = static_cast<int32_t>(downFingerIds_.size());
    if (!point.isFalsified) {
        lastSourceTool_ = point.sourceTool;
    }
    if (currentReferee->IsScopesEmpty()) {
        responseCtrl_->Reset();
    }
    if ((point.type == TouchType::UP || point.type == TouchType::CANCEL) && !point.isFalsified) {
        if (currentReferee->QueryAllDone(point.id)) {
            bool isRefereeEmpty = true;
            for (const auto& result : touchTestResults_) {
                auto iter = postEventRefereeWithStrategyNG_.find(result.first / EVENT_HANDLE);
                if (iter != postEventRefereeWithStrategyNG_.end() && (iter->second == currentReferee)) {
                    isRefereeEmpty = false;
                }
            }
            if (isRefereeEmpty) {
                EraseEventRefereeWithStrategy(point);
            }
        }
    }
}

void EventManager::EraseEventRefereeWithStrategy(const TouchEvent& point)
{
    auto key = point.eventHandleId / EVENT_HANDLE;
    auto iter = postEventRefereeWithStrategyNG_.find(key);
    if (iter == postEventRefereeWithStrategyNG_.end()) {
        return;
    }
    auto currentReferee = iter->second;
    for (auto it = postEventRefereeWithStrategyNG_.begin(); it != postEventRefereeWithStrategyNG_.end();) {
        if (it->second == currentReferee) {
            it = postEventRefereeWithStrategyNG_.erase(it);
        } else {
            ++it;
        }
    }
}

void EventManager::LogTouchTestRecognizerStates(int32_t touchEventId)
{
    if (eventTree_.eventTreeList.size() == 0) {
        return;
    }
    std::string log = "";
    auto lastEventTree = eventTree_.eventTreeList.back();

    std::map<int32_t, std::string> hitFrameNode;
    std::list<NG::FrameNodeSnapshot> frameNodeSnapShots = lastEventTree.hitTestTree;
    for (auto iter : frameNodeSnapShots) {
        hitFrameNode[iter.nodeId] = iter.tag;
    }

    std::list<RefPtr<GestureSnapshot>> gestureSnapshots = lastEventTree.gestureTree[touchEventId];
    for (auto gestureSnapshot : gestureSnapshots) {
        if (gestureSnapshot->type.find("TouchEventActuator") != std::string::npos ||
            gestureSnapshot->type.find("ExclusiveRecognizer") != std::string::npos ||
            gestureSnapshot->type.find("ParallelRecognizer") != std::string::npos ||
            gestureSnapshot->type.find("SequenceRecognizer") != std::string::npos) {
            continue;
        }
        std::string gestureLog = "{";
        gestureLog += "type: " + gestureSnapshot->type.substr(0, gestureSnapshot->type.find("Recognizer"));
        gestureLog += ", tag: " + hitFrameNode[gestureSnapshot->nodeId];
#ifndef IS_RELEASE_VERSION
        auto frameNode =
            NG::FrameNode::GetFrameNodeOnly(hitFrameNode[gestureSnapshot->nodeId], gestureSnapshot->nodeId);
        if (!frameNode) {
            LOGI("frameNodeId:%{public}d not found", gestureSnapshot->nodeId);
        } else {
            gestureLog += ", inspectorId: " + frameNode->GetInspectorId().value_or("");
        }
#endif

        AppendInputLogStateHistory(gestureLog, gestureSnapshot->stateHistory);
        gestureLog += "}";
        log += gestureLog;
    }
    TAG_LOGD_WITHOUT_INSTANCE(
        AceLogTag::ACE_INPUTKEYFLOW, "id: %{public}d, log: %{public}s", touchEventId, log.c_str());
}

void EventManager::DispatchTouchEventAndCheck(const TouchEvent& event, bool sendOnTouch)
{
    auto currentReferee = refereeNG_;
    int32_t eventHandleId = event.eventHandleId;
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee = GetCurrentReferee(event.isNewReferee, eventHandleId);
        CHECK_NULL_VOID(currentReferee);
    }
    const auto iter = touchTestResults_.find(event.id);
    bool hasFailRecognizer = false;
    bool allDone = false;
    if (event.type == TouchType::DOWN) {
        hasFailRecognizer = currentReferee->HasFailRecognizer(event.id);
        allDone = currentReferee->QueryAllDone();
    }
    DispatchTouchEventToTouchTestResult(event, iter->second, sendOnTouch);
    if (!allDone && event.type == TouchType::DOWN && !hasFailRecognizer &&
        currentReferee->HasFailRecognizer(event.id) && downFingerIds_.size() <= 1) {
            currentReferee->ForceCleanGestureRefereeState();
            DispatchTouchEventToTouchTestResult(event, iter->second, false);
        }
}

void EventManager::DispatchTouchEventInOldPipeline(const TouchEvent& point, bool dispatchSuccess)
{
    const auto iter = touchTestResults_.find(point.id);
    if (dispatchSuccess && !Container::IsCurrentUseNewPipeline()) {
        for (const auto& entry : iter->second) {
            auto node = entry->GetAttachedNode().Upgrade();
            if (!AceType::InstanceOf<NG::NGGestureRecognizer>(entry) && IsAgentTouchInScope(point) && node &&
                !IsAgentTouchAllowed(point, node)) {
                break;
            }
            if (!entry->HandleMultiContainerEvent(point)) {
                break;
            }
        }
    }
}

void EventManager::ClearTouchTestTargetForPenStylus(TouchEvent& touchEvent)
{
    auto currentReferee = refereeNG_;
    int32_t eventHandleId = touchEvent.eventHandleId;
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee = GetCurrentReferee(touchEvent.isNewReferee, eventHandleId);
        CHECK_NULL_VOID(currentReferee);
    }
    currentReferee->CleanGestureScope(touchEvent.id);
    referee_->CleanGestureScope(touchEvent.id);
    touchTestResults_.erase(touchEvent.id);
    auto state = agentTouchStates_.find(touchEvent.id);
    if (state != agentTouchStates_.end()) {
        agentTouchStates_.erase(state);
    }
    touchInputHitNodes_.erase(touchEvent.id);
    if (!escapeRecognizers_.empty()) {
        SweepEscapeRecognizers();
    }
    touchEvent.isFalsified = true;
    touchEvent.type = TouchType::CANCEL;
    for (const auto& iter : downFingerIds_) {
        touchEvent.id = iter.first;
        DispatchTouchEvent(touchEvent);
    }
}

void EventManager::CleanRecognizersForDragBegin(TouchEvent& touchEvent)
{
    TAG_LOGD(AceLogTag::ACE_DRAG, "Clean recognizers for drag begin.");
    isDragCancelPending_ = true;
    auto currentReferee = refereeNG_;
    int32_t eventHandleId = touchEvent.eventHandleId;
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee = GetCurrentReferee(touchEvent.isNewReferee, eventHandleId);
        CHECK_NULL_VOID(currentReferee);
    }
    // send cancel to all recognizer
    for (const auto& iter : touchTestResults_) {
        touchEvent.id = iter.first;
        touchEvent.eventHandleId = touchEvent.id;
        touchEvent.isInterpolated = true;
        if (!downFingerIds_.empty() && downFingerIds_.find(iter.first) != downFingerIds_.end()) {
            touchEvent.originalId = downFingerIds_[touchEvent.id];
        }
        auto referee = currentReferee;
        if (touchEvent.eventHandleId / EVENT_HANDLE > 0) {
            referee = GetCurrentReferee(isNewRefereeMap_[touchEvent.id], touchEvent.eventHandleId);
        }
        CHECK_NULL_VOID(referee);
        DispatchTouchEventToTouchTestResult(touchEvent, iter.second, true);
        referee->CleanGestureScope(touchEvent.id);
        referee_->CleanGestureScope(touchEvent.id);
    }
    downFingerIds_.erase(touchEvent.id);
    TouchTestResultsClear(touchEvent.eventHandleId);
    agentTouchStates_.clear();
    touchInputHitNodes_.clear();
    currentReferee->CleanRedundanceScope();
    isDragCancelPending_ = false;
}

void EventManager::CleanHoverStatusForDragBegin()
{
    if (!AceApplicationInfo::GetInstance().GreatOrEqualTargetAPIVersion(PlatformVersion::VERSION_TWELVE)) {
        return;
    }
    isDragCancelPending_ = true;
    TAG_LOGD(AceLogTag::ACE_DRAG, "Clean mouse status for drag begin.");
    MouseEvent falsifyEvent = lastMouseEvent_;
    TouchTestResult testResult;
    falsifyEvent.action = MouseAction::CANCEL;
    falsifyEvent.isFalsifyCancel = true;
    int32_t falsifyEventId = falsifyEvent.id;
    int32_t falsifyEventHanleId = falsifyEvent.eventHandleId;
    for (const auto& iter : mouseTestResults_) {
        if (iter.first >= EVENT_HANDLE) {
            falsifyEvent.id = iter.first - MOUSE_BASE_ID - static_cast<int32_t>(MouseButton::LEFT_BUTTON);
            falsifyEvent.eventHandleId = falsifyEvent.id;
            UpdateHoverNode(falsifyEvent, testResult);
            DispatchMouseEventNG(falsifyEvent);
            DispatchMouseHoverEventNG(falsifyEvent);
            DispatchMouseHoverAnimationNG(falsifyEvent);
        }
    }
    falsifyEvent.id = falsifyEventId;
    falsifyEvent.eventHandleId = falsifyEventHanleId;
    UpdateHoverNode(falsifyEvent, testResult);
    DispatchMouseEventNG(falsifyEvent);
    DispatchMouseHoverEventNG(falsifyEvent);
    DispatchMouseHoverAnimationNG(falsifyEvent);
    mouseTestResults_.clear();
    pressMouseTestResultsMap_[{ lastMouseEvent_.id, lastMouseEvent_.button }].clear();
    agentMouseStates_.clear();
    mouseInputHitNodes_.clear();
    isDragCancelPending_ = false;
}

void EventManager::RegisterDragTouchEventListener(
    int32_t uniqueIdentify, std::function<void(const TouchEvent&)> callback)
{
    dragTouchEventListener_[uniqueIdentify] = callback;
}

void EventManager::UnRegisterDragTouchEventListener(int32_t uniqueIdentify)
{
    auto it = dragTouchEventListener_.find(uniqueIdentify);
    if (it != dragTouchEventListener_.end()) {
        dragTouchEventListener_.erase(it);
    }
}

void EventManager::NotifyDragTouchEventListener(const TouchEvent& touchEvent)
{
    if (dragTouchEventListener_.empty()) {
        return;
    }
    for (const auto& pair : dragTouchEventListener_) {
        if (pair.second) {
            pair.second(touchEvent);
        }
    }
}

void EventManager::DispatchTouchEventToTouchTestResult(const TouchEvent& touchEvent,
    TouchTestResult touchTestResult, bool sendOnTouch)
{
    bool isTriggeredInteractionEvent = false;
    bool isStopTouchEvent = false;
    bool isStopGestureEvent = false;
    const bool controlled = IsAgentTouchInScope(touchEvent);
    for (const auto& entry : touchTestResult) {
        auto recognizer = AceType::DynamicCast<NG::NGGestureRecognizer>(entry);
        if (touchEvent.passThrough) {
            entry->SetIsPostEventResult(true);
        }
        if (recognizer) {
            if (isStopGestureEvent) {
                continue;
            }
            const bool propagate = entry->HandleMultiContainerEvent(touchEvent);
            isStopGestureEvent = controlled && !propagate;
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
            eventTree_.AddGestureProcedure(reinterpret_cast<uintptr_t>(AceType::RawPtr(recognizer)), touchEvent, "",
                NG::TransRefereeState(recognizer->GetRefereeState()),
                NG::TransGestureDisposal(recognizer->GetGestureDisposal()));
#endif
            continue;
        }
        if (!sendOnTouch || (controlled && isStopTouchEvent)) {
            continue;
        }
        auto node = entry->GetAttachedNode().Upgrade();
        if (controlled && node && !IsAgentTouchAllowed(touchEvent, node)) {
            isStopTouchEvent = true;
            continue;
        }
        if (!isStopTouchEvent) {
            isStopTouchEvent = !entry->HandleMultiContainerEvent(touchEvent);
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
            eventTree_.AddGestureProcedure(reinterpret_cast<uintptr_t>(AceType::RawPtr(entry)), "",
                std::string("Handle").append(GestureSnapshot::TransTouchType(touchEvent.type)), "", "");
#endif
        }
        if (!isTriggeredInteractionEvent) {
            isTriggeredInteractionEvent |= entry->HandleInteractionEvent(touchEvent);
        }
    }
    if (!isStopGestureEvent && !escapeRecognizers_.empty()) {
        HandleEscapeRecognizer(touchEvent, false);
    }
}

void EventManager::HandleEscapeRecognizer(const TouchEvent& touchEvent, bool isPost)
{
    if (escapeRecognizers_.empty()) {
        return;
    }
    const auto& resultsMap = isPost ? postEventTouchTestResults_ : touchTestResults_;
    const auto iter = resultsMap.find(touchEvent.id);
    if (iter == resultsMap.end()) {
        return;
    }
    std::set<NG::NGGestureRecognizer*> gestureRoots;
    for (const auto& entry : iter->second) {
        auto recognizer = AceType::DynamicCast<NG::NGGestureRecognizer>(entry);
        if (recognizer) {
            gestureRoots.insert(AceType::RawPtr(recognizer));
        }
    }
    for (const auto& recognizer : escapeRecognizers_) {
        if (!recognizer) {
            continue;
        }
        if (recognizer->IsFingerEscaped(touchEvent.id)) {
            continue;
        }
        if (!IsEscapeRecognizerInGestureTree(recognizer, gestureRoots)) {
            continue;
        }
        if (!recognizer->HandleMultiContainerEvent(touchEvent) && IsAgentTouchInScope(touchEvent)) {
            break;
        }
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
        if (touchEvent.type == TouchType::DOWN || touchEvent.type == TouchType::UP ||
            touchEvent.type == TouchType::CANCEL) {
            AddGestureSnapshot(touchEvent.id, 0, recognizer, NG::EventTreeType::TOUCH);
        }
#endif
    }
}

void EventManager::RegisterEscapeRecognizer(const RefPtr<NG::NGGestureRecognizer>& recognizer)
{
    if (!recognizer) {
        return;
    }
    if (AceType::DynamicCast<NG::RecognizerGroup>(recognizer)) {
        return;
    }
    for (const auto& ref : escapeRecognizers_) {
        if (ref == recognizer) {
            return;
        }
    }
    escapeRecognizers_.push_back(recognizer);
    recognizer->SetEscapedToEventManager(true);
    auto parent = recognizer->GetGestureGroup().Upgrade();
    auto group = AceType::DynamicCast<NG::RecognizerGroup>(parent);
    if (group) {
        group->RemoveRecognizerInGroup(recognizer);
    }
}

void EventManager::SweepEscapeRecognizers()
{
    for (auto it = escapeRecognizers_.begin(); it != escapeRecognizers_.end();) {
        const auto& recognizer = *it;
        if (recognizer) {
            recognizer->SetEscapedToEventManager(false);
            recognizer->ResetEscapeMode();
            recognizer->ResetTriggeredIds();
        }
        it = escapeRecognizers_.erase(it);
    }
}

void EventManager::DispatchTouchCancelToRecognizer(
    TouchEventTarget* touchEventTarget, const std::vector<std::pair<int32_t, TouchTestResult::value_type>>& items)
{
    TouchEvent touchEvent;
    for (auto& item : items) {
        if (idToTouchPoints_.find(item.first) == idToTouchPoints_.end()) {
            touchEvent.sourceType = lastTouchEvent_.sourceType;
            touchEvent.originalId = item.first;
            touchEvent.id = item.first;
        } else {
            touchEvent = idToTouchPoints_[item.first];
            touchEvent.history.clear();
        }
        touchEvent.type = TouchType::CANCEL;
        touchEvent.isFalsified = true;
        touchEventTarget->HandleMultiContainerEvent(touchEvent);
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
        eventTree_.AddGestureProcedure(reinterpret_cast<uintptr_t>(touchEventTarget), "",
            std::string("Handle").append(GestureSnapshot::TransTouchType(touchEvent.type)), "", "");
#endif
        touchTestResults_[item.first].remove(item.second);
        if (touchTestResults_[item.first].empty()) {
            touchTestResults_.erase(item.first);
        }
    }
}

void EventManager::ProcessPostEventDownPhase(const TouchEvent& point, const TouchTestResult& targets)
{
    postEventRefereeNG_->AddGestureToScope(point.id, targets);
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
    for (const auto& target : targets) {
        AddGestureSnapshot(point.id, 0, target, NG::EventTreeType::POST_EVENT);
    }
#endif
}

void EventManager::ProcessPostEventFinishPhase(const TouchEvent& point)
{
    if (point.type != TouchType::UP && point.type != TouchType::CANCEL) {
        return;
    }
    postEventRefereeNG_->CleanGestureScope(point.id);
    postEventTouchTestResults_.erase(point.id);
    if (postEventTouchTestResults_.empty()) {
        postEventRefereeNG_->CleanRedundanceScope();
    }
}

bool EventManager::PostEventDispatchTouchEvent(const TouchEvent& event)
{
    ContainerScope scope(instanceId_);
    TouchEvent point = event;
    const auto iter = postEventTouchTestResults_.find(point.id);
    if (iter == postEventTouchTestResults_.end()) {
        return false;
    }
    ACE_SCOPED_TRACE(
        "PostEventDispatchTouchEvent id:%d, pointX=%f pointY=%f type=%d", point.id, point.x, point.y, (int)point.type);
    if (point.type == TouchType::DOWN) {
        // first collect gesture into gesture referee.
        ProcessPostEventDownPhase(point, iter->second);
    }
    bool dispatchSuccess = true;
    for (auto entry = iter->second.rbegin(); entry != iter->second.rend(); ++entry) {
        if (!(*entry)->DispatchMultiContainerEvent(point)) {
            dispatchSuccess = false;
            break;
        }
    }
    // If one gesture recognizer has already been won, other gesture recognizers will still be affected by
    // the event, each recognizer needs to filter the extra events by itself.
    if (dispatchSuccess) {
        bool isStopTouchEvent = false;
        for (const auto& entry : iter->second) {
            auto recognizer = AceType::DynamicCast<NG::NGGestureRecognizer>(entry);
            if (recognizer) {
                entry->HandleMultiContainerEvent(point);
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
                postEventTree_.AddGestureProcedure(reinterpret_cast<uintptr_t>(AceType::RawPtr(recognizer)), point, "",
                    NG::TransRefereeState(recognizer->GetRefereeState()),
                    NG::TransGestureDisposal(recognizer->GetGestureDisposal()));
#endif
            }
            if (!recognizer && !isStopTouchEvent) {
                isStopTouchEvent = !entry->HandleMultiContainerEvent(point);
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
                postEventTree_.AddGestureProcedure(reinterpret_cast<uintptr_t>(AceType::RawPtr(entry)), "",
                    std::string("Handle").append(GestureSnapshot::TransTouchType(point.type)), "", "");
#endif
            }
        }
    }
    if (!escapeRecognizers_.empty()) {
        HandleEscapeRecognizer(point, true);
    }
    ProcessPostEventFinishPhase(point);
    return true;
}

bool EventManager::DispatchTouchEvent(const AxisEvent& event, bool sendOnTouch)
{
    ContainerScope scope(instanceId_);

    const auto curResultIter = axisTouchTestResults_.find(event.id);
    if (curResultIter == axisTouchTestResults_.end()) {
        TAG_LOGI(AceLogTag::ACE_INPUTTRACKING, "the %{public}d axis test result does not exist!", event.id);
        return false;
    }
    auto currentReferee = refereeNG_;
    int32_t eventHandleId = event.eventHandleId;
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee = GetCurrentReferee(event.isNewReferee, eventHandleId);
        CHECK_NULL_RETURN(currentReferee, false);
    }
    // rotate event is no need to add scope.
    if (event.action == AxisAction::BEGIN && !event.isRotationEvent) {
        // first collect gesture into gesture referee.
        if (Container::IsCurrentUseNewPipeline()) {
            currentReferee->AddGestureToScope(event.id, curResultIter->second);
            if (event.eventHandleId > 0) {
                currentReferee->UpdateGestureReferee(event.id);
            }
        }
        // add gesture snapshot to dump
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
        for (const auto& target : curResultIter->second) {
            AddGestureSnapshot(event.id, 0, target, NG::EventTreeType::TOUCH);
        }
#endif
    }

    ACE_FUNCTION_TRACE_COMMERCIAL();
    for (const auto& entry : curResultIter->second) {
        auto recognizer = AceType::DynamicCast<NG::NGGestureRecognizer>(entry);
        if (!recognizer && !sendOnTouch) {
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
            eventTree_.AddGestureProcedure(reinterpret_cast<uintptr_t>(AceType::RawPtr(entry)), "",
                std::string("Handle").append(GestureSnapshot::TransAxisType(event.action)), "", "");
#endif
            continue;
        }
        if (!entry->HandleEvent(event)) {
            break;
        }
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
        if (recognizer) {
            eventTree_.AddGestureProcedure(reinterpret_cast<uintptr_t>(AceType::RawPtr(recognizer)), event, "",
                NG::TransRefereeState(recognizer->GetRefereeState()),
                NG::TransGestureDisposal(recognizer->GetGestureDisposal()));
        }
#endif
    }
    ProcessRefereeWithAxisEnd(event, currentReferee);
    return true;
}

void EventManager::ProcessRefereeWithAxisEnd(const AxisEvent& event, const RefPtr<NG::GestureReferee>& currentReferee)
{
    if ((event.action == AxisAction::END || event.action == AxisAction::NONE || event.action == AxisAction::CANCEL) &&
        !event.isRotationEvent) {
        if (Container::IsCurrentUseNewPipeline()) {
            if (currentReferee) {
                currentReferee->CleanGestureScope(event.id);
            }
        }
        axisTouchTestResults_.erase(event.id);
    }
    lastEventTime_ = event.time;
    lastTouchEventEndTimestamp_ = GetSysTimestamp();
    lastSourceTool_ = event.sourceTool;
    lastAxisEvent_ = event;
}

void EventManager::MouseTest(const MouseEvent& event, const RefPtr<RenderNode>& renderNode)
{
    CHECK_NULL_VOID(renderNode);
    const Point point { event.x, event.y };
    std::list<WeakPtr<RenderNode>> hitTestResult;
    WeakPtr<RenderNode> hoverNode = nullptr;
    renderNode->MouseDetect(point, point, hitTestResult, hoverNode);

    if (event.action == MouseAction::WINDOW_LEAVE) {
        mouseHoverTestResultsPre_ = std::move(mouseHoverTestResults_);
        mouseHoverTestResults_.clear();
    } else if (event.action == MouseAction::WINDOW_ENTER) {
        mouseHoverTestResultsPre_.clear();
        mouseHoverTestResults_ = std::move(hitTestResult);
    } else {
        mouseHoverTestResultsPre_ = std::move(mouseHoverTestResults_);
        mouseHoverTestResults_ = std::move(hitTestResult);
    }
    mouseHoverNodePre_ = mouseHoverNode_;
    mouseHoverNode_ = hoverNode;
    TAG_LOGI(AceLogTag::ACE_INPUTTRACKING, "MouseDetect hit test last/new result size = %{public}zu/%{public}zu",
        mouseHoverTestResultsPre_.size(), mouseHoverTestResults_.size());
}

bool EventManager::DispatchMouseEvent(const MouseEvent& event)
{
    if (event.action == MouseAction::PRESS || event.action == MouseAction::RELEASE ||
        event.action == MouseAction::MOVE) {
        for (const auto& wp : mouseHoverTestResults_) {
            auto hoverNode = wp.Upgrade();
            if (hoverNode) {
                if (hoverNode->HandleMouseEvent(event)) {
                    TAG_LOGI(AceLogTag::ACE_INPUTTRACKING, "Do HandleMouseEvent. Dispatch node: %{public}s",
                        AceType::TypeName(hoverNode));
                    break;
                }
            }
        }
        return true;
    }
    return false;
}

void EventManager::DispatchMouseHoverAnimation(const MouseEvent& event)
{
    auto hoverNodeCur = mouseHoverNode_.Upgrade();
    auto hoverNodePre = mouseHoverNodePre_.Upgrade();
    if (event.action == MouseAction::PRESS) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateMouseHoverExit();
        }
    } else if (event.action == MouseAction::RELEASE) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateMouseHoverEnter();
        }
    } else if (event.button == MouseButton::NONE_BUTTON && event.action == MouseAction::MOVE) {
        if (hoverNodeCur != hoverNodePre) {
            if (hoverNodeCur) {
                hoverNodeCur->AnimateMouseHoverEnter();
            }
            if (hoverNodePre) {
                hoverNodePre->AnimateMouseHoverExit();
            }
        }
    } else if (event.action == MouseAction::WINDOW_ENTER) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateMouseHoverEnter();
        }
    } else if (event.action == MouseAction::WINDOW_LEAVE) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateMouseHoverExit();
        }
    }
}

bool EventManager::DispatchMouseHoverEvent(const MouseEvent& event)
{
    for (const auto& wp : mouseHoverTestResultsPre_) {
        // get all previous hover nodes while it's not in current hover nodes. Those nodes exit hover
        auto it = std::find(mouseHoverTestResults_.begin(), mouseHoverTestResults_.end(), wp);
        if (it == mouseHoverTestResults_.end()) {
            auto hoverNode = wp.Upgrade();
            if (hoverNode) {
                hoverNode->HandleMouseHoverEvent(MouseState::NONE);
            }
        }
    }
    for (const auto& wp : mouseHoverTestResults_) {
        // get all current hover nodes while it's not in previous hover nodes. Those nodes are new hover
        auto it = std::find(mouseHoverTestResultsPre_.begin(), mouseHoverTestResultsPre_.end(), wp);
        if (it == mouseHoverTestResultsPre_.end()) {
            auto hoverNode = wp.Upgrade();
            if (hoverNode) {
                hoverNode->HandleMouseHoverEvent(MouseState::HOVER);
            }
        }
    }
    return true;
}

void EventManager::LogPrintLastHoverTestResultsEntry(const HoverTestResult& results)
{
    if (results.empty()) {
        TAG_LOGD(AceLogTag::ACE_MOUSE, "Mouse test onHover last result is empty.");
        return;
    }
    for (const auto& result : results) {
        TAG_LOGD(AceLogTag::ACE_MOUSE, "Mouse test onHover last result: %{public}s/"
            SEC_PLD(%{public}d) ".",
            result->GetNodeName().c_str(), SEC_PARAM(result->GetNodeId()));
    }
}

void EventManager::LogPrintLastHoverTestResults()
{
    for (const auto& iter : lastHoverTestResultsMap_) {
        LogPrintLastHoverTestResultsEntry(iter.second);
    }
}

void EventManager::LogPrintCurrHoverTestResultsEntry(const HoverTestResult& results)
{
    if (results.empty()) {
        TAG_LOGD(AceLogTag::ACE_MOUSE, "Mouse test onHover current result is empty.");
    } else {
        for (const auto& result : results) {
            TAG_LOGD(AceLogTag::ACE_MOUSE, "Mouse test onHover current result: %{public}s/"
                SEC_PLD(%{public}d) ".",
                result->GetNodeName().c_str(), SEC_PARAM(result->GetNodeId()));
        }
    }
}

void EventManager::LogPrintCurrHoverTestResults()
{
    for (const auto& iter : currHoverTestResultsMap_) {
        LogPrintCurrHoverTestResultsEntry(iter.second);
    }
}

void EventManager::LogPrintCurrMouseTestResultsEntry(const MouseTestResult& results)
{
    if (results.empty()) {
        TAG_LOGD(AceLogTag::ACE_MOUSE, "Mouse test onHover current result is empty.");
    } else {
        for (const auto& result : results) {
            TAG_LOGD(AceLogTag::ACE_MOUSE, "Mouse test onHover current result: %{public}s/"
                SEC_PLD(%{public}d) ".",
                result->GetNodeName().c_str(), SEC_PARAM(result->GetNodeId()));
        }
    }
}

void EventManager::LogPrintMouseTest()
{
    if (!SystemProperties::GetDebugEnabled()) {
        return;
    }
    if (currMouseTestResultsMap_.empty()) {
        TAG_LOGD(AceLogTag::ACE_MOUSE, "Mouse test onMouse result is empty.");
    } else {
        for (const auto& iter : currMouseTestResultsMap_) {
            LogPrintCurrMouseTestResultsEntry(iter.second);
        }
    }
    if (lastHoverTestResultsMap_.empty()) {
        TAG_LOGD(AceLogTag::ACE_MOUSE, "Mouse test onHover last result is empty.");
    } else {
        LogPrintLastHoverTestResults();
    }
    if (currHoverTestResultsMap_.empty()) {
        TAG_LOGD(AceLogTag::ACE_MOUSE, "Mouse test onHover current result is empty.");
    } else {
        LogPrintCurrHoverTestResults();
    }
    auto lastNode = lastHoverNode_.Upgrade();
    auto currNode = currHoverNode_.Upgrade();
    TAG_LOGD(AceLogTag::ACE_MOUSE,
        "Mouse test last/current hoverEffect node: %{public}s/%{public}d / %{public}s/%{public}d",
        lastNode ? lastNode->GetTag().c_str() : "NULL", lastNode ? lastNode->GetId() : -1,
        currNode ? currNode->GetTag().c_str() : "NULL", currNode ? currNode->GetId() : -1);
}

void EventManager::AccessibilityHoverTest(
    const TouchEvent& event, const RefPtr<NG::FrameNode>& frameNode, TouchRestrict& touchRestrict)
{
    CHECK_NULL_VOID(frameNode);
    auto currentReferee = refereeNG_;
    int32_t eventHandleId = event.eventHandleId;
    if (eventHandleId / EVENT_HANDLE > 0) {
        currentReferee = GetCurrentReferee(event.isNewReferee, eventHandleId);
        CHECK_NULL_VOID(currentReferee);
    }
    if (downFingerIds_.empty()) {
        FalsifyCancelEventAndDispatch(event);
        responseCtrl_->Reset();
        currentReferee->CleanAll();
        TouchTestResultsClear(eventHandleId);
        DownFingerIdsClear(eventHandleId);
    }
    const NG::PointF point { event.x, event.y };
    TouchTestResult testResult;
    ResponseLinkResult responseLinkResult;
    frameNode->TouchTest(
        point, point, point, touchRestrict, testResult, event.id, responseLinkResult);
    SetResponseLinkRecognizers(testResult, responseLinkResult);
    UpdateAccessibilityHoverNode(event, testResult);
}

void EventManager::MouseTest(
    const MouseEvent& event, const RefPtr<NG::FrameNode>& frameNode, TouchRestrict& touchRestrict)
{
    ACE_FUNCTION_TRACE();
    TAG_LOGD(AceLogTag::ACE_MOUSE,
        "Mouse test start. Event is (" SEC_PLD(%{public}f) "," SEC_PLD(%{public}f) "), "
        "button: %{public}d, action: %{public}d", SEC_PARAM(event.x), SEC_PARAM(event.y),
        event.button, event.action);
    CHECK_NULL_VOID(frameNode);
    const NG::PointF point { event.x, event.y };
    TouchTestResult testResult;

    touchRestrict.sensitiveInputHitNode.Reset();
    if (AceApplicationInfo::GetInstance().GreatOrEqualTargetAPIVersion(PlatformVersion::VERSION_TWELVE)) {
        if (event.pullAction == MouseAction::PULL_MOVE) {
            UpdateHoverNode(event, testResult);
            LogPrintMouseTest();
            return;
        } else if ((event.action == MouseAction::MOVE && event.button != MouseButton::NONE_BUTTON)) {
            testResult = mouseTestResults_[event.GetPointerId(event.id)];
        } else {
            ResponseLinkResult responseLinkResult;
            if (event.action != MouseAction::MOVE && event.button == MouseButton::LEFT_BUTTON) {
                touchRestrict.touchEvent.isMouseTouchTest = true;
            }
            frameNode->TouchTest(
                point, point, point, touchRestrict, testResult, event.GetPointerId(event.id), responseLinkResult);
            if (event.action == MouseAction::PRESS && event.button == MouseButton::LEFT_BUTTON &&
                coastingAxisEventGenerator_) {
                coastingAxisEventGenerator_->NotifyTouchTestResult(testResult, point);
            }
            SetResponseLinkRecognizers(testResult, responseLinkResult, event.passThrough);
            mouseTestResults_[event.GetPointerId(event.id)] = testResult;
        }
    } else {
        ResponseLinkResult responseLinkResult;
        if (event.action != MouseAction::MOVE && event.button == MouseButton::LEFT_BUTTON) {
            touchRestrict.touchEvent.isMouseTouchTest = true;
        }
        frameNode->TouchTest(
            point, point, point, touchRestrict, testResult, event.GetPointerId(event.id), responseLinkResult);
        SetResponseLinkRecognizers(testResult, responseLinkResult, event.passThrough);
    }
    UpdateHoverNode(event, testResult);
    if (auto hit = touchRestrict.sensitiveInputHitNode.Upgrade()) {
        mouseInputHitNodes_[event.id] = hit;
    } else if (event.action != MouseAction::MOVE || event.button == MouseButton::NONE_BUTTON ||
        !AceApplicationInfo::GetInstance().GreatOrEqualTargetAPIVersion(PlatformVersion::VERSION_TWELVE)) {
        mouseInputHitNodes_.erase(event.id);
    }
    LogPrintMouseTest();
}

void EventManager::UpdateAccessibilityHoverNode(const TouchEvent& event, const TouchTestResult& testResult)
{
    HoverTestResult hoverTestResult;
    for (const auto& result : testResult) {
        auto hoverResult = AceType::DynamicCast<HoverEventTarget>(result);
        if (hoverResult && hoverResult->IsAccessibilityHoverTarget()) {
            hoverTestResult.emplace_back(hoverResult);
        }
    }
    if (event.type == TouchType::HOVER_EXIT) {
        TAG_LOGI(AceLogTag::ACE_ACCESSIBILITY, "Exit hover by HOVER_EXIT event.");
        lastAccessibilityHoverResults_ = std::move(curAccessibilityHoverResults_);
        curAccessibilityHoverResults_.clear();
    } else if (event.type == TouchType::HOVER_CANCEL) {
        TAG_LOGI(AceLogTag::ACE_ACCESSIBILITY, "Cancel hover by HOVER_CANCEL event.");
        lastAccessibilityHoverResults_ = std::move(curAccessibilityHoverResults_);
        curAccessibilityHoverResults_.clear();
    } else if (event.type == TouchType::HOVER_ENTER) {
        TAG_LOGI(AceLogTag::ACE_ACCESSIBILITY, "Enter hover by HOVER_ENTER event.");
        lastAccessibilityHoverResults_.clear();
        curAccessibilityHoverResults_ = std::move(hoverTestResult);
    } else {
        lastAccessibilityHoverResults_ = std::move(curAccessibilityHoverResults_);
        curAccessibilityHoverResults_ = std::move(hoverTestResult);
    }
}

void EventManager::UpdateHoverNode(const MouseEvent& event, const TouchTestResult& testResult)
{
    currMouseTestResultsMap_[event.id].clear();
    currMouseTestResultsMap_.erase(event.id);
    HoverTestResult hoverTestResult;
    WeakPtr<NG::FrameNode> hoverNode = nullptr;
    for (const auto& result : testResult) {
        auto mouseResult = AceType::DynamicCast<MouseEventTarget>(result);
        if (mouseResult) {
            currMouseTestResultsMap_[event.id].emplace_back(mouseResult);
        }
        auto hoverResult = AceType::DynamicCast<HoverEventTarget>(result);
        if (hoverResult && hoverResult->IsHoverTarget()) {
            hoverTestResult.emplace_back(hoverResult);
        }
        if (!hoverNode.Upgrade()) {
            auto hoverEffectResult = AceType::DynamicCast<HoverEffectTarget>(result);
            if (hoverEffectResult) {
                hoverNode = hoverEffectResult->GetHoverNode();
            }
        }
    }
    int32_t eventIdentity = event.GetEventIdentity();
    if (event.action == MouseAction::WINDOW_LEAVE) {
        TAG_LOGD(AceLogTag::ACE_MOUSE, "LW.");
        lastHoverTestResultsMap_[eventIdentity] = std::move(currHoverTestResultsMap_[eventIdentity]);
        currHoverTestResultsMap_[eventIdentity].clear();
        currHoverTestResultsMap_.erase(eventIdentity);
    } else if (event.action == MouseAction::WINDOW_ENTER) {
        TAG_LOGD(AceLogTag::ACE_MOUSE, "EW.");
        lastHoverTestResultsMap_[eventIdentity].clear();
        currHoverTestResultsMap_[eventIdentity] = std::move(hoverTestResult);
    } else {
        lastHoverTestResultsMap_[eventIdentity] = std::move(currHoverTestResultsMap_[eventIdentity]);
        currHoverTestResultsMap_[eventIdentity] = std::move(hoverTestResult);
    }
    lastHoverNode_ = currHoverNode_;
    currHoverNode_ = hoverNode;
    auto item = currMouseTestResultsMap_.find(event.id);
    passThroughResult_ = (item != currMouseTestResultsMap_.end() && !item->second.empty());
}

bool EventManager::DispatchMouseEventNG(const MouseEvent& event)
{
    const static std::set<MouseAction> validAction = {
        MouseAction::PRESS,
        MouseAction::RELEASE,
        MouseAction::MOVE,
        MouseAction::WINDOW_ENTER,
        MouseAction::WINDOW_LEAVE,
        MouseAction::CANCEL
    };
    if (validAction.find(event.action) == validAction.end()) {
        return false;
    }
    ACE_SCOPED_TRACE("DispatchMouseEventNG type:%d button:%d", static_cast<int32_t>(event.action),
        static_cast<int32_t>(event.button));
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
    NG::Reporter::GetInstance().HandleInputEventInspectorReporting(event);
#endif
    lastMouseEvent_ = event;
    if (AceApplicationInfo::GetInstance().GreatOrEqualTargetAPIVersion(PlatformVersion::VERSION_THIRTEEN)) {
        return DispatchMouseEventInGreatOrEqualAPI13(event);
    }
    return DispatchMouseEventInLessAPI13(event);
}

bool EventManager::PrepareAgentMousePressGate(const MouseEvent& event, const PressMouseInfo& key)
{
    auto existing = agentMouseStates_.find(key);
    if (existing == agentMouseStates_.end() || !MatchesAgentGestureContext(*existing->second, event)) {
        PrepareAgentMousePress(event);
    }
    auto stIt = agentMouseStates_.find(key);
    if (stIt == agentMouseStates_.end() || !MatchesAgentGestureContext(*stIt->second, event)) {
        return true;
    }
    auto hit = mouseInputHitNodes_.find(event.id);
    auto node = hit != mouseInputHitNodes_.end() ? hit->second.Upgrade() : nullptr;
    return TryDeliverAgentNode(*stIt->second, node);
}

bool EventManager::FinishAgentMouseGesture(const MouseEvent& event, const PressMouseInfo& key)
{
    bool hasMatchingState = false;
    for (auto it = agentMouseStates_.begin(); it != agentMouseStates_.end();) {
        const bool sameButton = event.button == MouseButton::NONE_BUTTON || it->first.mouseButton == event.button;
        if (it->first.id != event.id || !sameButton) {
            ++it;
            continue;
        }
        hasMatchingState = true;
        it->second->mouseEnded = true;
        if (!it->second->derivedTouchSeen || it->second->touchEnded) {
            it = agentMouseStates_.erase(it);
        } else {
            ++it;
        }
        if (event.button != MouseButton::NONE_BUTTON) {
            break;
        }
    }
    if (event.button == MouseButton::NONE_BUTTON) {
        for (auto it = pressMouseTestResultsMap_.begin(); it != pressMouseTestResultsMap_.end();) {
            it = it->first.id == event.id ? pressMouseTestResultsMap_.erase(it) : std::next(it);
        }
    } else if (hasMatchingState) {
        pressMouseTestResultsMap_.erase(key);
    }
    const bool hasOtherButton = std::any_of(agentMouseStates_.begin(), agentMouseStates_.end(),
        [&event](const auto& item) { return item.first.id == event.id; });
    if (!hasOtherButton) {
        mouseInputHitNodes_.erase(event.id);
    }
    return hasMatchingState;
}

bool EventManager::DispatchMouseEventInGreatOrEqualAPI13(const MouseEvent& sourceEvent)
{
    auto event = sourceEvent;
    if (!event.isAgent && (event.action == MouseAction::RELEASE || event.action == MouseAction::CANCEL)) {
        auto state = agentMouseStates_.find({ event.id, event.button });
        if (state == agentMouseStates_.end() && event.button == MouseButton::NONE_BUTTON) {
            state = std::find_if(agentMouseStates_.begin(), agentMouseStates_.end(),
                [&event](const auto& item) { return item.first.id == event.id; });
        }
        if (state != agentMouseStates_.end()) {
            RestoreAgentGestureIdentity(event, *state->second);
        }
    }
    const bool agentControlled = IsAgentMouseInScope(event);
    if (agentControlled) {
        ResetAgentDenyStates(agentMouseStates_, event);
    }
    MouseTestResult handledResults;
    bool isStopPropagation = false;
    PressMouseInfo key{ event.id, event.button };
    bool deniedPress = false;
    if (event.action == MouseAction::PRESS && agentControlled) {
        deniedPress = !PrepareAgentMousePressGate(event, key);
    }
    auto hit = mouseInputHitNodes_.find(event.id);
    NotifyAgentInputAttempt(event, hit != mouseInputHitNodes_.end() ? hit->second.Upgrade() : nullptr);
    if (deniedPress) {
        return true;
    }
    if (event.button != MouseButton::NONE_BUTTON) {
        if (auto mouseTargetIter = pressMouseTestResultsMap_.find(key);
            mouseTargetIter != pressMouseTestResultsMap_.end()) {
            DispatchMouseEventToPressResults(event, mouseTargetIter->second, handledResults, isStopPropagation);
        }
        if (event.action == MouseAction::PRESS) {
            pressMouseTestResultsMap_[key] = currMouseTestResultsMap_[event.id];
        }
    }
    auto result = DispatchMouseEventToCurResults(event, handledResults, isStopPropagation);
    if (event.action == MouseAction::RELEASE || event.action == MouseAction::CANCEL) {
        FinishAgentMouseGesture(event, key);
        DoSingleMouseActionRelease(key);
    }
    return result || (agentControlled && isStopPropagation);
}

void EventManager::PrepareAgentMousePress(const MouseEvent& event)
{
    if (!IsAgentMouseInScope(event) || event.action != MouseAction::PRESS) {
        return;
    }
    PressMouseInfo key { event.id, event.button };
    auto existing = agentMouseStates_.find(key);
    if (existing != agentMouseStates_.end()) {
        if (MatchesAgentGestureContext(*existing->second, event) && !existing->second->touchEnded) {
            auto hit = mouseInputHitNodes_.find(event.id);
            auto hitNode = hit != mouseInputHitNodes_.end() ? hit->second.Upgrade() : nullptr;
            FreezeAgentTargets(currMouseTestResultsMap_[event.id], *existing->second, hitNode);
            auto fullIt = mouseTestResults_.find(event.GetPointerId(event.id));
            if (fullIt != mouseTestResults_.end()) {
                FreezeAgentTargets(fullIt->second, *existing->second);
            }
            return;
        }
        existing->second->mouseEnded = true;
        existing->second->touchEnded = true;
        agentMouseStates_.erase(existing);
        pressMouseTestResultsMap_.erase(key);
    }
    agentMouseStates_[key] = std::make_shared<NG::AgentGestureState>();
    auto& st = *agentMouseStates_[key];
    st.hasSession = event.hasSafSessionId;
    st.sessionId = event.safSessionId;
    st.agentWindowId = event.agentWindowId;
    st.callingUid = event.callingUid;
    st.instanceId = instanceId_;
    auto hit = mouseInputHitNodes_.find(event.id);
    auto hitNode = hit != mouseInputHitNodes_.end() ? hit->second.Upgrade() : nullptr;
    FreezeAgentTargets(currMouseTestResultsMap_[event.id], st, hitNode);
    auto fullIt = mouseTestResults_.find(event.GetPointerId(event.id));
    if (fullIt != mouseTestResults_.end()) {
        FreezeAgentTargets(fullIt->second, st);
    }
}

bool EventManager::IsAgentMouseInScope(const MouseEvent& event) const
{
    if (!event.isAgent || event.isStylusMouseMode ||
        !IsAgentControlSourceTool(event.sourceTool)) {
        return false;
    }
    if (event.action == MouseAction::PRESS) {
        return event.button == MouseButton::LEFT_BUTTON || event.button == MouseButton::RIGHT_BUTTON;
    }
    if (event.action != MouseAction::MOVE && event.action != MouseAction::RELEASE &&
        event.action != MouseAction::CANCEL) {
        return false;
    }
    return std::any_of(agentMouseStates_.begin(), agentMouseStates_.end(), [&event](const auto& item) {
        if (item.first.id != event.id) {
            return false;
        }
        if (event.action == MouseAction::RELEASE) {
            return event.button == MouseButton::NONE_BUTTON || item.first.mouseButton == event.button;
        }
        return event.button == MouseButton::NONE_BUTTON || item.first.mouseButton == event.button;
    });
}

bool EventManager::IsAgentMouseAllowed(const MouseEvent& event, const RefPtr<NG::FrameNode>& node)
{
    if (!event.isAgent || event.isStylusMouseMode || !IsAgentControlSourceTool(event.sourceTool)) {
        return true;
    }
    const bool inScope = IsAgentMouseInScope(event);
    if (!inScope && event.action != MouseAction::RELEASE && event.action != MouseAction::CANCEL) {
        return true;
    }
    if (event.button != MouseButton::NONE_BUTTON && event.button != MouseButton::LEFT_BUTTON &&
        event.button != MouseButton::RIGHT_BUTTON) {
        return true;
    }
    CHECK_NULL_RETURN(node, true);
    if (event.button == MouseButton::NONE_BUTTON) {
        bool matched = false;
        bool allowed = true;
        for (auto& item : agentMouseStates_) {
            if (item.first.id != event.id) {
                continue;
            }
            matched = true;
            allowed = TryDeliverAgentNode(*item.second, node) && allowed;
        }
        return matched ? allowed : event.action != MouseAction::RELEASE && event.action != MouseAction::CANCEL;
    }
    PressMouseInfo key { event.id, event.button };
    auto stIt = agentMouseStates_.find(key);
    if (stIt == agentMouseStates_.end()) {
        return event.action != MouseAction::RELEASE && event.action != MouseAction::CANCEL;
    }
    auto& st = *stIt->second;
    return TryDeliverAgentNode(st, node);
}

bool EventManager::DispatchMouseEventInLessAPI13(const MouseEvent& sourceEvent)
{
    auto event = sourceEvent;
    if (!event.isAgent && (event.action == MouseAction::RELEASE || event.action == MouseAction::CANCEL)) {
        auto state = agentMouseStates_.find({ event.id, event.button });
        if (state == agentMouseStates_.end() && event.button == MouseButton::NONE_BUTTON) {
            state = std::find_if(agentMouseStates_.begin(), agentMouseStates_.end(),
                [&event](const auto& item) { return item.first.id == event.id; });
        }
        if (state != agentMouseStates_.end()) {
            RestoreAgentGestureIdentity(event, *state->second);
        }
    }
    const bool agentControlled = IsAgentMouseInScope(event);
    if (agentControlled) {
        ResetAgentDenyStates(agentMouseStates_, event);
    }
    MouseTestResult handledResults;
    bool isStopPropagation = false;
    PressMouseInfo key{ event.id, event.button };
    bool deniedPress = false;
    if (event.action == MouseAction::PRESS && agentControlled) {
        deniedPress = !PrepareAgentMousePressGate(event, key);
    }
    auto hit = mouseInputHitNodes_.find(event.id);
    NotifyAgentInputAttempt(event, hit != mouseInputHitNodes_.end() ? hit->second.Upgrade() : nullptr);
    if (deniedPress) {
        return true;
    }
    if (event.button == MouseButton::LEFT_BUTTON) {
        DispatchMouseEventToPressResults(event, pressMouseTestResults_, handledResults, isStopPropagation);
        if (event.action == MouseAction::PRESS) {
            pressMouseTestResults_ = currMouseTestResultsMap_[event.id];
        }
    }
    auto result = DispatchMouseEventToCurResultsInLessAPI13(event, handledResults, isStopPropagation);
    if (event.action == MouseAction::RELEASE || event.action == MouseAction::CANCEL) {
        FinishAgentMouseGesture(event, key);
    }
    if (event.action == MouseAction::RELEASE || (agentControlled && event.action == MouseAction::CANCEL)) {
        pressMouseTestResults_.clear();
    }
    return result || (agentControlled && isStopPropagation);
}

void EventManager::DispatchMouseEventToPressResults(const MouseEvent& event, const MouseTestResult& targetResults,
    MouseTestResult& handledResults, bool& isStopPropagation)
{
    auto targetPressResults = targetResults;
    for (const auto& mouseTarget : targetPressResults) {
        if (!mouseTarget) {
            continue;
        }
        auto node = mouseTarget->GetAttachedNode().Upgrade();
        if (!IsAgentMouseAllowed(event, node)) {
            isStopPropagation = true;
            return;
        }
        handledResults.emplace_back(mouseTarget);
        if (mouseTarget->HandleMouseEvent(event)) {
            isStopPropagation = true;
            break;
        }
    }
}

bool EventManager::DispatchMouseEventToCurResults(
    const MouseEvent& event, const MouseTestResult& handledResults, bool& isStopPropagation)
{
    auto currMouseTestResults = currMouseTestResultsMap_[event.id];
    for (const auto& mouseTarget : currMouseTestResults) {
        if (!mouseTarget) {
            continue;
        }
        if (!isStopPropagation) {
            // if pressMouseTestResults doesn't have any isStopPropagation, use default handledResults.
            if (std::find(handledResults.begin(), handledResults.end(), mouseTarget) != handledResults.end()) {
                continue;
            }
            auto node = mouseTarget->GetAttachedNode().Upgrade();
            if (!IsAgentMouseAllowed(event, node) ||
                mouseTarget->HandleMouseEvent(event)) {
                isStopPropagation = true;
                return true;
            }
            continue;
        }
        PressMouseInfo key{event.id, event.button};
        auto mouseTargetIter = pressMouseTestResultsMap_.find(key);
        if ((mouseTargetIter != pressMouseTestResultsMap_.end() &&
            std::find(mouseTargetIter->second.begin(), mouseTargetIter->second.end(), mouseTarget) ==
            mouseTargetIter->second.end()) || mouseTargetIter == pressMouseTestResultsMap_.end()) {
            // if pressMouseTestResults has isStopPropagation, use pressMouseTestResults as handledResults.
            auto node = mouseTarget->GetAttachedNode().Upgrade();
            if (!IsAgentMouseAllowed(event, node) ||
                mouseTarget->HandleMouseEvent(event)) {
                isStopPropagation = true;
                return true;
            }
        }
    }
    return false;
}

bool EventManager::DispatchMouseEventToCurResultsInLessAPI13(
    const MouseEvent& event, const MouseTestResult& handledResults, bool isStopPropagation)
{
    auto currMouseTestResults = currMouseTestResultsMap_[event.id];
    for (const auto& mouseTarget : currMouseTestResults) {
        if (!mouseTarget) {
            continue;
        }
        if (!isStopPropagation) {
            // if pressMouseTestResults doesn't have any isStopPropagation, use default handledResults.
            if (std::find(handledResults.begin(), handledResults.end(), mouseTarget) != handledResults.end()) {
                continue;
            }
            auto node = mouseTarget->GetAttachedNode().Upgrade();
            if (!IsAgentMouseAllowed(event, node) ||
                mouseTarget->HandleMouseEvent(event)) {
                return true;
            }
            continue;
        }
        if (std::find(pressMouseTestResults_.begin(), pressMouseTestResults_.end(), mouseTarget) ==
            pressMouseTestResults_.end()) {
            // if pressMouseTestResults has isStopPropagation, use pressMouseTestResults as handledResults.
            auto node = mouseTarget->GetAttachedNode().Upgrade();
            if (!IsAgentMouseAllowed(event, node) ||
                mouseTarget->HandleMouseEvent(event)) {
                return true;
            }
        }
    }
    return false;
}

void EventManager::DoMouseActionRelease()
{
    pressMouseTestResults_.clear();
    agentMouseStates_.clear();
    mouseInputHitNodes_.clear();
}

void EventManager::DoSingleMouseActionRelease(const PressMouseInfo& pressMouseInfo)
{
    pressMouseTestResultsMap_.erase(pressMouseInfo);
    const bool hasOtherButton = std::any_of(agentMouseStates_.begin(), agentMouseStates_.end(),
        [&pressMouseInfo](const auto& item) { return item.first.id == pressMouseInfo.id; });
    if (!hasOtherButton) {
        mouseInputHitNodes_.erase(pressMouseInfo.id);
    }
}

void HandleMouseHoverAnimation(const MouseAction& action,
    const RefPtr<NG::FrameNode>& hoverNodeCur, const RefPtr<NG::FrameNode>& hoverNodePre)
{
    if (action == MouseAction::WINDOW_ENTER) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateHoverEffect(true);
        }
        return;
    } else if (action == MouseAction::WINDOW_LEAVE) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateHoverEffect(false);
        }
        if (hoverNodePre) {
            hoverNodePre->AnimateHoverEffect(false);
        }
        return;
    }

    if (hoverNodeCur != hoverNodePre) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateHoverEffect(true);
        }
        if (hoverNodePre) {
            hoverNodePre->AnimateHoverEffect(false);
        }
    }
}

void EventManager::DispatchMouseHoverAnimationNG(const MouseEvent& event, bool isMockEvent)
{
    auto hoverNodeCur = currHoverNode_.Upgrade();
    auto hoverNodePre = lastHoverNode_.Upgrade();
    if (isMockEvent) {
        HandleMouseHoverAnimation(event.action, hoverNodeCur, hoverNodePre);
        return;
    }
    if (event.action == MouseAction::PRESS) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateHoverEffect(false);
        }
    } else if (event.action == MouseAction::RELEASE) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateHoverEffect(true);
        }
    } else if (event.button == MouseButton::NONE_BUTTON &&
        (event.action == MouseAction::MOVE || event.action == MouseAction::CANCEL)) {
        HandleMouseHoverAnimation(event.action, hoverNodeCur, hoverNodePre);
    } else if (event.action == MouseAction::WINDOW_ENTER) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateHoverEffect(true);
        }
    } else if (event.action == MouseAction::WINDOW_LEAVE) {
        if (hoverNodeCur) {
            hoverNodeCur->AnimateHoverEffect(false);
        }
        if (hoverNodePre) {
            hoverNodePre->AnimateHoverEffect(false);
        }
    }
}

bool EventManager::DispatchMouseHoverEventNG(const MouseEvent& event)
{
    HoverTestResult lastHoverTestResults;
    HoverTestResult currHoverTestResults;
    if (auto it = lastHoverTestResultsMap_.find(event.GetEventIdentity()); it != lastHoverTestResultsMap_.end()) {
        lastHoverTestResults = it->second;
    }
    if (auto it = currHoverTestResultsMap_.find(event.GetEventIdentity()); it != currHoverTestResultsMap_.end()) {
        currHoverTestResults = it->second;
    }
    auto lastHoverEndNode = lastHoverTestResults.begin();
    auto currHoverEndNode = currHoverTestResults.begin();
    RefPtr<HoverEventTarget> lastHoverEndNodeTarget;
    uint32_t iterCountLast = 0;
    uint32_t iterCountCurr = 0;
    for (const auto& hoverResult : lastHoverTestResults) {
        // get valid part of previous hover nodes while it's not in current hover nodes. Those nodes exit hover
        // there may have some nodes in currHoverTestResults  but intercepted
        iterCountLast++;
        if (lastHoverEndNode != currHoverTestResults.end()) {
            lastHoverEndNode++;
        }
        if (std::find(currHoverTestResults.begin(), currHoverTestResults.end(), hoverResult) ==
            currHoverTestResults.end()) {
            if (!hoverResult->GetLastHoverState().has_value()) {
                TAG_LOGI(AceLogTag::ACE_MOUSE, "onHover-false trigger abnormal firstly");
            }
            hoverResult->HandleHoverEvent(false, event);
        }
        if ((iterCountLast >= lastHoverDispatchLength_) && (lastHoverDispatchLength_ != 0)) {
            lastHoverEndNodeTarget = hoverResult;
            break;
        }
    }
    lastHoverDispatchLength_ = 0;
    for (const auto& hoverResult : currHoverTestResults) {
        // get valid part of current hover nodes while it's not in previous hover nodes. Those nodes are new hover
        // the valid part stops at first interception
        iterCountCurr++;
        if (currHoverEndNode != currHoverTestResults.end()) {
            currHoverEndNode++;
        }
        if (std::find(lastHoverTestResults.begin(), lastHoverEndNode, hoverResult) == lastHoverEndNode) {
            if (!hoverResult->HandleHoverEvent(true, event)) {
                lastHoverDispatchLength_ = iterCountCurr;
                break;
            }
        }
        if (hoverResult == lastHoverEndNodeTarget) {
            lastHoverDispatchLength_ = iterCountCurr;
            break;
        }
    }
    for (auto hoverResultIt = lastHoverTestResults.begin(); hoverResultIt != lastHoverEndNode; ++hoverResultIt) {
        // there may have previous hover nodes in the invalid part of current hover nodes. Those nodes exit hover also
        if (std::find(currHoverEndNode, currHoverTestResults.end(), *hoverResultIt) != currHoverTestResults.end()) {
            if (!(*hoverResultIt)->GetLastHoverState().has_value()) {
                TAG_LOGI(AceLogTag::ACE_MOUSE, "onHover-false trigger abnormal secondly");
            }
            (*hoverResultIt)->HandleHoverEvent(false, event);
        }
    }
    return true;
}

void EventManager::DispatchAccessibilityHoverEventNG(const TouchEvent& event)
{
    auto lastHoverEndNode = lastAccessibilityHoverResults_.begin();
    auto currHoverEndNode = curAccessibilityHoverResults_.begin();
    RefPtr<HoverEventTarget> lastHoverEndNodeTarget;
    uint32_t iterCountLast = 0;
    uint32_t iterCountCurr = 0;
    for (const auto& hoverResult : lastAccessibilityHoverResults_) {
        // get valid part of previous hover nodes while it's not in current hover nodes. Those nodes exit hover
        // there may have some nodes in curAccessibilityHoverResults_ but intercepted
        iterCountLast++;
        if (lastHoverEndNode != curAccessibilityHoverResults_.end()) {
            lastHoverEndNode++;
        }
        if (std::find(curAccessibilityHoverResults_.begin(), curAccessibilityHoverResults_.end(), hoverResult) ==
            curAccessibilityHoverResults_.end()) {
            hoverResult->HandleAccessibilityHoverEvent(false, event);
        }
        if ((iterCountLast >= lastAccessibilityHoverDispatchLength_) && (lastAccessibilityHoverDispatchLength_ != 0)) {
            lastHoverEndNodeTarget = hoverResult;
            break;
        }
    }
    lastAccessibilityHoverDispatchLength_ = 0;
    for (const auto& hoverResult : curAccessibilityHoverResults_) {
        // get valid part of current hover nodes while it's not in previous hover nodes. Those nodes are new hover
        // the valid part stops at first interception
        iterCountCurr++;
        if (currHoverEndNode != curAccessibilityHoverResults_.end()) {
            currHoverEndNode++;
        }
        if (std::find(lastAccessibilityHoverResults_.begin(), lastHoverEndNode, hoverResult) == lastHoverEndNode) {
            hoverResult->HandleAccessibilityHoverEvent(true, event);
        }
        if (hoverResult == lastHoverEndNodeTarget) {
            lastAccessibilityHoverDispatchLength_ = iterCountCurr;
            break;
        }
    }
    for (auto hoverResultIt = lastAccessibilityHoverResults_.begin(); hoverResultIt != lastHoverEndNode;
         ++hoverResultIt) {
        // there may have previous hover nodes in the invalid part of current hover nodes. Those nodes exit hover also
        if (std::find(currHoverEndNode, curAccessibilityHoverResults_.end(), *hoverResultIt) !=
            curAccessibilityHoverResults_.end()) {
            (*hoverResultIt)->HandleAccessibilityHoverEvent(false, event);
        }
    }
}

void EventManager::AxisTest(const AxisEvent& event, const RefPtr<RenderNode>& renderNode)
{
    CHECK_NULL_VOID(renderNode);
    const Point point { event.x, event.y };
    WeakPtr<RenderNode> axisNode = nullptr;
    renderNode->AxisDetect(point, point, axisNode, event.GetDirection());
    axisNode_ = axisNode;
    TAG_LOGI(AceLogTag::ACE_INPUTTRACKING, "Current axis node is %{public}s", AceType::TypeName(axisNode_.Upgrade()));
}

bool EventManager::DispatchAxisEvent(const AxisEvent& event)
{
    auto responseNode = axisNode_.Upgrade();
    if (responseNode) {
        responseNode->HandleAxisEvent(event);
    }
    lastAxisEvent_ = event;
    return true;
}

void EventManager::AxisTest(const AxisEvent& event, const RefPtr<NG::FrameNode>& frameNode)
{
    CHECK_NULL_VOID(frameNode);
    const NG::PointF point { event.x, event.y };
    TouchRestrict touchRestrict { TouchRestrict::NONE };
    touchRestrict.sourceType = event.sourceType;
    touchRestrict.hitTestType = SourceType::MOUSE;
    touchRestrict.inputEventType = InputEventType::AXIS;
    touchRestrict.touchEvent = ConvertAxisEventToTouchEvent(event);
    touchRestrict.sourceTool = touchRestrict.touchEvent.sourceTool;
    frameNode->AxisTest(point, point, point, touchRestrict, axisTestResultsMap_[event.id]);
    auto item = axisTestResultsMap_.find(event.id);
    passThroughResult_ = (item != axisTestResultsMap_.end() && !item->second.empty());
}

bool EventManager::DispatchAxisEventNG(const AxisEvent& event)
{
    isNewRefereeMap_[event.id] = event.isNewReferee;
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
    NG::Reporter::GetInstance().HandleInputEventInspectorReporting(event);
#endif
    // when api >= 15, do not block this event.
    if (!AceApplicationInfo::GetInstance().GreatOrEqualTargetAPIVersion(PlatformVersion::VERSION_FIFTEEN)) {
        if (event.horizontalAxis == 0 && event.verticalAxis == 0 && event.pinchAxisScale == 0 &&
            !event.isRotationEvent) {
            axisTestResultsMap_[event.id].clear();
            axisTestResultsMap_.erase(event.id);
            return false;
        }
    }
    for (const auto& axisTarget : axisTestResultsMap_[event.id]) {
        if (axisTarget && axisTarget->HandleAxisEvent(event)) {
            axisTestResultsMap_[event.id].clear();
            axisTestResultsMap_.erase(event.id);
            return true;
        }
    }
    axisTestResultsMap_[event.id].clear();
    axisTestResultsMap_.erase(event.id);
    lastAxisEvent_ = event;
    return true;
}

bool EventManager::DispatchRotationEvent(
    const RotationEvent& event, const RefPtr<RenderNode>& renderNode, const RefPtr<RenderNode>& requestFocusNode)
{
    CHECK_NULL_RETURN(renderNode, false);
    if (requestFocusNode && renderNode->RotationMatchTest(requestFocusNode)) {
        return requestFocusNode->RotationTestForward(event);
    } else {
        return renderNode->RotationTest(event);
    }
}

void EventManager::ClearResults()
{
    FlushCursorStyleRequests();
    touchTestResults_.clear();
    postEventTouchTestResults_.clear();
    mouseTestResults_.clear();
    axisTouchTestResults_.clear();
    agentTouchStates_.clear();
    agentMouseStates_.clear();
    agentKeyStates_.clear();
    touchInputHitNodes_.clear();
    mouseInputHitNodes_.clear();
}

EventManager::EventManager()
    : rectCallbackListImpl_(std::make_unique<RectCallbackListImpl>())
{
    touchPadEventManager_ = std::make_unique<NG::TouchPadEventManager>();
    refereeNG_ = AceType::MakeRefPtr<NG::GestureReferee>();
    postEventRefereeNG_ = AceType::MakeRefPtr<NG::GestureReferee>();
    referee_ = AceType::MakeRefPtr<GestureReferee>();
    responseCtrl_ = AceType::MakeRefPtr<NG::ResponseCtrl>();
    mouseStyleManager_ = AceType::MakeRefPtr<MouseStyleManager>();
    inputMonitorManager_ = AceType::MakeRefPtr<InputEventMonitorManager>();
    InitCoastingAxisEventGenerator();

    auto callback = [weak = WeakClaim(this)](size_t touchId) -> bool {
        auto eventManager = weak.Upgrade();
        CHECK_NULL_RETURN(eventManager, false);
        auto refereeNG = eventManager->refereeNG_;
        CHECK_NULL_RETURN(refereeNG, false);
        return refereeNG->HasGestureAccepted(touchId);
    };
    referee_->SetQueryStateFunc(std::move(callback));

    auto cleanReferee = [weak = WeakClaim(this)](size_t touchId) -> void {
        auto eventManager = weak.Upgrade();
        CHECK_NULL_VOID(eventManager);
        auto referee = eventManager->referee_;
        CHECK_NULL_VOID(referee);
        auto gestureScope = referee->GetGestureScope();
        const auto iter = gestureScope.find(touchId);
        if (iter == gestureScope.end()) {
            return;
        }

        auto highRecognizers = iter->second.GetHighRecognizers();
        auto lowRecognizers = iter->second.GetLowRecognizers();
        auto parallelRecognizers = iter->second.GetParallelRecognizers();

        for (const auto& weak : highRecognizers) {
            auto gesture = weak.Upgrade();
            if (gesture) {
                gesture->OnRejected(touchId);
            }
        }

        for (const auto& weak : lowRecognizers) {
            auto gesture = weak.Upgrade();
            if (gesture) {
                gesture->OnRejected(touchId);
            }
        }

        for (const auto& weak : parallelRecognizers) {
            auto gesture = weak.Upgrade();
            if (gesture) {
                gesture->OnRejected(touchId);
            }
        }
    };
    refereeNG_->SetQueryStateFunc(std::move(cleanReferee));
}

EventManager::~EventManager() = default;

void EventManager::DispatchTouchPadEvent(const TouchPadEvent& event, const RefPtr<NG::FrameNode>& root)
{
    CHECK_NULL_VOID(touchPadEventManager_);
    touchPadEventManager_->Dispatch(event, root);
}

void EventManager::ClearTouchPadEvents()
{
    CHECK_NULL_VOID(touchPadEventManager_);
    touchPadEventManager_->Clear();
}

const RefPtr<NG::SmartGestureManager>& EventManager::GetOrCreateSmartGestureManager()
{
#ifdef SMART_GESTURE_SUPPORTED
    if (!smartGestureManager_) {
        auto container = Container::GetContainer(instanceId_);
        CHECK_NULL_RETURN(container, smartGestureManager_);
        auto pipeline = AceType::DynamicCast<NG::PipelineContext>(container->GetPipelineContext());
        CHECK_NULL_RETURN(pipeline, smartGestureManager_);
        smartGestureManager_ = AceType::MakeRefPtr<NG::SmartGestureManager>(WeakPtr<NG::PipelineContext>(pipeline));
    }
#endif
    return smartGestureManager_;
}

const RefPtr<NG::SmartGestureManager>& EventManager::GetSmartGestureManager() const
{
    return smartGestureManager_;
}

void EventManager::ClearSmartGestureSelected()
{
#ifdef SMART_GESTURE_SUPPORTED
    auto smartGestureManager = GetSmartGestureManager();
    if (smartGestureManager && smartGestureManager->GetSmartAutoInActive()) {
        smartGestureManager->ClearSelected();
    }
#endif
}

void EventManager::ResetSmartGestureManager()
{
    smartGestureManager_.Reset();
}

void EventManager::AddRectCallback(std::function<void(std::vector<Rect>&)>&& getRectCallback,
    std::function<void()>&& touchCallback, std::function<void()>&& mouseCallback)
{
    CHECK_NULL_VOID(rectCallbackListImpl_);
    rectCallbackListImpl_->callbacks.emplace_back(
        RectCallback(std::move(getRectCallback), std::move(touchCallback), std::move(mouseCallback)));
}

void EventManager::ClearRectCallbacks()
{
    CHECK_NULL_VOID(rectCallbackListImpl_);
    rectCallbackListImpl_->callbacks.clear();
}

void EventManager::DumpEvent(NG::EventTreeType type, bool hasJson)
{
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
    auto& eventTree = GetEventTreeRecord(type);
    if (hasJson) {
        std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
        std::unique_ptr<JsonValue> children = JsonUtil::Create(true);
        eventTree.Dump(children, 0);
        json->Put("DumpEvent", children);
        DumpLog::GetInstance().PrintJson(json->ToString());
    } else {
        std::list<std::pair<int32_t, std::string>> dumpList;
        eventTree.Dump(dumpList, 0, DUMP_START_NUMBER);
        for (auto& item : dumpList) {
            DumpLog::GetInstance().Print(item.first, item.second);
        }
    }
#endif
}

const RefPtr<NG::GestureDebugBoundaryManager>& EventManager::GetGestureDebugBoundaryManager()
{
#ifdef GESTURE_DEBUG_BOUNDARY_SUPPORTED
    if (!gestureDebugBoundaryManager_) {
        gestureDebugBoundaryManager_ = AceType::MakeRefPtr<NG::GestureDebugBoundaryManager>();
    }
#endif
    return gestureDebugBoundaryManager_;
}

void EventManager::AddGestureSnapshot(
    int32_t finger, int32_t depth, const RefPtr<TouchEventTarget>& target, NG::EventTreeType type)
{
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
    if (!target) {
        return;
    }
    RefPtr<GestureSnapshot> info = target->Dump();
    auto frameNode = target->GetAttachedNode().Upgrade();
    if (frameNode) {
        info->nodeId = frameNode->GetId();
    }
    info->depth = depth;
    if (info->type == "TouchEventActuator") {
        auto touchEventActuator = AceType::DynamicCast<NG::TouchEventActuator>(target);
        if (touchEventActuator) {
            std::stringstream oss;
            oss << "NeedProgation: " << std::to_string(touchEventActuator->IsNeedPropagation());
            info->customInfo = oss.str();
        }
    }
    auto& eventTree = GetEventTreeRecord(type);
    eventTree.AddGestureSnapshot(finger, std::move(info));

    // add child gesture if target is group
    auto group = AceType::DynamicCast<NG::RecognizerGroup>(target);
    if (group) {
        for (const auto& child : group->GetGroupRecognizer()) {
            AddGestureSnapshot(finger, depth + 1, child, type);
        }
    }
#endif
}

void EventManager::RecordSmartGestureExecution(NG::SmartGestureExecutionSnapshot&& snapshot)
{
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
    eventTree_.AddSmartGestureExecution(std::move(snapshot));
#endif
}

void EventManager::SetHittedFrameNode(const std::list<RefPtr<NG::NGGestureRecognizer>>& touchTestResults)
{
    if (touchTestResults.empty()) {
        return;
    }
    for (const auto& item : touchTestResults) {
        auto node = item->GetAttachedNode().Upgrade();
        if (node) {
            hittedFrameNode_.emplace(node);
        }
        auto group = AceType::DynamicCast<NG::RecognizerGroup>(item);
        if (group) {
            auto groupRecognizers = group->GetGroupRecognizer();
            SetHittedFrameNode(groupRecognizers);
        }
    }
}

void EventManager::CleanGestureEventHub()
{
    for (const auto& item : hittedFrameNode_) {
        auto frameNode = item.Upgrade();
        if (frameNode) {
            auto gestureEventHub = frameNode->GetOrCreateGestureEventHub();
            if (gestureEventHub) {
                gestureEventHub->CleanExternalRecognizers();
                gestureEventHub->CleanInnerRecognizer();
                gestureEventHub->CleanNodeRecognizer();
            }
        }
    }
    hittedFrameNode_.clear();
}

void EventManager::CheckAndLogLastReceivedTouchEventInfo(int32_t eventId, TouchType type)
{
    CheckAndLogLastReceivedEventInfo(
        eventId, type == TouchType::DOWN || type == TouchType::UP || type == TouchType::CANCEL);
}

void EventManager::CheckAndLogLastConsumedTouchEventInfo(int32_t eventId, TouchType type)
{
    CheckAndLogLastConsumedEventInfo(
        eventId, type == TouchType::DOWN || type == TouchType::UP || type == TouchType::CANCEL);
}

void EventManager::CheckAndLogLastReceivedMouseEventInfo(int32_t eventId, MouseAction action)
{
    CheckAndLogLastReceivedEventInfo(eventId, action == MouseAction::PRESS || action == MouseAction::RELEASE);
}

void EventManager::CheckAndLogLastConsumedMouseEventInfo(int32_t eventId, MouseAction action)
{
    CheckAndLogLastConsumedEventInfo(eventId, action == MouseAction::PRESS || action == MouseAction::RELEASE);
}

void EventManager::CheckAndLogLastReceivedAxisEventInfo(int32_t eventId, AxisAction action)
{
    CheckAndLogLastReceivedEventInfo(
        eventId, action == AxisAction::BEGIN || action == AxisAction::END || action == AxisAction::CANCEL);
}

void EventManager::CheckAndLogLastConsumedAxisEventInfo(int32_t eventId, AxisAction action)
{
    CheckAndLogLastConsumedEventInfo(
        eventId, action == AxisAction::BEGIN || action == AxisAction::END || action == AxisAction::CANCEL);
}

void EventManager::CheckAndLogLastReceivedEventInfo(int32_t eventId, bool logImmediately)
{
    if (logImmediately) {
        if (SystemProperties::GetDebugEnabled()) {
            TAG_LOGD_WITHOUT_INSTANCE(AceLogTag::ACE_INPUTKEYFLOW,
                "Received new event id=%{public}d in ace_container, lastEventInfo: id:%{public}d", eventId,
                lastReceivedEvent_.eventId);
        }
        return;
    }
    auto currentTime = GetSysTimestamp();
    auto lastLogTimeStamp = lastReceivedEvent_.lastLogTimeStamp;
    if (lastReceivedEvent_.lastLogTimeStamp != 0 &&
        (currentTime - lastReceivedEvent_.lastLogTimeStamp) > EVENT_CLEAR_DURATION * TRANSLATE_NS_TO_MS) {
        if (SystemProperties::GetDebugEnabled()) {
            TAG_LOGD_WITHOUT_INSTANCE(AceLogTag::ACE_INPUTKEYFLOW,
                "Received new event id=%{public}d has been more than a second since the last one event "
                "received "
                "in ace_container, lastEventInfo: id:%{public}d",
                eventId, lastReceivedEvent_.eventId);
        }
        lastLogTimeStamp = currentTime;
    }
    lastReceivedEvent_ = { eventId, lastLogTimeStamp };
}

void EventManager::CheckAndLogLastConsumedEventInfo(int32_t eventId, bool logImmediately)
{
    if (logImmediately) {
        TAG_LOGD(AceLogTag::ACE_INPUTTRACKING,
            "Consumed id:%{public}d, last id:%{public}d", eventId,
            lastConsumedEvent_.eventId);
        return;
    }
    auto currentTime = GetSysTimestamp();
    auto lastLogTimeStamp = lastConsumedEvent_.lastLogTimeStamp;
    if (lastConsumedEvent_.lastLogTimeStamp != 0 &&
        (currentTime - lastConsumedEvent_.lastLogTimeStamp) > EVENT_CLEAR_DURATION * TRANSLATE_NS_TO_MS) {
        TAG_LOGW(AceLogTag::ACE_INPUTTRACKING,
            "Consumed id:%{public}d more than 2 second, lastEvent id:%{public}d",
            eventId, lastConsumedEvent_.eventId);
        lastLogTimeStamp = currentTime;
    }
    lastConsumedEvent_ = { eventId, lastLogTimeStamp };
}

void EventManager::SetResponseLinkRecognizers(
    const TouchTestResult& result, const ResponseLinkResult& responseLinkRecognizers, bool isPostEvent)
{
    for (const auto& item : result) {
        if (isPostEvent) {
            item->SetIsPostEventResult(true);
        }
        auto group = AceType::DynamicCast<NG::RecognizerGroup>(item);
        if (group) {
            if (isPostEvent) {
                group->SetIsPostEventResultRecursively(true);
            }
            group->SetResponseLinkRecognizersRecursively(responseLinkRecognizers);
            continue;
        }
        auto recognizer = AceType::DynamicCast<NG::NGGestureRecognizer>(item);
        if (recognizer) {
            recognizer->SetResponseLinkRecognizers(responseLinkRecognizers);
        }
    }
}

void EventManager::FalsifyCancelEventAndDispatch(const TouchEvent& touchPoint, bool sendOnTouch)
{
    TouchEvent falsifyEvent = touchPoint;
    falsifyEvent.isFalsified = true;
    falsifyEvent.type = TouchType::CANCEL;
    falsifyEvent.sourceType = SourceType::TOUCH;
    falsifyEvent.sourceTool = lastTouchEvent_.sourceTool;
    falsifyEvent.isInterpolated = true;
    auto downFingerIds = downFingerIds_;
    for (const auto& iter : downFingerIds) {
        falsifyEvent.id = iter.first;
        falsifyEvent.pointers = lastTouchEvent_.pointers;
        if (touchPoint.id != iter.first) {
            falsifyEvent.history.clear();
        }
        falsifyEvent.originalId = iter.second;
        DispatchTouchEvent(falsifyEvent, sendOnTouch);
    }
}

template<typename T>
bool EventManager::CheckDifferentTargetDisplay(const std::vector<T>& historyEvents, const std::vector<T>& events)
{
    int32_t targetDisplayId = -1;
    for (auto iter = historyEvents.begin(); iter != historyEvents.end(); ++iter) {
        if (targetDisplayId != -1 && targetDisplayId != iter->GetTargetDisplayId()) {
            return false;
        }
        targetDisplayId = iter->GetTargetDisplayId();
    }
    for (auto iter = events.begin(); iter != events.end(); ++iter) {
        if (targetDisplayId != -1 && targetDisplayId != iter->GetTargetDisplayId()) {
            return false;
        }
        targetDisplayId = iter->GetTargetDisplayId();
    }
    return true;
}

bool EventManager::TryResampleTouchEvent(std::vector<TouchEvent>& history,
    const std::vector<TouchEvent>& current, uint64_t nanoTimeStamp, TouchEvent& resample)
{
    // Try it best to get a resample or a nearest sample.
    std::vector<TouchEvent> events(history);
    events.insert(events.end(), current.begin(), current.end());
    ResamplePoint slope;
    bool ret = CheckDifferentTargetDisplay({}, events) &&
        ResampleAlgo::GetResamplePointerEvent(events, nanoTimeStamp, resample, slope);
    if (ret) {
        resample.history = current;
        resample.isInterpolated = true;
        resample.inputXDeltaSlope = slope.inputXDeltaSlope;
        resample.inputYDeltaSlope = slope.inputYDeltaSlope;
    }

    // update history and store the last 2 samples.
    history.clear();
    auto historyBegin = (events.size() > 1) ? (events.end() - 2) : events.begin();
    history.assign(historyBegin, events.end());

    if (SystemProperties::GetDebugEnabled()) {
        TAG_LOGD(AceLogTag::ACE_UIEVENT, "Touch Interpolate" SEC_PLD(,
            " point is %{public}d, %{public}f, %{public}f, %{public}f, %{public}f, %{public}"
            PRIu64), SEC_PARAM(resample.id, resample.x, resample.y,
            resample.screenX, resample.screenY,
            static_cast<uint64_t>(resample.time.time_since_epoch().count())));
    }
    return ret;
}

bool EventManager::GetResampleTouchEvent(const std::vector<TouchEvent>& history,
    const std::vector<TouchEvent>& current, uint64_t nanoTimeStamp, TouchEvent& newTouchEvent)
{
    newTouchEvent = GetLatestPoint(current, nanoTimeStamp);
    if (!CheckDifferentTargetDisplay(history, current)) {
        TAG_LOGI(AceLogTag::ACE_UIEVENT, "TouchEvent not interpolate with different targetDisplayId.");
        return false;
    }
    auto newXy = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(history.begin(), history.end()),
        std::vector<PointerEvent>(current.begin(), current.end()), nanoTimeStamp, CoordinateType::NORMAL);
    auto newScreenXy = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(history.begin(), history.end()),
        std::vector<PointerEvent>(current.begin(), current.end()), nanoTimeStamp, CoordinateType::SCREEN);
    auto newGlobalDisplayXy = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(history.begin(), history.end()),
        std::vector<PointerEvent>(current.begin(), current.end()), nanoTimeStamp, CoordinateType::GLOBALDISPLAY);
    bool ret = false;
    if (newXy.x != 0 && newXy.y != 0) {
        newTouchEvent.x = newXy.x;
        newTouchEvent.y = newXy.y;
        newTouchEvent.screenX = newScreenXy.x;
        newTouchEvent.screenY = newScreenXy.y;
        newTouchEvent.globalDisplayX = newGlobalDisplayXy.x;
        newTouchEvent.globalDisplayY = newGlobalDisplayXy.y;
        std::chrono::nanoseconds nanoseconds(nanoTimeStamp);
        newTouchEvent.time = TimeStamp(nanoseconds);
        newTouchEvent.history = current;
        newTouchEvent.isInterpolated = true;
        newTouchEvent.inputXDeltaSlope = newXy.inputXDeltaSlope;
        newTouchEvent.inputYDeltaSlope = newXy.inputYDeltaSlope;
        ret = true;
    }
    if (SystemProperties::GetDebugEnabled()) {
        TAG_LOGD(AceLogTag::ACE_UIEVENT, "Touch Interpolate" SEC_PLD(,
            " point is %{public}d, %{public}f, %{public}f, %{public}f, %{public}f, %{public}"
            PRIu64), SEC_PARAM(newTouchEvent.id, newTouchEvent.x, newTouchEvent.y,
            newTouchEvent.screenX, newTouchEvent.screenY,
            static_cast<uint64_t>(newTouchEvent.time.time_since_epoch().count())));
    }
    return ret;
}

TouchEvent EventManager::GetLatestPoint(const std::vector<TouchEvent>& current, uint64_t nanoTimeStamp)
{
    TouchEvent result;
    uint64_t gap = UINT64_MAX;
    for (auto iter = current.begin(); iter != current.end(); iter++) {
        uint64_t timeStamp = static_cast<uint64_t>(iter->time.time_since_epoch().count());
        if (timeStamp == nanoTimeStamp) {
            result = *iter;
            return result;
        } else if (timeStamp > nanoTimeStamp) {
            if (timeStamp - nanoTimeStamp < gap) {
                gap = timeStamp - nanoTimeStamp;
                result = *iter;
            }
        } else {
            if (nanoTimeStamp - timeStamp < gap) {
                gap = nanoTimeStamp - timeStamp;
                result = *iter;
            }
        }
    }
    return result;
}

MouseEvent EventManager::GetResampleMouseEvent(
    const std::vector<MouseEvent>& history, const std::vector<MouseEvent>& current, uint64_t nanoTimeStamp)
{
    MouseEvent newMouseEvent = GetMouseLatestPoint(current, nanoTimeStamp);
    if (!CheckDifferentTargetDisplay(history, current)) {
        TAG_LOGI(AceLogTag::ACE_UIEVENT, "MouseEvent not interpolate with different targetDisplayId.");
        return newMouseEvent;
    }
    auto newXy = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(history.begin(), history.end()),
        std::vector<PointerEvent>(current.begin(), current.end()), nanoTimeStamp, CoordinateType::NORMAL);
    auto newScreenXy = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(history.begin(), history.end()),
        std::vector<PointerEvent>(current.begin(), current.end()), nanoTimeStamp, CoordinateType::SCREEN);
    auto newGlobalDisplayXy = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(history.begin(), history.end()),
        std::vector<PointerEvent>(current.begin(), current.end()), nanoTimeStamp, CoordinateType::GLOBALDISPLAY);
    if (newXy.x != 0 && newXy.y != 0) {
        newMouseEvent.x = newXy.x;
        newMouseEvent.y = newXy.y;
        newMouseEvent.screenX = newScreenXy.x;
        newMouseEvent.screenY = newScreenXy.y;
        newMouseEvent.globalDisplayX = newGlobalDisplayXy.x;
        newMouseEvent.globalDisplayY = newGlobalDisplayXy.y;
        std::chrono::nanoseconds nanoseconds(nanoTimeStamp);
        newMouseEvent.time = TimeStamp(nanoseconds);
        newMouseEvent.history = current;
    }
    if (SystemProperties::GetDebugEnabled()) {
        TAG_LOGD(AceLogTag::ACE_UIEVENT, SEC_PLD(,
            "Mouse Interpolate point is %{public}d, %{public}f, %{public}f, %{public}f, %{public}f, %{public}"
            PRIu64), SEC_PARAM(newMouseEvent.id, newMouseEvent.x, newMouseEvent.y,
            newMouseEvent.screenX, newMouseEvent.screenY,
            static_cast<uint64_t>(newMouseEvent.time.time_since_epoch().count())));
    }
    return newMouseEvent;
}

MouseEvent EventManager::GetMouseLatestPoint(const std::vector<MouseEvent>& current, uint64_t nanoTimeStamp)
{
    MouseEvent result;
    uint64_t gap = UINT64_MAX;
    for (auto iter = current.begin(); iter != current.end(); iter++) {
        uint64_t timeStamp = static_cast<uint64_t>(iter->time.time_since_epoch().count());
        if (timeStamp == nanoTimeStamp) {
            result = *iter;
            return result;
        } else if (timeStamp > nanoTimeStamp) {
            if (timeStamp - nanoTimeStamp < gap) {
                gap = timeStamp - nanoTimeStamp;
                result = *iter;
            }
        } else {
            if (nanoTimeStamp - timeStamp < gap) {
                gap = nanoTimeStamp - timeStamp;
                result = *iter;
            }
        }
    }
    return result;
}

DragPointerEvent EventManager::GetResamplePointerEvent(const std::vector<DragPointerEvent>& history,
    const std::vector<DragPointerEvent>& current, uint64_t nanoTimeStamp)
{
    DragPointerEvent newPointerEvent = GetPointerLatestPoint(current, nanoTimeStamp);
    if (!CheckDifferentTargetDisplay(history, current)) {
        TAG_LOGI(AceLogTag::ACE_UIEVENT, "DragPointerEvent not interpolate with different targetDisplayId.");
        return newPointerEvent;
    }
    auto newXy = ResampleAlgo::GetResampleCoord(std::vector<PointerEvent>(history.begin(), history.end()),
        std::vector<PointerEvent>(current.begin(), current.end()), nanoTimeStamp, CoordinateType::NORMAL);
    if (newXy.x != 0 && newXy.y != 0) {
        newPointerEvent.x = newXy.x;
        newPointerEvent.y = newXy.y;
        std::chrono::nanoseconds nanoseconds(nanoTimeStamp);
        newPointerEvent.time = TimeStamp(nanoseconds);
        newPointerEvent.history = current;
    }
    return newPointerEvent;
}

DragPointerEvent EventManager::GetPointerLatestPoint(const std::vector<DragPointerEvent>& current,
    uint64_t nanoTimeStamp)
{
    DragPointerEvent result;
    uint64_t gap = UINT64_MAX;
    for (auto iter = current.begin(); iter != current.end(); iter++) {
        uint64_t timeStamp = static_cast<uint64_t>(iter->time.time_since_epoch().count());
        if (timeStamp == nanoTimeStamp) {
            result = *iter;
            return result;
        } else if (timeStamp > nanoTimeStamp) {
            if (timeStamp - nanoTimeStamp < gap) {
                gap = timeStamp - nanoTimeStamp;
                result = *iter;
            }
        } else {
            if (nanoTimeStamp - timeStamp < gap) {
                gap = nanoTimeStamp - timeStamp;
                result = *iter;
            }
        }
    }
    return result;
}

void EventManager::FalsifyCancelEventAndDispatch(const AxisEvent& axisEvent, bool sendOnTouch)
{
    if (axisTouchTestResults_.empty()) {
        return;
    }
    AxisEvent falsifyEvent = axisEvent;
    falsifyEvent.action = AxisAction::CANCEL;
    falsifyEvent.id = static_cast<int32_t>(axisTouchTestResults_.begin()->first);
    falsifyEvent.pointerEvent = lastAxisEvent_.pointerEvent;
    falsifyEvent.isFalsifyCancel = true;
    DispatchTouchEvent(falsifyEvent, sendOnTouch);
}

void EventManager::FalsifyCancelEventWithDifferentDeviceId(
    const AxisEvent& axisEvent, int32_t deviceId, bool sendOnTouch)
{
    if (axisTouchTestResults_.empty()) {
        return;
    }
    AxisEvent falsifyEvent = axisEvent;
    falsifyEvent.action = AxisAction::CANCEL;
    falsifyEvent.deviceId = deviceId;
    falsifyEvent.id = static_cast<int32_t>(axisTouchTestResults_.begin()->first);
    DispatchTouchEvent(falsifyEvent, sendOnTouch);
    DispatchAxisEventNG(falsifyEvent);
}

bool EventManager::HandleAxisEventWithDifferentDeviceId(
    const AxisEvent& event, const RefPtr<NG::FrameNode>& frameNode)
{
    switch (event.action) {
        case AxisAction::BEGIN: {
            if (deviceIdChecker_.find(event.id) == deviceIdChecker_.end()) {
                deviceIdChecker_[event.id] = event.deviceId;
                return false;
            }
            if (deviceIdChecker_[event.id] != event.deviceId) {
                AxisTest(event, frameNode);
                FalsifyCancelEventWithDifferentDeviceId(event, deviceIdChecker_[event.id]);
                deviceIdChecker_[event.id] = event.deviceId;
                return false;
            }
            return false;
        }
        case AxisAction::UPDATE: {
            auto iter = deviceIdChecker_.find(event.id);
            if (iter == deviceIdChecker_.end()) {
                return true;
            }
            if (iter->second != event.deviceId) {
                return true;
            }
            return false;
        }
        case AxisAction::END:
        case AxisAction::CANCEL: {
            if (deviceIdChecker_.find(event.id) == deviceIdChecker_.end()) {
                return true;
            }
            if (deviceIdChecker_[event.id] != event.deviceId) {
                return true;
            }
            deviceIdChecker_.erase(event.id);
            return false;
        }
        default: {
            return false;
        }
    }
}

#if defined(SUPPORT_TOUCH_TARGET_TEST)

bool EventManager::TouchTargetHitTest(const TouchEvent& touchPoint, const RefPtr<NG::FrameNode>& frameNode,
    TouchRestrict& touchRestrict, const Offset& offset, float viewScale, bool needAppend, const std::string& target)
{
    CHECK_NULL_RETURN(frameNode, false);
    TouchTestResult hitTestResult;
    ResponseLinkResult responseLinkResult;
    const NG::PointF point { touchPoint.x, touchPoint.y };
    frameNode->TouchTest(point, point, point, touchRestrict, hitTestResult, touchPoint.id, responseLinkResult);
    for (const auto& entry : hitTestResult) {
        if (entry) {
            auto frameNodeInfo = entry->GetAttachedNode().Upgrade();
            if (frameNodeInfo && frameNodeInfo->GetTag().compare(target) == 0) {
                return true;
            }
        }
    }
    return false;
}
#endif

void EventManager::FalsifyHoverCancelEventAndDispatch(const TouchEvent& touchPoint)
{
    lastAccessibilityHoverResults_ = std::move(curAccessibilityHoverResults_);
    curAccessibilityHoverResults_.clear();
    TouchEvent falsifyEvent = touchPoint;
    falsifyEvent.isFalsified = true;
    falsifyEvent.type = TouchType::HOVER_CANCEL;
    DispatchAccessibilityHoverEventNG(falsifyEvent);
}

bool EventManager::OnNonPointerEvent(const NonPointerEvent& event)
{
    if (event.eventType == UIInputEventType::KEY) {
        const auto& keyEvent = static_cast<const KeyEvent&>(event);
        KeyEvent interceptEvent(keyEvent);
        if (inputMonitorManager_ && inputMonitorManager_->ProcessKeyEvent(interceptEvent)) {
            if (interceptEvent.isFalsifyCancel) {
                return OnKeyEvent(interceptEvent);
            }
            return true;
        }
        return OnKeyEvent(keyEvent);
    } else if (event.eventType == UIInputEventType::FOCUS_AXIS) {
        return OnFocusAxisEvent(static_cast<const NG::FocusAxisEvent&>(event));
    } else if (event.eventType == UIInputEventType::CROWN) {
        return OnCrownEvent(static_cast<const CrownEvent&>(event));
    } else if (event.eventType == UIInputEventType::TOUCHPAD_ACTIVE) {
        return OnTouchpadInteractionBegin();
    } else {
        return false;
    }
}

void EventManager::AddToMousePendingRecognizers(const WeakPtr<NG::NGGestureRecognizer>& recognizer)
{
    mousePendingRecognizers_.emplace_back(recognizer);
}

void EventManager::CheckMousePendingRecognizersState(const TouchEvent& event)
{
    if (!mousePendingRecognizers_.empty() && event.sourceType == SourceType::MOUSE) {
        for (const auto& item : mousePendingRecognizers_) {
            auto recognizer = item.Upgrade();
            bool isNotSameReferee = false;
            if (recognizer && recognizer->GetRefereeWithStrategy().Upgrade() &&
                recognizer->GetRefereeWithStrategy().Upgrade() !=
                postEventRefereeWithStrategyNG_[event.eventHandleId / EVENT_HANDLE]) {
                isNotSameReferee = true;
            }
            if (!recognizer || isNotSameReferee || (
                recognizer->GetRefereeState() != NG::RefereeState::PENDING &&
                recognizer->GetRefereeState() != NG::RefereeState::PENDING_BLOCKED)) {
                continue;
            }
            recognizer->CheckPendingRecognizerIsInAttachedNode(event);
        }
    }
    mousePendingRecognizers_.clear();
}

void EventManager::DumpEventWithCount(const std::vector<std::string>& params, NG::EventTreeType type, bool hasJson)
{
#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
    if (params.size() == MIN_PARAM_SIZE) {
        DumpEvent(type, hasJson);
        return;
    } else if (params.size() == DUMP_DOUBLE_NUMBER && hasJson) {
        DumpEvent(type, hasJson);
        return;
    } else if (params.size() >= COUNT_PARAM_SIZE) {
        if (params[1] != "-n") {
            DumpEvent(type, hasJson);
            return;
        }
        auto size = StringUtils::StringToInt(params[2]);
        if (size < MIN_DUMP_SIZE || size > MAX_DUMP_SIZE) {
            DumpEvent(type, hasJson);
            return;
        }
        auto& eventTree = GetEventTreeRecord(type);
        if (hasJson) {
            std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
            std::unique_ptr<JsonValue> children = JsonUtil::Create(true);
            eventTree.Dump(children, 0, MAX_DUMP_SIZE - size);
            json->Put("DumpEvent", children);
            DumpLog::GetInstance().PrintJson(json->ToString());
        } else {
            std::list<std::pair<int32_t, std::string>> dumpList;
            eventTree.Dump(dumpList, 0, MAX_DUMP_SIZE - size);
            for (auto& item : dumpList) {
                DumpLog::GetInstance().Print(item.first, item.second);
            }
        }
    }
#endif
}


#ifdef ENABLE_INSPECTOR_EVENT_REPORTING
void EventManager::DoDumpTouchInfo(bool hasJson)
{
    CHECK_RUN_ON(UI);
    if (hasJson) {
        std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
        std::unique_ptr<JsonValue> children = JsonUtil::Create(true);
        eventTouchInfo_.DumpAndClear(children);
        json->Put("DumpTouchInfo", children);
        DumpLog::GetInstance().PrintJson(json->ToString());
    } else {
        std::list<std::string> dumpList;
        eventTouchInfo_.DumpAndClear(dumpList);
        for (const auto& item : dumpList) {
            DumpLog::GetInstance().Print(item);
        }
    }
}

void EventManager::DumpTouchInfo(const std::vector<std::string>& params, bool hasJson)
{
    CHECK_RUN_ON(UI);
    if (params.size() >= DUMP_DOUBLE_NUMBER) {
        if (params[1] == "-b") {
            SetIsUseDumpTouchInfo(true);
            eventTouchInfo_.ClearDumpDeque();
            return;
        } else if (params[1] == "-d") {
            DoDumpTouchInfo(hasJson);
            return;
        } else if (params[1] == "-e") {
            SetIsUseDumpTouchInfo(false);
            eventTouchInfo_.ClearDumpDeque();
            return;
        } else if (params[1] == "-c") {
            DumpLog::GetInstance().Print(std::to_string(eventTouchInfo_.touchHistory_.size()));
            return;
        }
    }
}
#endif

TouchDelegateHdl EventManager::AddTouchDelegate(const int32_t touchId, const RefPtr<NG::TouchDelegate>& delegater)
{
    touchDelegatesMap_[touchId].emplace_back(delegater);
    TouchDelegatesIter iter = std::prev(touchDelegatesMap_[touchId].end());
    LOGD("AddTouchDelegate successful");
    TouchDelegateHdl handler(touchId, iter);
    return handler;
}

TouchDelegateHdl EventManager::UpdateTouchDelegate(const int32_t touchId, const RefPtr<NG::TouchDelegate>& delegater)
{
    if (touchDelegatesMap_.find(touchId) == touchDelegatesMap_.end() || touchDelegatesMap_[touchId].empty()) {
        touchDelegatesMap_[touchId].emplace_back(delegater);
    } else {
        LOGD("swap touchDelegatesMap %{public}d", touchId);
        touchDelegatesMap_[touchId].clear();
        touchDelegatesMap_[touchId].emplace_back(delegater);
    }
    TouchDelegatesIter iter = std::prev(touchDelegatesMap_[touchId].end());
    LOGD("UpdateTouchDelegate successful");
    TouchDelegateHdl handler(touchId, iter);
    return handler;
}

void EventManager::UnregisterTouchDelegate(int32_t touchId)
{
    auto iter = touchDelegatesMap_.find(touchId);
    if (iter == touchDelegatesMap_.end()) {
        return;
    }
    iter->second.clear();
    touchDelegatesMap_.erase(iter);
}

void EventManager::DelegateTouchEvent(const TouchEvent& touchEvent)
{
    if (touchEvent.id < 0) {
        return;
    }
    auto iter = touchDelegatesMap_.find(touchEvent.id);
    if (iter == touchDelegatesMap_.end()) {
        return;
    }
    TouchDelegates delegateVector = iter->second;
    for (auto item : delegateVector) {
        item->DelegateTouchEvent(touchEvent);
    }
}

bool EventManager::OnTouchpadInteractionBegin()
{
    CHECK_NULL_RETURN(coastingAxisEventGenerator_, true);
    coastingAxisEventGenerator_->NotifyStop();
    NotifyTouchpadInteraction();
    return true;
}

void EventManager::InitCoastingAxisEventGenerator()
{
    if (!coastingAxisEventGenerator_) {
        coastingAxisEventGenerator_ = AceType::MakeRefPtr<CoastingAxisEventGenerator>();
    }

    coastingAxisEventGenerator_->SetAxisToTouchConverter(
        [weak = WeakClaim(this)](const AxisEvent& event) -> TouchEvent {
            auto eventManager = weak.Upgrade();
            CHECK_NULL_RETURN(eventManager, {});
            return eventManager->ConvertAxisEventToTouchEvent(event);
        });
}

void EventManager::NotifyAxisEvent(const AxisEvent& event, const RefPtr<NG::FrameNode>& node) const
{
    CHECK_NULL_VOID(coastingAxisEventGenerator_);
    if (event.action == AxisAction::BEGIN) {
        coastingAxisEventGenerator_->NotifyStop();
    }
    CHECK_NULL_VOID(node);
    coastingAxisEventGenerator_->NotifyAxisEvent(event, node);
}

void EventManager::NotifyCoastingAxisEventStop() const
{
    CHECK_NULL_VOID(coastingAxisEventGenerator_);
    coastingAxisEventGenerator_->NotifyStop();
}

std::string EventManager::GetLastHitTestNodeInfosForTouch(bool isTopMost)
{
    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    std::unique_ptr<JsonValue> touch = JsonUtil::Create(true);
    std::unique_ptr<JsonValue> allInfos = JsonUtil::CreateArray(true);

    for (const auto& hitInfo : touchHitTestInfos_) {
        std::unique_ptr<JsonValue> item = JsonUtil::Create(true);
        std::unique_ptr<JsonValue> hitNodeInfos = JsonUtil::CreateArray(true);
        if (isTopMost) {
            std::unique_ptr<JsonValue> id = JsonUtil::Create(true);
            id->Put("id", hitInfo.second.hitNodeInfos.front().nodeId);
            hitNodeInfos->Put(id);
        } else {
            for (const auto& info: hitInfo.second.hitNodeInfos) {
                std::unique_ptr<JsonValue> id = JsonUtil::Create(true);
                id->Put("id", info.nodeId);
                id->Put("tag", info.tag.c_str());
                hitNodeInfos->Put(id);
            }
        }
        item->Put("pointerId", hitInfo.first);
        item->Put("positionX", hitInfo.second.positionX);
        item->Put("positionY", hitInfo.second.positionY);
        item->Put("timeStamp", static_cast<size_t>(hitInfo.second.timeStamp));
        item->Put("hitNodeInfos", hitNodeInfos);
        allInfos->Put(item);
    }
    touch->Put("tool", "finger");
    touch->Put("allInfos", allInfos);
    json->Put("touch", touch);

    return json->ToString();
}

void EventManager::AddHitTestInfoRecord(const RefPtr<NG::FrameNode>& frameNode)
{
    CHECK_NULL_VOID(frameNode);
    ACE_UINODE_TRACE(frameNode);
    CHECK_NULL_VOID(hitTestRecordInfo_);
    CHECK_NULL_VOID((*hitTestRecordInfo_).type == TouchType::DOWN && (*hitTestRecordInfo_).isRealTouch);
    auto fingerId = (*hitTestRecordInfo_).fingerId;
    auto iter = touchHitTestInfos_.find(fingerId);
    if (iter == touchHitTestInfos_.end()) {
        HitNodeInfos nodeInfos;
        nodeInfos.pointerId = fingerId;
        nodeInfos.positionX = (*hitTestRecordInfo_).screenX;
        nodeInfos.positionY = (*hitTestRecordInfo_).screenY;
        nodeInfos.timeStamp = static_cast<uint64_t>((*hitTestRecordInfo_).timeStamp.time_since_epoch().count());
        nodeInfos.hitNodeInfos = { { frameNode->GetId(), frameNode->GetTag() } };
        touchHitTestInfos_[fingerId] = nodeInfos;
    } else {
        NodeGeneralInfo nodeGeneralInfo = { frameNode->GetId(), frameNode->GetTag() };
        touchHitTestInfos_[fingerId].hitNodeInfos.emplace_back(nodeGeneralInfo);
    }
}

void EventManager::LogHitTestInfoRecord(const TouchEvent& touchPoint)
{
    CHECK_NULL_VOID(touchPoint.sourceTool == SourceTool::FINGER && !touchPoint.passThrough &&
        touchPoint.convertInfo.first == UIInputEventType::NONE && touchPoint.sourceType == SourceType::TOUCH);
    if (SystemProperties::GetDebugEnabled()) {
        // hilog oneline length limit is 1024
        constexpr size_t lengthLimit = 900;
        auto json = GetLastHitTestNodeInfosForTouch(false);
        if (json.length() <= lengthLimit) {
            TAG_LOGD(AceLogTag::ACE_UIEVENT, "LogHitTestInfoRecord fingerId:%{public}d json:%{public}s", touchPoint.id,
                json.c_str());
            return;
        }
        auto jsonChar = json.c_str();
        for (size_t i = 0; i < json.length(); i += lengthLimit) {
            TAG_LOGD(AceLogTag::ACE_UIEVENT,
                "LogHitTestInfoRecord fingerId:%{public}d .%{public}zu:json:[%{public}.*s]", touchPoint.id, i,
                (int)lengthLimit, jsonChar + i);
        }
    }
}

void EventManager::ClearHitTestInfoRecord(const TouchEvent& touchPoint)
{
    CHECK_NULL_VOID(static_cast<int32_t>(touchPoint.pointers.size()) == 1);
    CHECK_NULL_VOID(touchPoint.sourceTool == SourceTool::FINGER && !touchPoint.passThrough &&
        touchPoint.convertInfo.first == UIInputEventType::NONE && touchPoint.sourceType == SourceType::TOUCH);
    touchHitTestInfos_.clear();
}

void EventManager::RegisterHitTestFrameNodeListener(
    int32_t uniqueIdentify, std::function<void(const TouchEvent&)> callback)
{
    hitTestFrameNodeListener_[uniqueIdentify] = callback;
}

void EventManager::UnRegisterHitTestFrameNodeListener(int32_t uniqueIdentify)
{
    auto it = hitTestFrameNodeListener_.find(uniqueIdentify);
    if (it != hitTestFrameNodeListener_.end()) {
        hitTestFrameNodeListener_.erase(it);
    }
}

void EventManager::NotifyHitTestFrameNodeListener(const TouchEvent& touchEvent)
{
    if (hitTestFrameNodeListener_.empty()) {
        return;
    }
    auto iter = touchHitTestInfos_.find(touchEvent.id);
    if (iter == touchHitTestInfos_.end()) {
        return;
    }
    for (const auto& item : iter->second.hitNodeInfos) {
        auto nodeId = item.nodeId;
        auto hitIter = hitTestFrameNodeListener_.find(nodeId);
        if (hitIter != hitTestFrameNodeListener_.end() && hitIter->second) {
            hitIter->second(touchEvent);
        }
    }
}

void EventManager::AddTouchpadInteractionListenerInner(int32_t frameNodeId, NG::TouchpadInteractionListener&& listener)
{
    CHECK_NULL_VOID(listener.frameNode.Upgrade());
    CHECK_NULL_VOID(listener.callback);
    auto iter = touchpadInteractionListeners_.find(frameNodeId);
    if (iter == touchpadInteractionListeners_.end()) {
        touchpadInteractionListeners_.emplace(frameNodeId, std::move(listener));
    } else {
        iter->second = std::move(listener);
    }
}

void EventManager::UnregisterTouchpadInteractionListenerInner(int32_t frameNodeId)
{
    auto iter = touchpadInteractionListeners_.find(frameNodeId);
    if (iter == touchpadInteractionListeners_.end()) {
        return;
    }
    touchpadInteractionListeners_.erase(iter);
}

void EventManager::NotifyTouchpadInteraction()
{
    NG::PointF point(lastMouseEvent_.x, lastMouseEvent_.y);
    auto iter = touchpadInteractionListeners_.begin();
    while (iter != touchpadInteractionListeners_.end()) {
        if (!iter->second.frameNode.Upgrade()) {
            iter = touchpadInteractionListeners_.erase(iter);
            continue;
        }

        if (auto& callback = iter->second.callback) {
            callback(point);
            ++iter;
        } else {
            iter = touchpadInteractionListeners_.erase(iter);
            continue;
        }
    }
}

void EventManager::ProcessCommand(const std::string& command, std::function<void()> requestFrameCallback)
{
#ifdef RELAXED_INTERACTION_SUPPORT
    auto relaxedInteractionManager = GetOrCreateRelaxedInteractionManager();
    if (!relaxedInteractionManager) {
        TAG_LOGW(AceLogTag::ACE_UIEVENT, "RelaxedInteractionManager is null.");
        return;
    }
    auto result = relaxedInteractionManager->ProcessCommand(command);
    TAG_LOGD(AceLogTag::ACE_UIEVENT, "ProcessCommand result: %{public}d.", static_cast<int>(result));
    if (result == NG::ProcessResult::SUCCESS) {
        requestFrameCallback();
    }
#endif
}

NG::ProcessResult EventManager::ProcessCommand(const std::string& command, std::function<void()> requestFrameCallback,
    const std::function<void(NG::ExecutionState)>& completion)
{
#ifdef RELAXED_INTERACTION_SUPPORT
    auto relaxedInteractionManager = GetOrCreateRelaxedInteractionManager();
    if (!relaxedInteractionManager) {
        TAG_LOGW(AceLogTag::ACE_UIEVENT, "RelaxedInteractionManager is null.");
        return NG::ProcessResult::NO_VALID_CMD;
    }
    auto result = relaxedInteractionManager->ProcessCommand(command, completion, true);
    TAG_LOGD(AceLogTag::ACE_UIEVENT, "ProcessCommand result: %{public}d.", static_cast<int>(result));
    if (result == NG::ProcessResult::SUCCESS) {
        requestFrameCallback();
    }
    return result;
#else
    return NG::ProcessResult::NO_VALID_CMD;
#endif
}

void EventManager::ClearRelaxedInteraction(NG::ExecutionState reason)
{
#ifdef RELAXED_INTERACTION_SUPPORT
    if (relaxedInteractionManager_) {
        relaxedInteractionManager_->Clear(reason);
    }
#endif
}

namespace {
#ifdef RELAXED_INTERACTION_SUPPORT
// Parses the PC command type (click / press_key / wheel_scroll / press_and_move);
// empty for anything else (non-PC or malformed).
std::string GetPcCommandType(const std::string& command)
{
    auto json = JsonUtil::ParseJsonString(command);
    if (!json || !json->IsObject() || json->Contains(NG::FALLBACK_CMD_KEY)) {
        return "";
    }
    auto cmd = json->GetValue(NG::CMD_KEY);
    if (!cmd || !cmd->IsObject()) {
        return "";
    }
    auto type = cmd->GetString(NG::TYPE_KEY);
    if (type == NG::CLICK || type == NG::PRESS_KEY || type == NG::WHEEL_SCROLL || type == NG::PRESS_AND_MOVE) {
        return type;
    }
    return "";
}

NG::RelaxedCommandResult PcCommandError(NG::RelaxedCommandErrorType type)
{
    const char* message = "";
    switch (type) {
        case NG::RelaxedCommandErrorType::INVALID_PARAM: message = "invalid command argument"; break;
        case NG::RelaxedCommandErrorType::TIMEOUT: message = "command execution timed out"; break;
        case NG::RelaxedCommandErrorType::TARGET_UNAVAILABLE: message = "target is unavailable"; break;
        case NG::RelaxedCommandErrorType::CONTEXT_UNAVAILABLE: message = "UI context is unavailable"; break;
        case NG::RelaxedCommandErrorType::CONTROL_DENIED: message = "control denied by policy"; break;
        case NG::RelaxedCommandErrorType::USER_ACTION_PRIORITY: message = "interrupted by user action"; break;
        default: break;
    }
    return NG::RelaxedCommandResult::Error(type, message);
}
NG::RelaxedCommandResult CommandExecutionResult(NG::ExecutionState state, bool pcCommand)
{
    if (state == NG::ExecutionState::SUCCESS) {
        return NG::RelaxedCommandResult::Success();
    }
    auto type = NG::RelaxedCommandErrorType::EXECUTE_FAIL;
    switch (state) {
        case NG::ExecutionState::TARGET_NOT_FOUND:
            type = pcCommand ? NG::RelaxedCommandErrorType::TARGET_UNAVAILABLE
                             : NG::RelaxedCommandErrorType::NODE_NOT_FOUND;
            break;
        case NG::ExecutionState::CONTEXT_UNAVAILABLE:
            type = NG::RelaxedCommandErrorType::CONTEXT_UNAVAILABLE;
            break;
        case NG::ExecutionState::INTERRUPTED_BY_USER:
            type = NG::RelaxedCommandErrorType::USER_ACTION_PRIORITY;
            break;
        case NG::ExecutionState::TIMEOUT: type = NG::RelaxedCommandErrorType::TIMEOUT; break;
        case NG::ExecutionState::CONTROL_DENIED: type = NG::RelaxedCommandErrorType::CONTROL_DENIED; break;
        case NG::ExecutionState::SECURITY_DENIED:
            // Upstream security gate refusal; PC commands surface it as CONTROL_DENIED.
            type = NG::RelaxedCommandErrorType::CONTROL_DENIED;
            break;
        default: break;
    }
    auto result = pcCommand ? PcCommandError(type) : NG::RelaxedCommandResult::Error(type);
    if (pcCommand && state == NG::ExecutionState::TARGET_NOT_FOUND) {
        // Special-component failure contract: attach the placeholder hit payload
        // (nodeId + component-local offset, plus the move destination for drag-class
        // commands) for the SEC_UEC_FAILED result shape.
        NG::SpecialComponentHitInfo info;
        NG::BaseExecutor::ConsumeSpecialComponentHit(info);
        if (info.hit) {
            result.specialComponentFailed = true;
            result.specialNodeId = info.nodeId;
            result.specialOffsetX = info.offsetX;
            result.specialOffsetY = info.offsetY;
            result.specialHasTo = info.hasTo;
            result.specialToX = info.toX;
            result.specialToY = info.toY;
        }
    }
    return result;
}

#endif
} // namespace

void EventManager::ProcessCommandWithResult(const std::string& command, std::function<void()> requestFrameCallback,
    const std::function<void(const NG::RelaxedCommandResult&)>& finishCallback)
{
    ContainerScope scope(instanceId_);
#ifdef RELAXED_INTERACTION_SUPPORT
    const std::string commandType = GetPcCommandType(command);
    const bool pcCommand = !commandType.empty();
    auto errorResult = [pcCommand](NG::RelaxedCommandErrorType type) {
        return pcCommand ? PcCommandError(type) : NG::RelaxedCommandResult::Error(type);
    };
    // Conflict-matrix admission: a real key in flight only rejects key-class PC
    // commands (press_key); real pointer input in flight only rejects pointer-class
    // commands (click / wheel_scroll / press_and_move). The classes do not
    // cross-block, mirroring the execution-side interruption matrix (R-8.2/R-8.3).
    if (pcCommand) {
        const bool realKeyInFlight = !relaxedRealKeys_.empty();
        const bool realPointerInFlight = !relaxedRealTouches_.empty() || !relaxedRealAxes_.empty() ||
            !relaxedRealMouseButtons_.empty();
        const bool keyClassCommand = commandType == NG::PRESS_KEY;
        if (keyClassCommand ? realKeyInFlight : realPointerInFlight) {
            finishCallback(errorResult(NG::RelaxedCommandErrorType::USER_ACTION_PRIORITY));
            return;
        }
    }
    auto relaxedInteractionManager = GetOrCreateRelaxedInteractionManager();
    if (!relaxedInteractionManager || (pcCommand && !relaxedInteractionManager->IsContextAvailable())) {
        finishCallback(errorResult(pcCommand ? NG::RelaxedCommandErrorType::CONTEXT_UNAVAILABLE
                                            : NG::RelaxedCommandErrorType::EXECUTE_FAIL));
        return;
    }
    auto result = relaxedInteractionManager->ProcessCommand(command,
        [finishCallback, pcCommand](NG::ExecutionState state) {
            if (state == NG::ExecutionState::SECURITY_DENIED && !pcCommand) {
                // Upstream security gate refusal stays on the legacy result shape.
                finishCallback(NG::RelaxedCommandResult::Error(NG::RelaxedCommandErrorType::EXECUTE_FAIL));
                return;
            }
            finishCallback(CommandExecutionResult(state, pcCommand));
        }, pcCommand, pcCommand);
    if (result == NG::ProcessResult::SUCCESS) {
        requestFrameCallback();
        return;
    }
    finishCallback(errorResult(result == NG::ProcessResult::NO_VALID_CMD
        ? NG::RelaxedCommandErrorType::INVALID_COMMAND : NG::RelaxedCommandErrorType::INVALID_PARAM));
#else
    finishCallback(NG::RelaxedCommandResult::Error(NG::RelaxedCommandErrorType::INVALID_COMMAND));
#endif
}

void EventManager::HandleRelaxedInteractionTouch(const TouchEvent& event)
{
#ifdef RELAXED_INTERACTION_SUPPORT
    // Agent controller input must not claim real-user priority over PC commands.
    if (event.isInjected || event.isGenerate || event.isFalsified || event.isAgent ||
        event.sourceType == SourceType::MOUSE) {
        return;
    }
    using UserInput = NG::RelaxedInteractionManager::UserInput;
    auto input = UserInput::POINTER;
    const auto pointer = std::make_pair(static_cast<int64_t>(event.deviceId), event.id);
    switch (event.type) {
        case TouchType::DOWN:
        case TouchType::PULL_DOWN:
        case TouchType::PULL_MOVE:
        case TouchType::PULL_IN_WINDOW: relaxedRealTouches_.insert(pointer); break;
        case TouchType::UP:
        case TouchType::PULL_UP:
        case TouchType::PULL_OUT_WINDOW:
        case TouchType::CANCEL: relaxedRealTouches_.erase(pointer); break;
        case TouchType::MOVE: break;
        default: input = UserInput::OTHER; break;
    }
    auto manager = relaxedInteractionManager_;
    if (manager) {
        manager->InterruptForUserInput(input);
    }
#endif
}

void EventManager::HandleRelaxedInteractionMouse(const MouseEvent& event)
{
#ifdef RELAXED_INTERACTION_SUPPORT
    // Agent controller input must not claim real-user priority over PC commands.
    if (event.isInjected || event.isFalsifyCancel || event.isAgent) {
        return;
    }
    // Bit mask of the pressed mouse buttons; unsigned so the record/clear operations
    // stay well-defined bitwise (MouseEvent::pressedButtons is a signed int32_t upstream).
    const uint32_t buttonMask = static_cast<uint32_t>(event.button);
    switch (event.action) {
        case MouseAction::PRESS:
        case MouseAction::PULL_DOWN:
            relaxedRealMouseButtons_[event.deviceId] |= buttonMask | static_cast<uint32_t>(event.pressedButtons);
            break;
        case MouseAction::RELEASE:
        case MouseAction::PULL_UP: {
            auto iter = relaxedRealMouseButtons_.find(event.deviceId);
            if (iter != relaxedRealMouseButtons_.end()) {
                iter->second &= ~buttonMask;
                if (buttonMask == 0 || iter->second == 0) {
                    relaxedRealMouseButtons_.erase(iter);
                }
            }
            break;
        }
        case MouseAction::CANCEL: relaxedRealMouseButtons_.erase(event.deviceId); break;
        case MouseAction::PULL_MOVE:
            relaxedRealMouseButtons_[event.deviceId] |= static_cast<uint32_t>(event.pressedButtons);
            break;
        case MouseAction::MOVE:
            if (event.pressedButtons == 0 && relaxedRealMouseButtons_.count(event.deviceId) == 0) {
                return;
            }
            if (event.pressedButtons != 0) {
                relaxedRealMouseButtons_[event.deviceId] |= static_cast<uint32_t>(event.pressedButtons);
            }
            break;
        default: return;
    }
    auto manager = relaxedInteractionManager_;
    if (manager) {
        manager->InterruptForUserInput(NG::RelaxedInteractionManager::UserInput::POINTER,
            event.action == MouseAction::PRESS || event.action == MouseAction::PULL_DOWN);
    }
#endif
}

void EventManager::HandleRelaxedInteractionAxis(const AxisEvent& event)
{
#ifdef RELAXED_INTERACTION_SUPPORT
    if (event.isInjected || event.isFalsifyCancel) {
        return;
    }
    const auto pointer = std::make_pair(event.deviceId, event.id);
    switch (event.action) {
        case AxisAction::BEGIN:
        case AxisAction::UPDATE: relaxedRealAxes_.insert(pointer); break;
        case AxisAction::END:
        case AxisAction::CANCEL: relaxedRealAxes_.erase(pointer); break;
        default: return;
    }
    auto manager = relaxedInteractionManager_;
    if (manager) {
        manager->InterruptForUserInput(NG::RelaxedInteractionManager::UserInput::POINTER);
    }
#endif
}

void EventManager::ClearRelaxedRealKeys()
{
#ifdef RELAXED_INTERACTION_SUPPORT
    relaxedRealKeys_.clear();
#endif
}

void EventManager::HandleRelaxedInteractionKey(const NonPointerEvent& event)
{
#ifdef RELAXED_INTERACTION_SUPPORT
    if (event.isInjected) {
        return;
    }
    if (event.eventType != UIInputEventType::KEY) {
        if (relaxedInteractionManager_) {
            relaxedInteractionManager_->InterruptForUserInput(NG::RelaxedInteractionManager::UserInput::OTHER);
        }
        return;
    }
    const auto& key = static_cast<const KeyEvent&>(event);
    if (key.isFalsifyCancel) {
        return;
    }
    const auto code = std::make_pair(key.deviceId, static_cast<int32_t>(key.code));
    switch (key.action) {
        case KeyAction::DOWN:
        case KeyAction::LONG_PRESS: relaxedRealKeys_.insert(code); break;
        case KeyAction::UP:
        case KeyAction::CANCEL: relaxedRealKeys_.erase(code); break;
        case KeyAction::CLICK: break;
        default: return;
    }
    auto manager = relaxedInteractionManager_;
    if (manager) {
        manager->InterruptForUserInput(NG::RelaxedInteractionManager::UserInput::KEY);
    }
#endif
}

void EventManager::FlushRelaxedInteraction(std::function<void()> requestFrameCallback)
{
#ifdef RELAXED_INTERACTION_SUPPORT
    CHECK_NULL_VOID(relaxedInteractionManager_);
    auto state = relaxedInteractionManager_->ExecuteNextStep();
    if (state == NG::ExecutionState::RUNNING || relaxedInteractionManager_->HasPendingWorkflow()) {
        requestFrameCallback();
    }
#endif
}

#ifdef RELAXED_INTERACTION_SUPPORT
RefPtr<NG::RelaxedInteractionManager> EventManager::GetOrCreateRelaxedInteractionManager()
{
    if (relaxedInteractionManager_) {
        return relaxedInteractionManager_;
    }

    auto container = Container::CurrentSafely();
    CHECK_NULL_RETURN(container, nullptr);
    auto pipelineContext = AceType::DynamicCast<NG::PipelineContext>(container->GetPipelineContext());
    CHECK_NULL_RETURN(pipelineContext, nullptr);
    relaxedInteractionManager_ = AceType::MakeRefPtr<NG::RelaxedInteractionManager>(pipelineContext);
    return relaxedInteractionManager_;
}

#endif

void EventManager::FlushCursorStyleRequests()
{
    CHECK_NULL_VOID(mouseStyleManager_);
    mouseStyleManager_->VsyncMouseFormat();
}

MouseFormat EventManager::GetCurrentMouseStyle()
{
    CHECK_NULL_RETURN(mouseStyleManager_, MouseFormat::DEFAULT);
    return mouseStyleManager_->GetCurrentMouseStyle();
}

RefPtr<NG::ActiveRecognizerManager> EventManager::GetOrCreateActiveRecognizerManager()
{
    if (!activeRecognizerManager_) {
        activeRecognizerManager_ = AceType::MakeRefPtr<NG::ActiveRecognizerManager>();
    }
    return activeRecognizerManager_;
}
} // namespace OHOS::Ace
