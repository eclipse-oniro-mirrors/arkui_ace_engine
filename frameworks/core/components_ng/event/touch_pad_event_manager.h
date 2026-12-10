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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_EVENT_TOUCH_PAD_EVENT_MANAGER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_EVENT_TOUCH_PAD_EVENT_MANAGER_H

#include <deque>
#include <map>
#include <memory>
#include <set>
#include <vector>

#include "base/geometry/ng/point_t.h"
#include "base/geometry/ng/rect_t.h"
#include "base/memory/ace_type.h"
#include "core/components_ng/event/event_constants.h"
#include "core/components_ng/event/touch_pad_event.h"

namespace OHOS::Ace::NG {
class FrameNode;
class TouchPadEventManager {
public:
    void Dispatch(const TouchPadEvent& event, const RefPtr<FrameNode>& root);
    void Clear()
    {
        ++generation_;
        sequences_.clear();
        pending_.clear();
    }

private:
    struct Sequence {
        WeakPtr<FrameNode> root;
        std::vector<WeakPtr<FrameNode>> targets;
        std::set<int32_t> activeIds;
        TouchPadEvent lastEvent;
        uint64_t generation = 0;
    };
    using Key = std::pair<int32_t, int32_t>;
    struct HitResult {
        bool hit = false;
        bool stopSiblings = false;
        bool stopAncestors = false;
    };
    HitResult HitTest(const RefPtr<FrameNode>& node, const PointF& parentPoint,
        const TouchPadEvent& event, Sequence& sequence);
    bool ShouldSkipNode(const RefPtr<FrameNode>& node) const;
    void ProcessIntercept(const RefPtr<FrameNode>& node, const TouchPadEvent& event,
        Sequence& sequence, HitTestMode& mode, bool inside);
    void ProcessSelfHit(const RefPtr<FrameNode>& node, bool inside, HitTestMode mode,
        const RefPtr<TouchPadEventActuator>& actuator, Sequence& sequence, HitResult& result);
    void HitTestChildren(const RefPtr<FrameNode>& node, const PointF& point, const RectF& rect,
        const TouchPadEvent& event, Sequence& sequence, bool& childHit, HitResult& result);
    void ComputeStopFlags(const RefPtr<FrameNode>& node, bool inside, bool childHit,
        HitTestMode mode, HitResult& result);
    void DispatchNext(const TouchPadEvent& event, const RefPtr<FrameNode>& root);
    void CancelSequence(const std::shared_ptr<Sequence>& sequence, const TouchPadEvent& event);
    void UpdateActiveIds(const std::shared_ptr<Sequence>& sequence,
        const TouchPadEvent& event, bool initialize);
    void Deliver(const TouchPadEvent& event, const std::shared_ptr<Sequence>& sequence);
    static TouchPadEvent LocalEvent(const TouchPadEvent& event, const RefPtr<FrameNode>& node);
    std::map<Key, std::shared_ptr<Sequence>> sequences_;
    std::deque<std::pair<TouchPadEvent, RefPtr<FrameNode>>> pending_;
    uint64_t generation_ = 0;
    bool dispatching_ = false;
};
} // namespace OHOS::Ace::NG
#endif
