/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "frameworks/bridge/declarative_frontend/engine/functions/js_touch_function.h"
#include "frameworks/bridge/declarative_frontend/engine/jsi/nativeModule/arkts_utils.h"

#include "base/log/log.h"
#include "bridge/declarative_frontend/engine/functions/js_common_utils.h"
#include "bridge/declarative_frontend/engine/functions/js_function.h"
#include "bridge/declarative_frontend/engine/jsi/jsi_native_event.h"
#include "frameworks/bridge/declarative_frontend/engine/jsi/nativeModule/arkts_native_frame_node_bridge.h"
#include "frameworks/bridge/declarative_frontend/jsview/js_view_register.h"

namespace OHOS::Ace::Framework {
using namespace OHOS::Ace::Framework::CommonUtils;

JSRef<JSObject> JsTouchFunction::CreateTouchInfo(const TouchLocationInfo& touchInfo)
{
    JSRef<JSObjTemplate> objectTemplate = JSRef<JSObjTemplate>::New();
    objectTemplate->SetInternalFieldCount(1);
    JSRef<JSObject> touchInfoObj = objectTemplate->NewInstance();
    const OHOS::Ace::Offset& globalLocation = touchInfo.GetGlobalLocation();
    const OHOS::Ace::Offset& localLocation = touchInfo.GetLocalLocation();
    const OHOS::Ace::Offset& screenLocation = touchInfo.GetScreenLocation();
    const OHOS::Ace::Offset& globalDisplayLocation = touchInfo.GetGlobalDisplayLocation();
    touchInfoObj->SetProperty<int32_t>("type", static_cast<int32_t>(touchInfo.GetTouchType()));
    touchInfoObj->SetProperty<int32_t>("id", touchInfo.GetFingerId());
    auto density = PipelineBase::GetCurrentDensity();
    density = density != 0 ? density : 1.0;
    touchInfoObj->SetProperty<double>("displayX", screenLocation.GetX() / density);
    touchInfoObj->SetProperty<double>("displayY", screenLocation.GetY() / density);
    touchInfoObj->SetProperty<double>("windowX", globalLocation.GetX() / density);
    touchInfoObj->SetProperty<double>("windowY", globalLocation.GetY() / density);
    touchInfoObj->SetProperty<double>("screenX", globalLocation.GetX() / density);
    touchInfoObj->SetProperty<double>("screenY", globalLocation.GetY() / density);
    touchInfoObj->SetProperty<double>("x", localLocation.GetX() / density);
    touchInfoObj->SetProperty<double>("y", localLocation.GetY() / density);
    touchInfoObj->SetProperty<double>("globalDisplayX", globalDisplayLocation.GetX() / density);
    touchInfoObj->SetProperty<double>("globalDisplayY", globalDisplayLocation.GetY() / density);
    touchInfoObj->SetProperty<double>(
        "pressedTime", static_cast<double>(touchInfo.GetPressedTime().time_since_epoch().count()));
    touchInfoObj->SetProperty<double>("pressure", touchInfo.GetForce() / density);
    touchInfoObj->SetProperty<double>("width", touchInfo.GetWidth() / density);
    touchInfoObj->SetProperty<double>("height", touchInfo.GetHeight() / density);
    touchInfoObj->SetProperty<int32_t>("hand", touchInfo.GetOperatingHand());
    touchInfoObj->SetPropertyObject("getCurrentLocalPosition",
        JSRef<JSFunc>::New<FunctionCallback>(JsGetCurrentLocalPosition));
    auto* touchLocationInfoPtr = new TouchLocationInfo(touchInfo);
    touchInfoObj->Wrap<TouchLocationInfo>(touchLocationInfoPtr, [](void* env, void* nativePtr, void* hint) {
        delete static_cast<TouchLocationInfo*>(nativePtr);
    });
    return touchInfoObj;
}

JSRef<JSObject> JsTouchFunction::CreateJSEventInfo(TouchEventInfo& info)
{
    JSRef<JSObjTemplate> objectTemplate = JSRef<JSObjTemplate>::New();
    objectTemplate->SetInternalFieldCount(1);
    JSRef<JSObject> eventObj = objectTemplate->NewInstance();
    JSRef<JSArray> touchArr = JSRef<JSArray>::New();
    JSRef<JSArray> changeTouchArr = JSRef<JSArray>::New();
    eventObj->SetProperty<double>("source", static_cast<int32_t>(info.GetSourceDevice()));
    eventObj->SetProperty<double>("timestamp", static_cast<double>(info.GetTimeStamp().time_since_epoch().count()));
    auto target = CreateEventTargetObject(info);
    eventObj->SetPropertyObject("target", target);
    eventObj->SetProperty<double>("pressure", info.GetForce());
    eventObj->SetProperty<double>("deviceId", info.GetDeviceId());
    eventObj->SetPropertyObject("preventDefault", JSRef<JSFunc>::New<FunctionCallback>(JsTouchPreventDefault));
    eventObj->SetProperty<double>("tiltX", info.GetTiltX().value_or(0.0f));
    eventObj->SetProperty<double>("tiltY", info.GetTiltY().value_or(0.0f));
    eventObj->SetProperty<double>("rollAngle", info.GetRollAngle().value_or(0.0f));
    eventObj->SetProperty<double>("sourceTool", static_cast<int32_t>(info.GetSourceTool()));
    eventObj->SetProperty<int32_t>("targetDisplayId", info.GetTargetDisplayId());

    const std::list<TouchLocationInfo>& touchList = info.GetTouches();
    uint32_t idx = 0;
    for (const TouchLocationInfo& location : touchList) {
        JSRef<JSObject> element = CreateTouchInfo(location);
        touchArr->SetValueAt(idx++, element);
    }
    eventObj->SetPropertyObject("touches", touchArr);

    idx = 0; // reset index counter
    const std::list<TouchLocationInfo>& changeTouch = info.GetChangedTouches();
    for (const TouchLocationInfo& change : changeTouch) {
        JSRef<JSObject> element = CreateTouchInfo(change);
        changeTouchArr->SetValueAt(idx++, element);
    }
    if (changeTouch.size() > 0) {
        eventObj->SetProperty<int32_t>("type", static_cast<int32_t>(changeTouch.front().GetTouchType()));
    }
    eventObj->SetPropertyObject("changedTouches", changeTouchArr);
    eventObj->SetProperty<double>("axisVertical", 0.0f);
    eventObj->SetProperty<double>("axisHorizontal", 0.0f);
    eventObj->SetProperty<double>("axisPinch", 0.0f);
    eventObj->SetPropertyObject(
        "stopPropagation", JSRef<JSFunc>::New<FunctionCallback>(JsStopPropagation));
    eventObj->SetPropertyObject(
        "getHistoricalPoints", JSRef<JSFunc>::New<FunctionCallback>(JsGetHistoricalPoints));
    eventObj->SetPropertyObject(
        "getModifierKeyState",
        JSRef<JSFunc>::New<FunctionCallback>(NG::ArkTSUtils::JsGetModifierKeyState));
    eventObj->SetPropertyObject("preventDefault", JSRef<JSFunc>::New<FunctionCallback>(JsPreventDefault));
    JsiNativeEvent::Bind(
        eventObj->GetEcmaVM(), eventObj->GetLocalHandle(), std::make_shared<TouchEventInfo>(info));
    return eventObj;
}

void JsTouchFunction::Execute(EcmaVM* vm, TouchEventInfo& info)
{
    // The infoPtr can only be bound to a JS object, and its lifetime belongs to that object.
    // It is not allowed to hold this address elsewhere.
    auto infoPtr = new TouchEventInfo(info);
    auto obj = NG::FrameNodeBridge::CreateTouchEventInfo(vm, infoPtr);
    JSRef<JSVal> param = JSRef<JSVal>::Make(obj);
    JsFunction::ExecuteJS(1, &param);
    info.SetStopPropagation(infoPtr->IsStopPropagation());
    info.SetPreventDefault(infoPtr->IsPreventDefault());
}

} // namespace OHOS::Ace::Framework
