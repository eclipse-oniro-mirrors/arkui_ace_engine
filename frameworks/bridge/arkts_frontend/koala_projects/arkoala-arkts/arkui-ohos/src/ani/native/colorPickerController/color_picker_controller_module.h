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

#ifndef KOALA_PROJECTS_ARKOALA_ARKTS_ARKUI_OHOS_ANI_NATIVE_COLOR_PICKER_CONTROLLER_MODULE_H
#define KOALA_PROJECTS_ARKOALA_ARKTS_ARKUI_OHOS_ANI_NATIVE_COLOR_PICKER_CONTROLLER_MODULE_H

#include "ani.h"
#include "base/error/error_code.h"
#include "utils/ani_utils.h"

namespace OHOS::Ace::Ani {
void ANIColorPickerControllerPickForResult(ani_env* env, ani_object aniClass, ani_int x, ani_int y,
    ani_boolean showValue, ani_object onPicked, ani_object onError);

// Registration stub for builds without the capability: throws the declared
// 801 instead of leaving the native method unbound.
inline void ANIColorPickerControllerPickForResultStub(ani_env* env, [[maybe_unused]] ani_object aniClass,
    [[maybe_unused]] ani_int x, [[maybe_unused]] ani_int y, [[maybe_unused]] ani_boolean showValue,
    [[maybe_unused]] ani_object onPicked, [[maybe_unused]] ani_object onError)
{
    AniUtils::AniThrow(env, "pickForResult is not supported on this build.", ERROR_CODE_SYSTEMCAP_ERROR);
}
} // namespace OHOS::Ace::Ani

#endif // KOALA_PROJECTS_ARKOALA_ARKTS_ARKUI_OHOS_ANI_NATIVE_COLOR_PICKER_CONTROLLER_MODULE_H
