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

#include "core/components_ng/relaxed_interaction/base_executor.h"

#include "base/log/log_wrapper.h"
#include "core/components_ng/pattern/command/ui_command_security_gate.h"
#include "core/components_ng/relaxed_interaction/frame_node_finder.h"
#include "core/components_ng/relaxed_interaction/utils/workflow_dumper.h"
#include "core/components_v2/inspector/inspector_constants.h"

namespace OHOS::Ace::NG {
namespace {
// Special-component placeholder tags: injection into these nodes cannot reach the
// isolated content (independent window/session), so the command fails with the
// SEC_UEC_FAILED contract instead of a silent no-op delivery.
constexpr const char* SPECIAL_COMPONENT_TAGS[] = { V2::UI_EXTENSION_COMPONENT_ETS_TAG,
    V2::UI_EXTENSION_COMPONENT_TAG, V2::UI_EXTENSION_SURFACE_TAG, V2::DYNAMIC_COMPONENT_ETS_TAG };

bool IsSpecialComponentTag(const std::string& tag)
{
    for (const auto* specialTag : SPECIAL_COMPONENT_TAGS) {
        if (tag == specialTag) {
            return true;
        }
    }
    return false;
}
} // namespace

thread_local SpecialComponentHitInfo BaseExecutor::specialComponentHit_;

bool BaseExecutor::DetectSpecialComponentHit(double x, double y, const std::optional<PointF>& to)
{
    FrameNodeFinder finder(context_, [](const RefPtr<NGGestureRecognizer>&) { return true; });
    for (const auto& node : finder.FindAtRawNodes(static_cast<float>(x), static_cast<float>(y))) {
        if (node && IsSpecialComponentTag(node->GetTag()) && HandleSpecialComponentHit(node, x, y, to)) {
            return true;
        }
    }
    return false;
}

bool BaseExecutor::HandleSpecialComponentHit(
    const RefPtr<FrameNode>& node, double x, double y, const std::optional<PointF>& to)
{
    if (!node) {
        return false;
    }
    // Security gate precedes any hit information: a DENY-marked node is audited via
    // ReportDeniedCommand and reported as SECURITY_DENIED without a hit payload, so the
    // special-component contract never bypasses or leaks through the security gate.
    const auto& security = UiCommandSecurityGate::GetContext();
    if (UiCommandSecurityGate::IsCommandDenied(node, security.needSecurityAuth)) {
        UiCommandSecurityGate::ReportDeniedCommand(node, security);
        specialComponentHit_ = SpecialComponentHitInfo();
        SetFailureState(ExecutionState::SECURITY_DENIED);
        WorkflowDumper::GetInstance().AddLog(
            "Special component node denied by security gate " + node->ToString());
        return true;
    }
    // Same conversion as real-input forwarding (Platform::CalculatePointerEvent):
    // window-client coordinates -> component-local coordinates via the placeholder's
    // realtime transform matrix (covers translate/scale/rotation of the ancestor chain).
    PointF localPoint(static_cast<float>(x), static_cast<float>(y));
    NGGestureRecognizer::Transform(localPoint, node);
    SpecialComponentHitInfo info;
    info.hit = true;
    info.nodeId = node->GetId();
    info.offsetX = localPoint.GetX();
    info.offsetY = localPoint.GetY();
    if (to) {
        // Drag-class commands report the move destination in the same component-local
        // space, so the caller can reconstruct the blocked from->to gesture.
        PointF toPoint(to->GetX(), to->GetY());
        NGGestureRecognizer::Transform(toPoint, node);
        info.hasTo = true;
        info.toX = toPoint.GetX();
        info.toY = toPoint.GetY();
    }
    specialComponentHit_ = info;
    SetFailureState(ExecutionState::TARGET_NOT_FOUND);
    WorkflowDumper::GetInstance().AddLog("Hit special component placeholder node " + node->ToString());
    return true;
}

void BaseExecutor::ConsumeSpecialComponentHit(SpecialComponentHitInfo& info)
{
    info = specialComponentHit_;
    specialComponentHit_ = SpecialComponentHitInfo();
}

void BaseExecutor::ClearSpecialComponentHit()
{
    specialComponentHit_ = SpecialComponentHitInfo();
}

FrameNodeMatch BaseExecutor::FindFrameNode(
    double x, double y, GestureRecognizerPred pred)
{
    FrameNodeFinder finder(context_, pred);
    auto result = finder.FindAt(static_cast<float>(x), static_cast<float>(y));
    if (result.GetNode()) {
        const auto& security = UiCommandSecurityGate::GetContext();
        if (UiCommandSecurityGate::IsCommandDenied(result.GetNode(), security.needSecurityAuth)) {
            UiCommandSecurityGate::ReportDeniedCommand(result.GetNode(), security);
            TAG_LOGW(AceLogTag::ACE_UIEVENT, "Executor %{public}s refused by security gate at target node",
                GetType().c_str());
            failureState_ = ExecutionState::SECURITY_DENIED;
            return FrameNodeMatch();
        }
        WorkflowDumper::GetInstance().AddLog(
            "Found frame node " + result.GetNode()->ToString() + " for executor " + GetType());
    } else {
        WorkflowDumper::GetInstance().AddLog("No frame node found for executor " + GetType());
    }

    return result;
}

bool BaseExecutor::IsTargetDeniedAt(double x, double y)
{
    const auto& security = UiCommandSecurityGate::GetContext();
    if (!security.needSecurityAuth) {
        return false;
    }
    FrameNodeFinder finder(
        context_, [](const RefPtr<NGGestureRecognizer>&) { return true; });
    auto result = finder.FindAt(static_cast<float>(x), static_cast<float>(y));
    auto node = result.GetNode();
    if (!UiCommandSecurityGate::IsCommandDenied(node, security.needSecurityAuth)) {
        return false;
    }
    UiCommandSecurityGate::ReportDeniedCommand(node, security);
    TAG_LOGW(AceLogTag::ACE_UIEVENT, "Executor %{public}s refused by security gate at target node",
        GetType().c_str());
    return true;
}

} // namespace OHOS::Ace::NG