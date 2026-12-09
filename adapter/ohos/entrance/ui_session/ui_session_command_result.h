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

#ifndef FOUNDATION_ACE_ADAPTER_OHOS_UI_SESSION_COMMAND_RESULT_H
#define FOUNDATION_ACE_ADAPTER_OHOS_UI_SESSION_COMMAND_RESULT_H

#include <string>

namespace OHOS::Ace::NG {
struct CommandResult;
struct RelaxedCommandResult;
}

namespace OHOS::Ace {
std::string SerializeCommandResult(const NG::CommandResult& result);
std::string SerializeCommandResult(const NG::RelaxedCommandResult& result);
std::string SerializeCommandResult(const NG::CommandResult& result, const std::string& detailsJson);
std::string SerializeWebCommandErrorJson(const NG::CommandResult& result);
std::string SerializeWebCommandSuccessJson(const std::string& command);
} // namespace OHOS::Ace
#endif // FOUNDATION_ACE_ADAPTER_OHOS_UI_SESSION_COMMAND_RESULT_H
