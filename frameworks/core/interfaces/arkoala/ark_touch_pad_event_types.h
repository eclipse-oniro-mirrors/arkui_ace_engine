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

#ifndef FRAMEWORKS_CORE_INTERFACES_ARKOALA_ARK_TOUCH_PAD_EVENT_TYPES_H
#define FRAMEWORKS_CORE_INTERFACES_ARKOALA_ARK_TOUCH_PAD_EVENT_TYPES_H

#include "arkoala_api.h"

// Independent raw contact payload. Callback-owned storage; valid during synchronous delivery.
struct ArkUITouchPadContact {
    ArkUI_Int32 id;
    ArkUI_Int32 phase;
    ArkUI_Float64 positionX;
    ArkUI_Float64 positionY;
};

struct ArkUITouchPadEvent {
    ArkUI_Int32 subKind;
    ArkUI_Int32 phase;
    ArkUI_Int64 timeStamp;
    ArkUI_Int32 deviceId;
    ArkUI_Int32 targetDisplayId;
    ArkUI_Float64 density;
    ArkUI_Float64 x;
    ArkUI_Float64 y;
    ArkUI_Float64 windowX;
    ArkUI_Float64 windowY;
    ArkUI_Float64 displayX;
    ArkUI_Float64 displayY;
    ArkUI_Float64 globalDisplayX;
    ArkUI_Float64 globalDisplayY;
    ArkUI_Float64 deviceWidth;
    ArkUI_Float64 deviceHeight;
    ArkUITouchPadContact changedContact;
    const ArkUITouchPadContact* contacts;
    ArkUI_Uint32 contactCount;
    ArkUI_Uint64 modifierKeyState;
    const ArkUI_Int32* pressedKeyCodes;
    ArkUI_Uint32 pressedKeyCount;
    ArkUI_Bool stopPropagation;
    ArkUI_Int32 interceptResult;
};

static_assert(sizeof(ArkUITouchPadEvent) <= sizeof(ArkUITouchEvent));
static_assert(alignof(ArkUITouchPadEvent) <= alignof(ArkUITouchEvent));

// Reuse ArkUINodeEvent::touchEvent storage for touch pad events.
// ArkUITouchPadEvent is guaranteed to fit within ArkUITouchEvent (see static_assert above).
inline ArkUITouchPadEvent* AsTouchPadEvent(ArkUINodeEvent* event)
{
    return reinterpret_cast<ArkUITouchPadEvent*>(&event->touchEvent);
}

inline const ArkUITouchPadEvent* AsTouchPadEvent(const ArkUINodeEvent* event)
{
    return reinterpret_cast<const ArkUITouchPadEvent*>(&event->touchEvent);
}

#endif // FRAMEWORKS_CORE_INTERFACES_ARKOALA_ARK_TOUCH_PAD_EVENT_TYPES_H
