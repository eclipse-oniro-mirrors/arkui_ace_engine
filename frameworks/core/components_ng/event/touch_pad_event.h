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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_EVENT_TOUCH_PAD_EVENT_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_EVENT_TOUCH_PAD_EVENT_H

#include <list>

#include "base/memory/ace_type.h"
#include "core/components_ng/event/gesture_event_actuator.h"
#include "core/event/touch_pad_event.h"

namespace OHOS::Ace::NG {

class TouchPadEventActuator : public virtual AceType {
    DECLARE_ACE_TYPE(TouchPadEventActuator, AceType);
public:
    TouchPadEventActuator() = default;
    ~TouchPadEventActuator() override = default;

    void SetOnTouchPadEvent(TouchPadEventFunc&& callback)
    {
        if (userCallback_) {
            userCallback_ = nullptr;
        }
        userCallback_ = std::move(callback);
    }

    void SetFrameNodeCommonOnTouchPadEvent(TouchPadEventFunc&& callback)
    {
        if (commonCallback_) {
            commonCallback_ = nullptr;
        }
        commonCallback_ = std::move(callback);
    }

    void SetOnTouchPadEventIntercept(TouchPadEventInterceptFunc&& callback)
    {
        if (interceptCallback_) {
            interceptCallback_ = nullptr;
        }
        interceptCallback_ = std::move(callback);
    }

    void ClearUserCallback()
    {
        if (userCallback_) {
            userCallback_ = nullptr;
        }
    }

    void ClearJSFrameNodeCallback()
    {
        if (commonCallback_) {
            commonCallback_ = nullptr;
        }
    }

    void ClearInterceptCallback()
    {
        if (interceptCallback_) {
            interceptCallback_ = nullptr;
        }
    }

    bool HasCallback() const
    {
        return userCallback_ || commonCallback_ || interceptCallback_;
    }

    bool HasInterceptCallback() const
    {
        return static_cast<bool>(interceptCallback_);
    }

    NG::HitTestMode TriggerIntercept(TouchPadEvent& event)
    {
        if (interceptCallback_) {
            auto callback = interceptCallback_;
            return callback(event);
        }
        return NG::HitTestMode::HTMDEFAULT;
    }

    bool DispatchEvent(const TouchPadEvent& event);
    bool HandleEvent(const TouchPadEvent& event);
    void SetIsNeedPropagation(bool isNeedPropagation)
    {
        isNeedPropagation_ = isNeedPropagation;
    }
    bool IsNeedPropagation() const
    {
        return isNeedPropagation_;
    }

    void SetCoordinateOffset(const Offset& coordinateOffset)
    {
        coordinateOffset_ = coordinateOffset;
    }

    const Offset& GetCoordinateOffset() const
    {
        return coordinateOffset_;
    }

    void SetGetEventTargetImpl(const GetEventTargetImpl& getEventTargetImpl)
    {
        getEventTargetImpl_ = getEventTargetImpl;
    }

    std::optional<EventTarget> GetEventTarget() const;

private:
    bool TriggerCallBacks(TouchPadEvent& event);

    TouchPadEventFunc userCallback_;
    TouchPadEventFunc commonCallback_;
    TouchPadEventInterceptFunc interceptCallback_;
    GetEventTargetImpl getEventTargetImpl_;
    Offset coordinateOffset_;
    bool isNeedPropagation_ = true;
};

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_EVENT_TOUCH_PAD_EVENT_H
