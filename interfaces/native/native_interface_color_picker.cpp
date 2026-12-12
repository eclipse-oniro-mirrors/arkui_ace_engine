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

#include <atomic>
#include <cinttypes>
#include <memory>
#include <new>
#include <uv.h>

#include "base/log/log_wrapper.h"
#include "interfaces/native/native_type.h"

#ifdef OHOS_PLATFORM
#include "base/error/error_code.h"
#include "color_picker_callback_stub.h"
#include "display_manager.h"
#include "ui_service_mgr_client_idl.h"
#endif

namespace {
#ifdef OHOS_PLATFORM
using OHOS::Ace::ColorPickerCallbackStub;
using OHOS::Ace::UIServiceMgrClientIdl;
using OHOS::ErrCode;
using OHOS::ERR_INVALID_DATA;
using OHOS::ERR_OK;
using OHOS::sptr;

constexpr char API_NAME[] = "OH_ArkUI_ColorPickerController_PickForResult";
constexpr int32_t ALPHA_SHIFT = 24;
constexpr int32_t RED_SHIFT = 16;
constexpr int32_t GREEN_SHIFT = 8;
constexpr int32_t COLOR_CHANNEL_MASK = 0xFF;

struct PickedColorInfoImpl {
    uint32_t alpha = 0;
    uint32_t red = 0;
    uint32_t green = 0;
    uint32_t blue = 0;
    OH_ArkUI_ColorSpace colorSpace = OH_ARKUI_COLOR_SPACE_UNKNOWN;
    uint64_t timestamp = 0;
    float brightness = 0.0f;
};

struct CapickRequest {
    OH_ArkUI_PickForResultCallback callback = nullptr;
    int32_t errCode = 0;
    int32_t color = 0;
    // Color space of the screenshot the color was picked from, the graphic
    // color_manager ColorSpaceName value.
    int32_t colorSpace = 0;
    // HDR luminance of the picked point in nits, 1.0 for SDR content.
    float brightness = 0.0f;
    // Timestamp of the touch up that confirmed the pick, in milliseconds
    // of the monotonic clock.
    int64_t timestamp = 0;
    std::atomic<bool> delivered { false };

    // Async delivery: only when the calling thread polls the uv default
    // loop (the arkui native main thread always does). The binder thread
    // signals the loop, the callback runs on the calling thread.
    uv_async_t async {};
    std::atomic<bool> asyncSent { false };
    bool loopMode = false;
};

// The graphic color_manager ColorSpaceName and the api OH_ArkUI_ColorSpace
// enumerations share their values on the common range, the H_LOG entries
// land on the api BT.2020 log entries and the rest has no api counterpart.
OH_ArkUI_ColorSpace ConvertColorSpaceNameToApi(int32_t colorSpaceName)
{
    switch (colorSpaceName) {
        case 0:  // NONE
        case 1:  // ADOBE_RGB
        case 2:  // DCI_P3
        case 3:  // DISPLAY_P3
        case 4:  // SRGB
        case 5:  // CUSTOM
        case 6:  // BT709
        case 7:  // BT601_EBU
        case 8:  // BT601_SMPTE_C
        case 9:  // BT2020_HLG
        case 10: // BT2020_PQ
        case 11: // P3_HLG
        case 12: // P3_PQ
        case 13: // ADOBE_RGB_LIMIT
        case 14: // DISPLAY_P3_LIMIT
        case 15: // SRGB_LIMIT
        case 16: // BT709_LIMIT
        case 17: // BT601_EBU_LIMIT
        case 18: // BT601_SMPTE_C_LIMIT
        case 19: // BT2020_HLG_LIMIT
        case 20: // BT2020_PQ_LIMIT
        case 21: // P3_HLG_LIMIT
        case 22: // P3_PQ_LIMIT
        case 23: // LINEAR_P3
        case 24: // LINEAR_SRGB
        case 25: // LINEAR_BT2020
            return static_cast<OH_ArkUI_ColorSpace>(colorSpaceName);
        case 37: // H_LOG
            return OH_ARKUI_COLOR_SPACE_BT2020_LOG_LIMIT;
        case 38: // H_LOG_FULL
            return OH_ARKUI_COLOR_SPACE_BT2020_LOG_FULL;
        default:
            return OH_ARKUI_COLOR_SPACE_UNKNOWN;
    }
}

void InvokeUserCallback(CapickRequest* request)
{
    const int32_t errCode = request->errCode;
    if (errCode != 0) {
        request->callback(errCode, nullptr);
        return;
    }
    const int32_t color = request->color;
    PickedColorInfoImpl info;
    info.alpha = static_cast<uint32_t>((color >> ALPHA_SHIFT) & COLOR_CHANNEL_MASK);
    info.red = static_cast<uint32_t>((color >> RED_SHIFT) & COLOR_CHANNEL_MASK);
    info.green = static_cast<uint32_t>((color >> GREEN_SHIFT) & COLOR_CHANNEL_MASK);
    info.blue = static_cast<uint32_t>(color & COLOR_CHANNEL_MASK);
    info.colorSpace = ConvertColorSpaceNameToApi(request->colorSpace);
    info.brightness = request->brightness;
    info.timestamp = static_cast<uint64_t>(request->timestamp);
    request->callback(0, reinterpret_cast<const OH_ArkUI_PickedColorInfo*>(&info));
}

void CapickAsyncClose(uv_handle_t* handle)
{
    delete reinterpret_cast<CapickRequest*>(handle->data);
}

void CapickAsyncCallback(uv_async_t* async)
{
    auto* request = static_cast<CapickRequest*>(async->data);
    if (request == nullptr || request->delivered.exchange(true)) {
        return;
    }
    // Runs on the calling thread's event loop: the callback fires on the
    // thread that called the API.
    InvokeUserCallback(request);
    uv_close(reinterpret_cast<uv_handle_t*>(&request->async), CapickAsyncClose);
}

class CapickCallbackImpl : public ColorPickerCallbackStub {
public:
    explicit CapickCallbackImpl(std::shared_ptr<CapickRequest> request) : request_(std::move(request)) {}
    ~CapickCallbackImpl() override = default;

    ErrCode OnColorPicked(int32_t pickErrCode, int32_t color, int32_t colorSpace, float brightness,
        int64_t timestamp) override
    {
        // Runs on a binder thread of ui service.
        auto request = request_;
        if (request == nullptr || request->delivered.load()) {
            return ERR_INVALID_DATA;
        }
        request->errCode = pickErrCode;
        request->color = color;
        request->colorSpace = colorSpace;
        request->brightness = brightness;
        request->timestamp = timestamp;
        if (request->loopMode && !request->asyncSent.exchange(true)) {
            // The calling thread has an event loop: signal it, the
            // callback will run on the calling thread.
            uv_async_send(&request->async);
        } else if (!request->loopMode) {
            // The calling thread has no event loop: invoke the callback
            // on this binder thread. The caller is responsible for any
            // thread switch needed by the application logic.
            if (!request->delivered.exchange(true)) {
                InvokeUserCallback(request.get());
            }
        }
        return ERR_OK;
    }

private:
    std::shared_ptr<CapickRequest> request_;
};

bool ThreadHasUvLoop()
{
    uv_loop_t* loop = uv_default_loop();
    return loop != nullptr && uv_loop_alive(loop) != 0;
}

void DeleteRequest(CapickRequest* request)
{
    if (request == nullptr) {
        return;
    }
    if (request->loopMode) {
        if (!request->delivered.exchange(true)) {
            uv_close(reinterpret_cast<uv_handle_t*>(&request->async), CapickAsyncClose);
        }
    } else {
        // The binder thread path frees the request via the shared_ptr
        // reference counting when the callback impl is destroyed.
    }
}
#endif
} // namespace

#ifdef __cplusplus
extern "C" {
#endif

#ifdef OHOS_PLATFORM
uint32_t OH_ArkUI_PickedColorInfo_GetAlpha(const OH_ArkUI_PickedColorInfo* info)
{
    auto* impl = reinterpret_cast<const PickedColorInfoImpl*>(info);
    return (impl == nullptr) ? 0 : impl->alpha;
}

uint32_t OH_ArkUI_PickedColorInfo_GetRed(const OH_ArkUI_PickedColorInfo* info)
{
    auto* impl = reinterpret_cast<const PickedColorInfoImpl*>(info);
    return (impl == nullptr) ? 0 : impl->red;
}

uint32_t OH_ArkUI_PickedColorInfo_GetGreen(const OH_ArkUI_PickedColorInfo* info)
{
    auto* impl = reinterpret_cast<const PickedColorInfoImpl*>(info);
    return (impl == nullptr) ? 0 : impl->green;
}

uint32_t OH_ArkUI_PickedColorInfo_GetBlue(const OH_ArkUI_PickedColorInfo* info)
{
    auto* impl = reinterpret_cast<const PickedColorInfoImpl*>(info);
    return (impl == nullptr) ? 0 : impl->blue;
}

OH_ArkUI_ColorSpace OH_ArkUI_PickedColorInfo_GetColorSpace(const OH_ArkUI_PickedColorInfo* info)
{
    auto* impl = reinterpret_cast<const PickedColorInfoImpl*>(info);
    return (impl == nullptr) ? OH_ARKUI_COLOR_SPACE_UNKNOWN : impl->colorSpace;
}

uint64_t OH_ArkUI_PickedColorInfo_GetTimestamp(const OH_ArkUI_PickedColorInfo* info)
{
    auto* impl = reinterpret_cast<const PickedColorInfoImpl*>(info);
    return (impl == nullptr) ? 0 : impl->timestamp;
}

float OH_ArkUI_PickedColorInfo_GetBrightness(const OH_ArkUI_PickedColorInfo* info)
{
    auto* impl = reinterpret_cast<const PickedColorInfoImpl*>(info);
    return (impl == nullptr) ? 0.0f : impl->brightness;
}
#endif

ArkUI_ErrorCode OH_ArkUI_ColorPickerController_PickForResult(
    int32_t x, int32_t y, bool showValue, OH_ArkUI_PickForResultCallback callback)
{
    if (callback == nullptr) {
        return ARKUI_ERROR_CODE_PARAM_INVALID;
    }
#ifdef OHOS_PLATFORM
    // The explicit position must stay inside the screen. The check is
    // skipped when the default display is unreachable: the ui service
    // clamps the position as a last line of defense.
    auto display = OHOS::Rosen::DisplayManager::GetInstance().GetDefaultDisplay();
    if (display != nullptr && (x < 0 || x > display->GetWidth() || y < 0 || y > display->GetHeight())) {
        LOGW("%{public}s position out of screen, x: %{public}d, y: %{public}d", API_NAME, x, y);
        return ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto* request = new (std::nothrow) CapickRequest();
    if (request == nullptr) {
        return ARKUI_ERROR_CODE_INTERNAL_ERROR;
    }
    request->callback = callback;
    request->loopMode = ThreadHasUvLoop();
    LOGI("%{public}s enter, x: %{public}d, y: %{public}d, showValue: %{public}d, loopMode: %{public}d",
        API_NAME, x, y, static_cast<int32_t>(showValue), static_cast<int32_t>(request->loopMode));

    if (request->loopMode) {
        request->async.data = request;
        uv_loop_t* loop = uv_default_loop();
        if (loop == nullptr || uv_async_init(loop, &request->async, CapickAsyncCallback) != 0) {
            delete request;
            return ARKUI_ERROR_CODE_INTERNAL_ERROR;
        }
    }

    sptr<ColorPickerCallbackStub> remoteCallback = new (std::nothrow) CapickCallbackImpl(
        std::shared_ptr<CapickRequest>(request, DeleteRequest));
    if (remoteCallback == nullptr) {
        DeleteRequest(request);
        return ARKUI_ERROR_CODE_INTERNAL_ERROR;
    }
    ErrCode err = UIServiceMgrClientIdl::GetInstance()->PickColorForResult(
        x, y, showValue, remoteCallback);
    if (err != ERR_OK) {
        LOGW("%{public}s client call failed, err: %{public}d", API_NAME, err);
        request->delivered.store(true);
        callback(err, nullptr);
        DeleteRequest(request);
        return ARKUI_ERROR_CODE_NO_ERROR;
    }
    // Non-blocking return: the result arrives asynchronously.
    // - loop mode: the callback fires on the calling thread's event loop.
    // - no loop: the callback fires on a binder thread, the caller is
    //   responsible for any thread switch.
    return ARKUI_ERROR_CODE_NO_ERROR;
#else
    LOGW("%{public}s not supported on this platform", API_NAME);
    return ARKUI_ERROR_CODE_INTERNAL_ERROR;
#endif
}

#ifdef __cplusplus
};
#endif
