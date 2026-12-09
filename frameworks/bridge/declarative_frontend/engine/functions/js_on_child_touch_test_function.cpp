/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "frameworks/bridge/declarative_frontend/engine/functions/js_on_child_touch_test_function.h"

namespace OHOS::Ace::Framework {
void JsOnChildTouchTestFunction::Execute()
{
    JsFunction::Execute();
}

JSRef<JSVal> JsOnChildTouchTestFunction::Execute(const std::vector<NG::TouchTestInfo>& touchInfo)
{
    JSRef<JSArray> infoArray = JSRef<JSArray>::New();
    for (size_t i = 0; i < touchInfo.size(); i++) {
        JSRef<JSVal> info = JSRef<JSObject>::Cast(CreateTouchTestInfo(touchInfo[i]));
        infoArray->SetValueAt(i, info);
    }
    JSRef<JSVal> param = infoArray;
    return JsFunction::ExecuteJS(1, &param);
}

JSRef<JSObject> JsOnChildTouchTestFunction::CreateTouchTestInfo(const NG::TouchTestInfo& info)
{
    JSRef<JSObject> infoObj = JSRef<JSObject>::New();
    auto density = PipelineBase::GetCurrentDensity();
    density = density != 0 ? density : 1.0;
    infoObj->SetProperty<double>("windowX", info.windowPoint.GetX() / density);
    infoObj->SetProperty<double>("windowY", info.windowPoint.GetY() / density);
    infoObj->SetProperty<double>("parentX", info.currentCmpPoint.GetX() / density);
    infoObj->SetProperty<double>("parentY", info.currentCmpPoint.GetY() / density);
    infoObj->SetProperty<double>("x", info.subCmpPoint.GetX() / density);
    infoObj->SetProperty<double>("y", info.subCmpPoint.GetY() / density);
    infoObj->SetPropertyObject("rect", CreateRectangle(info.subRect));
    infoObj->SetProperty<std::string>("id", info.id);
    return infoObj;
}

JSRef<JSObject> JsOnChildTouchTestFunction::CreateRectangle(const NG::RectF& info)
{
    JSRef<JSObject> rectangleObj = JSRef<JSObject>::New();
    auto density = PipelineBase::GetCurrentDensity();
    density = density != 0 ? density : 1.0;
    rectangleObj->SetProperty<double>("x", info.GetX() / density);
    rectangleObj->SetProperty<double>("y", info.GetY() / density);
    rectangleObj->SetProperty<double>("width", info.Width() / density);
    rectangleObj->SetProperty<double>("height", info.Height() / density);
    return rectangleObj;
}
} // namespace OHOS::Ace::Framework
