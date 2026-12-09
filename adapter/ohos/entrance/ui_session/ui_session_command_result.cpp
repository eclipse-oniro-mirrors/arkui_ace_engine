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

#include "adapter/ohos/entrance/ui_session/ui_session_command_result.h"

#include <cstdint>

#include "adapter/ohos/entrance/ui_session/ui_session_batch_command.h"
#include "base/json/json_util.h"
#include "base/utils/string_utils.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/relaxed_interaction/relaxed_interaction_types.h"

namespace OHOS::Ace {
namespace {
constexpr size_t MAX_COMMAND_MESSAGE_BYTES = 128;
constexpr int32_t WEB_COMMAND_FAILED_CODE = 11;
constexpr int32_t WEB_COMMAND_SUCCESS_CODE = 10; // WebCommandResult::SUCCESS (web_delegate.h)

// Default codes reuse the WebCommandResult families (web_delegate.h) so failure
// results without engine details still carry a diagnosable code.
int32_t DefaultCommandErrorCode(const NG::CommandResult& result)
{
    switch (result.errorType) {
        case NG::CommandErrorType::NODE_NOT_FOUND:
            return 131; // WebCommandResult::ELEMENT_NOT_FOUND
        case NG::CommandErrorType::INVALID_COMMAND:
            return 112; // WebCommandResult::JSON_INVALID_EVENT_TYPE
        case NG::CommandErrorType::INVALID_PARAM:
            return 110; // WebCommandResult::JSON_IS_INVALID
        case NG::CommandErrorType::EXECUTE_FAIL:
        default:
            return WEB_COMMAND_FAILED_CODE;
    }
}

std::string BuildCommandFailureJson(const NG::CommandResult& result)
{
    const char* type = "EXECUTE_FAIL";
    switch (result.errorType) {
        case NG::CommandErrorType::NODE_NOT_FOUND: type = "NODE_NOT_FOUND"; break;
        case NG::CommandErrorType::INVALID_COMMAND: type = "INVALID_COMMAND"; break;
        case NG::CommandErrorType::INVALID_PARAM: type = "INVALID_PARAM"; break;
        case NG::CommandErrorType::NOT_SUPPORTED: type = "NOT_SUPPORTED"; break;
        case NG::CommandErrorType::SECURITY_DENIED: type = "SECURITY_DENIED"; break;
        default: break;
    }
    auto message = result.errorMessage;
    if (message.size() > MAX_COMMAND_MESSAGE_BYTES) {
        message.clear();
    }
    return std::string(R"({"result":"FAILED","errorType":")") + type +
        "\",\"errorMessage\":" + StringUtils::EscapeJsonString(message) + "}";
}
} // namespace

std::string SerializeCommandResult(const NG::RelaxedCommandResult& result)
{
    if (result.success) {
        return R"({"result":"SUCCESS"})";
    }
    if (result.specialComponentFailed) {
        // Dedicated special-component failure contract (UIExtension/DynamicComponent hit):
        // offset is the component-local coordinate converted via NGGestureRecognizer::Transform.
        // Drag-class failures (press_and_move) add offsetTo (move destination) in the same
        // component-local space; single-point commands keep the established shape unchanged.
        auto extraInfo = "\"nodeId\":" + std::to_string(result.specialNodeId) + ",\"offset\":{\"x\":" +
            std::to_string(result.specialOffsetX) + ",\"y\":" + std::to_string(result.specialOffsetY) + "}";
        if (result.specialHasTo) {
            extraInfo += ",\"offsetTo\":{\"x\":" + std::to_string(result.specialToX) + ",\"y\":" +
                std::to_string(result.specialToY) + "}";
        }
        return std::string(
            "{\"resultCode\":\"SEC_UEC_FAILED\",\"message\":\"target is special component\",\"extraInfo\":{") +
            extraInfo + "}}";
    }
    const char* type = "EXECUTE_FAIL";
    switch (result.errorType) {
        case NG::RelaxedCommandErrorType::TARGET_UNAVAILABLE: type = "TARGET_UNAVAILABLE"; break;
        case NG::RelaxedCommandErrorType::CONTEXT_UNAVAILABLE: type = "CONTEXT_UNAVAILABLE"; break;
        case NG::RelaxedCommandErrorType::NODE_NOT_FOUND: type = "NODE_NOT_FOUND"; break;
        case NG::RelaxedCommandErrorType::INVALID_COMMAND: type = "INVALID_COMMAND"; break;
        case NG::RelaxedCommandErrorType::INVALID_PARAM: type = "INVALID_PARAM"; break;
        case NG::RelaxedCommandErrorType::TIMEOUT: type = "TIMEOUT"; break;
        case NG::RelaxedCommandErrorType::CONTROL_DENIED: type = "CONTROL_DENIED"; break;
        case NG::RelaxedCommandErrorType::USER_ACTION_PRIORITY: type = "USER_ACTION_PRIORITY"; break;
        default: break;
    }
    auto message = result.errorMessage;
    if (message.size() > MAX_COMMAND_MESSAGE_BYTES) {
        message.clear();
    }
    return std::string(R"({"result":"FAILED","errorType":")") + type +
        "\",\"errorMessage\":" + StringUtils::EscapeJsonString(message) + "}";
}

std::string SerializeCommandResult(const NG::CommandResult& result)
{
    if (result.success) {
        return R"({"result":"SUCCESS"})";
    }
    std::string json = BuildCommandFailureJson(result);
    json.insert(json.size() - 1, ",\"code\":" + std::to_string(DefaultCommandErrorCode(result)));
    return json;
}

std::string SerializeCommandResult(const NG::CommandResult& result, const std::string& detailsJson)
{
    if (detailsJson.empty()) {
        return SerializeCommandResult(result);
    }
    const std::string serialized =
        result.success ? std::string(R"({"result":"SUCCESS"})") : BuildCommandFailureJson(result);
    auto details = JsonUtil::ParseJsonString(detailsJson);
    auto output = JsonUtil::ParseJsonString(serialized);
    if (!output || !output->IsValid()) {
        return serialized;
    }
    if (!details || !details->IsValid() || !details->IsObject()) {
        details = JsonUtil::Create(true);
    }
    auto code = details->GetValue("code");
    auto message = details->GetValue("message");
    auto data = details->GetValue("data");
    if (!code || !code->IsNumber() || !message || !message->IsString() || !data || !data->IsObject()) {
        details = JsonUtil::Create(true);
        details->Put("code", WEB_COMMAND_FAILED_CODE);
        details->Put("message", "Invalid NWeb command result.");
        details->Put("data", JsonUtil::Create(true));
        code = details->GetValue("code");
        message = details->GetValue("message");
        data = details->GetValue("data");
    }
    // Keep the UISession result fields while exposing the final NWeb command details.
    output->Put("code", code->GetInt());
    output->Put("message", message->GetString().c_str());
    output->Put("data", data);
    return output->ToString();
}

std::string SerializeWebCommandErrorJson(const NG::CommandResult& result)
{
    auto details = JsonUtil::Create(true);
    details->Put("code", DefaultCommandErrorCode(result));
    details->Put("message", result.errorMessage.c_str());
    details->Put("data", JsonUtil::Create(true));
    return SerializeCommandResult(result, details->ToString());
}

std::string SerializeWebCommandSuccessJson(const std::string& command)
{
    // Mirror the WebPattern success result: code=10, message="<cmd> completed", data={}.
    std::string message = "command completed";
    auto json = JsonUtil::ParseJsonString(command);
    auto cmd = json ? json->GetValue("cmd") : nullptr;
    if (cmd && cmd->IsString() && !cmd->GetString().empty()) {
        message = cmd->GetString() + " completed";
    }
    auto details = JsonUtil::Create(true);
    details->Put("code", WEB_COMMAND_SUCCESS_CODE);
    details->Put("message", message.c_str());
    details->Put("data", JsonUtil::Create(true));
    return SerializeCommandResult(NG::CommandResult::Success(), details->ToString());
}

std::string UiSessionBatchCommand::ExecuteWithResult(const BatchParseResult& parsed,
    const std::function<BatchResolvedTarget(int32_t)>& resolveTarget)
{
    using NG::CommandErrorType;
    using NG::CommandResult;
    if (parsed.status != BatchParseStatus::VALID_BATCH) {
        return SerializeWebCommandErrorJson(
            CommandResult::Error(CommandErrorType::INVALID_PARAM, "Invalid command JSON."));
    }
    bool success = true;
    std::string entries;
    for (const auto& item : parsed.resultItems) {
        auto result = CommandResult::Success();
        if (item.semanticError == BatchDiagnosticReason::INVALID_NODE_ID ||
            item.semanticError == BatchDiagnosticReason::DUPLICATE_NODE_ID) {
            result = CommandResult::Error(CommandErrorType::INVALID_PARAM);
        } else {
            auto target = resolveTarget ? resolveTarget(item.nodeId) : BatchResolvedTarget {};
            if (target.status == BatchTargetStatus::SECURITY_DENIED) {
                result = CommandResult::Error(CommandErrorType::SECURITY_DENIED);
            } else if (target.status == BatchTargetStatus::NOT_FOUND) {
                result = CommandResult::Error(CommandErrorType::NODE_NOT_FOUND);
            } else if (target.status == BatchTargetStatus::UNSUPPORTED_TYPE) {
                result = CommandResult::Error(CommandErrorType::INVALID_COMMAND);
            } else if (item.semanticError == BatchDiagnosticReason::UNSUPPORTED_CMD) {
                result = CommandResult::Error(CommandErrorType::INVALID_COMMAND);
            } else if (item.semanticError != BatchDiagnosticReason::NONE) {
                result = CommandResult::Error(CommandErrorType::INVALID_PARAM);
            } else if (!target.execute || !target.execute(item.canonicalCommand)) {
                result = CommandResult::Error(CommandErrorType::EXECUTE_FAIL);
            }
        }
        success = success && result.success;
        if (!entries.empty()) {
            entries += ",";
        }
        auto json = SerializeCommandResult(result);
        auto key = item.semanticError == BatchDiagnosticReason::INVALID_NODE_ID
            ? "\"nodeKey\":" + StringUtils::EscapeJsonString(item.nodeKey)
            : "\"nodeId\":" + std::to_string(item.nodeId);
        entries += "{" + key + "," + json.substr(1);
    }
    return std::string("{\"result\":\"") + (success ? "SUCCESS" : "FAILED") +
        "\",\"results\":[" + entries + "]}";
}

} // namespace OHOS::Ace
