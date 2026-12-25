/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_WEB_MOCK_WEB_DELEGATE_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_WEB_MOCK_WEB_DELEGATE_H

#include <cstddef>
#include <string>
#include <memory>
#include <vector>
#include "core/components_ng/pattern/web/web_pattern.h"

namespace OHOS::NWeb {
class NWebAccessibilityNodeInfo;
class NWebAgentManager;
class NWeb;
}
namespace OHOS::Ace {
void SetReturnStatus(const std::string& status);
void SetReturnNode(std::shared_ptr<OHOS::NWeb::NWebAccessibilityNodeInfo> node);
void SetComponentType(const std::string& type);
// Test-only knobs to control WebDelegate::SerializeWebState / RestoreWebState return values.
// SetMockSerializeWebState enables configurable mode and sets the returned state; the empty-by-default
// behavior is restored by ResetMockSerializeWebState. RestoreWebState returns false by default.
void SetMockSerializeWebState(const std::vector<uint8_t>& result);
void ResetMockSerializeWebState();
void SetMockRestoreWebState(bool result);
void ResetMockRestoreWebState();
// Test-only record of every WebDelegate::SendPipEvent call, appended in call order. Each
// entry is {delegate_id, child_id, frame_routing_id, event}. Read via GetSentPipEvents and
// clear via ResetSentPipEvents so cases stay independent of each other.
const std::vector<std::vector<int>>& GetSentPipEvents();
void ResetSentPipEvents();
void SetMockCommandActionDeferred(bool deferred);
void CompleteMockCommandAction(const std::string& result);
// Test-only knob: makes WebDelegate::SendCommandActionToNWeb report the given web result code
// instead of the default -1, so result-code dependent branches can be exercised.
void SetMockCommandActionResult(int32_t result);
// Test-only recording for WebDelegate::GetElementInfoForSecurityHitTest. GetRecordedSecurityHitTestInfo
// copies the values captured from the last call and returns whether the delegate method was called;
// ResetMockSecurityHitTestInfo clears the recording.
void ResetMockSecurityHitTestInfo();
bool GetRecordedSecurityHitTestInfo(int32_t& id, double& x, double& y, bool& fromOverlay,
    int32_t& callingUid, uint64_t& sessionId, std::string& response);

// Test-only knobs to capture WebDelegate::RequestNativeDomTree calls.
// SetMockRequestNativeDomTreeCallback installs a callback invoked on every
// RequestNativeDomTree call with (offset, rectJson); the captured values can
// be read via GetMockRequestNativeDomTreeLastOffset/...LastRectJson. Reset
// via ResetMockRequestNativeDomTree.
struct MockRequestNativeDomTreeCall {
    bool called = false;
    NG::OffsetF offset;
    std::string rectJson;
};
void SetMockRequestNativeDomTreeCallback(std::function<void(const NG::OffsetF&, const std::string&)> cb);
const MockRequestNativeDomTreeCall& GetMockRequestNativeDomTreeLastCall();
void ResetMockRequestNativeDomTree();
void SetMockRequestNativeDomTreeResult(const std::string& result);
// Test-only knobs to observe WebDelegate::SetJavaScriptItems calls. The test target
// links a stub WebDelegate, so the real optional state is not retained.
void ResetMockDocumentStartScriptItems();
bool HasMockDocumentStartScriptItems();
size_t GetMockDocumentStartScriptItemsSize();
// Test-only knobs to observe WebDelegate::SetJavaScriptItemsByOrder calls.
void ResetMockDocumentStartScriptItemsByOrder();
bool HasMockDocumentStartScriptItemsByOrder();
size_t GetMockDocumentStartScriptItemsByOrderSize();
void SetMockNWeb(const std::shared_ptr<OHOS::NWeb::NWeb>& nweb);
void ResetMockNWeb();
// Test-only knobs to observe WebDelegate::AutofillCancel calls. ResetMockAutofillCancel
// clears the recording; GetRecordedAutofillCancel copies the values captured from the last
// call and returns whether the delegate method was called.
void ResetMockAutofillCancel();
bool GetRecordedAutofillCancel(std::string& fillContent);
} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_WEB_MOCK_WEB_DELEGATE_H
