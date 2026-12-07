/*
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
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

#include "base/log/log_wrapper.h"

#ifdef _GNU_SOURCE
#include <dlfcn.h>
#endif
#include <charconv>
#include <cstddef>
#include <mutex>
#include <utility>

#ifdef ACE_INSTANCE_LOG
#include "core/common/container_scope.h"
#endif

namespace OHOS::Ace {
namespace {
#ifdef ACE_INSTANCE_LOG
constexpr const char* INSTANCE_ID_GEN_REASONS[] = {
    "scope",
    "active",
    "default",
    "singleton",
    "foreground",
    "undefined",
};
#endif
} // namespace

const std::unordered_map<AceLogTag, const char*> g_DOMAIN_CONTENTS_MAP = {
    { AceLogTag::ACE_DEFAULT_DOMAIN, "Ace" },
    { AceLogTag::ACE_ALPHABET_INDEXER, "AceAlphabetIndexer" },
    { AceLogTag::ACE_COUNTER, "AceCounter" },
    { AceLogTag::ACE_SUB_WINDOW, "AceSubWindow" },
    { AceLogTag::ACE_FORM, "AceForm" },
    { AceLogTag::ACE_DRAG, "AceDrag" },
    { AceLogTag::ACE_VIDEO, "AceVideo" },
    { AceLogTag::ACE_COMPONENT_SNAPSHOT, "AceComponentSnapshot" },
    { AceLogTag::ACE_CANVAS, "AceCanvas" },
    { AceLogTag::ACE_REFRESH, "AceRefresh" },
    { AceLogTag::ACE_SCROLL, "AceScroll" },
    { AceLogTag::ACE_SCROLLABLE, "AceScrollable" },
    { AceLogTag::ACE_FONT, "AceFont" },
    { AceLogTag::ACE_OVERLAY, "AceOverlay" },
    { AceLogTag::ACE_DIALOG_TIMEPICKER, "AceDialogTimePicker" },
    { AceLogTag::ACE_DIALOG, "AceDialog" },
    { AceLogTag::ACE_PANEL, "AcePanel" },
    { AceLogTag::ACE_MENU, "AceMenu" },
    { AceLogTag::ACE_TEXTINPUT, "AceTextInput" },
    { AceLogTag::ACE_TEXT, "AceText" },
    { AceLogTag::ACE_TEXT_FIELD, "AceTextField" },
    { AceLogTag::ACE_SWIPER, "AceSwiper" },
    { AceLogTag::ACE_TABS, "AceTabs" },
    { AceLogTag::ACE_SAFE_AREA, "AceSafeArea" },
    { AceLogTag::ACE_GRIDROW, "AceGridRow" },
    { AceLogTag::ACE_INPUTTRACKING, "AceInputTracking" },
    { AceLogTag::ACE_RICH_TEXT, "AceRichText" },
    { AceLogTag::ACE_WEB, "AceWeb" },
    { AceLogTag::ACE_FOCUS, "AceFocus" },
    { AceLogTag::ACE_MOUSE, "AceMouse" },
    { AceLogTag::ACE_GESTURE, "AceGesture" },
    { AceLogTag::ACE_IMAGE, "AceImage" },
    { AceLogTag::ACE_RATING, "AceRating" },
    { AceLogTag::ACE_LIST, "AceList" },
    { AceLogTag::ACE_NAVIGATION, "AceNavigation" },
    { AceLogTag::ACE_WATERFLOW, "AceWaterFlow" },
    { AceLogTag::ACE_ACCESSIBILITY, "AceAccessibility" },
    { AceLogTag::ACE_ROUTER, "AceRouter" },
    { AceLogTag::ACE_THEME, "AceTheme" },
    { AceLogTag::ACE_BORDER_IMAGE, "AceBorderImage" },
    { AceLogTag::ACE_GRID, "AceGrid" },
    { AceLogTag::ACE_PLUGIN_COMPONENT, "AcePluginComponent" },
    { AceLogTag::ACE_UIEXTENSIONCOMPONENT, "AceUiExtensionComponent" },
    { AceLogTag::ACE_IF, "AceIf" },
    { AceLogTag::ACE_FOREACH, "AceForEach" },
    { AceLogTag::ACE_LAZY_FOREACH, "AceLazyForEach" },
    { AceLogTag::ACE_GAUGE, "AceGauge" },
    { AceLogTag::ACE_HYPERLINK, "AceHyperLink" },
    { AceLogTag::ACE_ANIMATION, "AceAnimation" },
    { AceLogTag::ACE_XCOMPONENT, "AceXcomponent" },
    { AceLogTag::ACE_AUTO_FILL, "AceAutoFill" },
    { AceLogTag::ACE_KEYBOARD, "AceKeyboard" },
    { AceLogTag::ACE_UIEVENT, "AceUIEvent" },
    { AceLogTag::ACE_UI_SERVICE, "AceUIService" },
    { AceLogTag::ACE_DISPLAY_SYNC, "AceDisplaySync" },
    { AceLogTag::ACE_RESOURCE, "AceResource" },
    { AceLogTag::ACE_SIDEBAR, "AceSideBarContainer" },
    { AceLogTag::ACE_GEOMETRY_TRANSITION, "AceGeometryTransition" },
    { AceLogTag::ACE_DOWNLOAD_MANAGER, "DownloadManager" },
    { AceLogTag::ACE_WINDOW_SCENE, "AceWindowScene" },
    { AceLogTag::ACE_NODE_CONTAINER, "AceNodeContainer" },
    { AceLogTag::ACE_NATIVE_NODE, "AceNativeNode" },
    { AceLogTag::ACE_ISOLATED_COMPONENT, "AceIsolatedComponent" },
    { AceLogTag::ACE_DYNAMIC_COMPONENT, "AceDynamicComponent" },
    { AceLogTag::ACE_SECURITYUIEXTENSION, "AceSecurityUiExtensionComponent" },
    { AceLogTag::ACE_MARQUEE, "AceMarquee" },
    { AceLogTag::ACE_OBSERVER, "AceObserver" },
    { AceLogTag::ACE_EMBEDDED_COMPONENT, "AceEmbeddedComponent" },
    { AceLogTag::ACE_TEXT_CLOCK, "AceTextClock" },
    { AceLogTag::ACE_FOLDER_STACK, "AceFolderStack" },
    { AceLogTag::ACE_SELECT_COMPONENT, "AceSelectComponent" },
    { AceLogTag::ACE_STATE_STYLE, "AceStateStyle" },
    { AceLogTag::ACE_SEARCH, "AceSearch" },
    { AceLogTag::ACE_STATE_MGMT, "AceStateMgmt" },
    { AceLogTag::ACE_REPEAT, "AceRepeat" },
    { AceLogTag::ACE_SHEET, "AceSheet" },
    { AceLogTag::ACE_CANVAS_COMPONENT, "AceCanvasComponent" },
    { AceLogTag::ACE_SCROLL_BAR, "AceScrollBar" },
    { AceLogTag::ACE_MOVING_PHOTO, "AceMovingPhoto" },
    { AceLogTag::ACE_ARK_COMPONENT, "AceArkComponent" },
    { AceLogTag::ACE_WINDOW, "AceWindow" },
    { AceLogTag::ACE_WINDOW_PIPELINE, "AceWindowPipeline" },
    { AceLogTag::ACE_INPUTKEYFLOW, "InputKeyFlow" },
    { AceLogTag::ACE_APPBAR, "AceAppBar" },
    { AceLogTag::ACE_SELECT_OVERLAY, "AceSelectOverlay" },
    { AceLogTag::ACE_CLIPBOARD, "AceClipBoard" },
    { AceLogTag::ACE_VISUAL_EFFECT, "AceVisualEffect" },
    { AceLogTag::ACE_SECURITY_COMPONENT, "AceSecurityComponent" },
    { AceLogTag::ACE_MEDIA_QUERY, "AceMediaQuery" },
    { AceLogTag::ACE_LAYOUT_INSPECTOR, "AceLayoutInspector" },
    { AceLogTag::ACE_LAYOUT, "AceLayout" },
    { AceLogTag::ACE_STYLUS, "AceStylus" },
    { AceLogTag::ACE_BADGE, "AceBadge" },
    { AceLogTag::ACE_QRCODE, "AceQRCode" },
    { AceLogTag::ACE_PROGRESS, "ACE_PROGRESS" },
    { AceLogTag::ACE_DRAWABLE_DESCRIPTOR, "AceDrawableDescriptor" },
    { AceLogTag::ACE_LAZY_GRID, "AceLazyGrid" },
    { AceLogTag::ACE_CONTAINER_PICKER, "AceContainerPicker" },
    { AceLogTag::ACE_COLOR_SAMPLER, "AceColorSampler" },
    { AceLogTag::ACE_DEPTH_COMPONENT, "AceDepthComponent" },
    { AceLogTag::ACE_LAZY_COLUMN, "AceLazyColumn" },
    { AceLogTag::ACE_LAZY_WATER_FLOW, "AceLazyWaterFlow" },
};

const char* __attribute__((noinline)) GetDomainContents(AceLogTag tag)
{
    return g_DOMAIN_CONTENTS_MAP.at(tag);
}

char LogWrapper::GetSeparatorCharacter()
{
    return '/';
}

#ifdef ACE_INSTANCE_LOG
int32_t LogWrapper::GetId()
{
    return ContainerScope::CurrentId();
}

const std::string LogWrapper::GetIdWithReason()
{
    int32_t currentId = ContainerScope::CurrentId();
    std::pair<int32_t, InstanceIdGenReason> idWithReason = ContainerScope::CurrentIdWithReason();
    std::string result;
    // reserve space for maximum possible result string, e.g. 2147483647:2147483647:foreground
    result.reserve(32);
    result.append(std::to_string(currentId));
    result.append(":");
    result.append(std::to_string(idWithReason.first));
    result.append(":");
    result.append(INSTANCE_ID_GEN_REASONS[static_cast<uint32_t>(idWithReason.second)]);
    return result;
}
#endif

bool LogBacktrace(size_t maxFrameNums)
{
    static std::mutex mtx;
    std::lock_guard lock(mtx);
    static const char* (*pfnGetTrace)(size_t, size_t);
#ifdef _GNU_SOURCE
    if (!pfnGetTrace) {
        pfnGetTrace = (decltype(pfnGetTrace))dlsym(RTLD_DEFAULT, "GetTrace");
    }
#endif
    if (!pfnGetTrace) {
        return false;
    }

    size_t skipFrameNum = 2;
    LOGI("Backtrace: skipFrameNum=%{public}zu maxFrameNums=%{public}zu\n%{public}s",
        skipFrameNum, maxFrameNums, pfnGetTrace(skipFrameNum, maxFrameNums));
    return true;
}

static uintptr_t SetCrashObj(const char* msg)
{
    // Function-local static initialization resolves the symbol once and is thread-safe.
    static const auto pfnSetCrashObj = []() {
#ifdef _GNU_SOURCE
        return reinterpret_cast<uintptr_t (*)(uint8_t, uintptr_t)>(dlsym(RTLD_DEFAULT, "DFX_SetCrashObj"));
#else
        return static_cast<uintptr_t (*)(uint8_t, uintptr_t)>(nullptr);
#endif
    }();
    if (!pfnSetCrashObj) {
        return 0;
    }
    return pfnSetCrashObj(0, reinterpret_cast<uintptr_t>(msg));
}

static void ResetCrashObj(uintptr_t crashObj)
{
    // Function-local static initialization resolves the symbol once and is thread-safe.
    static const auto pfnResetCrashObj = []() {
#ifdef _GNU_SOURCE
        return reinterpret_cast<void (*)(uintptr_t)>(dlsym(RTLD_DEFAULT, "DFX_ResetCrashObj"));
#else
        return static_cast<void (*)(uintptr_t)>(nullptr);
#endif
    }();
    if (!pfnResetCrashObj) {
        return;
    }
    pfnResetCrashObj(crashObj);
}

#ifdef _GNU_SOURCE
namespace {
constexpr size_t CALLBACK_SYMBOL_CACHE_LIMIT = 256;

std::string ResolveCallbackSymbol(uintptr_t address)
{
    Dl_info info {};
    if (dladdr(reinterpret_cast<const void*>(address), &info) == 0) {
        return {};
    }
    std::string result;
    if (info.dli_fname) {
        result.append(" module: ").append(info.dli_fname);
    }
    if (info.dli_sname) {
        result.append(" symbol: ").append(info.dli_sname);
    }
    return result;
}

std::string_view GetCallbackSymbolInfo(uintptr_t address)
{
    // Cached addresses assume that the callback modules remain loaded.
    thread_local std::unordered_map<uintptr_t, std::string> symbols;
    auto iter = symbols.find(address);
    if (iter != symbols.end()) {
        return iter->second;
    }
    auto result = ResolveCallbackSymbol(address);
    if (result.empty()) {
        return {};
    }
    if (symbols.size() >= CALLBACK_SYMBOL_CACHE_LIMIT) {
        symbols.clear();
    }
    auto inserted = symbols.emplace(address, std::move(result));
    return inserted.first->second;
}
} // namespace
#endif

CallbackLogger::CallbackLogger(const std::string& funcName, uintptr_t callback)
{
    Initialize(funcName, callback);
}

CallbackLogger::CallbackLogger(const char* funcName, uintptr_t callback)
{
    Initialize(funcName ? std::string_view(funcName) : std::string_view {}, callback);
}

void CallbackLogger::Initialize(std::string_view funcName, uintptr_t callback)
{
    constexpr size_t CALLBACK_HEX_DIGITS = sizeof(uintptr_t) * 2;
    constexpr std::string_view CALLBACK_MESSAGE_SUFFIX = "] crash occured on callback: ";
    constexpr size_t MESSAGE_OVERHEAD = 1 + CALLBACK_MESSAGE_SUFFIX.size() + CALLBACK_HEX_DIGITS + 2;
#ifdef _GNU_SOURCE
    const auto symbol = GetCallbackSymbolInfo(callback);
    msg_.reserve(funcName.size() + MESSAGE_OVERHEAD + symbol.size());
#else
    msg_.reserve(funcName.size() + MESSAGE_OVERHEAD);
#endif

    msg_.append("[").append(funcName).append(CALLBACK_MESSAGE_SUFFIX);
    char callbackBuffer[CALLBACK_HEX_DIGITS];
    auto [end, error] = std::to_chars(callbackBuffer, callbackBuffer + sizeof(callbackBuffer), callback, 16);
    if (error == std::errc()) {
        if (callback != 0) {
            msg_.append("0x");
        }
        msg_.append(callbackBuffer, end);
    }
#ifdef _GNU_SOURCE
    msg_.append(symbol);
#endif
    lastObjAddr_ = SetCrashObj(msg_.c_str());
}

CallbackLogger::~CallbackLogger()
{
    ResetCrashObj(lastObjAddr_);
}
} // namespace OHOS::Ace
