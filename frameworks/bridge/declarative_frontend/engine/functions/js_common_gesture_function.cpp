/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "frameworks/bridge/declarative_frontend/engine/functions/js_common_gesture_function.h"

#include "frameworks/bridge/declarative_frontend/engine/js_types.h"

namespace OHOS::Ace::Framework {

JSRef<JSObject> JsCommonGestureFunction::GetTapLocation(const FingerInfo& fingerInfo)
{
    JSRef<JSObjTemplate> objectTemplate = JSRef<JSObjTemplate>::New();
    objectTemplate->SetInternalFieldCount(1);
    JSRef<JSObject> tapLocation = objectTemplate->NewInstance();
    const OHOS::Ace::Offset& localOffset = fingerInfo.localLocation_;
    const OHOS::Ace::Offset& globalOffset = fingerInfo.globalLocation_;
    const OHOS::Ace::Offset& screenOffset = fingerInfo.screenLocation_;
    const OHOS::Ace::Offset& globalDisplayLocation = fingerInfo.globalDisplayLocation_;
    auto density = PipelineBase::GetCurrentDensity();
    density = density != 0 ? density : 1.0;
    tapLocation->SetProperty<double>("windowX", globalOffset.GetX() / density);
    tapLocation->SetProperty<double>("windowY", globalOffset.GetY() / density);
    tapLocation->SetProperty<double>("x", localOffset.GetX() / density);
    tapLocation->SetProperty<double>("y", localOffset.GetY() / density);
    tapLocation->SetProperty<double>("displayX", screenOffset.GetX() / density);
    tapLocation->SetProperty<double>("displayY", screenOffset.GetY() / density);
    tapLocation->SetProperty<double>("globalDisplayX", globalDisplayLocation.GetX() / density);
    tapLocation->SetProperty<double>("globalDisplayY", globalDisplayLocation.GetY() / density);
    tapLocation->SetPropertyObject("getCurrentLocalPosition",
        JSRef<JSFunc>::New<FunctionCallback>(JsGetCurrentLocalPositionForFinger));
    auto* fingerInfoPtr = new FingerInfo(fingerInfo);
    tapLocation->Wrap<FingerInfo>(fingerInfoPtr, [](void* env, void* nativePtr, void* hint) {
        delete static_cast<FingerInfo*>(nativePtr);
    });

    return tapLocation;
}

} // namespace OHOS::Ace::Framework
