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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_PAGE_SCENE_PAGE_SCENE_RULE_UTILS_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_PAGE_SCENE_PAGE_SCENE_RULE_UTILS_H

#include <memory>
#include <string>

#include "base/json/json_util.h"
#include "core/components_ng/manager/page_scene/page_scene_rule_manager.h"
#include "core/components_v2/inspector/inspector_constants.h"

namespace OHOS::Ace::NG {

// Defined in page_scene_rule_manager.cpp; shared with the per-pipeline text-input runtime.
extern const char TEXT_EDITOR_SCENE[];
extern const char SOURCE_ARKUI[];
extern const char EXIT_EVENT_SUFFIX[];

std::string NormalizeNodeType(const std::string& tag);

inline bool IsPageSceneInputControlTag(const std::string& tag)
{
    return tag == V2::TEXTINPUT_ETS_TAG || tag == V2::TEXTAREA_ETS_TAG ||
        tag == V2::SEARCH_ETS_TAG || tag == V2::RICH_EDITOR_ETS_TAG;
}

inline std::string BuildPageSceneEventName(const std::string& sceneType, bool matched, bool forceReportUnmatched)
{
    if (!matched && !forceReportUnmatched) {
        return sceneType + EXIT_EVENT_SUFFIX;
    }
    return sceneType;
}

inline std::unique_ptr<JsonValue> BuildRectJson(const PageSceneRectInfo& rect)
{
    auto rectJson = JsonUtil::Create(true);
    rectJson->Put("x", static_cast<double>(rect.x));
    rectJson->Put("y", static_cast<double>(rect.y));
    rectJson->Put("width", static_cast<double>(rect.width));
    rectJson->Put("height", static_cast<double>(rect.height));
    return rectJson;
}

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_PAGE_SCENE_PAGE_SCENE_RULE_UTILS_H
