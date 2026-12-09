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

#include "shape.h"

namespace OHOS::Ace {
namespace {
const char* ANI_SHAPE_NAME = "@ohos.arkui.shape.AnimatableRectShape";

RefPtr<AnimatableShapeRect> GetAnimatableShapeRect(const BasicPeer* peer)
{
    CHECK_NULL_RETURN(peer, nullptr);
    return AceType::DynamicCast<AnimatableShapeRect>(peer->basicShape);
}

void ParseWidthAndHeight(ani_env* env, ani_object object, const RefPtr<AnimatableShapeRect>& shapeRect)
{
    CHECK_NULL_VOID(shapeRect);
    std::optional<CalcDimension> widthOpt;
    std::optional<CalcDimension> heightOpt;
    ani_ref width_ref;
    ani_ref height_ref;
    if (env->Object_GetPropertyByName_Ref(object, "width", &width_ref) == ANI_OK) {
        ParseStringNumberUndefinedObject(env, width_ref, DimensionUnit::VP, widthOpt);
        if (widthOpt.has_value() && widthOpt->IsValid() && !LessNotEqual(widthOpt->Value(), 0.0)) {
            shapeRect->SetWidth(widthOpt.value());
        } else {
            shapeRect->SetWidth(CalcDimension(0.0));
        }
    }
    if (env->Object_GetPropertyByName_Ref(object, "height", &height_ref) == ANI_OK) {
        ParseStringNumberUndefinedObject(env, height_ref, DimensionUnit::VP, heightOpt);
        if (heightOpt.has_value() && heightOpt->IsValid() && !LessNotEqual(heightOpt->Value(), 0.0)) {
            shapeRect->SetHeight(heightOpt.value());
        } else {
            shapeRect->SetHeight(CalcDimension(0.0));
        }
    }
}

void SetRadiusByIndex(const RefPtr<AnimatableShapeRect>& shapeRect, int32_t index, const Radius& radius)
{
    CHECK_NULL_VOID(shapeRect);
    switch (index) {
        case TOP_LEFT_RADIUS: shapeRect->SetTopLeftRadius(radius); break;
        case TOP_RIGHT_RADIUS: shapeRect->SetTopRightRadius(radius); break;
        case BOTTOM_RIGHT_RADIUS: shapeRect->SetBottomRightRadius(radius); break;
        case BOTTOM_LEFT_RADIUS: shapeRect->SetBottomLeftRadius(radius); break;
        default: break;
    }
}

void ParseRadiusArray(ani_env* env, ani_ref arrayRef, const RefPtr<AnimatableShapeRect>& shapeRect)
{
    ani_size length;
    if (ANI_OK != env->Array_GetLength(static_cast<ani_array>(arrayRef), &length) || length == 0) {
        return;
    }
    for (int32_t i = 0; i < static_cast<int32_t>(length); i++) {
        ani_ref pointRef;
        if (ANI_OK != env->Object_CallMethodByName_Ref(
            static_cast<ani_object>(arrayRef), "$_get", "i:Y", &pointRef, (ani_int)i)) {
            break;
        }
        std::optional<CalcDimension> radiusOpt;
        ParseStringNumberUndefinedObject(env, pointRef, DimensionUnit::VP, radiusOpt);
        auto radius = radiusOpt.value_or(CalcDimension());
        if (LessNotEqual(radius.Value(), 0.0)) {
            radius.SetValue(0.0);
        }
        auto newRadius = Radius(Dimension(radius), Dimension(radius));
        SetRadiusByIndex(shapeRect, i, newRadius);
    }
}

void ParseRoundRectRadius(ani_env* env, ani_object aniOption, const RefPtr<AnimatableShapeRect>& shapeRect)
{
    std::optional<CalcDimension> radiusWidthOpt;
    if (ParseStringNumberUndefinedOption(
        env, aniOption, radiusWidthOpt, "radiusWidth", "@ohos.arkui.shape.RoundRectShapeOptions")) {
        auto radiusWidth = radiusWidthOpt.value_or(CalcDimension());
        if (LessNotEqual(radiusWidth.Value(), 0.0)) {
            radiusWidth.SetValue(0.0);
        }
        shapeRect->SetRadiusWidth(radiusWidth);
    }
    std::optional<CalcDimension> radiusHeightOpt;
    if (ParseStringNumberUndefinedOption(
        env, aniOption, radiusHeightOpt, "radiusHeight", "@ohos.arkui.shape.RoundRectShapeOptions")) {
        auto radiusHeight = radiusHeightOpt.value_or(CalcDimension());
        if (LessNotEqual(radiusHeight.Value(), 0.0)) {
            radiusHeight.SetValue(0.0);
        }
        shapeRect->SetRadiusHeight(radiusHeight);
    }
}
}

void ParseRectShapeOptionsRadius(ani_env* env, ani_object aniOption, const RefPtr<AnimatableShapeRect>& shapeRect)
{
    ani_ref params_ref;
    ani_status status;
    if ((status = env->Object_GetPropertyByName_Ref(aniOption, "radius", &params_ref)) != ANI_OK) {
        LOGE("Get radius failed, status:%{public}d", status);
        return;
    }
    if (!GetIsUndefinedObject(env, params_ref) && GetIsArrayObject(env, params_ref)) {
        ParseRadiusArray(env, params_ref, shapeRect);
        return;
    }
    std::optional<CalcDimension> radiusOpt;
    ParseStringNumberUndefinedObject(env, params_ref, DimensionUnit::VP, radiusOpt);
    auto radius = radiusOpt.value_or(CalcDimension());
    if (LessNotEqual(radius.Value(), 0.0)) {
        radius.SetValue(0.0);
    }
    shapeRect->SetRadiusWidth(radius);
    shapeRect->SetRadiusHeight(radius);
}

void ParseShapeOptions(ani_env* env, ani_object aniOption, const RefPtr<AnimatableShapeRect>& shapeRect)
{
    if (IsInstanceOfCls(env, aniOption, "@ohos.arkui.shape.RectShapeOptions")) {
        ParseRectShapeOptionsRadius(env, aniOption, shapeRect);
    } else if (IsInstanceOfCls(env, aniOption, "@ohos.arkui.shape.RoundRectShapeOptions")) {
        ParseRoundRectRadius(env, aniOption, shapeRect);
    }
    ParseWidthAndHeight(env, aniOption, shapeRect);
}

ani_long ANICreateAnimatableRectShape(
    ani_env* env, [[maybe_unused]] ani_object aniClass, [[maybe_unused]] ani_object aniOption)
{
    BasicPeer* shapePeer = new BasicPeer();
    auto shapeRect = AceType::MakeRefPtr<AnimatableShapeRect>();
    if (!GetIsUndefinedObject(env, aniOption)) {
        ParseShapeOptions(env, aniOption, shapeRect);
    }
    shapePeer->basicShape = shapeRect;
    return reinterpret_cast<ani_long>(shapePeer);
}

BasicPeer* GetAnimatableRectShape(ani_env* env, ani_object obj)
{
    ani_long shapeAni;
    if (ANI_OK != env->Object_GetFieldByName_Long(obj, "basicShapeResult", &shapeAni)) {
        return nullptr;
    }
    return reinterpret_cast<BasicPeer*>(shapeAni);
}

ani_object ANIAnimatableRectShapeWidth(
    ani_env* env, [[maybe_unused]] ani_object object, [[maybe_unused]] ani_object aniOption)
{
    if (GetIsUndefinedObject(env, aniOption)) {
        return object;
    }
    BasicPeer* shapeObj = GetAnimatableRectShape(env, object);
    CHECK_NULL_RETURN(shapeObj, object);
    auto shapeRect = GetAnimatableShapeRect(shapeObj);
    CHECK_NULL_RETURN(shapeRect, object);
    CalcDimension width;
    if (!ParseLength(env, object, aniOption, width)) {
        width.SetValue(0.0);
    }
    if (LessNotEqual(width.Value(), 0.0)) {
        width.SetValue(0.0);
    }
    shapeRect->SetWidth(width);
    return object;
}

ani_object ANIAnimatableRectShapeHeight(
    ani_env* env, [[maybe_unused]] ani_object object, [[maybe_unused]] ani_object aniOption)
{
    if (GetIsUndefinedObject(env, aniOption)) {
        return object;
    }
    BasicPeer* shapeObj = GetAnimatableRectShape(env, object);
    CHECK_NULL_RETURN(shapeObj, object);
    auto shapeRect = GetAnimatableShapeRect(shapeObj);
    CHECK_NULL_RETURN(shapeRect, object);
    CalcDimension height;
    if (!ParseLength(env, object, aniOption, height)) {
        height.SetValue(0.0);
    }
    if (LessNotEqual(height.Value(), 0.0)) {
        height.SetValue(0.0);
    }
    shapeRect->SetHeight(height);
    return object;
}

ani_object ANIAnimatableRectShapeSize(
    ani_env* env, [[maybe_unused]] ani_object object, [[maybe_unused]] ani_object aniOption)
{
    if (GetIsUndefinedObject(env, aniOption)) {
        return object;
    }
    BasicPeer* shapeObj = GetAnimatableRectShape(env, object);
    CHECK_NULL_RETURN(shapeObj, object);
    auto shapeRect = GetAnimatableShapeRect(shapeObj);
    CHECK_NULL_RETURN(shapeRect, object);
    CalcDimension width;
    ParseOption(env, aniOption, width, "width", "arkui.component.units.SizeOptions");
    shapeRect->SetWidth(width);
    CalcDimension height;
    ParseOption(env, aniOption, height, "height", "arkui.component.units.SizeOptions");
    shapeRect->SetHeight(height);
    return object;
}

ani_object ANIAnimatableRectShapePosition(
    ani_env* env, [[maybe_unused]] ani_object object, [[maybe_unused]] ani_object aniOption)
{
    if (GetIsUndefinedObject(env, aniOption)) {
        return object;
    }
    BasicPeer* shapeObj = GetAnimatableRectShape(env, object);
    CHECK_NULL_RETURN(shapeObj, object);
    auto shapeRect = GetAnimatableShapeRect(shapeObj);
    CHECK_NULL_RETURN(shapeRect, object);
    CalcDimension dx;
    ParseOption(env, aniOption, dx, "x", "arkui.component.units.Position");
    CalcDimension dy;
    ParseOption(env, aniOption, dy, "y", "arkui.component.units.Position");
    DimensionOffset position(dx, dy);
    shapeRect->SetPosition(position);
    return object;
}

ani_object ANIAnimatableRectShapeOffset(
    ani_env* env, [[maybe_unused]] ani_object object, [[maybe_unused]] ani_object aniOption)
{
    if (GetIsUndefinedObject(env, aniOption)) {
        return object;
    }
    BasicPeer* shapeObj = GetAnimatableRectShape(env, object);
    CHECK_NULL_RETURN(shapeObj, object);
    auto shapeRect = GetAnimatableShapeRect(shapeObj);
    CHECK_NULL_RETURN(shapeRect, object);
    CalcDimension dx;
    ParseOption(env, aniOption, dx, "x", "arkui.component.units.Position");
    CalcDimension dy;
    ParseOption(env, aniOption, dy, "y", "arkui.component.units.Position");
    DimensionOffset position(dx, dy);
    shapeRect->SetOffset(position);
    return object;
}

ani_object ANIAnimatableRectShapeColor(
    ani_env* env, ani_object object, [[maybe_unused]] ani_object aniOption)
{
    if (GetIsUndefinedObject(env, aniOption)) {
        return object;
    }
    OHOS::Ace::Color resourceColor;
    if (!ParseAniColor(env, aniOption, resourceColor)) {
        return object;
    }
    BasicPeer* shapeObj = GetAnimatableRectShape(env, object);
    CHECK_NULL_RETURN(shapeObj, object);
    auto shapeRect = GetAnimatableShapeRect(shapeObj);
    CHECK_NULL_RETURN(shapeRect, object);
    shapeRect->SetColor(resourceColor);
    return object;
}

ani_object ANIAnimatableRectShapeRadiusWidth(
    ani_env* env, ani_object object, [[maybe_unused]] ani_object aniOption)
{
    if (GetIsUndefinedObject(env, aniOption)) {
        return object;
    }
    BasicPeer* shapeObj = GetAnimatableRectShape(env, object);
    CHECK_NULL_RETURN(shapeObj, object);
    auto shapeRect = GetAnimatableShapeRect(shapeObj);
    CHECK_NULL_RETURN(shapeRect, object);
    std::optional<CalcDimension> radiusVal;
    if (!ParseStringNumberUndefinedObject(
        env, static_cast<ani_ref>(aniOption), DimensionUnit::VP, radiusVal)) {
        radiusVal = CalcDimension(0.0);
    }
    auto radiusWidth = radiusVal.value_or(CalcDimension());
    if (LessNotEqual(radiusWidth.Value(), 0.0)) {
        radiusWidth.SetValue(0.0);
    }
    shapeRect->SetRadiusWidth(radiusWidth);
    return object;
}

ani_object ANIAnimatableRectShapeRadiusHeight(
    ani_env* env, ani_object object, [[maybe_unused]] ani_object aniOption)
{
    if (GetIsUndefinedObject(env, aniOption)) {
        return object;
    }
    BasicPeer* shapeObj = GetAnimatableRectShape(env, object);
    CHECK_NULL_RETURN(shapeObj, object);
    auto shapeRect = GetAnimatableShapeRect(shapeObj);
    CHECK_NULL_RETURN(shapeRect, object);
    std::optional<CalcDimension> radiusVal;
    if (!ParseStringNumberUndefinedObject(
        env, static_cast<ani_ref>(aniOption), DimensionUnit::VP, radiusVal)) {
        radiusVal = CalcDimension(0.0);
    }
    auto radiusHeight = radiusVal.value_or(CalcDimension());
    if (LessNotEqual(radiusHeight.Value(), 0.0)) {
        radiusHeight.SetValue(0.0);
    }
    shapeRect->SetRadiusHeight(radiusHeight);
    return object;
}

ani_object ANIAnimatableRectShapeRadius(
    ani_env* env, ani_object object, [[maybe_unused]] ani_object aniOption)
{
    if (GetIsUndefinedObject(env, aniOption)) {
        return object;
    }
    BasicPeer* shapeObj = GetAnimatableRectShape(env, object);
    CHECK_NULL_RETURN(shapeObj, object);
    auto shapeRect = GetAnimatableShapeRect(shapeObj);
    CHECK_NULL_RETURN(shapeRect, object);
    if (GetIsArrayObject(env, static_cast<ani_ref>(aniOption))) {
        ParseRadiusArray(env, static_cast<ani_ref>(aniOption), shapeRect);
    } else {
        std::optional<CalcDimension> radiusVal;
        ParseStringNumberUndefinedObject(
            env, static_cast<ani_ref>(aniOption), DimensionUnit::VP, radiusVal);
        auto radius = radiusVal.value_or(CalcDimension());
        if (LessNotEqual(radius.Value(), 0.0)) {
            radius.SetValue(0.0);
        }
        shapeRect->SetRadiusWidth(radius);
        shapeRect->SetRadiusHeight(radius);
    }
    return object;
}

ani_object AnimatableRectShape::ANIAnimatableRectShapeFromPtr(
    ani_env* env, [[maybe_unused]] ani_object aniClass, ani_long ptr)
{
    return ANIShapeFromPtr<BasicPeer>(env, ptr, ANI_SHAPE_NAME, "basicShapeResult");
}

ani_status AnimatableRectShape::BindAnimatableRectShape(ani_env* env)
{
    ani_class cls;
    if (ANI_OK != env->FindClass(ANI_SHAPE_NAME, &cls)) {
        return ANI_ERROR;
    }

    std::array methods = {
        ani_native_function { "width", nullptr, reinterpret_cast<void*>(ANIAnimatableRectShapeWidth) },
        ani_native_function { "radiusWidth", nullptr, reinterpret_cast<void*>(ANIAnimatableRectShapeRadiusWidth) },
        ani_native_function { "radiusHeight", nullptr, reinterpret_cast<void*>(ANIAnimatableRectShapeRadiusHeight) },
        ani_native_function { "radius", nullptr, reinterpret_cast<void*>(ANIAnimatableRectShapeRadius) },
        ani_native_function { "height", nullptr, reinterpret_cast<void*>(ANIAnimatableRectShapeHeight) },
        ani_native_function { "size", nullptr, reinterpret_cast<void*>(ANIAnimatableRectShapeSize) },
        ani_native_function { "position", nullptr, reinterpret_cast<void*>(ANIAnimatableRectShapePosition) },
        ani_native_function { "offset", nullptr, reinterpret_cast<void*>(ANIAnimatableRectShapeOffset) },
        ani_native_function { "fill", nullptr, reinterpret_cast<void*>(ANIAnimatableRectShapeColor) },
    };
    ani_status tmp = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (ANI_OK != tmp) {
        LOGW("bind AnimatableRectShape methods error, status:%{public}d", tmp);
        return ANI_ERROR;
    }
    std::array staticMethods = {
        ani_native_function { "create", nullptr, reinterpret_cast<void*>(ANICreateAnimatableRectShape) },
        ani_native_function { "nativeDestroy", nullptr,
            reinterpret_cast<void*>(ANIDestroyShape<BasicPeer>) },
    };
    tmp = env->Class_BindStaticNativeMethods(cls, staticMethods.data(), staticMethods.size());
    if (ANI_OK != tmp) {
        LOGW("bind AnimatableRectShape static methods error, status:%{public}d", tmp);
        return ANI_ERROR;
    }
    return ANI_OK;
}
} // namespace OHOS::Ace
