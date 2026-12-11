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

#ifndef FOUNDATION_ACE_TEST_UNITTEST_CORE_PATTERN_WEB_MOCK_NWEB_FOR_WINDOW_INFO_H
#define FOUNDATION_ACE_TEST_UNITTEST_CORE_PATTERN_WEB_MOCK_NWEB_FOR_WINDOW_INFO_H

#include <climits>
#include <cstdint>
#include <string>
#include <vector>

#include "nweb.h"

namespace OHOS::NWeb {
// Testing double for OHOS::NWeb::NWeb. All pure virtuals are defaulted to no-op/neutral
// values (generated from nweb.h); only the two window-id setters touched by
// WebPattern::OnHostWindowInfoChanged record their calls so tests can assert the
// sync behavior (SetWindowId + SetFocusWindowId double call and call order).
class NWebMockForWindowInfo : public NWeb {
public:
    NWebMockForWindowInfo() = default;
    ~NWebMockForWindowInfo() override = default;

    void SetWindowId(uint32_t windowId) override
    {
        setWindowIdCalls_.push_back(windowId);
    }

    void SetFocusWindowId(uint32_t focusWindowId) override
    {
        setFocusWindowIdCalls_.push_back(focusWindowId);
    }

    std::vector<uint32_t> setWindowIdCalls_;
    std::vector<uint32_t> setFocusWindowIdCalls_;

    // Generated no-op overrides for the remaining pure virtual surface of NWeb.
    void Resize(uint32_t width, uint32_t height, bool isKeyboard = false) override {}
    void DragResize(uint32_t width, uint32_t height, uint32_t preHeight, uint32_t preWidth) override {}
    void OnPause() override {}
    void OnContinue() override {}
    void OnDestroy() override {}
    void OnFocus(const FocusReason& focusReason = FocusReason::FOCUS_DEFAULT) override {}
    void OnBlur(const BlurReason& blurReason) override {}
    void OnTouchPress(int32_t id, double x, double y, bool fromOverlay = false) override {}
    void OnTouchRelease(int32_t id, double x = 0, double y = 0, bool fromOverlay = false) override {}
    void OnTouchMove(int32_t id, double x, double y, bool fromOverlay = false) override {}
    void OnTouchMove(
        const std::vector<std::shared_ptr<NWebTouchPointInfo>>& touch_point_infos, bool fromOverlay = false) override
    {}
    void OnTouchCancel() override {}
    void OnNavigateBack() override {}
    bool SendKeyEvent(int32_t keyCode, int32_t keyAction) override
    {
        return false;
    }
    void SendMouseWheelEvent(double x, double y, double deltaX, double deltaY) override {}
    void SendMouseEvent(int x, int y, int button, int action, int count) override {}
    int Load(const std::string& url) override
    {
        return 0;
    }
    int Load(const std::string& url, const std::map<std::string, std::string>& additionalHttpHeaders) override
    {
        return 0;
    }
    bool IsNavigatebackwardAllowed() override
    {
        return false;
    }
    bool IsNavigateForwardAllowed() override
    {
        return false;
    }
    bool CanNavigateBackOrForward(int numSteps) override
    {
        return false;
    }
    void NavigateBack() override {}
    void NavigateForward() override {}
    void NavigateBackOrForward(int step) override {}
    void DeleteNavigateHistory() override {}
    void Reload() override {}
    int Zoom(float zoomFactor) override
    {
        return 0;
    }
    int ZoomIn() override
    {
        return 0;
    }
    int ZoomOut() override
    {
        return 0;
    }
    void Stop() override {}
    void ExecuteJavaScript(const std::string& code) override {}
    void ExecuteJavaScript(
        const std::string& code, std::shared_ptr<NWebMessageValueCallback> callback, bool extention) override
    {}
    void ExecuteJavaScriptExt(const int fd, const size_t scriptLength,
        std::shared_ptr<NWebMessageValueCallback> callback, bool extention) override
    {}
    std::shared_ptr<NWebPreference> GetPreference() override
    {
        return nullptr;
    }
    unsigned int GetWebId() override
    {
        return 0;
    }
    std::shared_ptr<HitTestResult> GetHitTestResult() override
    {
        return nullptr;
    }
    void PutBackgroundColor(int color) override {}
    void InitialScale(float scale) override {}
    void PutDownloadCallback(std::shared_ptr<NWebDownloadCallback> downloadListener) override {}
    void PutAccessibilityEventCallback(
        std::shared_ptr<NWebAccessibilityEventCallback> accessibilityEventListener) override
    {}
    void PutAccessibilityIdGenerator(const AccessibilityIdGenerateFunc accessibilityIdGenerator) override {}
    void SetNWebHandler(std::shared_ptr<NWebHandler> handler) override {}
    std::string Title() override
    {
        return "";
    }
    int PageLoadProgress() override
    {
        return 0;
    }
    int ContentHeight() override
    {
        return 0;
    }
    float Scale() override
    {
        return 0;
    }
    int LoadWithDataAndBaseUrl(const std::string& baseUrl, const std::string& data, const std::string& mimeType,
        const std::string& encoding, const std::string& historyUrl) override
    {
        return 0;
    }
    int LoadWithData(const std::string& data, const std::string& mimeType, const std::string& encoding) override
    {
        return 0;
    }
    void RegisterArkJSfunction(
        const std::string& object_name, const std::vector<std::string>& method_list, const int32_t object_id) override
    {}
    void RegisterArkJSfunction(const std::string& object_name, const std::vector<std::string>& method_list,
        const std::vector<std::string>& async_method_list, const int32_t object_id) override
    {}
    void UnregisterArkJSfunction(const std::string& object_name, const std::vector<std::string>& method_list) override
    {}
    void SetNWebJavaScriptResultCallBack(std::shared_ptr<NWebJavaScriptResultCallBack> callback) override {}
    void PutFindCallback(std::shared_ptr<NWebFindCallback> findListener) override {}
    void FindAllAsync(const std::string& searchStr) override {}
    void ClearMatches() override {}
    void FindNext(const bool forward) override {}
    void StoreWebArchive(
        const std::string& baseName, bool autoName, std::shared_ptr<NWebStringValueCallback> callback) override
    {}
    std::vector<std::string> CreateWebMessagePorts() override
    {
        return {};
    }
    void PostWebMessage(
        const std::string& message, const std::vector<std::string>& ports, const std::string& targetUri) override
    {}
    void ClosePort(const std::string& portHandle) override {}
    void PostPortMessage(const std::string& portHandle, std::shared_ptr<NWebMessage> data) override {}
    void SetPortMessageCallback(
        const std::string& portHandle, std::shared_ptr<NWebMessageValueCallback> callback) override
    {}
    void SendDragEvent(std::shared_ptr<NWebDragEvent> dragEvent) override {}
    void ClearSslCache() override {}
    std::string GetUrl() override
    {
        return "";
    }
    void ClearClientAuthenticationCache() override {}
    void UpdateLocale(const std::string& language, const std::string& region) override {}
    const std::string GetOriginalUrl() override
    {
        return "";
    }
    bool GetFavicon(
        const void** data, size_t& width, size_t& height, ImageColorType& c, ImageAlphaType& alphaType) override
    {
        return false;
    }
    void PutNetworkAvailable(bool available) override {}
    void HasImages(std::shared_ptr<NWebBoolValueCallback> callback) override {}
    void RemoveCache(bool include_disk_files) override {}
    std::shared_ptr<NWebHistoryList> GetHistoryList() override
    {
        return nullptr;
    }
    void PutReleaseSurfaceCallback(std::shared_ptr<NWebReleaseSurfaceCallback> releaseSurfaceListener) override {}
    std::vector<uint8_t> SerializeWebState() override
    {
        return {};
    }
    bool RestoreWebState(const std::vector<uint8_t>& state) override
    {
        return false;
    }
    void PageUp(bool top) override {}
    void PageDown(bool bottom) override {}
    void ScrollTo(float x, float y) override {}
    void ScrollBy(float deltaX, float deltaY) override {}
    void SlideScroll(float vx, float vy) override {}
    bool GetCertChainDerData(std::vector<std::string>& certChainData, bool isSingleCert) override
    {
        return false;
    }
    void SetScreenOffSet(double x, double y) override {}
    void SetAudioMuted(bool muted) override {}
    void SetShouldFrameSubmissionBeforeDraw(bool should) override {}
    void NotifyPopupWindowResult(bool result) override {}
    void SetAudioResumeInterval(int32_t resumeInterval) override {}
    void SetAudioExclusive(bool audioExclusive) override {}
    void RegisterScreenLockFunction(int32_t windowId, std::shared_ptr<NWebScreenLockCallback> callback) override {}
    void UnRegisterScreenLockFunction(int32_t windowId) override {}
    void NotifyMemoryLevel(int32_t level) override {}
    void OnWebviewHide() override {}
    void OnWebviewShow() override {}
    std::shared_ptr<NWebDragData> GetOrCreateDragData() override
    {
        return nullptr;
    }
    void PrefetchPage(const std::string& url, const std::map<std::string, std::string>& additionalHttpHeaders) override
    {}
    void OnOccluded() override {}
    void OnUnoccluded() override {}
    void SetToken(void* token) override {}
    void SetNestedScrollMode(const NestedScrollMode& nestedScrollMode) override {}
    void SetDrawRect(int32_t x, int32_t y, int32_t width, int32_t height) override {}
    void SetDrawMode(int32_t mode) override {}
    void* CreateWebPrintDocumentAdapter(const std::string& jobName) override
    {
        return nullptr;
    }
    int PostUrl(const std::string& url, const std::vector<char>& postData) override
    {
        return 0;
    }
    void SetVirtualKeyBoardArg(int32_t width, int32_t height, double keyboard) override {}
    bool ShouldVirtualKeyboardOverlay() override
    {
        return false;
    }
    void JavaScriptOnDocumentStart(const ScriptItems& scriptItems) override {}
    void SetEnableLowerFrameRate(bool enabled) override {}
    void ExecuteAction(int64_t accessibilityId, uint32_t action) override {}
    std::shared_ptr<NWebAccessibilityNodeInfo> GetFocusedAccessibilityNodeInfo(
        int64_t accessibilityId, bool isAccessibilityFocus) override
    {
        return nullptr;
    }
    std::shared_ptr<NWebAccessibilityNodeInfo> GetAccessibilityNodeInfoById(int64_t accessibilityId) override
    {
        return nullptr;
    }
    std::shared_ptr<NWebAccessibilityNodeInfo> GetAccessibilityNodeInfoByFocusMove(
        int64_t accessibilityId, int32_t direction) override
    {
        return nullptr;
    }
    void SetAccessibilityState(bool state) override {}
    bool NeedSoftKeyboard() override
    {
        return false;
    }
    void CallH5Function(int32_t routing_id, int32_t h5_object_id, const std::string& h5_method_name,
        const std::vector<std::shared_ptr<NWebValue>>& args) override
    {}
    bool IsIncognitoMode() override
    {
        return false;
    }
    void RegisterNativeArkJSFunction(
        const char* objName, const std::vector<std::shared_ptr<NWebJsProxyCallback>>& callbacks) override
    {}
    void UnRegisterNativeArkJSFunction(const char* objName) override {}
    void RegisterNativeValideCallback(const char* webName, const NativeArkWebOnValidCallback callback) override {}
    void RegisterNativeDestroyCallback(const char* webName, const NativeArkWebOnDestroyCallback callback) override {}
    void JavaScriptOnDocumentEnd(const ScriptItems& scriptItems) override {}
    bool Discard() override
    {
        return false;
    }
    bool Restore() override
    {
        return false;
    }
    void EnableSafeBrowsing(bool enable) override {}
    bool IsSafeBrowsingEnabled() override
    {
        return false;
    }
    int GetSecurityLevel() override
    {
        return 0;
    }
    void SetPrintBackground(bool enable) override {}
    bool GetPrintBackground() override
    {
        return false;
    }
    void CloseAllMediaPresentations() override {}
    void StopAllMedia() override {}
    void ResumeAllMedia() override {}
    void PauseAllMedia() override {}
    int GetMediaPlaybackState() override
    {
        return 0;
    }
    void StartCamera() override {}
    void StopCamera() override {}
    void CloseCamera() override {}
    void EnableIntelligentTrackingPrevention(bool enable) override {}
    bool IsIntelligentTrackingPreventionEnabled() const override
    {
        return false;
    }
    std::string GetLastJavascriptProxyCallingFrameUrl() override
    {
        return "";
    }
    bool GetPendingSizeStatus() override
    {
        return false;
    }
    void ScrollByRefScreen(float delta_x, float delta_y, float vx, float vy) override {}
    void OnRenderToBackground() override {}
    void OnRenderToForeground() override {}
    void PrecompileJavaScript(const std::string& url, const std::string& script,
        std::shared_ptr<CacheOptions>& cacheOptions, std::shared_ptr<NWebMessageValueCallback> callback) override
    {}
    void OnCreateNativeMediaPlayer(std::shared_ptr<NWebCreateNativeMediaPlayerCallback> callback) override {}
    void InjectOfflineResource(const std::string& url, const std::string& origin, const std::vector<uint8_t>& resource,
        const std::map<std::string, std::string>& responseHeaders, const int type) override
    {}
    bool TerminateRenderProcess() override
    {
        return false;
    }
    int ScaleGestureChange(double scale, double centerX, double centerY) override
    {
        return 0;
    }
    void SuggestionSelected(int32_t index) override {}
    void SendTouchpadFlingEvent(double x, double y, double vx, double vy) override {}
    void SetFitContentMode(int32_t mode) override {}
    std::string GetSelectInfo() override
    {
        return "";
    }
    void OnSafeInsetsChange(int left, int top, int right, int bottom) override {}
    void OnOnlineRenderToForeground() override {}
    void OnTextSelected() override {}
};
} // namespace OHOS::NWeb

#endif // FOUNDATION_ACE_TEST_UNITTEST_CORE_PATTERN_WEB_MOCK_NWEB_FOR_WINDOW_INFO_H