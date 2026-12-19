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

#ifndef FOUNDATION_ACE_INTERFACE_PARAM_CONFIG_H
#define FOUNDATION_ACE_INTERFACE_PARAM_CONFIG_H

#include <cstdint>
#include <string>

namespace OHOS::Ace::NG {
class InspectorTreeRequestContext;
}

namespace OHOS::Ace {

enum InspectorTreeScope : uint32_t { ONLY_TOP = 1U << 0, NEED_NAV_BAR = 1U << 1, WITH_NEIGHBOR = 1U << 2 };
constexpr uint32_t INSPECTOR_TREE_SCOPE_DEFAULT = InspectorTreeScope::NEED_NAV_BAR;

struct TreeCollectionState;

enum class TreeDumpMode {
    LEGACY,
    PUBLIC_TREE,
};

struct ParamConfig {
    bool interactionInfo = false;
    bool accessibilityInfo = false;
    bool cacheNodes = true;
    bool withWeb = false;
    bool withUIExtension = false;
    bool rectCulling = false;
    float minOpacity = 0.0f; // ignore nodes whose final opacity are less than minOpacity
    bool filterPureLayout = false;
    bool visualProperties = false;
    bool functionalProperties = false;
    TreeCollectionState* collectionState = nullptr;
    TreeDumpMode dumpMode = TreeDumpMode::LEGACY;
    bool withCustomContent = false;
    // Borrowed request state; never serialized into the configuration parcel.
    NG::InspectorTreeRequestContext* inspectorContext = nullptr;
    bool withResponseRegion = false;
    // Occluder threshold; must not reuse minOpacity, which filters a node by its own final opacity.
    bool filterOccludedNodes = false;
    float occlusionOpacityThreshold = 1.0f;
    // UINT_MAX disables pending-input interruption by default, including begin/end checks.
    // Explicitly set a value in [1, UINT_MAX - 1] to enable checks; 30..100 is recommended.
    // Smaller intervals add query overhead; large intervals may provide no effective
    // responsiveness benefit. The recommendation does not restrict valid values. Zero is invalid.
    // This option does not disable the window UI-activity precheck.
    uint32_t inputCheckInterval = UINT32_MAX;

    // Visible tree only. The low three bits select roots. Zero selects multiple layers without the entry.
    uint32_t navigationScope = INSPECTOR_TREE_SCOPE_DEFAULT;

    bool IsPublicTree() const
    {
        return dumpMode == TreeDumpMode::PUBLIC_TREE;
    }
};

struct InteractionParamConfig {
    bool isTopMost = true;
};

enum class ChangeType {
    PAGE = 0, // Navigation router
    SCROLL,   // scroll event
    SWIPER,   // Swiper content change
    TABS,     // Tabs content change
    TEXT,     // Text content significant change
    DIALOG,   // developer dialog pops up
    ARKWEB_PAGE,   // WebView transition content change
    ARKWEB_TEXT,   // WebView Text change
    IMAGE_LOADED,  // Image load complete event when using network or pixelmap
    PAGE_START,    // Navigation router content change start
    SCROLL_START,  // Scroll content change start
    SWIPER_START,  // Swiper content change start
    TABS_START,    // Tabs content change start
    SWIPER_START_CANCEL, // Swiper content change returned to its original index
    TABS_START_CANCEL,   // Tabs content change returned to its original index
};

struct ContentChangeConfig {
    int32_t minReportTime = 100; // minimum report interval: 100 ms
    float textContentRatio = 0.15f; // ratio of a single text change bounding box area to window area: 0.15
    std::string ignoreEventType; // event type which need to be ignored when reporting, in json format
    int32_t minWidth = 100; // minimum width of Image report event: 100px
    int32_t minHeight = 100; // minimum height of Image report event: 100px
    int32_t reportDelayTime = 600; // delay time for component event reporting after transition event: 600 ms
    bool reportStartEvent = false; // whether to report start events for content changes
};

enum ComponentEventType : uint32_t {
    COMPONENT_EVENT_NONE = 0,                  // no event
    COMPONENT_EVENT_GESTURE = 1 << 0,          // gesture event
    COMPONENT_EVENT_SELECT = 1 << 1,           // select event, including Select, Checkbox, Radio, etc.
    COMPONENT_EVENT_ANIMATOR = 1 << 2,         // animator event
    COMPONENT_EVENT_PAGE_TRANSITION = 1 << 3,  // page transition event
    COMPONENT_EVENT_SCROLL = 1 << 4,           // scroll event, including Scroll, List, Grid, etc.
    COMPONENT_EVENT_TEXT_INPUT = 1 << 5,       // text input event, including Search, RichEditor, etc.
    COMPONENT_EVENT_DIALOG = 1 << 6,           // dialog event
    COMPONENT_EVENT_IMAGE = 1 << 7,            // image event
    COMPONENT_EVENT_PICKER = 1 << 8,           // picker event, including DatePicker
    COMPONENT_EVENT_PROGRESS = 1 << 9,         // progress event
    COMPONENT_EVENT_SWIPER = 1 << 10,          // swiper event, including Swiper and Tabs
    COMPONENT_EVENT_WEB = 1 << 11,             // web event
    COMPONENT_EVENT_MENU = 1 << 12,             // menu  event
    COMPONENT_EVENT_SHEET_PRESENTATION = 1 << 13, // sheet presentation event
    COMPONENT_EVENT_MODAL_PRESENTATION = 1 << 14, // modal presentation event
    COMPONENT_EVENT_VIDEO = 1 << 15,           // video event

    COMPONENT_EVENT_ALL = static_cast<uint32_t>(-1),  // all events
};
} // namespace OHOS::Ace
#endif // FOUNDATION_ACE_INTERFACE_PARAM_CONFIG_H
