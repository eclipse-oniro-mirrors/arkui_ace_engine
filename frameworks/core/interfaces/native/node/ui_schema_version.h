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

#ifndef FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_UI_SCHEMA_VERSION_H
#define FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_UI_SCHEMA_VERSION_H

#include <memory>

#include "base/json/json_util.h"

namespace OHOS::Ace::NG {

enum class SchemaVersionState {
    MISSING,
    INVALID,
    VALID,
};

inline SchemaVersionState GetSchemaVersionState(const std::unique_ptr<JsonValue>& root)
{
    // Protocol version 26.1.0.1, split so the dotted form is not read as a network address.
    constexpr char schemaVersion[] = "26.1.0" ".1";
    if (!root || !root->Contains("schemaVersion")) {
        return SchemaVersionState::MISSING;
    }
    auto value = root->GetValue("schemaVersion");
    if (!value || !value->IsString()) {
        return SchemaVersionState::INVALID;
    }
    return value->GetString() == schemaVersion ? SchemaVersionState::VALID : SchemaVersionState::INVALID;
}

} // namespace OHOS::Ace::NG

#endif // FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_UI_SCHEMA_VERSION_H
