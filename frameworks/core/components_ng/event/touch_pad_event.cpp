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

#include "core/components_ng/event/touch_pad_event.h"

namespace OHOS::Ace::NG {

bool TouchPadEventActuator::DispatchEvent(const TouchPadEvent& event)
{
    return true;
}

bool TouchPadEventActuator::HandleEvent(const TouchPadEvent& event)
{
    TouchPadEvent changedEvent = event;
    isNeedPropagation_ = true;
    changedEvent.stopPropagation = false;
    return TriggerCallBacks(changedEvent);
}

bool TouchPadEventActuator::TriggerCallBacks(TouchPadEvent& event)
{
    if (commonCallback_) {
        auto callback = commonCallback_;
        callback(event);
    }
    if (event.stopPropagation) {
        isNeedPropagation_ = false;
        return false;
    }
    if (userCallback_) {
        auto callback = userCallback_;
        callback(event);
    }
    if (event.stopPropagation) {
        isNeedPropagation_ = false;
        return false;
    }
    // A nested dispatch may have changed the actuator state; use this event only.
    isNeedPropagation_ = true;
    return true;
}

std::optional<EventTarget> TouchPadEventActuator::GetEventTarget() const
{
    if (getEventTargetImpl_) {
        return getEventTargetImpl_();
    }
    return std::nullopt;
}

} // namespace OHOS::Ace::NG
