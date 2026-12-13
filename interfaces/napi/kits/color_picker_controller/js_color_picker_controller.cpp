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

#include "js_color_picker_controller.h"

#include <atomic>
#include <cinttypes>
#include <memory>
#include <new>
#include <string>

#include "base/error/error_code.h"
#include "interfaces/napi/kits/utils/napi_utils.h"

#ifdef OHOS_STANDARD_SYSTEM
#include <uv.h>

#include "color_picker_callback_stub.h"
#include "display_manager.h"
#include "ui_service_mgr_client_idl.h"
#endif

namespace OHOS::Ace::Napi {
namespace {
// Fallback initial position of the color picker, in px, used when the
// default display is not reachable: the real default is the center of the
// screen. Platform independent: JSPickForResult uses these on every
// platform, only the actual picking requires OHOS_STANDARD_SYSTEM.
constexpr int32_t PICK_FALLBACK_POSITION = 100;
// Default value of showValue: the RGB value tag is hidden by default.
constexpr bool PICK_DEFAULT_SHOW_VALUE = false;

napi_value CreateErrorValue(napi_env env, int32_t errCode)
{
    std::string codeStr = std::to_string(errCode);
    napi_value code = nullptr;
    napi_create_string_utf8(env, codeStr.c_str(), codeStr.length(), &code);
    std::string message = "pickForResult failed, errCode: " + codeStr;
    napi_value msg = nullptr;
    napi_create_string_utf8(env, message.c_str(), message.length(), &msg);
    napi_value error = nullptr;
    napi_create_error(env, code, msg, &error);
    return error;
}

#ifdef OHOS_STANDARD_SYSTEM
struct ColorPickResult {
    int32_t errCode = ERROR_CODE_INTERNAL_ERROR;
    int32_t color = 0;
    // Color space of the screenshot the color was picked from,
    // ColorManager::ColorSpaceName.
    int32_t colorSpace = 0;
    // HDR luminance of the picked point in nits, 0 for SDR content.
    float brightness = 0.0f;
    int64_t timestamp = 0;
};

struct ColorPickContext {
    napi_env env = nullptr;
    napi_deferred deferred = nullptr;
    napi_threadsafe_function tsfn = nullptr;
    // Backstop timer armed on the js event loop while waiting for the
    // OnColorPicked callback: if the ui service dies mid pick the callback
    // never arrives, the timer rejects the promise and aborts the
    // threadsafe function so neither the promise nor the context hang.
    uv_timer_t* timeoutTimer = nullptr;
    std::atomic<bool> settled { false };
    // Self reference armed after the threadsafe function is created: it keeps
    // this context alive until TsfnFinalize clears it, so a queued js call
    // and the timeout timer can never use a freed context. TsfnFinalize
    // clearing it may be the last reference and destroy this object.
    std::shared_ptr<ColorPickContext> tsfnRef_;
};

// The service side pick request times out after 60s, the client backstop
// waits a bit longer so the service timeout result is normally delivered
// through the callback before the backstop fires.
constexpr uint64_t PICK_CLIENT_TIMEOUT_MS = 65000;

constexpr int32_t ALPHA_SHIFT = 24;
constexpr int32_t RED_SHIFT = 16;
constexpr int32_t GREEN_SHIFT = 8;
constexpr int32_t COLOR_CHANNEL_MASK = 0xFF;

class ColorPickerCallbackImpl : public ColorPickerCallbackStub {
public:
    // The shared ownership keeps the context alive for a late OnColorPicked
    // after the timeout backstop already settled the promise and released
    // the threadsafe function.
    explicit ColorPickerCallbackImpl(std::shared_ptr<ColorPickContext> context) : context_(std::move(context)) {}

    ~ColorPickerCallbackImpl() override = default;

    ErrCode OnColorPicked(int32_t pickErrCode, int32_t color, int32_t colorSpace, float brightness,
        int64_t timestamp) override
    {
        // Runs on a binder thread of ui service, forward the result to the JS thread.
        if (context_ == nullptr || context_->settled.load() || context_->tsfn == nullptr) {
            // The timeout backstop settled the promise already, nothing left
            // to deliver and the threadsafe function must not be touched.
            return ERR_INVALID_DATA;
        }
        auto* result = new (std::nothrow) ColorPickResult { pickErrCode, color, colorSpace, brightness, timestamp };
        if (result == nullptr) {
            return ERR_NO_MEMORY;
        }
        napi_status status = napi_call_threadsafe_function(context_->tsfn, result, napi_tsfn_blocking);
        if (status != napi_ok) {
            delete result;
            return ERR_INVALID_OPERATION;
        }
        // The js thread reference of the threadsafe function is released in
        // CallJsOnColorPicked on the js event loop, so all release and abort
        // paths are serialized on one thread and cannot double release.
        return ERR_OK;
    }

private:
    std::shared_ptr<ColorPickContext> context_;
};

void CloseTimeoutTimer(ColorPickContext* context)
{
    if (context == nullptr || context->timeoutTimer == nullptr) {
        return;
    }
    uv_timer_stop(context->timeoutTimer);
    uv_timer_t* timer = context->timeoutTimer;
    context->timeoutTimer = nullptr;
    // The handle is freed by the close callback; the timer data pointer is
    // not read anywhere after the close is requested, so the context may be
    // deleted before the callback runs.
    uv_close(reinterpret_cast<uv_handle_t*>(timer), [](uv_handle_t* handle) {
        delete reinterpret_cast<uv_timer_t*>(handle);
    });
}

void TsfnFinalize(napi_env env, void* data, void* hint)
{
    if (data == nullptr) {
        return;
    }
    auto* context = static_cast<ColorPickContext*>(data);
    CloseTimeoutTimer(context);
    // Clearing the self reference may destroy this context when the callback
    // impl is already gone: nothing below this line may touch the context.
    context->tsfnRef_ = nullptr;
}

void OnPickTimeout(uv_timer_t* timer)
{
    auto* context = static_cast<ColorPickContext*>(timer->data);
    if (context == nullptr) {
        return;
    }
    CloseTimeoutTimer(context);
    if (context->settled.exchange(true)) {
        // The callback settled the promise first, only the timer close was late.
        return;
    }
    LOGW("pickforresult client waiting for OnColorPicked timed out, reject promise");
    napi_value error = CreateErrorValue(context->env, ERROR_CODE_INTERNAL_ERROR);
    napi_reject_deferred(context->env, context->deferred, error);
    context->deferred = nullptr;
    if (context->tsfn != nullptr) {
        // Abort without draining: a late callback must not settle twice.
        napi_release_threadsafe_function(context->tsfn, napi_tsfn_abort);
        context->tsfn = nullptr;
    }
}

void ArmPickTimeout(napi_env env, ColorPickContext* context)
{
    uv_loop_t* loop = nullptr;
    napi_status status = napi_get_uv_event_loop(env, &loop);
    if (status != napi_ok || loop == nullptr) {
        // Without the loop there is no backstop, the promise then depends on
        // the service callback alone.
        LOGW("pickforresult client get uv event loop failed, no timeout backstop");
        return;
    }
    auto* timer = new (std::nothrow) uv_timer_t();
    if (timer == nullptr) {
        return;
    }
    timer->data = context;
    context->timeoutTimer = timer;
    uv_timer_init(loop, timer);
    uv_timer_start(timer, OnPickTimeout, PICK_CLIENT_TIMEOUT_MS, 0);
}

napi_value CreateColorValue(napi_env env, uint32_t color)
{
    napi_value colorObj = nullptr;
    napi_create_object(env, &colorObj);
    napi_value alphaValue = nullptr;
    napi_value redValue = nullptr;
    napi_value greenValue = nullptr;
    napi_value blueValue = nullptr;
    napi_create_uint32(env, (color >> ALPHA_SHIFT) & COLOR_CHANNEL_MASK, &alphaValue);
    napi_create_uint32(env, (color >> RED_SHIFT) & COLOR_CHANNEL_MASK, &redValue);
    napi_create_uint32(env, (color >> GREEN_SHIFT) & COLOR_CHANNEL_MASK, &greenValue);
    napi_create_uint32(env, color & COLOR_CHANNEL_MASK, &blueValue);
    napi_set_named_property(env, colorObj, "alpha", alphaValue);
    napi_set_named_property(env, colorObj, "red", redValue);
    napi_set_named_property(env, colorObj, "green", greenValue);
    napi_set_named_property(env, colorObj, "blue", blueValue);
    return colorObj;
}

napi_value BuildPickedInfo(napi_env env, const ColorPickResult* result)
{
    // Resolve with PickedColorInfo: { color: Color, colorSpace, timestamp, brightness }
    napi_value pickedInfo = nullptr;
    napi_create_object(env, &pickedInfo);
    napi_set_named_property(env, pickedInfo, "color", CreateColorValue(env,
        static_cast<uint32_t>(result->color)));
    // Color space of the screenshot the color was picked from, the graphic
    // color_manager ColorSpaceName value (SRGB = 4).
    napi_value colorSpaceValue = nullptr;
    napi_create_uint32(env, static_cast<uint32_t>(result->colorSpace), &colorSpaceValue);
    napi_set_named_property(env, pickedInfo, "colorSpace", colorSpaceValue);
    // Timestamp of the touch up that confirmed the pick, in milliseconds
    // of the monotonic clock.
    napi_value timestampValue = nullptr;
    napi_create_int64(env, result->timestamp, &timestampValue);
    napi_set_named_property(env, pickedInfo, "timestamp", timestampValue);
    // HDR luminance of the picked point in nits, 0 for SDR content.
    napi_value brightnessValue = nullptr;
    napi_create_double(env, static_cast<double>(result->brightness), &brightnessValue);
    napi_set_named_property(env, pickedInfo, "brightness", brightnessValue);
    return pickedInfo;
}

void CallJsOnColorPicked(napi_env env, napi_value jsCallback, void* context, void* data)
{
    auto* ctx = static_cast<ColorPickContext*>(context);
    auto* result = static_cast<ColorPickResult*>(data);
    if (ctx == nullptr) {
        delete result;
        return;
    }
    if (ctx->settled.exchange(true)) {
        // The timeout backstop already settled the promise, drop the late result.
        delete result;
        return;
    }
    CloseTimeoutTimer(ctx);
    if (ctx->deferred == nullptr) {
        delete result;
        return;
    }
    if (result->errCode == ERROR_CODE_NO_ERROR) {
        LOGI("pickforresult resolve promise on js thread, color: %{public}d, colorSpace: %{public}d, "
             "brightness: %{public}f, ts: %{public}" PRId64,
            result->color, result->colorSpace, result->brightness, result->timestamp);
        napi_resolve_deferred(env, ctx->deferred, BuildPickedInfo(env, result));
    } else {
        LOGI("pickforresult reject promise on js thread, errCode: %{public}d", result->errCode);
        napi_reject_deferred(env, ctx->deferred, CreateErrorValue(env, result->errCode));
    }
    ctx->deferred = nullptr;
    delete result;
    // Release the js thread reference of the threadsafe function: every
    // release and abort of the function happens on the js event loop thread,
    // serialized with the timeout backstop, so it cannot be released twice.
    if (ctx->tsfn != nullptr) {
        napi_release_threadsafe_function(ctx->tsfn, napi_tsfn_release);
        ctx->tsfn = nullptr;
    }
}

void RejectWithContext(napi_env env, const std::shared_ptr<ColorPickContext>& context, int32_t errCode)
{
    context->settled.store(true);
    napi_value error = CreateErrorValue(env, errCode);
    napi_reject_deferred(env, context->deferred, error);
    context->deferred = nullptr;
    if (context->tsfn != nullptr) {
        napi_release_threadsafe_function(context->tsfn, napi_tsfn_abort);
        context->tsfn = nullptr;
    }
}
#endif

napi_value JSPickForResult(napi_env env, napi_callback_info info)
{
    napi_escapable_handle_scope scope = nullptr;
    napi_open_escapable_handle_scope(env, &scope);

    JsColorPickerController helper(env, info);

    napi_value result = nullptr;
    napi_get_undefined(env, &result);

    // The default initial position is the center of the default screen.
    // When the display is unreachable the old fixed fallback is used and
    // the screen range check below is skipped: there is no trustworthy
    // screen size to check against.
    int32_t screenWidth = -1;
    int32_t screenHeight = -1;
    int32_t x = PICK_FALLBACK_POSITION;
    int32_t y = PICK_FALLBACK_POSITION;
#ifdef OHOS_STANDARD_SYSTEM
    auto display = OHOS::Rosen::DisplayManager::GetInstance().GetDefaultDisplay();
    if (display != nullptr) {
        screenWidth = display->GetWidth();
        screenHeight = display->GetHeight();
        x = screenWidth / 2;
        y = screenHeight / 2;
    }
#endif
    bool showValue = PICK_DEFAULT_SHOW_VALUE;
    if (!helper.CheckArgs() || !helper.ParseOptionalPosition(0, x) || !helper.ParseOptionalPosition(1, y) ||
        !helper.ParseOptionalBoolean(2, showValue)) {
        // CheckArgs or the parse helpers have already thrown a parameter error.
        napi_close_escapable_handle_scope(env, scope);
        return result;
    }
    // The explicit position must stay inside the screen, checked only
    // against the real screen size.
    if (screenWidth >= 0 && screenHeight >= 0 && (x < 0 || x > screenWidth || y < 0 || y > screenHeight)) {
        std::string errorMsg = "x must be in [0, screen width] and y must be in [0, screen height]";
        LOGE("%{public}s", errorMsg.c_str());
        NapiThrow(env, errorMsg, ERROR_CODE_PARAM_INVALID);
        napi_close_escapable_handle_scope(env, scope);
        return result;
    }
    LOGI("pickforresult JSPickForResult enter, x: %{public}d, y: %{public}d, showValue: %{public}d", x, y,
        static_cast<int32_t>(showValue));

#ifdef OHOS_STANDARD_SYSTEM
    auto context = std::make_shared<ColorPickContext>();
    context->env = env;
    napi_create_promise(env, &context->deferred, &result);

    napi_value resourceName = nullptr;
    napi_create_string_utf8(env, "JSPickForResult", NAPI_AUTO_LENGTH, &resourceName);
    // The thread_finalize_data and the call context are the context itself.
    // The self reference is armed before the creation: it keeps the context
    // alive until TsfnFinalize clears it, so queued js calls and the timeout
    // timer can never use a freed context. On a failed creation the finalizer
    // either runs and clears it, or the context simply stays alive as a
    // harmless leftover, freed memory is never reused. The callback impl
    // holds another reference for a late OnColorPicked.
    context->tsfnRef_ = context;
    napi_status status = napi_create_threadsafe_function(env, nullptr, nullptr, resourceName, 0, 1,
        context.get(), TsfnFinalize, context.get(), CallJsOnColorPicked, &context->tsfn);
    if (status != napi_ok || context->tsfn == nullptr) {
        LOGE("pickforresult create tsfn failed, status: %{public}d", status);
        context->tsfn = nullptr;
        RejectWithContext(env, context, ERROR_CODE_INTERNAL_ERROR);
        napi_escape_handle(env, scope, result, &result);
        napi_close_escapable_handle_scope(env, scope);
        return result;
    }

    sptr<IColorPickerCallback> callback = new (std::nothrow) ColorPickerCallbackImpl(context);
    if (callback == nullptr) {
        LOGE("pickforresult new callback impl failed");
        RejectWithContext(env, context, ERROR_CODE_INTERNAL_ERROR);
        napi_escape_handle(env, scope, result, &result);
        napi_close_escapable_handle_scope(env, scope);
        return result;
    }

    LOGI("pickforresult start calling UIServiceMgrClientIdl::PickColorForResult");
    ErrCode err = UIServiceMgrClientIdl::GetInstance()->PickColorForResult(x, y, showValue, callback);
    if (err != ERR_OK) {
        // Reject with the actual business or IPC error code returned by the
        // client call, so the caller can tell the failure cause apart.
        LOGW("pickforresult client call failed, err: %{public}d", err);
        RejectWithContext(env, context, err);
    } else {
        LOGI("pickforresult client call succeeded, waiting for OnColorPicked");
        ArmPickTimeout(env, context.get());
    }
#else
    LOGW("pickforresult not supported on this platform");
    napi_deferred deferred = nullptr;
    napi_create_promise(env, &deferred, &result);
    napi_value error = CreateErrorValue(env, ERROR_CODE_SYSTEMCAP_ERROR);
    napi_reject_deferred(env, deferred, error);
#endif

    napi_escape_handle(env, scope, result, &result);
    napi_close_escapable_handle_scope(env, scope);
    return result;
}
} // namespace

JsColorPickerController::JsColorPickerController(napi_env env, napi_callback_info info)
    : env_(env), argc_(argcMax)
{
    napi_value thisVar = nullptr;
    void* data = nullptr;

    // get arguments from JS
    napi_get_cb_info(env, info, &argc_, argv_, &thisVar, &data);
}

bool JsColorPickerController::CheckArgs()
{
    if (argc_ > static_cast<size_t>(argcMax)) {
        std::string errorMsg = "The number of parameters must be at most " + std::to_string(argcMax) + ".";
        LOGE("%{public}s", errorMsg.c_str());
        NapiThrow(env_, errorMsg, ERROR_CODE_PARAM_INVALID);
        return false;
    }
    return true;
}

napi_value JsColorPickerController::GetArgv(int32_t idx)
{
    if (idx >= argcMax) {
        return nullptr;
    }
    return argv_[idx];
}

bool JsColorPickerController::ParseOptionalPosition(int32_t idx, int32_t& pos)
{
    if (static_cast<int32_t>(argc_) <= idx) {
        // Optional argument not provided, keep the default.
        return true;
    }
    napi_valuetype type = napi_undefined;
    napi_typeof(env_, argv_[idx], &type);
    if (type == napi_undefined || type == napi_null) {
        return true;
    }
    if (type != napi_number) {
        std::string errorMsg = "parameter " + std::to_string(idx) + " is not of number type";
        LOGE("%{public}s", errorMsg.c_str());
        NapiThrow(env_, errorMsg, ERROR_CODE_PARAM_INVALID);
        return false;
    }

    double value = 0.0;
    napi_get_value_double(env_, argv_[idx], &value);
    if (value < 0) {
        std::string errorMsg = "parameter " + std::to_string(idx) + " must be non-negative";
        LOGE("%{public}s", errorMsg.c_str());
        NapiThrow(env_, errorMsg, ERROR_CODE_PARAM_INVALID);
        return false;
    }
    pos = static_cast<int32_t>(value);
    return true;
}

bool JsColorPickerController::ParseOptionalBoolean(int32_t idx, bool& value)
{
    if (static_cast<int32_t>(argc_) <= idx) {
        // Optional argument not provided, keep the default.
        return true;
    }
    napi_valuetype type = napi_undefined;
    napi_typeof(env_, argv_[idx], &type);
    if (type == napi_undefined || type == napi_null) {
        return true;
    }
    if (type != napi_boolean) {
        std::string errorMsg = "parameter " + std::to_string(idx) + " is not of boolean type";
        LOGE("%{public}s", errorMsg.c_str());
        NapiThrow(env_, errorMsg, ERROR_CODE_PARAM_INVALID);
        return false;
    }
    napi_get_value_bool(env_, argv_[idx], &value);
    return true;
}

static napi_value ColorPickerControllerExport(napi_env env, napi_value exports)
{
    LOGI("pickforresult ColorPickerControllerExport enter");
    napi_property_descriptor colorPickerControllerDesc[] = {
        DECLARE_NAPI_FUNCTION("pickForResult", JSPickForResult),
    };
    NAPI_CALL(env,
        napi_define_properties(env, exports,
            sizeof(colorPickerControllerDesc) / sizeof(colorPickerControllerDesc[0]), colorPickerControllerDesc));

    return exports;
}

static napi_module colorPickerControllerModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = ColorPickerControllerExport,
    .nm_modname = "arkui.colorPickerController",
    .nm_priv = ((void*)0),
    .reserved = { 0 },
};

extern "C" __attribute__((constructor)) void ColorPickerControllerRegister()
{
    LOGI("pickforresult napi module colorPickerController register");
    napi_module_register(&colorPickerControllerModule);
}
} // namespace OHOS::Ace::Napi
