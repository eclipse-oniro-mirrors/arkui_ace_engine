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

#ifndef INTERFACES_NATIVE_NATIVE_TOUCH_PAD_EVENT_H
#define INTERFACES_NATIVE_NATIVE_TOUCH_PAD_EVENT_H

#include "ui_input_event.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumerates the touch pad event phases.
 *
 * @since 26.2.0
 */
typedef enum {
    ARKUI_TOUCH_PAD_EVENT_PHASE_BEGIN = 0,
    ARKUI_TOUCH_PAD_EVENT_PHASE_MOVE = 1,
    ARKUI_TOUCH_PAD_EVENT_PHASE_END = 2,
    ARKUI_TOUCH_PAD_EVENT_PHASE_CANCEL = 3,
} ArkUI_TouchPadEventPhase;

/**
 * @brief Obtains the id of a touch pad contact by index.
 *
 * @param event Indicates the pointer to the current UI input event.
 * @param index Indicates the index of the contact, ranging from 0 to
 *              <b>OH_ArkUI_PointerEvent_GetPointerCount() - 1</b>.
 * @return Returns the contact id; returns -1 if the parameter is invalid, the index is out of range,
 *         or the event is not a touch pad event.
 * @since 26.2.0
 */
int32_t OH_ArkUI_TouchPadEvent_GetIdByIndex(const ArkUI_UIInputEvent* event, uint32_t index);

/**
 * @brief Obtains the phase of a touch pad contact by index.
 *
 * @param event Indicates the pointer to the current UI input event.
 * @param index Indicates the index of the contact, ranging from 0 to
 *              <b>OH_ArkUI_PointerEvent_GetPointerCount() - 1</b>.
 * @return Returns the contact phase as {@link ArkUI_TouchPadEventPhase}; returns -1 if the parameter
 *         is invalid, the index is out of range, or the event is not a touch pad event.
 * @since 26.2.0
 */
int32_t OH_ArkUI_TouchPadEvent_GetPhaseByIndex(const ArkUI_UIInputEvent* event, uint32_t index);

/**
 * @brief Obtains the normalized X coordinate of a touch pad contact by index.
 *
 * @param event Indicates the pointer to the current UI input event.
 * @param index Indicates the index of the contact, ranging from 0 to
 *              <b>OH_ArkUI_PointerEvent_GetPointerCount() - 1</b>.
 * @return Returns the normalized X coordinate [0,1]; returns 0.0 if the parameter is invalid,
 *         the index is out of range, or the event is not a touch pad event.
 * @since 26.2.0
 */
double OH_ArkUI_TouchPadEvent_GetNormalizedPositionXByIndex(
    const ArkUI_UIInputEvent* event, uint32_t index);

/**
 * @brief Obtains the normalized Y coordinate of a touch pad contact by index.
 *
 * @param event Indicates the pointer to the current UI input event.
 * @param index Indicates the index of the contact, ranging from 0 to
 *              <b>OH_ArkUI_PointerEvent_GetPointerCount() - 1</b>.
 * @return Returns the normalized Y coordinate [0,1]; returns 0.0 if the parameter is invalid,
 *         the index is out of range, or the event is not a touch pad event.
 * @since 26.2.0
 */
double OH_ArkUI_TouchPadEvent_GetNormalizedPositionYByIndex(
    const ArkUI_UIInputEvent* event, uint32_t index);

/**
 * @brief Obtains the width of the touchpad.
 *
 * @param event Indicates the pointer to the current UI input event.
 * @return Returns the width of the touchpad, in mm; returns 0.0 if the parameter is invalid
 *         or the event is not a touch pad event.
 * @since 26.1.0
 */
double OH_ArkUI_TouchPadEvent_GetDeviceWidth(const ArkUI_UIInputEvent* event);

/**
 * @brief Obtains the height of the touchpad.
 *
 * @param event Indicates the pointer to the current UI input event.
 * @return Returns the height of the touchpad, in mm; returns 0.0 if the parameter is invalid
 *         or the event is not a touch pad event.
 * @since 26.1.0
 */
double OH_ArkUI_TouchPadEvent_GetDeviceHeight(const ArkUI_UIInputEvent* event);

#ifdef __cplusplus
}
#endif

#endif /* INTERFACES_NATIVE_NATIVE_TOUCH_PAD_EVENT_H */
