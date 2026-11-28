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

#include "frameworks/bridge/declarative_frontend/jsview/js_animatable_rect_shape.h"

#include "core/common/resource/resource_parse_utils.h"
#include "core/components_ng/base/view_stack_model.h"

namespace OHOS::Ace::Framework {
namespace {
const int32_t LENGTH_RADIUS_ARRAY = 2;
const int32_t LENGTH_ARRAY = 4;
}

void JSAnimatableRectShape::ObjectWidth(const JSCallbackInfo& info)
{
    info.ReturnSelf();
    if (info.Length() < 1) {
        return;
    }

    CalcDimension value;
    RefPtr<ResourceObject> widthResObj;
    if (!SystemProperties::ConfigChangePerform()) {
        if (!ParseJsDimensionVpNG(info[0], value)) {
            value.SetValue(0.0);
        }
    } else {
        if (!ParseJsDimensionVpNG(info[0], value, widthResObj)) {
            value.SetValue(0.0);
        }
    }
    if (LessNotEqual(value.Value(), 0.0)) {
        value.SetValue(0.0);
    }
    if (!basicShape_) {
        return;
    }

    auto animatableRect = AceType::DynamicCast<AnimatableShapeRect>(basicShape_);
    if (!animatableRect) {
        return;
    }

    if (SystemProperties::ConfigChangePerform() && widthResObj) {
        auto&& updateFunc = [](const RefPtr<ResourceObject>& resObj, BasicShape& basicShape) {
            CalcDimension shapeValue;
            ResourceParseUtils::ParseResDimensionVp(resObj, shapeValue);
            if (LessNotEqual(shapeValue.Value(), 0.0)) {
                shapeValue.SetValue(0.0);
            }
            auto& rect = static_cast<AnimatableShapeRect&>(basicShape);
            rect.SetWidth(shapeValue);
        };
        basicShape_->AddResource("shapeAbstract.width", widthResObj, std::move(updateFunc));
    }
    AnimationOption option = ViewStackModel::GetInstance()->GetImplicitAnimationOption();
    animatableRect->SetWidth(value);
}

void JSAnimatableRectShape::ObjectHeight(const JSCallbackInfo& info)
{
    info.ReturnSelf();
    if (info.Length() < 1) {
        return;
    }

    CalcDimension value;
    RefPtr<ResourceObject> heightResObj;
    if (!SystemProperties::ConfigChangePerform()) {
        if (!ParseJsDimensionVpNG(info[0], value)) {
            value.SetValue(0.0);
        }
    } else {
        if (!ParseJsDimensionVpNG(info[0], value, heightResObj)) {
            value.SetValue(0.0);
        }
    }
    if (LessNotEqual(value.Value(), 0.0)) {
        value.SetValue(0.0);
    }
    if (!basicShape_) {
        return;
    }

    auto animatableRect = AceType::DynamicCast<AnimatableShapeRect>(basicShape_);
    if (!animatableRect) {
        return;
    }

    if (SystemProperties::ConfigChangePerform() && heightResObj) {
        auto&& updateFunc = [](const RefPtr<ResourceObject>& resObj, BasicShape& basicShape) {
            CalcDimension shapeValue;
            ResourceParseUtils::ParseResDimensionVp(resObj, shapeValue);
            if (LessNotEqual(shapeValue.Value(), 0.0)) {
                shapeValue.SetValue(0.0);
            }
            auto& rect = static_cast<AnimatableShapeRect&>(basicShape);
            rect.SetHeight(shapeValue);
        };
        basicShape_->AddResource("shapeAbstract.height", heightResObj, std::move(updateFunc));
    }
    AnimationOption option = ViewStackModel::GetInstance()->GetImplicitAnimationOption();
    animatableRect->SetHeight(value);
}

void JSAnimatableRectShape::ObjectRadiusWidth(const JSCallbackInfo& info)
{
    info.ReturnSelf();
    if (info.Length() < 1) {
        return;
    }

    CalcDimension radiusWidth;
    if (!ParseJsDimensionVpNG(info[0], radiusWidth)) {
        radiusWidth.SetValue(0.0);
    }
    if (LessNotEqual(radiusWidth.Value(), 0.0)) {
        radiusWidth.SetValue(0.0);
    }

    auto animatableRect = AceType::DynamicCast<AnimatableShapeRect>(basicShape_);
    if (animatableRect) {
        AnimationOption option = ViewStackModel::GetInstance()->GetImplicitAnimationOption();
        animatableRect->SetRadiusWidth(radiusWidth, option);
    }
}

void JSAnimatableRectShape::ObjectRadiusHeight(const JSCallbackInfo& info)
{
    info.ReturnSelf();
    if (info.Length() < 1) {
        return;
    }

    CalcDimension radiusHeight;
    if (!ParseJsDimensionVpNG(info[0], radiusHeight)) {
        radiusHeight.SetValue(0.0);
    }
    if (LessNotEqual(radiusHeight.Value(), 0.0)) {
        radiusHeight.SetValue(0.0);
    }

    auto animatableRect = AceType::DynamicCast<AnimatableShapeRect>(basicShape_);
    if (animatableRect) {
        AnimationOption option = ViewStackModel::GetInstance()->GetImplicitAnimationOption();
        animatableRect->SetRadiusHeight(radiusHeight, option);
    }
}

void JSAnimatableRectShape::ObjectRadius(const JSCallbackInfo& info)
{
    info.ReturnSelf();
    if (info.Length() < 1) {
        return;
    }

    auto animatableRect = AceType::DynamicCast<AnimatableShapeRect>(basicShape_);
    if (!animatableRect) {
        return;
    }

    if (info[0]->IsNumber() || info[0]->IsString()) {
        SetRadiusWithJsVal(animatableRect, info[0]);
    }

    if (info[0]->IsArray()) {
        SetRadiusWithArrayValue(animatableRect, info[0]);
    }
}

void JSAnimatableRectShape::SetRadiusWithJsVal(
    const RefPtr<AnimatableShapeRect>& shapeRect, const JSRef<JSVal>& jsVal)
{
    CalcDimension value(0.0f);
    if (!ParseJsDimensionVpNG(jsVal, value)) {
        value.SetValue(0.0f);
    }

    if (shapeRect) {
        AnimationOption option = ViewStackModel::GetInstance()->GetImplicitAnimationOption();
        shapeRect->SetRadiusWidth(value, option);
        shapeRect->SetRadiusHeight(value, option);
        return;
    }
}

void JSAnimatableRectShape::SetRadiusWithArrayValue(
    const RefPtr<AnimatableShapeRect>& shapeRect, const JSRef<JSVal>& jsVal)
{
    if (!jsVal->IsArray() || !shapeRect) {
        return;
    }

    JSRef<JSArray> array = JSRef<JSArray>::Cast(jsVal);

    auto length = static_cast<int32_t>(array->Length());
    if (length <= 0) {
        return;
    }
    length = std::min(length, LENGTH_ARRAY);

    for (int32_t i = 0; i < length; i++) {
        JSRef<JSVal> radiusItem = array->GetValueAt(i);
        if (!radiusItem->IsArray()) {
            CalcDimension radiusXYValue(0.0f);
            if (!ParseJsDimensionVpNG(radiusItem, radiusXYValue)) {
                radiusXYValue.SetValue(0.0f);
            }
            SetRadiusValue(shapeRect, radiusXYValue, radiusXYValue, i);
            continue;
        }

        JSRef<JSArray> radiusArray = JSRef<JSArray>::Cast(radiusItem);
        if (radiusArray->Length() != LENGTH_RADIUS_ARRAY) {
            break;
        }
        JSRef<JSVal> radiusX = radiusArray->GetValueAt(0);
        JSRef<JSVal> radiusY = radiusArray->GetValueAt(1);
        CalcDimension radiusXValue(0.0f);
        CalcDimension radiusYValue(0.0f);

        if (!ParseJsDimensionVpNG(radiusX, radiusXValue)) {
            radiusXValue.SetValue(0.0f);
        }
        if (!ParseJsDimensionVpNG(radiusY, radiusYValue)) {
            radiusYValue.SetValue(0.0f);
        }

        SetRadiusValue(shapeRect, radiusXValue, radiusYValue, i);
    }
}

void JSAnimatableRectShape::SetRadiusValue(
    const RefPtr<AnimatableShapeRect>& shapeRect, const CalcDimension& radiusX,
    const CalcDimension& radiusY, int32_t index)
{
    CHECK_NULL_VOID(shapeRect);
    auto newRadius = Ace::Radius(Dimension(radiusX), Dimension(radiusY));
    switch (index) {
        case TOP_LEFT_RADIUS:
            shapeRect->SetTopLeftRadius(newRadius);
            break;
        case TOP_RIGHT_RADIUS:
            shapeRect->SetTopRightRadius(newRadius);
            break;
        case BOTTOM_RIGHT_RADIUS:
            shapeRect->SetBottomRightRadius(newRadius);
            break;
        case BOTTOM_LEFT_RADIUS:
            shapeRect->SetBottomLeftRadius(newRadius);
            break;
        default:
            break;
    }
}

void JSAnimatableRectShape::ConstructorCallback(const JSCallbackInfo& info)
{
    auto jsAnimatableRectShape = AceType::MakeRefPtr<JSAnimatableRectShape>();
    auto animatableRect = AceType::MakeRefPtr<AnimatableShapeRect>();
    AnimationOption option = ViewStackModel::GetInstance()->GetImplicitAnimationOption();

    if (info.Length() > 0 && info[0]->IsObject()) {
        JSRef<JSObject> obj = JSRef<JSObject>::Cast(info[0]);
        CalcDimension width;
        if (ParseJsDimensionVpNG(obj->GetProperty("width"), width) && width.IsValid()) {
            animatableRect->SetWidth(width);
        }

        CalcDimension height;
        if (ParseJsDimensionVpNG(obj->GetProperty("height"), height) && height.IsValid()) {
            animatableRect->SetHeight(height);
        }

        CalcDimension radiusWidth;
        if (ParseJsDimensionVpNG(obj->GetProperty("radiusWidth"), radiusWidth) && radiusWidth.IsValid()) {
            animatableRect->SetRadiusWidth(radiusWidth, option);
        }

        CalcDimension radiusHeight;
        if (ParseJsDimensionVpNG(obj->GetProperty("radiusHeight"), radiusHeight) && radiusHeight.IsValid()) {
            animatableRect->SetRadiusHeight(radiusHeight, option);
        }

        JSRef<JSVal> radius = obj->GetProperty("radius");
        if (radius->IsNumber() || radius->IsString()) {
            SetRadiusWithJsVal(animatableRect, radius);
        }
        if (radius->IsArray()) {
            SetRadiusWithArrayValue(animatableRect, radius);
        }
        info.SetReturnValue(info.This());
    }

    jsAnimatableRectShape->SetBasicShape(animatableRect);
    jsAnimatableRectShape->IncRefCount();
    info.SetReturnValue(AceType::RawPtr(jsAnimatableRectShape));
}

void JSAnimatableRectShape::DestructorCallback(JSAnimatableRectShape* jsAnimatableRectShape)
{
    if (jsAnimatableRectShape != nullptr) {
        jsAnimatableRectShape->DecRefCount();
    }
}

void JSAnimatableRectShape::JSBind(BindingTarget globalObj)
{
    JSClass<JSAnimatableRectShape>::Declare("__AnimatableRectShape__");

    JSClass<JSAnimatableRectShape>::CustomMethod("width", &JSAnimatableRectShape::ObjectWidth);
    JSClass<JSAnimatableRectShape>::CustomMethod("height", &JSAnimatableRectShape::ObjectHeight);
    JSClass<JSAnimatableRectShape>::CustomMethod("size", &JSShapeAbstract::ObjectSize);
    JSClass<JSAnimatableRectShape>::CustomMethod("offset", &JSShapeAbstract::ObjectOffset);
    JSClass<JSAnimatableRectShape>::CustomMethod("radiusWidth", &JSAnimatableRectShape::ObjectRadiusWidth);
    JSClass<JSAnimatableRectShape>::CustomMethod("radiusHeight", &JSAnimatableRectShape::ObjectRadiusHeight);
    JSClass<JSAnimatableRectShape>::CustomMethod("radius", &JSAnimatableRectShape::ObjectRadius);
    JSClass<JSAnimatableRectShape>::CustomMethod("fill", &JSShapeAbstract::ObjectFill);
    JSClass<JSAnimatableRectShape>::CustomMethod("position", &JSShapeAbstract::ObjectPosition);

    JSClass<JSAnimatableRectShape>::InheritAndBind<JSShapeAbstract>(
        globalObj, JSAnimatableRectShape::ConstructorCallback, JSAnimatableRectShape::DestructorCallback);
}

} // namespace OHOS::Ace::Framework
