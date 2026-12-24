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

#include "core/components_ng/pattern/counter/counter_pattern.h"
#include "core/components_ng/base/inspector_id_helper.h"
#include "interfaces/inner_api/ui_session/ui_session_manager.h"

namespace OHOS::Ace::NG {

void CounterPattern::SetCounterOnInc()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto counterPattern = DynamicCast<CounterPattern>(host->GetPattern());
    CHECK_NULL_VOID(counterPattern);
    auto addId = counterPattern->GetAddId();
    auto addNode = DynamicCast<FrameNode>(host->GetChildAtIndex(host->GetChildIndexById(addId)));
    CHECK_NULL_VOID(addNode);
    auto gestureHub = addNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gestureHub);
    auto onIncClickEventFunc = gestureHub->GetClickEvent();
    CHECK_NULL_VOID(onIncClickEventFunc);
    GestureEvent info;
    onIncClickEventFunc(info);
}

void CounterPattern::SetCounterOnDec()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto counterPattern = DynamicCast<CounterPattern>(host->GetPattern());
    CHECK_NULL_VOID(counterPattern);
    auto subId = counterPattern->GetSubId();
    auto subNode = DynamicCast<FrameNode>(host->GetChildAtIndex(host->GetChildIndexById(subId)));
    CHECK_NULL_VOID(subNode);
    auto gestureHub = subNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gestureHub);
    auto onDecClickEventFunc = gestureHub->GetClickEvent();
    CHECK_NULL_VOID(onDecClickEventFunc);
    GestureEvent info;
    onDecClickEventFunc(info);
}

static std::string ParseCommand(const std::string& command)
{
    auto json = JsonUtil::ParseJsonString(command);
    if (!json || json->IsNull()) {
        return std::string();
    }

    return json->GetString("cmd");
}

CommandResult CounterPattern::OnInjectionEventWithResult(const std::string& command)
{
    return ConvertLegacyInjectionEventResult(command, { "setCounterOnInc", "setCounterOnDec" },
        CommandErrorType::EXECUTE_FAIL, [this](const std::unique_ptr<JsonValue>& json) {
        auto host = GetHost();
        auto id = json->GetString("cmd") == "setCounterOnInc" ? GetAddId() : GetSubId();
        auto child = AceType::DynamicCast<FrameNode>(host->GetChildAtIndex(host->GetChildIndexById(id)));
        if (!child) {
            return CommandResult::Error(CommandErrorType::EXECUTE_FAIL);
        }
        auto hub = child->GetEventHub<EventHub>();
        auto gesture = child->GetOrCreateGestureEventHub();
        if (!hub || !hub->IsEnabled() || !gesture || !gesture->GetClickEvent()) {
            return CommandResult::Error(CommandErrorType::EXECUTE_FAIL);
        }
        return CommandResult::Success();
    });
}

int32_t CounterPattern::OnInjectionEvent(const std::string& command)
{
    std::string cmdType = ParseCommand(command);
    if (cmdType == "setCounterOnInc") {
        SetCounterOnInc();
    } else if (cmdType == "setCounterOnDec") {
        SetCounterOnDec();
    } else {
        TAG_LOGD(AceLogTag::ACE_COUNTER, "unknown cmd: %{public}s", cmdType.c_str());
        return RET_FAILED;
    }
    return RET_SUCCESS;
}

void CounterPattern::OnModifyDone()
{
    LinearLayoutPattern::OnModifyDone();
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    const auto& hostId = host->GetInspectorIdValue("");
    if (!hostId.empty()) {
        // Explicit .id()/.key(): always refresh children; leave auto-number set.
        inspectorAutoNumberApplied_ = false;
        UpdateInspectorId();
        return;
    }
    // Anonymous already numbered: keep __CounterFieldNN__Role__ on property updates.
    // Calling UpdateInspectorId() with empty host would wipe them back to __CounterField__Role__.
    if (inspectorAutoNumberApplied_) {
        return;
    }
    // First create / not yet numbered: provisional child Field ids, then BuildFinish UpdateAll.
    UpdateInspectorId();
    InspectorIdHelper::ScheduleUpdateAllInspectorIdsOnBuildFinish(host, "Counter",
        [](const RefPtr<FrameNode>& rootNode) { UpdateAllCounterInspectorIds(rootNode); });
}

void CounterPattern::UpdateInspectorId()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    InspectorIdHelper::ApplyStandardPatternHostInspectorUpdate(host, "__CounterField__", "__CounterField",
        [this](const std::string& key) { UpdateChildNodesInspectorId(key, false); });
}

void CounterPattern::UpdateChildNodesInspectorId(const std::string& key, bool fromAutoNumber)
{
    const std::string prefix = "__CounterField__";
    auto stamp = [&](const RefPtr<FrameNode>& node, const char* role) {
        if (!node) {
            return;
        }
        std::string id = fromAutoNumber
                             ? InspectorIdHelper::ComposeInspectorNodeId(
                                   InspectorIdHelper::BuildComponentBasePrefixFromKey(
                                       prefix, "__CounterField", key),
                                   role, key)
                             : InspectorIdHelper::ComposeInspectorNodeIdWithUserKey(prefix, role, key);
        node->UpdateInspectorId(id);
    };
    stamp(GetSubNode(), "Sub__");
    stamp(GetContentNode(), "Content__");
    stamp(GetAddNode(), "Add__");
}

void CounterPattern::UpdateAllCounterInspectorIds(const RefPtr<FrameNode>& rootNode)
{
    // Tag string matches counter_model_ng.cpp COUNTER_ETS_TAG ("Counter").
    InspectorIdHelper::UpdateAllComponentInspectorIds<CounterPattern>(rootNode, "Counter",
        "__CounterField__", "__CounterField",
        [](RefPtr<CounterPattern> pattern, const std::string& key) {
            if (pattern) {
                pattern->UpdateChildNodesInspectorId(key, true);
                pattern->MarkInspectorAutoNumberApplied();
            }
        });
}

} // namespace OHOS::Ace::NG