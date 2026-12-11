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

// Link-only stubs for the out-of-line virtual methods of Frontend/DeclarativeFrontend.
// The FormFrontendDeclarative vtable references every one of them, but GetFormSrcPath
// unit tests exercise none of them. Defining them here avoids pulling the whole
// declarative frontend and JS engine dependency closure into the test binary.
// None of these methods may be called by the tests in this directory.

#include "ui/base/inspector_filter.h"

#include "base/utils/system_properties.h"
#include "core/common/container.h"
#include "frameworks/bridge/card_frontend/form_frontend_delegate_declarative.h"
#include "frameworks/bridge/declarative_frontend/declarative_frontend.h"
#include "frameworks/bridge/js_frontend/engine/common/js_engine.h"

namespace OHOS::Ace {
Frontend::~Frontend() {}

bool Frontend::MaybeRelease()
{
    return false;
}

DeclarativeFrontend::~DeclarativeFrontend() {}

bool DeclarativeFrontend::Initialize(FrontendType type, const RefPtr<TaskExecutor>& taskExecutor)
{
    return false;
}

void DeclarativeFrontend::Destroy() {}

void DeclarativeFrontend::AttachPipelineContext(const RefPtr<PipelineBase>& context) {}

void DeclarativeFrontend::AttachSubPipelineContext(const RefPtr<PipelineBase>& context) {}

void DeclarativeFrontend::SetAssetManager(const RefPtr<AssetManager>& assetManager) {}

UIContentErrorCode DeclarativeFrontend::RunPage(const std::string& url, const std::string& params)
{
    return UIContentErrorCode::NO_ERRORS;
}

UIContentErrorCode DeclarativeFrontend::RunPage(
    const std::shared_ptr<std::vector<uint8_t>>& content, const std::string& params)
{
    return UIContentErrorCode::NO_ERRORS;
}

UIContentErrorCode DeclarativeFrontend::RunPageByNamedRouter(const std::string& name, const std::string& params)
{
    return UIContentErrorCode::NO_ERRORS;
}

UIContentErrorCode DeclarativeFrontend::RunIntentPage()
{
    return UIContentErrorCode::NO_ERRORS;
}

UIContentErrorCode DeclarativeFrontend::SetRouterIntentInfo(
    const std::string& intentInfoSerialized, bool isColdStart, const std::function<void()>&& loadPageCallback)
{
    return UIContentErrorCode::NO_ERRORS;
}

std::string DeclarativeFrontend::GetTopNavDestinationInfo(bool onlyFullScreen, bool needParam)
{
    return "";
}

void DeclarativeFrontend::ReplacePage(const std::string& url, const std::string& params) {}

void DeclarativeFrontend::PushPage(const std::string& url, const std::string& params) {}

std::string DeclarativeFrontend::GetCurrentPageUrl() const
{
    return "";
}

RefPtr<Framework::RevSourceMap> DeclarativeFrontend::GetCurrentPageSourceMap() const
{
    return nullptr;
}

RefPtr<Framework::RevSourceMap> DeclarativeFrontend::GetFaAppSourceMap() const
{
    return nullptr;
}

void DeclarativeFrontend::GetStageSourceMap(
    std::unordered_map<std::string, RefPtr<Framework::RevSourceMap>>& sourceMap) const
{}

void DeclarativeFrontend::SendCallbackMessage(const std::string& callbackId, const std::string& data) const {}

void DeclarativeFrontend::SetJsMessageDispatcher(const RefPtr<JsMessageDispatcher>& dispatcher) const {}

void DeclarativeFrontend::TransferComponentResponseData(
    int32_t callbackId, int32_t code, std::vector<uint8_t>&& data) const
{}

void DeclarativeFrontend::TransferJsResponseData(int32_t callbackId, int32_t code, std::vector<uint8_t>&& data) const {}

napi_value DeclarativeFrontend::GetContextValue()
{
    return nullptr;
}

bool DeclarativeFrontend::BuilderNodeFunc(std::string functionName, const std::vector<int32_t>& nodeIds)
{
    return false;
}

napi_value DeclarativeFrontend::GetFrameNodeValueByNodeId(int32_t nodeId)
{
    return nullptr;
}

void DeclarativeFrontend::TransferJsPluginGetError(
    int32_t callbackId, int32_t errorCode, std::string&& errorMessage) const
{}

void DeclarativeFrontend::TransferJsEventData(int32_t callbackId, int32_t code, std::vector<uint8_t>&& data) const {}

void DeclarativeFrontend::LoadPluginJsCode(std::string&& jsCode) const {}

void DeclarativeFrontend::LoadPluginJsByteCode(std::vector<uint8_t>&& jsCode, std::vector<int32_t>&& jsCodeLen) const {}

void DeclarativeFrontend::UpdateState(Frontend::State state) {}

bool DeclarativeFrontend::OnBackPressed()
{
    return false;
}

void DeclarativeFrontend::OnShow() {}

void DeclarativeFrontend::OnHide() {}

void DeclarativeFrontend::OnConfigurationUpdated(const std::string& data) {}

void DeclarativeFrontend::OnSaveAbilityState(std::string& data) {}

void DeclarativeFrontend::OnRestoreAbilityState(const std::string& data) {}

void DeclarativeFrontend::OnNewWant(const std::string& data) {}

void DeclarativeFrontend::OnActive() {}

void DeclarativeFrontend::OnInactive() {}

bool DeclarativeFrontend::OnStartContinuation()
{
    return false;
}

void DeclarativeFrontend::OnCompleteContinuation(int32_t code) {}

void DeclarativeFrontend::OnSaveData(std::string& data) {}

void DeclarativeFrontend::GetPluginsUsed(std::string& data) {}

bool DeclarativeFrontend::OnRestoreData(const std::string& data)
{
    return false;
}

void DeclarativeFrontend::OnRemoteTerminated() {}

void DeclarativeFrontend::OnNewRequest(const std::string& data) {}

void DeclarativeFrontend::OnMemoryLevel(const int32_t level) {}

void DeclarativeFrontend::CallRouterBack() {}

void DeclarativeFrontend::OnSurfaceChanged(int32_t width, int32_t height) {}

void DeclarativeFrontend::OnLayoutCompleted(const std::string& componentId) {}

void DeclarativeFrontend::OnDrawCompleted(const std::string& componentId) {}

void DeclarativeFrontend::OnDrawChildrenCompleted(const std::string& componentId, const std::vector<int32_t>& childIds)
{}

void DeclarativeFrontend::OnLayoutChildrenCompleted(const std::string& componentId) {}

bool DeclarativeFrontend::IsDrawChildrenCallbackFuncExist(const std::string& componentId)
{
    return false;
}

bool DeclarativeFrontend::IsLayoutChildrenCallbackFuncExist(const std::string& componentId)
{
    return false;
}

void DeclarativeFrontend::OnLayoutCompleted(int32_t uniqueId) {}

void DeclarativeFrontend::OnDrawCompleted(int32_t uniqueId) {}

void DeclarativeFrontend::OnDrawChildrenCompleted(int32_t uniqueId) {}

void DeclarativeFrontend::OnLayoutChildrenCompleted(int32_t uniqueId) {}

bool DeclarativeFrontend::IsDrawChildrenCallbackFuncExist(int32_t uniqueId)
{
    return false;
}

bool DeclarativeFrontend::IsLayoutChildrenCallbackFuncExist(int32_t uniqueId)
{
    return false;
}

void DeclarativeFrontend::DumpFrontend() const {}

std::string DeclarativeFrontend::GetPagePath() const
{
    return "";
}

void DeclarativeFrontend::TriggerGarbageCollection() {}

void DeclarativeFrontend::DumpHeapSnapshot(bool isPrivate) {}

void DeclarativeFrontend::NotifyUIIdle() {}

void DeclarativeFrontend::SetColorMode(ColorMode colorMode) {}

void DeclarativeFrontend::RebuildAllPages() {}

void DeclarativeFrontend::NotifyAppStorage(const std::string& key, const std::string& value) {}

void DeclarativeFrontend::CallStateMgmtCleanUpIdleTaskFunc(int64_t maxTimeInNs) {}

std::vector<std::optional<std::string>> DeclarativeFrontend::CallGetStateMgmtInfo(
    const std::vector<int32_t>& nodeIds, const std::string& propertyName, const std::string& jsonPath)
{
    return {};
}

RefPtr<AccessibilityManager> DeclarativeFrontend::GetAccessibilityManager() const
{
    return nullptr;
}

WindowConfig& DeclarativeFrontend::GetWindowConfig()
{
    static WindowConfig windowConfig;
    return windowConfig;
}

void DeclarativeFrontend::NavigatePage(uint8_t type, const PageTarget& target, const std::string& params) {}

std::pair<RouterRecoverRecord, UIContentErrorCode> DeclarativeFrontend::RestoreRouterStack(
    const std::string& contentInfo, ContentInfoType type)
{
    return {};
}

std::string DeclarativeFrontend::GetContentInfo(ContentInfoType type) const
{
    return "";
}

int32_t DeclarativeFrontend::GetRouterSize() const
{
    return 0;
}

void DeclarativeFrontend::FlushReload() {}

void DeclarativeFrontend::HotReload() {}

std::string DeclarativeFrontend::GetPagePathByUrl(const std::string& url) const
{
    return "";
}

bool DeclarativeFrontend::IsPageInStack(const RefPtr<NG::FrameNode>& page) const
{
    return false;
}

void* DeclarativeFrontend::CreateDynamicPage(
    int32_t pageId, const std::string& url, const std::string& params, bool recoverable)
{
    return nullptr;
}

// Link-only stubs for dependencies reached from the vtable-referenced FormFrontendDeclarative
// methods (RunPage/RunDynamicPage/...). Those methods are never called by GetFormSrcPath tests.
RefPtr<Container> Container::Current()
{
    return nullptr;
}

bool SystemProperties::GetDebugEnabled()
{
    return false;
}

bool NG::InspectorFilter::CheckFixedAttr(const NG::FixedAttrBit attrBit) const
{
    return false;
}

bool NG::InspectorFilter::CheckExtAttr(const std::string& attr) const
{
    return false;
}
} // namespace OHOS::Ace

namespace OHOS::Ace {
bool SystemProperties::debugEnabled_ = false;
DebugFlags SystemProperties::debugFlags_ = {};
} // namespace OHOS::Ace

namespace OHOS::Ace::Framework {
UIContentErrorCode FormFrontendDelegateDeclarative::RunCard(const std::string& url, const std::string& params,
    const std::string& profile, int64_t cardId, const std::string& entryPoint)
{
    return UIContentErrorCode::NULL_POINTER;
}

bool JsEngine::SetExternalClearCallback(std::function<void()>&& func)
{
    return false;
}
} // namespace OHOS::Ace::Framework
