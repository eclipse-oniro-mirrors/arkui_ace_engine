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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_INSPECTOR_ID_HELPER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_INSPECTOR_ID_HELPER_H

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <functional>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "base/utils/macros.h"
#include "base/utils/utils.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"

namespace OHOS::Ace::NG {

// Constants for Inspector ID management
namespace InspectorIdConstants {
constexpr int32_t INSPECTOR_KEY_LENGTH = 2;
constexpr int32_t MIN_SUFFIX_LENGTH_FOR_KEY = 4;
constexpr int32_t UNDERSCORE_OFFSET_1 = 0;
constexpr int32_t UNDERSCORE_OFFSET_2 = 1;
constexpr int32_t EXPECTED_FORMAT_LENGTH = 2;
// Two-digit ordinal range for GenerateNumberedInspectorId (01..99).
constexpr int32_t MIN_TWO_DIGIT_ORDINAL_INDEX = 1;
constexpr int32_t MAX_TWO_DIGIT_ORDINAL_INDEX = 99;
constexpr int32_t BUFFER_SIZE = 32;
constexpr size_t MIN_SUFFIX_LENGTH_FOR_KEY_SIZE_T = 3;
constexpr size_t UNDERSCORE_OFFSET_1_SIZE_T = 2;
constexpr size_t UNDERSCORE_OFFSET_2_SIZE_T = 3;
// "NN__" ordinal prefix: two digits + double underscore
constexpr size_t ORDINAL_FOUR_CHAR_LEN = 4;
constexpr size_t INDEX_PLUS_ONE = 1;
constexpr size_t INDEX_PLUS_TWO = 2;
constexpr size_t INDEX_PLUS_THREE = 3;
} // namespace InspectorIdConstants

/**
 * Helper class for managing Inspector IDs across different components.
 * This class provides common functionality for Inspector ID generation,
 * extraction, and management to reduce code duplication.
 *
 * ACE_FORCE_EXPORT: component SOs (e.g. libarkui_counter, -z defs) resolve these
 * symbols from libace_compatible; default visibility keeps them as dynamic exports
 * under ThinLTO (avoid local internalization / GC of unused Helper APIs).
 */
class ACE_FORCE_EXPORT InspectorIdHelper {
public:
    /** [Do not change]
     * Get the root node by traversing up the parent chain.
     * @param node The starting node
     * @return The root node, or the node itself if no parent exists
     */
    static inline RefPtr<FrameNode> GetRootNode(const RefPtr<FrameNode>& node)
    {
        CHECK_NULL_RETURN(node, nullptr);
        RefPtr<FrameNode> current = node;
        while (true) {
            auto parent = current->GetParent();
            if (!parent) {
                return current;
            }
            auto parentFrame = AceType::DynamicCast<FrameNode>(parent);
            if (!parentFrame) {
                return current;
            }
            current = parentFrame;
        }
    }

    /**
     * Walk up the UI node parent chain (including non-Frame parents) and return the outermost FrameNode ancestor.
     * Unlike GetRootNode(), this does not stop when the immediate parent is not a FrameNode; use this when counting
     * sibling components (e.g. multiple Navigation under a common Column) that sit above a broken FrameNode chain.
     */
    static RefPtr<FrameNode> GetOutermostFrameAncestor(const RefPtr<FrameNode>& node);

    /** True if ancestor appears when walking UI parents from node upward (includes node == ancestor). */
    static inline bool IsUiNodeUnderAncestor(const RefPtr<UINode>& node, const RefPtr<UINode>& ancestor)
    {
        CHECK_NULL_RETURN(node, false);
        CHECK_NULL_RETURN(ancestor, false);
        RefPtr<UINode> cur = node;
        while (cur) {
            if (cur == ancestor) {
                return true;
            }
            cur = cur->GetParent();
        }
        return false;
    }

    /** [Do not change]
     * Extract the key from an Inspector ID.
     * @param host The frame node containing the Inspector ID
     * @param inspectorPrefix The prefix for this component (e.g., "__Counter__")
     * @param numberedPrefix The numbered prefix (e.g., "__Counter")
     * @return The extracted key, or empty string if not found
     */
    static std::string ExtractKeyFromInspectorId(
        const RefPtr<FrameNode>& host, const std::string& inspectorPrefix, const std::string& numberedPrefix);

    /**
     * Navigation host identity segment for orchestration (menu row + subtree): delegates to ExtractKeyFromInspectorId
     * with "__Navigation__" / "__Navigation".
     *
     * ArkTS `.id()` / `.key()` both update UINode InspectorId natively; whichever attribute is applied last wins.
     * ViewAbstract::GetKey(FrameNode*) returns InspectorIdValue — same backing field as component id for inspector.
     */
    static std::string ResolveNavigationInspectorIdentitySegment(const RefPtr<FrameNode>& navigationHost);

    /**
     * Parse the two-digit ordinal from a Navigation host inspector id (e.g. "__Navigation01__" -> "01").
     * Used when ExtractKeyFromInspectorId / ResolveNavigationInspectorIdentitySegment return empty because
     * GetInspectorIdValue (parent chain) was inspected first.
     */
    static std::string ExtractNavigationNumericOrdinalFromInspectorId(const std::string& inspectorId);

    /** [Do not change]
     * Update the main node's Inspector ID based on parent or current Inspector ID.
     * @param host The frame node to update
     * @param inspectorPrefix The prefix for this component (e.g., "__Counter__")
     * @return true if the Inspector ID was updated, false otherwise
     */
    static bool UpdateMainNodeInspectorId(const RefPtr<FrameNode>& host, const std::string& inspectorPrefix);

    /** [Do not change]
     * Collect nodes of a specific tag type that don't have a parent Inspector ID.
     * @param node The root node to start searching from
     * @param tag The tag to match (e.g., V2::COUNTER_ETS_TAG)
     * @param collectedNodes Output vector to store collected nodes
     */
    static void CollectComponentNodes(
        const RefPtr<UINode>& node, const std::string& tag, std::vector<RefPtr<FrameNode>>& collectedNodes);

    /**
     * Collect tag hosts that still need auto-numbering: empty id, exact inspectorPrefix, or
     * numberedPrefix+NN__ . User-keyed ids (inspectorPrefix+userKey) are skipped so BuildFinish
     * can renumber when a sibling Counter is added later without overwriting .id()/.key().
     */
    static void CollectComponentNodesForAutoNumbering(const RefPtr<UINode>& node, const std::string& tag,
        const std::string& inspectorPrefix, const std::string& numberedPrefix,
        std::vector<RefPtr<FrameNode>>& collectedNodes);

    /**
     * True for empty, exact inspectorPrefix, or numberedPrefix+NN__ host ids.
     */
    static bool IsAutoManagedInspectorId(const std::string& inspectorId, const std::string& inspectorPrefix,
        const std::string& numberedPrefix);

    /**
     * Collect all frame nodes with the given tag under the subtree (no filtering).
     * Use when multiple instances must all be numbered even if parent InspectorIdValue is non-empty
     * (CollectComponentNodes would skip those nodes). Navigation multi-instance uses this.
     */
    static void CollectAllFrameNodesWithTag(
        const RefPtr<UINode>& node, const std::string& tag, std::vector<RefPtr<FrameNode>>& collectedNodes);

    /** [Do not change]
     * Generate a numbered Inspector ID for a component at a specific index.
     * @param index The index (1-based)
     * @param numberedPrefix The numbered prefix (e.g., "__Counter")
     * @return The generated Inspector ID, or empty string on error
     */
    static std::string GenerateNumberedInspectorId(int32_t index, const std::string& numberedPrefix);

    /** [Do not change]
     * Update all Inspector IDs for components of a specific type.
     * @param rootNode The root node to start searching from
     * @param tag The tag to match (e.g., V2::COUNTER_ETS_TAG)
     * @param inspectorPrefix The prefix for this component (e.g., "__Counter__")
     * @param numberedPrefix The numbered prefix (e.g., "__Counter")
     * @param updateChildNodesCallback Callback function to update child nodes for each component
     */
    template<typename PatternType>
    static void UpdateAllComponentInspectorIds(const RefPtr<FrameNode>& rootNode, const std::string& tag,
        const std::string& inspectorPrefix, const std::string& numberedPrefix,
        std::function<void(RefPtr<PatternType>, const std::string&)> updateChildNodesCallback)
    {
        UpdateAllComponentInspectorIdsInternal<PatternType>(rootNode, tag, inspectorPrefix, numberedPrefix,
            updateChildNodesCallback, false);
    }

    /**
     * Same as UpdateAllComponentInspectorIds but uses CollectAllFrameNodesWithTag instead of
     * CollectComponentNodes. Required for Navigation: multiple Navigation hosts under a page that
     * already has an inspector chain would otherwise be missed and stay __Navigation__ without NN.
     */
    template<typename PatternType>
    static void UpdateAllComponentInspectorIdsUnfiltered(const RefPtr<FrameNode>& rootNode, const std::string& tag,
        const std::string& inspectorPrefix, const std::string& numberedPrefix,
        std::function<void(RefPtr<PatternType>, const std::string&)> updateChildNodesCallback)
    {
        UpdateAllComponentInspectorIdsInternal<PatternType>(rootNode, tag, inspectorPrefix, numberedPrefix,
            updateChildNodesCallback, true);
    }

    /** [Do not change]
     * Process numbered prefix in Inspector ID and call update callback with extracted key.
     * This is a common function used by multiple components to handle numbered Inspector IDs.
     * @param inspectorId The Inspector ID to process
     * @param numberedPrefix The numbered prefix (e.g., "__Counter")
     * @param prefix The full prefix (e.g., "__Counter__")
     * @param updateCallback Callback function to call with the extracted key (empty string if no key)
     * @return true if the Inspector ID was processed, false otherwise
     */
    static bool ProcessNumberedPrefix(const std::string& inspectorId, const std::string& numberedPrefix,
        const std::string& prefix, std::function<void(const std::string&)> updateCallback);

    /**
     * Split callback key into (ordinal segment, user identity segment). User segment is appended at the end of
     * composed node ids (after role suffixes); ordinal stays in numbered host prefix only.
     */
    static bool TryExtractOrdinalFourCharPrefix(const std::string& key, std::string& outOrd4);

    static std::pair<std::string, std::string> SplitOrdinalAndUserKey(const std::string& key);

    static std::string FormatInspectorUserIdentityTail(const std::string& userKey);

    /**
     * structuralBase from BuildComponentBasePrefixFromKey; roleSuffix e.g. "Content__".
     * Appends user/key identity after role segments when callbackKey carries a non-ordinal tail.
     */
    static std::string ComposeInspectorNodeId(const std::string& structuralBase, const std::string& roleSuffix,
        const std::string& callbackKey);

    /**
     * Structural base only (ordinal / auto-number); user-defined id/key is not embedded here — use
     * ComposeInspectorNodeId(..., callbackKey) for full child ids.
     */
    static std::string BuildComponentBasePrefixFromKey(const std::string& inspectorPrefix,
        const std::string& numberedPrefix, const std::string& key);

    /**
     * Standard host inspector update for components: parent chain, empty, ProcessNumberedPrefix, or raw suffix.
     * @param updateChildNodesInspectorId Called with the key segment used for child IDs
     * @param extractParentInspectorKey If false (default), parent chain value is appended to host ID as-is.
     *        If true, uses ExtractKeyFromInspectorId(host, inspectorPrefix, numberedPrefix) for both host ID
     *        and child callback (needed when parent may already carry component prefix, e.g. Navigation).
     */
    static void ApplyStandardPatternHostInspectorUpdate(const RefPtr<FrameNode>& host,
        const std::string& inspectorPrefix, const std::string& numberedPrefix,
        const std::function<void(const std::string&)>& updateChildNodesInspectorId,
        bool extractParentInspectorKey = false);

    /**
     * Dedup UpdateAll* on BuildFinish: one callback per (pipeline, scheduleToken)
     * within the current build cycle. Collect root is resolved at fire time via
     * GetOutermostFrameAncestor (not frozen at schedule time). Per-instance work
     * (e.g. InitEvent) must stay on a separate AddBuildFinishCallBack.
     */
    static void ScheduleUpdateAllInspectorIdsOnBuildFinish(const RefPtr<FrameNode>& host,
        const std::string& scheduleToken, std::function<void(const RefPtr<FrameNode>&)> updateAll);

    /** Test/diag: times scheduled UpdateAll callbacks actually ran since last reset. */
    static int32_t GetAndResetScheduledUpdateAllFireCount();

    /**
     * Determine whether the given key represents an auto-generated number key (e.g., "01__").
     * A valid auto number key must end with "__" and contain only digits before the suffix.
     */
    static bool IsAutoNumberKey(const std::string& key);

    /**
     * Normalize inspector key:
     * - keep empty or already auto-numbered key as-is
     * - if key is pure two-digit number, append "__" to match auto-number format
     */
    static std::string NormalizeInspectorKey(const std::string& key);

    /**
     * Extract the key part from a raw inspector ID string.
     * - If it starts with inspectorPrefix, return the remaining suffix.
     * - If it starts with numberedPrefix and contains a trailing "__" after a two-digit index,
     *   return the "NN__" part.
     * - Otherwise return the original inspectorId.
     */
    static std::string ExtractKeyFromInspectorIdValue(
        const std::string& inspectorId, const std::string& inspectorPrefix, const std::string& numberedPrefix);

    /**
     * Extract the key from a frame node's Inspector ID value.
     */
    static std::string ExtractKeyFromInspectorIdValue(
        const RefPtr<FrameNode>& host, const std::string& inspectorPrefix, const std::string& numberedPrefix);

    /**
     * Extract the key from a frame node pointer's Inspector ID value.
     */
    static std::string ExtractKeyFromInspectorIdValue(
        FrameNode* host, const std::string& inspectorPrefix, const std::string& numberedPrefix);

    /**
     * Build a full Inspector ID by combining prefix/numberedPrefix, optional suffix and key.
     * Empty key yields inspectorPrefix + suffix; auto-number key (e.g. "01__") yields
     * numberedPrefix + key + suffix; otherwise inspectorPrefix + suffix + key.
     */
    static std::string BuildInspectorIdWithSuffix(const std::string& key, const std::string& inspectorPrefix,
        const std::string& numberedPrefix, const std::string& suffix = "");

    /**
     * Get inspector key from node's current InspectorIdValue, or fallback to "tag_id".
     * fallbackTag is used when the node does not expose tag or a custom tag is preferred.
     */
    static std::string GetInspectorKeyOrNodeId(
        const RefPtr<FrameNode>& node, const std::string& fallbackTag = "");

    /**
     * Get inspector key from node's current InspectorIdValue, or fallback to numeric node id.
     */
    static std::string GetInspectorKeyOrNumericNodeId(const RefPtr<FrameNode>& node);

    /**
     * Update inspector ID when the node has no existing InspectorIdValue, using BuildInspectorIdWithSuffix.
     * Returns true if an update happened.
     */
    static bool UpdateInspectorIdIfEmptyWithSuffix(const RefPtr<FrameNode>& node,
        const std::string& inspectorPrefix, const std::string& numberedPrefix, const std::string& suffix,
        const std::string& key);

    /**
     * Same ID composition as UpdateInspectorIdIfEmptyWithSuffix, but updates whenever the computed
     * final ID differs from the current InspectorIdValue. Used for dialog sub-nodes so that after
     * the host receives auto-numbered IDs (BuildFinish), children can be aligned to the new key.
     */
    static bool UpdateInspectorIdWithSuffixIfChanged(const RefPtr<FrameNode>& node,
        const std::string& inspectorPrefix, const std::string& numberedPrefix, const std::string& suffix,
        const std::string& key);

    /**
     * Update all Inspector IDs for components of a specific type with an additional filter and
     * a child-update callback that has access to the frame node.
     * Nodes failing the filter are skipped.
     */
    template<typename PatternType>
    static void UpdateAllComponentInspectorIdsWithFilter(const RefPtr<FrameNode>& rootNode, const std::string& tag,
        const std::string& inspectorPrefix, const std::string& numberedPrefix,
        std::function<void(RefPtr<PatternType>, const RefPtr<FrameNode>&, const std::string&)> updateChildNodesCallback,
        std::function<bool(const RefPtr<FrameNode>&)> filter)
    {
        CHECK_NULL_VOID(rootNode);
        std::vector<RefPtr<FrameNode>> componentNodes;
        CollectComponentNodes(rootNode, tag, componentNodes);
        if (filter) {
            componentNodes.erase(std::remove_if(componentNodes.begin(), componentNodes.end(),
                [&](const RefPtr<FrameNode>& node) { return !filter(node); }),
                componentNodes.end());
        }
        if (componentNodes.empty()) {
            return;
        }
        if (componentNodes.size() == 1) {
            // Host stays empty when unset (compatibility); only stamp children.
            auto pattern = componentNodes[0]->GetPattern<PatternType>();
            auto currentId = componentNodes[0]->GetInspectorIdValue("");
            if (IsAutoManagedInspectorId(currentId, inspectorPrefix, numberedPrefix)) {
                if (!currentId.empty()) {
                    componentNodes[0]->UpdateInspectorId("");
                }
                if (pattern && updateChildNodesCallback) {
                    updateChildNodesCallback(pattern, componentNodes[0], "");
                }
            } else if (pattern && updateChildNodesCallback) {
                updateChildNodesCallback(pattern, componentNodes[0],
                    ExtractKeyFromInspectorIdValue(currentId, inspectorPrefix, numberedPrefix));
            }
            return;
        }
        std::vector<std::pair<int32_t, RefPtr<FrameNode>>> nodePairs;
        for (const auto& componentNode : componentNodes) {
            nodePairs.push_back({ componentNode->GetId(), componentNode });
        }
        std::sort(nodePairs.begin(), nodePairs.end(),
            [](const std::pair<int32_t, RefPtr<FrameNode>>& a, const std::pair<int32_t, RefPtr<FrameNode>>& b) {
                return a.first < b.first;
            });
        int32_t autoIndex = 0;
        for (size_t i = 0; i < nodePairs.size(); ++i) {
            auto host = nodePairs[i].second;
            auto currentId = host->GetInspectorIdValue("");
            auto pattern = host->GetPattern<PatternType>();
            if (!IsAutoManagedInspectorId(currentId, inspectorPrefix, numberedPrefix)) {
                if (pattern && updateChildNodesCallback) {
                    updateChildNodesCallback(pattern, host,
                        ExtractKeyFromInspectorIdValue(currentId, inspectorPrefix, numberedPrefix));
                }
                continue;
            }
            if (!currentId.empty()) {
                host->UpdateInspectorId("");
            }
            ++autoIndex;
            std::string inspectorId = GenerateNumberedInspectorId(autoIndex, numberedPrefix);
            if (inspectorId.empty()) {
                continue;
            }
            std::string key =
                inspectorId.substr(numberedPrefix.length(), InspectorIdConstants::EXPECTED_FORMAT_LENGTH);
            key += "__";
            if (pattern && updateChildNodesCallback) {
                updateChildNodesCallback(pattern, host, key);
            }
        }
    }

    /**
     * Touch Helper entry points used by component SOs (Counter etc.) so ThinLTO keeps
     * them as dynamic exports in libace_compatible under -z defs linking.
     * Safe no-ops on null/empty inputs; called from Inspector::GetInspectorByKey.
     */

private:
    /**
     * Shared body for UpdateAllComponentInspectorIds / Unfiltered.
     * collectUnfiltered=false uses CollectComponentNodesForAutoNumbering; true uses CollectAllFrameNodesWithTag.
     */
    template<typename PatternType>
    static void UpdateAllComponentInspectorIdsInternal(const RefPtr<FrameNode>& rootNode, const std::string& tag,
        const std::string& inspectorPrefix, const std::string& numberedPrefix,
        std::function<void(RefPtr<PatternType>, const std::string&)> updateChildNodesCallback,
        bool collectUnfiltered)
    {
        CHECK_NULL_VOID(rootNode);
        std::vector<RefPtr<FrameNode>> componentNodes;
        if (collectUnfiltered) {
            CollectAllFrameNodesWithTag(rootNode, tag, componentNodes);
        } else {
            CollectComponentNodesForAutoNumbering(
                rootNode, tag, inspectorPrefix, numberedPrefix, componentNodes);
        }
        if (componentNodes.empty()) {
            return;
        }
        if (componentNodes.size() == 1) {
            auto pattern = componentNodes[0]->GetPattern<PatternType>();
            auto currentId = componentNodes[0]->GetInspectorIdValue("");
            if (IsAutoManagedInspectorId(currentId, inspectorPrefix, numberedPrefix)) {
                // Unset / legacy auto host: keep host InspectorId empty (no incompatible prefix).
                if (!currentId.empty()) {
                    componentNodes[0]->UpdateInspectorId("");
                }
                if (pattern && updateChildNodesCallback) {
                    updateChildNodesCallback(pattern, "");
                }
            } else if (pattern && updateChildNodesCallback) {
                // User id/key on host: refresh child role ids only.
                updateChildNodesCallback(pattern,
                    ExtractKeyFromInspectorIdValue(currentId, inspectorPrefix, numberedPrefix));
            }
            return;
        }
        std::vector<std::pair<int32_t, RefPtr<FrameNode>>> nodePairs;
        for (const auto& componentNode : componentNodes) {
            nodePairs.push_back({ componentNode->GetId(), componentNode });
        }
        std::sort(nodePairs.begin(), nodePairs.end(),
            [](const std::pair<int32_t, RefPtr<FrameNode>>& a, const std::pair<int32_t, RefPtr<FrameNode>>& b) {
                return a.first < b.first;
            });
        int32_t autoIndex = 0;
        for (size_t i = 0; i < nodePairs.size(); ++i) {
            auto host = nodePairs[i].second;
            auto currentId = host->GetInspectorIdValue("");
            auto pattern = host->GetPattern<PatternType>();
            if (!IsAutoManagedInspectorId(currentId, inspectorPrefix, numberedPrefix)) {
                if (pattern && updateChildNodesCallback) {
                    updateChildNodesCallback(pattern,
                        ExtractKeyFromInspectorIdValue(currentId, inspectorPrefix, numberedPrefix));
                }
                continue;
            }
            // Auto-managed host stays empty; ordinal key only drives child Field ids.
            if (!currentId.empty()) {
                host->UpdateInspectorId("");
            }
            ++autoIndex;
            std::string inspectorId = GenerateNumberedInspectorId(autoIndex, numberedPrefix);
            if (inspectorId.empty()) {
                continue;
            }
            std::string key =
                inspectorId.substr(numberedPrefix.length(), InspectorIdConstants::EXPECTED_FORMAT_LENGTH);
            key += "__";
            if (pattern && updateChildNodesCallback) {
                updateChildNodesCallback(pattern, key);
            }
        }
    }
};

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_INSPECTOR_ID_HELPER_H
