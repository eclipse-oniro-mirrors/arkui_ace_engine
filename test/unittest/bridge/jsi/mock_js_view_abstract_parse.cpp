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

#include "base/utils/string_utils.h"
#include "frameworks/bridge/declarative_frontend/jsview/js_view_abstract.h"

namespace OHOS::Ace::Framework {

// Link-seam test doubles, same pattern as mock_ark_js_runtime.cpp in this suite: the
// real implementations live in js_view_abstract.cpp, whose full dependency closure is
// not linked into the test binary. Only the statics referenced from
// js_container_span.cpp / js_container_base.cpp are defined here. The two parse
// doubles mirror the real plain-value branches of JSViewAbstract::ParseJsColor /
// ParseJsDimensionVp (number and string values, see js_view_abstract.cpp), so the
// guarded blocks keep production behavior for the plain values used by the tests.
// Resource-object values are not exercised by the tests and return false with a null
// resObj, matching the real early-return paths.

bool JSViewAbstract::ParseJsColor(const JSRef<JSVal>& jsValue, Color& result, RefPtr<ResourceObject>& resObj)
{
    resObj = nullptr;
    if (jsValue->IsNumber()) {
        result = Color(jsValue->ToNumber<uint32_t>());
        return true;
    }
    if (jsValue->IsString()) {
        return Color::ParseColorString(jsValue->ToString(), result);
    }
    return false;
}

bool JSViewAbstract::ParseJsDimensionVp(const JSRef<JSVal>& jsValue, CalcDimension& result,
    RefPtr<ResourceObject>& resObj)
{
    resObj = nullptr;
    if (jsValue->IsNumber()) {
        result = CalcDimension(jsValue->ToNumber<double>(), DimensionUnit::VP);
        return true;
    }
    if (jsValue->IsString()) {
        return StringUtils::StringToCalcDimensionNG(jsValue->ToString(), result, false, DimensionUnit::VP);
    }
    return false;
}

void JSViewAbstract::CompleteResourceObject(JSRef<JSObject>& jsObj)
{
    // Real implementation completes bundle/module/res-id getters of a resource object.
    // The tests never feed resource objects into the guarded blocks (needResObj = false
    // with plain string values), so the seam returns without completing anything.
}

RefPtr<ResourceObject> JSViewAbstract::GetResourceObject(const JSRef<JSObject>& jsObj)
{
    // Real implementation resolves a ResourceObject from the id/bundle/module getters
    // of jsObj; the tests do not carry resource objects, so the seam mirrors the miss
    // path and yields no resource object.
    return nullptr;
}


bool JSViewAbstract::ParseAllBorderRadiuses(JSRef<JSObject>& object, CalcDimension& topLeft,
    CalcDimension& topRight, CalcDimension& bottomLeft, CalcDimension& bottomRight,
    TextBackgroundStyle& textBackgroundStyle)
{
    // Link-seam double for the 6-arg overload declared in js_view_abstract.h:796 and called
    // from the js_container_span.cpp radius branch. Mirrors the plain-value corner parsing of
    // the real implementation (js_view_abstract.cpp:5957) through the seam parse helpers; the
    // resource-object tail is not exercised by the tests (plain values, needResObj = false).
    RefPtr<ResourceObject> resObjTopLeft;
    RefPtr<ResourceObject> resObjTopRight;
    RefPtr<ResourceObject> resObjBottomLeft;
    RefPtr<ResourceObject> resObjBottomRight;
    bool topLeftOk = ParseJsDimensionVp(object->GetProperty("topLeft"), topLeft, resObjTopLeft);
    bool topRightOk = ParseJsDimensionVp(object->GetProperty("topRight"), topRight, resObjTopRight);
    bool bottomLeftOk = ParseJsDimensionVp(object->GetProperty("bottomLeft"), bottomLeft, resObjBottomLeft);
    bool bottomRightOk =
        ParseJsDimensionVp(object->GetProperty("bottomRight"), bottomRight, resObjBottomRight);
    return topLeftOk && topRightOk && bottomLeftOk && bottomRightOk;
}

} // namespace OHOS::Ace::Framework
