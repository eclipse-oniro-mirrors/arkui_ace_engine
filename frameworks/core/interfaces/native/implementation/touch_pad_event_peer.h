/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
 
#pragma once
 
#include <vector>
#include "core/event/key_event.h"
#include "core/interfaces/native/generated/interface/arkoala_api_generated.h"
 
struct TouchPadEventContactPeer {
    Ark_Int32 id = 0;
    Ark_TouchPadEventPhase phase = ARK_TOUCH_PAD_EVENT_PHASE_BEGIN;
    Ark_Float64 positionX = 0.0;
    Ark_Float64 positionY = 0.0;
};
 
struct TouchPadEventPeer {
    virtual ~TouchPadEventPeer() = default;
 
    Ark_Int64 timestamp = 0;
    Ark_SourceType source = ARK_SOURCE_TYPE_UNKNOWN;
    Ark_SourceTool sourceTool = ARK_SOURCE_TOOL_UNKNOWN;
    Ark_Int32 deviceId = 0;
    Ark_Float64 displayX = 0.0;
    Ark_Float64 displayY = 0.0;
    Ark_Float64 windowX = 0.0;
    Ark_Float64 windowY = 0.0;
    Ark_Float64 x = 0.0;
    Ark_Float64 y = 0.0;
    Ark_Float64 globalDisplayX = 0.0;
    Ark_Float64 globalDisplayY = 0.0;
    Ark_Float64 deviceWidth = 0.0;
    Ark_Float64 deviceHeight = 0.0;
    std::vector<TouchPadEventContactPeer> contacts;
    TouchPadEventContactPeer changedContact;
    Ark_Int32 targetDisplayId = 0;
    std::vector<OHOS::Ace::KeyCode> pressedKeyCodes;
    Ark_EventTarget target = {};
    bool stopPropagation = false;
 
    static TouchPadEventPeer* Create()
    {
        return new TouchPadEventPeer;
    }
};
