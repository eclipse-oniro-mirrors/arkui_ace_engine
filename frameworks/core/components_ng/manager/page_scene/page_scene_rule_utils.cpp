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

#include "core/components_ng/manager/page_scene/page_scene_rule_utils.h"

namespace OHOS::Ace::NG {

const char TEXT_EDITOR_SCENE[] = "TEXT_EDITOR";
const char SOURCE_ARKUI[] = "ARKUI";
const char EXIT_EVENT_SUFFIX[] = "_EXIT";

std::string NormalizeNodeType(const std::string& tag)
{
    if (tag == V2::TEXTINPUT_ETS_TAG) {
        return "TextInput";
    }
    if (tag == V2::TEXTAREA_ETS_TAG) {
        return "TextArea";
    }
    if (tag == V2::SEARCH_ETS_TAG) {
        return "Search";
    }
    if (tag == V2::RICH_EDITOR_ETS_TAG) {
        return "RichEditor";
    }
    return tag;
}

} // namespace OHOS::Ace::NG
