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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_SCROLL_PLACEHOLDER_SCROLL_PLACEHOLDER_SHELL_MOUNT_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_SCROLL_PLACEHOLDER_SCROLL_PLACEHOLDER_SHELL_MOUNT_H

#include <cmath>
#include <string>
#include <string_view>

#include "base/log/log_wrapper.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_manager.h"
#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_node_clone.h"
#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_shell_node.h"
#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_types.h"
#include "core/components_ng/property/measure_utils.h"
#include "core/pipeline/base/element_register.h"
#include "core/pipeline_ng/pipeline_context.h"
#ifndef ACE_UNITTEST
#include "core/components_ng/render/adapter/rosen_render_context.h"
#endif

namespace OHOS::Ace::NG {
namespace scroll_placeholder_mount {
// Shared mount-side helpers for the component adapters of the scroll placeholder
// (Grid/WaterFlow; List keeps its pattern-local copies, see list_pattern.cpp).
// Every helper is UI-thread only, like the manager itself.

// Same value as V2::SCROLL_PLACEHOLDER_SHELL_ETS_TAG (inspector_constants.h):
// the extern const char[] definition is not exported through libace.map to the
// split component libraries, so the adapters carry their own constexpr copy of
// the informational tag instead of referencing the cross-library symbol.
constexpr std::string_view SHELL_ETS_TAG = "ScrollPlaceholderShell";

// The instance subtree is built offline (isolated view stack at registration or a
// background clone): every node still carries the default inactive flag, and
// FrameNode::SetActive - unlike the UINode base - activates only the node itself.
// An inactive subtree is dropped from layout participation and render sync
// (SetRerenderable gates on IsActive): a shell subtree left inactive renders
// blank inside the sized shell. Activate the whole subtree on mount.
inline void ActivatePlaceholderSubtree(const RefPtr<UINode>& node)
{
    auto frame = AceType::DynamicCast<FrameNode>(node);
    if (frame) {
        frame->SetActive(true);
    }
    for (const auto& child : node->GetChildren()) {
        ActivatePlaceholderSubtree(child);
    }
}

// RS-node probe: 1 = render context holds a live RS node, 0 = none (the
// GetChildrenRSNodes drop condition), -1 = probe unavailable in this build
// (host TDD: mocked render layer, no Rosen headers).
inline int32_t ProbeRsNodeState(const RefPtr<FrameNode>& node)
{
#ifndef ACE_UNITTEST
    auto rosen = AceType::DynamicCast<RosenRenderContext>(node->GetRenderContext());
    return (rosen && rosen->GetRSNode() != nullptr) ? 1 : 0;
#else
    (void)node;
    return -1;
#endif
}

// Deferral-blind probe around the shell's index for an already-built real item of
// the same host (GetFrameNodeChildByIndexWithoutBuild never resolves a deferral or
// a shell, and never builds). Raw pointer: the host tree owns the node, the
// caller only reads state within one log statement.
FrameNode* FindNeighborRealItem(const RefPtr<FrameNode>& host, int32_t index);

// Post-layout state of one live shell for diagnostics (same gate-layer breakdown
// as the List implementation, see list_pattern.cpp).
ACE_FORCE_EXPORT void LogScrollPlaceholderShellState(const RefPtr<FrameNode>& host,
    int32_t index, const RefPtr<FrameNode>& shell);

// Placeholder shell: a plain item node carrying only the placeholder visual
// subtree (template instance) or just the suggested size - no item business
// logic, no business events by construction. The shell node type keeps a zero
// FrameCount so host-level child-slot enumerations never count it as an item
// (index-space integrity, see ScrollPlaceholderShellNode). The content pattern
// type follows the mounting component (ListItemPattern/GridItemPattern/
// WaterFlowItemPattern) so the shell measures like a real item of that host.
// Returns null when the options name a template that cannot fill the shell
// (unregistered id, or a registered id whose builder produced no product): a
// mounted content-less shell renders as a blank cell that is neither a
// placeholder nor a real item (the device "white block" evidence), so the
// caller falls back to the synchronous real build instead.
ACE_FORCE_EXPORT RefPtr<FrameNode> CreatePlaceholderShellNode(const ScrollPlaceholderOptions& options,
    const RefPtr<ScrollPlaceholderManager>& manager, const RefPtr<Pattern>& contentPattern);

// Mounted as a direct child of the host, like other non-item direct children;
// indexing is unaffected (syntax proxies own index resolution).
ACE_FORCE_EXPORT void MountPlaceholderShellOnHost(const RefPtr<FrameNode>& host, const RefPtr<FrameNode>& shell);
} // namespace scroll_placeholder_mount
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_SCROLL_PLACEHOLDER_SCROLL_PLACEHOLDER_SHELL_MOUNT_H
