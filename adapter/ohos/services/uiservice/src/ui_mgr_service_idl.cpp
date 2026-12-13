/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "ui_mgr_service_idl.h"

#include "accesstoken_kit.h"
#include "display_manager.h"
#include "hap_token_info.h"
#include "ipc_skeleton.h"
#include "pick_color_overlay.h"
#include "tokenid_kit.h"
#include "ui_service_hilog.h"
#include "ui_service_mgr_errors.h"
#include "ui_service_mgr_xcollie.h"
#include "statistic_event_manager.h"
#include "xcollie/watchdog.h"

namespace OHOS {
namespace Ace {
namespace {
constexpr int32_t UI_MGR_SERVICE_SA_ID = 7001;
constexpr uint32_t WATCHDOG_TIMEVAL = 5000;
constexpr uint32_t UI_MGR_SERVICE_TIMEOUT = 5;
// The pick color request times out if the user does not finish the pick in time.
constexpr int64_t PICK_COLOR_TIMEOUT_MS = 60000;
#ifdef UI_SERVICE_WITH_IDL
const bool REGISTER_RESULT =
    SystemAbility::MakeAndRegisterAbility(DelayedSingleton<UIMgrServiceIdl>::GetInstance().get());
#endif
} // namespace

UIMgrServiceIdl::UIMgrServiceIdl()
    : SystemAbility(UI_MGR_SERVICE_SA_ID, true), eventLoop_(nullptr), handler_(nullptr),
      state_(UIServiceRunningState::STATE_NOT_START)
{
    LOGI("Ace UIServcieIdl is created");
}

UIMgrServiceIdl::~UIMgrServiceIdl()
{
    LOGI("Ace UIServcieIdl is destroyed");
    std::lock_guard<std::recursive_mutex> lock(uiMutex_);
    callbackMap_.clear();
}

int32_t UIMgrServiceIdl::Dump(int32_t fd, const std::vector<std::u16string>& args)
{
    std::lock_guard<std::recursive_mutex> lock(uiMutex_);
    dprintf(fd, "total callbacks: %u\n", callbackMap_.size());
    if (!callbackMap_.empty()) {
        dprintf(fd, "callback keys: \n");
    }
    for (const auto& callback : callbackMap_) {
        dprintf(fd, "  %s\n", callback.first.c_str());
    }
    return UI_SERVICE_NO_ERROR;
}

void UIMgrServiceIdl::OnStart()
{
    if (state_ == UIServiceRunningState::STATE_RUNNING) {
        return;
    }
    if (!Init()) {
        return;
    }
    state_ = UIServiceRunningState::STATE_RUNNING;
    eventLoop_->Run();

    /* Publish service maybe failed, so we need call this function at the last,
     * so it can't affect the TDD test program */
    bool ret = Publish(DelayedSingleton<UIMgrServiceIdl>::GetInstance().get());
    if (!ret) {
        return;
    }
    LOGI("Ace UImanager service OnStart");
}

bool UIMgrServiceIdl::Init()
{
    std::lock_guard<std::recursive_mutex> lock(uiMutex_);
    eventLoop_ = AppExecFwk::EventRunner::Create("UIMgrServiceIdl");
    if (eventLoop_ == nullptr) {
        return false;
    }

    handler_ = std::make_shared<AppExecFwk::EventHandler>(eventLoop_);
    if (handler_ == nullptr) {
        return false;
    }

    DelayedSingleton<StatisticEventManager>::GetInstance()->Init(handler_);
    int32_t ret = HiviewDFX::Watchdog::GetInstance().AddThread("UIMgrServiceIdl", handler_, WATCHDOG_TIMEVAL);
    if (ret != 0) {
        LOGW("Add watchdog thread failed");
    }

    LOGI("Ace UIservice init success");
    return true;
}

void UIMgrServiceIdl::OnStop()
{
    std::lock_guard<std::recursive_mutex> lock(uiMutex_);
    eventLoop_->Stop();
    eventLoop_.reset();
    handler_.reset();
    state_ = UIServiceRunningState::STATE_NOT_START;
    LOGI("Ace UImanager service stop");
}

UIServiceRunningState UIMgrServiceIdl::QueryServiceState() const
{
    return state_;
}

int32_t UIMgrServiceIdl::RegisterCallBack(const AAFwk::Want& want, const sptr<IUIServiceNew>& uiService)
{
    std::lock_guard<std::recursive_mutex> lock(uiMutex_);
    if (uiService == nullptr) {
        return UI_SERVICE_IS_NULL;
    }
    if (handler_ == nullptr) {
        return UI_SERVICE_HANDLER_IS_NULL;
    }
    std::function<void()> registerFunc =
        std::bind(&UIMgrServiceIdl::HandleRegister, shared_from_this(), want, uiService);
    bool ret = handler_->PostTask(registerFunc);
    if (!ret) {
        return UI_SERVICE_POST_TASK_FAILED;
    }
    LOGI("UIServices register CallBack success");
    return NO_ERROR;
}

int32_t UIMgrServiceIdl::UnregisterCallBack(const AAFwk::Want& want)
{
    std::lock_guard<std::recursive_mutex> lock(uiMutex_);
    if (handler_ == nullptr) {
        return UI_SERVICE_HANDLER_IS_NULL;
    }
    std::function<void()> unregisterFunc = std::bind(&UIMgrServiceIdl::HandleUnregister, shared_from_this(), want);
    bool ret = handler_->PostTask(unregisterFunc);
    if (!ret) {
        return UI_SERVICE_POST_TASK_FAILED;
    }
    LOGI("UIServices unregister CallBack success");
    return NO_ERROR;
}

int32_t UIMgrServiceIdl::Push(const AAFwk::Want& want, const std::string& name, const std::string& jsonPath,
    const std::string& data, const std::string& extraData)
{
    std::map<std::string, sptr<IUIServiceNew>> callbackMap;
    {
        std::lock_guard<std::recursive_mutex> lock(uiMutex_);
        callbackMap = std::map<std::string, sptr<IUIServiceNew>>(callbackMap_);
    }
    for (auto iter = callbackMap.begin(); iter != callbackMap.end(); ++iter) {
        sptr<IUIServiceNew> uiService = iter->second;
        if (uiService == nullptr) {
            return UI_SERVICE_IS_NULL;
        }
        uiService->OnPushCallBack(want, name, jsonPath, data, extraData);
    }
    return NO_ERROR;
}

int32_t UIMgrServiceIdl::Request(const AAFwk::Want& want, const std::string& name, const std::string& data)
{
    std::map<std::string, sptr<IUIServiceNew>> callbackMap;
    {
        std::lock_guard<std::recursive_mutex> lock(uiMutex_);
        callbackMap = std::map<std::string, sptr<IUIServiceNew>>(callbackMap_);
    }
    for (auto iter = callbackMap.begin(); iter != callbackMap.end(); ++iter) {
        sptr<IUIServiceNew> uiService = iter->second;
        if (uiService == nullptr) {
            return UI_SERVICE_IS_NULL;
        }
        uiService->OnRequestCallBack(want, name, data);
    }
    return NO_ERROR;
}

int32_t UIMgrServiceIdl::ReturnRequest(
    const AAFwk::Want& want, const std::string& source, const std::string& data, const std::string& extraData)
{
    std::map<std::string, sptr<IUIServiceNew>> callbackMap;
    {
        std::lock_guard<std::recursive_mutex> lock(uiMutex_);
        callbackMap = std::map<std::string, sptr<IUIServiceNew>>(callbackMap_);
    }
    for (auto iter = callbackMap.begin(); iter != callbackMap.end(); ++iter) {
        sptr<IUIServiceNew> uiService = iter->second;
        if (uiService == nullptr) {
            return UI_SERVICE_IS_NULL;
        }
        uiService->OnReturnRequest(want, source, data, extraData);
    }
    return NO_ERROR;
}

int32_t UIMgrServiceIdl::HandleRegister(const AAFwk::Want& want, const sptr<IUIServiceNew>& uiService)
{
    std::lock_guard<std::recursive_mutex> lock(uiMutex_);
    std::string keyStr = GetCallBackKeyStr(want);
    bool exist = CheckCallBackFromMap(keyStr);
    if (exist) {
        callbackMap_.erase(keyStr);
    }
    callbackMap_.emplace(keyStr, uiService);
    return NO_ERROR;
}

int32_t UIMgrServiceIdl::HandleUnregister(const AAFwk::Want& want)
{
    std::lock_guard<std::recursive_mutex> lock(uiMutex_);
    std::string keyStr = GetCallBackKeyStr(want);
    bool exist = CheckCallBackFromMap(keyStr);
    if (!exist) {
        return NO_CALLBACK_FOR_KEY;
    }
    callbackMap_.erase(keyStr);
    return NO_ERROR;
}

std::string UIMgrServiceIdl::GetCallBackKeyStr(const AAFwk::Want& want)
{
    AppExecFwk::ElementName element = want.GetElement();
    std::string bundleName = element.GetBundleName();
    std::string keyStr = bundleName;
    return keyStr;
}

bool UIMgrServiceIdl::CheckCallBackFromMap(const std::string& key)
{
    std::lock_guard<std::recursive_mutex> lock(uiMutex_);
    auto it = callbackMap_.find(key);
    if (it == callbackMap_.end()) {
        return false;
    }
    return true;
}

int32_t UIMgrServiceIdl::OnRemoteRequest(uint32_t code, MessageParcel& data, MessageParcel& reply,
    MessageOption& option)
{
    UIServiceMgrXCollie uiServiceMgrXCollie(IpcCodeToString(code), UI_MGR_SERVICE_TIMEOUT);
    if (static_cast<IUIServiceMgrNewIpcCode>(code) ==
        IUIServiceMgrNewIpcCode::COMMAND_PICK_COLOR_FOR_RESULT) {
        LOGI("pickforresult service OnRemoteRequest received");
    }
    // PickColorForResult is open to all apps by design: the screenshot is taken and used
    // only inside ui service and the pick color app, and only the final color value is
    // returned to the caller, so no screen content is exposed to the caller.
    if (!IsSystemApp() &&
        static_cast<IUIServiceMgrNewIpcCode>(code) != IUIServiceMgrNewIpcCode::COMMAND_REPORT_STATISTIC_EVENTS &&
        static_cast<IUIServiceMgrNewIpcCode>(code) !=
            IUIServiceMgrNewIpcCode::COMMAND_REPORT_MATERIAL_STATISTIC_EVENTS &&
        static_cast<IUIServiceMgrNewIpcCode>(code) != IUIServiceMgrNewIpcCode::COMMAND_PICK_COLOR_FOR_RESULT) {
        LOGW("pickforresult gate: caller is not system app, denied, code: %{public}d", code);
        return ERR_PERMISSION_DENIED;
    }
    auto result = UIServiceMgrNewStub::OnRemoteRequest(code, data, reply, option);
    LOGI("Ace UIServcieIdl OnRemoteRequest res = %{public}d", result);
    return result;
}

const char* UIMgrServiceIdl::IpcCodeToString(uint32_t code)
{
    switch (static_cast<IUIServiceMgrNewIpcCode>(code)) {
        case IUIServiceMgrNewIpcCode::COMMAND_REGISTER_CALL_BACK:
            return "UISERVICE_REGISTER_CALLBACK";
        case IUIServiceMgrNewIpcCode::COMMAND_UNREGISTER_CALL_BACK:
            return "UISERVICE_UNREGISTER_CALLBACK";
        case IUIServiceMgrNewIpcCode::COMMAND_PUSH:
            return "UISERVICE_PUSH";
        case IUIServiceMgrNewIpcCode::COMMAND_REQUEST:
            return "UISERVICE_REQUEST";
        case IUIServiceMgrNewIpcCode::COMMAND_RETURN_REQUEST:
            return "UISERVICE_RETURN_REQUEST";
        case IUIServiceMgrNewIpcCode::COMMAND_REPORT_STATISTIC_EVENTS:
            return "UISERVICE_REPORT_STATISTIC_EVENTS";
        case IUIServiceMgrNewIpcCode::COMMAND_REPORT_MATERIAL_STATISTIC_EVENTS:
            return "UISERVICE_REPORT_MATERIAL_STATISTIC_EVENTS";
        case IUIServiceMgrNewIpcCode::COMMAND_PICK_COLOR_FOR_RESULT:
            return "UISERVICE_PICK_COLOR_FOR_RESULT";
        default:
            return "UISERVICE_UNKNOWN";
    }
}

bool UIMgrServiceIdl::IsSystemApp()
{
    uint64_t accessTokenIDEx = IPCSkeleton::GetCallingFullTokenID();
    return Security::AccessToken::TokenIdKit::IsSystemAppByFullTokenID(accessTokenIDEx);
}

bool UIMgrServiceIdl::CheckCallingBundleName(const std::string& reportedBundleName) const
{
    using namespace Security::AccessToken;
    uint32_t tokenId = IPCSkeleton::GetCallingTokenID();
    ATokenTypeEnum tokenType = AccessTokenKit::GetTokenTypeFlag(tokenId);
    if (tokenType != TOKEN_HAP) {
        LOGW("ReportStatisticEvents caller is not HAP, tokenType:%{public}d, tokenId:%{private}u",
            static_cast<int32_t>(tokenType), tokenId);
        return false;
    }
    HapTokenInfo hapInfo;
    if (AccessTokenKit::GetHapTokenInfo(tokenId, hapInfo) != 0) {
        LOGW("GetHapTokenInfo failed, tokenId:%{private}u", tokenId);
        return false;
    }
    if (hapInfo.bundleName != reportedBundleName) {
        LOGW("bundleName mismatch, reported:%{private}s, caller:%{private}s",
            reportedBundleName.c_str(), hapInfo.bundleName.c_str());
        return false;
    }
    return true;
}

int32_t UIMgrServiceIdl::ReportStatisticEvents(const AppInfoParcel& appInfo,
    const std::vector<StatisticEventInfoParcel>& events)
{
    std::lock_guard<std::recursive_mutex> lock(uiMutex_);
    if (handler_ == nullptr) {
        return UI_SERVICE_HANDLER_IS_NULL;
    }
    if (!CheckCallingBundleName(appInfo.GetBundleName())) {
        return ERR_PERMISSION_DENIED;
    }
    bool ret = handler_->PostTask([appInfo, events]() {
        DelayedSingleton<StatisticEventManager>::GetInstance()->SendStatisticEvents(appInfo, events);
    });
    if (!ret) {
        return UI_SERVICE_POST_TASK_FAILED;
    }
    return NO_ERROR;
}

int32_t UIMgrServiceIdl::ReportMaterialStatisticEvents(
    const AppInfoParcel& appInfo, const std::vector<MaterialStatisticEventInfoParcel>& events)
{
    if (handler_ == nullptr) {
        return UI_SERVICE_HANDLER_IS_NULL;
    }
    bool ret = handler_->PostTask([appInfo, events]() {
        DelayedSingleton<StatisticEventManager>::GetInstance()->SendRichStatisticEvents(appInfo, events);
    });
    if (!ret) {
        return UI_SERVICE_POST_TASK_FAILED;
    }
    return NO_ERROR;
}

int32_t UIMgrServiceIdl::PickColorForResult(
    int32_t x, int32_t y, bool showValue, const sptr<IColorPickerCallback>& colorCallback, int32_t& funcResult)
{
    // IDL convention: the return value reports the IPC status, funcResult
    // reports the business result. The generated stub only writes funcResult
    // into the reply when the return value is ERR_OK and the proxy forwards
    // non-ERR_OK values as IPC failures, so business errors must leave through
    // funcResult to stay distinguishable and transferable to the client.
    funcResult = 0;
    LOGI("pickforresult service enter, x: %{public}d, y: %{public}d, showValue: %{public}d", x, y,
        static_cast<int32_t>(showValue));
    if (colorCallback == nullptr) {
        LOGW("pickforresult service colorCallback is null");
        funcResult = UI_SERVICE_CALLBACK_INVALID;
        return NO_ERROR;
    }
    if (handler_ == nullptr) {
        LOGW("pickforresult service handler is null");
        funcResult = UI_SERVICE_HANDLER_IS_NULL;
        return NO_ERROR;
    }
    {
        std::lock_guard<std::recursive_mutex> lock(uiMutex_);
        if (pendingPickColorOverlay_ != nullptr) {
            LOGW("pickforresult service another pick request is in progress");
            funcResult = UI_SERVICE_PICK_COLOR_FAILED;
            return NO_ERROR;
        }
    }
    auto pickColorFunc = std::bind(&UIMgrServiceIdl::HandlePickColorForResult, shared_from_this(), x, y, showValue,
        colorCallback);
    bool ret = handler_->PostTask(pickColorFunc);
    if (!ret) {
        LOGW("pickforresult service post task failed");
        funcResult = UI_SERVICE_POST_TASK_FAILED;
        return NO_ERROR;
    }
    return NO_ERROR;
}

void UIMgrServiceIdl::HandlePickColorForResult(
    int32_t x, int32_t y, bool showValue, const sptr<IColorPickerCallback>& colorCallback)
{
    if (colorCallback == nullptr) {
        LOGW("pickforresult service handle colorCallback is null");
        return;
    }
    // The pending check in PickColorForResult only fast-fails on the binder
    // thread: two concurrent calls can both pass it before either handler
    // task runs. The handler tasks are serialized on the event loop, so this
    // re-check is the authoritative gate: the second request finds the pending
    // overlay set by the first one and fails cleanly.
    {
        std::lock_guard<std::recursive_mutex> lock(uiMutex_);
        if (pendingPickColorOverlay_ != nullptr) {
            LOGW("pickforresult service another pick request is in progress");
            colorCallback->OnColorPicked(UI_SERVICE_PICK_COLOR_FAILED, 0, 0, 0.0f, 0);
            return;
        }
    }
    LOGI("pickforresult service handle enter, x: %{public}d, y: %{public}d, showValue: %{public}d", x, y,
        static_cast<int32_t>(showValue));
    // 1. Take a full screen screenshot of the current display. The HDR shot
    // returns the SDR base map for the picking plus an optional linear scRGB
    // half float map of the same frame when the screen shows HDR content,
    // the brightness of the picked point is computed from that map.
    Rosen::DisplayId displayId = Rosen::DisplayManager::GetInstance().GetDefaultDisplayId();
    Rosen::DmErrorCode dmErr = Rosen::DmErrorCode::DM_ERROR_SYSTEM_INNORMAL;
    std::shared_ptr<Media::PixelMap> screenshot = nullptr;
    std::shared_ptr<Media::PixelMap> hdrScreenshot = nullptr;
    auto screenShots = Rosen::DisplayManager::GetInstance().GetScreenHDRshot(displayId, dmErr);
    if (screenShots.size() == 2 && screenShots[0] != nullptr) {
        screenshot = screenShots[0];
        hdrScreenshot = screenShots[1];
        LOGI("pickforresult service hdr shot taken, dmErr: %{public}d, hdr map: %{public}s",
            static_cast<int32_t>(dmErr), hdrScreenshot == nullptr ? "null" : "ready");
    } else {
        LOGW("pickforresult service get hdr shot failed, dmErr: %{public}d, fallback to sdr shot",
            static_cast<int32_t>(dmErr));
        dmErr = Rosen::DmErrorCode::DM_ERROR_SYSTEM_INNORMAL;
        screenshot = Rosen::DisplayManager::GetInstance().GetScreenshot(displayId, &dmErr);
    }
    if (screenshot == nullptr) {
        LOGE("pickforresult service get screenshot failed, dmErr: %{public}d", static_cast<int32_t>(dmErr));
        colorCallback->OnColorPicked(UI_SERVICE_PICK_COLOR_FAILED, 0, 0, 0.0f, 0);
        return;
    }
    LOGI("pickforresult service screenshot taken, w: %{public}d, h: %{public}d",
        screenshot->GetWidth(), screenshot->GetHeight());

    // 2. Show the self-drawing fullscreen overlay which picks the color and calls back.
    std::weak_ptr<UIMgrServiceIdl> weakService = shared_from_this();
    PickColorOverlay::FinishCallback finishCallback =
        [weakService](const std::shared_ptr<PickColorOverlay>& overlay, int32_t errCode, int32_t color,
            int32_t colorSpace, float brightness, int64_t timestamp) {
            auto service = weakService.lock();
            if (service == nullptr) {
                return;
            }
            service->FinishPickColorRequest(overlay, errCode, color, colorSpace, brightness, timestamp);
        };
    auto overlay = std::make_shared<PickColorOverlay>(screenshot, hdrScreenshot, x, y, showValue, handler_,
        finishCallback);
    if (!overlay->Init()) {
        LOGE("pickforresult service overlay init failed");
        colorCallback->OnColorPicked(UI_SERVICE_PICK_COLOR_FAILED, 0, 0, 0.0f, 0);
        return;
    }
    {
        std::lock_guard<std::recursive_mutex> lock(uiMutex_);
        pendingPickColorOverlay_ = overlay;
        pendingPickColorCallback_ = colorCallback;
    }
    // 3. Watchdog in case the user never touches up.
    auto timeoutFunc = std::bind(&UIMgrServiceIdl::HandlePickColorTimeout, shared_from_this(), overlay);
    bool ret = handler_->PostTask(timeoutFunc, PICK_COLOR_TIMEOUT_MS);
    if (!ret) {
        LOGW("pickforresult service post timeout task failed");
        FinishPickColorRequest(overlay, UI_SERVICE_POST_TASK_FAILED, 0, 0, 0.0f, 0);
    }
}

void UIMgrServiceIdl::HandlePickColorTimeout(const std::shared_ptr<PickColorOverlay>& overlay)
{
    if (overlay == nullptr) {
        return;
    }
    {
        std::lock_guard<std::recursive_mutex> lock(uiMutex_);
        if (pendingPickColorOverlay_ != overlay) {
            // The request has already been finished by the overlay or replaced by a new one.
            return;
        }
    }
    LOGW("pickforresult service pick request timeout");
    FinishPickColorRequest(overlay, UI_SERVICE_PICK_COLOR_TIMEOUT, 0, 0, 0.0f, 0);
}

void UIMgrServiceIdl::FinishPickColorRequest(const std::shared_ptr<PickColorOverlay>& overlay, int32_t errCode,
    int32_t color, int32_t colorSpace, float brightness, int64_t timestamp)
{
    sptr<IColorPickerCallback> callback;
    {
        std::lock_guard<std::recursive_mutex> lock(uiMutex_);
        if (overlay != nullptr) {
            if (pendingPickColorOverlay_ != overlay) {
                // Stale finish of an already finished request.
                LOGW("pickforresult service finish stale overlay");
                return;
            }
            pendingPickColorOverlay_ = nullptr;
        }
        callback = pendingPickColorCallback_;
        pendingPickColorCallback_ = nullptr;
    }
    if (overlay != nullptr) {
        overlay->Destroy();
    }
    if (callback == nullptr) {
        return;
    }
    LOGI("pickforresult service finish request, errCode: %{public}d, color: %{public}d, colorSpace: %{public}d",
        errCode, color, colorSpace);
    callback->OnColorPicked(errCode, color, colorSpace, brightness, timestamp);
}
} // namespace Ace
} // namespace OHOS
