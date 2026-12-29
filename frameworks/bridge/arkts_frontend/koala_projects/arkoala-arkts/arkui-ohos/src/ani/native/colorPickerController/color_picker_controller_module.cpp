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

#include "color_picker_controller_module.h"

#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

#include "base/error/error_code.h"
#include "base/utils/macros.h"
#include "color_picker_callback_stub.h"
#include "display_manager.h"
#include "log/log.h"
#include "ui_service_mgr_client_idl.h"
#include "utils/ani_utils.h"

namespace OHOS::Ace::Ani {
namespace {
constexpr int32_t PICK_POSITION_UNSET = INT32_MIN;
constexpr int32_t PICK_FALLBACK_POSITION = 100;
constexpr int32_t SCREEN_CENTER_DIVISOR = 2;
constexpr ani_size ON_ERROR_ARGC = 2;
constexpr ani_size ON_PICKED_ARGC = 4;
// Client backstop timeout, just above the 60s service side pick timeout.
constexpr int64_t PICK_CLIENT_TIMEOUT_MS = 65000;
constexpr int32_t ERROR_CODE_NO_ERROR = 0;
constexpr int32_t ERROR_CODE_PARAM_INVALID = 401;

// The ani side counterpart of the napi ColorPickContext: the global
// references of the settle callbacks keep them usable from the binder
// thread the OnColorPicked callback of the ui service runs on.
class ColorPickAniContext {
public:
    ani_vm* vm = nullptr;
    ani_ref onPickedGlobal = nullptr;
    ani_ref onErrorGlobal = nullptr;

    // First caller wins, wakes the timeout watchdog waiting on settleCv.
    bool SettleOnce()
    {
        std::lock_guard<std::mutex> lock(settleMutex);
        if (settled) {
            return false;
        }
        settled = true;
        settleCv.notify_all();
        return true;
    }

    // settled and the watchdog wait are guarded by settleMutex.
    std::mutex settleMutex;
    std::condition_variable settleCv;
    bool settled = false;
};

// Attaches the current thread to the ani vm for the duration of the scope:
// only a self attached thread is detached on destruction.
class ScopedAttachedEnv {
public:
    explicit ScopedAttachedEnv(ani_vm* vm) : vm_(vm)
    {
        if (vm_ == nullptr) {
            return;
        }
        ani_options options { 0, nullptr };
        status_ = vm_->AttachCurrentThread(&options, ANI_VERSION_1, &env_);
        if (status_ == ANI_OK) {
            attachedBySelf_ = true;
        } else {
            status_ = vm_->GetEnv(ANI_VERSION_1, &env_);
            attachedBySelf_ = false;
        }
    }

    ~ScopedAttachedEnv()
    {
        if (vm_ != nullptr && attachedBySelf_) {
            vm_->DetachCurrentThread();
        }
    }

    bool Attached() const
    {
        return status_ == ANI_OK && env_ != nullptr;
    }

    ani_env* Get() const
    {
        return env_;
    }

private:
    ani_vm* vm_ = nullptr;
    ani_env* env_ = nullptr;
    ani_status status_ = ANI_ERROR;
    bool attachedBySelf_ = false;
};

void DeleteGlobalRefs(ani_env* env, const std::shared_ptr<ColorPickAniContext>& context)
{
    if (env == nullptr || context == nullptr) {
        return;
    }
    if (context->onPickedGlobal != nullptr) {
        env->GlobalReference_Delete(context->onPickedGlobal);
        context->onPickedGlobal = nullptr;
    }
    if (context->onErrorGlobal != nullptr) {
        env->GlobalReference_Delete(context->onErrorGlobal);
        context->onErrorGlobal = nullptr;
    }
}

// Calls the onError callback with (errCode, message). On boxing failure the
// promise stays pending: release the refs here, the cleanup is idempotent.
void CallOnError(ani_env* env, const std::shared_ptr<ColorPickAniContext>& context, int32_t errCode)
{
    if (env == nullptr || context == nullptr || context->onErrorGlobal == nullptr) {
        return;
    }
    ani_object codeObj = AniUtils::CreateInt32(env, errCode);
    if (codeObj == nullptr) {
        HILOGE("pickforresult ani create error code object failed, errCode: %{public}d, promise stays pending",
            errCode);
        DeleteGlobalRefs(env, context);
        return;
    }
    std::string message = "pickForResult failed, errCode: " + std::to_string(errCode);
    auto messageStr = AniUtils::StdStringToANIString(env, message);
    if (!messageStr.has_value()) {
        HILOGE("pickforresult ani create error message failed, errCode: %{public}d, promise stays pending",
            errCode);
        DeleteGlobalRefs(env, context);
        return;
    }
    ani_ref args[ON_ERROR_ARGC] = { reinterpret_cast<ani_ref>(codeObj),
        reinterpret_cast<ani_ref>(messageStr.value()) };
    ani_ref result = nullptr;
    ani_fn_object onError = static_cast<ani_fn_object>(context->onErrorGlobal);
    if (env->FunctionalObject_Call(onError, ON_ERROR_ARGC, args, &result) != ANI_OK) {
        HILOGE("pickforresult ani call onError failed");
    }
}

class AniColorPickerCallback : public ColorPickerCallbackStub {
public:
    explicit AniColorPickerCallback(std::shared_ptr<ColorPickAniContext> context) : context_(std::move(context)) {}

    ~AniColorPickerCallback() override = default;

    ErrCode OnColorPicked(int32_t pickErrCode, int32_t color, int32_t colorSpace, float brightness,
        int64_t timestamp) override
    {
        // Runs on a binder thread of the ui service. The context is settled
        // only once the env is attached: on attach failure the watchdog
        // still owns the rejection and the reference cleanup.
        if (context_ == nullptr) {
            return ERR_INVALID_DATA;
        }
        ScopedAttachedEnv scopedEnv(context_->vm);
        ani_env* env = scopedEnv.Get();
        if (!scopedEnv.Attached() || env == nullptr) {
            HILOGE("pickforresult ani attach env failed");
            return ERR_INVALID_OPERATION;
        }
        if (!context_->SettleOnce()) {
            return ERR_INVALID_DATA;
        }
        if (pickErrCode == ERROR_CODE_NO_ERROR) {
            CallOnPicked(env, context_, color, colorSpace, brightness, timestamp);
        } else {
            CallOnError(env, context_, pickErrCode);
        }
        DeleteGlobalRefs(env, context_);
        return ERR_OK;
    }

private:
    static void CallOnPicked(ani_env* env, const std::shared_ptr<ColorPickAniContext>& context, int32_t color,
        int32_t colorSpace, float brightness, int64_t timestamp)
    {
        if (env == nullptr || context == nullptr || context->onPickedGlobal == nullptr) {
            return;
        }
        ani_object colorObj = AniUtils::CreateLong(env, static_cast<int64_t>(color));
        ani_object colorSpaceObj = AniUtils::CreateInt32(env, colorSpace);
        ani_object timestampObj = AniUtils::CreateLong(env, timestamp);
        ani_object brightnessObj = AniUtils::CreateDouble(env, static_cast<double>(brightness));
        if (colorObj == nullptr || colorSpaceObj == nullptr || timestampObj == nullptr ||
            brightnessObj == nullptr) {
            HILOGE("pickforresult ani box picked values failed");
            CallOnError(env, context, ERROR_CODE_INTERNAL_ERROR);
            return;
        }
        ani_ref args[ON_PICKED_ARGC] = { reinterpret_cast<ani_ref>(colorObj),
            reinterpret_cast<ani_ref>(colorSpaceObj), reinterpret_cast<ani_ref>(timestampObj),
            reinterpret_cast<ani_ref>(brightnessObj) };
        ani_ref result = nullptr;
        ani_fn_object onPicked = static_cast<ani_fn_object>(context->onPickedGlobal);
        if (env->FunctionalObject_Call(onPicked, ON_PICKED_ARGC, args, &result) != ANI_OK) {
            HILOGE("pickforresult ani call onPicked failed");
        }
    }

    std::shared_ptr<ColorPickAniContext> context_;
};

// Validates the pick arguments, throws 401 on invalid input.
bool CheckPickArgs(ani_env* env, ani_int x, ani_int y, ani_object onPicked, ani_object onError)
{
    if (AniUtils::IsUndefined(env, onPicked) || AniUtils::IsUndefined(env, onError)) {
        AniUtils::AniThrow(env, "onPicked and onError must not be undefined.", ERROR_CODE_PARAM_INVALID);
        return false;
    }
    if (x != PICK_POSITION_UNSET && x < 0) {
        AniUtils::AniThrow(env, "parameter 0 must be non-negative", ERROR_CODE_PARAM_INVALID);
        return false;
    }
    if (y != PICK_POSITION_UNSET && y < 0) {
        AniUtils::AniThrow(env, "parameter 1 must be non-negative", ERROR_CODE_PARAM_INVALID);
        return false;
    }
    return true;
}

// Resolves the initial position: the center of the default screen with the
// fixed fallback when the display is unreachable, then checks the screen
// range, mirroring the napi entry.
bool ResolvePickPosition(ani_env* env, ani_int x, ani_int y, int32_t& positionX, int32_t& positionY)
{
    int32_t screenWidth = -1;
    int32_t screenHeight = -1;
    int32_t defaultX = PICK_FALLBACK_POSITION;
    int32_t defaultY = PICK_FALLBACK_POSITION;
    auto display = OHOS::Rosen::DisplayManager::GetInstance().GetDefaultDisplay();
    if (display != nullptr) {
        screenWidth = display->GetWidth();
        screenHeight = display->GetHeight();
        defaultX = screenWidth / SCREEN_CENTER_DIVISOR;
        defaultY = screenHeight / SCREEN_CENTER_DIVISOR;
    }
    positionX = (x == PICK_POSITION_UNSET) ? defaultX : x;
    positionY = (y == PICK_POSITION_UNSET) ? defaultY : y;
    if (screenWidth >= 0 && screenHeight >= 0 &&
        (positionX < 0 || positionX > screenWidth || positionY < 0 || positionY > screenHeight)) {
        AniUtils::AniThrow(env, "x must be in [0, screen width] and y must be in [0, screen height]",
            ERROR_CODE_PARAM_INVALID);
        return false;
    }
    return true;
}

// Creates the context with the ani vm and the global references of the
// settle callbacks, throws on failure and returns nullptr.
std::shared_ptr<ColorPickAniContext> CreatePickContext(ani_env* env, ani_object onPicked, ani_object onError)
{
    auto context = std::make_shared<ColorPickAniContext>();
    context->vm = nullptr;
    if (env->GetVM(&context->vm) != ANI_OK || context->vm == nullptr) {
        AniUtils::AniThrow(env, "get ani vm failed.", ERROR_CODE_INTERNAL_ERROR);
        return nullptr;
    }
    if (env->GlobalReference_Create(onPicked, &context->onPickedGlobal) != ANI_OK ||
        context->onPickedGlobal == nullptr) {
        AniUtils::AniThrow(env, "create global reference of onPicked failed.", ERROR_CODE_INTERNAL_ERROR);
        return nullptr;
    }
    if (env->GlobalReference_Create(onError, &context->onErrorGlobal) != ANI_OK ||
        context->onErrorGlobal == nullptr) {
        env->GlobalReference_Delete(context->onPickedGlobal);
        context->onPickedGlobal = nullptr;
        AniUtils::AniThrow(env, "create global reference of onError failed.", ERROR_CODE_INTERNAL_ERROR);
        return nullptr;
    }
    return context;
}

// Arms the cancellable client backstop: exits as soon as the pick settles,
// rejects the promise when OnColorPicked never arrives or fails to attach.
// Without the watchdog thread the promise depends on the service callback
// alone.
void ArmPickTimeout(const std::shared_ptr<ColorPickAniContext>& context)
{
    try {
        std::thread([context]() {
            std::unique_lock<std::mutex> lock(context->settleMutex);
            if (context->settleCv.wait_for(lock, std::chrono::milliseconds(PICK_CLIENT_TIMEOUT_MS),
                [context]() { return context->settled; })) {
                return;
            }
            lock.unlock();
            ScopedAttachedEnv scopedEnv(context->vm);
            ani_env* env = scopedEnv.Get();
            if (!scopedEnv.Attached() || env == nullptr) {
                return;
            }
            if (!context->SettleOnce()) {
                return;
            }
            CallOnError(env, context, ERROR_CODE_INTERNAL_ERROR);
            DeleteGlobalRefs(env, context);
        }).detach();
    } catch (const std::system_error& e) {
        HILOGW("pickforresult ani create watchdog thread failed: %{public}s", e.what());
    }
}

// Starts the pick request and settles the promise right away when the
// request is not accepted.
void RequestPickColor(ani_env* env, const std::shared_ptr<ColorPickAniContext>& context, int32_t positionX,
    int32_t positionY, bool showValue)
{
    sptr<IColorPickerCallback> callback = new (std::nothrow) AniColorPickerCallback(context);
    if (callback == nullptr) {
        DeleteGlobalRefs(env, context);
        AniUtils::AniThrow(env, "new color picker callback failed.", ERROR_CODE_INTERNAL_ERROR);
        return;
    }

    HILOGI("pickforresult ani start calling UIServiceMgrClientIdl::PickColorForResult");
    ErrCode err = UIServiceMgrClientIdl::GetInstance()->PickColorForResult(positionX, positionY, showValue, callback);
    if (err != ERR_OK) {
        HILOGW("pickforresult ani client call failed, err: %{public}d", err);
        if (context->SettleOnce()) {
            CallOnError(env, context, err);
        }
        DeleteGlobalRefs(env, context);
        return;
    }
    HILOGI("pickforresult ani client call succeeded, waiting for OnColorPicked");
    ArmPickTimeout(context);
}
} // namespace

void ANIColorPickerControllerPickForResult(ani_env* env, [[maybe_unused]] ani_object aniClass, ani_int x, ani_int y,
    ani_boolean showValue, ani_object onPicked, ani_object onError)
{
    CHECK_NULL_VOID(env);
    CHECK_NULL_VOID(onPicked);
    CHECK_NULL_VOID(onError);
    if (!CheckPickArgs(env, x, y, onPicked, onError)) {
        return;
    }
    int32_t positionX = PICK_FALLBACK_POSITION;
    int32_t positionY = PICK_FALLBACK_POSITION;
    if (!ResolvePickPosition(env, x, y, positionX, positionY)) {
        return;
    }
    HILOGI("pickforresult ani enter, x: %{public}d, y: %{public}d, showValue: %{public}d", positionX, positionY,
        static_cast<int32_t>(showValue));

    auto context = CreatePickContext(env, onPicked, onError);
    if (context == nullptr) {
        return;
    }
    RequestPickColor(env, context, positionX, positionY, static_cast<bool>(showValue));
}
} // namespace OHOS::Ace::Ani
