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

#include "core/components_ng/dump_utils/inspector_tree_selection.h"

#include <algorithm>
#include <unordered_map>
#include <unordered_set>

#include "interfaces/inner_api/ui_session/param_config.h"

#include "core/common/inspector_tree_input_guard.h"
#include "core/components_ng/dump_utils/dump_util.h"
#include "core/components_ng/pattern/navigation/navigation_group_node.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"

namespace OHOS::Ace::NG {
namespace {
using NodeList = std::vector<RefPtr<FrameNode>>;

RefPtr<UINode> FindFirstNavigation(const RefPtr<UINode>& node)
{
    if (InspectorTreeInputGuard::Checkpoint() || !node || !node->IsVisibleAndActive()) {
        return nullptr;
    }
    if (node->GetTag() == V2::NAVIGATION_VIEW_ETS_TAG) {
        return node;
    }
    for (const auto& child : node->GetChildren()) {
        auto found = FindFirstNavigation(child);
        if (found || InspectorTreeInputGuard::IsInterrupted()) {
            return found;
        }
    }
    return nullptr;
}

void AppendRoot(NodeList& roots, const RefPtr<FrameNode>& node)
{
    CHECK_NULL_VOID(node);
    for (auto parent = node; parent; parent = parent->GetParentFrameNode()) {
        if (std::find(roots.begin(), roots.end(), parent) != roots.end()) {
            return;
        }
    }
    auto newEnd = std::remove_if(roots.begin(), roots.end(), [&node](const auto& root) {
        for (auto parent = root->GetParentFrameNode(); parent; parent = parent->GetParentFrameNode()) {
            if (parent == node) {
                return true;
            }
        }
        return false;
    });
    roots.erase(newEnd, roots.end());
    roots.emplace_back(node);
}

NodeList SelectNavigation(const RefPtr<UINode>& node, uint32_t scope)
{
    NodeList roots;
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(node);
    CHECK_NULL_RETURN(navigation, roots);
    if (scope & InspectorTreeScope::NEED_NAV_BAR) {
        AppendRoot(roots, AceType::DynamicCast<FrameNode>(navigation->GetNavBarOrHomeDestinationNode()));
    }
    auto pattern = navigation->GetPattern<NavigationPattern>();
    auto stack = pattern ? pattern->GetNavigationStack() : nullptr;
    CHECK_NULL_RETURN(stack, roots);
    const auto end = stack->Size();
    const bool onlyTop = scope & InspectorTreeScope::ONLY_TOP;
    auto start = onlyTop ? end - 1 : std::max(navigation->GetLastStandardIndex(), 0);
    for (int32_t i = start; i >= 0 && i < end; ++i) {
        if (InspectorTreeInputGuard::Checkpoint()) {
            break;
        }
        auto destination = NavigationGroupNode::GetNavDestinationNode(stack->Get(i));
        AppendRoot(roots, AceType::DynamicCast<FrameNode>(destination));
    }
    return roots;
}

// Keep ordinary containers in a mixed branch. At a nested Navigation only the
// paths leading to its selected roots may be traversed by the JSON dumper.
void RestrictNestedNavigation(const RefPtr<UINode>& node, uint32_t scope, InspectorTreeSelectionContext& selection)
{
    if (InspectorTreeInputGuard::Checkpoint() || !node || !node->IsVisibleAndActive()) {
        return;
    }
    if (node->GetTag() == V2::NAVIGATION_VIEW_ETS_TAG) {
        auto selected = SelectNavigation(node, scope);
        if (selected.empty()) {
            selection.excludedIds.emplace(node->GetId());
        }
        std::unordered_map<int32_t, RefPtr<UINode>> parents;
        std::unordered_set<int32_t> paths;
        for (const auto& root : selected) {
            for (RefPtr<UINode> child = root; child && child != node; child = child->GetParent()) {
                auto parent = child->GetParent();
                if (!parent || !paths.emplace(child->GetId()).second) {
                    break;
                }
                parents.emplace(parent->GetId(), parent);
            }
        }
        for (const auto& [id, parent] : parents) {
            for (const auto& child : parent->GetChildren()) {
                if (child && !paths.count(child->GetId())) {
                    selection.excludedIds.emplace(child->GetId());
                }
            }
        }
        for (const auto& root : selected) {
            RestrictNestedNavigation(root, scope, selection);
        }
        return;
    }
    for (const auto& child : node->GetChildren()) {
        RestrictNestedNavigation(child, scope, selection);
    }
}

void AppendNeighbor(const RefPtr<UINode>& node, uint32_t scope, InspectorTreeStartNodes& result)
{
    if (InspectorTreeInputGuard::Checkpoint() || !node || !node->IsVisibleAndActive()) {
        return;
    }
    if (node->GetTag() == V2::NAVIGATION_VIEW_ETS_TAG) {
        for (const auto& selected : SelectNavigation(node, scope)) {
            RestrictNestedNavigation(selected, scope, result.selection);
            AppendRoot(result.startNodes.pageStartNodes, selected);
        }
    } else if (auto frame = AceType::DynamicCast<FrameNode>(node)) {
        // Without a Page, the pipeline root can also expose separately dumped overlays as siblings.
        const auto& overlays = result.startNodes.overlayNodes;
        if (std::find(overlays.begin(), overlays.end(), frame) != overlays.end()) {
            return;
        }
        RestrictNestedNavigation(frame, scope, result.selection);
        result.startNodes.pageStartNodes.emplace_back(frame);
    } else {
        for (const auto& child : node->GetChildren()) {
            AppendNeighbor(child, scope, result);
        }
    }
}

void CollectScopedNodes(const RefPtr<FrameNode>& page, uint32_t scope, InspectorTreeStartNodes& result)
{
    CHECK_NULL_VOID(page);
    auto first = FindFirstNavigation(page);
    if (!first) {
        result.startNodes.pageStartNodes.emplace_back(page);
        return;
    }
    result.startNodes.pageStartNodes = SelectNavigation(first, scope);
    for (const auto& root : result.startNodes.pageStartNodes) {
        RestrictNestedNavigation(root, scope, result.selection);
    }
    if (!(scope & InspectorTreeScope::WITH_NEIGHBOR)) {
        return;
    }
    result.selection.neighborBegin = result.startNodes.pageStartNodes.size();
    for (auto branch = first; branch && branch != page; branch = branch->GetParent()) {
        auto parent = branch->GetParent();
        CHECK_NULL_VOID(parent);
        for (const auto& sibling : parent->GetChildren()) {
            if (InspectorTreeInputGuard::IsInterrupted()) {
                return;
            }
            if (sibling != branch) {
                AppendNeighbor(sibling, scope, result);
            }
        }
    }
}

} // namespace

InspectorTreeStartNodes DumpUtil::CollectInspectorStartNodes(const RefPtr<FrameNode>& rootNode,
    const RefPtr<FrameNode>& containerModalNode, const RefPtr<FrameNode>& lastPageNode,
    const RefPtr<OverlayManager>& overlayManager, uint32_t navigationScope)
{
    InspectorTreeStartNodes result;
    result.startNodes = DumpUtil::CollectInspectorStartNodes(rootNode, containerModalNode, nullptr, overlayManager);
    CollectScopedNodes(lastPageNode, navigationScope, result);
    return result;
}
} // namespace OHOS::Ace::NG
