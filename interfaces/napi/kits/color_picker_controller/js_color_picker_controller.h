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

#ifndef OHOS_NAPI_ACE_COLOR_PICKER_CONTROLLER_H
#define OHOS_NAPI_ACE_COLOR_PICKER_CONTROLLER_H

#include <cstdint>

#include "js_native_api.h"
#include "js_native_api_types.h"

namespace OHOS::Ace::Napi {
class JsColorPickerController {
public:
    JsColorPickerController(napi_env env, napi_callback_info info);

    bool CheckArgs();

    napi_value GetArgv(int32_t idx);

    // Parses an optional number argument: keeps the given default when the
    // argument is not provided.
    bool ParseOptionalPosition(int32_t idx, int32_t& pos);

    // Parses an optional boolean argument: keeps the given default when the
    // argument is not provided.
    bool ParseOptionalBoolean(int32_t idx, bool& value);

    static constexpr int32_t argcMax = 3;

private:
    napi_env env_ = nullptr;
    napi_value argv_[argcMax] { nullptr };
    size_t argc_ = argcMax;
};
} // namespace OHOS::Ace::Napi

#endif // OHOS_NAPI_ACE_COLOR_PICKER_CONTROLLER_H
