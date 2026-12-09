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

#ifndef INTERFACES_ETS_ANI_DIALOG_SRC_DIALOG_PARAMS_H
#define INTERFACES_ETS_ANI_DIALOG_SRC_DIALOG_PARAMS_H

#include <ani.h>
#include <array>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "ani_utils.h"
#include "core/components/dialog/dialog_properties.h"
#include "frameworks/base/log/log_wrapper.h"

struct DialogAsyncContext {
    ani_vm* vm = nullptr;
    ani_resolver deferred = nullptr;
    int32_t instanceId = -1;
};

using OHOS::Ace::AniUtils::CreateANIIntObject;
using OHOS::Ace::AniUtils::CreateANILongObject;
using OHOS::Ace::AniUtils::CreateANIDoubleObject;
using OHOS::Ace::AniUtils::IsUndefinedObject;
using OHOS::Ace::AniUtils::IsClassObject;
using OHOS::Ace::AniUtils::IsArrayObject;
using OHOS::Ace::AniUtils::IsEnum;
using OHOS::Ace::AniUtils::GetBoolParam;
using OHOS::Ace::AniUtils::GetInt32Param;
using OHOS::Ace::AniUtils::GetInt64Param;
using OHOS::Ace::AniUtils::GetDoubleParam;
using OHOS::Ace::AniUtils::GetDoubleParamOpt;
using OHOS::Ace::AniUtils::ANIStringToStdString;
using OHOS::Ace::AniUtils::GetStringParam;
using OHOS::Ace::AniUtils::GetStringParamOpt;
using OHOS::Ace::AniUtils::GetEnumInt;
using OHOS::Ace::AniUtils::GetEnumIntOpt;
using OHOS::Ace::AniUtils::GetFunctionParam;

namespace OHOS::Ace::Ani {

// Style dialog options: title / subtitle / message / buttons / sheets / buttonDirection / gridCount
bool GetDialogButton(ani_env* env, ani_object object, OHOS::Ace::ButtonInfo& result);
bool GetDialogButtons(ani_env* env, ani_object object, std::vector<OHOS::Ace::ButtonInfo>& result);
bool GetDialogSheets(ani_env* env, ani_object object, std::vector<OHOS::Ace::ActionSheetInfo>& result);
bool GetDialogMessage(ani_env* env, ani_object object, OHOS::Ace::DialogProperties& dialogProps);
bool GetDialogAlignment(ani_env* env, ani_object object, OHOS::Ace::DialogAlignment& result);
bool GetDialogMaskRect(ani_env* env, ani_object object, std::optional<OHOS::Ace::DimensionRect>& result);
bool GetKeyboardAvoidModeParam(ani_env* env, ani_object object, OHOS::Ace::KeyboardAvoidMode& result);
bool GetKeyboardAvoidDistanceParam(ani_env* env, ani_object object,
    std::optional<OHOS::Ace::Dimension>& result);
bool GetDialogOnWillDismiss(ani_env* env, ani_object object,
    std::function<void(const int32_t& reason, const int32_t& instanceId)>& result);
bool GetLevelModeParam(ani_env* env, ani_object object, OHOS::Ace::LevelMode& result);
bool GetImmersiveModeParam(ani_env* env, ani_object object, OHOS::Ace::ImmersiveMode& result);
bool GetDisplayModeInSubWindowParam(ani_env* env, ani_object object,
    OHOS::Ace::DialogDisplayModeInSubWindow& result);
bool GetDistortionModeParam(ani_env* env, ani_object object, std::optional<OHOS::Ace::DistortionMode>& result);
bool GetEdgeLightModeParam(ani_env* env, ani_object object, std::optional<OHOS::Ace::EdgeLightMode>& result);
bool GetHandednessFollowMode(ani_env* env, ani_object object,
    std::optional<OHOS::Ace::NG::HandednessFollowMode>& result);
void UpdateDialogAlignment(OHOS::Ace::DialogAlignment& alignment);
bool GetOnLanguageChange(OHOS::Ace::DialogProperties& dialogProps);
bool GetCornerRadius(ani_env* env, ani_object object, std::optional<OHOS::Ace::NG::BorderRadiusProperty>& result);
bool GetBorderWidth(ani_env* env, ani_object object, std::optional<OHOS::Ace::NG::BorderWidthProperty>& result);
bool GetBorderColor(ani_env* env, ani_object object, std::optional<OHOS::Ace::NG::BorderColorProperty>& result);
bool GetBorderStyle(ani_env* env, ani_object object, std::optional<OHOS::Ace::NG::BorderStyleProperty>& result);
bool GetBaseBorderStyle(ani_env* env, ani_object object, OHOS::Ace::BorderStyle& result);
bool GetBaseBorderStyle(ani_env* env, ani_object object, const char* name, OHOS::Ace::BorderStyle& result);

// Base options shared by all dialog types
bool GetDialogBaseOptions(ani_env* env, ani_object object, OHOS::Ace::DialogProperties& dialogProps);
bool GetDialogStyleOptions(ani_env* env, ani_object object, OHOS::Ace::DialogProperties& dialogProps);
bool GetDialogCustomOptions(ani_env* env, ani_object object, OHOS::Ace::DialogProperties& dialogProps);
bool GetDialogBaseOptionsInternal(ani_env* env, ani_object object, OHOS::Ace::DialogProperties& dialogProps);

// Builder options for custom dialog
bool GetCustomBuilder(ani_env* env, ani_object object, std::function<void()>& builderCallback);
bool GetDestroyCallback(ani_env* env, ani_object object,
    std::function<void(const OHOS::Ace::WeakPtr<OHOS::Ace::NG::UINode> node)>& destroyCallback);
bool GetCustomBuilderWithId(ani_env* env, ani_object object,
    std::function<void(const int32_t dialogId)>& builderCallback);

// Promise factory
ani_ref CreateDialogResult(ani_env* env, int32_t dialogId);
std::function<void(int32_t, int32_t)> GetPresentDialogPromise(std::shared_ptr<DialogAsyncContext>& asyncContext);
std::function<void(int32_t, int32_t)> GetPresentCustomDialogPromise(
    std::shared_ptr<DialogAsyncContext>& asyncContext);
std::function<void(int32_t)> GetUpdateDialogPromise(std::shared_ptr<DialogAsyncContext>& asyncContext);
std::function<void(int32_t)> GetDismissDialogPromise(std::shared_ptr<DialogAsyncContext>& asyncContext);
std::function<void(int32_t)> GetDialogVoidPromise(std::shared_ptr<DialogAsyncContext>& asyncContext);

} // namespace OHOS::Ace::Ani

#endif // INTERFACES_ETS_ANI_DIALOG_SRC_DIALOG_PARAMS_H
