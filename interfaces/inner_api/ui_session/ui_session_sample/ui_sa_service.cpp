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

#include "ui_sa_service.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cerrno>
#include <charconv>
#include <cctype>
#include <cinttypes>
#include <cmath>
#include <condition_variable>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fcntl.h>
#include <functional>
#include <iomanip>
#include <fstream>
#include <limits>
#include <mutex>
#include <sstream>
#include <string>
#include <sys/time.h>
#include <thread>
#include <unistd.h>
#include <utility>

#include "ipc_skeleton.h"
#include "iremote_object.h"
#include "string_ex.h"
#include "ui_content_proxy.h"
#include "ui_content_service_interface.h"
#include "ui_session_json_util.h"
#include "window_manager.h"

#include "adapter/ohos/entrance/ui_session/include/ui_session_log.h"
#include "adapter/ohos/entrance/ui_session/include/ui_session_trace.h"
#include "interfaces/inner_api/ace_kit/include/ui/base/utils/utils.h"

namespace OHOS::Ace {
namespace {
const bool REGISTER_RESULT = SystemAbility::MakeAndRegisterAbility(&UiSaService::GetInstance());
const std::string UI_SA_PATH = "/data/service/el1/public/ui_sa/";
constexpr int32_t MAX_UNIQUE_FILE_SUFFIX = 100;
constexpr int32_t FILE_SUFFIX_WIDTH = 2;
constexpr char WEB_INTERFACE_REQUEST_DOM_TREE[] = "RequestArkWebDomTree";
constexpr char WEB_INTERFACE_REQUEST_DOM_TREE_VIEWPORT[] = "RequestArkWebDomTreeViewport";
constexpr char WEB_INTERFACE_REQUEST_DOM_TREE_BY_NATIVE[] = "RequestArkWebDomTreeByNative";
constexpr char WEB_INTERFACE_REQUEST_DOM_TREE_BY_RECT[] = "RequestArkWebDomTreeByRect";
constexpr char WEB_INTERFACE_REQUEST_DOM_TREE_BY_POINT[] = "RequestArkWebDomTreeByPoint";
constexpr size_t BITS_UINT32 = sizeof(uint32_t) * 8;
constexpr int32_t PARAMS_OFFSET = 1;
constexpr size_t MAX_INSPECTOR_CASE_ID_LENGTH = 64;
constexpr size_t GET_VISIBLE_INTERACTION_INFO_INDEX = 1;
constexpr size_t GET_VISIBLE_ACCESSIBILITY_INFO_INDEX = 2;
constexpr size_t GET_VISIBLE_CACHE_NODES_INDEX = 3;
constexpr size_t GET_VISIBLE_WITH_WEB_INDEX = 4;
constexpr size_t GET_VISIBLE_WITH_UI_EXTENSION_INDEX = 5;
constexpr size_t GET_VISIBLE_RECT_CULLING_INDEX = 6;
constexpr size_t GET_VISIBLE_MIN_OPACITY_INDEX = 7;
constexpr size_t GET_VISIBLE_INPUT_CHECK_INTERVAL_INDEX = 8;
constexpr size_t SIMPLIFYTREE_WITH_PARAMCONFIG = GET_VISIBLE_WITH_UI_EXTENSION_INDEX + 1;
constexpr size_t SIMPLIFYTREE_WITH_EXTENDED_PARAMCONFIG = GET_VISIBLE_MIN_OPACITY_INDEX + 1;
constexpr int32_t SEND_COMMAND_WITH_NODEID = 3;
constexpr int32_t SEND_COMMAND_WITHOUT_NODEID = 2;
constexpr size_t SEND_COMMAND_LOG_PREVIEW_LENGTH = 200;
constexpr size_t MAX_BATCH_SET_TEXT_COUNT = 50;
constexpr size_t BATCH_ARGUMENT_PAIR_SIZE = 2;
constexpr size_t MIN_BATCH_SET_TEXT_PARAM_COUNT = 3;
constexpr size_t GET_UI_EXTENSION_PERSISTENT_ID_PARAM_COUNT = 2;
constexpr uint8_t NIBBLE_BITS = 4;
constexpr uint8_t LOW_NIBBLE_MASK = 0x0F;
constexpr int32_t START_WEB_VIEW_TRANSLATE = 2;
constexpr int32_t GET_WEB_INFO_BY_REQUEST_PARAMS = 3;
constexpr int32_t GET_WEB_INFO_BY_RECT_PARAMS = 7;
constexpr int32_t GET_WEB_INFO_BY_POINT_PARAMS = 5;
constexpr size_t WEB_ID_PARAM_INDEX = 1;
constexpr size_t REQUEST_PARAM_INDEX = 2;
constexpr size_t RECT_X_PARAM_INDEX = 3;
constexpr size_t RECT_Y_PARAM_INDEX = 4;
constexpr size_t RECT_WIDTH_PARAM_INDEX = 5;
constexpr size_t RECT_HEIGHT_PARAM_INDEX = 6;
constexpr size_t POINT_X_PARAM_INDEX = 3;
constexpr size_t POINT_Y_PARAM_INDEX = 4;
constexpr int32_t DOMTREE_LOG_PREVIEW_LENGTH = 200;
constexpr int32_t EXE_APP_AI_FUNCTION_PARAMS = 3;
constexpr int32_t GET_STATE_MGMT_INFO_PARAMS = 4;
constexpr int32_t GET_SPECIFIED_CONTENT_OFFSETS_PARAMS = 3;
constexpr int32_t HIGHLIGHT_SPECIFIED_CONTENT_PARAMS = 3;
constexpr int32_t GET_NAVIGATION_CONTENT_PARAMS = 4;
constexpr int32_t GET_LAZY_FOREACH_DATA_PARAMS = 3;
constexpr int32_t GET_NODES_IN_RECT_PARAMS = 5;
constexpr int32_t PAGE_TRANSLATE_REQUEST_PARAMS = 2;
constexpr int32_t PAGE_TRANSLATE_RESET_PARAMS = 2;
constexpr int32_t PARAM_TWO = 2;
constexpr int32_t PARAM_THREE = 3;
constexpr int32_t PARAM_FOUR = 4;
constexpr size_t PAGE_TRANSLATE_EXTRA_DATA_INDEX = 2;
constexpr int32_t DEFAULT_APP_USER_ID = 100;
constexpr char DEFAULT_PAGE_TRANSLATE_REQUEST[] = R"({"scope":3})";
constexpr size_t PAGE_SCENE_RULE_PARAM_INDEX = 1;
constexpr size_t PAGE_SCENE_RULE_SET_ID_PARAM_INDEX = 1;
constexpr double PERCENT_VALUE = 100.0;
const char PAGE_SCENE_RULE_FILE[] = "page_scene_rules.json";
const char PAGE_SCENE_RULE_FILE_B[] = "page_scene_rules_b.json";
const char DEFAULT_PAGE_SCENE_RULE_SET_ID[] = "default_scene_rules";
const char NULL_CALLBACK_DUMP_OPTION[] = "-nullcb";
const char EMPTY_ID_DUMP_OPTION[] = "-emptyid";
const char DUAL_RULE_SET_DUMP_OPTION[] = "-dual";
const std::string REPEAT_DUMP_OPTION_PREFIX = "-repeat:";

struct ConnectDumpOptions {
    int32_t threads = 1;
    bool skipIsConnect = false;
};

struct ConnectAttemptResult {
    int32_t result = FAILED;
    bool skipped = false;
    std::atomic<int32_t> callbacks { 0 };
};

bool ParseConnectDumpOptions(const std::vector<std::string>& params, ConnectDumpOptions& options)
{
    bool hasThreads = false;
    for (size_t index = 1; index < params.size(); ++index) {
        if (params[index] == "--skip-is-connect" && !options.skipIsConnect) {
            options.skipIsConnect = true;
        } else if (params[index] == "--threads" && !hasThreads && index + 1 < params.size()) {
            const auto& value = params[++index];
            errno = 0;
            char* end = nullptr;
            const auto count = std::strtol(value.c_str(), &end, 10);
            if (end == value.c_str() || *end != '\0' || errno == ERANGE || count < 1 ||
                count > std::numeric_limits<int32_t>::max()) {
                return false;
            }
            options.threads = static_cast<int32_t>(count);
            hasThreads = true;
        } else {
            return false;
        }
    }
    return true;
}

void RunConnectAttempts(int32_t count, const std::function<void(int32_t)>& connect)
{
    if (count == 1) {
        connect(0);
        return;
    }
    std::mutex startMutex;
    std::condition_variable startCondition;
    int32_t ready = 0;
    bool start = false;
    std::vector<std::thread> workers;
    for (int32_t index = 0; index < count; ++index) {
        workers.emplace_back([&, index]() {
            {
                std::unique_lock<std::mutex> lock(startMutex);
                ++ready;
                startCondition.notify_all();
                startCondition.wait(lock, [&start]() { return start; });
            }
            connect(index);
        });
    }
    {
        std::unique_lock<std::mutex> lock(startMutex);
        startCondition.wait(lock, [&]() { return ready == count; });
        start = true;
    }
    startCondition.notify_all();
    for (auto& worker : workers) {
        worker.join();
    }
}

struct DumpOption {
    bool useNullCallback = false;
    bool useEmptyId = false;
    bool dualRuleSet = false;
    int32_t repeatCount = 1;
};

DumpOption ParseDumpOption(std::vector<std::string>& params)
{
    DumpOption option;
    params.erase(std::remove_if(params.begin(), params.end(), [&option](const std::string& param) {
        if (param == NULL_CALLBACK_DUMP_OPTION) {
            option.useNullCallback = true;
            return true;
        }
        if (param == EMPTY_ID_DUMP_OPTION) {
            option.useEmptyId = true;
            return true;
        }
        if (param == DUAL_RULE_SET_DUMP_OPTION) {
            option.dualRuleSet = true;
            return true;
        }
        if (param.rfind(REPEAT_DUMP_OPTION_PREFIX, 0) != 0) {
            return false;
        }
        auto repeatValue = param.substr(REPEAT_DUMP_OPTION_PREFIX.length());
        errno = 0;
        char* parseEnd = nullptr;
        long repeatCount = std::strtol(repeatValue.c_str(), &parseEnd, 10);
        if (parseEnd != repeatValue.c_str() && *parseEnd == '\0' && errno != ERANGE && repeatCount > 0 &&
            repeatCount <= std::numeric_limits<int32_t>::max()) {
            option.repeatCount = static_cast<int32_t>(repeatCount);
        }
        return true;
        }), params.end());
    return option;
}

std::string GetCurrentTimestampStr()
{
    constexpr int64_t SEC_TO_MILLISEC = 1000;
    constexpr int64_t MILLISEC_TO_MICROSEC = 1000;
    constexpr int32_t MAX_TIME_STR_LEN = 64;

    struct timeval currentTime;
    gettimeofday(&currentTime, nullptr);
    int64_t timestamp =
        static_cast<int64_t>(currentTime.tv_sec) * SEC_TO_MILLISEC + currentTime.tv_usec / MILLISEC_TO_MICROSEC;

    char timeStr[MAX_TIME_STR_LEN];
    // timestamp is in millisecond unit, divide 1000 to second
    auto t = static_cast<std::time_t>(timestamp / SEC_TO_MILLISEC);
    auto local = std::localtime(&t);
    if (!local) {
        return "";
    }
    std::strftime(timeStr, MAX_TIME_STR_LEN, "%Y-%m-%d_%H-%M-%S", local);
    std::stringstream oss;
    // milliseconds in timestr should be 3 characters length
    oss << timeStr << "." << std::setw(3) << std::setfill('0') << (timestamp % SEC_TO_MILLISEC);
    return oss.str();
}

uint32_t ParseComponentChangeEventMask(std::vector<std::string> params)
{
    int32_t paramSize = static_cast<int32_t>(params.size());

    CHECK_EQUAL_RETURN(paramSize <= PARAMS_OFFSET, true, ComponentEventType::COMPONENT_EVENT_ALL);
    CHECK_EQUAL_RETURN(params[1] == "x", true, ComponentEventType::COMPONENT_EVENT_NONE);

    uint32_t mask = 0;
    for (int32_t i = PARAMS_OFFSET; i < paramSize; i++) {
        int32_t bit = std::atoi(params[i].c_str());
        mask |= (1 << bit);
    }
    return mask;
}

bool StringToDouble(const std::string& value, double& result)
{
    errno = 0;
    char* parseEnd = nullptr;
    double parseResult = std::strtod(value.c_str(), &parseEnd);
    if (parseEnd == value.c_str() || errno == ERANGE) {
        return false;
    }
    if (std::strcmp(parseEnd, "%") == 0) {
        result = parseResult / PERCENT_VALUE;
        return true;
    }
    if (std::strcmp(parseEnd, "") == 0) {
        result = parseResult;
        return true;
    }
    return false;
}

float ParseMinOpacityParam(const std::string& param)
{
    double minOpacity = 0.0;
    if (!StringToDouble(param, minOpacity)) {
        return 0.0f;
    }
    return static_cast<float>(minOpacity);
}

ContentChangeConfig ParseContentChangeConfig(
    const std::vector<std::string>& params, bool toFile)
{
    ContentChangeConfig config;

    using Parser = std::function<void(const std::string&)>;
    std::vector<Parser> parsers = {
        [&config](const std::string& value) {
            config.minReportTime = std::atoi(value.c_str());
        },
        [&config](const std::string& value) {
            config.textContentRatio = std::atof(value.c_str());
        },
        [&config](const std::string& value) {
            config.ignoreEventType = value;
        },
        [&config](const std::string& value) {
            config.minWidth = std::atoi(value.c_str());
        },
        [&config](const std::string& value) {
            config.minHeight = std::atoi(value.c_str());
        },
        [&config](const std::string& value) {
            config.reportDelayTime = std::atoi(value.c_str());
        },
        [&config](const std::string& value) {
            config.reportStartEvent = value == "1";
            if (value != "0" && value != "1") {
                LOGW("[ContentChangeManager] reportStartEvent only accepts 0 or 1, use false");
            }
        },
    };

    const size_t configStart = static_cast<size_t>(PARAMS_OFFSET);
    size_t configCount = params.size() > configStart ? params.size() - configStart : 0;
    if (toFile && configCount > 0) {
        --configCount;
    }

    const size_t parseCount = std::min(configCount, parsers.size());
    for (size_t index = 0; index < parseCount; ++index) {
        parsers[index](params[configStart + index]);
    }

    return config;
}

const char* GetContentChangeTypeName(ChangeType type)
{
    switch (type) {
        case ChangeType::PAGE:
            return "PAGE";
        case ChangeType::SCROLL:
            return "SCROLL";
        case ChangeType::SWIPER:
            return "SWIPER";
        case ChangeType::TABS:
            return "TABS";
        case ChangeType::TEXT:
            return "TEXT";
        case ChangeType::DIALOG:
            return "DIALOG";
        case ChangeType::ARKWEB_PAGE:
            return "ARKWEB_PAGE";
        case ChangeType::ARKWEB_TEXT:
            return "ARKWEB_TEXT";
        case ChangeType::IMAGE_LOADED:
            return "IMAGE_LOADED";
        case ChangeType::PAGE_START:
            return "PAGE_START";
        case ChangeType::SCROLL_START:
            return "SCROLL_START";
        case ChangeType::SWIPER_START:
            return "SWIPER_START";
        case ChangeType::TABS_START:
            return "TABS_START";
        case ChangeType::SWIPER_START_CANCEL:
            return "SWIPER_START_CANCEL";
        case ChangeType::TABS_START_CANCEL:
            return "TABS_START_CANCEL";
        default:
            return "UNKNOWN";
    }
}

std::string UnescapeContent(const std::string& param)
{
    std::string result;
    result.reserve(param.size());
    for (size_t i = 0; i < param.size(); i++) {
        if (param[i] == '\\' && i + 1 < param.size() && param[i + 1] == 'w') {
            result += ' ';
            i++;
        } else {
            result += param[i];
        }
    }
    return result;
}

std::string BuildPageTranslateRequest(const std::vector<std::string>& params)
{
    if (params.size() < PAGE_TRANSLATE_REQUEST_PARAMS) {
        return DEFAULT_PAGE_TRANSLATE_REQUEST;
    }
    const auto& firstParam = params[1];
    if (!firstParam.empty() && firstParam.front() == '{') {
        return firstParam;
    }
    std::stringstream request;
    request << "{\"scope\":" << std::atoi(firstParam.c_str());
    if (params.size() > PAGE_TRANSLATE_REQUEST_PARAMS) {
        request << ",\"extraData\":\"" << params[PAGE_TRANSLATE_EXTRA_DATA_INDEX] << "\"";
    }
    request << "}";
    return request.str();
}

bool IsNumberParam(const std::string& param)
{
    return !param.empty() && std::all_of(param.begin(), param.end(), [](unsigned char ch) {
        return std::isdigit(ch) != 0;
    });
}

bool HasToFileParam(const std::vector<std::string>& params)
{
    return std::find(params.begin(), params.end(), "-tofile") != params.end();
}

void RemoveToFileParam(std::vector<std::string>& params)
{
    params.erase(std::remove(params.begin(), params.end(), "-tofile"), params.end());
}

bool ReadTextFile(const std::string& filePath, std::string& content)
{
    std::ifstream input(filePath);
    if (!input.is_open()) {
        LOGW("[PageScene] open file failed, filePath=%{public}s", filePath.c_str());
        return false;
    }
    std::ostringstream buffer;
    buffer << input.rdbuf();
    content = buffer.str();
    if (content.empty()) {
        LOGW("[PageScene] file content is empty, filePath=%{public}s", filePath.c_str());
        return false;
    }
    return true;
}

std::string ReserveUniqueFilePath(const std::string& fileNamePrefix)
{
    const auto baseName = UI_SA_PATH + fileNamePrefix + "_" + GetCurrentTimestampStr();
    for (int32_t suffix = 0; suffix <= MAX_UNIQUE_FILE_SUFFIX; ++suffix) {
        std::ostringstream nameStream;
        nameStream << baseName;
        if (suffix > 0) {
            nameStream << "_" << std::setw(FILE_SUFFIX_WIDTH) << std::setfill('0') << suffix;
        }
        nameStream << ".json";
        auto filePath = nameStream.str();
        const int32_t fd = open(filePath.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0644);
        if (fd >= 0) {
            close(fd);
            return filePath;
        }
        if (errno != EEXIST) {
            LOGW("%{public}s create file failed, errno=%{public}d, filePath=%{public}s", fileNamePrefix.c_str(),
                errno, filePath.c_str());
            return "";
        }
    }
    LOGW("%{public}s no free file name suffix", fileNamePrefix.c_str());
    return "";
}

void WriteTextFile(const std::string& tag, const std::string& fileNamePrefix, const std::string& content)
{
    auto filePath = ReserveUniqueFilePath(fileNamePrefix);
    std::unique_ptr<std::ofstream> ostream = std::make_unique<std::ofstream>(filePath);
    if (!ostream || !ostream->is_open()) {
        LOGW("%{public}s filePath is invalid", tag.c_str());
        return;
    }
    ostream->write(content.c_str(), content.length());
    LOGI("%{public}s data is saved to %{public}s", tag.c_str(), filePath.c_str());
}

std::string ReadPageSceneRuleJson()
{
    std::string ruleJson;
    auto filePath = UI_SA_PATH + PAGE_SCENE_RULE_FILE;
    if (!ReadTextFile(filePath, ruleJson)) {
        LOGW("[PageScene] read page scene rules failed, filePath=%{public}s", filePath.c_str());
        return "";
    }
    return ruleJson;
}

// --- Search event summary (demo logging; light-weight string parse of our own
// fixed event contract, no JSON dependency) ---
std::string ExtractJsonStringField(const std::string& json, const std::string& field)
{
    auto key = "\"" + field + "\"";
    auto pos = json.find(key);
    if (pos == std::string::npos) {
        return "";
    }
    pos = json.find(':', pos + key.length());
    if (pos == std::string::npos) {
        return "";
    }
    auto quote = json.find('"', pos);
    if (quote == std::string::npos) {
        return "";
    }
    auto endQuote = json.find('"', quote + 1);
    if (endQuote == std::string::npos) {
        return "";
    }
    return json.substr(quote + 1, endQuote - quote - 1);
}

bool ExtractJsonBoolField(const std::string& json, const std::string& field)
{
    constexpr size_t TRUE_BOOL_STR_LEN = 4;
    auto key = "\"" + field + "\"";
    auto pos = json.find(key);
    if (pos == std::string::npos) {
        return false;
    }
    pos = json.find(':', pos + key.length());
    if (pos == std::string::npos) {
        return false;
    }
    return json.compare(pos + 1, TRUE_BOOL_STR_LEN, "true") == 0;
}

// Collects "ruleSetId:ruleId" pairs appearing in hits/exits arrays.
bool AppendRulePair(std::ostringstream& oss, const std::string& json, const std::string& ruleSetId,
    size_t endQuote, int32_t& count, size_t& nextSearch)
{
    auto ruleIdPos = json.find("\"ruleId\"", endQuote);
    if (ruleIdPos == std::string::npos) {
        return false;
    }
    auto ruleIdColon = json.find(':', ruleIdPos);
    auto ruleIdQuote = json.find('"', ruleIdColon);
    auto ruleIdEnd = json.find('"', ruleIdQuote + 1);
    if (ruleIdColon == std::string::npos || ruleIdQuote == std::string::npos || ruleIdEnd == std::string::npos) {
        return false;
    }
    std::string ruleId = json.substr(ruleIdQuote + 1, ruleIdEnd - ruleIdQuote - 1);
    if (count++ > 0) {
        oss << ",";
    }
    oss << ruleSetId << ":" << ruleId;
    nextSearch = ruleIdEnd + 1;
    return true;
}

std::string CollectSearchRulePairs(const std::string& json)
{
    std::ostringstream oss;
    int32_t count = 0;
    size_t searchFrom = 0;
    while (searchFrom < json.size()) {
        auto ruleSetPos = json.find("\"ruleSetId\"", searchFrom);
        if (ruleSetPos == std::string::npos) {
            break;
        }
        auto colon = json.find(':', ruleSetPos);
        auto quote = json.find('"', colon);
        auto endQuote = json.find('"', quote + 1);
        if (colon == std::string::npos || quote == std::string::npos || endQuote == std::string::npos) {
            break;
        }
        std::string ruleSetId = json.substr(quote + 1, endQuote - quote - 1);
        size_t nextSearch = 0;
        if (AppendRulePair(oss, json, ruleSetId, endQuote, count, nextSearch)) {
            searchFrom = nextSearch;
            continue;
        }
        searchFrom = endQuote + 1;
    }
    return oss.str();
}

std::string BuildSearchEventSummary(const std::string& json)
{
    std::ostringstream oss;
    auto eventType = ExtractJsonStringField(json, "eventType");
    oss << "eventType=" << eventType;
    auto pageName = ExtractJsonStringField(json, "pageName");
    oss << ",pageName=" << pageName;
    if (eventType == "presence") {
        oss << ",hasSearch=" << (ExtractJsonBoolField(json, "hasSearch") ? "true" : "false");
    } else if (eventType == "click") {
        oss << ",matchType=" << ExtractJsonStringField(json, "matchType");
    }
    auto rules = CollectSearchRulePairs(json);
    if (!rules.empty()) {
        oss << ",rules=" << rules;
    }
    return oss.str();
}

void AppendJsonEscaped(std::string& output, const std::string& value)
{
    constexpr char HEX_DIGITS[] = "0123456789abcdef";
    for (const auto character : value) {
        const auto byte = static_cast<uint8_t>(character);
        if (character == '"' || character == '\\') {
            output.push_back('\\');
            output.push_back(character);
        } else if (character == '\b') {
            output += "\\b";
        } else if (character == '\f') {
            output += "\\f";
        } else if (character == '\n') {
            output += "\\n";
        } else if (character == '\r') {
            output += "\\r";
        } else if (character == '\t') {
            output += "\\t";
        } else if (byte < 0x20) {
            output += "\\u00";
            output.push_back(HEX_DIGITS[byte >> NIBBLE_BITS]);
            output.push_back(HEX_DIGITS[byte & LOW_NIBBLE_MASK]);
        } else {
            output.push_back(character);
        }
    }
}

constexpr char WINDOW_ID_DUMP_OPTION_PREFIX[] = "-w:";
// Optional routing argument "-w:<windowId>" for the window-scoped IUiContentService methods:
// strips the token from params and fills windowId (-1 keeps the original routing).
// Returns false on a malformed value so callers can reject the dump request.
bool ParseWindowIdOption(std::vector<std::string>& params, int32_t& windowId)
{
    windowId = -1;
    for (auto iter = params.begin(); iter != params.end(); ++iter) {
        if (iter->rfind(WINDOW_ID_DUMP_OPTION_PREFIX, 0) != 0) {
            continue;
        }
        const std::string value = iter->substr(std::strlen(WINDOW_ID_DUMP_OPTION_PREFIX));
        char* end = nullptr;
        errno = 0;
        const long parsed = std::strtol(value.c_str(), &end, 10);
        if (value.empty() || end == value.c_str() || *end != '\0' || errno == ERANGE ||
            parsed < std::numeric_limits<int32_t>::min() || parsed > std::numeric_limits<int32_t>::max()) {
            LOGW("[UiSa] invalid windowId option: %{public}s", iter->c_str());
            return false;
        }
        windowId = static_cast<int32_t>(parsed);
        params.erase(iter);
        return true;
    }
    return true;
}

std::string BuildBatchSetTextCommand(const std::vector<std::string>& params)
{
    std::string command = R"({"cmd":"batch","commands":{)";
    for (size_t index = 1; index + 1 < params.size(); index += BATCH_ARGUMENT_PAIR_SIZE) {
        if (index > 1) {
            command.push_back(',');
        }
        command.push_back('"');
        AppendJsonEscaped(command, params[index]);
        command += R"(":{"cmd":"setText","params":{"value":")";
        AppendJsonEscaped(command, params[index + 1]);
        command += R"("}})";
    }
    command += "}}";
    return command;
}
} // namespace

const std::map<std::string, UiSaService::DumpHandler> UiSaService::DUMP_MAP = {
    { "GetVisibleInspectorTree", &UiSaService::HandleGetVisibleInspectorTree },
    { "GetInspectorTree", &UiSaService::HandleGetInspectorTree },
    { "GetCurrentPageName", &UiSaService::HandleGetCurrentPageName },
    { "SendCommand", &UiSaService::HandleSendCommand },
    { "SendBatchSetText", &UiSaService::HandleSendBatchSetText },
    { "SendCommandWithFinishCallback", &UiSaService::HandleSendCommandWithFinishCallback },
    { "SendBatchSetTextWithFinishCallback", &UiSaService::HandleSendBatchSetTextWithFinishCallback },
    { "GetUIExtensionPersistentId", &UiSaService::HandleGetUIExtensionPersistentId },
    { "SendCommandSync", &UiSaService::HandleSendCommandSync },
    { "RegisterContentChangeCallback", &UiSaService::HandleRegisterContentChangeCallback },
    { "UnregisterContentChangeCallback", &UiSaService::HandleUnregisterContentChangeCallback },
    { "GetCurrentImagesShowing", &UiSaService::HandleGetCurrentImagesShowing },
    { "GetImagesById", &UiSaService::HandleGetImagesById },
    { "GetWebInfoByRequest", &UiSaService::HandleGetWebInfoByRequest },
    { "RegisterComponentChangeEventCallback", &UiSaService::HandleRegisterComponentChangeEventCallback },
    { "UnregisterComponentChangeEventCallback", &UiSaService::HandleUnregisterComponentChangeEventCallback },
    { "ExeAppAIFunction", &UiSaService::HandleExeAppAIFunction },
    { "GetWebViewCurrentLanguage", &UiSaService::HandleGetWebViewCurrentLanguage },
    { "StartWebViewTranslate", &UiSaService::HandleStartWebViewTranslate },
    { "GetPageTranslateText", &UiSaService::HandleGetPageTranslateText },
    { "StartPageTranslate", &UiSaService::HandleStartPageTranslate },
    { "EndPageTranslate", &UiSaService::HandleEndPageTranslate },
    { "ResetPageTranslate", &UiSaService::HandleResetPageTranslate },
    { "SendPageTranslateResult", &UiSaService::HandleSendPageTranslateResult },
    { "GetCurrentAbilityLanguageInfo", &UiSaService::HandleGetCurrentAbilityLanguageInfo },
    { "GetStateMgmtInfo", &UiSaService::HandleGetStateMgmtInfo },
    { "RegisterTextChangeEventCallback", &UiSaService::HandleRegisterTextChangeEventCallback },
    { "UnregisterTextChangeEventCallback", &UiSaService::HandleUnregisterTextChangeEventCallback },
    { "RegisterSelectTextEventCallback", &UiSaService::HandleRegisterSelectTextEventCallback },
    { "UnregisterSelectTextEventCallback", &UiSaService::HandleUnregisterSelectTextEventCallback },
    { "RegisterPageSceneRules", &UiSaService::HandleRegisterPageSceneRules },
    { "UnregisterPageSceneRules", &UiSaService::HandleUnregisterPageSceneRules },
    { "GetPageScene", &UiSaService::HandleGetPageScene },
    { "GetSpecifiedContentOffsets", &UiSaService::HandleGetSpecifiedContentOffsets },
    { "HighlightSpecifiedContent", &UiSaService::HandleHighlightSpecifiedContent },
    { "GetNavigationContent", &UiSaService::HandleGetNavigationContent },
    { "GetLazyForEachData", &UiSaService::HandleGetLazyForEachData },
    { "GetNodesInRect", &UiSaService::HandleGetNodesInRect },
};

UiSaService::UiSaService() : SystemAbility(UI_SA_ID, true) {}

UiSaService& UiSaService::GetInstance()
{
    static UiSaService instance;
    return instance;
}

void UiSaService::OnStart()
{
    Publish(this);
    eventHandler_ = OHOS::AppExecFwk::EventHandler::Current();
    if (eventHandler_ == nullptr) {
        auto runner = OHOS::AppExecFwk::EventRunner::Create("UiSaService");
        eventHandler_ = std::make_shared<OHOS::AppExecFwk::EventHandler>(runner);
    }
}

void UiSaService::OnStop() {}

bool UiSaService::EnsureConnected(const sptr<IUiContentService>& service)
{
    CHECK_NULL_RETURN(service, false);
    if (service->IsConnect()) {
        return true;
    }
    auto cb = [](std::string res) {
        LOGI("[PageScene] auto connect success, focus window info = %{public}s", res.c_str());
    };
    int32_t result = service->Connect(cb, eventHandler_);
    LOGI("[PageScene] auto Connect result=%{public}d", result);
    return result == NO_ERROR || service->IsConnect();
}

namespace {
sptr<IRemoteObject> QueryUIContentRemoteObject(int32_t windowId)
{
    sptr<IRemoteObject> tmpRemoteObj = nullptr;
    auto ret = OHOS::Rosen::WindowManager::GetInstance(DEFAULT_APP_USER_ID).GetUIContentRemoteObj(
        windowId, tmpRemoteObj);
    LOGI("through uiSa, get UIContentRemoteObj. ret=%{public}u", static_cast<uint32_t>(ret));
    if (tmpRemoteObj == nullptr) {
        auto rootRet = OHOS::Rosen::WindowManager::GetInstance(DEFAULT_APP_USER_ID).GetRootUIContentRemoteObj(0,
            tmpRemoteObj);
        LOGW("through uiSa, tempRemoteObj is null, try root UIContent. ret=%{public}u",
            static_cast<uint32_t>(rootRet));
    }
    return tmpRemoteObj;
}
} // namespace

// If the current window ID is not in the corresponding map, clear the original map and insert it again. Otherwise,
// return.
sptr<Ace::IUiContentService> UiSaService::getArkUIService(int32_t windowId)
{
    {
        std::lock_guard<std::mutex> lock(uiContentRemoteObjMapMtx_);
        auto iter = uiContentRemoteObjMap_.find(windowId);
        if (iter != uiContentRemoteObjMap_.end()) {
            return iter->second.second;
        }
    }
    // WMS queries are synchronous binder calls and must stay outside the cache lock.
    sptr<IRemoteObject> tmpRemoteObj = QueryUIContentRemoteObject(windowId);
    if (tmpRemoteObj == nullptr) {
        LOGW("through uiSa, UIContent remoteObj is null");
        return nullptr;
    }
    auto service = iface_cast<Ace::IUiContentService>(tmpRemoteObj);
    if (service == nullptr) {
        LOGW("through uiSa, cast to IUiContentService failed.");
        return nullptr;
    }

    wptr<IRemoteObject> weakRemote = tmpRemoteObj;
    auto uiContentProxyRecipient = new UiContentProxyRecipient([this, windowId, weakRemote]() {
        HandleUIContentRemoteDied(windowId, weakRemote);
    });
    // In this sample SA, tmpRemoteObj refers to the application-side UiContentStub.
    // Listen for remote application death through this proxy and remove the local cached service.
    if (!tmpRemoteObj->AddDeathRecipient(uiContentProxyRecipient)) {
        LOGW("through uiSa, add death recipient failed, windowId:%{public}d", windowId);
        return nullptr;
    }
    return InsertUIContentServiceCache(windowId, tmpRemoteObj, service, uiContentProxyRecipient);
}

void UiSaService::HandleUIContentRemoteDied(int32_t windowId, const wptr<IRemoteObject>& weakRemote)
{
    // Only the death of the exact cached remote may evict the entry; a delayed notification for an
    // old remote must not drop a newer remote cached for a reused id.
    std::lock_guard<std::mutex> lock(uiContentRemoteObjMapMtx_);
    auto iter = uiContentRemoteObjMap_.find(windowId);
    auto remote = weakRemote.promote();
    if (iter == uiContentRemoteObjMap_.end() || remote == nullptr ||
        iter->second.first.GetRefPtr() != remote.GetRefPtr()) {
        LOGW("through uiSa, stale window death ignored, windowId:%{public}d", windowId);
        return;
    }
    LOGW("through uiSa, agent window dead, windowId:%{public}d", windowId);
    uiContentRemoteObjMap_.erase(iter);
}

sptr<Ace::IUiContentService> UiSaService::InsertUIContentServiceCache(int32_t windowId,
    const sptr<IRemoteObject>& remoteObject, const sptr<Ace::IUiContentService>& service,
    UiContentProxyRecipient* recipient)
{
    // WMS queried without the lock, so another thread may have cached this window meanwhile.
    std::lock_guard<std::mutex> lock(uiContentRemoteObjMapMtx_);
    auto iter = uiContentRemoteObjMap_.find(windowId);
    if (iter != uiContentRemoteObjMap_.end()) {
        remoteObject->RemoveDeathRecipient(recipient);
        return iter->second.second;
    }
    uiContentRemoteObjMap_[windowId] = std::make_pair(remoteObject, service);
    return service;
}

int32_t UiSaService::Dump(int32_t fd, const std::vector<std::u16string>& args)
{
    if (fd < 0) {
        return ERR_INVALID_DATA;
    }
    std::vector<std::string> params;
    for (const auto& arg : args) {
        const auto str = Str16ToStr8(arg);
        params.emplace_back(str);
    }
    if (!params.empty() && params.front() == "SendCommandTraceDiagnostic") {
        if (params.size() != PARAM_TWO || (params[1] != "on" && params[1] != "off")) {
            dprintf(fd, "Usage: SendCommandTraceDiagnostic on|off\n");
            return ERR_INVALID_DATA;
        }
        UiSessionSetCommandTraceDiagnosticEnabled(params[1] == "on");
        dprintf(fd, "SendCommand trace diagnostic: %s (SA process only). "
            "Use off and a fresh capture for performance measurements.\n", params[1].c_str());
        return ERR_NONE;
    }
    OHOS::Rosen::FocusChangeInfo focusedWindowInfo;
    OHOS::Rosen::WindowManager::GetInstance(DEFAULT_APP_USER_ID).GetFocusWindowInfo(focusedWindowInfo);
    int32_t focusedWindowId = focusedWindowInfo.windowId_;
    if (!params.empty() && IsNumberParam(params.front())) {
        focusedWindowId = std::atoi(params.front().c_str());
        params.erase(params.begin());
    }
    LOGI("through uiSa, dump focusedWindowId=%{public}d", focusedWindowId);
    auto service = getArkUIService(focusedWindowId);
    CHECK_NULL_RETURN(service, ERR_INVALID_DATA);
    // Connect must handle its own optional IsConnect check before the generic precheck.
    if (!params.empty() && params.front() == "Connect") {
        return HandleConnect(fd, service, params);
    }
    if (!service->IsConnect()) {
        LOGW("through uiSa, not connected.");
    }

    if (!params.empty()) {
        auto it = DUMP_MAP.find(params[0]);
        if (it == DUMP_MAP.end()) {
            LOGW("through uiSa, invalid function name.");
            return ERR_INVALID_DATA;
        }
        DumpHandler handler = it->second;
        (this->*handler)(service, params);
    }

    return ERR_NONE;
}

int32_t UiSaService::HandleConnect(
    int32_t fd, sptr<IUiContentService> service, const std::vector<std::string>& params)
{
    ConnectDumpOptions options;
    if (!ParseConnectDumpOptions(params, options)) {
        dprintf(fd, "Usage: Connect [--threads N] [--skip-is-connect] (N must be a positive integer)\n");
        return ERR_INVALID_DATA;
    }
    static std::atomic<uint64_t> nextRunId { 0 };
    const uint64_t runId = nextRunId.fetch_add(1) + 1;
    auto attempts = std::make_shared<std::vector<ConnectAttemptResult>>(options.threads);
    auto handler = eventHandler_;
    LOGI("[ConnectTest] run=%{public}" PRIu64 " start threads=%{public}d skipIsConnect=%{public}d",
        runId, options.threads, options.skipIsConnect);
    RunConnectAttempts(options.threads, [service, handler, attempts, options, runId](int32_t index) {
        auto& attempt = (*attempts)[index];
        if (!options.skipIsConnect && service->IsConnect()) {
            attempt.skipped = true;
            return;
        }
        attempt.result = service->Connect([attempts, index, runId](std::string res) {
            const auto callbacks = (*attempts)[index].callbacks.fetch_add(1) + 1;
            LOGI("[ConnectTest] run=%{public}" PRIu64 " worker=%{public}d baseInfo callbacks=%{public}d",
                runId, index, callbacks);
            LOGI("through uiSa, connect success, foucs window info = %{public}s", res.c_str());
        }, handler);
    });
    int32_t success = 0;
    int32_t failed = 0;
    int32_t skipped = 0;
    int32_t callbacks = 0;
    for (int32_t index = 0; index < options.threads; ++index) {
        const auto& attempt = (*attempts)[index];
        const auto callbackCount = attempt.callbacks.load();
        callbacks += callbackCount;
        if (attempt.skipped) {
            ++skipped;
            dprintf(fd, "[ConnectTest] run=%" PRIu64 " worker=%d skipped=already-connected\n", runId, index);
        } else {
            success += attempt.result == NO_ERROR;
            failed += attempt.result != NO_ERROR;
            dprintf(fd, "[ConnectTest] run=%" PRIu64 " worker=%d result=%d callbacks=%d\n",
                runId, index, attempt.result, callbackCount);
        }
    }
    dprintf(fd, "[ConnectTest] run=%" PRIu64 " threads=%d skipIsConnect=%d "
        "success=%d failed=%d skipped=%d callbacks=%d\n",
        runId, options.threads, options.skipIsConnect, success, failed, skipped, callbacks);
    LOGI("[ConnectTest] run=%{public}" PRIu64 " success=%{public}d failed=%{public}d "
        "skipped=%{public}d callbacks=%{public}d", runId, success, failed, skipped, callbacks);
    return ERR_NONE;
}

void UiSaService::HandleGetVisibleInspectorTree(sptr<IUiContentService> service, std::vector<std::string> params)
{
    HandleInspectorTree(service, params, true);
}

void UiSaService::HandleGetInspectorTree(sptr<IUiContentService> service, std::vector<std::string> params)
{
    HandleInspectorTree(service, params, false);
}

void UiSaService::HandleInspectorTree(
    sptr<IUiContentService> service, const std::vector<std::string>& params, bool visible)
{
    CHECK_NULL_VOID(service);
    std::vector<std::string> mutableParams = params;
    int32_t windowId = -1;
    if (!ParseWindowIdOption(mutableParams, windowId)) {
        return;
    }
    const std::vector<std::string>& strippedParams = mutableParams;
    ParamConfig config;
    int32_t timeout = DEFAULT_INSPECTOR_TREE_CALLBACK_TIMEOUT_MS;
    bool toFile = false;
    std::string caseId = "manual";
    // Preserve the historical Visible positional form.
    if (strippedParams.size() >= SIMPLIFYTREE_WITH_PARAMCONFIG && strippedParams[1].rfind("--", 0) != 0) {
        config.interactionInfo = strippedParams[GET_VISIBLE_INTERACTION_INFO_INDEX] == "true";
        config.accessibilityInfo = strippedParams[GET_VISIBLE_ACCESSIBILITY_INFO_INDEX] == "true";
        config.cacheNodes = strippedParams[GET_VISIBLE_CACHE_NODES_INDEX] == "true";
        config.withWeb = strippedParams[GET_VISIBLE_WITH_WEB_INDEX] == "true";
        config.withUIExtension = strippedParams[GET_VISIBLE_WITH_UI_EXTENSION_INDEX] == "true";
        if (strippedParams.size() >= SIMPLIFYTREE_WITH_EXTENDED_PARAMCONFIG) {
            config.rectCulling = strippedParams[GET_VISIBLE_RECT_CULLING_INDEX] == "true";
            config.minOpacity = ParseMinOpacityParam(strippedParams[GET_VISIBLE_MIN_OPACITY_INDEX]);
        }
        if (strippedParams.size() > GET_VISIBLE_INPUT_CHECK_INTERVAL_INDEX &&
            strippedParams[GET_VISIBLE_INPUT_CHECK_INTERVAL_INDEX].rfind("--", 0) != 0) {
            char* end = nullptr;
            errno = 0;
            const auto parsed = std::strtol(strippedParams[GET_VISIBLE_INPUT_CHECK_INTERVAL_INDEX].c_str(), &end, 10);
            if (errno || end == strippedParams[GET_VISIBLE_INPUT_CHECK_INTERVAL_INDEX].c_str() || *end || parsed <= 0 ||
                parsed > static_cast<long>(UINT32_MAX)) {
                LOGW("[InspectorTree] invalid input check interval");
                return;
            }
            config.inputCheckInterval = static_cast<uint32_t>(parsed);
        }
    }
    const std::map<std::string, bool*> flags {
        { "--interactionInfo", &config.interactionInfo }, { "--accessibilityInfo", &config.accessibilityInfo },
        { "--cacheNodes", &config.cacheNodes }, { "--withWeb", &config.withWeb },
        { "--withUIExtension", &config.withUIExtension }, { "--rectCulling", &config.rectCulling },
        { "--withResponseRegion", &config.withResponseRegion }, { "--withCustomContent", &config.withCustomContent }
    };
    for (size_t i = 1; i < strippedParams.size(); ++i) {
        if (strippedParams[i] == "-tofile") {
            toFile = true;
            continue;
        }
        if (strippedParams[i].rfind("--", 0) != 0) {
            continue;
        }
        auto separator = strippedParams[i].find('=');
        auto key = strippedParams[i].substr(0, separator);
        std::string value;
        if (separator != std::string::npos) {
            value = strippedParams[i].substr(separator + 1);
        } else if (i + 1 < strippedParams.size()) {
            value = strippedParams[++i];
        } else {
            LOGW("[InspectorTree] missing option value");
            return;
        }
        auto flag = flags.find(key);
        if (flag != flags.end()) {
            if (value != "true" && value != "false" && value != "1" && value != "0") {
                LOGW("[InspectorTree] invalid boolean option");
                return;
            }
            *flag->second = value == "true" || value == "1";
        } else if (key == "--minOpacity") {
            config.minOpacity = ParseMinOpacityParam(value);
        } else if (key == "--navigationScope") {
            const auto end = value.data() + value.size();
            const auto parsed = std::from_chars(value.data(), end, config.navigationScope);
            if (parsed.ec != std::errc() || parsed.ptr != end) {
                LOGW("[InspectorTree] invalid navigationScope, expected an unsigned 32-bit integer");
                return;
            }
        } else if (key == "--inputCheckInterval") {
            char* end = nullptr;
            errno = 0;
            const auto parsed = std::strtol(value.c_str(), &end, 10);
            if (errno || end == value.c_str() || *end || parsed <= 0 || parsed > static_cast<long>(UINT32_MAX)) {
                LOGW("[InspectorTree] invalid input check interval");
                return;
            }
            config.inputCheckInterval = static_cast<uint32_t>(parsed);
        } else if (key == "--timeout") {
            char* end = nullptr;
            errno = 0;
            auto parsed = std::strtol(value.c_str(), &end, 10);
            if (errno || end == value.c_str() || *end || parsed < INT32_MIN || parsed > INT32_MAX) {
                LOGW("[InspectorTree] invalid timeout option");
                return;
            }
            timeout = static_cast<int32_t>(parsed);
        } else if (key == "--caseId") {
            if (value.empty() || value.size() > MAX_INSPECTOR_CASE_ID_LENGTH ||
                !std::all_of(value.begin(), value.end(), [](unsigned char c) {
                    return std::isalnum(c) || c == '_' || c == '-';
                })) {
                LOGW("[InspectorTree] invalid case identifier");
                return;
            }
            caseId = value;
        } else {
            LOGW("[InspectorTree] unknown option");
            return;
        }
    }
    auto now = []() {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
    };
    const auto start = now();
    const std::string api = visible ? "GetVisibleInspectorTree" : "GetInspectorTree";
    auto count = std::make_shared<std::atomic<int32_t>>(0);
    auto callback = [toFile, start, now, api, caseId, count](std::string data, int32_t part, bool last) {
        const auto calls = ++*count;
        LOGI("[InspectorTree] caseId=%{public}s api=%{public}s bytes=%{public}zu part=%{public}d "
             "lastPart=%{public}d callbackCount=%{public}d startMs=%{public}" PRId64 " endMs=%{public}" PRId64,
            caseId.c_str(), api.c_str(), data.size(), part, last, calls, static_cast<int64_t>(start),
            static_cast<int64_t>(now()));
        if (toFile && last) {
            const auto filePath = ReserveUniqueFilePath("arkui_tree");
            std::ofstream output(filePath, std::ios::binary | std::ios::trunc);
            output.write(data.data(), static_cast<std::streamsize>(data.size()));
            LOGI("[InspectorTree] fileSaved=%{public}d dataFile=%{public}s", output.good(), filePath.c_str());
        }
    };
    LOGI("[InspectorTree] caseId=%{public}s api=%{public}s config=%{public}d,%{public}d,%{public}d,"
        "%{public}d,%{public}d,%{public}d,%{public}f,%{public}d,%{public}d,%{public}u timeout=%{public}d "
        "navigationScope=%{public}u",
        caseId.c_str(), api.c_str(), config.interactionInfo, config.accessibilityInfo, config.cacheNodes,
        config.withWeb, config.withUIExtension, config.rectCulling, config.minOpacity,
        config.withResponseRegion, config.withCustomContent, config.inputCheckInterval, timeout,
        config.navigationScope);
    const auto result = visible ? service->GetVisibleInspectorTree(callback, config, timeout, windowId) :
        service->GetInspectorTree(callback, config, timeout, windowId);
    LOGI("[InspectorTree] caseId=%{public}s api=%{public}s returnCode=%{public}d windowId=%{public}d "
         "startMs=%{public}" PRId64,
        caseId.c_str(), api.c_str(), result, windowId, static_cast<int64_t>(start));
}

void UiSaService::HandleGetCurrentPageName(sptr<IUiContentService> service, std::vector<std::string> params)
{
    auto getPageNameCallback = [](std::string data) {
        LOGI("[GetCurrentPageName] currentPageName = %{public}s", data.c_str());
    };
    service->GetCurrentPageName(getPageNameCallback);
}

namespace {
// Optional trailing struct-form argument: "{needSecurityAuth,agentTokenId}", e.g. "{true,234}".
// Fields may be omitted: "{true}" keeps the default agentTokenId, "{}" keeps both defaults.
// The token is consumed only when fully valid, so JSON command payloads such as
// "{"cmd":"click"}" are never mistaken for a security auth struct.
constexpr size_t AUTH_ARG_MIN_LENGTH = 2;   // shortest struct token: "{}"
constexpr size_t AUTH_ARG_MAX_FIELDS = 2;   // {needSecurityAuth, agentTokenId}
constexpr int AUTH_ARG_AGENT_TOKEN_ID_BASE = 10;  // agentTokenId is parsed as decimal digits
SecurityAuthInfo ParseTrailingSecurityAuth(std::vector<std::string>& params)
{
    SecurityAuthInfo securityAuth;
    if (params.empty()) {
        return securityAuth;
    }
    const auto& last = params.back();
    if (last.size() < AUTH_ARG_MIN_LENGTH || last.front() != '{' || last.back() != '}') {
        return securityAuth;
    }
    const std::string content = last.substr(1, last.size() - 2);
    std::vector<std::string> fields;
    if (!content.empty()) {
        // Scan comma-separated fields; a trailing comma yields a trailing empty field.
        size_t start = 0;
        while (start <= content.size()) {
            const size_t pos = content.find(',', start);
            if (pos == std::string::npos) {
                fields.emplace_back(content.substr(start));
                break;
            }
            fields.emplace_back(content.substr(start, pos - start));
            start = pos + 1;
        }
    }
    if (fields.size() > AUTH_ARG_MAX_FIELDS) {
        return securityAuth;
    }
    bool needSecurityAuth = false;
    if (!fields.empty() && !fields[0].empty()) {
        if (fields[0] == "true" || fields[0] == "1") {
            needSecurityAuth = true;
        } else if (fields[0] != "false" && fields[0] != "0") {
            return securityAuth;
        }
    }
    uint64_t agentTokenId = UINT64_MAX;
    if (fields.size() == AUTH_ARG_MAX_FIELDS && !fields[1].empty()) {
        if (fields[1].find_first_not_of("0123456789") != std::string::npos) {
            return securityAuth;
        }
        agentTokenId = std::strtoull(fields[1].c_str(), nullptr, AUTH_ARG_AGENT_TOKEN_ID_BASE);
    }
    securityAuth.needSecurityAuth = needSecurityAuth;
    securityAuth.agentTokenId = agentTokenId;
    params.pop_back();
    return securityAuth;
}
} // namespace

void UiSaService::HandleSendCommand(sptr<IUiContentService> service, std::vector<std::string> params)
{
    int32_t windowId = -1;
    if (!ParseWindowIdOption(params, windowId)) {
        return;
    }
    SecurityAuthInfo securityAuth = ParseTrailingSecurityAuth(params);
    if (params.size() == SEND_COMMAND_WITH_NODEID) {
        int32_t id = std::atoi(params[1].c_str());
        std::string command = params[2];
        // "file" is a reserved SendCommand keyword: command content is read from page_scene_rules.json.
        if (command == "file") {
            std::string commandFromFile = ReadPageSceneRuleJson();
            if (commandFromFile.empty()) {
                LOGW("[SendCommand] commandFromFile is empty");
                return;
            }
            LOGI("[SendCommand] commandFromFile preview=%{private}s, length=%{public}zu",
                commandFromFile.substr(0, SEND_COMMAND_LOG_PREVIEW_LENGTH).c_str(),
                commandFromFile.length());
            service->SendCommand(id, commandFromFile, securityAuth, windowId);
            return;
        }
        service->SendCommand(id, command, securityAuth, windowId);
    } else if (params.size() == SEND_COMMAND_WITHOUT_NODEID) {
        std::string command = params[1];
        service->SendCommand(command, securityAuth, windowId);
    }
    LOGI("[SendCommand] windowId=%{public}d", windowId);
}

void UiSaService::HandleSendBatchSetText(sptr<IUiContentService> service, std::vector<std::string> params)
{
    const auto itemCount = params.empty() ? 0 : (params.size() - 1) / BATCH_ARGUMENT_PAIR_SIZE;
    if (params.size() < MIN_BATCH_SET_TEXT_PARAM_COUNT ||
        (params.size() - 1) % BATCH_ARGUMENT_PAIR_SIZE != 0 || itemCount > MAX_BATCH_SET_TEXT_COUNT) {
        LOGW("SendBatchSetText expects 1..50 nodeId/text pairs");
        return;
    }
    auto command = BuildBatchSetTextCommand(params);
    LOGI("SendBatchSetText itemCount=%{public}zu, commandLength=%{public}zu", itemCount, command.size());
    service->SendCommand(command);
}

void UiSaService::HandleSendCommandWithFinishCallback(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    int32_t windowId = -1;
    if (!ParseWindowIdOption(params, windowId)) {
        return;
    }
    SecurityAuthInfo securityAuth = ParseTrailingSecurityAuth(params);
    if ((params.size() != SEND_COMMAND_WITH_NODEID && params.size() != SEND_COMMAND_WITHOUT_NODEID) ||
        !EnsureConnected(service)) {
        return;
    }
    auto finishCallback = [](const std::string& resultJson) {
        LOGI("[SendCommandWithFinishCallback] finish result=%{public}s", resultJson.c_str());
        auto result = InspectorJsonUtil::ParseJsonString(resultJson);
        bool success = result && result->GetString("result") == "SUCCESS";
        auto results = result ? result->GetValue("results") : nullptr;
        LOGI("[SendCommandWithFinishCallback] success=%{public}d, items=%{public}d, resultSize=%{public}zu",
            success, results && results->IsArray() ? results->GetArraySize() : 0, resultJson.size());
    };
    auto command = params.back();
    if (command == "file") {
        command = ReadPageSceneRuleJson();
        if (command.empty()) {
            return;
        }
    }
    int32_t result = params.size() == SEND_COMMAND_WITH_NODEID
        ? service->SendCommand(std::atoi(params[1].c_str()), command, finishCallback, securityAuth, windowId)
        : service->SendCommand(command, finishCallback, securityAuth, windowId);
    LOGI("[SendCommandWithFinishCallback] request result=%{public}d, windowId=%{public}d, "
         "needSecurityAuth=%{public}d, agentTokenId=%{public}llu",
        result, windowId, securityAuth.needSecurityAuth,
        static_cast<unsigned long long>(securityAuth.agentTokenId));
}

void UiSaService::HandleSendBatchSetTextWithFinishCallback(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    const auto itemCount = params.empty() ? 0 : (params.size() - 1) / BATCH_ARGUMENT_PAIR_SIZE;
    if (params.size() < MIN_BATCH_SET_TEXT_PARAM_COUNT ||
        (params.size() - 1) % BATCH_ARGUMENT_PAIR_SIZE != 0 || itemCount > MAX_BATCH_SET_TEXT_COUNT) {
        LOGW("SendBatchSetTextWithFinishCallback expects 1..50 nodeId/text pairs");
        return;
    }
    HandleSendCommandWithFinishCallback(service, { "SendCommandWithFinishCallback", BuildBatchSetTextCommand(params) });
}

void UiSaService::HandleGetUIExtensionPersistentId(sptr<IUiContentService> service, std::vector<std::string> params)
{
    CHECK_NULL_VOID(service);
    int32_t windowId = -1;
    if (!ParseWindowIdOption(params, windowId)) {
        return;
    }
    if (params.size() != GET_UI_EXTENSION_PERSISTENT_ID_PARAM_COUNT) {
        LOGW("[GetUIExtensionPersistentId] usage: GetUIExtensionPersistentId <componentNodeId> [-w:<windowId>]");
        return;
    }
    const auto& value = params[1];
    char* end = nullptr;
    errno = 0;
    long parsed = std::strtol(value.c_str(), &end, 10);
    if (value.empty() || end == value.c_str() || *end != '\0' || errno == ERANGE ||
        parsed < std::numeric_limits<int32_t>::min() || parsed > std::numeric_limits<int32_t>::max()) {
        LOGW("[GetUIExtensionPersistentId] componentNodeId must be an int32");
        return;
    }
    int32_t componentNodeId = static_cast<int32_t>(parsed);
    int32_t persistentId = -1;
    int32_t result = service->GetUIExtensionPersistentId(componentNodeId, persistentId, windowId);
    LOGI("[GetUIExtensionPersistentId] componentNodeId=%{public}d result=%{public}d persistentId=%{public}d",
        componentNodeId, result, persistentId);
}

void UiSaService::HandleSendCommandSync(sptr<IUiContentService> service, std::vector<std::string> params)
{
    int32_t windowId = -1;
    if (!ParseWindowIdOption(params, windowId)) {
        return;
    }
    SecurityAuthInfo securityAuth = ParseTrailingSecurityAuth(params);
    CHECK_EQUAL_VOID(params.size() == SEND_COMMAND_WITH_NODEID, false);
    int32_t id = std::atoi(params[1].c_str());
    std::string command = params[2];
    int32_t result = service->SendCommandSync(id, command, securityAuth, windowId);
    LOGI("[SendCommandSync] result = %{public}d, windowId=%{public}d, needSecurityAuth=%{public}d, "
         "agentTokenId=%{public}llu",
        result, windowId, securityAuth.needSecurityAuth,
        static_cast<unsigned long long>(securityAuth.agentTokenId));
}

void UiSaService::HandleRegisterContentChangeCallback(sptr<IUiContentService> service, std::vector<std::string> params)
{
    bool toFile = params.back() == "-tofile";
    auto contentChangeCallback = [toFile](ChangeType type, const std::string& simpleTree) {
        LOGI("[ContentChangeManager] callback type=%{public}s(%{public}d), tree: %{public}s",
            GetContentChangeTypeName(type), static_cast<int32_t>(type), simpleTree.substr(0, 200).c_str());
        if (toFile && simpleTree.length()) {
            auto filePath = ReserveUniqueFilePath("arkui_simpleTree");
            std::unique_ptr<std::ofstream> ostream = std::make_unique<std::ofstream>(filePath);
            if (ostream && ostream->is_open()) {
                ostream->write(simpleTree.c_str(), simpleTree.length());
                LOGI("[ContentChangeManager] tree is saved to %{public}s", filePath.c_str());
            } else {
                LOGW("[ContentChangeManager] filePath is invalid");
            }
        }
    };

    ContentChangeConfig config = ParseContentChangeConfig(params, toFile);
    service->RegisterContentChangeCallback(config, contentChangeCallback);
    LOGI("[ContentChangeManager] call RegisterContentChangeCallback");
}

void UiSaService::HandleUnregisterContentChangeCallback(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    service->UnregisterContentChangeCallback();
    LOGI("[ContentChangeManager] call UnregisterContentChangeCallback");
}

void UiSaService::HandleGetCurrentImagesShowing(sptr<IUiContentService> service, std::vector<std::string> params)
{
    auto finishCallback = [](std::vector<std::pair<int32_t, std::shared_ptr<Media::PixelMap>>> imageList) {
        LOGI("[GetCurrentImagesShowing] images size = %{public}zu", imageList.size());
        for (auto& [id, pixelmap] : imageList) {
            LOGI("[GetCurrentImagesShowing] id=%{public}d, pixelmap=%{public}d", id, pixelmap != nullptr);
        }
    };
    service->GetCurrentImagesShowing(finishCallback);
    LOGI("[GetCurrentImagesShowing] call GetCurrentImagesShowing");
}

void UiSaService::HandleGetImagesById(sptr<IUiContentService> service, std::vector<std::string> params)
{
    int32_t idx = PARAMS_OFFSET;
    int32_t paramSize = static_cast<int32_t>(params.size());

    CHECK_EQUAL_VOID(idx < paramSize, false);
    int32_t arkUISize = std::atoi(params[idx++].c_str());
    CHECK_EQUAL_VOID(idx + arkUISize <= paramSize, false);
    std::vector<int32_t> arkUIIds;
    for (int32_t i = 0; i < arkUISize; i++) {
        arkUIIds.emplace_back(std::atoi(params[idx++].c_str()));
    }
    auto arkUIfinishCallback = [](int32_t winId,
                                   const std::unordered_map<int32_t, std::shared_ptr<Media::PixelMap>>& arkUIRes,
                                   MultiImageQueryErrorCode code) {
        LOGI("[GetImagesById] arkUIfinishCallback winId=%{public}d", winId);
        for (auto& [id, pixelmap] : arkUIRes) {
            LOGI("[GetImagesById] arkUIfinishCallback id=%{public}d, pixelmap=%{public}d", id, pixelmap != nullptr);
        }
        LOGI("[GetImagesById] arkUIfinishCallback code=%{public}d", static_cast<int32_t>(code));
    };

    CHECK_EQUAL_VOID(idx < paramSize, false);
    int32_t arkWebSize = std::atoi(params[idx++].c_str());
    std::map<int32_t, std::vector<int32_t>> arkWebs;
    for (int32_t i = 0; i < arkWebSize; i++) {
        CHECK_EQUAL_VOID(idx < paramSize, false);
        int32_t arkWebId = std::atoi(params[idx++].c_str());
        CHECK_EQUAL_VOID(idx < paramSize, false);
        int32_t arkWebVecSize = std::atoi(params[idx++].c_str());
        CHECK_EQUAL_VOID(idx + arkWebVecSize <= paramSize, false);
        std::vector<int32_t> arkWebVec;
        for (int32_t j = 0; j < arkWebVecSize; j++) {
            arkWebVec.emplace_back(std::atoi(params[idx++].c_str()));
        }
        arkWebs[arkWebId] = arkWebVec;
    }
    auto arkWebfinishCallback =
        [](int32_t winId, const std::map<int32_t, std::map<int32_t, std::shared_ptr<Media::PixelMap>>>& arkWebRes,
            MultiImageQueryErrorCode code) {
            LOGI("[GetImagesById] arkWebfinishCallback winId=%{public}d", winId);
            for (auto& [id, webMap] : arkWebRes) {
                for (auto& [webImgId, pixelmap] : webMap)
                    LOGI("[GetImagesById] arkWebfinishCallback id=%{public}d, webImgId=%{public}d, pixelmap=%{public}d",
                        id, webImgId, pixelmap != nullptr);
            }
            LOGI("[GetImagesById] arkWebfinishCallback code=%{public}d", static_cast<int32_t>(code));
        };

    service->GetImagesById(arkUIIds, arkUIfinishCallback, arkWebs, arkWebfinishCallback);
    LOGI("[GetImagesById] call GetImagesById");
}

void UiSaService::HandleGetWebInfoByRequest(sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (params.size() < GET_WEB_INFO_BY_REQUEST_PARAMS) {
        return;
    }
    int32_t webId = std::atoi(params[WEB_ID_PARAM_INDEX].c_str());
    std::string request = BuildWebInfoRequestFromParams(params);
    auto finishCallback = [this](int32_t winId, int32_t webId, const std::string& request,
        const std::string& result, WebRequestErrorCode code) {
        LOGI("[GetWebInfoByRequest] finishCallback winId=%{public}d, webId=%{public}d", winId, webId);
        SaveWebInfoResultToFile(request, result, code);
    };
    service->GetWebInfoByRequest(webId, request, finishCallback);
    LOGI("[GetWebInfoByRequest] call GetWebInfoById");
}

std::string UiSaService::BuildWebInfoRequestFromParams(const std::vector<std::string>& params)
{
    auto safeNumber = [](const std::string& s) -> std::string {
        char* end = nullptr;
        double val = std::strtod(s.c_str(), &end);
        if (end == s.c_str() || !std::isfinite(val)) {
            return "0";
        }
        while (*end != '\0') {
            if (!std::isspace(static_cast<unsigned char>(*end))) {
                return "0";
            }
            ++end;
        }
        return std::to_string(val);
    };
    std::string request = params[REQUEST_PARAM_INDEX];
    if (params.size() >= GET_WEB_INFO_BY_RECT_PARAMS && request == WEB_INTERFACE_REQUEST_DOM_TREE_BY_RECT) {
        request += ":{\"x\":" + safeNumber(params[RECT_X_PARAM_INDEX]) +
            ",\"y\":" + safeNumber(params[RECT_Y_PARAM_INDEX]) +
            ",\"width\":" + safeNumber(params[RECT_WIDTH_PARAM_INDEX]) +
            ",\"height\":" + safeNumber(params[RECT_HEIGHT_PARAM_INDEX]) + "}";
    } else if (params.size() >= GET_WEB_INFO_BY_POINT_PARAMS &&
        request == WEB_INTERFACE_REQUEST_DOM_TREE_BY_POINT) {
        request += ":{\"pointX\":" + safeNumber(params[POINT_X_PARAM_INDEX]) +
            ",\"pointY\":" + safeNumber(params[POINT_Y_PARAM_INDEX]) + "}";
    }
    return request;
}

void UiSaService::SaveWebInfoResultToFile(const std::string& request, const std::string& result,
    WebRequestErrorCode code)
{
    LOGI("[GetWebInfoByRequest] finishCallback request=%{public}s", request.c_str());
    LOGI("[GetWebInfoByRequest] finishCallback result=%{public}s",
        result.substr(0, DOMTREE_LOG_PREVIEW_LENGTH).c_str());
    LOGI("[GetWebInfoByRequest] finishCallback result.length=%{public}zu", result.length());
    LOGI("[GetWebInfoByRequest] finishCallback code=%{public}d", code);
    auto fileNamePrefix = GetWebInfoDumpFileName(request);
    if (fileNamePrefix.empty()) {
        LOGW("[GetWebInfoByRequest] unknown request, skip saving file");
        return;
    }
    auto filePath = ReserveUniqueFilePath(fileNamePrefix);
    if (filePath.empty()) {
        LOGW("[GetWebInfoByRequest] filePath is invalid");
        return;
    }
    std::unique_ptr<std::ofstream> ostream = std::make_unique<std::ofstream>(filePath);
    CHECK_NULL_VOID(ostream);
    if (!ostream->is_open()) {
        LOGW("[GetWebInfoByRequest] filePath is invalid");
        return;
    }
    ostream->write(result.c_str(), result.length());
    if (!ostream->good()) {
        LOGW("[GetWebInfoByRequest] failed to write to %{public}s", filePath.c_str());
        return;
    }
    LOGI("[GetWebInfoByRequest] arkWeb tree is saved to %{public}s", filePath.c_str());
}

std::string UiSaService::GetWebInfoDumpFileName(const std::string& request)
{
    if (request == WEB_INTERFACE_REQUEST_DOM_TREE) {
        return "arkweb_tree";
    }
    if (request == WEB_INTERFACE_REQUEST_DOM_TREE_VIEWPORT) {
        return "arkweb_tree_viewport";
    }
    if (request == WEB_INTERFACE_REQUEST_DOM_TREE_BY_NATIVE) {
        return "arkweb_native_tree";
    }
    if (request.rfind(WEB_INTERFACE_REQUEST_DOM_TREE_BY_RECT, 0) == 0) {
        return "arkweb_rect_tree";
    }
    if (request.rfind(WEB_INTERFACE_REQUEST_DOM_TREE_BY_POINT, 0) == 0) {
        return "arkweb_point_tree";
    }
    return "";
}

void UiSaService::HandleRegisterComponentChangeEventCallback(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    bool toFile = HasToFileParam(params);
    RemoveToFileParam(params);
    uint32_t mask = ParseComponentChangeEventMask(params);
    auto finishCallback = [toFile](std::string data) {
        LOGI("[ComponentChangeEvent] data = %{public}s", data.c_str());
        if (toFile && !data.empty()) {
            WriteTextFile("[ComponentChangeEvent]", "component_change_event", data);
        }
    };
    service->RegisterComponentChangeEventCallback(finishCallback, mask);
    LOGI("[ComponentChangeEvent] call RegisterComponentChangeEventCallback mask=%{public}s, toFile=%{public}d",
        std::bitset<BITS_UINT32>(mask).to_string().c_str(), toFile);
}

void UiSaService::HandleUnregisterComponentChangeEventCallback(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    service->UnregisterComponentChangeEventCallback();
    LOGI("[ComponentChangeEvent] call UnregisterComponentChangeEventCallback");
}

void UiSaService::HandleRegisterTextChangeEventCallback(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    auto eventCallback = [](std::string data) {
        LOGI("[TextChangeEventCallback] data = %{public}s", data.c_str());
    };
    service->RegisterTextChangeEventCallback(eventCallback);
}

void UiSaService::HandleUnregisterTextChangeEventCallback(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    service->UnregisterTextChangeEventCallback();
    LOGI("[TextChangeEvent] call UnregisterTextChangeEventCallback");
}

void UiSaService::HandleRegisterSelectTextEventCallback(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    auto eventCallback = [](std::string data) {
        LOGI("[SelectTextEventCallback] data = %{public}s", data.c_str());
    };
    service->RegisterSelectTextEventCallback(eventCallback);
}

void UiSaService::HandleUnregisterSelectTextEventCallback(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    service->UnregisterSelectTextEventCallback();
    LOGI("[SelectTextEvent] call UnregisterSelectTextEventCallback");
}

static void RegisterDualRuleSets(sptr<IUiContentService> service, const std::string& ruleJson,
    const PageSceneEventCallback& eventCallback, const DumpOption& dumpOption, bool toFile)
{
    std::string ruleJsonB;
    auto filePathB = UI_SA_PATH + PAGE_SCENE_RULE_FILE_B;
    if (!ReadTextFile(filePathB, ruleJsonB)) {
        LOGW("[PageScene] dual ruleSet: read ruleSet-B failed, filePath=%{public}s", filePathB.c_str());
        return;
    }
    int32_t resultA = FAILED;
    int32_t resultB = FAILED;
    for (int32_t index = 0; index < dumpOption.repeatCount; index++) {
        resultA = service->RegisterPageSceneRules(ruleJson, eventCallback);
        resultB = service->RegisterPageSceneRules(ruleJsonB, eventCallback);
        LOGI("[PageScene] call RegisterPageSceneRules dual repeat=%{public}d/%{public}d, "
             "ruleSet-A result=%{public}d, ruleSet-B result=%{public}d",
            index + 1, dumpOption.repeatCount, resultA, resultB);
    }
    if (toFile) {
        std::ostringstream resultJson;
        resultJson << "{\"command\":\"RegisterPageSceneRules\",\"dual\":true," <<
            "\"ruleSetA\":\"" << ExtractJsonStringField(ruleJson, "ruleSetId") <<
            "\",\"ruleSetAResult\":" << resultA <<
            ",\"ruleSetB\":\"" << ExtractJsonStringField(ruleJsonB, "ruleSetId") <<
            "\",\"ruleSetBResult\":" << resultB << "}";
        WriteTextFile("[PageSceneRegisterDual]", "page_scene_register_dual", resultJson.str());
    }
}

void UiSaService::HandleRegisterPageSceneRules(sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (!EnsureConnected(service)) {
        LOGW("[PageScene] RegisterPageSceneRules connect failed");
        return;
    }
    auto dumpOption = ParseDumpOption(params);
    bool toFile = HasToFileParam(params);
    RemoveToFileParam(params);
    std::string ruleJson = dumpOption.useEmptyId
                               ? ""
                               : (params.size() > PAGE_SCENE_RULE_PARAM_INDEX ? params[PAGE_SCENE_RULE_PARAM_INDEX]
                                                                               : ReadPageSceneRuleJson());
    PageSceneEventCallback eventCallback = nullptr;
    if (!dumpOption.useNullCallback) {
        eventCallback = [toFile](const std::string& data) {
            LOGI("[PageScene] event length=%{public}zu summary=%{public}s", data.length(),
                BuildSearchEventSummary(data).c_str());
            if (toFile && !data.empty()) {
                WriteTextFile("[PageSceneEvent]", "page_scene_event", data);
            }
        };
    }
    if (dumpOption.dualRuleSet) {
        // Same SA registers two independent ruleSets (ruleSet-A + ruleSet-B),
        // Both rule sets intentionally share the sample collector callback so the merged
        // event stream can be inspected in one place.
        RegisterDualRuleSets(service, ruleJson, eventCallback, dumpOption, toFile);
        return;
    }
    for (int32_t index = 0; index < dumpOption.repeatCount; index++) {
        int32_t result = service->RegisterPageSceneRules(ruleJson, eventCallback);
        LOGI("[PageScene] call RegisterPageSceneRules repeat=%{public}d/%{public}d, result=%{public}d", index + 1,
            dumpOption.repeatCount, result);
    }
}

void UiSaService::HandleUnregisterPageSceneRules(sptr<IUiContentService> service, std::vector<std::string> params)
{
    auto dumpOption = ParseDumpOption(params);
    bool toFile = HasToFileParam(params);
    RemoveToFileParam(params);
    std::string ruleSetId = dumpOption.useEmptyId
                                ? ""
                                : (params.size() > PAGE_SCENE_RULE_SET_ID_PARAM_INDEX
                                          ? params[PAGE_SCENE_RULE_SET_ID_PARAM_INDEX]
                                          : DEFAULT_PAGE_SCENE_RULE_SET_ID);
    int32_t result = FAILED;
    for (int32_t index = 0; index < dumpOption.repeatCount; index++) {
        result = service->UnregisterPageSceneRules(ruleSetId);
        LOGI("[PageScene] call UnregisterPageSceneRules repeat=%{public}d/%{public}d, ruleSetId=%{public}s, "
             "result=%{public}d",
            index + 1, dumpOption.repeatCount, ruleSetId.c_str(), result);
    }
    if (toFile) {
        std::ostringstream resultJson;
        resultJson << "{\"command\":\"UnregisterPageSceneRules\",\"ruleSetId\":\"" << ruleSetId
                   << "\",\"result\":" << result << "}";
        WriteTextFile("[PageSceneUnregister]", "page_scene_unregister", resultJson.str());
    }
}

void UiSaService::HandleGetPageScene(sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (!EnsureConnected(service)) {
        LOGW("[PageScene] GetPageScene connect failed");
        return;
    }
    auto dumpOption = ParseDumpOption(params);
    bool toFile = HasToFileParam(params);
    RemoveToFileParam(params);
    std::string ruleJsonOrRuleSetId =
        dumpOption.useEmptyId
            ? ""
            : (params.size() > PAGE_SCENE_RULE_PARAM_INDEX ? params[PAGE_SCENE_RULE_PARAM_INDEX]
                                                            : ReadPageSceneRuleJson());
    PageSceneEventCallback eventCallback = nullptr;
    if (!dumpOption.useNullCallback) {
        eventCallback = [toFile](const std::string& data) {
            LOGI("[PageScene] get result length=%{public}zu summary=%{public}s", data.length(),
                BuildSearchEventSummary(data).c_str());
            if (toFile && !data.empty()) {
                WriteTextFile("[PageSceneGet]", "page_scene_get", data);
            }
        };
    }
    for (int32_t index = 0; index < dumpOption.repeatCount; index++) {
        int32_t result = service->GetPageScene(ruleJsonOrRuleSetId, eventCallback);
        LOGI("[PageScene] call GetPageScene repeat=%{public}d/%{public}d, result=%{public}d", index + 1,
            dumpOption.repeatCount, result);
    }
}

void UiSaService::HandleExeAppAIFunction(sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (params.size() >= EXE_APP_AI_FUNCTION_PARAMS) {
        std::string funcName = params[1];
        std::string paramsJson = params[2];
        int32_t nodeId = params.size() > EXE_APP_AI_FUNCTION_PARAMS ? std::atoi(params[3].c_str()) : -1;
        auto finishCallback = [](uint32_t result, const std::string& data) {
            std::map<uint32_t, std::string> resultMap = {
                { 0, "AI_CALL_SUCCESS" },
                { 1, "AI_CALLER_INVALID" },
                { 2, "AI_CALL_FUNCNAME_INVALID" },
                { 3, "AI_CALL_NODE_INVALID" },
                { 4, "AI_CALL_ENV_INVALID" },
                { 5, "AI_CALL_NODE_AMBIGUOUS" },
            };
            LOGI("[ExeAppAIFunction] finishCallback result=%{public}d(%{public}s), data=%{public}s", result,
                (resultMap.count(result) ? resultMap[result] : "").c_str(), data.c_str());
        };
        service->ExeAppAIFunction(funcName, paramsJson, nullptr, nodeId, finishCallback);
        LOGI("[ExeAppAIFunction] call ExeAppAIFunction funcName=%{public}s, params=%{public}s, nodeId=%{public}d",
            funcName.c_str(), paramsJson.c_str(), nodeId);
    }
}

void UiSaService::HandleGetWebViewCurrentLanguage(sptr<IUiContentService> service, std::vector<std::string> params)
{
    auto finishCallback = [](std::string data) {
        LOGI("[GetWebViewCurrentLanguage] currentLanguage = %{public}s", data.c_str());
    };
    service->GetWebViewCurrentLanguage(finishCallback);
    LOGI("[GetWebViewCurrentLanguage] call GetWebViewCurrentLanguage");
}

void UiSaService::HandleStartWebViewTranslate(sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (params.size() >= START_WEB_VIEW_TRANSLATE) {
        std::string data = params[1];
        auto finishCallback = [](int32_t code, std::string result) {
            LOGI("[StartWebViewTranslate] finishCallback code=%{public}d, result=%{public}s", code, result.c_str());
        };
        service->StartWebViewTranslate(data, finishCallback);
        LOGI("[StartWebViewTranslate] call StartWebViewTranslate data=%{public}s", data.c_str());
    }
}

void UiSaService::HandleGetPageTranslateText(sptr<IUiContentService> service, std::vector<std::string> params)
{
    std::string request = BuildPageTranslateRequest(params);
    auto callback = [](int32_t nodeId, const std::string& text, int64_t version) {
        LOGI("[GetPageTranslateText] nodeId=%{public}d, textLen=%{public}zu, text=%{public}s, version=%{public}" PRId64,
            nodeId, text.size(), text.substr(0, 200).c_str(), version);
    };
    auto result = service->GetPageTranslateText(request, callback);
    LOGI("[GetPageTranslateText] result=%{public}d, requestLen=%{public}zu, request=%{public}s",
        result, request.size(), request.substr(0, 200).c_str());
}

void UiSaService::HandleStartPageTranslate(sptr<IUiContentService> service, std::vector<std::string> params)
{
    std::string request = BuildPageTranslateRequest(params);
    auto callback = [](int32_t nodeId, const std::string& text, int64_t version) {
        LOGI("[StartPageTranslate] nodeId=%{public}d, textLen=%{public}zu, text=%{public}s, version=%{public}" PRId64,
            nodeId, text.size(), text.substr(0, 200).c_str(), version);
    };
    auto result = service->StartPageTranslate(request, callback);
    LOGI("[StartPageTranslate] result=%{public}d, requestLen=%{public}zu, request=%{public}s",
        result, request.size(), request.substr(0, 200).c_str());
}

void UiSaService::HandleEndPageTranslate(sptr<IUiContentService> service, std::vector<std::string> params)
{
    (void)params;
    auto result = service->EndPageTranslate();
    LOGI("[EndPageTranslate] result=%{public}d", result);
}

void UiSaService::HandleResetPageTranslate(sptr<IUiContentService> service, std::vector<std::string> params)
{
    int32_t nodeId = -1;
    if (params.size() >= PAGE_TRANSLATE_RESET_PARAMS) {
        nodeId = std::atoi(params[1].c_str());
    }
    auto result = service->ResetPageTranslate(nodeId);
    LOGI("[ResetPageTranslate] result=%{public}d, nodeId=%{public}d", result, nodeId);
}

void UiSaService::HandleSendPageTranslateResult(sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (params.size() >= PAGE_TRANSLATE_REQUEST_PARAMS) {
        std::string result = params[1];
        auto ret = service->SendPageTranslateResult(result);
        LOGI("[SendPageTranslateResult] result=%{public}d, resultLen=%{public}zu, result=%{public}s",
            ret, result.size(), result.substr(0, 200).c_str());
    }
}

void UiSaService::HandleGetCurrentAbilityLanguageInfo(sptr<IUiContentService> service, std::vector<std::string> params)
{
    (void)params;
    std::string language;
    std::string region;
    int32_t result = service->GetCurrentAbilityLanguageInfo(language, region);
    LOGI("[GetCurrentAbilityLanguageInfo] result=%{public}d, language=%{public}s, region=%{public}s",
        result, language.c_str(), region.c_str());
}

void UiSaService::HandleGetStateMgmtInfo(sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (params.size() >= GET_STATE_MGMT_INFO_PARAMS) {
        std::string componentName = params[1];
        std::string propertyName = params[2];
        std::string jsonPath = params[3];
        int32_t onlyVisible = std::atoi(params[4].c_str());
        auto finishCallback = [](std::vector<std::string> results) {
            LOGI("[GetStateMgmtInfo] finishCallback results.size=%{public}zu", results.size());
            for (const auto& result : results) {
                LOGI("[GetStateMgmtInfo] finishCallback result=%{public}s", result.c_str());
            }
        };
        service->GetStateMgmtInfo(componentName, propertyName, jsonPath, finishCallback, onlyVisible);
        LOGI("[GetStateMgmtInfo] call GetStateMgmtInfo componentName=%{public}s, propertyName=%{public}s, "
             "jsonPath=%{public}s, onlyVisible=%{public}d",
            componentName.c_str(), propertyName.c_str(), jsonPath.c_str(), onlyVisible);
    }
}
void UiSaService::HandleGetSpecifiedContentOffsets(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (params.size() >= GET_SPECIFIED_CONTENT_OFFSETS_PARAMS) {
        int32_t id = std::atoi(params[1].c_str());
        std::string content = UnescapeContent(params[2]);
        auto finishCallback = [](std::vector<std::pair<float, float>> offsets) {
            LOGI("[GetSpecifiedContentOffsets] offsets.size=%{public}zu", offsets.size());
            for (const auto& offset : offsets) {
                LOGI("[GetSpecifiedContentOffsets] offset=(%{public}f, %{public}f)", offset.first, offset.second);
            }
        };
        service->GetSpecifiedContentOffsets(id, content, finishCallback);
        LOGI("[GetSpecifiedContentOffsets] call GetSpecifiedContentOffsets id=%{public}d, content=%{public}s",
            id, content.c_str());
    }
}

static void AppendHighlightTargets(const std::string& targets, std::vector<std::string>& nodeIds)
{
    std::string item;
    std::istringstream targetStream(targets);
    while (std::getline(targetStream, item, ',')) {
        if (!item.empty()) {
            nodeIds.push_back(item);
        }
    }
}

static void ParseHighlightJsonParams(const std::string& payload, std::string& content,
    std::string& configs, std::vector<std::string>& nodeIds)
{
    auto json = InspectorJsonUtil::ParseJsonString(payload);
    if (!json || !json->IsObject()) {
        // Invalid JSON payload is not rejected here: SA is a forwarding layer,
        // the renderer-owned type=1 check (invalid highlight parameters) must
        // stay reachable.
        content.clear();
        return;
    }
    content = json->GetString("content");
    configs = json->GetString("configs");
    auto targets = json->GetValue("nodeIds");
    if (targets && targets->IsString()) {
        AppendHighlightTargets(targets->GetString(), nodeIds);
    }
}

void UiSaService::HandleHighlightSpecifiedContent(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (params.size() >= HIGHLIGHT_SPECIFIED_CONTENT_PARAMS) {
        int32_t id = std::atoi(params[1].c_str());
        std::string content = UnescapeContent(params[2]);
        std::vector<std::string> nodeIds;
        std::string configs;
        if (!content.empty() && content.front() == '{') {
            // JSON form (single token): {"content":"text","nodeIds":"1,2","configs":"..."}
            std::string parsedContent;
            ParseHighlightJsonParams(content, parsedContent, configs, nodeIds);
            content = std::move(parsedContent);
        } else if (params.size() >= HIGHLIGHT_SPECIFIED_CONTENT_PARAMS + 1) {
            // Optional third argument: comma-separated highlight targets. Numeric
            // items are DOM node ids resolved by WebPattern; anything else is used
            // as a raw XPath.
            AppendHighlightTargets(params[3], nodeIds);
        }
        // Empty content is not rejected here: SA is a forwarding layer, the
        // renderer-owned type=1 check (invalid highlight parameters) must stay
        // reachable, mirroring the nodeIds defaulting below.
        if (nodeIds.empty()) {
            nodeIds.push_back("/HTML[1]/BODY[1]");
        }
        service->HighlightSpecifiedContent(id, content, nodeIds, configs);
        LOGI("[HighlightSpecifiedContent] call HighlightSpecifiedContent id=%{public}d, content=%{public}s, "
            "targets=%{public}zu", id, content.c_str(), nodeIds.size());
    }
}

void UiSaService::HandleGetNavigationContent(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (params.size() >= GET_NAVIGATION_CONTENT_PARAMS) {
        errno = 0;
        char* endPtr = nullptr;
        float x = std::strtof(params[1].c_str(), &endPtr);
        if (endPtr == params[1].c_str() || errno == ERANGE) {
            LOGW("[GetNavigationContent] invalid x coordinate: %{public}s", params[1].c_str());
            return;
        }
        float y = std::strtof(params[2].c_str(), &endPtr);
        if (endPtr == params[2].c_str() || errno == ERANGE) {
            LOGW("[GetNavigationContent] invalid y coordinate: %{public}s", params[2].c_str());
            return;
        }
        std::string pattern = params[3];
        bool toFile = params.size() > GET_NAVIGATION_CONTENT_PARAMS && params.back() == "-tofile";
        auto navigationContentCallback = [toFile](const std::string& data) {
            LOGI("[GetNavigationContent] data = %{public}s", data.substr(0, 200).c_str());
            if (toFile) {
                auto filePath = ReserveUniqueFilePath("navigation_content");
                std::unique_ptr<std::ofstream> ostream = std::make_unique<std::ofstream>(filePath);
                CHECK_NULL_VOID(ostream);
                if (!ostream->is_open()) {
                    LOGW("[GetNavigationContent] filePath is invalid");
                    return;
                }
                ostream->write(data.c_str(), data.length());
                LOGI("[GetNavigationContent] result is saved to %{public}s", filePath.c_str());
            }
        };
        service->GetNavigationContentByPoint(x, y, pattern, navigationContentCallback);
        LOGI("[GetNavigationContent] call GetNavigationContentByPoint x=%{public}f, y=%{public}f, pattern=%{public}s",
            x, y, pattern.c_str());
    }
}

void UiSaService::HandleGetLazyForEachData(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (params.size() >= GET_LAZY_FOREACH_DATA_PARAMS) {
        errno = 0;
        char* endPtr = nullptr;
        float x = std::strtof(params[1].c_str(), &endPtr);
        if (endPtr == params[1].c_str() || errno == ERANGE || *endPtr != '\0') {
            LOGW("[GetLazyForEachData] invalid x coordinate: %{public}s", params[1].c_str());
            return;
        }
        float y = std::strtof(params[PARAM_TWO].c_str(), &endPtr);
        if (endPtr == params[PARAM_TWO].c_str() || errno == ERANGE || *endPtr != '\0') {
            LOGW("[GetLazyForEachData] invalid y coordinate: %{public}s", params[PARAM_TWO].c_str());
            return;
        }
        bool toFile = params.size() > GET_LAZY_FOREACH_DATA_PARAMS && params.back() == "-tofile";
        auto lazyForEachDataCallback = [toFile](const std::string& data) {
            LOGI("[GetLazyForEachData] data = %{public}s", data.substr(0, 200).c_str());
            if (toFile) {
                auto filePath = ReserveUniqueFilePath("lazy_foreach_data");
                std::unique_ptr<std::ofstream> ostream = std::make_unique<std::ofstream>(filePath);
                CHECK_NULL_VOID(ostream);
                if (!ostream->is_open()) {
                    LOGW("[GetLazyForEachData] filePath is invalid");
                    return;
                }
                ostream->write(data.c_str(), data.length());
                LOGI("[GetLazyForEachData] result is saved to %{public}s", filePath.c_str());
            }
        };
        service->GetLazyForEachDataByPoint(x, y, lazyForEachDataCallback);
        LOGI("[GetLazyForEachData] call GetLazyForEachDataByPoint x=%{public}f, y=%{public}f", x, y);
    }
}

void UiSaService::HandleGetNodesInRect(
    sptr<IUiContentService> service, std::vector<std::string> params)
{
    if (params.size() >= GET_NODES_IN_RECT_PARAMS) {
        errno = 0;
        char* endPtr = nullptr;
        float x1 = std::strtof(params[1].c_str(), &endPtr);
        if (endPtr == params[1].c_str() || errno == ERANGE || *endPtr != '\0') {
            LOGW("[GetNodesInRect] invalid x1 coordinate: %{public}s", params[1].c_str());
            return;
        }
        float y1 = std::strtof(params[PARAM_TWO].c_str(), &endPtr);
        if (endPtr == params[PARAM_TWO].c_str() || errno == ERANGE || *endPtr != '\0') {
            LOGW("[GetNodesInRect] invalid y1 coordinate: %{public}s", params[PARAM_TWO].c_str());
            return;
        }
        float x2 = std::strtof(params[PARAM_THREE].c_str(), &endPtr);
        if (endPtr == params[PARAM_THREE].c_str() || errno == ERANGE || *endPtr != '\0') {
            LOGW("[GetNodesInRect] invalid x2 coordinate: %{public}s", params[PARAM_THREE].c_str());
            return;
        }
        float y2 = std::strtof(params[PARAM_FOUR].c_str(), &endPtr);
        if (endPtr == params[PARAM_FOUR].c_str() || errno == ERANGE || *endPtr != '\0') {
            LOGW("[GetNodesInRect] invalid y2 coordinate: %{public}s", params[PARAM_FOUR].c_str());
            return;
        }
        bool toFile = params.size() > GET_NODES_IN_RECT_PARAMS && params.back() == "-tofile";
        auto nodesInRectCallback = [toFile](const std::string& data) {
            LOGI("[GetNodesInRect] data = %{public}s", data.substr(0, 200).c_str());
            if (toFile) {
                auto filePath = ReserveUniqueFilePath("nodes_in_rect");
                std::unique_ptr<std::ofstream> ostream = std::make_unique<std::ofstream>(filePath);
                CHECK_NULL_VOID(ostream);
                if (!ostream->is_open()) {
                    LOGW("[GetNodesInRect] filePath is invalid");
                    return;
                }
                ostream->write(data.c_str(), data.length());
                LOGI("[GetNodesInRect] result is saved to %{public}s", filePath.c_str());
            }
        };
        service->GetNodesInRect(x1, y1, x2, y2, nodesInRectCallback);
        LOGI("[GetNodesInRect] call GetNodesInRect x1=%{public}f, y1=%{public}f, x2=%{public}f, y2=%{public}f",
            x1, y1, x2, y2);
    }
}
} // namespace OHOS::Ace
