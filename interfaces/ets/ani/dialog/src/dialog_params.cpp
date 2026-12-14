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

#include "dialog_params.h"

#include <cmath>
#include <map>

#include "core/common/ace_engine.h"
#include "core/common/ace_application_info.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/event/click_event.h"
#include "core/interfaces/native/implementation/frame_node_peer_impl.h"
#include "core/interfaces/native/implementation/transition_effect_peer_impl.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "dialog_controller.h"
#include "frameworks/base/error/error_code.h"
#include "frameworks/base/image/image_color_filter.h"
#include "frameworks/core/interfaces/native/implementation/color_filter_peer.h"

#include "prompt_action_params.h"
#include "prompt_action_utils.h"

constexpr int32_t PRIMARY_BUTTON_COUNT_MAX = 1;
constexpr int32_t CALLBACK_ERRORCODE_CANCEL = 2;
constexpr float DEFAULT_AVOID_DISTANCE = 16.0f;

namespace OHOS::Ace::Ani {

namespace {

const std::map<ani_int, OHOS::Ace::BorderStyle> BORDER_STYLE_MAP = {
    { 0, OHOS::Ace::BorderStyle::SOLID },
    { 1, OHOS::Ace::BorderStyle::DASHED },
    { 2, OHOS::Ace::BorderStyle::DOTTED },
};

void GetClickAction(ani_env* env, ani_object object, const char* name, RefPtr<NG::ClickEvent>& action)
{
    std::function<void()> callback;
    if (GetFunctionParam(env, object, name, callback)) {
        auto gestureCallback = [cb = std::move(callback)](GestureEvent& info) mutable { cb(); };
        action = AceType::MakeRefPtr<NG::ClickEvent>(std::move(gestureCallback));
    }
}

bool GetThemeColorMode(ani_env* env, ani_object object, OHOS::Ace::ThemeColorMode& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "colorMode", "arkui.component.common.ThemeColorMode", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::ThemeColorMode>(resultInt);
    return true;
}

bool GetAdaptiveColor(ani_env* env, ani_object object, OHOS::Ace::AdaptiveColor& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "adaptiveColor", "arkui.component.common.AdaptiveColor", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::AdaptiveColor>(resultInt);
    return true;
}

bool GetGrayscale(ani_env* env, ani_object object, std::vector<float>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "grayscale", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    ani_size length;
    ani_tuple_value resultObj = static_cast<ani_tuple_value>(resultRef);
    status = env->TupleValue_GetNumberOfItems(resultObj, &length);
    if (status != ANI_OK) {
        return false;
    }

    std::vector<float> floatArray;
    for (int i = 0; i < int(length); i++) {
        ani_ref itemRef;
        status = env->Object_GetFieldByName_Ref(resultObj, ("$" + std::to_string(i)).c_str(), &itemRef);
        if (status != ANI_OK) {
            continue;
        }

        double itemValue = 0.0;
        if (GetDoubleParam(env, itemRef, itemValue)) {
            floatArray.emplace_back(static_cast<float>(itemValue));
        }
    }
    result = floatArray;
    return true;
}

bool GetBlurOptions(ani_env* env, ani_object object, OHOS::Ace::BlurOption& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "blurOptions", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    ani_object resultObj = static_cast<ani_object>(resultRef);
    if (!IsClassObject(env, resultObj, "arkui.component.common.BlurOptions")) {
        return false;
    }

    std::vector<float> grayscale;
    if (!GetGrayscale(env, resultObj, grayscale)) {
        return false;
    }
    result.grayscale = grayscale;
    return true;
}

bool GetBlurStyleActivePolicy(ani_env* env, ani_object object, OHOS::Ace::BlurStyleActivePolicy& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "policy", "arkui.component.common.BlurStyleActivePolicy", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::BlurStyleActivePolicy>(resultInt);
    return true;
}

bool GetBackgroundBlurStyleOptions(ani_env* env, ani_object object,
    std::optional<OHOS::Ace::BlurStyleOption>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "backgroundBlurStyleOptions", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    ani_object resultObj = static_cast<ani_object>(resultRef);
    if (!IsClassObject(env, resultObj, "arkui.component.common.BackgroundBlurStyleOptions")) {
        return false;
    }

    OHOS::Ace::BlurStyleOption blurStyleOption;
    GetThemeColorMode(env, resultObj, blurStyleOption.colorMode);
    GetAdaptiveColor(env, resultObj, blurStyleOption.adaptiveColor);
    GetDoubleParam(env, resultObj, "scale", blurStyleOption.scale);
    GetBlurOptions(env, resultObj, blurStyleOption.blurOption);
    GetBlurStyleActivePolicy(env, resultObj, blurStyleOption.policy);
    if (GetResourceColorParam(env, resultObj, "inactiveColor", blurStyleOption.inactiveColor)) {
        blurStyleOption.isValidColor = true;
    }
    result = std::make_optional<OHOS::Ace::BlurStyleOption>(blurStyleOption);
    return true;
}

bool GetBackgroundEffectOptions(ani_env* env, ani_object object,
    std::optional<OHOS::Ace::EffectOption>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "backgroundEffect", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    ani_object resultObj = static_cast<ani_object>(resultRef);
    if (!IsClassObject(env, resultObj, "arkui.component.common.BackgroundEffectOptions")) {
        return false;
    }

    OHOS::Ace::EffectOption effectOption;
    double radius = 0.0;
    ani_double aniRadius;
    status = env->Object_GetPropertyByName_Double(resultObj, "radius", &aniRadius);
    if (status == ANI_OK) {
        radius = static_cast<double>(aniRadius);
    }
    radius = OHOS::Ace::LessNotEqual(radius, 0.0f) ? 0.0f : radius;
    effectOption.radius = OHOS::Ace::CalcDimension(radius, OHOS::Ace::DimensionUnit::VP);

    double saturation = 1.0;
    GetDoubleParam(env, resultObj, "saturation", saturation);
    effectOption.saturation = (OHOS::Ace::GreatNotEqual(saturation, 0.0f) || OHOS::Ace::NearZero(saturation)) ?
        saturation : 1.0f;

    double brightness = 1.0;
    GetDoubleParam(env, resultObj, "brightness", brightness);
    effectOption.brightness = (OHOS::Ace::GreatNotEqual(brightness, 0.0f) || OHOS::Ace::NearZero(brightness)) ?
        brightness : 1.0f;

    GetResourceColorParam(env, resultObj, "color", effectOption.color);
    GetAdaptiveColor(env, resultObj, effectOption.adaptiveColor);
    GetBlurOptions(env, resultObj, effectOption.blurOption);
    GetBlurStyleActivePolicy(env, resultObj, effectOption.policy);
    if (GetResourceColorParam(env, resultObj, "inactiveColor", effectOption.inactiveColor)) {
        effectOption.isValidColor = true;
    }
    result = std::make_optional<OHOS::Ace::EffectOption>(effectOption);
    return true;
}

bool GetTransitionEffectParam(ani_env* env, ani_object object, const char* name,
    OHOS::Ace::RefPtr<OHOS::Ace::NG::ChainedTransitionEffect>& result)
{
    int64_t transitionEffectPtr = 0;
    if (!GetInt64Param(env, object, name, transitionEffectPtr)) {
        return false;
    }

    Ark_TransitionEffect transitionEffect = (Ark_TransitionEffect)transitionEffectPtr;
    CHECK_NULL_RETURN(transitionEffect, false);
    CHECK_NULL_RETURN(transitionEffect->handler, false);
    result = transitionEffect->handler;
    return true;
}

bool GetColorFilterEffect(ani_env* env, ani_object object, std::vector<float>& result)
{
    int64_t colorFilterPtr = 0;
    if (!GetInt64Param(env, object, "colorFilterEffect", colorFilterPtr)) {
        return false;
    }

    Ark_ColorFilter colorFilter = (Ark_ColorFilter)colorFilterPtr;
    CHECK_NULL_RETURN(colorFilter, false);
    if (colorFilter->GetColorFilterMatrix().size() == OHOS::Ace::ImageColorFilter::COLOR_FILTER_MATRIX_SIZE) {
        result = colorFilter->GetColorFilterMatrix();
    }
    return true;
}

} // namespace

bool GetDialogButton(ani_env* env, ani_object object, OHOS::Ace::ButtonInfo& result)
{
    if (!IsClassObject(env, object, "@ohos.arkui.dialog.dialog.DialogButton")) {
        return false;
    }

    GetResourceStrParam(env, object, "value", result.text);
    GetClickAction(env, object, "action", result.action);
    GetBoolParam(env, object, "enabled", result.enabled);
    GetBoolParam(env, object, "defaultFocus", result.defaultFocus);
    GetBoolParam(env, object, "primary", result.isPrimary);

    OHOS::Ace::Color fontColor;
    if (GetResourceColorParam(env, object, "fontColor", fontColor)) {
        result.fontColor = fontColor;
        result.textColor = fontColor.ColorToString();
    }
    OHOS::Ace::Color bgColor;
    if (GetResourceColorParam(env, object, "backgroundColor", bgColor)) {
        result.backgroundColor = bgColor;
        result.isBgColorSetted = true;
        result.bgColor = bgColor;
    }
    return true;
}

bool GetDialogButtons(ani_env* env, ani_object object, std::vector<OHOS::Ace::ButtonInfo>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "buttons", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef) || !IsArrayObject(env, resultRef)) {
        return false;
    }

    ani_size length;
    ani_array resultObj = static_cast<ani_array>(resultRef);
    status = env->Array_GetLength(resultObj, &length);
    if (status != ANI_OK) {
        return false;
    }

    std::vector<OHOS::Ace::ButtonInfo> buttonArray;
    for (int i = 0; i < int(length); i++) {
        ani_ref itemRef;
        status = env->Array_Get(resultObj, (ani_size)i, &itemRef);
        if (status != ANI_OK) {
            continue;
        }

        OHOS::Ace::ButtonInfo button;
        if (GetDialogButton(env, static_cast<ani_object>(itemRef), button)) {
            buttonArray.emplace_back(button);
        }
    }

    std::function<bool(OHOS::Ace::ButtonInfo)> isPrimary = [](OHOS::Ace::ButtonInfo button) {
        return button.isPrimary;
    };
    int32_t primaryButtonCount = std::count_if(buttonArray.begin(), buttonArray.end(), isPrimary);
    if (primaryButtonCount > PRIMARY_BUTTON_COUNT_MAX) {
        for (auto& button : buttonArray) {
            button.isPrimary = false;
        }
    }
    result = buttonArray;
    return true;
}

bool GetDialogSheets(ani_env* env, ani_object object, std::vector<OHOS::Ace::ActionSheetInfo>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "sheets", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef) || !IsArrayObject(env, resultRef)) {
        return false;
    }

    ani_size length;
    ani_array resultObj = static_cast<ani_array>(resultRef);
    status = env->Array_GetLength(resultObj, &length);
    if (status != ANI_OK) {
        return false;
    }

    std::vector<OHOS::Ace::ActionSheetInfo> sheetArray;
    for (int i = 0; i < int(length); i++) {
        ani_ref itemRef;
        status = env->Array_Get(resultObj, (ani_size)i, &itemRef);
        if (status != ANI_OK) {
            continue;
        }
        if (IsUndefinedObject(env, itemRef)) {
            continue;
        }

        ani_object sheetObj = static_cast<ani_object>(itemRef);
        if (!IsClassObject(env, sheetObj, "@ohos.arkui.dialog.dialog.DialogSheet")) {
            continue;
        }

        OHOS::Ace::ActionSheetInfo sheetInfo;
        GetResourceStrParam(env, sheetObj, "title", sheetInfo.title);
        GetResourceStrParam(env, sheetObj, "icon", sheetInfo.icon);
        GetClickAction(env, sheetObj, "action", sheetInfo.action);
        if (sheetInfo.IsValid()) {
            sheetArray.emplace_back(sheetInfo);
        }
    }
    result = sheetArray;
    return true;
}

bool GetDialogMessage(ani_env* env, ani_object object, OHOS::Ace::DialogProperties& dialogProps)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "message", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    ani_object messageObj = static_cast<ani_object>(resultRef);
    if (!IsClassObject(env, messageObj, "@ohos.arkui.dialog.dialog.DialogMessage")) {
        return false;
    }

    GetResourceStrParam(env, messageObj, "content", dialogProps.content);
    int32_t wordBreak = 0;
    if (GetEnumInt(env, messageObj, "wordBreak", "arkui.component.enums.WordBreak", wordBreak)) {
        dialogProps.wordBreak = static_cast<OHOS::Ace::WordBreak>(wordBreak);
    }
    return true;
}

bool GetDialogAlignment(ani_env* env, ani_object object, OHOS::Ace::DialogAlignment& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "alignment", "@ohos.arkui.dialog.DialogBaseAlignment", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::DialogAlignment>(resultInt);
    return true;
}

bool GetDialogMaskRect(ani_env* env, ani_object object, std::optional<OHOS::Ace::DimensionRect>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "maskRect", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    OHOS::Ace::DimensionRect maskRect;
    ani_object resultObj = static_cast<ani_object>(resultRef);
    OHOS::Ace::CalcDimension dx;
    GetLengthParam(env, resultObj, "x", dx);
    OHOS::Ace::CalcDimension dy;
    GetLengthParam(env, resultObj, "y", dy);
    OHOS::Ace::CalcDimension width;
    GetLengthParam(env, resultObj, "width", width);
    OHOS::Ace::CalcDimension height;
    GetLengthParam(env, resultObj, "height", height);
    maskRect.SetOffset(OHOS::Ace::DimensionOffset(dx, dy));
    maskRect.SetSize(OHOS::Ace::DimensionSize(width, height));
    result = std::make_optional<OHOS::Ace::DimensionRect>(maskRect);
    return true;
}

bool GetKeyboardAvoidModeParam(ani_env* env, ani_object object, OHOS::Ace::KeyboardAvoidMode& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "keyboardAvoidMode", "arkui.component.common.KeyboardAvoidMode", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::KeyboardAvoidMode>(resultInt);
    return true;
}

bool GetKeyboardAvoidDistanceParam(ani_env* env, ani_object object,
    std::optional<OHOS::Ace::Dimension>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "keyboardAvoidDistance", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    ani_double aniValue;
    ani_object resultObj = static_cast<ani_object>(resultRef);
    status = env->Object_GetPropertyByName_Double(resultObj, "value", &aniValue);
    if (status != ANI_OK) {
        return false;
    }

    int32_t unit = 0;
    if (!GetEnumInt(env, resultObj, "unit", "arkui.Graphics.LengthUnit", unit)) {
        return false;
    }

    double value = static_cast<double>(aniValue);
    auto dimensionUnit = static_cast<OHOS::Ace::DimensionUnit>(unit);
    if (OHOS::Ace::GreatOrEqual(value, 0.0) && dimensionUnit >= OHOS::Ace::DimensionUnit::PX &&
        dimensionUnit <= OHOS::Ace::DimensionUnit::CALC && dimensionUnit != OHOS::Ace::DimensionUnit::PERCENT) {
        result = OHOS::Ace::Dimension(value, dimensionUnit);
    } else {
        result = OHOS::Ace::Dimension(DEFAULT_AVOID_DISTANCE, OHOS::Ace::DimensionUnit::VP);
    }
    return true;
}

bool GetLevelModeParam(ani_env* env, ani_object object, OHOS::Ace::LevelMode& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "levelMode", "@ohos.promptAction.LevelMode", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::LevelMode>(resultInt);
    return true;
}

bool GetImmersiveModeParam(ani_env* env, ani_object object, OHOS::Ace::ImmersiveMode& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "immersiveMode", "@ohos.promptAction.ImmersiveMode", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::ImmersiveMode>(resultInt);
    return true;
}

bool GetDisplayModeInSubWindowParam(ani_env* env, ani_object object,
    OHOS::Ace::DialogDisplayModeInSubWindow& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "displayModeInSubWindow", "arkui.component.enums.DialogDisplayMode", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::DialogDisplayModeInSubWindow>(resultInt);
    return true;
}

bool GetDistortionModeParam(ani_env* env, ani_object object, std::optional<OHOS::Ace::DistortionMode>& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "distortionMode", "arkui.component.common.DistortionMode", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::DistortionMode>(resultInt);
    return true;
}

bool GetEdgeLightModeParam(ani_env* env, ani_object object, std::optional<OHOS::Ace::EdgeLightMode>& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "edgeLightMode", "arkui.component.common.EdgeLightMode", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::EdgeLightMode>(resultInt);
    return true;
}

bool GetHandednessFollowMode(ani_env* env, ani_object object,
    std::optional<OHOS::Ace::NG::HandednessFollowMode>& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "adaptToHandedness", "@ohos.arkui.dialog.HandednessFollowMode", resultInt)) {
        return false;
    }
    result = static_cast<OHOS::Ace::NG::HandednessFollowMode>(resultInt);
    return true;
}

void UpdateDialogAlignment(OHOS::Ace::DialogAlignment& alignment)
{
    bool isRtl = OHOS::Ace::AceApplicationInfo::GetInstance().IsRightToLeft();
    if (alignment == OHOS::Ace::DialogAlignment::TOP_START) {
        if (isRtl) {
            alignment = OHOS::Ace::DialogAlignment::TOP_END;
        }
    } else if (alignment == OHOS::Ace::DialogAlignment::TOP_END) {
        if (isRtl) {
            alignment = OHOS::Ace::DialogAlignment::TOP_START;
        }
    } else if (alignment == OHOS::Ace::DialogAlignment::CENTER_START) {
        if (isRtl) {
            alignment = OHOS::Ace::DialogAlignment::CENTER_END;
        }
    } else if (alignment == OHOS::Ace::DialogAlignment::CENTER_END) {
        if (isRtl) {
            alignment = OHOS::Ace::DialogAlignment::CENTER_START;
        }
    } else if (alignment == OHOS::Ace::DialogAlignment::BOTTOM_START) {
        if (isRtl) {
            alignment = OHOS::Ace::DialogAlignment::BOTTOM_END;
        }
    } else if (alignment == OHOS::Ace::DialogAlignment::BOTTOM_END) {
        if (isRtl) {
            alignment = OHOS::Ace::DialogAlignment::BOTTOM_START;
        }
    }
}

bool GetOnLanguageChange(OHOS::Ace::DialogProperties& dialogProps)
{
    auto onLanguageChange = [shadow = dialogProps.shadow, alignment = dialogProps.alignment,
        offset = dialogProps.offset, maskRect = dialogProps.maskRect,
        updateAlignment = UpdateDialogAlignment](OHOS::Ace::DialogProperties& dialogProps) {
        bool isRtl = OHOS::Ace::AceApplicationInfo::GetInstance().IsRightToLeft();
        if (shadow.has_value()) {
            OHOS::Ace::Shadow newShadow = shadow.value();
            double offsetX = isRtl ? newShadow.GetOffset().GetX() * (-1) : newShadow.GetOffset().GetX();
            newShadow.SetOffsetX(offsetX);
            dialogProps.shadow = newShadow;
        }

        OHOS::Ace::DialogAlignment newAlignment = alignment;
        updateAlignment(newAlignment);
        dialogProps.alignment = newAlignment;

        OHOS::Ace::DimensionOffset newOffset = offset;
        OHOS::Ace::Dimension offsetX = isRtl ? newOffset.GetX() * (-1) : newOffset.GetX();
        newOffset.SetX(offsetX);
        dialogProps.offset = newOffset;

        if (maskRect.has_value()) {
            OHOS::Ace::DimensionRect newMaskRect = maskRect.value();
            auto rectOffset = newMaskRect.GetOffset();
            OHOS::Ace::Dimension offsetX = isRtl ? rectOffset.GetX() * (-1) : rectOffset.GetX();
            rectOffset.SetX(offsetX);
            newMaskRect.SetOffset(rectOffset);
            dialogProps.maskRect = newMaskRect;
        }
    };
    dialogProps.onLanguageChange = onLanguageChange;
    return true;
}

bool GetBaseBorderStyle(ani_env* env, ani_object object, OHOS::Ace::BorderStyle& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, "arkui.component.enums.BorderStyle", resultInt)) {
        return false;
    }

    auto iter = BORDER_STYLE_MAP.find(resultInt);
    if (iter != BORDER_STYLE_MAP.end()) {
        result = iter->second;
        return true;
    }
    result = OHOS::Ace::BorderStyle::SOLID;
    return true;
}

bool GetBaseBorderStyle(ani_env* env, ani_object object, const char* name, OHOS::Ace::BorderStyle& result)
{
    int32_t resultInt = 0;
    if (!GetEnumInt(env, object, name, "arkui.component.enums.BorderStyle", resultInt)) {
        return false;
    }

    auto iter = BORDER_STYLE_MAP.find(resultInt);
    if (iter != BORDER_STYLE_MAP.end()) {
        result = iter->second;
        return true;
    }
    result = OHOS::Ace::BorderStyle::SOLID;
    return true;
}

bool GetCornerRadius(ani_env* env, ani_object object, std::optional<OHOS::Ace::NG::BorderRadiusProperty>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "borderRadius", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    OHOS::Ace::CalcDimension dimension;
    if (GetDimensionParam(env, resultRef, dimension)) {
        result = OHOS::Ace::NG::BorderRadiusProperty(dimension);
        return true;
    }

    ani_object resultObj = static_cast<ani_object>(resultRef);
    OHOS::Ace::NG::BorderRadiusProperty borderRadius;
    OHOS::Ace::CalcDimension topLeft;
    if (GetDimensionParam(env, resultObj, "topLeft", topLeft)) {
        borderRadius.radiusTopLeft = topLeft;
    }

    OHOS::Ace::CalcDimension topRight;
    if (GetDimensionParam(env, resultObj, "topRight", topRight)) {
        borderRadius.radiusTopRight = topRight;
    }

    OHOS::Ace::CalcDimension bottomLeft;
    if (GetDimensionParam(env, resultObj, "bottomLeft", bottomLeft)) {
        borderRadius.radiusBottomLeft = bottomLeft;
    }

    OHOS::Ace::CalcDimension bottomRight;
    if (GetDimensionParam(env, resultObj, "bottomRight", bottomRight)) {
        borderRadius.radiusBottomRight = bottomRight;
    }
    borderRadius.multiValued = true;
    result = std::make_optional<OHOS::Ace::NG::BorderRadiusProperty>(borderRadius);
    return true;
}

bool GetBorderWidth(ani_env* env, ani_object object, std::optional<OHOS::Ace::NG::BorderWidthProperty>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "borderWidth", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    ani_object resultObj = static_cast<ani_object>(resultRef);
    OHOS::Ace::CalcDimension dimension;
    if (GetDimensionParam(env, resultObj, dimension)) {
        result = OHOS::Ace::NG::BorderWidthProperty({ dimension, dimension, dimension, dimension });
        return true;
    }

    OHOS::Ace::NG::BorderWidthProperty borderWidth;
    OHOS::Ace::CalcDimension left;
    if (GetDimensionParam(env, resultObj, "left", left)) {
        borderWidth.leftDimen = left;
    }

    OHOS::Ace::CalcDimension right;
    if (GetDimensionParam(env, resultObj, "right", right)) {
        borderWidth.rightDimen = right;
    }

    OHOS::Ace::CalcDimension top;
    if (GetDimensionParam(env, resultObj, "top", top)) {
        borderWidth.topDimen = top;
    }

    OHOS::Ace::CalcDimension bottom;
    if (GetDimensionParam(env, resultObj, "bottom", bottom)) {
        borderWidth.bottomDimen = bottom;
    }
    borderWidth.multiValued = true;
    result = std::make_optional<OHOS::Ace::NG::BorderWidthProperty>(borderWidth);
    return true;
}

bool GetBorderColor(ani_env* env, ani_object object, std::optional<OHOS::Ace::NG::BorderColorProperty>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "borderColor", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    OHOS::Ace::NG::BorderColorProperty borderColor;
    OHOS::Ace::Color color;
    if (GetResourceColorParam(env, resultRef, color)) {
        borderColor.SetColor(color);
        result = std::make_optional<OHOS::Ace::NG::BorderColorProperty>(borderColor);
        return true;
    }

    ani_object resultObj = static_cast<ani_object>(resultRef);
    OHOS::Ace::Color left;
    if (GetResourceColorParam(env, resultObj, "left", left)) {
        borderColor.leftColor = left;
    }

    OHOS::Ace::Color right;
    if (GetResourceColorParam(env, resultObj, "right", right)) {
        borderColor.rightColor = right;
    }

    OHOS::Ace::Color top;
    if (GetResourceColorParam(env, resultObj, "top", top)) {
        borderColor.topColor = top;
    }

    OHOS::Ace::Color bottom;
    if (GetResourceColorParam(env, resultObj, "bottom", bottom)) {
        borderColor.bottomColor = bottom;
    }
    borderColor.multiValued = true;
    result = std::make_optional<OHOS::Ace::NG::BorderColorProperty>(borderColor);
    return true;
}

bool GetBorderStyle(ani_env* env, ani_object object, std::optional<OHOS::Ace::NG::BorderStyleProperty>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "borderStyle", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    ani_object resultObj = static_cast<ani_object>(resultRef);
    OHOS::Ace::BorderStyle style;
    if (GetBaseBorderStyle(env, resultObj, style)) {
        result = OHOS::Ace::NG::BorderStyleProperty({ style, style, style, style });
        return true;
    }

    OHOS::Ace::NG::BorderStyleProperty borderStyle;
    OHOS::Ace::BorderStyle left;
    if (GetBaseBorderStyle(env, resultObj, "left", left)) {
        borderStyle.styleLeft = left;
    }

    OHOS::Ace::BorderStyle right;
    if (GetBaseBorderStyle(env, resultObj, "right", right)) {
        borderStyle.styleRight = right;
    }

    OHOS::Ace::BorderStyle top;
    if (GetBaseBorderStyle(env, resultObj, "top", top)) {
        borderStyle.styleTop = top;
    }

    OHOS::Ace::BorderStyle bottom;
    if (GetBaseBorderStyle(env, resultObj, "bottom", bottom)) {
        borderStyle.styleBottom = bottom;
    }
    borderStyle.multiValued = true;
    result = std::make_optional<OHOS::Ace::NG::BorderStyleProperty>(borderStyle);
    return true;
}

bool GetDialogOnWillDismiss(ani_env* env, ani_object object,
    std::function<void(const int32_t& reason, const int32_t& instanceId)>& result)
{
    ani_ref resultRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "onWillDismiss", &resultRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, resultRef)) {
        return false;
    }

    ani_vm* vm = nullptr;
    status = env->GetVM(&vm);
    if (status != ANI_OK || vm == nullptr) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GetVM fail. status: %{public}d", status);
        return false;
    }

    ani_ref globalRef;
    status = env->GlobalReference_Create(resultRef, &globalRef);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GlobalReference_Create fail. status: %{public}d", status);
        return false;
    }

    result = [vm, globalRef](const int32_t reason, const int32_t instanceId) {
        TAG_LOGD(OHOS::Ace::AceLogTag::ACE_DIALOG,
            "Dismiss dialog enter. reason: %{public}d, instanceId: %{public}d", reason, instanceId);
        if (!globalRef) {
            return;
        }

        ani_env* env = nullptr;
        ani_status status = vm->GetEnv(ANI_VERSION_1, &env);
        if (status != ANI_OK || env == nullptr) {
            TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GetEnv fail. status: %{public}d", status);
            return;
        }

        ani_object dismissal = OHOS::Ace::Ani::ANICreateDialogDismissal(env, reason, instanceId);
        ani_ref actionRef = static_cast<ani_ref>(dismissal);
        ani_fn_object func = static_cast<ani_fn_object>(globalRef);
        ani_ref fnReturnVal {};
        status = env->FunctionalObject_Call(func, 1, &actionRef, &fnReturnVal);
        if (status != ANI_OK) {
            TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] FunctionalObject_Call fail. status: %{public}d", status);
        }
    };
    return true;
}

bool GetDialogBaseOptions(ani_env* env, ani_object object, OHOS::Ace::DialogProperties& dialogProps)
{
    if (IsUndefinedObject(env, object)) {
        return false;
    }

    if (!IsClassObject(env, object, "@ohos.arkui.dialog.dialog.DialogBaseOptions")) {
        return false;
    }

    // DialogController
    {
        ani_ref controllerRef;
        ani_status status = env->Object_GetPropertyByName_Ref(object, "controller", &controllerRef);
        if (status == ANI_OK && !IsUndefinedObject(env, controllerRef)) {
            OHOS::Ace::Ani::GetDialogBaseController(env, static_cast<ani_object>(controllerRef),
                dialogProps.dialogCallback);
        }
    }

    GetBoolParam(env, object, "isModal", dialogProps.isModal);
    GetBoolParam(env, object, "showInSubWindow", dialogProps.isShowInSubWindow);
    GetBoolParam(env, object, "autoCancel", dialogProps.autoCancel);
    GetBoolParam(env, object, "focusable", dialogProps.focusable);
    GetDialogAlignment(env, object, dialogProps.alignment);
    GetOffsetParam(env, object, dialogProps.offset);
    GetDialogMaskRect(env, object, dialogProps.maskRect);
    GetResourceColorParamOpt(env, object, "maskColor", dialogProps.maskColor);
    GetDisplayModeInSubWindowParam(env, object, dialogProps.displayModeInSubWindow);

    // Visual properties
    GetDimensionParamOpt(env, object, "width", dialogProps.width);
    GetDimensionParamOpt(env, object, "height", dialogProps.height);
    GetResourceColorParamOpt(env, object, "backgroundColor", dialogProps.backgroundColor);
    GetBackgroundBlurStyleParamOpt(env, object, dialogProps.backgroundBlurStyle);
    GetBackgroundBlurStyleOptions(env, object, dialogProps.blurStyleOption);
    GetBackgroundEffectOptions(env, object, dialogProps.effectOption);
    GetCornerRadius(env, object, dialogProps.borderRadius);
    GetBorderWidth(env, object, dialogProps.borderWidth);
    GetBorderColor(env, object, dialogProps.borderColor);
    GetBorderStyle(env, object, dialogProps.borderStyle);
    GetShadowParamOpt(env, object, dialogProps.shadow);

    // Keyboard
    GetKeyboardAvoidModeParam(env, object, dialogProps.keyboardAvoidMode);
    GetKeyboardAvoidDistanceParam(env, object, dialogProps.keyboardAvoidDistance);

    // Hover mode
    bool enableHoverMode = dialogProps.enableHoverMode.value_or(false);
    GetBoolParam(env, object, "enableHoverMode", enableHoverMode);
    GetHoverModeAreaParamOpt(env, object, dialogProps.hoverModeArea);

    // Level mode
    if (!dialogProps.isShowInSubWindow) {
        GetLevelModeParam(env, object, dialogProps.dialogLevelMode);
    }
    dialogProps.dialogLevelUniqueId = -1;
    GetInt32Param(env, object, "levelUniqueId", dialogProps.dialogLevelUniqueId);
    GetImmersiveModeParam(env, object, dialogProps.dialogImmersiveMode);
    if (!dialogProps.isShowInSubWindow) {
        GetDoubleParamOpt(env, object, "levelOrder", dialogProps.levelOrder);
    }

    GetDistortionModeParam(env, object, dialogProps.distortionMode);
    GetEdgeLightModeParam(env, object, dialogProps.edgeLightMode);
    GetHandednessFollowMode(env, object, dialogProps.adaptToHandedness);

    // Life cycle callbacks
    GetFunctionParam(env, object, "onWillAppear", dialogProps.onWillAppear);
    GetFunctionParam(env, object, "onDidAppear", dialogProps.onDidAppear);
    GetFunctionParam(env, object, "onWillDisappear", dialogProps.onWillDisappear);
    GetFunctionParam(env, object, "onDidDisappear", dialogProps.onDidDisappear);
    GetDialogOnWillDismiss(env, object, dialogProps.onWillDismiss);

    // Language change callback for RTL mirroring of alignment/offset/maskRect
    GetOnLanguageChange(dialogProps);
    return true;
}

bool GetDialogStyleOptions(ani_env* env, ani_object object, OHOS::Ace::DialogProperties& dialogProps)
{
    if (IsUndefinedObject(env, object)) {
        return false;
    }

    if (!IsClassObject(env, object, "@ohos.arkui.dialog.dialog.DialogStyleOptions")) {
        return false;
    }

    GetResourceStrParam(env, object, "title", dialogProps.title);
    GetResourceStrParam(env, object, "subtitle", dialogProps.subtitle);
    GetDialogMessage(env, object, dialogProps);
    GetDialogButtons(env, object, dialogProps.buttons);
    GetDialogSheets(env, object, dialogProps.sheetsInfo);

    int32_t buttonDirection = 0;
    if (GetEnumInt(env, object, "buttonDirection", "@ohos.arkui.dialog.DialogButtonOrientation", buttonDirection)) {
        dialogProps.buttonDirection = static_cast<OHOS::Ace::DialogButtonDirection>(buttonDirection);
    }
    GetInt32Param(env, object, "gridCount", dialogProps.gridCount);

    dialogProps.type = OHOS::Ace::DialogType::COMMON;
    GetDialogBaseOptions(env, object, dialogProps);
    return true;
}

bool GetDialogCustomOptions(ani_env* env, ani_object object, OHOS::Ace::DialogProperties& dialogProps)
{
    if (IsUndefinedObject(env, object)) {
        return false;
    }

    if (!IsClassObject(env, object, "@ohos.arkui.dialog.dialog.DialogCustomOptions")) {
        return false;
    }

    GetBoolParam(env, object, "customStyle", dialogProps.customStyle);
    GetDialogBaseOptions(env, object, dialogProps);
    return true;
}

bool GetDialogBaseOptionsInternal(ani_env* env, ani_object object, OHOS::Ace::DialogProperties& dialogProps)
{
    if (IsUndefinedObject(env, object)) {
        return false;
    }

    if (!IsClassObject(env, object, "@ohos.arkui.dialog.dialog.DialogBaseOptionsInternal")) {
        return false;
    }

    GetTransitionEffectParam(env, object, "dialogTransition", dialogProps.dialogTransitionEffect);
    GetTransitionEffectParam(env, object, "maskTransition", dialogProps.maskTransitionEffect);
    if (!dialogProps.isShowInSubWindow) {
        GetDoubleParamOpt(env, object, "levelOrder", dialogProps.levelOrder);
    }
    GetSystemMaterial(env, object, dialogProps.systemMaterial);
    GetColorFilterEffect(env, object, dialogProps.colorFilterEffect);
    return true;
}

bool GetCustomBuilder(ani_env* env, ani_object object, std::function<void()>& builderCallback)
{
    int64_t builderValue = 0;
    if (!GetInt64Param(env, object, "builder", builderValue)) {
        return false;
    }

    builderCallback = [builderValue]() {
        if (!builderValue) {
            return;
        }

        ani_long builder = static_cast<ani_long>(builderValue);
        auto* builderNode = reinterpret_cast<ArkUINodeHandle>(builder);
        CHECK_NULL_VOID(builderNode);
        auto uiNode = OHOS::Ace::AceType::Claim(reinterpret_cast<OHOS::Ace::NG::UINode *>(builderNode));
        CHECK_NULL_VOID(uiNode);
        OHOS::Ace::NG::ViewStackProcessor::GetInstance()->Push(uiNode);
    };
    return true;
}

bool GetDestroyCallback(ani_env* env, ani_object object,
    std::function<void(const OHOS::Ace::WeakPtr<OHOS::Ace::NG::UINode> node)>& destroyCallback)
{
    ani_ref destroyFuncRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "destroyFunc", &destroyFuncRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, destroyFuncRef)) {
        return false;
    }

    ani_vm* vm = nullptr;
    status = env->GetVM(&vm);
    if (status != ANI_OK || vm == nullptr) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GetVM fail. status: %{public}d", status);
        return false;
    }

    ani_ref globalDestroyRef;
    status = env->GlobalReference_Create(destroyFuncRef, &globalDestroyRef);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GlobalReference_Create fail. status: %{public}d", status);
        return false;
    }

    destroyCallback = [vm, globalDestroyRef](const OHOS::Ace::WeakPtr<OHOS::Ace::NG::UINode> node) {
        if (!globalDestroyRef) {
            return;
        }

        ani_env* env = nullptr;
        ani_status status = vm->GetEnv(ANI_VERSION_1, &env);
        if (status != ANI_OK || env == nullptr) {
            TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GetEnv fail. status: %{public}d", status);
            return;
        }

        auto nodePtr = node.Upgrade();
        CHECK_NULL_VOID(nodePtr);
        auto* builderNode = OHOS::Ace::AceType::RawPtr(nodePtr);
        CHECK_NULL_VOID(builderNode);
        int64_t builderPtr = reinterpret_cast<int64_t>(builderNode);

        ani_fn_object func = static_cast<ani_fn_object>(globalDestroyRef);
        ani_object builderObj = CreateANILongObject(env, builderPtr);
        ani_ref builderRef = static_cast<ani_ref>(builderObj);
        ani_ref fnReturnVal {};
        status = env->FunctionalObject_Call(func, 1, &builderRef, &fnReturnVal);
        if (status != ANI_OK) {
            TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] FunctionalObject_Call fail. status: %{public}d", status);
        }

        status = env->GlobalReference_Delete(globalDestroyRef);
        if (status != ANI_OK) {
            TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG,
                "[ANI] GlobalReference_Delete fail. status: %{public}d", status);
        }
    };
    return true;
}

bool GetCustomBuilderWithId(ani_env* env, ani_object object,
    std::function<void(const int32_t dialogId)>& builderCallback)
{
    ani_ref builderFuncRef;
    ani_status status = env->Object_GetPropertyByName_Ref(object, "builderWithId", &builderFuncRef);
    if (status != ANI_OK) {
        return false;
    }

    if (IsUndefinedObject(env, builderFuncRef)) {
        return false;
    }

    ani_vm* vm = nullptr;
    status = env->GetVM(&vm);
    if (status != ANI_OK || vm == nullptr) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GetVM fail. status: %{public}d", status);
        return false;
    }

    ani_ref globalBuilderRef;
    status = env->GlobalReference_Create(builderFuncRef, &globalBuilderRef);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GlobalReference_Create fail. status: %{public}d", status);
        return false;
    }

    builderCallback = [vm, globalBuilderRef](const int32_t dialogId) {
        if (!globalBuilderRef) {
            return;
        }

        ani_env* env = nullptr;
        ani_status status = vm->GetEnv(ANI_VERSION_1, &env);
        if (status != ANI_OK || env == nullptr) {
            TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GetEnv fail. status: %{public}d", status);
            return;
        }

        ani_fn_object func = static_cast<ani_fn_object>(globalBuilderRef);
        ani_object dialogIdObj = CreateANIIntObject(env, dialogId);
        ani_ref dialogIdRef = static_cast<ani_ref>(dialogIdObj);
        ani_ref fnReturnVal {};
        status = env->FunctionalObject_Call(func, 1, &dialogIdRef, &fnReturnVal);
        if (status != ANI_OK) {
            TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] FunctionalObject_Call fail. status: %{public}d", status);
        }

        status = env->GlobalReference_Delete(globalBuilderRef);
        if (status != ANI_OK) {
            TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG,
                "[ANI] GlobalReference_Delete fail. status: %{public}d", status);
            return;
        }

        ani_object builderObj = static_cast<ani_object>(fnReturnVal);
        ani_long builder;
        status = env->Object_CallMethodByName_Long(builderObj, "toLong", ":l", &builder);
        if (status != ANI_OK) {
            TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] CallMethodByName_Long fail. status: %{public}d", status);
            return;
        }

        auto* builderNode = reinterpret_cast<ArkUINodeHandle>(builder);
        CHECK_NULL_VOID(builderNode);
        auto uiNode = OHOS::Ace::AceType::Claim(reinterpret_cast<OHOS::Ace::NG::UINode *>(builderNode));
        CHECK_NULL_VOID(uiNode);
        OHOS::Ace::NG::ViewStackProcessor::GetInstance()->Push(uiNode);
    };
    return true;
}

ani_ref CreateDialogResult(ani_env* env, int32_t dialogId)
{
    ani_class responseCls;
    ani_status status = env->FindClass("@ohos.arkui.dialog.DialogResultInner", &responseCls);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] FindClass fail. status: %{public}d", status);
        return nullptr;
    }

    ani_method ctorMethod;
    status = env->Class_FindMethod(responseCls, "<ctor>", ":", &ctorMethod);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] Class_FindMethod <ctor> fail. status: %{public}d", status);
        return nullptr;
    }

    ani_object responseObj;
    status = env->Object_New(responseCls, ctorMethod, &responseObj);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] Object_New fail. status: %{public}d", status);
        return nullptr;
    }

    ani_int aniDialogId = static_cast<ani_int>(dialogId);
    status = env->Object_SetPropertyByName_Int(responseObj, "dialogId", aniDialogId);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG,
            "[ANI] Object_SetPropertyByName_Int fail. status: %{public}d", status);
        return nullptr;
    }
    return reinterpret_cast<ani_ref>(responseObj);
}

namespace {

void ResolvePresentDialogPromise(const std::shared_ptr<DialogAsyncContext>& asyncContext,
    int32_t callbackType, int32_t dialogId)
{
    if (asyncContext == nullptr) {
        return;
    }

    if (!asyncContext->deferred) {
        return;
    }

    ani_env* env = nullptr;
    ani_status status = asyncContext->vm->GetEnv(ANI_VERSION_1, &env);
    if (status != ANI_OK || env == nullptr) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GetEnv fail. status: %{public}d", status);
        return;
    }

    ani_size nrRefs = 16;
    status = env->CreateLocalScope(nrRefs);
    if (status != ANI_OK && !nrRefs) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] CreateLocalScope fail. status: %{public}d", status);
        return;
    }

    if (callbackType == 0) {
        ani_ref responseRef = CreateDialogResult(env, dialogId);
        status = env->PromiseResolver_Resolve(asyncContext->deferred, responseRef);
        if (status != ANI_OK) {
            TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Resolve fail.");
        }
    } else if (callbackType == CALLBACK_ERRORCODE_CANCEL) {
        ani_error error = OHOS::Ace::Ani::GetErrorObject(env, "cancel", 0);
        status = env->PromiseResolver_Reject(asyncContext->deferred, error);
        if (status != ANI_OK) {
            TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Reject fail.");
        }
    } else {
        ani_error error = OHOS::Ace::Ani::GetErrorObject(env, "Dialog mount failed.", dialogId);
        status = env->PromiseResolver_Reject(asyncContext->deferred, error);
        if (status != ANI_OK) {
            TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Reject fail.");
        }
    }

    status = env->DestroyLocalScope();
    if (status != ANI_OK) {
        TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] DestroyLocalScope fail. status: %{public}d", status);
    }
}

} // namespace

std::function<void(int32_t, int32_t)> GetPresentDialogPromise(std::shared_ptr<DialogAsyncContext>& asyncContext)
{
    auto callback = [asyncContext](int32_t callbackType, int32_t dialogId) mutable {
        if (!asyncContext) {
            return;
        }

        auto container = OHOS::Ace::AceEngine::Get().GetContainer(asyncContext->instanceId);
        if (!container) {
            return;
        }

        auto taskExecutor = container->GetTaskExecutor();
        if (!taskExecutor) {
            return;
        }

        auto task = [asyncContext, callbackType, dialogId]() {
            ResolvePresentDialogPromise(asyncContext, callbackType, dialogId);
        };
        taskExecutor->PostTask(std::move(task), OHOS::Ace::TaskExecutor::TaskType::JS, "ArkUIDialogPresentCallback");
        asyncContext = nullptr;
    };
    return callback;
}

std::function<void(int32_t, int32_t)> GetPresentCustomDialogPromise(
    std::shared_ptr<DialogAsyncContext>& asyncContext)
{
    auto callback = [asyncContext](int32_t errorCode, int32_t dialogId) mutable {
        if (!asyncContext) {
            return;
        }

        auto container = OHOS::Ace::AceEngine::Get().GetContainer(asyncContext->instanceId);
        if (!container) {
            return;
        }

        auto taskExecutor = container->GetTaskExecutor();
        if (!taskExecutor) {
            return;
        }

        auto task = [asyncContext, errorCode, dialogId]() {
            if (asyncContext == nullptr) {
                return;
            }

            if (!asyncContext->deferred) {
                return;
            }

            ani_env* env = nullptr;
            ani_status status = asyncContext->vm->GetEnv(ANI_VERSION_1, &env);
            if (status != ANI_OK || env == nullptr) {
                TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GetEnv fail. status: %{public}d", status);
                return;
            }

            ani_size nrRefs = 16;
            status = env->CreateLocalScope(nrRefs);
            if (status != ANI_OK && !nrRefs) {
                TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] CreateLocalScope fail. status: %{public}d", status);
                return;
            }

            if (errorCode == OHOS::Ace::ERROR_CODE_NO_ERROR) {
                ani_ref responseRef = CreateDialogResult(env, dialogId);
                status = env->PromiseResolver_Resolve(asyncContext->deferred, responseRef);
                if (status != ANI_OK) {
                    TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Resolve fail.");
                }
            } else {
                ani_error error = OHOS::Ace::Ani::GetErrorObject(env, "Dialog open failed.", errorCode);
                status = env->PromiseResolver_Reject(asyncContext->deferred, error);
                if (status != ANI_OK) {
                    TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Reject fail.");
                }
            }

            status = env->DestroyLocalScope();
            if (status != ANI_OK) {
                TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] DestroyLocalScope fail. status: %{public}d", status);
            }
        };
        taskExecutor->PostTask(
            std::move(task), OHOS::Ace::TaskExecutor::TaskType::JS, "ArkUIDialogPresentCustomCallback");
        asyncContext = nullptr;
    };
    return callback;
}

std::function<void(int32_t)> GetUpdateDialogPromise(std::shared_ptr<DialogAsyncContext>& asyncContext)
{
    auto callback = [asyncContext](int32_t errorCode) mutable {
        if (!asyncContext) {
            return;
        }

        auto container = OHOS::Ace::AceEngine::Get().GetContainer(asyncContext->instanceId);
        if (!container) {
            return;
        }

        auto taskExecutor = container->GetTaskExecutor();
        if (!taskExecutor) {
            return;
        }

        auto task = [asyncContext, errorCode]() {
            if (asyncContext == nullptr) {
                return;
            }

            if (!asyncContext->deferred) {
                return;
            }

            ani_env* env = nullptr;
            ani_status status = asyncContext->vm->GetEnv(ANI_VERSION_1, &env);
            if (status != ANI_OK || env == nullptr) {
                TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GetEnv fail. status: %{public}d", status);
                return;
            }

            ani_size nrRefs = 16;
            status = env->CreateLocalScope(nrRefs);
            if (status != ANI_OK && !nrRefs) {
                TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] CreateLocalScope fail. status: %{public}d", status);
                return;
            }

            if (errorCode == OHOS::Ace::ERROR_CODE_NO_ERROR) {
                ani_ref successRef;
                env->GetUndefined(&successRef);
                status = env->PromiseResolver_Resolve(asyncContext->deferred, successRef);
                if (status != ANI_OK) {
                    TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Resolve fail.");
                }
            } else {
                ani_error error = OHOS::Ace::Ani::GetErrorObject(env, "Update dialog failed.", errorCode);
                status = env->PromiseResolver_Reject(asyncContext->deferred, error);
                if (status != ANI_OK) {
                    TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Reject fail.");
                }
            }

            status = env->DestroyLocalScope();
            if (status != ANI_OK) {
                TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] DestroyLocalScope fail. status: %{public}d", status);
            }
        };
        taskExecutor->PostTask(std::move(task), OHOS::Ace::TaskExecutor::TaskType::JS, "ArkUIDialogUpdateCallback");
        asyncContext = nullptr;
    };
    return callback;
}

std::function<void(int32_t)> GetDismissDialogPromise(std::shared_ptr<DialogAsyncContext>& asyncContext)
{
    auto callback = [asyncContext](int32_t errorCode) mutable {
        if (!asyncContext) {
            return;
        }

        auto container = OHOS::Ace::AceEngine::Get().GetContainer(asyncContext->instanceId);
        if (!container) {
            return;
        }

        auto taskExecutor = container->GetTaskExecutor();
        if (!taskExecutor) {
            return;
        }

        auto task = [asyncContext, errorCode]() {
            if (asyncContext == nullptr) {
                return;
            }

            if (!asyncContext->deferred) {
                return;
            }

            ani_env* env = nullptr;
            ani_status status = asyncContext->vm->GetEnv(ANI_VERSION_1, &env);
            if (status != ANI_OK || env == nullptr) {
                TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] GetEnv fail. status: %{public}d", status);
                return;
            }

            ani_size nrRefs = 16;
            status = env->CreateLocalScope(nrRefs);
            if (status != ANI_OK && !nrRefs) {
                TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] CreateLocalScope fail. status: %{public}d", status);
                return;
            }

            if (errorCode == OHOS::Ace::ERROR_CODE_NO_ERROR) {
                ani_ref successRef;
                env->GetUndefined(&successRef);
                status = env->PromiseResolver_Resolve(asyncContext->deferred, successRef);
                if (status != ANI_OK) {
                    TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Resolve fail.");
                }
            } else {
                ani_error error = OHOS::Ace::Ani::GetErrorObject(env, "Dismiss dialog failed.", errorCode);
                status = env->PromiseResolver_Reject(asyncContext->deferred, error);
                if (status != ANI_OK) {
                    TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Reject fail.");
                }
            }

            status = env->DestroyLocalScope();
            if (status != ANI_OK) {
                TAG_LOGW(OHOS::Ace::AceLogTag::ACE_DIALOG, "[ANI] DestroyLocalScope fail. status: %{public}d", status);
            }
        };
        taskExecutor->PostTask(std::move(task), OHOS::Ace::TaskExecutor::TaskType::JS, "ArkUIDialogDismissCallback");
        asyncContext = nullptr;
    };
    return callback;
}

std::function<void(int32_t)> GetDialogVoidPromise(std::shared_ptr<DialogAsyncContext>& asyncContext)
{
    return GetDismissDialogPromise(asyncContext);
}

} // namespace OHOS::Ace::Ani
