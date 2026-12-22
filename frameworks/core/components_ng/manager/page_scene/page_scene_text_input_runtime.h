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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_PAGE_SCENE_PAGE_SCENE_TEXT_INPUT_RUNTIME_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_PAGE_SCENE_PAGE_SCENE_TEXT_INPUT_RUNTIME_H

#include <cstdint>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "base/geometry/ng/rect_t.h"
#include "base/memory/ace_type.h"
#include "base/thread/task_executor.h"
#include "core/components_ng/manager/page_scene/page_scene_rule_manager.h"

namespace OHOS::Ace::NG {
class FrameNode;
class UINode;

// Per-pipeline runtime owning the TEXT_EDITOR scene detection state: the input-host registry,
// the stable-point pending gate, the report/dedup/EXIT state machine, compiled-rule cache and
// in-flight/get guards. All methods run on the owning pipeline's UI thread only.
class PageSceneTextInputRuntime final : public AceType {
    DECLARE_ACE_TYPE(PageSceneTextInputRuntime, AceType);
public:
    explicit PageSceneTextInputRuntime(const WeakPtr<FrameNode>& root = {}) : rootNode_(root) {}
    ~PageSceneTextInputRuntime() = default;

    // The caller filters input tags before creating a runtime. Defer indexing until registration.
    void OnHostAttached(const WeakPtr<FrameNode>& node)
    {
        if (initialized_ && !node.Invalid()) {
            inputNodes_.insert(node);
            MarkPending();
        }
    }

    void OnHostDetached(const WeakPtr<FrameNode>& node)
    {
        // During destruction the weak handle still identifies the entry even after the last strong release.
        if (initialized_ && (inputNodes_.erase(node) != 0 || !node.Invalid())) {
            MarkPending();
        }
    }

#ifndef CROSS_PLATFORM
    bool Report(const RefPtr<TaskExecutor>& executor, int32_t processId, const PageSceneRuleSet& ruleSet,
        const PageSceneMatchResult& result, const std::string& pageName, bool isGetResult) const;
#endif

    bool IsInitialized() const
    {
        return initialized_;
    }

    // Registry maintenance (object identity, idempotent). Detach uses a weak handle because the
    // detach path also runs from ~FrameNode where strong claims are forbidden.
    void AddInputHost(const RefPtr<FrameNode>& node);
    void RemoveInputHost(const WeakPtr<FrameNode>& node);
    // One-time registration bootstrap: collects the supported input hosts already on the live
    // main tree (raw children only; LazyForEach/Repeat caches are not main-tree attached).
    void BootstrapFromTree();
    RectF GetViewportRect() const;
    // Prune expired and detached hosts while taking the snapshot.
    std::vector<RefPtr<FrameNode>> GetCandidateSnapshot();

    // Stable-point pending gate.
    void MarkPending()
    {
        pending_ = true;
    }

    bool ConsumePending();

    const PageSceneRuleSet* GetCompiledRuleSet(const std::string& ruleJson);

    // In-flight detection de-dup (B2), keyed by (processId, ruleJson).
    bool TryBeginDetection(int32_t processId, const std::string& ruleJson);
    void EndDetection(int32_t processId, const std::string& ruleJson);

    // Explicit get re-entry guard.
    bool BeginGet(int32_t processId);
    void CompleteGet(int32_t processId);

    std::optional<PageSceneMatchResult> MatchFromCandidates(int32_t processId,
        const PageSceneRuleSet& ruleSet, const std::vector<RefPtr<FrameNode>>& candidates,
        const RectF& viewportRect, bool forceReportUnmatched);
    bool ShouldReport(int32_t processId, const PageSceneMatchResult& result, bool forceReport = false);

    size_t GetRegistrySize() const
    {
        return inputNodes_.size();
    }

private:
    void CollectInputHosts(const RefPtr<UINode>& node);
    bool IsOpacityVisible(const RefPtr<FrameNode>& node) const;
    bool CheckOnlyVisible(const RefPtr<FrameNode>& node, const RectF& rect) const;
    PageSceneMatchResult BuildRuleResult(const PageSceneRuleSet& ruleSet, const PageSceneRule& rule,
        std::vector<PageSceneNodeInfo>& nodes, bool forceReportUnmatched);
    std::optional<PageSceneNodeInfo> EvaluateCandidate(const PageSceneRuleSet& ruleSet,
        const PageSceneRule& rule, const RefPtr<FrameNode>& node, const RectF& viewportRect) const;
    std::string BuildSceneJson(const PageSceneRuleSet& ruleSet, const PageSceneRule& rule,
        const std::string& pageName, const std::vector<PageSceneNodeInfo>& nodes, bool matched,
        const std::string& eventName) const;

    WeakPtr<FrameNode> rootNode_;
    bool initialized_ = false;
    bool pending_ = false;
    std::set<WeakPtr<FrameNode>> inputNodes_;
    std::unordered_map<std::string, PageSceneReportState> reportStates_;
    std::set<int32_t> pendingGetProcesses_;
    std::set<std::pair<int32_t, std::string>> inflightDetections_;
    std::unordered_map<std::string, PageSceneRuleSet> compiledRuleSets_;
};
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_PAGE_SCENE_PAGE_SCENE_TEXT_INPUT_RUNTIME_H
