/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "interfaces/inner_api/ui_session/ui_content_stub.h"

#include "accesstoken_kit.h"
#include "ipc_skeleton.h"

#include "adapter/ohos/entrance/ui_session/ui_session_manager_ohos.h"
#include "ui_content_errors.h"

#include "adapter/ohos/entrance/ui_session/content_change_config_impl.h"
#include "adapter/ohos/entrance/ui_session/get_inspector_tree_config_impl.h"
#include "adapter/ohos/entrance/ui_session/include/ui_session_log.h"
#include "adapter/ohos/entrance/ui_session/ui_translate_request_util.h"

namespace OHOS::Ace {
bool UiContentStub::IsTrustedCallerUid(uint32_t uid)
{
    constexpr uint32_t ROOT_UID = 0;
    constexpr uint32_t UI_SA_UID = 16666;
    constexpr uint32_t MSDP_UID = 6699;
    constexpr uint32_t AI_APP_CONTROLLER_SERVICE_UID = 7101;
    constexpr uint32_t trustedCallerUids[] = {
        ROOT_UID,                      // root, for device debug tools
        UI_SA_UID,                     // ui_sa, sa id 16666
        MSDP_UID,                      // msdp
        AI_APP_CONTROLLER_SERVICE_UID, // ai_app_controller_service
    };
    for (auto trustedUid : trustedCallerUids) {
        if (trustedUid == uid) {
            return true;
        }
    }
    return false;
}

bool UiContentStub::IsTrustedCaller() const
{
    using namespace Security::AccessToken;
    const auto tokenId = IPCSkeleton::GetCallingTokenID();
    if (AccessTokenKit::GetTokenTypeFlag(tokenId) != ATokenTypeEnum::TOKEN_NATIVE) {
        LOGW("Not SA called, tokenId:%{private}u", tokenId);
        return false;
    }
    const auto uid = IPCSkeleton::GetCallingUid();
    if (!IsTrustedCallerUid(uid)) {
        LOGW("ui_session caller rejected, uid:%{public}d, pid:%{public}d",
            static_cast<int32_t>(uid), static_cast<int32_t>(IPCSkeleton::GetCallingRealPid()));
        return false;
    }
    LOGD("SA called, tokenId:%{private}u, uid:%{public}d", tokenId, static_cast<int32_t>(uid));
    return true;
}

int32_t UiContentStub::OnRemoteRequest(uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    if (!IsTrustedCaller()) {
        return -1;
    }
    if (data.ReadInterfaceToken() != GetDescriptor()) {
        LOGW("ui_session InterfaceToken check failed");
        return -1;
    }
    switch (code) {
        case GET_UI_EXTENSION_PERSISTENT_ID:
            return GetUIExtensionPersistentIdInner(data, reply);
        case UI_CONTENT_SERVICE_GET_TREE: {
            GetInspectorTreeInner(data, reply, option);
            break;
        }
        case UI_CONTENT_CONNECT: {
            return ConnectInner(data, reply, option);
        }
        case REGISTER_CLICK_EVENT: {
            RegisterClickEventCallbackInner(data, reply, option);
            break;
        }
        case REGISTER_SEARCH_EVENT: {
            RegisterSearchEventCallbackInner(data, reply, option);
            break;
        }
        case REGISTER_TEXT_CHANGE_EVENT: {
            RegisterTextChangeEventCallbackInner(data, reply, option);
            break;
        }
        case REGISTER_ROUTER_CHANGE_EVENT: {
            RegisterRouterChangeEventCallbackInner(data, reply, option);
            break;
        }
        case REGISTER_COMPONENT_EVENT: {
            RegisterComponentChangeEventCallbackInner(data, reply, option);
            break;
        }
        case REGISTER_SCROLL_EVENT: {
            RegisterScrollEventCallbackInner(data, reply, option);
            break;
        }
        case REGISTER_LIFE_CYCLE_EVENT: {
            RegisterLifeCycleEventCallbackInner(data, reply, option);
            break;
        }
        case REGISTER_SELECT_TEXT_EVENT: {
            RegisterSelectTextEventCallbackInner(data, reply, option);
            break;
        }
        case SENDCOMMAND_SYNC_EVENT: {
            SendCommandInnerSync(data, reply, option);
            break;
        }
        case SENDCOMMAND_EVENT: {
            SendCommandInner(data, reply, option);
            break;
        }
        case UNREGISTER_CLICK_EVENT: {
            UnregisterClickEventCallbackInner(data, reply, option);
            break;
        }
        case UNREGISTER_SEARCH_EVENT: {
            UnregisterSearchEventCallbackInner(data, reply, option);
            break;
        }
        case UNREGISTER_TEXT_CHANGE_EVENT: {
            UnregisterTextChangeEventCallbackInner(data, reply, option);
            break;
        }
        case UNREGISTER_ROUTER_CHANGE_EVENT: {
            UnregisterRouterChangeEventCallbackInner(data, reply, option);
            break;
        }
        case UNREGISTER_COMPONENT_EVENT: {
            UnregisterComponentChangeEventCallbackInner(data, reply, option);
            break;
        }
        case UNREGISTER_WEB_UNFOCUS_EVENT: {
            UnregisterWebUnfocusEventCallbackInner(data, reply, option);
            break;
        }
        case UNREGISTER_SCROLL_EVENT: {
            UnregisterScrollEventCallbackInner(data, reply, option);
            break;
        }
        case UNREGISTER_LIFE_CYCLE_EVENT: {
            UnregisterLifeCycleEventCallbackInner(data, reply, option);
            break;
        }
        case UNREGISTER_SELECT_TEXT_EVENT: {
            UnregisterSelectTextEventCallbackInner(data, reply, option);
            break;
        }
        case RESET_ALL_TEXT: {
            ResetTranslateTextAllInner(data, reply, option);
            break;
        }
        case RESET_TEXT_BY_ID: {
            ResetTranslateTextInner(data, reply, option);
            break;
        }
        case GET_WEB_VIEW_LANGUAGE: {
            GetWebViewCurrentLanguageInner(data, reply, option);
            break;
        }
        case GET_WEB_TRANSLATE_TEXT: {
            GetWebViewTranslateTextInner(data, reply, option);
            break;
        }
        case CONTINUE_GET_WEB_TEXT: {
            StartWebViewTranslateInner(data, reply, option);
            break;
        }
        case SEND_TRANSLATE_RESULT: {
            SendTranslateResultInner(data, reply, option);
            break;
        }
        case END_WEB_TRANSLATE: {
            EndWebViewTranslateInner(data, reply, option);
            break;
        }
        case SEND_TRANSLATE_RESULT_STR: {
            SendTranslateResultStrInner(data, reply, option);
            break;
        }
        case GET_CURRENT_PAGE_NAME: {
            GetCurrentPageNameInner(data, reply, option);
            break;
        }
        case GET_CURRENT_SHOWING_IMAGE: {
            GetCurrentImagesShowingInner(data, reply, option);
            break;
        }
        case GET_VISIBLE_TREE: {
            GetVisibleInspectorTreeInner(data, reply, option);
            break;
        }
        case SEND_COMMAND: {
            SendCommandKeyCodeInner(data, reply, option);
            break;
        }
        case EXE_APP_AI_FUNCTION: {
            ExeAppAIFunctionInner(data, reply, option);
            break;
        }
        case GET_SPECIFIED_CONTENT_OFFSETS: {
            GetSpecifiedContentOffsetsInner(data, reply, option);
            break;
        }
        case HIGHLIGHT_SPECIFIED_CONTENT: {
            HighlightSpecifiedContentInner(data, reply, option);
            break;
        }
        case GET_MULTI_IMAGES_BY_ID: {
            GetMultiImagesByIdInner(data, reply, option);
            break;
        }
        case REGISTER_CONTENT_CHANGE: {
            RegisterContentChangeCallbackInner(data, reply, option);
            break;
        }
        case UNREGISTER_CONTENT_CHANGE: {
            UnregisterContentChangeCallbackInner(data, reply, option);
            break;
        }
        case GET_HIT_TEST_NODE_INFO_FOR_TOUCH: {
            GetHitTestNodeInfoForTouchInner(data, reply, option);
            break;
        }
        case REQUEST_STATE_MGMT_INFO: {
            GetStateMgmtInfoInner(data, reply, option);
            break;
        }
        case GET_WEBINFO_BY_REQUEST: {
            GetWebInfoByRequestInner(data, reply, option);
            break;
        }
        case GET_PAGE_TRANSLATE_TEXT: {
            GetPageTranslateTextInner(data, reply, option);
            break;
        }
        case START_PAGE_TRANSLATE: {
            StartPageTranslateInner(data, reply, option);
            break;
        }
        case END_PAGE_TRANSLATE: {
            EndPageTranslateInner(data, reply, option);
            break;
        }
        case RESET_PAGE_TRANSLATE: {
            ResetPageTranslateInner(data, reply, option);
            break;
        }
        case SEND_PAGE_TRANSLATE_RESULT: {
            SendPageTranslateResultInner(data, reply, option);
            break;
        }
        case GET_CURRENT_ABILITY_LANGUAGE_INFO: {
            GetCurrentAbilityLanguageInfoInner(data, reply, option);
            break;
        }
        case REGISTER_PAGE_SCENE_RULES: {
            RegisterPageSceneRulesInner(data, reply, option);
            break;
        }
        case UNREGISTER_PAGE_SCENE_RULES: {
            UnregisterPageSceneRulesInner(data, reply, option);
            break;
        }
        case GET_PAGE_SCENE: {
            GetPageSceneInner(data, reply, option);
            break;
        }
        case GET_NAVIGATION_CONTENT_BY_POINT: {
            GetNavigationContentByPointInner(data, reply, option);
            break;
        }
        case GET_LAZY_FOREACH_DATA_BY_POINT: {
            GetLazyForEachDataByPointInner(data, reply, option);
            break;
        }
        case GET_NODES_IN_RECT: {
            GetNodesInRectInner(data, reply, option);
            break;
        }
        case SENDCOMMAND_EVENT_WITH_FINISH_CALLBACK: {
            return SendCommandWithFinishCallbackInner(data, reply, option);
        }
        case SEND_COMMAND_WITH_FINISH_CALLBACK: {
            return SendCommandKeyCodeWithFinishCallbackInner(data, reply, option);
        }
        default: {
            LOGI("ui_session unknown transaction code %{public}d", code);
            return IPCObjectStub::OnRemoteRequest(code, data, reply, option);
        }
    }
    return 0;
}

namespace {
// Read the trailing windowId field. It is always appended by the matching proxy
// of the same image. A failed read keeps the original routing (-1).
int32_t ReadWindowId(MessageParcel& data)
{
    int32_t windowId = -1;
    if (!data.ReadInt32(windowId)) {
        return -1;
    }
    return windowId;
}
} // namespace

int32_t UiContentStub::GetUIExtensionPersistentIdInner(MessageParcel& data, MessageParcel& reply)
{
    int32_t componentNodeId = -1;
    if (!data.ReadInt32(componentNodeId)) {
        return PARAM_INVALID;
    }
    int32_t persistentId = -1;
    int32_t result = GetUIExtensionPersistentId(componentNodeId, persistentId, ReadWindowId(data));
    if (result != NO_ERROR) {
        persistentId = -1;
    }
    if (!reply.WriteInt32(result) || !reply.WriteInt32(persistentId)) {
        return REPLY_ERROR;
    }
    return NO_ERROR;
}

int32_t UiContentStub::GetInspectorTreeInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    GetInspectorTreeConfigImpl* configImplPtr = data.ReadParcelable<GetInspectorTreeConfigImpl>();
    if (!configImplPtr) {
        LOGW("GetInspectorTreeInner read GetInspectorTreeConfigImpl failed");
        return FAILED;
    }
    if (configImplPtr->GetConfig().inputCheckInterval == 0) {
        LOGW("GetInspectorTreeInner inputCheckInterval is invalid");
        delete configImplPtr;
        return PARAM_INVALID;
    }
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("getInspectorTree", processId);
    GetInspectorTree(nullptr, configImplPtr->GetConfig(),
        DEFAULT_INSPECTOR_TREE_CALLBACK_TIMEOUT_MS, ReadWindowId(data));
    delete configImplPtr;
    return NO_ERROR;
}

int32_t UiContentStub::ConnectInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    sptr<IRemoteObject> reportProxy = data.ReadRemoteObject();
    if (reportProxy == nullptr) {
        LOGW("read reportProxy object is nullptr,connect failed");
        return FAILED;
    }
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManagerOhos* uisession = reinterpret_cast<UiSessionManagerOhos*>(UiSessionManager::GetInstance());
    int32_t result = uisession->SaveReportProxy(reportProxy, processId);
    if (result != NO_ERROR) {
        return result;
    }
    uisession->SendBaseInfo(processId);
    return NO_ERROR;
}

int32_t UiContentStub::RegisterPageSceneRulesInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    std::string ruleJson = data.ReadString();
    reply.WriteInt32(RegisterPageSceneRules(ruleJson, nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::UnregisterPageSceneRulesInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    std::string ruleSetId = data.ReadString();
    reply.WriteInt32(UnregisterPageSceneRules(ruleSetId));
    return NO_ERROR;
}

int32_t UiContentStub::GetPageSceneInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    std::string ruleJsonOrRuleSetId = data.ReadString();
    reply.WriteInt32(GetPageScene(ruleJsonOrRuleSetId, nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::GetNavigationContentByPointInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    float x = data.ReadFloat();
    float y = data.ReadFloat();
    std::string pattern = data.ReadString();
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("componentTreeQuery", processId);
    reply.WriteInt32(GetNavigationContentByPoint(x, y, pattern, nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::GetLazyForEachDataByPointInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    float x = data.ReadFloat();
    float y = data.ReadFloat();
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("lazyForEachQuery", processId);
    reply.WriteInt32(GetLazyForEachDataByPoint(x, y, nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::GetNodesInRectInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    float x1 = data.ReadFloat();
    float y1 = data.ReadFloat();
    float x2 = data.ReadFloat();
    float y2 = data.ReadFloat();
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("nodesInRectQuery", processId);
    reply.WriteInt32(GetNodesInRect(x1, y1, x2, y2, nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::RegisterClickEventCallbackInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(RegisterClickEventCallback(nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::RegisterRouterChangeEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(RegisterRouterChangeEventCallback(nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::RegisterSearchEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(RegisterSearchEventCallback(nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::RegisterTextChangeEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(RegisterTextChangeEventCallback(nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::RegisterComponentChangeEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    uint32_t mask = data.ReadUint32();
    reply.WriteInt32(RegisterComponentChangeEventCallback(nullptr, mask));
    return NO_ERROR;
}

int32_t UiContentStub::RegisterWebUnfocusEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(RegisterWebUnfocusEventCallback(nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::RegisterScrollEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(RegisterScrollEventCallback(nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::RegisterLifeCycleEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(RegisterLifeCycleEventCallback(nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::RegisterSelectTextEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(RegisterSelectTextEventCallback(nullptr));
    return NO_ERROR;
}

namespace {
// Read the trailing SecurityAuthInfo fields. Old proxies do not append them;
// ReadBool/ReadUint64 then leave the legacy defaults in place.
SecurityAuthInfo ReadSecurityAuthInfo(MessageParcel& data)
{
    SecurityAuthInfo securityAuth;
    securityAuth.needSecurityAuth = data.ReadBool();
    uint64_t agentTokenId = 0;
    if (data.ReadUint64(agentTokenId)) {
        securityAuth.agentTokenId = agentTokenId;
    }
    securityAuth.callingUid = static_cast<int32_t>(IPCSkeleton::GetCallingUid());
    return securityAuth;
}
} // namespace

int32_t UiContentStub::SendCommandInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t id = data.ReadInt32();
    std::string command = data.ReadString();
    SecurityAuthInfo securityAuth = ReadSecurityAuthInfo(data);
    reply.WriteInt32(SendCommand(id, command, securityAuth, ReadWindowId(data)));
    return NO_ERROR;
}

int32_t UiContentStub::SendCommandInnerSync(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t id = data.ReadInt32();
    std::string command = data.ReadString();
    SecurityAuthInfo securityAuth = ReadSecurityAuthInfo(data);
    int32_t result = SendCommandSync(id, command, securityAuth, ReadWindowId(data));
    if (!reply.WriteInt32(result)) {
        LOGE("SendCommandInnerSync write reply failed");
        return FAILED;
    }
    return NO_ERROR;
}

int32_t UiContentStub::SendCommandKeyCodeInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    std::string command = data.ReadString();
    SecurityAuthInfo securityAuth = ReadSecurityAuthInfo(data);
    reply.WriteInt32(SendCommand(command, securityAuth, ReadWindowId(data)));
    return NO_ERROR;
}

int32_t UiContentStub::SendCommandWithFinishCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    uint64_t requestId = 0;
    int32_t id = 0;
    if (!data.ReadUint64(requestId) || requestId == 0 || !data.ReadInt32(id)) {
        LOGW("SendCommandWithFinishCallbackInner read parcel failed");
        return FAILED;
    }
    std::string command;
    if (!data.ReadString(command)) {
        return FAILED;
    }
    SecurityAuthInfo securityAuth = ReadSecurityAuthInfo(data);
    int32_t windowId = ReadWindowId(data);
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    auto callback = UiSessionManager::GetInstance()->MakeCommandResultCallback(processId, requestId);
    return callback ? SendCommand(id, command, callback, securityAuth, windowId) : FAILED;
}

int32_t UiContentStub::SendCommandKeyCodeWithFinishCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    uint64_t requestId = 0;
    if (!data.ReadUint64(requestId) || requestId == 0) {
        LOGW("SendCommandKeyCodeWithFinishCallbackInner read parcel failed");
        return FAILED;
    }
    std::string command;
    if (!data.ReadString(command)) {
        return FAILED;
    }
    SecurityAuthInfo securityAuth = ReadSecurityAuthInfo(data);
    int32_t windowId = ReadWindowId(data);
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    auto callback = UiSessionManager::GetInstance()->MakeCommandResultCallback(processId, requestId);
    return callback ? SendCommand(command, callback, securityAuth, windowId) : FAILED;
}

int32_t UiContentStub::UnregisterClickEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(UnregisterClickEventCallback());
    return NO_ERROR;
}

int32_t UiContentStub::UnregisterSearchEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(UnregisterSearchEventCallback());
    return NO_ERROR;
}

int32_t UiContentStub::UnregisterTextChangeEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(UnregisterTextChangeEventCallback());
    return NO_ERROR;
}


int32_t UiContentStub::UnregisterRouterChangeEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(UnregisterRouterChangeEventCallback());
    return NO_ERROR;
}

int32_t UiContentStub::UnregisterComponentChangeEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(UnregisterComponentChangeEventCallback());
    return NO_ERROR;
}

int32_t UiContentStub::UnregisterWebUnfocusEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(UnregisterWebUnfocusEventCallback());
    return NO_ERROR;
}

int32_t UiContentStub::UnregisterScrollEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(UnregisterScrollEventCallback());
    return NO_ERROR;
}
int32_t UiContentStub::UnregisterLifeCycleEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(UnregisterLifeCycleEventCallback());
    return NO_ERROR;
}

int32_t UiContentStub::UnregisterSelectTextEventCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(UnregisterSelectTextEventCallback());
    return NO_ERROR;
}

int32_t UiContentStub::ResetTranslateTextAllInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(ResetTranslateTextAll());
    return NO_ERROR;
}

int32_t UiContentStub::ResetTranslateTextInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t nodeId = data.ReadInt32();
    reply.WriteInt32(ResetTranslateText(nodeId));
    return NO_ERROR;
}

int32_t UiContentStub::GetWebViewCurrentLanguageInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("translate", processId);
    reply.WriteInt32(GetWebViewCurrentLanguage(nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::GetWebViewTranslateTextInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    std::string extraData = data.ReadString();
    reply.WriteInt32(GetWebViewTranslateText(extraData, nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::StartWebViewTranslateInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    std::string extraData = data.ReadString();
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("translate", processId);
    reply.WriteInt32(StartWebViewTranslate(extraData, nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::SendTranslateResultInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t nodeId = data.ReadInt32();
    std::vector<std::string> results;
    data.ReadStringVector(&results);
    std::vector<int32_t> ids;
    data.ReadInt32Vector(&ids);
    reply.WriteInt32(SendTranslateResult(nodeId, results, ids));
    return NO_ERROR;
}
int32_t UiContentStub::EndWebViewTranslateInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(EndWebViewTranslate());
    return NO_ERROR;
}

int32_t UiContentStub::SendTranslateResultStrInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t nodeId = data.ReadInt32();
    std::string result = data.ReadString();
    reply.WriteInt32(SendTranslateResult(nodeId, result));
    return NO_ERROR;
}

int32_t UiContentStub::GetCurrentPageNameInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    reply.WriteInt32(GetCurrentPageName(nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::GetCurrentImagesShowingInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("pixel", processId);
    reply.WriteInt32(GetCurrentImagesShowing(nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::GetMultiImagesByIdInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("getArkUIImages", processId);
    UiSessionManager::GetInstance()->SaveProcessId("getArkWebImages", processId);
    std::vector<int32_t> arkUIIds;
    data.ReadInt32Vector(&arkUIIds);
    std::map<int32_t, std::vector<int32_t>> arkWebs;
    size_t mapSize = data.ReadUint64();
    constexpr int32_t GET_IMAGES_BY_ID_LOOP_UPPERBOUND = 1000;
    if (mapSize > GET_IMAGES_BY_ID_LOOP_UPPERBOUND) {
        return PARAM_INVALID;
    }
    for (size_t i = 0; i < mapSize; ++i) {
        int32_t webId = data.ReadInt32();
        std::vector<int32_t> webImageIds;
        data.ReadInt32Vector(&webImageIds);
        arkWebs.emplace(webId, std::move(webImageIds));
    }
    reply.WriteInt32(GetImagesById(arkUIIds, nullptr, arkWebs, nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::GetVisibleInspectorTreeInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    GetInspectorTreeConfigImpl* configImplPtr = data.ReadParcelable<GetInspectorTreeConfigImpl>();
    if (!configImplPtr) {
        LOGW("GetVisibleInspectorTreeInner read GetInspectorTreeConfigImpl failed");
        return FAILED;
    }
    if (configImplPtr->GetConfig().inputCheckInterval == 0) {
        LOGW("GetVisibleInspectorTreeInner inputCheckInterval is invalid");
        delete configImplPtr;
        return PARAM_INVALID;
    }
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("getInspectorTree", processId);
    GetVisibleInspectorTree(nullptr, configImplPtr->GetConfig(),
        DEFAULT_INSPECTOR_TREE_CALLBACK_TIMEOUT_MS, ReadWindowId(data));
    delete configImplPtr;
    return NO_ERROR;
}

int32_t UiContentStub::GetHitTestNodeInfoForTouchInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    InteractionParamConfig settedParamConfig = { data.ReadBool() };
    GetLatestHitTestNodeInfosForTouch(nullptr, settedParamConfig);
    return NO_ERROR;
}

int32_t UiContentStub::ExeAppAIFunctionInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    constexpr uint32_t AI_CALL_ENV_INVALID = 4;
    std::string funcName = data.ReadString();
    std::string params = data.ReadString();
    sptr<IRemoteObject> remoteObj = nullptr;
    bool hasRemoteObj = data.ReadBool();
    if (hasRemoteObj) {
        remoteObj = data.ReadRemoteObject();
    }
    int32_t nodeId = data.ReadInt32();
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("ExeAppAIFunction", processId);
    if (hasRemoteObj && remoteObj == nullptr) {
        LOGW("ExeAppAIFunction read remoteObj failed");
        UiSessionManager::GetInstance()->SendExeAppAIFunctionResult(AI_CALL_ENV_INVALID, "");
        return FAILED;
    }
    ExeAppAIFunction(funcName, params, remoteObj, nodeId, nullptr);
    return NO_ERROR;
}

int32_t UiContentStub::RegisterContentChangeCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("contentChange", processId);
    ContentChangeConfigImpl* configImplPtr = data.ReadParcelable<ContentChangeConfigImpl>();
    if (!configImplPtr) {
        LOGW("RegisterContentChangeCallbackInner read ContentChangeConfig failed");
        reply.WriteInt32(FAILED);
        return FAILED;
    }

    ContentChangeConfig config = configImplPtr->GetConfig();
    int32_t ret = RegisterContentChangeCallback(config, nullptr);
    delete configImplPtr;

    reply.WriteInt32(ret);
    return NO_ERROR;
}

int32_t UiContentStub::UnregisterContentChangeCallbackInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->EraseProcessId("contentChange", processId);
    reply.WriteInt32(UnregisterContentChangeCallback());
    return NO_ERROR;
}

int32_t UiContentStub::GetSpecifiedContentOffsetsInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t id = data.ReadInt32();
    std::string content = data.ReadString();
    reply.WriteInt32(GetSpecifiedContentOffsets(id, content, nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::HighlightSpecifiedContentInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t id = data.ReadInt32();
    std::string content = data.ReadString();
    int32_t size = data.ReadInt32();
    std::string configs = data.ReadString();
    std::vector<std::string> nodeIds;
    for (int32_t i = 0; i < size; i++) {
        nodeIds.push_back(data.ReadString());
    }
    reply.WriteInt32(HighlightSpecifiedContent(id, content, nodeIds, configs));
    return NO_ERROR;
}

int32_t UiContentStub::GetStateMgmtInfoInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("GetStateMgmtInfo", processId);
    std::string componentName = data.ReadString();
    std::string propertyName = data.ReadString();
    std::string jsonPath = data.ReadString();
    bool onlyVisible = data.ReadBool();
    reply.WriteInt32(GetStateMgmtInfo(componentName, propertyName, jsonPath, nullptr, onlyVisible));
    return NO_ERROR;
}

int32_t UiContentStub::GetWebInfoByRequestInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("GetWebInfoByRequest", processId);
    int32_t webId = data.ReadInt32();
    std::string request = data.ReadString();
    reply.WriteInt32(GetWebInfoByRequest(webId, request, nullptr));
    return NO_ERROR;
}

int32_t UiContentStub::GetPageTranslateTextInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    std::string request = data.ReadString();
    if (!PageTranslateRequestUtil::IsPageTranslateRequestValid(request)) {
        reply.WriteInt32(PARAM_INVALID);
        return NO_ERROR;
    }
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("translate", processId);
    int32_t result = GetPageTranslateText(request, nullptr);
    if (result != NO_ERROR) {
        UiSessionManager::GetInstance()->EraseProcessId("translate", processId);
    }
    reply.WriteInt32(result);
    return NO_ERROR;
}

int32_t UiContentStub::StartPageTranslateInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    std::string request = data.ReadString();
    if (!PageTranslateRequestUtil::IsPageTranslateRequestValid(request)) {
        reply.WriteInt32(PARAM_INVALID);
        return NO_ERROR;
    }
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    UiSessionManager::GetInstance()->SaveProcessId("translate", processId);
    int32_t result = StartPageTranslate(request, nullptr);
    if (result == NO_ERROR) {
        UiSessionManager::GetInstance()->MarkPageTranslateOwner(processId);
    } else {
        UiSessionManager::GetInstance()->EraseProcessId("translate", processId);
    }
    reply.WriteInt32(result);
    return NO_ERROR;
}

int32_t UiContentStub::EndPageTranslateInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    int32_t result = EndPageTranslate();
    UiSessionManager::GetInstance()->EraseProcessId("translate", processId);
    reply.WriteInt32(result);
    return NO_ERROR;
}

int32_t UiContentStub::ResetPageTranslateInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    int32_t nodeId = data.ReadInt32();
    reply.WriteInt32(ResetPageTranslate(nodeId));
    return NO_ERROR;
}

int32_t UiContentStub::SendPageTranslateResultInner(MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    std::string result = data.ReadString();
    std::vector<TranslateResult> translateResults;
    if (!PageTranslateRequestUtil::ParseTranslateResults(result, translateResults)) {
        reply.WriteInt32(PARAM_INVALID);
        return NO_ERROR;
    }
    int32_t processId = IPCSkeleton::GetCallingRealPid();
    int32_t ret = SendPageTranslateResult(result);
    if (ret == NO_ERROR) {
        UiSessionManager::GetInstance()->OnPageTranslateResultHandled(processId);
    }
    reply.WriteInt32(ret);
    return NO_ERROR;
}

int32_t UiContentStub::GetCurrentAbilityLanguageInfoInner(
    MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    std::string language;
    std::string region;
    int32_t result = GetCurrentAbilityLanguageInfo(language, region);
    reply.WriteInt32(result);
    if (result == NO_ERROR) {
        reply.WriteString(language);
        reply.WriteString(region);
    }
    return NO_ERROR;
}
} // namespace OHOS::Ace
