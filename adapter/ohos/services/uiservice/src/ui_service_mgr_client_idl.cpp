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

#include "ui_service_mgr_client_idl.h"

#include "iservice_registry.h"
#include "ui_service_hilog.h"

namespace OHOS {
namespace Ace {
constexpr int32_t UI_MGR_SERVICE_SA_ID = 7001;
std::mutex UIServiceMgrClientIdl::mutex_;

std::shared_ptr<UIServiceMgrClientIdl> UIServiceMgrClientIdl::GetInstance()
{
    static auto instance = std::make_shared<UIServiceMgrClientIdl>();
    return instance;
}

UIServiceMgrClientIdl::UIServiceMgrClientIdl()
{
    LOGI("UIService Client is created");
}

UIServiceMgrClientIdl::~UIServiceMgrClientIdl()
{
    LOGI("UIService Client is destroyed");
}

ErrCode UIServiceMgrClientIdl::RegisterCallBack(const AAFwk::Want& want, const sptr<IUIServiceNew>& uiService)
{
    if (remoteObject_ == nullptr) {
        ErrCode err = Connect();
        if (err != ERR_OK) {
            LOGW("%{private}s:fail to connect UIMgrService", __func__);
            return UI_SERVICE_NOT_CONNECTED;
        }
    }
    sptr<IUIServiceMgrNew> doms = iface_cast<IUIServiceMgrNew>(remoteObject_);
    return doms->RegisterCallBack(want, uiService);
}

ErrCode UIServiceMgrClientIdl::UnregisterCallBack(const AAFwk::Want& want)
{
    if (remoteObject_ == nullptr) {
        ErrCode err = Connect();
        if (err != ERR_OK) {
            LOGW("%{private}s:fail to connect UIMgrService", __func__);
            return UI_SERVICE_NOT_CONNECTED;
        }
    }
    sptr<IUIServiceMgrNew> doms = iface_cast<IUIServiceMgrNew>(remoteObject_);
    return doms->UnregisterCallBack(want);
}

ErrCode UIServiceMgrClientIdl::Push(const AAFwk::Want& want, const std::string& name, const std::string& jsonPath,
    const std::string& data, const std::string& extraData)
{
    if (remoteObject_ == nullptr) {
        ErrCode err = Connect();
        if (err != ERR_OK) {
            LOGW("%{private}s:fail to connect UIMgrService", __func__);
            return UI_SERVICE_NOT_CONNECTED;
        }
    }
    sptr<IUIServiceMgrNew> doms = iface_cast<IUIServiceMgrNew>(remoteObject_);
    return doms->Push(want, name, jsonPath, data, extraData);
}

ErrCode UIServiceMgrClientIdl::Request(const AAFwk::Want& want, const std::string& name, const std::string& data)
{
    if (remoteObject_ == nullptr) {
        ErrCode err = Connect();
        if (err != ERR_OK) {
            LOGW("%{private}s:fail to connect UIMgrService", __func__);
            return UI_SERVICE_NOT_CONNECTED;
        }
    }
    sptr<IUIServiceMgrNew> doms = iface_cast<IUIServiceMgrNew>(remoteObject_);
    return doms->Request(want, name, data);
}

ErrCode UIServiceMgrClientIdl::ReturnRequest(const AAFwk::Want& want, const std::string& source,
    const std::string& data, const std::string& extraData)
{
    if (remoteObject_ == nullptr) {
        ErrCode err = Connect();
        if (err != ERR_OK) {
            LOGW("%{private}s:fail to connect UIMgrService", __func__);
            return UI_SERVICE_NOT_CONNECTED;
        }
    }
    sptr<IUIServiceMgrNew> doms = iface_cast<IUIServiceMgrNew>(remoteObject_);
    return doms->ReturnRequest(want, source, data, extraData);
}

ErrCode UIServiceMgrClientIdl::ShowDialog(const std::string& name, const std::string& params,
    OHOS::Rosen::WindowType windowType, int32_t x, int32_t y, int32_t width, int32_t height,
    DialogCallback callback, int32_t* id)
{
    return GET_UI_SERVICE_FAILED;
}

ErrCode UIServiceMgrClientIdl::CancelDialog(int32_t id)
{
    return GET_UI_SERVICE_FAILED;
}

ErrCode UIServiceMgrClientIdl::UpdateDialog(int32_t id, const std::string& data)
{
    return GET_UI_SERVICE_FAILED;
}

ErrCode UIServiceMgrClientIdl::ReportStatisticEvents(const AppInfoParcel& appInfo,
    const std::vector<StatisticEventInfoParcel>& events)
{
    if (remoteObject_ == nullptr) {
        ErrCode err = Connect();
        if (err != ERR_OK) {
            LOGW("%{private}s:fail to connect UIMgrService", __func__);
            return UI_SERVICE_NOT_CONNECTED;
        }
    }
    sptr<IUIServiceMgrNew> doms = iface_cast<IUIServiceMgrNew>(remoteObject_);
    return doms->ReportStatisticEvents(appInfo, events);
}

ErrCode UIServiceMgrClientIdl::ReportMaterialStatisticEvents(
    const AppInfoParcel& appInfo, const std::vector<MaterialStatisticEventInfoParcel>& events)
{
    if (remoteObject_ == nullptr) {
        ErrCode err = Connect();
        if (err != ERR_OK) {
            LOGW("%{private}s:fail to connect UIMgrService", __func__);
            return UI_SERVICE_NOT_CONNECTED;
        }
    }
    sptr<IUIServiceMgrNew> doms = iface_cast<IUIServiceMgrNew>(remoteObject_);
    return doms->ReportMaterialStatisticEvents(appInfo, events);
}

ErrCode UIServiceMgrClientIdl::PickColorForResult(
    int32_t x, int32_t y, bool showValue, const sptr<IColorPickerCallback>& colorCallback)
{
    LOGI("pickforresult client enter, x: %{public}d, y: %{public}d, showValue: %{public}d", x, y,
        static_cast<int32_t>(showValue));
    if (colorCallback == nullptr) {
        LOGW("pickforresult client colorCallback is null");
        return UI_SERVICE_CALLBACK_INVALID;
    }
    if (remoteObject_ == nullptr) {
        ErrCode err = Connect();
        if (err != ERR_OK) {
            LOGW("pickforresult client fail to connect UIMgrService");
            return UI_SERVICE_NOT_CONNECTED;
        }
    }
    LOGI("pickforresult client connected to UIMgrService");
    sptr<IUIServiceMgrNew> doms = iface_cast<IUIServiceMgrNew>(remoteObject_);
    if (doms == nullptr) {
        LOGW("pickforresult client fail to get IUIServiceMgrNew proxy");
        return GET_UI_SERVICE_FAILED;
    }
    int32_t funcResult = 0;
    ErrCode errCode = doms->PickColorForResult(x, y, showValue, colorCallback, funcResult);
    LOGI("pickforresult client proxy call ret: %{public}d, funcResult: %{public}d", errCode, funcResult);
    if (errCode != ERR_OK) {
        // IPC level failure, the request never reached the service.
        return errCode;
    }
    // Business result: 0 means the request was accepted and the outcome is
    // delivered asynchronously through OnColorPicked, non-zero is the business
    // error code the service rejected the call with.
    return funcResult;
}

/**
 * Connect ui_service manager service.
 *
 * @return Returns ERR_OK on success, others on failure.
 */
ErrCode UIServiceMgrClientIdl::Connect()
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (remoteObject_ != nullptr) {
        return ERR_OK;
    }
    sptr<ISystemAbilityManager> systemManager = SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (systemManager == nullptr) {
        LOGW("%{private}s:fail to get Registry", __func__);
        return GET_UI_SERVICE_FAILED;
    }
    remoteObject_ = systemManager->GetSystemAbility(UI_MGR_SERVICE_SA_ID);
    if (remoteObject_ == nullptr) {
        LOGW("%{private}s:fail to connect UIMgrService", __func__);
        return GET_UI_SERVICE_FAILED;
    }
    return ERR_OK;
}
}  // namespace Ace
}  // namespace OHOS
