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

#include "core/event/event_info_convertor.h"

#include "test/mock/frameworks/core/event/mock_event_info_convertor.h"

namespace OHOS::Ace::NG {
namespace {
bool g_isMouse2TouchEventXcomponentAndWebOnly = false;
} // namespace

void MockEventInfoConvertor::SetMouse2TouchEventXcomponentAndWebOnly(bool enabled)
{
    g_isMouse2TouchEventXcomponentAndWebOnly = enabled;
}

bool MockEventInfoConvertor::GetMouse2TouchEventXcomponentAndWebOnly()
{
    return g_isMouse2TouchEventXcomponentAndWebOnly;
}

// Link-time mock of EventInfoConvertor: compiled into unit test targets to shadow the
// default stub linked from ace_components_event, so tests can control
// IsMouse2TouchEventXcomponentAndWebOnly via MockEventInfoConvertor. The other methods
// keep the stub's default results.
EventInfoConvertor::Mouse2TouchEventModeResult EventInfoConvertor::IsCompatibleFromFeatureManager(
    const std::string& matchedMode)
{
    return Mouse2TouchEventModeResult::INIT_FAILED;
}

bool EventInfoConvertor::IsMouse2TouchEventXcomponentAndWebOnly()
{
    return MockEventInfoConvertor::GetMouse2TouchEventXcomponentAndWebOnly();
}

bool EventInfoConvertor::ConvertMouseToTouchIfNeeded(const MouseInfo& mouseInfo, TouchEventInfo& touchEventInfo)
{
    return false;
}

bool EventInfoConvertor::IsTouchEventNeedAbandoned(const TouchEventInfo& touchEventInfo)
{
    return false;
}

bool EventInfoConvertor::IsAppDevelopedForPC()
{
    return false;
}

EventInfoConvertor::Mouse2TouchEventModeResult EventInfoConvertor::GetRightMouse2LongPressConfig(
    bool& outEnabled, std::vector<std::string>& outComponents)
{
    return Mouse2TouchEventModeResult::NOT_FOUND;
}

bool EventInfoConvertor::IsRightMouseMappingEnabled(bool& outEnabled, std::vector<std::string>& outComponents)
{
    return false;
}
} // namespace OHOS::Ace::NG
