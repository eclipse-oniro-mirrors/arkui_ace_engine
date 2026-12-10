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

#include "core/components_ng/event/touch_pad_event_manager.h"

#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/event/input_event_hub.h"
#include "core/components_ng/render/render_context.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {
namespace {
bool IsValidPhase(TouchPadEventPhase phase)
{
    const auto value = static_cast<int32_t>(phase);
    return value >= static_cast<int32_t>(TouchPadEventPhase::BEGIN) &&
        value <= static_cast<int32_t>(TouchPadEventPhase::CANCEL);
}

bool IsValidEvent(const TouchPadEvent& event)
{
    if (event.contacts.empty() || !IsValidPhase(event.changedContact.phase)) {
        return false;
    }
    bool changedContactFound = false;
    std::set<int32_t> contactIds;
    for (const auto& contact : event.contacts) {
        if (!IsValidPhase(contact.phase) || !contactIds.insert(contact.id).second) {
            return false;
        }
        if (contact.id == event.changedContact.id) {
            if (changedContactFound || contact.phase != event.changedContact.phase) {
                return false;
            }
            changedContactFound = true;
        }
    }
    return changedContactFound;
}
bool IsInTree(const RefPtr<FrameNode>& node, const RefPtr<FrameNode>& root)
{
    RefPtr<UINode> current = node;
    while (current) {
        if (current == root) {
            return true;
        }
        current = current->GetParent();
    }
    return false;
}
RefPtr<TouchPadEventActuator> GetActuator(const RefPtr<FrameNode>& node)
{
    auto hub = node->GetEventHub<EventHub>();
    auto input = hub ? hub->GetInputEventHub() : nullptr;
    return input ? input->GetTouchPadEventActuator() : nullptr;
}
} // namespace

TouchPadEvent TouchPadEventManager::LocalEvent(const TouchPadEvent& event, const RefPtr<FrameNode>& node)
{
    // Keep the input in window pixels. Convert only the callback's copy to vp.
    auto result = event;
    auto context = node->GetContext();
    double viewScale = context ? context->GetViewScale() : 1.0;
    if (viewScale <= 0.0) {
        viewScale = 1.0;
    }
    PointF point(event.windowX / viewScale, event.windowY / viewScale);
    std::vector<RefPtr<FrameNode>> ancestors;
    for (auto current = node; current; current = current->GetCoordinateAncestorNodeOfFrame()) {
        ancestors.push_back(current);
    }
    for (auto it = ancestors.rbegin(); it != ancestors.rend(); ++it) {
        auto matrix = (*it)->GetOrRefreshMatrixFromCache().localMatrix;
        FrameNode::MapPointTo(point, matrix);
    }
    double density = context ? context->GetDensity() : 1.0;
    if (density <= 0.0) {
        density = 1.0;
    }
    result.x = point.GetX() * viewScale / density;
    result.y = point.GetY() * viewScale / density;
    result.windowX /= density;
    result.windowY /= density;
    result.displayX /= density;
    result.displayY /= density;
    result.globalDisplayX /= density;
    result.globalDisplayY /= density;
    result.stopPropagation = false;
    return result;
}

TouchPadEventManager::HitResult TouchPadEventManager::HitTest(const RefPtr<FrameNode>& node,
    const PointF& parentPoint, const TouchPadEvent& event, Sequence& sequence)
{
    HitResult result;
    if (ShouldSkipNode(node)) {
        return result;
    }
    auto hub = node->GetEventHub<EventHub>();
    auto render = node->GetRenderContext();
    if (!render || (hub && !hub->IsEnabled())) {
        return result;
    }
    auto point = parentPoint;
    auto matrix = node->GetOrRefreshMatrixFromCache().revertMatrix;
    FrameNode::MapPointTo(point, matrix);
    auto rect = render->GetPaintRectWithoutTransform();
    auto regions = node->GetResponseRegionList(rect, static_cast<int32_t>(SourceType::TOUCH),
        static_cast<int32_t>(SourceTool::TOUCHPAD));
    auto gestureHub = hub ? hub->GetGestureEventHub() : nullptr;
    bool inside = (!gestureHub || gestureHub->GetTouchable()) && node->InResponseRegionList(point, regions);
    if (!inside && render->GetClipEdge().value_or(false)) {
        return result;
    }
    auto mode = node->GetHitTestMode();
    auto actuator = GetActuator(node);
    ProcessIntercept(node, event, sequence, mode, inside);
    if (sequence.generation != generation_) {
        return result;
    }
    bool childHit = false;
    if (mode != HitTestMode::HTMBLOCK && mode != HitTestMode::HTMBLOCK_DESCENDANTS) {
        HitTestChildren(node, point, rect, event, sequence, childHit, result);
        if (sequence.generation != generation_) {
            return {};
        }
    }
    ProcessSelfHit(node, inside, mode, actuator, sequence, result);
    ComputeStopFlags(node, inside, childHit, mode, result);
    return result;
}

bool TouchPadEventManager::ShouldSkipNode(const RefPtr<FrameNode>& node) const
{
    return !node || !node->IsActive() || !node->IsVisible() ||
        node->GetTag() == V2::WEB_ETS_TAG ||
        node->GetTag() == V2::UI_EXTENSION_COMPONENT_ETS_TAG;
}

void TouchPadEventManager::ProcessIntercept(const RefPtr<FrameNode>& node, const TouchPadEvent& event,
    Sequence& sequence, HitTestMode& mode, bool inside)
{
    auto actuator = GetActuator(node);
    if (!inside || !actuator || !actuator->HasInterceptCallback()) {
        return;
    }
    auto local = LocalEvent(event, node);
    mode = actuator->TriggerIntercept(local);
    auto root = sequence.root.Upgrade();
    if (sequence.generation != generation_ || !root || !IsInTree(node, root)) {
        return;
    }
}

void TouchPadEventManager::ProcessSelfHit(const RefPtr<FrameNode>& node, bool inside, HitTestMode mode,
    const RefPtr<TouchPadEventActuator>& actuator, Sequence& sequence, HitResult& result)
{
    if (!result.stopAncestors && inside && mode != HitTestMode::HTMNONE &&
        mode != HitTestMode::HTMBLOCK_DESCENDANTS) {
        result.hit = true;
        if (actuator && actuator->HasCallback()) {
            sequence.targets.emplace_back(node);
        }
    }
    if (inside && mode == HitTestMode::HTMBLOCK_DESCENDANTS) {
        result.hit = true;
    }
}

void TouchPadEventManager::HitTestChildren(const RefPtr<FrameNode>& node, const PointF& point,
    const RectF& rect, const TouchPadEvent& event, Sequence& sequence, bool& childHit, HitResult& result)
{
    auto children = node->GetFrameChildren();
    for (auto it = children.rbegin(); it != children.rend(); ++it) {
        auto child = it->Upgrade();
        if (!child || !IsInTree(child, node)) {
            continue;
        }
        auto childResult = HitTest(child, point - rect.GetOffset(), event, sequence);
        if (sequence.generation != generation_) {
            return;
        }
        childHit |= childResult.hit;
        result.hit |= childResult.hit;
        result.stopAncestors |= childResult.stopAncestors;
        if (childResult.stopSiblings || (childResult.hit && node->IsExclusiveEventForChild() &&
            child->GetHitTestMode() != HitTestMode::HTMTRANSPARENT)) {
            break;
        }
    }
}

void TouchPadEventManager::ComputeStopFlags(const RefPtr<FrameNode>& node, bool inside, bool childHit,
    HitTestMode mode, HitResult& result)
{
    result.stopSiblings = result.hit && mode != HitTestMode::HTMTRANSPARENT &&
        mode != HitTestMode::HTMNONE && mode != HitTestMode::HTMBLOCK_DESCENDANTS &&
        !(mode == HitTestMode::HTMTRANSPARENT_SELF && !childHit);
    result.stopAncestors |= inside && (mode == HitTestMode::HTMBLOCK || mode == HitTestMode::HTMBLOCK_HIERARCHY);
}

void TouchPadEventManager::Deliver(const TouchPadEvent& event, const std::shared_ptr<Sequence>& sequence)
{
    auto root = sequence->root.Upgrade();
    CHECK_NULL_VOID(root);
    // A callback can unregister itself, detach nodes, or re-enter dispatch.
    const auto targets = sequence->targets;
    for (auto it = targets.rbegin(); it != targets.rend(); ++it) {
        if (sequence->generation != generation_) {
            return;
        }
        auto node = it->Upgrade();
        if (!node || !IsInTree(node, root)) {
            continue;
        }
        auto actuator = GetActuator(node);
        if (actuator && !actuator->DispatchEvent(event)) {
            return;
        }
    }
    for (const auto& target : targets) {
        if (sequence->generation != generation_) {
            return;
        }
        auto node = target.Upgrade();
        if (!node || !IsInTree(node, root) || !node->IsActive() || !node->IsVisible()) {
            continue;
        }
        auto actuator = GetActuator(node);
        if (actuator && !actuator->HandleEvent(LocalEvent(event, node))) {
            break;
        }
    }
}

void TouchPadEventManager::Dispatch(const TouchPadEvent& event, const RefPtr<FrameNode>& root)
{
    if (!root || !IsValidEvent(event)) {
        return;
    }
    pending_.emplace_back(event, root);
    if (dispatching_) {
        return;
    }
    dispatching_ = true;
    while (!pending_.empty()) {
        auto next = std::move(pending_.front());
        pending_.pop_front();
        DispatchNext(next.first, next.second);
    }
    dispatching_ = false;
}

void TouchPadEventManager::CancelSequence(const std::shared_ptr<Sequence>& sequence, const TouchPadEvent& event)
{
    auto cancel = sequence->lastEvent;
    cancel.timestamp = event.timestamp;
    cancel.changedContact.phase = TouchPadEventPhase::CANCEL;
    for (auto& contact : cancel.contacts) {
        contact.phase = TouchPadEventPhase::CANCEL;
    }
    Deliver(cancel, sequence);
}

void TouchPadEventManager::UpdateActiveIds(const std::shared_ptr<Sequence>& sequence,
    const TouchPadEvent& event, bool initialize)
{
    if (event.changedContact.phase == TouchPadEventPhase::CANCEL) {
        sequence->activeIds.clear();
        return;
    }
    for (const auto& contact : event.contacts) {
        if (initialize && contact.phase == TouchPadEventPhase::MOVE) {
            // A first raw event can contain contacts that began before the manager was enabled.
            sequence->activeIds.insert(contact.id);
            continue;
        }
        if (contact.phase == TouchPadEventPhase::BEGIN) {
            sequence->activeIds.insert(contact.id);
        } else if (contact.phase == TouchPadEventPhase::END) {
            sequence->activeIds.erase(contact.id);
        }
    }
}

void TouchPadEventManager::DispatchNext(const TouchPadEvent& event, const RefPtr<FrameNode>& root)
{
    CHECK_NULL_VOID(root);
    const auto dispatchGeneration = generation_;
    const Key key { event.deviceId, event.targetDisplayId };
    auto found = sequences_.find(key);
    auto sequence = found == sequences_.end() ? nullptr : found->second;
    const auto id = event.changedContact.id;
    const auto phase = event.changedContact.phase;
    if (phase == TouchPadEventPhase::MOVE && sequence && !sequence->activeIds.count(id)) {
        return;
    }
    if (sequence && ((phase == TouchPadEventPhase::BEGIN && sequence->activeIds.count(id)) ||
        (phase == TouchPadEventPhase::END && !sequence->activeIds.count(id)) ||
        sequence->root.Upgrade() != root)) {
        sequences_.erase(key);
        CancelSequence(sequence, event);
        sequence.reset();
        if (generation_ != dispatchGeneration || phase != TouchPadEventPhase::BEGIN) {
            return;
        }
    }
    if (!sequence) {
        if (phase == TouchPadEventPhase::MOVE) {
            return;
        }
        sequence = std::make_shared<Sequence>();
        sequence->root = root;
        sequence->generation = generation_;
        auto context = root->GetContext();
        double viewScale = context ? context->GetViewScale() : 1.0;
        if (viewScale <= 0.0) {
            viewScale = 1.0;
        }
        HitTest(root, PointF(event.windowX / viewScale, event.windowY / viewScale), event, *sequence);
        if (generation_ != dispatchGeneration) {
            return;
        }
        if (phase != TouchPadEventPhase::BEGIN) {
            auto cancel = event;
            cancel.changedContact.phase = TouchPadEventPhase::CANCEL;
            for (auto& contact : cancel.contacts) {
                contact.phase = TouchPadEventPhase::CANCEL;
            }
            Deliver(cancel, sequence);
            return;
        }
        sequences_[key] = sequence;
        UpdateActiveIds(sequence, event, true);
    } else {
        UpdateActiveIds(sequence, event, false);
    }
    sequence->lastEvent = event;
    Deliver(event, sequence);
    found = sequences_.find(key);
    if (sequence->activeIds.empty() && found != sequences_.end() && found->second == sequence) {
        sequences_.erase(found);
    }
}
} // namespace OHOS::Ace::NG
