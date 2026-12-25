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

#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_shell_mount.h"

namespace OHOS::Ace::NG {
namespace scroll_placeholder_mount {

FrameNode* FindNeighborRealItem(const RefPtr<FrameNode>& host, int32_t index)
{
    constexpr int32_t probeRadius = 3;
    const int32_t totalCount = host->GetTotalChildCount();
    for (int32_t step = 1; step <= probeRadius; step++) {
        for (int32_t probe : { index - step, index + step }) {
            if (probe < 0 || probe >= totalCount) {
                continue;
            }
            auto* real = host->GetFrameNodeChildByIndexWithoutBuild(static_cast<uint32_t>(probe));
            if (real != nullptr) {
                return real;
            }
        }
    }
    return nullptr;
}

void LogScrollPlaceholderShellState(const RefPtr<FrameNode>& host, int32_t index, const RefPtr<FrameNode>& shell)
{
    auto shellSize = shell->GetGeometryNode()->GetFrameSize();
    bool shellOnRenderTree = shell->IsPendingOnMainRenderTree();
    auto* realItem = host ? FindNeighborRealItem(host, index) : nullptr;
    if (shell->GetChildren().empty()) {
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder shell live: index=%{public}d, shellId=%{public}d, "
            "shellSize=%{public}fx%{public}f, shellRs=%{public}d, content=none, "
            "shellActive=%{public}d, shellRsNode=%{public}d, realIdx=%{public}d, realPending=%{public}d, "
            "realRsNode=%{public}d",
            index, shell->GetId(), shellSize.Width(), shellSize.Height(),
            static_cast<int32_t>(shellOnRenderTree), static_cast<int32_t>(shell->IsActive()),
            ProbeRsNodeState(shell), realItem ? realItem->GetId() : -1,
            static_cast<int32_t>(realItem && realItem->IsPendingOnMainRenderTree()),
            (realItem ? ProbeRsNodeState(AceType::Claim(realItem)) : -1));
        return;
    }
    auto content = AceType::DynamicCast<FrameNode>(shell->GetChildren().front());
    CHECK_NULL_VOID(content);
    auto contentSize = content->GetGeometryNode()->GetFrameSize();
    TAG_LOGD(AceLogTag::ACE_SCROLL,
        "ScrollPlaceholder shell live: index=%{public}d, shellId=%{public}d, "
        "shellSize=%{public}fx%{public}f, shellRs=%{public}d, contentTag=%{public}s, contentActive=%{public}d, "
        "contentSize=%{public}fx%{public}f, contentRs=%{public}d, shellActive=%{public}d, shellRsNode=%{public}d, "
        "realIdx=%{public}d, realPending=%{public}d, realRsNode=%{public}d",
        index, shell->GetId(), shellSize.Width(), shellSize.Height(), static_cast<int32_t>(shellOnRenderTree),
        content->GetTag().c_str(), static_cast<int32_t>(content->IsActive()), contentSize.Width(),
        contentSize.Height(), static_cast<int32_t>(content->IsPendingOnMainRenderTree()),
        static_cast<int32_t>(shell->IsActive()), ProbeRsNodeState(shell),
        realItem ? realItem->GetId() : -1,
        static_cast<int32_t>(realItem && realItem->IsPendingOnMainRenderTree()),
        (realItem ? ProbeRsNodeState(AceType::Claim(realItem)) : -1));
}

namespace {

// Resolve the template instance from the manager before the shell node is
// created (the node registers itself into the element register at creation):
// a refused mount must not leave a registered-but-orphaned node behind.
// Returns true when the mount should proceed; instance is set to the resolved
// template (nullptr for a designed size-only default shell when the id is empty).
// Returns false when the mount is refused (acquire failure only): an
// unregistered id degrades instead of refusing, see below.
bool ResolveTemplateInstance(const ScrollPlaceholderOptions& options,
    const RefPtr<ScrollPlaceholderManager>& manager, RefPtr<UINode>& instance)
{
    if (options.id.empty()) {
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder size-only default shell mounted: provider returned no template id");
        return true;
    }
    if (!manager->IsTemplateRegistered(options.id)) {
        // Wiring anomaly, not a refusal (SE-confirmed behavior): degrade to the
        // size-only default shell so the index still gets a placeholder and the
        // real build still enters the framed queue. The warning keeps the
        // wiring anomaly visible for diagnosis.
        TAG_LOGW(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder shell mounted without template content: templateId=%{public}s "
            "is not registered (check the provider id matches PlaceholderRegister.register)",
            options.id.c_str());
        return true;
    }
    instance = manager->AcquireTemplateInstance(options.id);
    if (!instance) {
        // Acquire failures log on the manager side.
        return false;
    }
    return true;
}

// Options carry unit-preserving Dimensions (bridges map plain numbers to vp;
// strings keep PERCENT/PX/...). Pass through untranslated so PERCENT resolves
// against the host cross-axis constraint at measure.
// A suggested size that passes the raw-value guard can still overflow at px
// normalization (e.g. Number.MAX_VALUE vp: NormalizeToPx x density then
// static_cast<float> yields +Infinity). CreateIdealSize takes a valid
// selfIdealSize as-is and the host measure path has no finite check, so such a
// slot poisons the host scroll geometry - drop the unusable dimension, same
// contract as an unset one. percentReference 0 keeps PERCENT finite (it still
// resolves against the host cross-axis at measure); a nullopt px (calc without
// rpnexp) stays on the existing passthrough path.
void ApplySuggestedSize(const RefPtr<FrameNode>& shell, const ScrollPlaceholderOptions& options)
{
    if (!options.size.has_value()) {
        return;
    }
    auto isSuggestedSizeUsable = [&shell](const Dimension& dim) {
        if (!std::isfinite(dim.Value()) || LessNotEqual(dim.Value(), 0.0)) {
            return false;
        }
        auto px = ConvertToPx(CalcLength(dim), ScaleProperty::CreateScaleProperty(shell->GetContext()),
            0.0f, {});
        return !px.has_value() || std::isfinite(px.value());
    };
    CalcSize idealSize;
    bool hasUsableDimension = false;
    if (options.size->width.has_value()) {
        const auto& width = options.size->width.value();
        if (isSuggestedSizeUsable(width)) {
            idealSize.SetWidth(CalcLength(width));
            hasUsableDimension = true;
        } else {
            TAG_LOGW(AceLogTag::ACE_SCROLL,
                "ScrollPlaceholder suggested size dropped as unusable: dim=%{public}s", width.ToString().c_str());
        }
    }
    if (options.size->height.has_value()) {
        const auto& height = options.size->height.value();
        if (isSuggestedSizeUsable(height)) {
            idealSize.SetHeight(CalcLength(height));
            hasUsableDimension = true;
        } else {
            TAG_LOGW(AceLogTag::ACE_SCROLL,
                "ScrollPlaceholder suggested size dropped as unusable: dim=%{public}s", height.ToString().c_str());
        }
    }
    if (hasUsableDimension) {
        shell->GetLayoutProperty()->UpdateUserDefinedIdealSize(idealSize);
    }
}

} // namespace

RefPtr<FrameNode> CreatePlaceholderShellNode(const ScrollPlaceholderOptions& options,
    const RefPtr<ScrollPlaceholderManager>& manager, const RefPtr<Pattern>& contentPattern)
{
    RefPtr<UINode> instance;
    if (!ResolveTemplateInstance(options, manager, instance)) {
        return nullptr;
    }
    auto shell = ScrollPlaceholderShellNode::CreateScrollPlaceholderShellNode(SHELL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), contentPattern);
    CHECK_NULL_RETURN(shell, nullptr);
    if (instance) {
        shell->AddChild(instance);
        ActivatePlaceholderSubtree(instance);
        int32_t nodeCount = 0;
        int32_t depth = 0;
        CountScrollPlaceholderSubtree(instance, nodeCount, depth);
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder shell mounted with template content: templateId=%{public}s, "
            "rootTag=%{public}s, nodeCount=%{public}d, depth=%{public}d",
            options.id.c_str(), instance->GetTag().c_str(), nodeCount, depth);
    }
    ApplySuggestedSize(shell, options);
    // Node-as-wrapper: the host layout algorithm will drive this shell through
    // FrameNode::Measure directly. The measure flag is consumed by that first
    // measure, so it is set once here.
    shell->GetLayoutProperty()->UpdatePropertyChangeFlag(PROPERTY_UPDATE_MEASURE);
    return shell;
}

void MountPlaceholderShellOnHost(const RefPtr<FrameNode>& host, const RefPtr<FrameNode>& shell)
{
    auto* context = host->GetContext();
    CHECK_NULL_VOID(context);
    // AddChild assigns parent and depth (UINode::DoAddChild).
    host->AddChild(shell);
    if (host->IsOnMainTree()) {
        shell->AttachToMainTree(false, context);
    }
    shell->MarkNeedSyncRenderTree();
    shell->SetActive(true);
    // Explicit render-tree materialization for the freshly mounted subtree.
    // The layout-time AddChild only sets sync flags, and no consumer is
    // guaranteed to pick them up for the shell within the same frame: the RS
    // node tree of a newly mounted subtree only takes shape when a rebuild
    // actually runs. Schedule it after layout — the host rebuild enters the
    // shell into the host's RS tree, the shell rebuild enters the content into
    // the shell's RS tree. All shells of a frame mount during the layout pass
    // and the tasks drain after it, so the first host rebuild of a drain
    // already collects every pending shell; the shell rebuild stays per-shell.
    auto weakHost = AceType::WeakClaim(AceType::RawPtr(host));
    auto weakShell = AceType::WeakClaim(AceType::RawPtr(shell));
    context->AddAfterLayoutTask([weakHost, weakShell]() {
        auto host = weakHost.Upgrade();
        auto shell = weakShell.Upgrade();
        if (!host || !shell) {
            return;
        }
        // The rebuild must be preceded by MarkNeedSyncRenderTree — the flag set
        // at AddChild may already have been consumed by a mid-layout rebuild,
        // and a bare rebuild silently no-ops on the stale flag.
        host->MarkNeedSyncRenderTree();
        host->RebuildRenderContextTree();
        shell->MarkNeedSyncRenderTree();
        shell->RebuildRenderContextTree();
    });
}

} // namespace scroll_placeholder_mount
} // namespace OHOS::Ace::NG
