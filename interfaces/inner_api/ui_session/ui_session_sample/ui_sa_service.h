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

#ifndef UI_SA_SERVICE_H
#define UI_SA_SERVICE_H

#include "ui_sa_stub.h"
#include "system_ability.h"
#include "base/utils/macros.h"
#include "event_handler.h"
#include "event_runner.h"
#include "ui_content_proxy_error_code.h"

namespace OHOS::Ace {
class IUiContentService;
class UiContentProxyRecipient;
class UiSaService final : public SystemAbility, public UiSaStub {
public:
    static UiSaService& GetInstance();

    ~UiSaService() override = default;

    void OnStart() override;

    void OnStop() override;

    int32_t Dump(int32_t fd, const std::vector<std::u16string>& args) override;

    sptr<Ace::IUiContentService> getArkUIService(int32_t windowId);

    int32_t HandleConnect(int32_t fd, sptr<IUiContentService> service, const std::vector<std::string>& params);
    void HandleGetVisibleInspectorTree(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetInspectorTree(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleInspectorTree(sptr<IUiContentService> service, const std::vector<std::string>& params, bool visible);
    void HandleGetCurrentPageName(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleSendCommand(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleSendBatchSetText(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleSendBatchSetTextWithFinishCallback(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleSendCommandWithFinishCallback(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetUIExtensionPersistentId(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleSendCommandSync(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleRegisterContentChangeCallback(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleUnregisterContentChangeCallback(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetCurrentImagesShowing(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetImagesById(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetWebInfoByRequest(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleRegisterComponentChangeEventCallback(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleUnregisterComponentChangeEventCallback(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleExeAppAIFunction(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetWebViewCurrentLanguage(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleStartWebViewTranslate(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetPageTranslateText(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleStartPageTranslate(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleEndPageTranslate(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleResetPageTranslate(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleSendPageTranslateResult(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetCurrentAbilityLanguageInfo(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetStateMgmtInfo(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleRegisterTextChangeEventCallback(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleUnregisterTextChangeEventCallback(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleRegisterSelectTextEventCallback(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleUnregisterSelectTextEventCallback(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleRegisterPageSceneRules(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleUnregisterPageSceneRules(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetPageScene(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetSpecifiedContentOffsets(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleHighlightSpecifiedContent(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetNavigationContent(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetLazyForEachData(sptr<IUiContentService> service, std::vector<std::string> params);
    void HandleGetNodesInRect(sptr<IUiContentService> service, std::vector<std::string> params);
private:
    DECLEAR_SYSTEM_ABILITY(UiSaService);

    UiSaService();
    bool EnsureConnected(const sptr<IUiContentService>& service);
    void HandleUIContentRemoteDied(int32_t windowId, const wptr<IRemoteObject>& weakRemote);
    sptr<Ace::IUiContentService> InsertUIContentServiceCache(int32_t windowId,
        const sptr<IRemoteObject>& remoteObject, const sptr<Ace::IUiContentService>& service,
        UiContentProxyRecipient* recipient);
    std::string BuildWebInfoRequestFromParams(const std::vector<std::string>& params);
    void SaveWebInfoResultToFile(const std::string& request, const std::string& result, WebRequestErrorCode code);
    static std::string GetWebInfoDumpFileName(const std::string& request);

    using DumpHandler = void(UiSaService::*)(sptr<IUiContentService>, std::vector<std::string>);
    static const std::map<std::string, DumpHandler> DUMP_MAP;

    std::mutex uiContentRemoteObjMapMtx_;
    std::map<int32_t, std::pair<sptr<IRemoteObject>, sptr<Ace::IUiContentService>>> uiContentRemoteObjMap_;
    std::shared_ptr<AppExecFwk::EventHandler> eventHandler_ = nullptr;
};
} // namespace OHOS::Ace
#endif // UI_SA_SERVICE_H
