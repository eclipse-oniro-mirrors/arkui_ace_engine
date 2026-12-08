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

#include "core/components_ng/base/inspector_id_helper.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <iomanip>
#include <mutex>
#include <sstream>
#include <unordered_set>

#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {
namespace C = InspectorIdConstants;
namespace {
std::mutex g_scheduledUpdateAllMutex;
std::unordered_set<std::string> g_scheduledUpdateAllPending;
std::atomic<int32_t> g_scheduledUpdateAllFireCount { 0 };


std::string TryExtractTwoDigitAutoKey(const std::string& suffix)
{
    if (suffix.length() < C::MIN_SUFFIX_LENGTH_FOR_KEY_SIZE_T ||
        suffix.length() <= C::UNDERSCORE_OFFSET_2_SIZE_T ||
        suffix[C::UNDERSCORE_OFFSET_1_SIZE_T] != '_' ||
        suffix[C::UNDERSCORE_OFFSET_2_SIZE_T] != '_') {
        return "";
    }
    std::string twoDigitKey = suffix.substr(0, C::INSPECTOR_KEY_LENGTH);
    if (twoDigitKey.length() != static_cast<size_t>(C::INSPECTOR_KEY_LENGTH) ||
        twoDigitKey[C::UNDERSCORE_OFFSET_1] < '0' || twoDigitKey[C::UNDERSCORE_OFFSET_1] > '9' ||
        twoDigitKey[C::UNDERSCORE_OFFSET_2] < '0' || twoDigitKey[C::UNDERSCORE_OFFSET_2] > '9') {
        return "";
    }
    return twoDigitKey;
}

// After Navigation marker: skip "__" glue, or return "NN" ordinal digits.
bool AdvanceAfterNavMarker(const std::string& inspectorId, size_t i, size_t& nextPos, std::string& ordinalOut)
{
    if (i + C::INDEX_PLUS_ONE < inspectorId.size() && inspectorId[i] == '_' &&
        inspectorId[i + C::INDEX_PLUS_ONE] == '_') {
        nextPos = i + C::INDEX_PLUS_TWO;
        return false;
    }
    if (i + C::INDEX_PLUS_THREE < inspectorId.size() &&
        std::isdigit(static_cast<unsigned char>(inspectorId[i])) &&
        std::isdigit(static_cast<unsigned char>(inspectorId[i + C::INDEX_PLUS_ONE])) &&
        inspectorId[i + C::INDEX_PLUS_TWO] == '_' &&
        inspectorId[i + C::INDEX_PLUS_THREE] == '_') {
        ordinalOut = inspectorId.substr(i, static_cast<size_t>(C::INSPECTOR_KEY_LENGTH));
        return true;
    }
    nextPos = i + C::INDEX_PLUS_ONE;
    return false;
}

std::string ScanNavOrdinal(const std::string& inspectorId, const char* marker, size_t markerLen)
{
    size_t pos = 0;
    while ((pos = inspectorId.find(marker, pos)) != std::string::npos) {
        size_t i = pos + markerLen;
        std::string ordinal;
        size_t nextPos = i;
        if (AdvanceAfterNavMarker(inspectorId, i, nextPos, ordinal)) {
            return ordinal;
        }
        pos = nextPos;
    }
    return "";
}
} // namespace

RefPtr<FrameNode> InspectorIdHelper::GetOutermostFrameAncestor(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_RETURN(node, nullptr);
    RefPtr<FrameNode> outermost = node;
    RefPtr<UINode> uiParent = node->GetParent();
    while (uiParent) {
        auto parentFrame = AceType::DynamicCast<FrameNode>(uiParent);
        if (parentFrame) {
            outermost = parentFrame;
        }
        uiParent = uiParent->GetParent();
    }
    return outermost;
}

std::string InspectorIdHelper::ExtractKeyFromInspectorId(
    const RefPtr<FrameNode>& host, const std::string& inspectorPrefix, const std::string& numberedPrefix)
{
    CHECK_NULL_RETURN(host, "");
    auto parentInspector = host->GetInspectorIdValue("");
    if (!parentInspector.empty()) {
        if (parentInspector.find(inspectorPrefix) == 0) {
            return parentInspector.substr(inspectorPrefix.length());
        }
        return parentInspector;
    }
    auto currentId = host->GetInspectorId();
    if (!currentId.has_value() || currentId.value().empty()) {
        return "";
    }
    std::string inspectorId = currentId.value();
    if (inspectorId == inspectorPrefix) {
        return "";
    }
    if (inspectorId.find(numberedPrefix) == 0 &&
        inspectorId.length() > numberedPrefix.length() + C::INSPECTOR_KEY_LENGTH) {
        std::string autoKey = TryExtractTwoDigitAutoKey(inspectorId.substr(numberedPrefix.length()));
        if (!autoKey.empty()) {
            return autoKey;
        }
    }
    if (inspectorId.find(inspectorPrefix) == 0) {
        return inspectorId.substr(inspectorPrefix.length());
    }
    return inspectorId;
}

std::string InspectorIdHelper::ResolveNavigationInspectorIdentitySegment(const RefPtr<FrameNode>& navigationHost)
{
    return ExtractKeyFromInspectorId(navigationHost, "__NavigationField__", "__NavigationField");
}

std::string InspectorIdHelper::ExtractNavigationNumericOrdinalFromInspectorId(const std::string& inspectorId)
{
    if (inspectorId.empty()) {
        return "";
    }
    constexpr const char kNav[] = "__NavigationField";
    constexpr size_t kNavLen = 17; // strlen("__NavigationField")
    std::string found = ScanNavOrdinal(inspectorId, kNav, kNavLen);
    if (!found.empty()) {
        return found;
    }
    constexpr const char kNavLegacy[] = "__Navigation";
    constexpr size_t kNavLegacyLen = 12;
    return ScanNavOrdinal(inspectorId, kNavLegacy, kNavLegacyLen);
}

bool InspectorIdHelper::UpdateMainNodeInspectorId(const RefPtr<FrameNode>& host, const std::string& inspectorPrefix)
{
    CHECK_NULL_RETURN(host, false);
    auto currentId = host->GetInspectorIdValue("");
    if (currentId.empty()) {
        return false;
    }
    // Already prefixed (including exact prefix-only id); do not wrap again.
    if (currentId.find(inspectorPrefix) == 0) {
        return false;
    }
    host->UpdateInspectorId(inspectorPrefix + currentId);
    return true;
}

bool InspectorIdHelper::IsAutoManagedInspectorId(const std::string& inspectorId, const std::string& inspectorPrefix,
    const std::string& numberedPrefix)
{
    if (inspectorId.empty() || inspectorId == inspectorPrefix) {
        return true;
    }
    const size_t expectLen = numberedPrefix.length() + C::ORDINAL_FOUR_CHAR_LEN;
    if (inspectorId.size() != expectLen || inspectorId.rfind(numberedPrefix, 0) != 0) {
        return false;
    }
    std::string suffix = inspectorId.substr(numberedPrefix.length());
    return std::isdigit(static_cast<unsigned char>(suffix[C::UNDERSCORE_OFFSET_1])) &&
           std::isdigit(static_cast<unsigned char>(suffix[C::UNDERSCORE_OFFSET_2])) &&
           suffix[C::UNDERSCORE_OFFSET_1_SIZE_T] == '_' &&
           suffix[C::UNDERSCORE_OFFSET_2_SIZE_T] == '_';
}

void InspectorIdHelper::CollectComponentNodes(
    const RefPtr<UINode>& node, const std::string& tag, std::vector<RefPtr<FrameNode>>& collectedNodes)
{
    CHECK_NULL_VOID(node);
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    if (frameNode && frameNode->GetTag() == tag) {
        // Only auto-number hosts still without inspector id. Hosts that already carry
        // user id/key are updated in OnModifyDone; collecting them here would overwrite.
        auto parentInspector = frameNode->GetInspectorIdValue("");
        if (parentInspector.empty()) {
            collectedNodes.push_back(frameNode);
        }
    }
    auto children = node->GetChildren();
    for (const auto& child : children) {
        CollectComponentNodes(child, tag, collectedNodes);
    }
}

void InspectorIdHelper::CollectComponentNodesForAutoNumbering(const RefPtr<UINode>& node, const std::string& tag,
    const std::string& inspectorPrefix, const std::string& numberedPrefix,
    std::vector<RefPtr<FrameNode>>& collectedNodes)
{
    CHECK_NULL_VOID(node);
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    if (frameNode && frameNode->GetTag() == tag) {
        auto id = frameNode->GetInspectorIdValue("");
        if (IsAutoManagedInspectorId(id, inspectorPrefix, numberedPrefix)) {
            collectedNodes.push_back(frameNode);
        }
    }
    for (const auto& child : node->GetChildren()) {
        CollectComponentNodesForAutoNumbering(child, tag, inspectorPrefix, numberedPrefix, collectedNodes);
    }
}

void InspectorIdHelper::CollectAllFrameNodesWithTag(
    const RefPtr<UINode>& node, const std::string& tag, std::vector<RefPtr<FrameNode>>& collectedNodes)
{
    CHECK_NULL_VOID(node);
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    if (frameNode && frameNode->GetTag() == tag) {
        collectedNodes.push_back(frameNode);
    }
    auto children = node->GetChildren();
    for (const auto& child : children) {
        CollectAllFrameNodesWithTag(child, tag, collectedNodes);
    }
}

std::string InspectorIdHelper::GenerateNumberedInspectorId(int32_t index, const std::string& numberedPrefix)
{
    // Two-digit ordinal only; out of range yields empty (callers skip).
    if (index < InspectorIdConstants::MIN_TWO_DIGIT_ORDINAL_INDEX ||
        index > InspectorIdConstants::MAX_TWO_DIGIT_ORDINAL_INDEX) {
        return "";
    }
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(InspectorIdConstants::EXPECTED_FORMAT_LENGTH) << index;
    return numberedPrefix + oss.str() + "__";
}

bool InspectorIdHelper::ProcessNumberedPrefix(const std::string& inspectorId, const std::string& numberedPrefix,
    const std::string& prefix, std::function<void(const std::string&)> updateCallback)
{
    if (inspectorId.find(numberedPrefix) != 0) {
        return false;
    }
    if (inspectorId == prefix) {
        updateCallback("");
        return true;
    }
    if (inspectorId.length() > numberedPrefix.length() + InspectorIdConstants::INSPECTOR_KEY_LENGTH) {
        std::string suffix = inspectorId.substr(numberedPrefix.length());
        if (suffix.length() >= InspectorIdConstants::MIN_SUFFIX_LENGTH_FOR_KEY_SIZE_T &&
            suffix.length() > InspectorIdConstants::UNDERSCORE_OFFSET_2_SIZE_T &&
            suffix[InspectorIdConstants::UNDERSCORE_OFFSET_1_SIZE_T] == '_' &&
            suffix[InspectorIdConstants::UNDERSCORE_OFFSET_2_SIZE_T] == '_') {
            std::string key = suffix.substr(0, InspectorIdConstants::INSPECTOR_KEY_LENGTH);
            if (key.length() == InspectorIdConstants::INSPECTOR_KEY_LENGTH && key[0] >= '0' && key[0] <= '9' &&
                key[1] >= '0' && key[1] <= '9') {
                updateCallback(key);
                return true;
            }
        }
    }
    if (inspectorId.find(prefix) == 0) {
        std::string key = inspectorId.substr(prefix.length());
        updateCallback(key);
        return true;
    }
    return false;
}

bool InspectorIdHelper::TryExtractOrdinalFourCharPrefix(const std::string& key, std::string& outOrd4)
{
    if (key.size() < C::ORDINAL_FOUR_CHAR_LEN) {
        return false;
    }
    if (key[C::UNDERSCORE_OFFSET_1] < '0' || key[C::UNDERSCORE_OFFSET_1] > '9' ||
        key[C::UNDERSCORE_OFFSET_2] < '0' || key[C::UNDERSCORE_OFFSET_2] > '9') {
        return false;
    }
    if (key[C::UNDERSCORE_OFFSET_1_SIZE_T] != '_' || key[C::UNDERSCORE_OFFSET_2_SIZE_T] != '_') {
        return false;
    }
    outOrd4 = key.substr(0, C::ORDINAL_FOUR_CHAR_LEN);
    return true;
}

std::pair<std::string, std::string> InspectorIdHelper::SplitOrdinalAndUserKey(const std::string& key)
{
    if (key.empty()) {
        return {{}, {}};
    }
    std::string ord4;
    if (TryExtractOrdinalFourCharPrefix(key, ord4)) {
        if (key.size() == C::ORDINAL_FOUR_CHAR_LEN) {
            return {ord4, {}};
        }
        return {ord4, key.substr(C::ORDINAL_FOUR_CHAR_LEN)};
    }
    if (IsAutoNumberKey(key)) {
        return {key, {}};
    }
    if (key.length() == static_cast<size_t>(C::INSPECTOR_KEY_LENGTH) &&
        std::isdigit(static_cast<unsigned char>(key[C::UNDERSCORE_OFFSET_1])) &&
        std::isdigit(static_cast<unsigned char>(key[C::UNDERSCORE_OFFSET_2]))) {
        return {key + "__", {}};
    }
    return {{}, key};
}

std::string InspectorIdHelper::FormatInspectorUserIdentityTail(const std::string& userKey)
{
    // Keep raw user id/key. Host ids use inspectorPrefix + userKey (no trailing "__");
    // child Compose must match createTestProjects keys like __XxxField__Content__myId.
    return userKey;
}

std::string InspectorIdHelper::ComposeInspectorNodeId(const std::string& structuralBase, const std::string& roleSuffix,
    const std::string& callbackKey)
{
    auto parts = SplitOrdinalAndUserKey(callbackKey);
    std::string mid = structuralBase + roleSuffix;
    const std::string& user = parts.second;
    if (user.empty()) {
        return mid;
    }
    return mid + FormatInspectorUserIdentityTail(user);
}

std::string InspectorIdHelper::BuildComponentBasePrefixFromKey(const std::string& inspectorPrefix,
    const std::string& numberedPrefix, const std::string& key)
{
    auto parts = SplitOrdinalAndUserKey(key);
    const std::string& ord = parts.first;
    if (ord.empty()) {
        return inspectorPrefix;
    }
    return numberedPrefix + ord;
}

void InspectorIdHelper::ApplyStandardPatternHostInspectorUpdate(const RefPtr<FrameNode>& host,
    const std::string& inspectorPrefix, const std::string& numberedPrefix,
    const std::function<void(const std::string&)>& updateChildNodesInspectorId,
    bool extractParentInspectorKey)
{
    CHECK_NULL_VOID(host);
    auto currentId = host->GetInspectorIdValue("");
    if (currentId.empty()) {
        updateChildNodesInspectorId("");
        return;
    }
    // Already auto-numbered / exact prefix: refresh children only (idempotent on OnModifyDone).
    if (ProcessNumberedPrefix(currentId, numberedPrefix, inspectorPrefix, updateChildNodesInspectorId)) {
        return;
    }
    if (currentId.rfind(inspectorPrefix, 0) == 0) {
        updateChildNodesInspectorId(currentId.substr(inspectorPrefix.length()));
        return;
    }
    // Raw user id/key: keep host id unchanged; Field prefix applies to children only.
    std::string childKey = extractParentInspectorKey
                               ? ExtractKeyFromInspectorId(host, inspectorPrefix, numberedPrefix)
                               : currentId;
    updateChildNodesInspectorId(childKey);
}

void InspectorIdHelper::ScheduleUpdateAllInspectorIdsOnBuildFinish(const RefPtr<FrameNode>& host,
    const std::string& scheduleToken, std::function<void(const RefPtr<FrameNode>&)> updateAll)
{
    CHECK_NULL_VOID(host);
    CHECK_NULL_VOID(updateAll);
    if (scheduleToken.empty()) {
        return;
    }
    auto context = host->GetContext();
    CHECK_NULL_VOID(context);
    // Dedup by pipeline+token for this build cycle. Do not freeze GetRootNode(host) here:
    // OnModifyDone may run before the host is fully parented, which would make each instance
    // see only itself (size==1 -> "__XxxField__") and skip multi-instance Field01/02/03.
    const std::string pendingKey =
        std::to_string(reinterpret_cast<uintptr_t>(context)) + "|" + scheduleToken;
    {
        std::lock_guard<std::mutex> lock(g_scheduledUpdateAllMutex);
        if (!g_scheduledUpdateAllPending.insert(pendingKey).second) {
            return;
        }
    }
    context->AddBuildFinishCallBack(
        [pendingKey, hostWeak = WeakPtr<FrameNode>(host), updateAll = std::move(updateAll)]() mutable {
            {
                std::lock_guard<std::mutex> lock(g_scheduledUpdateAllMutex);
                g_scheduledUpdateAllPending.erase(pendingKey);
            }
            g_scheduledUpdateAllFireCount.fetch_add(1);
            auto hostNode = hostWeak.Upgrade();
            if (!hostNode) {
                return;
            }
            auto root = GetOutermostFrameAncestor(hostNode);
            if (!root) {
                root = GetRootNode(hostNode);
            }
            if (root) {
                updateAll(root);
            }
        });
}

int32_t InspectorIdHelper::GetAndResetScheduledUpdateAllFireCount()
{
    return g_scheduledUpdateAllFireCount.exchange(0);
}

bool InspectorIdHelper::IsAutoNumberKey(const std::string& key)
{
    if (key.length() <= InspectorIdConstants::UNDERSCORE_OFFSET_2) {
        return false;
    }
    if (key.size() < InspectorIdConstants::EXPECTED_FORMAT_LENGTH + InspectorIdConstants::UNDERSCORE_OFFSET_2) {
        return false;
    }
    if (key[key.size() - InspectorIdConstants::UNDERSCORE_OFFSET_2 - 1] != '_' ||
        key[key.size() - InspectorIdConstants::UNDERSCORE_OFFSET_1 - 1] != '_') {
        return false;
    }
    return std::all_of(key.begin(), key.end() - InspectorIdConstants::UNDERSCORE_OFFSET_2 - 1,
        [](unsigned char ch) { return std::isdigit(ch); });
}

std::string InspectorIdHelper::NormalizeInspectorKey(const std::string& key)
{
    if (key.empty() || IsAutoNumberKey(key)) {
        return key;
    }
    if (key.length() == InspectorIdConstants::EXPECTED_FORMAT_LENGTH &&
        std::all_of(key.begin(), key.end(), [](unsigned char ch) { return std::isdigit(ch); })) {
        return key + "__";
    }
    return key;
}

std::string InspectorIdHelper::ExtractKeyFromInspectorIdValue(
    const std::string& inspectorId, const std::string& inspectorPrefix, const std::string& numberedPrefix)
{
    if (inspectorId.empty()) {
        return "";
    }
    if (inspectorId.rfind(inspectorPrefix, 0) == 0) {
        return inspectorId.substr(inspectorPrefix.length());
    }
    if (inspectorId.rfind(numberedPrefix, 0) == 0 &&
        inspectorId.length() > numberedPrefix.length() + InspectorIdConstants::EXPECTED_FORMAT_LENGTH) {
        std::string suffix = inspectorId.substr(numberedPrefix.length());
        size_t digits = 0;
        while (digits < suffix.size() && std::isdigit(static_cast<unsigned char>(suffix[digits]))) {
            ++digits;
        }
        if (digits == InspectorIdConstants::EXPECTED_FORMAT_LENGTH &&
            suffix.size() >= digits + InspectorIdConstants::UNDERSCORE_OFFSET_2 + 1 && suffix[digits] == '_' &&
            suffix[digits + 1] == '_') {
            return suffix.substr(0, digits + InspectorIdConstants::UNDERSCORE_OFFSET_2 + 1);
        }
    }
    return inspectorId;
}

std::string InspectorIdHelper::ExtractKeyFromInspectorIdValue(
    const RefPtr<FrameNode>& host, const std::string& inspectorPrefix, const std::string& numberedPrefix)
{
    CHECK_NULL_RETURN(host, "");
    std::string inspectorId = host->GetInspectorIdValue("");
    return ExtractKeyFromInspectorIdValue(inspectorId, inspectorPrefix, numberedPrefix);
}

std::string InspectorIdHelper::ExtractKeyFromInspectorIdValue(
    FrameNode* host, const std::string& inspectorPrefix, const std::string& numberedPrefix)
{
    CHECK_NULL_RETURN(host, "");
    std::string inspectorId = host->GetInspectorIdValue("");
    return ExtractKeyFromInspectorIdValue(inspectorId, inspectorPrefix, numberedPrefix);
}

std::string InspectorIdHelper::BuildInspectorIdWithSuffix(const std::string& key, const std::string& inspectorPrefix,
    const std::string& numberedPrefix, const std::string& suffix)
{
    if (key.empty()) {
        return inspectorPrefix + suffix;
    }
    if (IsAutoNumberKey(key)) {
        return numberedPrefix + key + suffix;
    }
    return inspectorPrefix + suffix + key;
}

std::string InspectorIdHelper::GetInspectorKeyOrNodeId(
    const RefPtr<FrameNode>& node, const std::string& fallbackTag)
{
    CHECK_NULL_RETURN(node, "");
    auto inspector = node->GetInspectorIdValue("");
    if (!inspector.empty()) {
        return inspector;
    }
    std::string tag = fallbackTag.empty() ? node->GetTag() : fallbackTag;
    return tag + std::to_string(node->GetId());
}

std::string InspectorIdHelper::GetInspectorKeyOrNumericNodeId(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_RETURN(node, "");
    auto inspector = node->GetInspectorIdValue("");
    if (!inspector.empty()) {
        return inspector;
    }
    return std::to_string(node->GetId());
}

bool InspectorIdHelper::UpdateInspectorIdIfEmptyWithSuffix(const RefPtr<FrameNode>& node,
    const std::string& inspectorPrefix, const std::string& numberedPrefix, const std::string& suffix,
    const std::string& key)
{
    CHECK_NULL_RETURN(node, false);
    if (!node->GetInspectorIdValue("").empty()) {
        return false;
    }
    auto finalId = IsAutoNumberKey(key) ? inspectorPrefix + suffix + key
                                        : BuildInspectorIdWithSuffix(key, inspectorPrefix, numberedPrefix, suffix);
    node->UpdateInspectorId(finalId);
    return true;
}

bool InspectorIdHelper::UpdateInspectorIdWithSuffixIfChanged(const RefPtr<FrameNode>& node,
    const std::string& inspectorPrefix, const std::string& numberedPrefix, const std::string& suffix,
    const std::string& key)
{
    CHECK_NULL_RETURN(node, false);
    if (key.empty()) {
        return false;
    }
    auto finalId = IsAutoNumberKey(key) ? inspectorPrefix + suffix + key
                                        : BuildInspectorIdWithSuffix(key, inspectorPrefix, numberedPrefix, suffix);
    if (node->GetInspectorIdValue("") == finalId) {
        return false;
    }
    node->UpdateInspectorId(finalId);
    return true;
}

} // namespace OHOS::Ace::NG
