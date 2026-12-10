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

#ifndef FOUNDATION_ACE_INTERFACES_INNER_API_ACE_KIT_INCLUDE_EVENT_TOUCH_PAD_EVENT_H
#define FOUNDATION_ACE_INTERFACES_INNER_API_ACE_KIT_INCLUDE_EVENT_TOUCH_PAD_EVENT_H

#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

#include "ui/base/ace_type.h"
#include "ui/event/touch_event.h"

namespace OHOS::MMI {
class PointerEvent;
} // namespace OHOS::MMI

namespace OHOS::Ace::NG {
enum class HitTestMode;
} // namespace OHOS::Ace::NG

namespace OHOS::Ace {

enum class TouchPadEventPhase : int32_t {
    BEGIN = 0,
    MOVE = 1,
    END = 2,
    CANCEL = 3,
};

struct TouchPadEventContact {
    int32_t id = 0;
    TouchPadEventPhase phase = TouchPadEventPhase::BEGIN;
    double positionX = 0.0;
    double positionY = 0.0;
};

struct TouchPadEvent {
    int64_t timestamp = 0;
    SourceType source = SourceType::NONE;
    SourceTool sourceTool = SourceTool::UNKNOWN;
    int32_t deviceId = 0;
    double displayX = 0.0;
    double displayY = 0.0;
    double windowX = 0.0;
    double windowY = 0.0;
    double x = 0.0;
    double y = 0.0;
    double globalDisplayX = 0.0;
    double globalDisplayY = 0.0;
    double deviceWidth = 0.0;
    double deviceHeight = 0.0;
    std::vector<TouchPadEventContact> contacts;
    TouchPadEventContact changedContact;
    std::vector<KeyCode> pressedKeyCodes;
    int32_t targetDisplayId = 0;
    std::shared_ptr<MMI::PointerEvent> pointerEvent_ = nullptr;
    bool isPostEventResult = false;
    bool stopPropagation = false;

    void SetPointerEvent(const std::shared_ptr<MMI::PointerEvent>& event)
    {
        pointerEvent_ = event;
    }

    const std::shared_ptr<MMI::PointerEvent>& GetPointerEvent() const
    {
        return pointerEvent_;
    }
};

using TouchPadEventFunc = std::function<void(TouchPadEvent&)>;
using TouchPadEventInterceptFunc = std::function<NG::HitTestMode(TouchPadEvent&)>;

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_INTERFACES_INNER_API_ACE_KIT_INCLUDE_EVENT_TOUCH_PAD_EVENT_H
