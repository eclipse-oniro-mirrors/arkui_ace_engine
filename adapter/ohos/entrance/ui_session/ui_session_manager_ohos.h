/*
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License") override;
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
#ifndef FOUNDATION_ACE_ADAPTER_OHOS_ENTRANCE_UI_SESSION_MANAGER_OHOS_H
#define FOUNDATION_ACE_ADAPTER_OHOS_ENTRANCE_UI_SESSION_MANAGER_OHOS_H

#include "interfaces/inner_api/ui_session/ui_content_errors.h"
#include "interfaces/inner_api/ui_session/ui_session_manager.h"

#include <atomic>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <set>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include "refbase.h"
#include "iremote_object.h"

#include "ui_report_proxy.h"

#include "base/utils/macros.h"
namespace OHOS::Ace {
class UiSessionManagerOhos : public UiSessionManager {
public:
    ACE_FORCE_EXPORT std::vector<std::string> GetSplitPageSceneRulesForDetection(int32_t processId);
    ACE_FORCE_EXPORT bool IsSplitPageSceneQueryCurrent(int32_t processId, const std::string& generation);
    ACE_FORCE_EXPORT bool HasPendingSplitPageSceneQuery(int32_t processId);
    ACE_FORCE_EXPORT void CancelSplitPageSceneQuery(int32_t processId, const std::string& generation);
    // Query generations identify the request being completed, independent of registered rules.
    ACE_FORCE_EXPORT void ReportSplitPageSceneQueryResult(
        int32_t processId, const std::string& sceneJson, const std::string& generation);
    void ReportClickEvent(const std::string& data) override;
    void ReportSearchEvent(const std::string& data) override;
    void ReportTextChangeEvent(const std::string& data) override;
    void ReportRouterChangeEvent(const std::string& data) override;
    void ReportComponentChangeEvent(const std::string& key, const std::string& value, uint32_t eventType) override;
    void ReportComponentChangeEvent(int32_t nodeId, const std::string& key,
        const std::string& value, uint32_t eventType) override;
    void ReportWebInputEvent(
        int64_t accessibilityId, const std::string& data, const std::string& type = "") override;
    void ReportScrollEvent(const std::string& data) override;
    void ReportLifeCycleEvent(const std::string& data) override;
    void ReportSelectTextEvent(const std::string& data) override;
    void SetClickEventRegistered(bool status) override;
    void SetSearchEventRegistered(bool status) override;
    void SetTextChangeEventRegistered(bool status) override;
    void SetRouterChangeEventRegistered(bool status) override;
    void SetComponentChangeEventRegistered(bool status) override;
    void SetComponentChangeEventMask(uint32_t mask) override;
    void SetScrollEventRegistered(bool status) override;
    void SetLifeCycleEventRegistered(bool status) override;
    void SetSelectTextEventRegistered(bool status) override;
    bool GetClickEventRegistered() override;
    bool GetSearchEventRegistered() override;
    bool GetTextChangeEventRegistered() override;
    bool GetRouterChangeEventRegistered() override;
    bool GetComponentChangeEventRegistered() override;
    bool NeedComponentChangeTypeReporting(uint32_t eventType) override;
    bool GetScrollEventRegistered() override;
    bool GetLifeCycleEventRegistered() override;
    bool GetSelectTextEventRegistered() override;
    void ReportSelectText() override;
    void GetSpecifiedContentOffsets(int32_t id, const std::string& content) override;
    void HighlightSpecifiedContent(int32_t id, const std::string& content, const std::vector<std::string>& nodeIds,
        const std::string& configs) override;
    void SaveGetSpecifiedContentOffsetsFunction(
        std::function<std::vector<std::pair<float, float>>(int32_t id,
            const std::string& content)>&& callback) override;
    void SaveHighlightSpecifiedContentFunction(std::function<void(int32_t id, const std::string& content,
        const std::vector<std::string>& nodeIds, const std::string& configs)>&& callback) override;
    void SaveSelectTextFunction(std::function<void()>&& callback) override;
    void SendSpecifiedContentOffsets(const std::vector<std::pair<float, float>>& offsets) override;
    void GetInspectorTree(ParamConfig config = ParamConfig(), int32_t windowId = -1) override;
    void SaveInspectorTreeFunction(InspectorFunction&& function) override;
    void ReportInspectorTreeValue(const std::string& data) override;
    void SaveForSendCommandFunction(NotifySendCommandFunction&& function) override;
    void SaveForSendCommandSyncFunction(NotifySendCommandSyncFunction&& function) override;
    void NotifyAllWebPattern(bool isRegister) override;
    void NotifySendCommandPattern(
        int32_t id, const std::string& command, const SecurityAuthInfo& securityAuth,
        int32_t windowId = -1) override;
    int32_t NotifySendCommandSyncPattern(
        int32_t id, const std::string& command, const SecurityAuthInfo& securityAuth,
        int32_t windowId = -1) override;
    void SaveRegisterForWebFunction(NotifyAllWebFunction&& function) override;
    void SaveGetHitTestInfoCallback(GetHitTestInfoFunction&& function) override;
    void GetLatestHitTestNodeInfosForTouch(InteractionParamConfig config) override;
    void ReportHitTestNodeInfos(const std::string& data) override;
    bool GetWebFocusRegistered() override;
    void OnRouterChange(const std::string& path, const std::string& event) override;
    void SaveBaseInfo(const std::string& info) override;
    void SendBaseInfo(int32_t processId) override;
    void SaveGetPixelMapFunction(GetPixelMapFunction&& function) override;
    void SaveGetImagesByIdFunction(GetImagesByIdFunction&& function) override;
    void SaveTranslateManager(std::shared_ptr<UiTranslateManager> uiTranslateManager,
        int32_t instanceId) override;
    void SaveGetCurrentInstanceIdCallback(std::function<int32_t()>&& callback) override;
    void RemoveSaveGetCurrentInstanceId(int32_t instanceId) override;
    void SaveArkUIPageTranslateFunctions(PageTranslateTextFunction&& getTextFunction,
        PageTranslateTextFunction&& startFunction, PageTranslateEndFunction&& endFunction,
        PageTranslateResetFunction&& resetFunction, PageTranslateResultFunction&& resultFunction) override;
    std::shared_ptr<UiTranslateManager> GetCurrentTranslateManager() override;
    void GetWebViewLanguage() override;
    void RegisterPipeLineGetCurrentPageName(std::function<std::string()>&& callback) override;
    void GetCurrentPageName() override;
    void SendCurrentPageName(const std::string& result) override;
    void SaveProcessId(std::string key, int32_t id) override;
    void EraseProcessId(const std::string& key, int32_t targetPid) override;
    void MarkPageTranslateOwner(int32_t processId) override;
    void OnPageTranslateResultHandled(int32_t processId) override;
    void SendCurrentLanguage(std::string result) override;
    void GetWebTranslateText(std::string extraData, bool isContinued) override;
    int32_t GetPageTranslateText(const std::string& request) override;
    int32_t StartPageTranslate(const std::string& request) override;
    void EndPageTranslate() override;
    void ResetPageTranslate(int32_t nodeId = -1) override;
    void SendPageTranslateResult(const std::string& result) override;
    void SendPageTextToAI(int32_t nodeId, const std::string& text, int64_t version) override;
    int32_t GetCurrentAbilityLanguageInfo(std::string& language, std::string& region) override;
    void SaveGetCurrentAbilityLanguageInfoFunction(GetAbilityLanguageInfoFunction&& callback) override;
    void SendWebTextToAI(int32_t nodeId, std::string res) override;
    void SendTranslateResult(int32_t nodeId, std::vector<std::string> results, std::vector<int32_t> ids) override;
    void SendTranslateResult(int32_t nodeId, std::string res) override;
    void ResetTranslate(int32_t nodeId) override;
    void GetPixelMap() override;
    void GetMultiImagesById(const std::vector<int32_t>& arkUIIds,
        const std::map<int32_t, std::vector<int32_t>>& arkWebs) override;
    void SendPixelMap(const std::vector<std::pair<int32_t, std::shared_ptr<Media::PixelMap>>>& maps) override;
    void SendArkUIImagesById(int32_t windowId,
        const std::unordered_map<int32_t, std::shared_ptr<Media::PixelMap>>& componentImages,
        MultiImageQueryErrorCode arkUIErrorCode) override;
    void SendArkWebImagesById(int32_t windowId, const std::map<int32_t, std::map<int32_t,
        std::shared_ptr<Media::PixelMap>>>& webImages, MultiImageQueryErrorCode arkWebErrorCode) override;
    void GetVisibleInspectorTree(ParamConfig config = ParamConfig(), int32_t windowId = -1) override;
    void SendCommand(const std::string& command, const SecurityAuthInfo& securityAuth,
        int32_t windowId = -1) override;
    void SaveSendCommandFunction(SendCommandFunction&& function) override;
    void SaveRelaxedCommandFunction(RelaxedCommandFunction&& function) override;
    void RegisterPipeLineExeAppAIFunction(ExeAppAIFunctionFunction&& callback) override;
    void ExeAppAIFunction(const std::string& funcName, const std::string& params,
        const sptr<IRemoteObject>& remoteObj, int32_t nodeId = -1) override;
    void SendExeAppAIFunctionResult(uint32_t result, const std::string& data) override;
    void RegisterContentChangeCallback(const ContentChangeConfig& config) override;
    void UnregisterContentChangeCallback() override;
    void ReportContentChangeEvent(ChangeType type, const std::string& simpleTree) override;
    void SetStartContentChangeDetectCallback(std::function<void(ContentChangeConfig)>&&) override;
    void SetStopContentChangeDetectCallback(std::function<void()>&&) override;
    void GetStateMgmtInfo(const std::string& ComponentName, const std::string& propertyName,
        const std::string& jsonPath, bool onlyVisible) override;
    void SaveGetStateMgmtInfoFunction(GetStateMgmtInfoFunction&& callback) override;
    void ReportGetStateMgmtInfo(std::vector<std::string> results) override;
    void SaveGetWebInfoByRequestFunction(GetWebInfoByRequestFunction&& callback) override;
    void GetWebInfoByRequest(int32_t webId, const std::string& request) override;
    void SendWebInfoByRequest(uint32_t windowId, int32_t webId, const std::string& request,
        const std::string& result, WebRequestErrorCode errorCode) override;
    int32_t RegisterWebPageSceneRules(int32_t processId, const std::string& ruleJson);
    int32_t RegisterPageSceneRules(int32_t processId, const std::string& ruleJson) override;
    int32_t UnregisterPageSceneRules(int32_t processId, const std::string& ruleSetId) override;
    int32_t GetPageScene(int32_t processId, const std::string& ruleJsonOrRuleSetId) override;
    bool GetPageSceneRulesRegistered() override;
    std::vector<std::pair<int32_t, std::string>> GetActivePageSceneRuleJsons() override;
    void ReportPageSceneEvent(int32_t processId, const std::string& sceneJson, bool isGetResult) override;
    void CompleteGetPageScene(int32_t processId) override;
    void NotifyPageSceneContentChanged() override;
    void FlushPageSceneNodeChanged() override;
    void FlushPendingSearchClicksIfStable() override;
    void SavePageSceneDetectFunction(PageSceneDetectFunction&& function) override;
    void SaveWebPageSceneFunction(WebPageSceneFunction&& function) override;
    void SavePageSceneResponseObserverFunction(PageSceneResponseObserverFunction&& function) override;
    void SavePageSceneDetectFunctionForPipeline(PageScenePipelineDetectFunction&& function) override;
    std::vector<std::pair<int32_t, std::string>> GetPageSceneTextRuleSetJsons() override;
    std::vector<std::pair<int32_t, std::string>> GetPageSceneOnRegisterTextRuleJsons() override;
    bool IsWebSourceEnabled(const std::string& ruleJson);
    void SaveComponentTreeQueryFunction(ComponentTreeQueryFunction&& function) override;
    void ComponentTreeQuery(const ComponentTreeQueryRequest& request) override;
    void ReportNavigationQueryResult(const std::string& data) override;
    void ReportLazyForEachQueryResult(const std::string& data) override;
    void ReportNodesInRectQueryResult(const std::string& data) override;

    int32_t SaveReportProxy(sptr<IRemoteObject> reportProxy, int32_t processId);
    // UI-thread validation of an internal detection request; does not change IPC.
    ACE_FORCE_EXPORT bool IsSearchPageSceneRuleCurrent(
        int32_t processId, const std::string& ruleSetId, const std::string& generation) override;
    void SaveForSendCommandWithResultFunction(NotifySendCommandWithResultFunction&& function) override;
    void NotifySendCommandPatternWithResult(int32_t id, const std::string& command,
        const CommandResultCallback& finishCallback, const SecurityAuthInfo& securityAuth,
        int32_t windowId = -1) override;
    void SaveSendCommandWithResultFunction(SendCommandWithResultFunction&& function) override;
    void SaveRelaxedCommandWithResultFunction(SendCommandWithResultFunction&& function) override;
    void SendCommandWithResult(const std::string& command, const CommandResultCallback& finishCallback,
        const SecurityAuthInfo& securityAuth, int32_t windowId = -1) override;
    CommandResultCallback MakeCommandResultCallback(int32_t processId, uint64_t requestId) override;

private:
    using ReportObjects = std::vector<std::pair<int32_t, sptr<IRemoteObject>>>;
    ReportObjects GetReportObjects();
    ReportObjects GetSubscribedReportObjects(const std::string& key);
    ReportObjects TakePendingReportObjects(const std::string& key);
    // Caller holds reportObjectMutex_ while copying the remote objects.
    ReportObjects CollectReportObjectsLocked(const std::set<int32_t>& pids);

    bool HasSplitPageSceneRuleSet(int32_t processId, const std::string& ruleSetId);
    static std::string AddReportWindowId(const std::string& data, int32_t windowId);
    bool PostToCurrentTranslateManager(
        const char* caller, std::function<void(const std::shared_ptr<UiTranslateManager>&)>&& task);
    void GetArkUIPageTranslateFunctions(PageTranslateTextFunction& getTextFunction,
        PageTranslateTextFunction& startFunction, PageTranslateEndFunction& endFunction,
        PageTranslateResetFunction& resetFunction, PageTranslateResultFunction& resultFunction);

    struct PageSceneRuleInfo {
        std::string ruleId;
        std::string sceneType;
        std::string ruleJson;
        std::set<std::string> nodeTypes;
        bool supported = false;
        bool enabled = true;
        bool reportOnRegister = true;
        bool onlyVisible = true;
        bool rectCulling = false;
    };

    struct PageSceneRuleSetInfo {
        int32_t version = 1;
        std::string ruleSetId;
        std::string ruleJson;
        bool arkuiEnabled = true;
        bool webEnabled = false;
        bool includeUnfocusableTextInput = false;
        // A rule declared for the RESPONSE scene failed schema validation: an empty or invalid
        // ruleId, or a rule without a page/customControls condition. The whole ruleSet must be
        // rejected with PARAM_INVALID instead of being silently dropped (AC-1.12).
        bool invalidResponseRule = false;
        std::vector<PageSceneRuleInfo> rules;
    };

    struct SplitPageSceneRuleSetInfo {
        std::string ruleSetId;
        std::string ruleJson;
    };
    struct SplitPageSceneRegistration {
        int32_t ownerPid;
        SplitPageSceneRuleSetInfo ruleSet;
    };
    // One request transaction; each parser populates only its own scene entry.
    struct PageSceneRegistrationPlan {
        std::optional<PageSceneRuleSetInfo> legacyRules;
        SplitPageSceneRuleSetInfo splitRules;
    };
    int32_t RegisterSplitPageSceneRules(int32_t processId, const std::string& ruleJson);
    void PrepareConnectedRegistration(const std::string& json, PageSceneRegistrationPlan& plan) const;
    void PrepareLegacyRegistration(const std::string& json, PageSceneRegistrationPlan& plan) const;
    // SPLIT registration helpers suffixed Locked require the caller to hold pageSceneMutex_.
    bool ConflictsWithSplitRegistrationLocked(int32_t pid, const std::string& id) const;
    void StampPageSceneRegistrationLocked(PageSceneRegistrationPlan& plan);
    bool OwnsSplitPageSceneRegistrationLocked(int32_t processId) const;
    // Caller must hold pageSceneMutex_ while using the pointer; reset/replacement invalidates it.
    const SplitPageSceneRuleSetInfo* FindOwnedSplitRuleSetLocked(int32_t processId) const;
    int32_t UnregisterSplitPageSceneRules(int32_t processId, const std::string& ruleSetId);
    int32_t CompletePageSceneRegistration(int32_t processId, const PageSceneRegistrationPlan& plan);
    bool RemoveSplitRuleSetLocked(int32_t processId, const std::string& id);
    bool HasProcessPageSceneRulesLocked(int32_t processId) const;
    // The application process has one SPLIT registration, independent of Web rules.
    // All accesses are protected by pageSceneMutex_; Locked helpers do not acquire the lock themselves.
    std::optional<SplitPageSceneRegistration> splitPageSceneRegistration_;
    std::set<int32_t> pendingSplitPageSceneProcesses_;
    // Distinguishes report state for each registration; queued tasks resolve the current registration.
    int64_t nextSplitRegistrationId_ = 0;

    // Search scene (UISession PageScene 搜索功能识别): per-process dual ruleSet.
    struct SearchPageSceneRuleSetInfo {
        std::string ruleSetId;
        std::string ruleJson;
        std::string generation;
    };

    PageSceneRuleSetInfo ExtractPageSceneRuleSetInfo(const std::string& ruleJson) const;
    bool IsSearchPageSceneRuleJson(const std::string& ruleJson) const;
    std::string ExtractSearchPageSceneRuleSetId(const std::string& ruleJson) const;
    int32_t RegisterSearchPageSceneRules(int32_t processId, const std::string& ruleJson);
    int32_t StoreSearchPageSceneRules(
        int32_t processId, const sptr<IRemoteObject>& reportObject, SearchPageSceneRuleSetInfo& ruleSetInfo);
    int32_t UnregisterSearchPageSceneRules(int32_t processId, const std::string& ruleSetId);
    bool IsPageSceneRuleMatched(const PageSceneRuleInfo& rule, const std::string& sceneType,
        bool requireRegisterPolicy, const std::string& nodeType) const;
    bool HasPageSceneRule(
        const PageSceneRuleSetInfo& ruleSetInfo, const std::string& sceneType, bool requireRegisterPolicy,
        const std::string& nodeType) const;
    std::vector<std::string> GetPageSceneRuleJsons(
        const PageSceneRuleSetInfo& ruleSetInfo, const std::string& sceneType, bool requireRegisterPolicy,
        const std::string& nodeType) const;
    bool HasRegisteredPageSceneRuleLocked(const std::string& sceneType) const;
    void StoreLegacyPageSceneRulesLocked(int32_t processId, const PageSceneRuleSetInfo& rules);
    bool CanRegisterSplitRuleSetLocked(int32_t processId, const std::string& ruleSetId) const;
    // Caller must hold pageSceneMutex_; these pending-state cleanup helpers do not acquire it.
    void ErasePendingPageSceneRulesLocked(int32_t processId);
    void ErasePendingSearchPageSceneRulesLocked(int32_t processId, const std::string& ruleSetId);
    PageSceneResponseObserverFunction GetPageSceneResponseObserverFunction();
    bool TriggerPageSceneDetect(int32_t processId, const std::string& ruleJson, bool isGetResult);
    // Dispatches one forced detection per reportOnRegister TEXT rule right after a successful
    // registration so the on-register report is not delayed to the next stable point.
    void TriggerPageSceneRegisterDetect(int32_t processId, const PageSceneRuleSetInfo& ruleSetInfo);
    // Session-thread entry: hands the request to the entrance-layer focused-pipeline callback.
    bool TriggerPageSceneDetectForFocused(
        int32_t processId, const std::string& ruleJson, bool isGetResult, bool forceReport = false);
    int32_t ExtractRuleJsonAndWebEnabled(int32_t processId, const std::string& ruleJsonOrRuleSetId,
        std::string& ruleJson, bool& webEnabled, bool& isSearchRule, std::string* splitRuleJson = nullptr);
    int32_t RegisterResponsePageSceneRules(int32_t processId, const std::string& ruleJson);
    int32_t RegisterLegacyPageSceneRules(
        int32_t processId, const PageSceneRuleSetInfo& ruleSetInfo, const std::string& ruleJson);
    void UnregisterLegacyPageSceneRules(int32_t processId, const std::string& ruleSetId, bool hasSearchRules);
    struct PageSceneQueryPlan {
        std::string legacyJson;
        std::string splitJson;
        bool webEnabled = false;
    };
    bool ExtractRegisteredTextQueryLocked(
        int32_t processId, const std::string& id, std::string& json, bool& webEnabled);
    void SetTextQueryRule(const PageSceneRuleSetInfo& rules, std::string& json, bool& webEnabled);
    void PrepareSplitQueryLocked(int32_t processId, PageSceneQueryPlan& plan);
    bool TryExtractSplitQueryLocked(int32_t processId, const std::string& ruleJsonOrRuleSetId,
        std::string& ruleJson, bool& webEnabled, std::string& splitRuleJson);
    int32_t ResolveLegacyRuleLocked(int32_t processId, const std::string& ruleJsonOrRuleSetId,
        std::string& ruleJson, bool& webEnabled, bool& isSearchRule);
    void CompleteLegacyPageSceneQueryLocked(int32_t processId);

    // Caller must hold pageSceneMutex_ for these registration helpers.
    void RefreshPageSceneRegistrationLocked();
    std::string FindRegisteredSplitQueryLocked(int32_t pid, const std::string& id) const;

    int32_t pageTranslateScope_ = 0;
    int32_t pageTranslateOwnerPid_ = -1;
    bool pageTranslateStarted_ = false;
    std::mutex pageTranslateSessionMutex_;
    std::map<int32_t, sptr<IRemoteObject>> reportObjectMap_;
    std::shared_mutex reportObjectMutex_;
    std::mutex pageSceneMutex_;
    std::atomic<bool> pageSceneTextRegistered_ = false;
    PageScenePipelineDetectFunction pageScenePipelineDetectFunction_;
    std::mutex pageScenePipelineDetectFunctionMutex_;
    std::unordered_map<int32_t, PageSceneRuleSetInfo> pageSceneRuleSets_;
    std::unordered_map<int32_t, std::unordered_map<std::string, SearchPageSceneRuleSetInfo>> searchPageSceneRuleSets_;
    uint64_t nextSearchRuleGeneration_ = 0;
    struct PageSceneQueryState {
        bool legacyPending = false;
        std::string splitGeneration;
    };
    // One entry blocks all query types until both branches finish.
    std::map<int32_t, PageSceneQueryState> pageSceneQueries_;
    int64_t nextSplitQueryGeneration_ = 0;
    std::set<std::pair<int32_t, std::string>> pendingSearchPageSceneDetectRules_;
    SendCommandWithResultFunction relaxedCommandWithResultFunction_;
    std::mutex responseObserverFunctionMutex_;
    PageSceneResponseObserverFunction responseObserverFunction_;
};

} // namespace OHOS::Ace
#endif // FOUNDATION_ACE_ADAPTER_OHOS_ENTRANCE_UI_SESSION_MANAGER_OHOS_H
