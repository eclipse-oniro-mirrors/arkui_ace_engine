/*
 * Copyright (c) 2022-2025 Huawei Device Co., Ltd.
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

#include "core/components_ng/pattern/list/list_pattern.h"
#include "core/components_ng/pattern/scrollable/scroll_snap_strategy.h"
#include "core/components_ng/pattern/scrollable/scroll_snap_utils.h"

#include <cmath>
#include <limits>
#include <set>
#include <vector>
#include "core/common/container.h"
#include "core/common/statistic_event_reporter.h"

#include "base/geometry/rect.h"
#include "base/hiviewdfx/histogram_wrapper.h"
#include "base/log/dump_log.h"
#include "base/log/event_report.h"
#include "base/log/log_wrapper.h"
#include "base/utils/multi_thread.h"
#include "base/utils/system_properties.h"
#include "base/utils/time_util.h"
#include "base/memory/referenced.h"
#include "core/animation/curves.h"
#include "core/common/vibrator/vibrator_utils.h"
#include "core/components/common/layout/constants.h"
#include "core/components/list/list_theme.h"
#include "core/components_ng/base/inspector_filter.h"
#include "core/components_ng/manager/content_change_manager/content_change_manager.h"
#include "core/components_ng/manager/focus/focus_manager.h"
#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_manager.h"
#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_node_clone.h"
#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_shell_node.h"
#include "core/components_ng/pattern/lazy_layout/lazy_layout_utils.h"
#include "core/components_ng/pattern/list/list_item_pattern.h"
#include "core/components_ng/pattern/list/list_layout_property.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline/base/element_register.h"
#include "base/log/ace_trace.h"
#include "core/components_ng/pattern/list/list_accessibility_property.h"
#include "core/components_ng/pattern/list/list_content_modifier.h"
#include "core/components_ng/pattern/list/list_event_hub.h"
#include "core/components_ng/pattern/list/list_height_offset_calculator.h"
#include "core/components_ng/pattern/list/list_item_group_pattern.h"
#include "core/components_ng/pattern/list/list_lanes_layout_algorithm.h"
#include "core/components_ng/pattern/list/list_layout_algorithm.h"
#include "core/components_ng/pattern/list/list_layout_property.h"
#include "core/components_ng/pattern/list/list_paint_method.h"
#include "core/components_ng/pattern/scroll/scroll_spring_effect.h"
#include "core/components_ng/pattern/scrollable/scrollable.h"
#include "core/components_ng/pattern/scrollable/scrollable_accessibility_utils.h"
#include "core/components_ng/pattern/scrollable/scrollable_animation_consts.h"
#include "core/components_ng/pattern/scrollable/scrollable_utils.h"
#include "core/components_ng/pattern/scrollable/scrollable_properties.h"
#include "core/components_ng/pattern/scrollable/selectable_theme.h"
#include "core/components_ng/property/measure_utils.h"
#ifndef ACE_UNITTEST
#include "core/components_ng/render/adapter/rosen_render_context.h"
#endif
#include "core/components_ng/syntax/lazy_for_each_node.h"
#include "core/components_ng/syntax/repeat_virtual_scroll_2_node.h"
#include "core/components_ng/syntax/repeat_virtual_scroll_node.h"
#include "core/components_ng/manager/scroll_adjust/scroll_adjust_manager.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "interfaces/inner_api/ui_session/ui_session_manager.h"

namespace OHOS::Ace::NG {
namespace {
#define SCROLLABLE_LIST "Scrollable.List."

enum class ListScrollToOutOfRangeType {
    NORMAL = 0,
    OVER_START = 1,
    OVER_END = 2,
};

constexpr Dimension CHAIN_INTERVAL_DEFAULT = 20.0_vp;
constexpr double CHAIN_SPRING_MASS = 1.0;
constexpr double CHAIN_SPRING_DAMPING = 30.0;
constexpr double CHAIN_SPRING_STIFFNESS = 228;
constexpr float DEFAULT_MIN_SPACE_SCALE = 0.75f;
constexpr float DEFAULT_MAX_SPACE_SCALE = 2.0f;
constexpr int DEFAULT_HEADER_VALUE = 2;
constexpr int DEFAULT_FOOTER_VALUE = 3;
constexpr int DEFAULT_PREDICT_ERROR_TIMES = 50;
constexpr Dimension DEFAULT_EDIT_MODE_CHECK_BOX_HOT_ZONE_WIDTH = 36.0_vp;
#ifdef SUPPORT_DIGITAL_CROWN
constexpr const char* HAPTIC_STRENGTH1 = "watchhaptic.feedback.crown.strength3";
#endif

void TraceFocusScrollRecovery(const RefPtr<FrameNode>& host, int32_t index, int32_t indexInGroup)
{
    if (host && SystemProperties::GetLayoutTraceEnabled()) {
        ACE_SCOPED_TRACE("Configured focus scroll recovery:list:%d item:%d groupItem:%d",
            host->GetId(), index, indexInGroup);
    }
}

bool GetNodeRangeInParent(
    const RefPtr<FrameNode>& parentFrameNode, const RefPtr<FrameNode>& targetFrameNode, const MoveOffsetParam& param,
    float& startPos, float& endPos)
{
    CHECK_NULL_RETURN(parentFrameNode, false);
    CHECK_NULL_RETURN(targetFrameNode, false);
    auto parentGeometryNode = parentFrameNode->GetGeometryNode();
    CHECK_NULL_RETURN(parentGeometryNode, false);
    auto targetGeometryNode = targetFrameNode->GetGeometryNode();
    CHECK_NULL_RETURN(targetGeometryNode, false);
    auto parentPaddingOffset = parentGeometryNode->GetPaddingOffset(true) - parentGeometryNode->GetFrameOffset();
    auto targetFrameOffsetToWindow = targetFrameNode->GetTransformRelativeOffset();
    auto parentFrameOffsetToWindow = parentFrameNode->GetTransformRelativeOffset() + parentPaddingOffset;
    auto offsetToParentFrame = targetFrameOffsetToWindow - parentFrameOffsetToWindow;
    auto targetFrameSize = targetGeometryNode->GetFrameSize();
    startPos = param.isVertical ? offsetToParentFrame.GetY() : offsetToParentFrame.GetX();
    endPos = startPos + (param.isVertical ? targetFrameSize.Height() : targetFrameSize.Width());
    return true;
}

float GetMoveOffsetFromTargetPos(float targetPos)
{
    return NearZero(targetPos, 1.0f) ? 0.0f : -targetPos;
}

float GetEditModeCheckBoxHotZoneWidthPx(const RefPtr<FrameNode>& host)
{
    auto theme = host ? host->GetTheme<SelectableTheme>(true) : nullptr;
    auto hotZoneWidth = theme ? theme->GetEditModeCheckBoxHotZoneWidth() : DEFAULT_EDIT_MODE_CHECK_BOX_HOT_ZONE_WIDTH;
    return std::max(0.0f, static_cast<float>(hotZoneWidth.ConvertToPx()));
}

void SetEditModeForListItemOrGroup(FrameNode* itemNode, bool enabled, bool needReserveCheckBoxSpace)
{
    CHECK_NULL_VOID(itemNode);
    auto listItemPattern = itemNode->GetPattern<ListItemPattern>();
    if (listItemPattern) {
        listItemPattern->SetNeedReserveEditModeCheckBoxSpace(enabled && needReserveCheckBoxSpace);
        listItemPattern->SetEditModeEnabled(enabled);
        return;
    }
    auto groupPattern = itemNode->GetPattern<ListItemGroupPattern>();
    CHECK_NULL_VOID(groupPattern);
    std::list<RefPtr<FrameNode>> children;
    itemNode->GenerateOneDepthAllFrame(children);
    for (const auto& child : children) {
        auto childListItemPattern = child->GetPattern<ListItemPattern>();
        if (childListItemPattern) {
            childListItemPattern->SetNeedReserveEditModeCheckBoxSpace(enabled && needReserveCheckBoxSpace);
            childListItemPattern->SetEditModeEnabled(enabled);
        }
    }
}

void SetEditModeForListItemOrGroup(
    const RefPtr<FrameNode>& itemNode, bool enabled, bool needReserveCheckBoxSpace)
{
    SetEditModeForListItemOrGroup(AceType::RawPtr(itemNode), enabled, needReserveCheckBoxSpace);
}

RefPtr<FrameNode> GetListTargetFrameNode(
    const RefPtr<FrameNode>& listFrameNode, const RefPtr<FrameNode>& curFrameNode)
{
    CHECK_NULL_RETURN(listFrameNode, nullptr);
    CHECK_NULL_RETURN(curFrameNode, nullptr);
    auto frameNode = curFrameNode;
    auto parent = frameNode->GetAncestorNodeOfFrame(false);
    while (parent && parent != listFrameNode) {
        frameNode = parent;
        parent = frameNode->GetAncestorNodeOfFrame(false);
    }
    return parent == listFrameNode ? frameNode : nullptr;
}
} // namespace

std::optional<float> GetListAccessibilityCenterLimitMoveOffset(
    const RefPtr<FrameNode>& listFrameNode, const RefPtr<FrameNode>& curFrameNode, const MoveOffsetParam& param)
{
    CHECK_NULL_RETURN(listFrameNode, std::nullopt);
    auto listPattern = listFrameNode->GetPattern<ListPattern>();
    CHECK_NULL_RETURN(listPattern, std::nullopt);
    if (listPattern->GetScrollSnapAlign() != ScrollSnapAlign::CENTER) {
        return std::nullopt;
    }
    auto targetFrameNode = GetListTargetFrameNode(listFrameNode, curFrameNode);
    CHECK_NULL_RETURN(targetFrameNode, std::nullopt);

    float startPos = 0.0f;
    float endPos = 0.0f;
    if (!GetNodeRangeInParent(listFrameNode, targetFrameNode, param, startPos, endPos)) {
        return std::nullopt;
    }
    float targetPos = (startPos + endPos) / 2.0f - listPattern->GetMainContentSize() / 2.0f;
    return GetMoveOffsetFromTargetPos(targetPos);
}

// Just used for only read
PaddingPropertyF* GetPaddingFromHost(RefPtr<FrameNode> node)
{
    CHECK_NULL_RETURN(node, nullptr);
    auto geometryNode = node->GetGeometryNode();
    if (geometryNode) {
        return geometryNode->GetPadding().get();
    }
    return nullptr;
}

ListPattern::~ListPattern()
{
    ResetScrollPlaceholder();
}

void ListPattern::SetScrollPlaceholder(ScrollPlaceholderProvider&& provider)
{
    // Provider replacement bumps the host fact implicitly: pending real-build tasks
    // carry the host node id and are cancelled below, already-created real nodes
    // stay under the normal component management, and unfilled placeholder slots
    // rebuild through the existing path. syncLoad keeps its semantics: prediction
    // only ever defers builds the lazy path would have deferred as well.
    scrollPlaceholderProvider_ = std::move(provider);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    if (!scrollPlaceholderProvider_) {
        ResetScrollPlaceholder();
        return;
    }
    auto* context = host->GetContext();
    if (context) {
        const auto& manager = context->GetOrCreateScrollPlaceholderManager();
        if (manager) {
            // Selector replacement invalidates in-flight placeholder work of this
            // host; the new provider's decisions start from a clean queue.
            manager->CancelHostRealBuilds(host->GetId(), ScrollPlaceholderCancelReason::RE_REGISTER);
            manager->SetPostFlushCallback(host->GetId(),
                [weak = AceType::WeakClaim(this)] {
                    auto pattern = weak.Upgrade();
                    if (pattern) {
                        pattern->SweepStaleScrollPlaceholderShells();
                    }
                });
        }
    }
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
}

void ListPattern::ResetScrollPlaceholder()
{
    scrollPlaceholderProvider_ = nullptr;
    // Host reset/destroy: retire every mounted placeholder shell (unmount +
    // content back to the pool); unfilled slots rebuild through the existing path.
    for (auto& [index, info] : scrollPlaceholderItems_) {
        RetireScrollPlaceholderShell(info.shell, info.templateId);
    }
    scrollPlaceholderItems_.clear();
    for (auto& [shell, templateId] : retiringPlaceholderShells_) {
        // Shells of committed items awaiting the layout-round reconcile are mounted
        // too; the reset must retire them, not just forget them.
        RetireScrollPlaceholderShell(shell, templateId);
    }
    retiringPlaceholderShells_.clear();
    SweepOrphanPlaceholderShells();
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto* context = host->GetContext();
    CHECK_NULL_VOID(context);
    const auto& manager = context->GetOrCreateScrollPlaceholderManager();
    manager->ClearPostFlushCallback(host->GetId());
    CHECK_NULL_VOID(manager);
    // Pending placeholder real-builds of this host turn stale immediately; the
    // manager never calls back into a detached pattern.
    manager->CancelHostRealBuilds(host->GetId(), ScrollPlaceholderCancelReason::HOST_RESET);
}
namespace {
// The instance subtree is built offline (isolated view stack at registration or a
// background clone): every node still carries the default inactive flag, and
// FrameNode::SetActive - unlike the UINode base - activates only the node itself.
// An inactive subtree is dropped from layout participation and render sync
// (SetRerenderable gates on IsActive): a shell subtree left inactive renders
// blank inside the sized shell. Activate the whole subtree on mount.
void ActivatePlaceholderSubtree(const RefPtr<UINode>& node)
{
    auto frame = AceType::DynamicCast<FrameNode>(node);
    if (frame) {
        frame->SetActive(true);
    }
    for (const auto& child : node->GetChildren()) {
        ActivatePlaceholderSubtree(child);
    }
}

// Offline-built instance subtrees also never went through the pipeline dirty flow
// (their patterns never ran OnModifyDone). In the node-as-wrapper architecture the
// list algorithm drives the shell node itself through FrameNode::Measure, which
// covers the whole subtree; the earlier extra dirty mark on the instance root is
// no longer needed and only caused a redundant standalone layout round.

// Post-layout state of one live shell for diagnostics: distinguishes "content
// never mounted" (none), "content never measured" (zero-size content) and
// "measured but not painted" (non-zero size; shellRs/contentRs report whether each
// node ever entered the render-tree lifecycle via AttachToRenderTree).
// The attach-gate contrast fields: isPendingState_ and painting are independent
// gates — painting needs a slot in the host rebuild's collected children plus a
// live RS node (GetChildrenRSNodes silently drops children whose render context
// has none), while isPendingState_ only propagates from hosts that already carry
// it. The realPending/realRsNode contrast against a built neighbor item separates
// the gate layers in one line: realPending=0 → the pending-state metric is inert
// on this pipeline; shellRsNode=0 while realRsNode=1 → the shell holds no RS node;
// both 1 while the shell stays invisible → collection exclusion.
// RS-node probe: 1 = render context holds a live RS node, 0 = none (the
// GetChildrenRSNodes drop condition), -1 = probe unavailable in this build
// (host TDD: mocked render layer, no Rosen headers).
int32_t ProbeRsNodeState(const RefPtr<FrameNode>& node)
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

// Placeholder shell: a plain ListItem carrying only the placeholder visual
// subtree (template instance) or just the suggested size - no swipe/sticky
// business logic, no business events by construction. The shell node type keeps
// a zero FrameCount so host-level child-slot enumerations never count it as an
// item (index-space integrity, see ScrollPlaceholderShellNode).
RefPtr<FrameNode> CreatePlaceholderShellNode(
    const ScrollPlaceholderOptions& options, const RefPtr<ScrollPlaceholderManager>& manager)
{
    auto shell = ScrollPlaceholderShellNode::CreateScrollPlaceholderShellNode(V2::SCROLL_PLACEHOLDER_SHELL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<ListItemPattern>(nullptr, V2::ListItemStyle::NONE));
    CHECK_NULL_RETURN(shell, nullptr);
    // Distinguish the three content-less shell causes in the mount log: a
    // size-only default shell is a designed provider choice, the other two are
    // wiring anomalies (acquire failures log on the manager side).
    if (options.id.empty()) {
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder size-only default shell mounted: provider returned no template id");
    } else if (!manager->IsTemplateRegistered(options.id)) {
        TAG_LOGW(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder shell mounted without template content: templateId=%{public}s "
            "is not registered (check the provider id matches PlaceholderRegister.register)",
            options.id.c_str());
    } else {
        auto instance = manager->AcquireTemplateInstance(options.id);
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
    }
    if (options.size.has_value()) {
        // Options carry unit-preserving Dimensions (bridges map plain numbers to vp;
        // strings keep PERCENT/PX/...). Pass through untranslated so PERCENT resolves
        // against the List cross-axis constraint at measure.
        // The scroll_placeholder_types.h contract — invalid dimensions are ignored in
        // favor of the component's own estimate — is enforced here: the layout chain
        // clamps a negative ideal size to 0 and passes a NaN through untouched, so a
        // non-finite or non-positive value never reaches the ideal size at all.
        // A finite raw value can still overflow at px normalization (e.g.
        // Number.MAX_VALUE vp: NormalizeToPx x density then static_cast<float> yields
        // +Infinity) and poison the List scroll geometry, so those dimensions are
        // dropped too. percentReference 0 keeps PERCENT finite (it still resolves
        // against the List cross-axis at measure); a nullopt px (calc without rpnexp)
        // stays on the existing passthrough path.
        auto isValidDimension = [&shell](const Dimension& dim) {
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
            if (isValidDimension(width)) {
                idealSize.SetWidth(CalcLength(width));
                hasUsableDimension = true;
            } else {
                TAG_LOGW(AceLogTag::ACE_SCROLL,
                    "ScrollPlaceholder suggested size dropped as unusable: dim=%{public}s", width.ToString().c_str());
            }
        }
        if (options.size->height.has_value()) {
            const auto& height = options.size->height.value();
            if (isValidDimension(height)) {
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
    // Node-as-wrapper: the list algorithm will drive this shell through
    // FrameNode::Measure directly. The measure flag is consumed by that first
    // measure (CheckNeedMeasure in the item loop), so it is set once here — later
    // layout rounds keep returning the shell without re-measuring it.
    shell->GetLayoutProperty()->UpdatePropertyChangeFlag(PROPERTY_UPDATE_MEASURE);
    return shell;
}

// Mounted as a direct child of the List host, like other non-item direct
// children; indexing is unaffected (syntax proxies own index resolution).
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
    // actually runs. Schedule it after layout — the host
    // rebuild enters the shell into the host's RS tree (ProcessRenderTreeDiff
    // -> AttachToRenderTree), the shell rebuild enters the content into the
    // shell's RS tree (the shell's frameChildren_ only fill during its own
    // rebuild, so skipping it would strand the content one level down).
    // All shells of a frame mount during the layout pass and the tasks drain
    // after it, so the FIRST host rebuild of a drain already collects every
    // pending shell: no force-mark on the host here, its natural
    // needSyncRenderTree_ flag (set by AddChild) dedups the remaining tasks
    // to a one-line guard, instead of N full host rebuilds for N shells.
    // The shell rebuild stays per-shell — nothing else ever consumes a
    // shell's own flag, so it is force-marked here.
    auto weakHost = AceType::WeakClaim(AceType::RawPtr(host));
    auto weakShell = AceType::WeakClaim(AceType::RawPtr(shell));
    context->AddAfterLayoutTask([weakHost, weakShell]() {
        auto host = weakHost.Upgrade();
        auto shell = weakShell.Upgrade();
        if (!host || !shell) {
            return;
        }
        // Framework pattern (z-index path, RosenRenderContext::OnZIndexUpdate): the
        // rebuild must be preceded by MarkNeedSyncRenderTree — the flag set at AddChild
        // may already have been consumed by a mid-layout rebuild, and a bare rebuild
        // silently no-ops on the stale flag.
        host->MarkNeedSyncRenderTree();
        host->RebuildRenderContextTree();
        shell->MarkNeedSyncRenderTree();
        shell->RebuildRenderContextTree();
    });
}
} // namespace

// Two-stage budget decision for one not-yet-built index: the provider callback
// crosses into ArkTS (VM entry + object marshalling),
// so it must only run under real budget pressure. Stage 1 predicts with the
// empty-templateId component-aggregate estimate — no JS. Light load / no vsync anchor
// keeps the synchronous build path without the provider ever being consulted. Stage 2,
// under pressure only, asks the item provider (nullopt keeps the synchronous path) and
// the template-specific estimate may flip the decision back to BUILD_REAL_NOW
// (per-template precision is preserved for the final decision and the flush queue).
// Returns the provider options when the index should defer to a placeholder.
std::optional<ScrollPlaceholderOptions> ListPattern::PredictScrollPlaceholderDefer(
    const RefPtr<ScrollPlaceholderManager>& manager, const RefPtr<FrameNode>& host, int32_t index)
{
    // Placeholder deferral is a scroll-time feature. The initial viewport (no scroll
    // event yet) and a settled list must always build real items: deferring there
    // mounts invisible shells the real-build queue can never deliver on (the startup
    // frame is the one frame that is guaranteed to be over budget).
    constexpr int64_t SCROLL_ACTIVE_WINDOW_NS = 200000000; // 200ms, covers fling frame gaps
    int64_t nowNs = GetSysTimestamp();
    if (lastScrollCallbackNs_ <= 0 || nowNs - lastScrollCallbackNs_ > SCROLL_ACTIVE_WINDOW_NS) {
        return std::nullopt;
    }
    ScrollPlaceholderPredictParams params;
    params.componentType = ScrollPlaceholderComponentType::LIST;
    params.hostNodeId = host->GetId();
    params.index = index;
    params.cacheBuild = false;
    auto deadline = manager->GetVsyncDerivedFrameDeadlineNs();
    if (manager->Predict(params, deadline).decision != ScrollPlaceholderDecision::USE_PLACEHOLDER) {
        return std::nullopt;
    }
    auto options = scrollPlaceholderProvider_(index);
    if (!options.has_value()) {
        return std::nullopt;
    }
    params.templateId = options->id;
    if (manager->Predict(params, deadline).decision != ScrollPlaceholderDecision::USE_PLACEHOLDER) {
        return std::nullopt;
    }
    return options;
}

RefPtr<FrameNode> ListPattern::CreateScrollPlaceholderShell(int32_t index)
{
    // Component call-site decision: called from the List layout child
    // acquisition for a not-yet-built visible index. Predicts with the remaining
    // frame budget before the real builder would run; on USE_PLACEHOLDER mounts a
    // placeholder shell on the List host and defers the real build into the
    // pipeline framed queue. Returns null to keep the existing acquisition.
    CHECK_NULL_RETURN(scrollPlaceholderProvider_, nullptr);
    auto host = GetHost();
    CHECK_NULL_RETURN(host, nullptr);
    if (scrollPlaceholderItems_.find(index) != scrollPlaceholderItems_.end()) {
        // Safety: never stack a second placeholder on the same index.
        return scrollPlaceholderItems_[index].shell;
    }
    if (index < 0 || index >= host->GetTotalChildCount()) {
        return nullptr;
    }
    // Deferral-blind built-probe (UINode window walk, no FrameProxy): once a deferral
    // for this index is recorded, the index acquisition itself resolves to the shell,
    // so the plain GetChildByIndex here would mistake our own shell for a real child.
    if (host->GetFrameNodeChildByIndexWithoutBuild(static_cast<uint32_t>(index))) {
        // The real child at this index is already built (a committed real-build or a
        // normal-path rebuild): never place a placeholder over it.
        return nullptr;
    }
    auto* context = host->GetContext();
    CHECK_NULL_RETURN(context, nullptr);
    const auto& manager = context->GetOrCreateScrollPlaceholderManager();
    CHECK_NULL_RETURN(manager, nullptr);
    auto options = PredictScrollPlaceholderDefer(manager, host, index);
    CHECK_NULL_RETURN(options.has_value(), nullptr);

    auto shell = CreatePlaceholderShellNode(*options, manager);
    CHECK_NULL_RETURN(shell, nullptr);
    MountPlaceholderShellOnHost(host, shell);
    ACE_SCOPED_TRACE("ScrollPlaceholder::Defer hostId:%d index:%d", host->GetId(), index);

    ScrollPlaceholderItemInfo info;
    info.shell = shell;
    info.templateId = options->id;
    if (!info.templateId.empty()) {
        auto snapshot = manager->LookupTemplateForCreate(info.templateId);
        info.templateGen = snapshot.has_value() ? snapshot->generation : 0;
    }
    scrollPlaceholderItems_[index] = info;
    mountedPlaceholderShells_[shell] = info.templateId;
    // Acquisition substitution table: FrameProxy::GetFrameNodeByIndex
    // resolves this index to the shell until the real build commits and clears it.
    manager->RecordDeferral(host->GetId(), index, shell);
    ScrollPlaceholderPredictParams params;
    params.componentType = ScrollPlaceholderComponentType::LIST;
    params.templateId = options->id;
    params.hostNodeId = host->GetId();
    params.index = index;
    params.cacheBuild = false;
    EnqueueScrollPlaceholderRealBuild(manager, params, info.templateGen);
    return shell;
}

void ListPattern::EnqueueScrollPlaceholderRealBuild(
    const RefPtr<ScrollPlaceholderManager>& manager,
    const ScrollPlaceholderPredictParams& params, uint64_t templateGen)
{
    auto weak = WeakClaim(this);
    manager->EnqueueRealBuild(params, templateGen,
        [weak, index = params.index]() -> bool {
            auto pattern = weak.Upgrade();
            CHECK_NULL_RETURN(pattern, false);
            return pattern->CommitScrollPlaceholderRealBuild(index);
        },
        ScrollPlaceholderRealBuildPriority::VISIBLE);
}

void ListPattern::PrepareScrollPlaceholderForAcquisition(int32_t index)
{
    // Decision-side pre-check for the FrameProxy acquisition substitution: predicts
    // with the remaining frame budget and, on defer, mounts the shell and records the
    // deferral. The wrapper substitution is deliberately NOT done here — the normal
    // acquisition right after this call flows through GetOrCreateChildByIndex ->
    // FrameProxy::GetFrameNodeByIndex, which resolves the deferral so the shell picks
    // up the same skip-flag inheritance and activation as a real item.
    CreateScrollPlaceholderShell(index);
}

bool ListPattern::HasScrollPlaceholderItem(int32_t index) const
{
    return scrollPlaceholderItems_.find(index) != scrollPlaceholderItems_.end();
}

namespace {
// Placeholder commit/sweep visibility margin: covers typical cachedCount prefetch
// bands without consulting each component's cached-count plumbing. A deferred build
// whose index fell outside the window is dropped — the index falls back to the normal
// acquisition and re-defers on demand if the user scrolls back.
constexpr int32_t SCROLL_PH_RANGE_MARGIN = 10;

bool InScrollPhVisibleRange(int32_t start, int32_t end, int32_t index)
{
    if (start < 0 || end < 0 || index < 0) {
        return true; // range unknown (pre-first-layout): fail open
    }
    return index >= start - SCROLL_PH_RANGE_MARGIN && index <= end + SCROLL_PH_RANGE_MARGIN;
}
} // namespace

bool ListPattern::CommitScrollPlaceholderRealBuild(int32_t index)
{
    // Framed real-build closure (UI thread, pipeline OnIdle flush). The real item
    // is produced by the existing build-style acquisition — the syntax layer path
    // is untouched — and enters the tree there; the replacement completes with
    // the next local remeasure (List's existing item-size anchor rules), after
    // which the shell is retired (ReconcileScrollPlaceholderItems).
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    auto iter = scrollPlaceholderItems_.find(index);
    if (iter == scrollPlaceholderItems_.end()) {
        return false;
    }
    auto* context = host->GetContext();
    const auto& manager = context ? context->GetOrCreateScrollPlaceholderManager() : nullptr;
    // Drop the acquisition deferral FIRST: the real acquisition below must resolve
    // through FrameProxy's normal path, not back into this shell.
    if (manager) {
        manager->ClearDeferral(host->GetId(), index);
    }
    if (index < 0 || index >= host->GetTotalChildCount()) {
        // Data shrank below this index: drop the placeholder, never mount.
        RetireScrollPlaceholderShell(iter->second.shell, iter->second.templateId);
        scrollPlaceholderItems_.erase(iter);
        return false;
    }
    // Visibility guard: a storm can leave a task queued for an index the viewport has
    // long left behind (the queue itself has no scroll-position cleanup). Committing
    // it would mount a full off-screen item and force a host re-measure for content
    // the user may never revisit; retire the shell — the index re-defers through the
    // normal path if the user scrolls back.
    if (!InScrollPhVisibleRange(startIndex_, endIndex_, index)) {
        RetireScrollPlaceholderShell(iter->second.shell, iter->second.templateId);
        scrollPlaceholderItems_.erase(iter);
        return false;
    }
    // A real child already present at the index (built through the normal path
    // after a data change): keep it, retire the placeholder. Deferral-blind probe —
    // plain GetChildByIndex would still see this index's own shell without the
    // clear above, and any other deferred index must not resolve here either.
    if (host->GetFrameNodeChildByIndexWithoutBuild(static_cast<uint32_t>(index))) {
        RetireScrollPlaceholderShell(iter->second.shell, iter->second.templateId);
        scrollPlaceholderItems_.erase(iter);
        return false;
    }
    ACE_SCOPED_TRACE("ScrollPlaceholder::BuildReal hostId:%d index:%d", host->GetId(), index);
    // Take the entry out FIRST: the acquisition below re-enters
    // CreateScrollPlaceholderShell, whose dedup check must not resolve to our own shell.
    ScrollPlaceholderItemInfo info = iter->second;
    scrollPlaceholderItems_.erase(iter);
    auto realWrapper = host->GetOrCreateChildByIndex(static_cast<uint32_t>(index), true);
    if (!realWrapper) {
        // The queue task is consumed either way: retire the orphan shell so future
        // acquisitions take the normal path instead of hitting the shell forever.
        RetireScrollPlaceholderShell(info.shell, info.templateId);
        return false;
    }
    // Transaction: the real node is in the tree; the remeasure re-lays the item
    // range (anchors follow the existing item-size change rules). The shell stays
    // mounted until that layout completes, then the reconcile retires it (content
    // back to the pool, shell unmounted outside the transaction).
    // Retire the shell NOW, in the same idle flush. The flush runs outside the
    // layout transaction, so the structural removal (children list mutation,
    // content back to the pool) is safe here, and the real item paints correctly
    // from its first frame — observed on device: during a load-heavy fling decay
    // the committed rows rendered complete while their shells still overlapped
    // them, because the deferred retirement waited for a later layout round that
    // measure breaks stretched out over several frames. Keeping the shell
    // mounted only ever produced placeholder-over-real frames.
    RetireScrollPlaceholderShell(info.shell, info.templateId);
    // The stale-shell drain runs from the manager's post-flush hook (registered
    // in SetScrollPlaceholder), right after each flush iteration at frame
    // cadence — see SweepStaleScrollPlaceholderShells.
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
    return true;
}

void ListPattern::SweepStaleScrollPlaceholderShells()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto* context = host->GetContext();
    const auto& manager = context ? context->GetOrCreateScrollPlaceholderManager() : nullptr;
    CHECK_NULL_VOID(manager);
    int32_t examined = 0;
    int32_t retired = 0;
    for (auto iter = scrollPlaceholderItems_.begin(); iter != scrollPlaceholderItems_.end();) {
        ++examined;
        const bool realExists =
            host->GetFrameNodeChildByIndexWithoutBuild(static_cast<uint32_t>(iter->first)) != nullptr;
        const bool outOfWindow = !InScrollPhVisibleRange(startIndex_, endIndex_, iter->first);
        if (!realExists && !outOfWindow) {
            ++iter;
            continue;
        }
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "idle sweep retire idx=%{public}d realExists=%{public}d outOfWindow=%{public}d",
            iter->first, static_cast<int32_t>(realExists), static_cast<int32_t>(outOfWindow));
        ++retired;
        if (outOfWindow) {
            manager->CancelRealBuildTask(host->GetId(), iter->first,
                ScrollPlaceholderCancelReason::OUT_OF_RANGE);
        }
        RetireScrollPlaceholderShell(iter->second.shell, iter->second.templateId);
        iter = scrollPlaceholderItems_.erase(iter);
    }
    if (examined > 0) {
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "idle sweep ran: examined=%{public}d retired=%{public}d", examined, retired);
    }
}

void ListPattern::RetireScrollPlaceholderShell(const RefPtr<FrameNode>& shell, const std::string& templateId)
{
    CHECK_NULL_VOID(shell);
    // The structural removal below only reaches the RS render tree through a later
    // host RebuildRenderContextTree — RemoveChild/DetachFromMainTree raise the sync
    // flag, and no consumer is guaranteed to pick it up for the shell within the
    // same frame (the mirror note in scroll_placeholder_shell_mount.h
    // MountPlaceholderShellOnHost documents the same gap from the mount side).
    // Until that rebuild runs, the retired shell's RS node keeps painting at its
    // last-synced geometry, surfacing as one-frame placeholder-over-real overlap
    // ghosts while the decay replacement phase retires shells at frame cadence.
    // Hide the render output at the context level instead: the opacity update rides
    // the modifier path straight onto the RS node and takes effect in the next
    // submitted transaction no matter when the structural sync lands (same pattern
    // as menu_wrapper_pattern's instant hide). Shells are one-shot nodes — the
    // instance pool only ever recycles content subtrees — so the hide never needs
    // revoking.
    auto renderContext = shell->GetRenderContext();
    if (renderContext) {
        renderContext->UpdateOpacity(0.0);
        shell->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
    }
    mountedPlaceholderShells_.erase(shell);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto* context = host->GetContext();
    const auto& manager = context ? context->GetOrCreateScrollPlaceholderManager() : nullptr;
    // Retirement funnel for every path (commit drops, reconcile drops, the retiring
    // list and the orphan sweep): drop any deferral still pointing at this shell so
    // the index resolves through the normal acquisition again.
    if (manager) {
        manager->RemoveDeferralsByShell(host->GetId(), shell);
    }
    // Return the template content subtree to the per-template instance pool —
    // the expensive part (builder/clone) — and drop the cheap shell.
    bool contentPooled = false;
    if (!templateId.empty() && shell->GetChildren().size() == 1) {
        if (manager) {
            auto content = shell->GetChildren().front();
            shell->RemoveChild(content);
            manager->CacheTemplateInstance(templateId, content);
            contentPooled = true;
        }
    }
    if (!templateId.empty() && !contentPooled && !shell->GetChildren().empty()) {
        // Content existed but missed the pool (unexpected child count or no manager):
        // it degrades to the re-clone cost path; log to make pool anomalies visible.
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder content dropped without pooling: children=%{public}d, templateId=%{public}s",
            static_cast<int32_t>(shell->GetChildren().size()), templateId.c_str());
    }
    host->RemoveChild(shell);
    shell->DetachFromMainTree();
}

void ListPattern::SweepScrollPlaceholderOutOfRange(int32_t start, int32_t end)
{
    // Scroll-driven hygiene for the framed real-build queue: a fast fling can defer
    // more items than the viewport will ever revisit. Queued tasks whose index left
    // the window (plus margin) can no longer render near the user — drop the task and
    // retire the shell so the index falls back to the normal acquisition. Without
    // this the backlog drains for minutes, building items the user has long passed.
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto* context = host->GetContext();
    const auto& manager = context ? context->GetOrCreateScrollPlaceholderManager() : nullptr;
    CHECK_NULL_VOID(manager);
    manager->SetHostVisibleRange(host->GetId(), start, end);
    for (auto iter = scrollPlaceholderItems_.begin(); iter != scrollPlaceholderItems_.end();) {
        const int32_t index = iter->first;
        if (InScrollPhVisibleRange(start, end, index)) {
            ++iter;
            continue;
        }
        manager->CancelRealBuildTask(host->GetId(), index, ScrollPlaceholderCancelReason::OUT_OF_RANGE);
        RetireScrollPlaceholderShell(iter->second.shell, iter->second.templateId);
        iter = scrollPlaceholderItems_.erase(iter);
    }
}

void ListPattern::SyncScrollPlaceholderShellCoverage(int32_t index, ScrollPlaceholderItemInfo& info)
{
    // Runs on UI-thread layout rounds only, from ReconcileScrollPlaceholderItems
    // right after the layout swap: by then itemPosition_ mirrors exactly the
    // indices the just-finished round's fill loops covered, and List applies a
    // scroll offset by re-laying exactly those entries
    // (ListLayoutAlgorithm::Layout: per entry, frame position = content position -
    // currentOffset_). A shell whose index left that coverage (the fill loops
    // moved past it during a fast scroll) never gets repositioned - its node keeps
    // the last-synced host-space position, an on-screen stale position it keeps
    // painting while the real rows scroll past (the zero-frame-count shell is
    // invisible to the index-space recycling that reclaims real items), until its
    // retirement (flush/commit cadence) catches up several layout rounds later.
    // Suppress the render output for exactly that window - same mechanism as the
    // retirement hide: the opacity update rides the modifier path onto the RS node
    // and lands in the same frame's render flush, so the frozen shell paints no
    // stale-geometry frame at all. Restore as soon as coverage returns: the round
    // that covers the index again also re-positions it. Idempotent - only
    // transitions flip the render dirty flag.
    const auto& shell = info.shell;
    CHECK_NULL_VOID(shell);
    auto renderContext = shell->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    const bool covered = itemPosition_.find(index) != itemPosition_.end();
    if (covered != info.frozenHidden) {
        return;
    }
    if (covered) {
        info.frozenHidden = false;
        renderContext->UpdateOpacity(1.0);
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder shell coverage-restored: index=%{public}d", index);
    } else {
        info.frozenHidden = true;
        renderContext->UpdateOpacity(0.0);
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder shell frozen-hidden: index=%{public}d", index);
    }
    shell->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
}

void ListPattern::ReconcileScrollPlaceholderItems(int32_t layoutStart, int32_t layoutEnd)
{
    // Layout-round reconcile: placeholders whose index already holds a
    // real child (normal-path rebuild after data change) or fell out of the
    // just-finished layout round's window are dropped; shells of committed
    // items are retired after the replacement layout finished (removed
    // outside the transaction, per the commit ordering). The out-of-window
    // drop runs before the frame reaches the screen: an index the fill loops
    // no longer visit keeps its shell geometry frozen at stale viewport
    // coordinates, so a scrollbar jump would otherwise paint the previous
    // window's shells on top of the new content until a later event-path
    // sweep (ProcessEvent) caught up.
    // The out-of-window drop keeps the ±SCROLL_PH_RANGE_MARGIN band on purpose
    // (commit visibility guard / cache-band prefetch), so during a fast fling a
    // frozen shell can stay pending inside that band for several layout rounds
    // — each round painting it at its frozen on-screen position while the real
    // rows scroll past (the device overlap frames). The coverage sync below
    // closes that visual window: a shell the current round's fill loops no
    // longer cover (its index left itemPosition_) never paints stale geometry
    // even while it keeps waiting in the band.
    // The orphan sweep at the end also runs with both tables empty: an empty
    // table with a mounted shell is exactly the residual it exists to catch.
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    int32_t totalCount = host->GetTotalChildCount();
    auto* context = host->GetContext();
    const auto& manager = context ? context->GetOrCreateScrollPlaceholderManager() : nullptr;
    // -1/-1 (empty itemPosition_, pre-first-layout) means unknown coverage:
    // fail open like the window range below and leave every shell as-is.
    const bool coverageKnown = layoutStart >= 0 && layoutEnd >= 0;
    for (auto iter = scrollPlaceholderItems_.begin(); iter != scrollPlaceholderItems_.end();) {
        if (iter->second.shell) {
            LogScrollPlaceholderShellState(host, iter->first, iter->second.shell);
        }
        if (coverageKnown) {
            SyncScrollPlaceholderShellCoverage(iter->first, iter->second);
        }
        bool outOfWindow = !InScrollPhVisibleRange(layoutStart, layoutEnd, iter->first);
        bool drop = iter->first >= totalCount ||
            (host->GetFrameNodeChildByIndexWithoutBuild(static_cast<uint32_t>(iter->first)) != nullptr);
        if (drop || outOfWindow) {
            if (outOfWindow && manager) {
                // Mirror the event-path sweep: the queued real-build of an index
                // the layout window left behind is dropped with the shell.
                manager->CancelRealBuildTask(host->GetId(), iter->first,
                    ScrollPlaceholderCancelReason::OUT_OF_RANGE);
            }
            RetireScrollPlaceholderShell(iter->second.shell, iter->second.templateId);
            iter = scrollPlaceholderItems_.erase(iter);
        } else {
            ++iter;
        }
    }
    for (auto& [shell, templateId] : retiringPlaceholderShells_) {
        RetireScrollPlaceholderShell(shell, templateId);
    }
    retiringPlaceholderShells_.clear();
    SweepOrphanPlaceholderShells();
}

void ListPattern::SweepOrphanPlaceholderShells()
{
    // Shells carry a zero frame count, so index-based cleanup (data shrink child
    // removal, syntax rebuilds) never touches them: every retirement goes through
    // the two tables. This sweep closes the residual path — a shell still mounted
    // on the host (per the mounted-shell registry) that neither table tracks (a
    // missed erase/retire somewhere) is retired here, with the template id from the
    // registry so the content still finds its way back to the instance pool.
    if (mountedPlaceholderShells_.empty()) {
        return;
    }
    std::set<const FrameNode*> tracked;
    for (const auto& [index, info] : scrollPlaceholderItems_) {
        if (info.shell) {
            tracked.insert(AceType::RawPtr(info.shell));
        }
    }
    for (const auto& [shell, templateId] : retiringPlaceholderShells_) {
        if (shell) {
            tracked.insert(AceType::RawPtr(shell));
        }
    }
    std::vector<std::pair<RefPtr<FrameNode>, std::string>> orphans;
    for (const auto& [shell, templateId] : mountedPlaceholderShells_) {
        if (shell && tracked.find(AceType::RawPtr(shell)) == tracked.end()) {
            orphans.emplace_back(shell, templateId);
        }
    }
    for (const auto& [shell, templateId] : orphans) {
        TAG_LOGD(AceLogTag::ACE_SCROLL, "ScrollPlaceholder orphan shell swept: shellId=%{public}d",
            shell->GetId());
        RetireScrollPlaceholderShell(shell, templateId);
    }
}


RefPtr<LayoutProperty> ListPattern::CreateLayoutProperty()
{
    return MakeRefPtr<ListLayoutProperty>();
}

RefPtr<EventHub> ListPattern::CreateEventHub()
{
    return MakeRefPtr<ListEventHub>();
}

RefPtr<AccessibilityProperty> ListPattern::CreateAccessibilityProperty()
{
    return MakeRefPtr<ListAccessibilityProperty>();
}

void ListPattern::OnModifyDone()
{
    Pattern::OnModifyDone();
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto listLayoutProperty = host->GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_VOID(listLayoutProperty);
    auto axis = listLayoutProperty->GetListDirection().value_or(Axis::VERTICAL);
    if (axis != GetAxis()) {
        needReEstimateOffset_ = true;
        SetAxis(axis);
        ChangeAxis(host);
    }
    if (!GetScrollableEvent()) {
        AddScrollEvent();
        auto scrollableEvent = GetScrollableEvent();
        CHECK_NULL_VOID(scrollableEvent);
        scrollable_ = scrollableEvent->GetScrollable();
        if (scrollable_) {
            scrollable_->SetListSnapSpeed(listSnapSpeed_);
        }
#ifdef SUPPORT_DIGITAL_CROWN
        SetDigitalCrownEvent();
#endif
    }
    if (scrollable_) {
        scrollable_->SetIsAllowMouse(GetIsAllowMouse());
    }

    SetEdgeEffect();

    auto paintProperty = GetPaintProperty<ScrollablePaintProperty>();
    CHECK_NULL_VOID(paintProperty);
    if (paintProperty->GetScrollBarProperty()) {
        SetScrollBar(paintProperty->GetScrollBarProperty());
    }

    SetChainAnimation();
    if (multiSelectable_ && !isMouseEventInit_) {
        InitMouseEvent();
    }
    if (!multiSelectable_ && isMouseEventInit_) {
        UninitMouseEvent();
    }
    bool needSwipeSelect = GetEnableEditMode() || ShouldEnableTwoFingerSelect();
    if (needSwipeSelect && !swipeSelectPanEvent_) {
        InitSwipeSelectEvent();
    }
    if (!needSwipeSelect && swipeSelectPanEvent_) {
        UninitSwipeSelectEvent();
    }
    if (IsEditModeChanged()) {
        if (IsDefaultMultiSelectStyleEnabled()) {
            ApplyEditModeToVisibleItems();
        } else {
            RemoveEditModeFromItems();
        }
        ResetEditModeChanged();
    }
    UpdateBackPressCallback();
    auto focusHub = host->GetFocusHub();
    CHECK_NULL_VOID(focusHub);
    focusHub->SetFocusDependence(FocusDependence::CHILD);
    InitOnKeyEvent(focusHub);
    Register2DragDropManager();
    SetAccessibilityAction();
    auto fadingEdge = GetFadingEdge(paintProperty);
    auto overlayNode = host->GetOverlayNode();
    if (!overlayNode && fadingEdge) {
        CreateAnalyzerOverlay(host);
    }
}

bool ListPattern::GetIsAllowMouse() const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, ScrollablePattern::GetIsAllowMouse());
    auto listEventHub = host->GetEventHub<ListEventHub>();
    CHECK_NULL_RETURN(listEventHub, ScrollablePattern::GetIsAllowMouse());
    return listEventHub->GetOnItemDragStart() ? false : ScrollablePattern::GetIsAllowMouse();
}

bool ListPattern::GetFadingEdge(RefPtr<ScrollablePaintProperty>& paintProperty)
{
    auto defaultFadingEdge = false;
    if (!paintProperty->HasDefaultFadingEdge()) {
        auto host = GetHost();
        CHECK_NULL_RETURN(host, false);
        auto context = host->GetContextRefPtr();
        CHECK_NULL_RETURN(context, false);
        auto listTheme = context->GetTheme<ListTheme>();
        CHECK_NULL_RETURN(listTheme, false);
        defaultFadingEdge = GetAxis() == Axis::VERTICAL ? listTheme->GetFadingEdge()
                                                        : false;
        paintProperty->UpdateDefaultFadingEdge(defaultFadingEdge);
    } else {
        defaultFadingEdge = paintProperty->GetDefaultFadingEdge().value_or(false);
    }
    auto fadingEdge = paintProperty->GetFadingEdge().value_or(defaultFadingEdge);
    return fadingEdge;
}

void ListPattern::ChangeAxis(RefPtr<UINode> node)
{
    CHECK_NULL_VOID(node);
    auto children = node->GetChildren();
    for (const auto& child : children) {
        if (AceType::InstanceOf<FrameNode>(child)) {
            auto frameNode = AceType::DynamicCast<FrameNode>(child);
            CHECK_NULL_VOID(frameNode);
            auto listItemPattern = frameNode->GetPattern<ListItemPattern>();
            if (listItemPattern) {
                listItemPattern->ChangeAxis(GetAxis());
                continue;
            }
            auto listItemGroupPattern = frameNode->GetPattern<ListItemGroupPattern>();
            if (listItemGroupPattern) {
                listItemGroupPattern->SetAxisChanged(true);
                listItemGroupPattern->ResetLayoutedInfo();
                frameNode->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
                ChangeAxis(child);
            }
        } else {
            ChangeAxis(child);
        }
    }
}

bool ListPattern::HandleTargetIndex(bool isJump)
{
    if (isJump) {
        MarkDirtyNodeSelf();
        return true;
    }
    auto iter = itemPosition_.find(targetIndex_.value());
    if (iter == itemPosition_.end()) {
        ResetExtraOffset();
    } else if (!isLayoutListForFocus_) {
        // isLayoutListForFocus_ is true means only do Layout and do NOT call AnimateToTarget.
        AnimateToTarget(targetIndex_.value(), targetIndexInGroup_, scrollAlign_);
    }

    // AniamteToTarget does not need to update endIndex and startIndex in the first frame.
    targetIndex_.reset();
    targetIndexInGroup_.reset();
    isLayoutListForFocus_.reset();
    return false;
}

bool ListPattern::OnDirtyLayoutWrapperSwap(const RefPtr<LayoutWrapper>& dirty, const DirtySwapConfig& config)
{
    if (config.skipMeasure && config.skipLayout) {
        return false;
    }
    auto layoutAlgorithmWrapper = dirty->GetLayoutAlgorithm();
    CHECK_NULL_RETURN(layoutAlgorithmWrapper, false);
    auto listLayoutAlgorithm = DynamicCast<ListLayoutAlgorithm>(layoutAlgorithmWrapper->GetLayoutAlgorithm());
    CHECK_NULL_RETURN(listLayoutAlgorithm, false);
    auto scrollable = GetScrollable();
    if (scrollable) {
        scrollable->ResetDragUpdateDelta();
    }
    prevMeasureBreak_ = listLayoutAlgorithm->MeasureInNextFrame();
    if (!prevMeasureBreak_) {
        jumpIndexInGroup_.reset();
        jumpIndex_.reset();
    }
    itemPosition_ = listLayoutAlgorithm->GetItemPosition();
    // Scroll placeholder layout-round reconcile: retire shells whose replacement
    // layout finished, drop placeholders overtaken by real children and shells
    // whose index left this layout round's window (their frame geometry froze at
    // stale viewport coordinates the moment the fill loops stopped visiting them
    // — a scrollbar jump leaves such shells painted on screen until retired).
    ReconcileScrollPlaceholderItems(itemPosition_.empty() ? -1 : itemPosition_.begin()->first,
        itemPosition_.empty() ? -1 : itemPosition_.rbegin()->first);
    cachedItemPosition_ = listLayoutAlgorithm->GetCachedItemPosition();
    laneIdx4Divider_ = listLayoutAlgorithm->GetLaneIdx4Divider();
    maxListItemIndex_ = listLayoutAlgorithm->GetMaxListItemIndex();
    spaceWidth_ = listLayoutAlgorithm->GetSpaceWidth();
    auto predictSnapOffset = listLayoutAlgorithm->GetPredictSnapOffset();
    auto predictSnapEndPos = listLayoutAlgorithm->GetPredictSnapEndPosition();
    bool isJump = listLayoutAlgorithm->NeedEstimateOffset();
    auto lanesLayoutAlgorithm = DynamicCast<ListLanesLayoutAlgorithm>(layoutAlgorithmWrapper->GetLayoutAlgorithm());
    bool prevStackEnd = isStackFromEnd_;
    isStackFromEnd_ = listLayoutAlgorithm->GetStackFromEnd();
    if (lanesLayoutAlgorithm) {
        lanesLayoutAlgorithm->SwapLanesItemRange(lanesItemRange_);
        if (lanesLayoutAlgorithm->GetLanes() != lanes_) {
            needReEstimateOffset_ = true;
            auto item = swiperItem_.Upgrade();
            if (item) {
                item->ResetSwipeStatus();
            }
        }
        if (prevStackEnd != isStackFromEnd_) {
            lanesItemRange_.clear();
        }
        lanes_ = lanesLayoutAlgorithm->GetLanes();
        laneGutter_ = lanesLayoutAlgorithm->GetLaneGutter();
    } else {
        lanes_ = listLayoutAlgorithm->GetLanes();
    }
    float relativeOffset = UpdateTotalOffset(listLayoutAlgorithm, isJump);
    bool isNeedUpdateIndex = targetIndex_ ? HandleTargetIndex(isJump) : true;
    if (predictSnapOffset.has_value()) {
        if (scrollable_ && !(NearZero(predictSnapOffset.value()) && NearZero(scrollSnapVelocity_)) &&
            (!AnimateRunning() || lastSnapTargetIndex_.has_value())) {
            StartListSnapAnimation(predictSnapOffset.value(), scrollSnapVelocity_);
            if (snapTrigOnScrollStart_) {
                FireOnScrollStart();
            } else {
                scrollStop_ = false;
            }
        } else if (!snapTrigOnScrollStart_) {
            OnAnimateStop();
        }
        scrollSnapVelocity_ = 0.0f;
        predictSnapOffset_.reset();
        ResetLastSnapTargetIndex();
        snapTrigOnScrollStart_ = false;
    }
    if (predictSnapEndPos.has_value() && predictSnapEndPos_.has_value() &&
        !NearEqual(predictSnapEndPos.value(), predictSnapEndPos_.value())) {
        if (scrollable_) {
            scrollable_->UpdateScrollSnapEndWithOffset(predictSnapEndPos.value() - predictSnapEndPos_.value());
        }
    }
    predictSnapEndPos_ = predictSnapEndPos;

    if (isScrollEnd_) {
        FireAccessibilityScrollEndEvent();
        // AccessibilityEventType::SCROLL_END
        isScrollEnd_ = false;
    }
    currentDelta_ = 0.0f;
    isNeedCheckOffset_ = false;
    prevStartOffset_ = startMainPos_;
    prevEndOffset_ = endMainPos_ - contentMainSize_ + contentEndOffset_;
    contentMainSize_ = listLayoutAlgorithm->GetContentMainSize();
    contentStartOffset_ = listLayoutAlgorithm->GetContentStartOffset();
    contentEndOffset_ = listLayoutAlgorithm->GetContentEndOffset();
    startMainPos_ = listLayoutAlgorithm->GetStartPosition();
    endMainPos_ = listLayoutAlgorithm->GetEndPosition();
    startFixOffset_ = listLayoutAlgorithm->GetStartFixOffset();
    endFixOffset_ = listLayoutAlgorithm->GetEndFixOffset();
    crossMatchChild_ = listLayoutAlgorithm->IsCrossMatchChild();
    if (!prevMeasureBreak_) {
        auto endOffset = endMainPos_ - contentMainSize_ + contentEndOffset_;
        CheckScrollable();
        if (centerIndex_ != listLayoutAlgorithm->GetMidIndex(AceType::RawPtr(dirty))) {
            OnMidIndexChanged();
        }
        bool indexChanged = false;
        if (Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_TEN)) {
            if (isNeedUpdateIndex) {
                indexChanged = (startIndex_ != listLayoutAlgorithm->GetStartIndex(true)) ||
                            (endIndex_ != listLayoutAlgorithm->GetEndIndex(true)) ||
                            (centerIndex_ != listLayoutAlgorithm->GetMidIndex(AceType::RawPtr(dirty)));
            }
        } else {
            indexChanged = (startIndex_ != listLayoutAlgorithm->GetStartIndex(true)) ||
                (endIndex_ != listLayoutAlgorithm->GetEndIndex(true));
        }
        startIndexChanged_ = startIndex_ != listLayoutAlgorithm->GetStartIndex(true);
        endIndexChanged_ = endIndex_ != listLayoutAlgorithm->GetEndIndex(true);
        if (indexChanged) {
            startIndex_ = listLayoutAlgorithm->GetStartIndex(true);
            endIndex_ = listLayoutAlgorithm->GetEndIndex(true);
            centerIndex_ = listLayoutAlgorithm->GetMidIndex(AceType::RawPtr(dirty));
        }
        const auto* request = GetFastScrollRequest();
        if (request && !FallbackFastScroll() && !Positive(request->viewportSize)) {
            TryStartFastScroll();
        }
        if (!GetFastScrollRequest()) {
            fastScrollPreparation_.reset();
        }
        ProcessEvent(indexChanged, relativeOffset, isJump);
        HandleScrollBarOutBoundary();
        UpdateScrollBarOffset();
        if (config.frameSizeChange) {
            if (GetScrollBar() != nullptr) {
                GetScrollBar()->ScheduleDisappearDelayTask();
            }
        }
        bool sizeDiminished =
            !chainAnimation_ && IsOutOfBoundary(false) && (endOffset + relativeOffset - prevEndOffset_ < -0.1f);
        if (!GetCanStayOverScroll()) {
            CheckRestartSpring(sizeDiminished);
        }
        isInitialized_ = true;
    } else {
        ACE_SCOPED_TRACE("List MeasureInNextFrame");
        PostAsyncLoadTask();
    }
    DrivenRender(dirty);

    ChangeAnimateOverScroll();
    SetScrollSourceLayout(SCROLL_FROM_NONE);
    ResetAccessibilityScrollSourceIfIdle();
    MarkSelectedItems();
    UpdateListDirectionInCardStyle();
    snapTrigByScrollBar_ = false;
    ChangeCanStayOverScroll();
    CheckValidPredictItem();
    return true;
}

void ListPattern::CheckValidPredictItem()
{
    if (!predictLayoutParamV2_.has_value()) {
        predictItemTimes_.clear();
        return;
    }

    std::unordered_set<int32_t> currentFrameItems;
    currentFrameItems.reserve(predictLayoutParamV2_.value().items.size());
    for (auto& item : predictLayoutParamV2_.value().items) {
        currentFrameItems.insert(item.index);
    }

    for (auto it = predictItemTimes_.begin(); it != predictItemTimes_.end();) {
        int id = it->first;
        if (currentFrameItems.count(id)) {
            it->second++;
            if (it->second == DEFAULT_PREDICT_ERROR_TIMES) {
                EventReport::ReportScrollableErrorEvent("List", ScrollableErrorType::PRELOAD_ERROR,
                    "Infinite List Preloading");
            }
            currentFrameItems.erase(id);
            ++it;
        } else {
            it->second = 0;
            it = predictItemTimes_.erase(it);
        }
    }

    for (auto id : currentFrameItems) {
        predictItemTimes_[id] = 1;
    }
}

void ListPattern::UpdateListDirectionInCardStyle()
{
    if (isNeedToUpdateListDirection_) {
        auto layoutProperty = GetLayoutProperty<ListLayoutProperty>();
        layoutProperty->UpdateListDirection(Axis::VERTICAL);
        isNeedToUpdateListDirection_ = false;
    }
}

ScrollAlign ListPattern::GetInitialScrollAlign() const
{
    auto snapAlign = GetScrollSnapAlign();
    if (snapAlign == ScrollSnapAlign::CENTER) {
        return ScrollAlign::CENTER;
    } else if (isStackFromEnd_ && snapAlign == ScrollSnapAlign::START) {
        return ScrollAlign::END;
    }
    return ScrollAlign::START;
}

float ListPattern::CalculateTargetPos(float startPos, float endPos) const
{
    float topOffset = startPos;
    float bottomOffset = endPos - contentMainSize_;
    if (!IsScrollSnapAlignCenter()) {
        topOffset -= contentStartOffset_;
        bottomOffset += contentEndOffset_;
    }
    if (GreatOrEqual(topOffset, 0.0f) && LessOrEqual(bottomOffset, 0.0f)) {
        return 0.0f;
    }
    if ((NearEqual(topOffset, 0.0f) && GreatNotEqual(bottomOffset, 0.0f)) ||
        (LessNotEqual(topOffset, 0.0f) && NearEqual(bottomOffset, 0.0f))) {
        return 0.0f;
    }
    if (LessNotEqual(topOffset, 0.0f) && GreatNotEqual(bottomOffset, 0.0f)) {
        if (GreatOrEqual(std::abs(topOffset), std::abs(bottomOffset))) {
            return bottomOffset;
        } else {
            return topOffset;
        }
    }
    if (GreatNotEqual(std::abs(topOffset), std::abs(bottomOffset))) {
        return bottomOffset;
    } else if (LessNotEqual(std::abs(topOffset), std::abs(bottomOffset))) {
        return topOffset;
    } else {
        if (LessNotEqual(topOffset, 0.0f)) {
            return topOffset;
        } else {
            return bottomOffset;
        }
    }
    return 0.0f;
}

RefPtr<NodePaintMethod> ListPattern::CreateNodePaintMethod()
{
    auto listLayoutProperty = GetLayoutProperty<ListLayoutProperty>();
    V2::ItemDivider divider;
    if (!chainAnimation_ && listLayoutProperty->HasDivider()) {
        divider = listLayoutProperty->GetDivider().value();
    }
    auto axis = listLayoutProperty->GetListDirection().value_or(Axis::VERTICAL);
    auto layoutDirection = listLayoutProperty->GetNonAutoLayoutDirection();
    auto drawVertical = (axis == Axis::HORIZONTAL);
    auto drawDirection = (layoutDirection == TextDirection::RTL);
    auto paint = MakeRefPtr<ListPaintMethod>(divider, drawVertical, drawDirection, lanes_, spaceWidth_);
    if (drawDirection) {
        paint->SetDirection(true);
    }
    paint->SetScrollBar(GetScrollBar());
    paint->SetScrollBarOverlayModifier(GetScrollBarOverlayModifier());
    paint->SetTotalItemCount(maxListItemIndex_ + 1);
    auto scrollEffect = GetScrollEdgeEffect();
    if (scrollEffect && scrollEffect->IsFadeEffect()) {
        paint->SetEdgeEffect(scrollEffect);
    }
    auto host = GetHost();
    CHECK_NULL_RETURN(host, paint);
    const auto& geometryNode = host->GetGeometryNode();
    auto renderContext = host->GetRenderContext();
    CHECK_NULL_RETURN(renderContext, paint);
    auto frameRect = renderContext->GetPaintRectWithoutTransform();
    if (!listContentModifier_) {
        auto size = frameRect.GetSize();
        auto& padding = geometryNode->GetPadding();
        if (padding) {
            size.MinusPadding(*padding->left, *padding->right, *padding->top, *padding->bottom);
        }
        OffsetF offset = geometryNode->GetPaddingOffset() - geometryNode->GetFrameOffset();
        listContentModifier_ = AceType::MakeRefPtr<ListContentModifier>(offset, size);
    }
    listContentModifier_->SetIsNeedDividerAnimation(isNeedDividerAnimation_);
    paint->SetLaneGutter(laneGutter_);
    bool showCached = listLayoutProperty->GetShowCachedItemsValue(false);
    bool clip = !renderContext || renderContext->GetClipEdge().value_or(true);
    paint->SetItemsPosition(itemPosition_, cachedItemPosition_, noDividerItems_, showCached, clip);
    paint->SetLaneIdx(laneIdx4Divider_);
    paint->SetContentModifier(listContentModifier_);
    auto parentAdjust = geometryNode->GetParentAdjust().GetOffset().GetY();
    auto selfAdjust = geometryNode->GetSelfAdjust().GetOffset().GetY();
    paint->SetAdjustOffset(parentAdjust - selfAdjust);
    paint->UpdateBoundsRect(frameRect, clip);
    paint->SetSafeAreaExpand(safeAreaPad_);
    UpdateFadingEdge(paint);
    return paint;
}

VisibleContentInfo ListPattern::GetStartListItemIndex(const RefPtr<ListItemGroupPattern>& groupPattern)
{
    CHECK_NULL_RETURN(groupPattern, {});
    if (NearZero(startFixOffset_)) {
        return groupPattern->GetStartListItemIndex();
    }
    auto iter = itemPosition_.find(startIndex_);
    if (iter == itemPosition_.end()) {
        return groupPattern->GetStartListItemIndex();
    }
    float offset = -iter->second.startPos;
    if (endIndex_ == maxListItemIndex_ && endMainPos_ < contentMainSize_ - contentEndOffset_) {
        offset -= contentMainSize_ - contentEndOffset_ - endMainPos_;
    }
    return groupPattern->GetStartListItemIndex(offset);
}

VisibleContentInfo ListPattern::GetEndListItemIndex(const RefPtr<ListItemGroupPattern>& groupPattern)
{
    CHECK_NULL_RETURN(groupPattern, {});
    if (NearZero(endFixOffset_)) {
        return groupPattern->GetEndListItemIndex();
    }
    auto iter = itemPosition_.find(endIndex_);
    if (iter == itemPosition_.end()) {
        return groupPattern->GetEndListItemIndex();
    }
    float offset = contentMainSize_ - iter->second.startPos;
    if (startIndex_ == 0 && startMainPos_ > contentStartOffset_) {
        offset += startMainPos_ - contentStartOffset_;
    }
    return groupPattern->GetEndListItemIndex(offset);
}

bool ListPattern::UpdateStartListItemIndex()
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    auto count = host->GetChildTrueTotalCount();
    if (count == 0) {
        if (!Container::GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWENTY_SIX)) {
            return false;
        }
        if (startInfo_.index != -1) {
            startInfo_ = {-1, -1, -1};
            return true;
        }
        return false;
    }
    auto startWrapper = host->GetOrCreateChildByIndex(startIndex_);
    int32_t startArea = -1;
    int32_t startItemIndexInGroup = -1;
    bool startFlagChanged = (startInfo_.index != startIndex_);
    bool startIsGroup = startWrapper && startWrapper->GetHostTag() == V2::LIST_ITEM_GROUP_ETS_TAG;
    if (startIsGroup) {
        auto startNode = startWrapper->GetHostNode();
        CHECK_NULL_RETURN(startNode, false);
        auto startPattern = startNode->GetPattern<ListItemGroupPattern>();
        VisibleContentInfo startGroupInfo = GetStartListItemIndex(startPattern);
        startFlagChanged = startFlagChanged || (startInfo_.area != startGroupInfo.area) ||
                           (startInfo_.indexInGroup != startGroupInfo.indexInGroup);
        startArea = startGroupInfo.area;
        startItemIndexInGroup = startGroupInfo.indexInGroup;
        if (startFlagChanged) {
            VisibleContentInfo endGroupInfo = GetEndListItemIndex(startPattern);
            int32_t endItemIndexInGroup = endGroupInfo.indexInGroup;
            startNode->OnAccessibilityEvent(
                AccessibilityEventType::SCROLLING_EVENT, startItemIndexInGroup, endItemIndexInGroup);
        }
    }
    startInfo_ = { startIndex_, startArea, startItemIndexInGroup };
    return startFlagChanged;
}

bool ListPattern::UpdateEndListItemIndex()
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    auto count = host->GetChildTrueTotalCount();
    if (count == 0) {
        if (!Container::GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWENTY_SIX)) {
            return false;
        }
        if (endInfo_.index != -1) {
            endInfo_ = {-1, -1, -1};
            return true;
        }
        return false;
    }
    auto endWrapper = host->GetOrCreateChildByIndex(endIndex_);
    int32_t endArea = -1;
    int32_t endItemIndexInGroup = -1;
    bool endFlagChanged = (endInfo_.index != endIndex_);
    bool endIsGroup =
        endWrapper && endWrapper->GetHostTag() == V2::LIST_ITEM_GROUP_ETS_TAG && endWrapper->GetHostNode();
    if (endIsGroup) {
        auto endPattern = endWrapper->GetHostNode()->GetPattern<ListItemGroupPattern>();
        VisibleContentInfo endGroupInfo = GetEndListItemIndex(endPattern);
        endFlagChanged = endFlagChanged || (endInfo_.area != endGroupInfo.area) ||
                         (endInfo_.indexInGroup != endGroupInfo.indexInGroup);
        endArea = endGroupInfo.area;
        endItemIndexInGroup = endGroupInfo.indexInGroup;
        if (endFlagChanged) {
            VisibleContentInfo startGroupInfo = GetStartListItemIndex(endPattern);
            int32_t startItemIndexInGroup = startGroupInfo.indexInGroup;
            endWrapper->GetHostNode()->OnAccessibilityEvent(
                AccessibilityEventType::SCROLLING_EVENT, startItemIndexInGroup, endItemIndexInGroup);
        }
    }
    endInfo_ = { endIndex_, endArea, endItemIndexInGroup };
    return endFlagChanged;
}

void ListPattern::ProcessEvent(bool indexChanged, float finalOffset, bool isJump)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto listEventHub = host->GetEventHub<ListEventHub>();
    CHECK_NULL_VOID(listEventHub);
    paintStateFlag_ = !NearZero(finalOffset) && !isJump;
    isFramePaintStateValid_ = true;
    auto onScroll = listEventHub->GetOnScroll();
    PrintOffsetLog(AceLogTag::ACE_LIST, host->GetId(), finalOffset);
    if (onScroll) {
        FireOnScrollWithVersionCheck(finalOffset, onScroll);
    }
    FireObserverOnDidScroll(finalOffset);
    FireObserverOnScrollerAreaChange(finalOffset);
    auto onDidScroll = listEventHub->GetOnDidScroll();
    if (onDidScroll) {
        FireOnScroll(finalOffset, onDidScroll);
    }
    auto onJSFrameNodeDidScroll = listEventHub->GetJSFrameNodeOnDidScroll();
    if (onJSFrameNodeDidScroll) {
        FireOnScroll(finalOffset, onJSFrameNodeDidScroll);
    }
    auto onScrollIndex = listEventHub->GetOnScrollIndex();
    auto onJSFrameNodeScrollIndex = listEventHub->GetJSFrameNodeOnListScrollIndex();
    FireOnScrollIndex(indexChanged, onScrollIndex);
    FireOnScrollIndex(indexChanged, onJSFrameNodeScrollIndex);
    SweepScrollPlaceholderOutOfRange(startIndex_, endIndex_);
    if (startIndexChanged_ || endIndexChanged_) {
        host->OnAccessibilityEvent(AccessibilityEventType::SCROLLING_EVENT, startIndex_, endIndex_);
    }
    OnScrollVisibleContentChange(listEventHub, indexChanged);
    auto onReachStart = listEventHub->GetOnReachStart();
    auto onJSFrameNodeReachStart = listEventHub->GetJSFrameNodeOnReachStart();
    FireOnReachStart(onReachStart, onJSFrameNodeReachStart);
    auto onReachEnd = listEventHub->GetOnReachEnd();
    auto onJSFrameNodeReachEnd = listEventHub->GetJSFrameNodeOnReachEnd();
    FireOnReachEnd(onReachEnd, onJSFrameNodeReachEnd);
    OnScrollStop(listEventHub->GetOnScrollStop(), listEventHub->GetJSFrameNodeOnScrollStop());
    ProcessFocusEvent(indexChanged);
}

void ListPattern::FireOnScrollWithVersionCheck(float finalOffset, OnScrollEvent& onScroll)
{
    if (Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_TEN)) {
        FireOnScroll(finalOffset, onScroll);
    } else {
        if (!NearZero(finalOffset)) {
            auto offsetPX = Dimension(finalOffset);
            auto offsetVP = Dimension(offsetPX.ConvertToVp(), DimensionUnit::VP);
            auto source = GetScrollSource();
            if (source == SCROLL_FROM_AXIS || source == SCROLL_FROM_BAR || source == SCROLL_FROM_ANIMATION_CONTROLLER) {
                source = SCROLL_FROM_NONE;
            }
            onScroll(offsetVP, GetScrollState(source));
        }
    }
}

void ListPattern::FireOnReachStart(const OnReachEvent& onReachStart, const OnReachEvent& onJSFrameNodeReachStart)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    if (startIndex_ == 0) {
        bool scrollUpToStart =
            GreatNotEqual(prevStartOffset_, contentStartOffset_) && LessOrEqual(startMainPos_, contentStartOffset_);
        bool scrollDownToStart =
            (startIndexChanged_ || LessNotEqual(prevStartOffset_, contentStartOffset_) || !isInitialized_) &&
            GreatOrEqual(startMainPos_, contentStartOffset_);
        if (scrollUpToStart || scrollDownToStart) {
            FireObserverOnReachStart();
            ReportOnItemListEvent("onReachStart");
            CHECK_NULL_VOID(onReachStart || onJSFrameNodeReachStart);
            ACE_SCOPED_TRACE("OnReachStart, scrollUpToStart:%u, scrollDownToStart:%u, id:%d, tag:List",
                scrollUpToStart, scrollDownToStart, static_cast<int32_t>(host->GetAccessibilityId()));
            if (onReachStart) {
                onReachStart();
            }
            if (onJSFrameNodeReachStart) {
                onJSFrameNodeReachStart();
            }
            AddEventsFiredInfo(ScrollableEventType::ON_REACH_START);
        }
    }
}

void ListPattern::FireOnReachEnd(const OnReachEvent& onReachEnd, const OnReachEvent& onJSFrameNodeReachEnd)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    if (endIndex_ == GetMaxIndexByRepeat()) {
        float endOffset = endMainPos_ - contentMainSize_ + contentEndOffset_;
        // deltaOffset passes through multiple items also needs to fire reachEnd
        bool scrollUpToEnd =
            (endIndexChanged_ || (Positive(prevEndOffset_) || !isInitialized_)) && NonPositive(endOffset);
        bool scrollDownToEnd = Negative(prevEndOffset_) && NonNegative(endOffset);
        auto scrollSource = GetScrollSource();
        if (scrollUpToEnd || (scrollDownToEnd && scrollSource != SCROLL_FROM_NONE)) {
            FireObserverOnReachEnd();
            ReportOnItemListEvent("onReachEnd");
            CHECK_NULL_VOID(onReachEnd || onJSFrameNodeReachEnd);
            ACE_SCOPED_TRACE("OnReachEnd, scrollUpToEnd:%u, scrollDownToEnd:%u, scrollSource:%d, id:%d, tag:List",
                scrollUpToEnd, scrollDownToEnd, scrollSource, static_cast<int32_t>(host->GetAccessibilityId()));
            if (onReachEnd) {
                onReachEnd();
            }
            if (onJSFrameNodeReachEnd) {
                onJSFrameNodeReachEnd();
            }
            AddEventsFiredInfo(ScrollableEventType::ON_REACH_END);
        }
    }
}

void ListPattern::FireOnScrollIndex(bool indexChanged, const OnScrollIndexEvent& onScrollIndex)
{
    CHECK_NULL_VOID(indexChanged && onScrollIndex);
    int32_t startIndex = startIndex_ == -1 ? 0 : startIndex_;
    int32_t endIndex = endIndex_ == -1 ? 0 : endIndex_;
    if (SystemProperties::IsWhiteBlockEnabled()) {
        endIndex = ScrollAdjustmanager::GetInstance().AdjustEndIndex(endIndex);
    }
    onScrollIndex(startIndex, endIndex, centerIndex_);
    ReportOnItemListScrollEvent("onScrollIndex", startIndex, endIndex);
}

void ListPattern::DrivenRender(const RefPtr<LayoutWrapper>& layoutWrapper)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto listLayoutProperty = host->GetLayoutProperty<ListLayoutProperty>();
    auto listPaintProperty = host->GetPaintProperty<ScrollablePaintProperty>();
    auto axis = listLayoutProperty->GetListDirection().value_or(Axis::VERTICAL);
    auto stickyStyle = listLayoutProperty->GetStickyStyle().value_or(V2::StickyStyle::NONE);
    bool barNeedPaint = GetScrollBar() ? GetScrollBar()->NeedPaint() : false;
    auto chainAnimation = listLayoutProperty->GetChainAnimation().value_or(false);
    bool drivenRender = !(axis != Axis::VERTICAL || stickyStyle != V2::StickyStyle::NONE || barNeedPaint ||
                          chainAnimation || !isScrollable_);

    auto renderContext = host->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    renderContext->MarkDrivenRender(drivenRender);
    if (drivenRender && isFramePaintStateValid_) {
        // Mark items
        int32_t indexStep = 0;
        int32_t startIndex = itemPosition_.empty() ? 0 : itemPosition_.begin()->first;
        for (auto& pos : itemPosition_) {
            auto wrapper = layoutWrapper->GetOrCreateChildByIndex(pos.first + itemStartIndex_);
            CHECK_NULL_VOID(wrapper);
            auto itemHost = wrapper->GetHostNode();
            CHECK_NULL_VOID(itemHost);
            auto itemRenderContext = itemHost->GetRenderContext();
            CHECK_NULL_VOID(itemRenderContext);
            itemRenderContext->MarkDrivenRenderItemIndex(startIndex + indexStep);
            indexStep++;
        }
        renderContext->MarkDrivenRenderFramePaintState(paintStateFlag_);
        isFramePaintStateValid_ = false;
    }
}

void ListPattern::CheckScrollable()
{
    auto listProperty = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_VOID(listProperty);
    auto lastScrollable = isScrollable_;
    if (itemPosition_.empty()) {
        isScrollable_ = false;
    } else {
        if ((itemPosition_.begin()->first == 0) && (itemPosition_.rbegin()->first == maxListItemIndex_) &&
            !IsScrollSnapAlignCenter()) {
            isScrollable_ = GetAlwaysEnabled() || GreatNotEqual(endMainPos_ - startMainPos_,
                contentMainSize_ - contentStartOffset_ - contentEndOffset_);
        } else {
            isScrollable_ = true;
        }
    }
    if (chainAnimation_ && lastScrollable && !isScrollable_) {
        ACE_SCOPED_TRACE("Scrollable List changes to un-scrollable, reset chainAnimation");
        chainAnimation_.Reset();
    }
    if (!chainAnimation_ && !lastScrollable && isScrollable_) {
        SetChainAnimation();
    }
    SetScrollEnabled(isScrollable_);

    if (!listProperty->GetScrollEnabled().value_or(isScrollable_)) {
        SetScrollEnabled(false);
    }
}

RefPtr<LayoutAlgorithm> ListPattern::CreateLayoutAlgorithm()
{
    auto listLayoutProperty = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(listLayoutProperty, nullptr);
    RefPtr<ListLayoutAlgorithm> listLayoutAlgorithm;
    if (listLayoutProperty->HasLanes() || listLayoutProperty->HasLaneMinLength() ||
        listLayoutProperty->HasLaneMaxLength()) {
        auto lanesLayoutAlgorithm = MakeRefPtr<ListLanesLayoutAlgorithm>();
        RefreshLanesItemRange();
        lanesLayoutAlgorithm->SwapLanesItemRange(lanesItemRange_);
        lanesLayoutAlgorithm->SetLanes(lanes_);
        listLayoutAlgorithm.Swap(lanesLayoutAlgorithm);
    } else {
        listLayoutAlgorithm.Swap(MakeRefPtr<ListLayoutAlgorithm>());
    }
    if (!posMap_) {
        posMap_ = MakeRefPtr<ListPositionMap>();
    }

    SetLayoutAlgorithmParams(listLayoutAlgorithm, listLayoutProperty);

    auto pipeline = GetContext();
    if (pipeline && pipeline->GetPixelRoundMode() == PixelRoundMode::PIXEL_ROUND_AFTER_MEASURE) {
        listLayoutAlgorithm->SetIsRoundingMode();
    }
    return listLayoutAlgorithm;
}

void ListPattern::SetLayoutAlgorithmParams(
    const RefPtr<ListLayoutAlgorithm>& listLayoutAlgorithm, const RefPtr<ListLayoutProperty>& listLayoutProperty)
{
    CHECK_NULL_VOID(listLayoutAlgorithm);
    CHECK_NULL_VOID(listLayoutProperty);
    if (childrenSize_) {
        listLayoutAlgorithm->SetListChildrenMainSize(childrenSize_);
    }
    listLayoutAlgorithm->SetListPositionMap(posMap_);
    SetLayoutAlgorithmJumpAlign(listLayoutAlgorithm, listLayoutProperty);
    if (targetIndex_) {
        listLayoutAlgorithm->SetTargetIndex(targetIndex_.value());
        listLayoutAlgorithm->SetIndexAlignment(scrollAlign_);
    }
    if (jumpIndexInGroup_) {
        listLayoutAlgorithm->SetIndexInGroup(jumpIndexInGroup_.value());
    }
    if (targetIndexInGroup_) {
        listLayoutAlgorithm->SetTargetIndexInGroup(targetIndexInGroup_.value());
    }
    SetLayoutAlgorithmSnapParam(listLayoutAlgorithm);
    listLayoutAlgorithm->SetCurrentDelta(currentDelta_);
    listLayoutAlgorithm->SetIsNeedCheckOffset(isNeedCheckOffset_);
    SetLayoutAlgorithmFastScrollParams(listLayoutAlgorithm);
    listLayoutAlgorithm->SetItemsPosition(itemPosition_);
    listLayoutAlgorithm->SetPrevContentMainSize(contentMainSize_);
    listLayoutAlgorithm->SetPrevContentStartOffset(contentStartOffset_);
    listLayoutAlgorithm->SetPrevContentEndOffset(contentEndOffset_);
    if (IsOutOfBoundary(false) && GetScrollSource() != SCROLL_FROM_AXIS) {
        listLayoutAlgorithm->SetOverScrollFeature();
    }
    listLayoutAlgorithm->SetIsSpringEffect(IsScrollableSpringEffect());
    listLayoutAlgorithm->SetCanOverScrollStart(CanOverScrollStart(GetScrollSource()) && IsAtTop());
    listLayoutAlgorithm->SetCanOverScrollEnd(CanOverScrollEnd(GetScrollSource()) && IsAtBottom(true));
    if (chainAnimation_ && GetEffectEdge() == EffectEdge::ALL) {
        SetChainAnimationLayoutAlgorithm(listLayoutAlgorithm, listLayoutProperty);
        SetChainAnimationToPosMap();
    }
    listLayoutAlgorithm->SetDefaultMultiSelectStyleEnabled(IsDefaultMultiSelectStyleEnabled());
    listLayoutAlgorithm->SetPrevMeasureBreak(prevMeasureBreak_);
    listLayoutAlgorithm->SetDraggingIndex(draggingIndex_);
    SetLayoutAlgorithmClipContent(listLayoutAlgorithm);
}

void ListPattern::SetChainAnimationToPosMap()
{
    CHECK_NULL_VOID(posMap_);
    posMap_->SetChainOffsetCallback([weak = AceType::WeakClaim(this)](int32_t index) {
        auto list = weak.Upgrade();
        CHECK_NULL_RETURN(list, 0.0f);
        return list->GetChainDelta(index);
    });
}

void ListPattern::SetChainAnimationLayoutAlgorithm(
    RefPtr<ListLayoutAlgorithm> listLayoutAlgorithm, const RefPtr<ListLayoutProperty>& listLayoutProperty)
{
    CHECK_NULL_VOID(listLayoutAlgorithm);
    CHECK_NULL_VOID(listLayoutProperty);
    listLayoutAlgorithm->SetChainOffsetCallback([weak = AceType::WeakClaim(this)](int32_t index) {
        auto list = weak.Upgrade();
        CHECK_NULL_RETURN(list, 0.0f);
        return list->GetChainDelta(index);
    });
    if (chainAnimation_ && chainAnimation_->HasSpaceDelta() && !itemPosition_.empty()) {
        auto res = GetOutBoundaryOffset(currentDelta_, false);
        if ((NearZero(res.start) || !CanOverScrollStart(GetScrollSource())) &&
            (NearZero(res.end) || !CanOverScrollEnd(GetScrollSource()))) {
            chainAnimation_->ResetSpaceDelta();
        }
    }
    if ((!listLayoutProperty->GetSpace().has_value() && !listLayoutProperty->GetSpaceWidth()) && chainAnimation_) {
        float chainInterval = CHAIN_INTERVAL_DEFAULT.ConvertToPx();
        auto pipeline = GetContext();
        if (pipeline && pipeline->GetPixelRoundMode() == PixelRoundMode::PIXEL_ROUND_AFTER_MEASURE) {
            chainInterval = Round(chainInterval);
        }
        listLayoutAlgorithm->SetChainInterval(chainInterval);
    }
}

void ListPattern::SetLayoutAlgorithmJumpAlign(
    const RefPtr<ListLayoutAlgorithm>& listLayoutAlgorithm, const RefPtr<ListLayoutProperty>& listLayoutProperty)
{
    CHECK_NULL_VOID(listLayoutAlgorithm);
    CHECK_NULL_VOID(listLayoutProperty);
    bool needUseInitialIndex = Container::GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_FOURTEEN) ?
        !isInitialized_ && !jumpIndex_ : !isInitialized_;
    if (needUseInitialIndex) {
        isStackFromEnd_ = listLayoutProperty->GetStackFromEnd().value_or(false);
        int32_t defaultInitialIndex = isStackFromEnd_ ? ListLayoutAlgorithm::LAST_ITEM : 0;
        jumpIndex_ = listLayoutProperty->GetInitialIndex().value_or(defaultInitialIndex);
        if (NeedScrollSnapAlignEffect()) {
            scrollAlign_ = GetInitialScrollAlign();
        } else if (isStackFromEnd_) {
            scrollAlign_ = ScrollAlign::END;
        }
    }
    if (jumpIndex_) {
        listLayoutAlgorithm->SetIndex(jumpIndex_.value());
        listLayoutAlgorithm->SetIndexAlignment(scrollAlign_);
    }
}

void ListPattern::SetLayoutAlgorithmSnapParam(const RefPtr<ListLayoutAlgorithm>& listLayoutAlgorithm)
{
    CHECK_NULL_VOID(listLayoutAlgorithm);
    if (predictSnapOffset_.has_value()) {
        listLayoutAlgorithm->SetPredictSnapOffset(predictSnapOffset_.value());
        listLayoutAlgorithm->SetScrollSnapVelocity(scrollSnapVelocity_);
    }
    listLayoutAlgorithm->SetTotalOffset(GetTotalOffset());
    if (scrollable_) {
        auto snapOffset = scrollable_->GetPredictSnapOffset();
        if (snapOffset) {
            predictSnapEndPos_ = GetTotalOffset() - snapOffset.value() + currentDelta_;
        } else {
            predictSnapEndPos_.reset();
        }
    }
    if (predictSnapEndPos_.has_value()) {
        listLayoutAlgorithm->SetPredictSnapEndPosition(predictSnapEndPos_.value());
    }
}

void ListPattern::SetLayoutAlgorithmClipContent(const RefPtr<ListLayoutAlgorithm>& listLayoutAlgorithm)
{
    CHECK_NULL_VOID(listLayoutAlgorithm);
    // Activation gate: List reads the clip value from the paint property, while Grid gates through
    // the layout property (ADR-1). A stored DEFAULT (written by ResetContentClip) is resolved
    // dynamically here, so both follow a change of the immersive strategy set.
    auto paintProperty = GetPaintProperty<ScrollablePaintProperty>();
    const bool hasClip = paintProperty && paintProperty->HasContentClip();
    auto mode = ContentClipMode::DEFAULT;
    RefPtr<ShapeRect> clipShape;
    if (hasClip) {
        const auto& clip = paintProperty->GetContentClipValue();
        mode = clip.first;
        clipShape = clip.second;
    }
    if (mode == ContentClipMode::DEFAULT) {
        mode = ScrollableUtils::ResolveEffectiveDefaultContentClip(GetHost(), AceType::RawPtr(paintProperty));
    }
    if (!hasClip && mode != ContentClipMode::SAFE_AREA) {
        safeAreaPad_.reset();
        return;
    }
    listLayoutAlgorithm->SetContentClipMode(mode);
    if (mode != ContentClipMode::SAFE_AREA) {
        safeAreaPad_.reset();
    }
    if (mode == ContentClipMode::SAFE_AREA && safeAreaPad_.has_value()) {
        listLayoutAlgorithm->SetContentClipExpend(safeAreaPad_.value());
    } else if (mode == ContentClipMode::CUSTOM) {
        listLayoutAlgorithm->SetContentClipShape(clipShape);
    }
}

bool ListPattern::IsScrollSnapAlignCenter() const
{
    auto snapAlign = GetScrollSnapAlign();
    return snapAlign == ScrollSnapAlign::CENTER;
}

bool ListPattern::NeedScrollSnapAlignEffect() const
{
    auto snapAlign = GetScrollSnapAlign();
    return snapAlign != ScrollSnapAlign::NONE;
}

SnapType ListPattern::GetSnapType()
{
    // scrollSnapStrategy takes precedence; without a strategy the legacy scrollSnapAlign
    // value decides (the attribute layer keeps the two mutually exclusive, last setter wins).
    if (GetScrollSnapStrategy().IsEnabled()) {
        return SnapType::LIST_SNAP;
    }
    auto snapAlign = GetScrollSnapAlign();
    return snapAlign != ScrollSnapAlign::NONE ? SnapType::LIST_SNAP : SnapType::NONE_SNAP;
}

ScrollSnapAlign ListPattern::GetScrollSnapAlign() const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, ScrollSnapAlign::NONE);
    auto listProperty = host->GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(listProperty, ScrollSnapAlign::NONE);
    return listProperty->GetScrollSnapAlign().value_or(ScrollSnapAlign::NONE);
}

bool ListPattern::IsAtTop() const
{
    bool groupAtStart = true;
    bool groupAtEnd = true;
    GetListItemGroupEdge(groupAtStart, groupAtEnd);
    int32_t startIndex = startIndex_;
    float startMainPos = startMainPos_;
    float endMainPos = endMainPos_;
    auto contentMainSize = contentMainSize_ - contentEndOffset_ - contentStartOffset_;
    if (GreatNotEqual(contentMainSize, endMainPos - startMainPos) && isStackFromEnd_) {
        startMainPos = endMainPos - contentMainSize;
    }
    return (startIndex == 0 && groupAtStart) &&
           NonNegative(startMainPos - currentDelta_ + GetChainDelta(0) - contentStartOffset_);
}

bool ListPattern::IsAtBottom(bool considerRepeat) const
{
    bool groupAtStart = true;
    bool groupAtEnd = true;
    GetListItemGroupEdge(groupAtStart, groupAtEnd);
    int32_t endIndex = endIndex_;
    float endMainPos = endMainPos_;
    float startMainPos = startMainPos_;
    auto contentMainSize = contentMainSize_ - contentEndOffset_ - contentStartOffset_;
    if (startIndex_ == 0 && GreatNotEqual(contentMainSize, endMainPos - startMainPos) && !isStackFromEnd_) {
        endMainPos = startMainPos + contentMainSize;
    }
    auto maxListItemIndex = considerRepeat ? GetMaxIndexByRepeat() : maxListItemIndex_;
    return (endIndex == maxListItemIndex && groupAtEnd) &&
           LessOrEqual(endMainPos - currentDelta_ + GetChainDelta(endIndex), contentMainSize_ - contentEndOffset_);
}

bool ListPattern::IsScrollAble(SmartGestureDirection direction) const
{
    if (!IsScrollable()) {
        return false;
    }
    if (direction == SmartGestureDirection::FORWARD) {
        return !IsAtBottom();
    }
    if (direction == SmartGestureDirection::BACKWARD) {
        return !IsAtTop();
    }
    return false;
}

std::optional<ScrollingConfig> ListPattern::GetDefaultScrollingConfig(SmartGestureDirection direction) const
{
    if (!IsScrollAble(direction)) {
        return std::nullopt;
    }
    if (itemPosition_.empty() || maxListItemIndex_ < 0) {
        return std::nullopt;
    }
    auto snapAlign = GetScrollSnapAlign();
    if (snapAlign != ScrollSnapAlign::NONE) {
        ScrollAlign align = ScrollAlign::START;
        int32_t anchorIndex = startIndex_;
        switch (snapAlign) {
            case ScrollSnapAlign::START:
                align = ScrollAlign::START;
                anchorIndex = GetStartIndexExcludeStartOffset();
                break;
            case ScrollSnapAlign::CENTER:
                align = ScrollAlign::CENTER;
                anchorIndex = centerIndex_;
                break;
            case ScrollSnapAlign::END:
                align = ScrollAlign::END;
                anchorIndex = GetEndIndexExcludeEndOffset();
                break;
            default:
                break;
        }
        auto targetIndex = GetDefaultScrollTargetIndex(direction, align, anchorIndex);
        if (targetIndex.has_value()) {
            float targetPos = 0.0f;
            if (CalculateScrollingDistanceToIndex(targetIndex.value(), align, targetPos, true) &&
                !NearZero(targetPos)) {
                return CreateScrollingConfig(direction, std::abs(targetPos));
            }
        }
        return std::nullopt;
    }
    return CreateScrollingConfig(direction, GetAverageScrollingDistance());
}

void ListPattern::PerformScroll(const ScrollingConfig& config)
{
    if (!config.distance.has_value()) {
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    ACE_SCOPED_TRACE("List PerformScroll direction:%d, requestDistance:%f, id:%d, tag:%s",
        static_cast<int32_t>(config.direction), static_cast<float>(config.distance.value()),
        static_cast<int32_t>(host->GetAccessibilityId()), host->GetTag().c_str());
    auto distance = config.direction == SmartGestureDirection::FORWARD ?
        config.distance.value() : -config.distance.value();
    if (NearZero(distance)) {
        return;
    }
    SetIsOverScroll(false);
    SmartGesturePerformScroll(currentOffset_ + distance);
}

void ListPattern::GetListItemGroupEdge(bool& groupAtStart, bool& groupAtEnd) const
{
    if (itemPosition_.empty()) {
        return;
    }
    if (startIndex_ == 0 && itemPosition_.begin()->second.isGroup) {
        auto& groupInfo = itemPosition_.begin()->second.groupInfo;
        groupAtStart = groupInfo && groupInfo.value().atStart;
    }
    if (endIndex_ == maxListItemIndex_ && itemPosition_.rbegin()->second.isGroup) {
        auto& groupInfo = itemPosition_.rbegin()->second.groupInfo;
        groupAtEnd = groupInfo && groupInfo.value().atEnd;
    }
}

float ListPattern::GetOffsetWithLimit(float offset) const
{
    float currentOffset = GetTotalOffset() + contentStartOffset_;
    if (Positive(offset)) {
        return std::min(currentOffset, offset);
    } else if (Negative(offset)) {
        auto remainHeight = GetTotalHeight() - currentOffset;
        return std::max(offset, -remainHeight);
    }
    return 0;
}

OverScrollOffset ListPattern::GetOverScrollOffset(double delta) const
{
    OverScrollOffset offset = { 0, 0 };
    bool groupAtStart = true;
    bool groupAtEnd = true;
    GetListItemGroupEdge(groupAtStart, groupAtEnd);

    int32_t startIndex = startIndex_;
    float startMainPos = startMainPos_;
    int32_t endIndex = endIndex_;
    float endMainPos = endMainPos_;
    if (startIndex == 0 && groupAtStart) {
        offset.start = GetStartOverScrollOffset(delta, startMainPos);
    }
    if (endIndex == GetMaxIndexByRepeat() && groupAtEnd) {
        offset.end = GetEndOverScrollOffset(delta, endMainPos, startMainPos);
    }
    return offset;
}

float ListPattern::GetStartOverScrollOffset(float offset, float startMainPos) const
{
    float startOffset = 0.0f;
    float ChainDelta = chainAnimation_ ? chainAnimation_->GetValuePredict(0, -offset) : 0.f;
    auto startPos = startMainPos + ChainDelta - currentDelta_;
    auto contentStartPos = contentStartOffset_;
    auto contentMainSize = contentMainSize_ - contentEndOffset_ - contentStartOffset_;
    if (GreatNotEqual(contentMainSize, endMainPos_ - startMainPos_) && isStackFromEnd_) {
        contentStartPos = contentMainSize - endMainPos_ + startMainPos_;
    }
    auto newStartPos = startPos + offset;
    if (startPos > contentStartPos && newStartPos > contentStartPos) {
        startOffset = offset;
    }
    if (startPos > contentStartPos && newStartPos <= contentStartPos) {
        startOffset = contentStartPos - startPos;
    }
    if (startPos <= contentStartPos && newStartPos > contentStartPos) {
        startOffset = newStartPos - contentStartPos;
    }
    return startOffset;
}

float ListPattern::GetEndOverScrollOffset(float offset, float endMainPos, float startMainPos) const
{
    float endOffset = 0.0f;
    float ChainDelta = chainAnimation_ ? chainAnimation_->GetValuePredict(maxListItemIndex_, -offset) : 0.f;
    auto endPos = endMainPos + ChainDelta - currentDelta_;
    auto contentEndPos = contentMainSize_ - contentEndOffset_;
    auto contentMainSize = contentMainSize_ - contentEndOffset_ - contentStartOffset_;
    if (GreatNotEqual(contentMainSize, endMainPos - startMainPos) && !isStackFromEnd_) {
        endPos = startMainPos + contentMainSize;
    }
    auto newEndPos = endPos + offset;
    if (endPos < contentEndPos && newEndPos < contentEndPos) {
        endOffset = offset;
    }
    if (endPos < contentEndPos && newEndPos >= contentEndPos) {
        endOffset = contentEndPos - endPos;
    }
    if (endPos >= contentEndPos && newEndPos < contentEndPos) {
        endOffset = newEndPos - contentEndPos;
    }
    return endOffset;
}

OverScrollOffset ListPattern::GetOutBoundaryOffset(float delta, bool useChainDelta) const
{
    OverScrollOffset offset = { 0, 0 };
    bool groupAtStart = true;
    bool groupAtEnd = true;
    GetListItemGroupEdge(groupAtStart, groupAtEnd);

    int32_t startIndex = startIndex_;
    float startMainPos = startMainPos_;
    int32_t endIndex = endIndex_;
    float endMainPos = endMainPos_;
    if (startIndex == 0 && groupAtStart) {
        auto startChainDelta = useChainDelta ? GetChainDelta(0) : 0.0f;
        auto contentMainSize = contentMainSize_ - contentEndOffset_ - contentStartOffset_;
        if (endIndex_ == maxListItemIndex_ && GreatNotEqual(contentMainSize, endMainPos - startMainPos) &&
            isStackFromEnd_) {
            startMainPos = endMainPos - contentMainSize;
        }
        offset.start = startMainPos - delta + startChainDelta - contentStartOffset_;
        offset.start = std::max(offset.start, 0.0);
    }
    if (endIndex >= maxListItemIndex_ && groupAtEnd) {
        auto endChainDelta = useChainDelta ? GetChainDelta(endIndex) : 0.0f;
        endMainPos = endMainPos + endChainDelta;
        auto contentMainSize = contentMainSize_ - contentEndOffset_ - contentStartOffset_;
        if (startIndex_ == 0 && GreatNotEqual(contentMainSize, endMainPos - startMainPos)) {
            endMainPos = startMainPos + contentMainSize;
        }
        offset.end = contentMainSize_ - contentEndOffset_ - (endMainPos - delta);
        offset.end = std::max(offset.end, 0.0);
    }
    return offset;
}

bool ListPattern::UpdateCurrentOffset(float offset, int32_t source)
{
    if (GetFastScrollRequest() && source != SCROLL_FROM_ANIMATION_CONTROLLER) {
        StopAnimate();
    } else if (source != SCROLL_FROM_ANIMATION_CONTROLLER && fastScrollPreparation_) {
        CancelFastScroll();
    }
    // check edgeEffect is not springEffect
    if (!jumpIndex_.has_value() && !targetIndex_.has_value() && !HandleEdgeEffect(offset, source, GetContentSize())) {
        if (IsOutOfBoundary(false)) {
            MarkDirtyNodeSelf();
        }
        return false;
    }

    SetScrollSource(source);
    MarkUserScrollSource(source);
    FireAndCleanScrollingListener();
    auto lastDelta = currentDelta_;
    currentDelta_ = currentDelta_ - offset;
    if (source == SCROLL_FROM_BAR || source == SCROLL_FROM_BAR_FLING || source == SCROLL_FROM_STATUSBAR) {
        isNeedCheckOffset_ = true;
    }
    if (!NearZero(offset)) {
        MarkDirtyNodeSelf();
    }
    if (itemPosition_.empty() || !IsOutOfBoundary() || !isScrollable_) {
        auto userOffset = FireOnWillScroll(currentDelta_ - lastDelta);
        userOffset = FireObserverOnWillScroll(userOffset);
        currentDelta_ = lastDelta + userOffset;
        return true;
    }

    if (source == SCROLL_FROM_UPDATE || source == SCROLL_FROM_CROWN || source == SCROLL_FROM_BAR_OVER_DRAG) {
        auto res = GetOutBoundaryOffset(currentDelta_);
        // over scroll in drag update from normal to over scroll.
        float overScroll = std::max(res.start, res.end);
        // adjust offset.
        auto friction = GetScrollUpdateFriction(overScroll);
        offset = offset * friction;
        currentDelta_ = lastDelta - offset;
    }

    auto userOffset = FireOnWillScroll(currentDelta_ - lastDelta);
    userOffset = FireObserverOnWillScroll(userOffset);
    currentDelta_ = lastDelta + userOffset;
    MarkScrollBarProxyDirty();
    return true;
}

void ListPattern::MarkDirtyNodeSelf()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    if (!crossMatchChild_) {
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
    } else {
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF_AND_PARENT);
    }
}

void ListPattern::OnScrollEndCallback()
{
    if (AnimateStoped()) {
        scrollStop_ = true;
        MarkDirtyNodeSelf();
    }
}

SizeF ListPattern::GetContentSize() const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, SizeF());
    auto geometryNode = host->GetGeometryNode();
    CHECK_NULL_RETURN(geometryNode, SizeF());
    auto renderContext = host->GetRenderContext();
    CHECK_NULL_RETURN(renderContext, SizeF());
    auto size = renderContext->GetPaintRectWithoutTransform().GetSize();
    auto& padding = geometryNode->GetPadding();
    if (padding) {
        size.MinusPadding(*padding->left, *padding->right, *padding->top, *padding->bottom);
    }
    return size;
}

bool ListPattern::IsOutOfBoundary(bool useCurrentDelta)
{
    if (itemPosition_.empty()) {
        return false;
    }
    auto currentDelta = useCurrentDelta ? currentDelta_ : 0.0f;
    auto res = GetOutBoundaryOffset(currentDelta);
    // over scroll in drag update from normal to over scroll.
    return Positive(res.start) || Positive(res.end);
}

bool ListPattern::OnScrollCallback(float offset, int32_t source)
{
    lastScrollCallbackNs_ = GetSysTimestamp();
    if (source == SCROLL_FROM_START) {
        auto item = swiperItem_.Upgrade();
        if (item) {
            item->ResetSwipeStatus();
        }
        FireOnScrollStart();
        return true;
    }
    ProcessDragUpdate(offset, source);
    return UpdateCurrentOffset(offset, source);
}

bool ListPattern::StartSnapAnimation(SnapAnimationOptions snapAnimationOptions)
{
    // The scrollSnapStrategy capability (built-in align or custom provider)
    // runs on the shared item snap chain; the legacy scrollSnapAlign path below only applies when
    // no strategy is configured (the attribute layer keeps the two mutually exclusive).
    if (GetScrollSnapStrategy().IsEnabled()) {
        return StartItemSnapAnimation(snapAnimationOptions);
    }
    auto snapDirection = snapAnimationOptions.snapDirection;
    auto listProperty = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(listProperty, false);
    auto scrollSnapAlign = listProperty->GetScrollSnapAlign().value_or(ScrollSnapAlign::NONE);
    CHECK_NULL_RETURN(scrollSnapAlign != ScrollSnapAlign::NONE, false);
    if (snapDirection != SnapDirection::NONE) {
        return ScrollToSnapIndex(snapDirection, scrollSnapAlign);
    }
    if (snapAnimationOptions.fromScrollBar &&
        ((GreatNotEqual(snapAnimationOptions.animationVelocity, 0.0f) && IsAtTop()) ||
            (LessNotEqual(snapAnimationOptions.animationVelocity, 0.0f) && IsAtBottom()))) {
        return false;
    }
    if (!IsScrolling()) {
        snapTrigOnScrollStart_ = true;
    }
    predictSnapOffset_ = snapAnimationOptions.snapDelta;
    scrollSnapVelocity_ = snapAnimationOptions.animationVelocity;
    snapTrigByScrollBar_ = snapAnimationOptions.fromScrollBar;
    predictSnapEndPos_.reset();
    MarkDirtyNodeSelf();
    return true;
}

bool ListPattern::ScrollToSnapIndex(SnapDirection snapDirection, ScrollSnapAlign scrollSnapAlign)
{
    ScrollAlign align = ScrollAlign::NONE;
    auto anchorIndex = startIndex_;
    switch (scrollSnapAlign) {
        case ScrollSnapAlign::NONE:
            return false;
        case ScrollSnapAlign::START:
            align = ScrollAlign::START;
            anchorIndex = GetStartIndexExcludeStartOffset();
            break;
        case ScrollSnapAlign::CENTER:
            align = ScrollAlign::CENTER;
            anchorIndex = centerIndex_;
            break;
        case ScrollSnapAlign::END:
            align = ScrollAlign::END;
            anchorIndex = GetEndIndexExcludeEndOffset();
            break;
    }
    if (snapDirection == SnapDirection::FORWARD) {
        if (!lastSnapTargetIndex_.has_value()) {
            if (align == ScrollAlign::START) {
                auto isAligned = GreatOrEqual(itemPosition_[anchorIndex].startPos, contentStartOffset_);
                lastSnapTargetIndex_ = isAligned ? anchorIndex - 1 : anchorIndex;
            } else if (align == ScrollAlign::END) {
                lastSnapTargetIndex_ = anchorIndex - 1;
            } else {
                auto item = itemPosition_[anchorIndex];
                auto itemCenterPos = (item.startPos + item.endPos) / 2;
                lastSnapTargetIndex_ =
                    GreatOrEqual(itemCenterPos, contentMainSize_ / 2) ? anchorIndex - 1 : anchorIndex;
            }
        } else {
            lastSnapTargetIndex_ = lastSnapTargetIndex_.value() - 1;
        }
    } else if (snapDirection == SnapDirection::BACKWARD) {
        if (!lastSnapTargetIndex_.has_value()) {
            if (align == ScrollAlign::START) {
                lastSnapTargetIndex_ = anchorIndex + 1;
            } else if (align == ScrollAlign::END) {
                auto isAligned = LessOrEqual(itemPosition_[anchorIndex].endPos, contentMainSize_ - contentEndOffset_);
                lastSnapTargetIndex_ = isAligned ? anchorIndex + 1 : anchorIndex;
            } else {
                auto item = itemPosition_[anchorIndex];
                auto itemCenterPos = (item.startPos + item.endPos) / 2;
                lastSnapTargetIndex_ = LessOrEqual(itemCenterPos, contentMainSize_ / 2) ? anchorIndex + 1 : anchorIndex;
            }
        } else {
            lastSnapTargetIndex_ = lastSnapTargetIndex_.value() + 1;
        }
    }
    lastSnapTargetIndex_ = std::max(lastSnapTargetIndex_.value(), 0);
    lastSnapTargetIndex_ = std::min(lastSnapTargetIndex_.value(), maxListItemIndex_);
    ScrollToIndex(lastSnapTargetIndex_.value(), true, align);
    return true;
}

ScrollSnapStrategy ListPattern::GetScrollSnapStrategy() const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, ScrollSnapStrategy());
    auto layoutProperty = host->GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(layoutProperty, ScrollSnapStrategy());
    return layoutProperty->GetScrollSnapStrategy().value_or(ScrollSnapStrategy());
}

// Shared snap anchor math: the alignment formula turning a content-frame
// item start into the scroll offset that aligns it (START edge / center / end edge).
float ListPattern::GetSnapAnchorOffset(ScrollSnapAlign align, float itemStartContent, float itemMainSize,
    float viewportMainSize, float contentStartOffset, float contentEndOffset)
{
    // The align line is inset by the content offsets: an anchor rests the item on the inset line
    // (startOffset below the viewport start, endOffset above its end), not on the raw edge.
    if (align == ScrollSnapAlign::CENTER) {
        const float centerLine = (contentStartOffset + viewportMainSize - contentEndOffset) / 2.0f;
        return itemStartContent + itemMainSize / 2.0f - centerLine;
    }
    if (align == ScrollSnapAlign::END) {
        return itemStartContent + itemMainSize - (viewportMainSize - contentEndOffset);
    }
    return itemStartContent - contentStartOffset;
}

std::vector<SnapCandidate> ListPattern::BuildItemSnapCandidates(ScrollSnapAlign align)
{
    std::vector<SnapCandidate> candidates;
    auto host = GetHost();
    CHECK_NULL_RETURN(host, candidates);
    if (align == ScrollSnapAlign::NONE || !isScrollable_) {
        return candidates;
    }
    const float viewportMainSize = GetMainContentSize();
    // itemPosition_ holds VIEWPORT-relative positions captured at the last layout pass; shift
    // them back into scroll-invariant content coordinates with the offset of that same pass
    // (startMainPos_ is synced from the layout algorithm's currentOffset). Lanes layouts put
    // several items at the same main-axis position; the duplicates collapse in
    // NormalizeCandidates and ties resolve by direction / smaller index in the shared selector.
    if (itemPosition_.empty()) {
        return candidates;
    }
    const float layoutOffset = static_cast<float>(GetTotalOffset());
    for (const auto& [index, pos] : itemPosition_) {
        const float itemMainSize = pos.endPos - pos.startPos;
        if (LessOrEqual(itemMainSize, 0.0f)) {
            continue;
        }
        candidates.push_back(
            { GetSnapAnchorOffset(align, pos.startPos + layoutOffset, itemMainSize, viewportMainSize,
                contentStartOffset_, contentEndOffset_), index });
    }
    ScrollSnapUtils::NormalizeCandidates(candidates);
    return candidates;
}

std::vector<SnapCandidate> ListPattern::BuildTrackedItemSnapCandidates(ScrollSnapAlign align)
{
    // Tracked selection compares anchors against drag-frame positions (-GetCurrentPos() /
    // -GetFinalPosition()) while BuildItemSnapCandidates returns content-space anchors. During
    // the fling the two frames advance in lockstep (currentPos_ = K - contentOffset for one
    // constant K), so shifting by -(totalOffset + currentPos) maps the anchors onto the fling
    // frame; the constant is sampled at one instant and stays invariant across frames.
    auto candidates = BuildItemSnapCandidates(align);
    auto scrollable = GetScrollable();
    if (scrollable && scrollable->IsItemSnapTracking()) {
        const float shift = -static_cast<float>(GetTotalOffset() + scrollable->GetCurrentPos());
        for (auto& candidate : candidates) {
            candidate.offset += shift;
        }
    }
    return candidates;
}

// Axis / wheel stepping falls back to the neighbor anchor one item beyond the materialized
// window: extrapolate from the window edge by the adjacent item pitch (or the edge item's own
// size when only one item is materialized).
std::optional<float> ListPattern::GetItemSnapNeighborAnchor(ScrollSnapAlign align, bool towardSmaller)
{
    if (itemPosition_.empty()) {
        return std::nullopt;
    }
    const float viewportMainSize = GetMainContentSize();
    const float layoutOffset = static_cast<float>(GetTotalOffset());
    auto anchorOf = [this, align, viewportMainSize, layoutOffset](float startPos, float endPos) -> float {
        return GetSnapAnchorOffset(align, startPos + layoutOffset, endPos - startPos, viewportMainSize,
            contentStartOffset_, contentEndOffset_);
    };
    if (towardSmaller) {
        auto first = itemPosition_.begin();
        if (first->first <= 0) {
            return std::nullopt;
        }
        float pitch = first->second.endPos - first->second.startPos;
        if (itemPosition_.size() > 1) {
            auto second = std::next(first);
            const float secondSize = second->second.endPos - second->second.startPos;
            const float gap = std::max(0.0f, second->second.startPos - first->second.endPos);
            pitch = std::max(pitch, secondSize + gap);
        }
        return anchorOf(first->second.startPos - pitch, first->second.startPos);
    }
    auto last = itemPosition_.rbegin();
    if (last->first >= maxListItemIndex_) {
        return std::nullopt;
    }
    float pitch = last->second.endPos - last->second.startPos;
    return anchorOf(last->second.endPos, last->second.endPos + pitch);
}

float ListPattern::GetItemSnapMinOffset() const
{
    // The lower bound is the first item resting on the content start line: the leading gap stays
    // scrollable, the first anchor shows it fully and the snap never rests with it half-scrolled.
    return -contentStartOffset_;
}

double ListPattern::GetItemSnapCurrentOffset() const
{
    // currentDelta_ is the frame's scroll delta not yet committed by a layout pass
    // (UpdateCurrentOffset only records it). The snap chain needs the live position —
    // starting a spring from the committed value alone leaves the content ahead of the
    // spring by the pending amount, which lands past the target.
    return currentOffset_ + currentDelta_;
}

float ListPattern::GetItemSnapMaxOffset() const
{
    // itemPosition_ is a lazy viewport window (only nearby items are laid out), so bounds must
    // come from the estimated full content height, not from the last laid-out endPos.
    auto maxOffset = GetTotalHeight() - GetMainContentSize();
    // Lazy content height can be underestimated before the end is reached; never clamp below the
    // current position so that snap targets stay reachable.
    return std::max(maxOffset, static_cast<float>(GetTotalOffset()));
}

float ListPattern::GetItemSnapCalibrationMargin() const
{
    // One average materialized item of headroom: the margin gates the mid-fling calibration
    // start and scales the natural-landing bracket search. Lanes layouts share main-axis
    // positions, so duplicate rows only pull the average toward the row pitch.
    if (itemPosition_.empty()) {
        return 0.0f;
    }
    double total = 0.0;
    int32_t count = 0;
    for (const auto& item : itemPosition_) {
        const float itemMainSize = item.second.endPos - item.second.startPos;
        if (std::isfinite(itemMainSize) && GreatNotEqual(itemMainSize, 0.0f)) {
            total += itemMainSize;
            ++count;
        }
    }
    return count > 0 ? static_cast<float>(total / count) : 0.0f;
}

int32_t ListPattern::GetEndIndexExcludeEndOffset() const
{
    auto endPos = contentMainSize_ - contentEndOffset_;
    auto iter = itemPosition_.rbegin();
    while (iter != itemPosition_.rend() && GreatOrEqual(iter->second.startPos, endPos)) {
        iter++;
    }
    return iter == itemPosition_.rend() ? endIndex_ : iter->first;
}

int32_t ListPattern::GetStartIndexExcludeStartOffset() const
{
    auto iter = itemPosition_.begin();
    while (iter != itemPosition_.end() && LessOrEqual(iter->second.endPos, contentStartOffset_)) {
        iter++;
    }
    return iter == itemPosition_.end() ? startIndex_ : iter->first;
}

void ListPattern::StartListSnapAnimation(float scrollSnapDelta, float scrollSnapVelocity)
{
    CHECK_NULL_VOID(scrollable_);
    scrollable_->StartListSnapAnimation(scrollSnapDelta, scrollSnapVelocity, snapTrigByScrollBar_);
}

void ListPattern::SetEdgeEffectCallback(const RefPtr<ScrollEdgeEffect>& scrollEffect)
{
    auto leadingCallback = [weak = AceType::WeakClaim(this)]() -> double {
        auto list = weak.Upgrade();
        CHECK_NULL_RETURN(list, 0.0);
        auto endPos = list->endMainPos_;
        auto startPos = list->startMainPos_;
        float leading = list->contentMainSize_ - (endPos - startPos) - list->contentEndOffset_;
        if (list->isStackFromEnd_) {
            return leading;
        }
        return (list->startIndex_ == 0) ? std::min(leading, list->contentStartOffset_) : leading;
    };
    auto trailingCallback = [weak = AceType::WeakClaim(this)]() -> double {
        auto list = weak.Upgrade();
        CHECK_NULL_RETURN(list, 0.0);
        auto startMainPos = list->startMainPos_;
        auto endMainPos = list->endMainPos_;
        auto contentMainSize = list->contentMainSize_ - list->contentEndOffset_ - list->contentStartOffset_;
        if (list->startIndex_ == 0 && GreatNotEqual(contentMainSize, endMainPos - startMainPos) &&
            list->isStackFromEnd_) {
            return contentMainSize - endMainPos + startMainPos;
        }
        return list->contentStartOffset_;
    };
    scrollEffect->SetCurrentPositionCallback([weak = AceType::WeakClaim(this)]() -> double {
        auto list = weak.Upgrade();
        CHECK_NULL_RETURN(list, 0.0);
        return list->startMainPos_ - list->currentDelta_;
    });
    scrollEffect->SetLeadingCallback(leadingCallback);
    scrollEffect->SetTrailingCallback(trailingCallback);
    scrollEffect->SetInitLeadingCallback(leadingCallback);
    scrollEffect->SetInitTrailingCallback(trailingCallback);
}

void ListPattern::InitOnKeyEvent(const RefPtr<FocusHub>& focusHub)
{
    auto onKeyEvent = [wp = WeakClaim(this)](const KeyEvent& event) -> bool {
        auto pattern = wp.Upgrade();
        CHECK_NULL_RETURN(pattern, false);
        return pattern->OnKeyEvent(event);
    };
    focusHub->SetOnKeyEventInternal(std::move(onKeyEvent));
}

bool ListPattern::OnKeyEvent(const KeyEvent& event)
{
    if (event.action != KeyAction::DOWN) {
        return false;
    }
    if (event.code == KeyCode::KEY_PAGE_DOWN) {
        ScrollPage(false);
        return true;
    }
    if (event.code == KeyCode::KEY_PAGE_UP) {
        ScrollPage(true);
        return true;
    }
    if (FocusHub::IsFocusStepKey(event.code) && ScrollToLastFocusIndex(event)) {
        return true;
    }
    if (HandleArrowKeyScroll(event)) {
        return true;
    }
    return false;
}

WeakPtr<FocusHub> ListPattern::GetNextFocusNode(FocusStep step, const WeakPtr<FocusHub>& currentFocusNode)
{
    auto curFocus = currentFocusNode.Upgrade();
    CHECK_NULL_RETURN(curFocus, nullptr);
    auto curFrame = curFocus->GetFrameNode();
    CHECK_NULL_RETURN(curFrame, nullptr);
    auto curPattern = curFrame->GetPattern();
    CHECK_NULL_RETURN(curPattern, nullptr);
    auto curItemPattern = AceType::DynamicCast<ListItemPattern>(curPattern);
    auto curIndex = -1;
    auto curIndexInGroup = -1;
    if (!curItemPattern) {
        auto parentNode = curFrame->GetParentFrameNode();
        CHECK_NULL_RETURN(parentNode, nullptr);
        auto parentPattern = AceType::DynamicCast<ListItemGroupPattern>(parentNode->GetPattern());
        CHECK_NULL_RETURN(parentPattern, nullptr);
        if (parentPattern->GetHeaderNode() == curFrame) {
            curIndex = parentPattern->GetIndexInList();
            curIndexInGroup = -1;
        } else if (parentPattern->GetFooterNode() == curFrame) {
            curIndex = parentPattern->GetIndexInList();
            curIndexInGroup = parentPattern->GetTotalItemCount();
        } else {
            return nullptr;
        }
    } else {
        curIndex = curItemPattern->GetIndexInList();
        curIndexInGroup = curItemPattern->GetIndexInListItemGroup();
    }

    auto listProperty = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(listProperty, nullptr);
    auto isVertical = listProperty->GetListDirection().value_or(Axis::VERTICAL) == Axis::VERTICAL;
    auto curListItemGroupPara = GetListItemGroupParameter(curFrame);
    if (curIndex < 0 || curIndex > maxListItemIndex_) {
        return nullptr;
    }

    auto moveStep = 0;
    auto nextIndex = curIndex;
    auto nextIndexInGroup = curIndexInGroup;
    if (lanes_ <= 1) {
        if ((isVertical && step == FocusStep::UP_END) || (!isVertical && step == FocusStep::LEFT_END)) {
            moveStep = 1;
            nextIndex = 0;
            nextIndexInGroup = -1;
        } else if ((isVertical && step == FocusStep::DOWN_END) || (!isVertical && step == FocusStep::RIGHT_END)) {
            moveStep = -1;
            nextIndex = maxListItemIndex_;
            nextIndexInGroup = -1;
        } else if ((isVertical && (step == FocusStep::DOWN)) || (!isVertical && step == FocusStep::RIGHT) ||
                   (step == FocusStep::TAB)) {
            moveStep = 1;
            if ((curIndexInGroup == -1 && !curListItemGroupPara.hasHeader) ||
                (curIndexInGroup == curListItemGroupPara.itemEndIndex && !curListItemGroupPara.hasFooter) ||
                (curIndexInGroup > curListItemGroupPara.itemEndIndex)) {
                nextIndex = curIndex + moveStep;
                nextIndexInGroup = -1;
            } else {
                nextIndexInGroup = curIndexInGroup + moveStep;
            }
        } else if ((isVertical && step == FocusStep::UP) || (!isVertical && step == FocusStep::LEFT) ||
                   (step == FocusStep::SHIFT_TAB)) {
            moveStep = -1;
            if (curIndexInGroup == 0 && curListItemGroupPara.hasHeader) {
                nextIndexInGroup = -1;
            } else if ((curIndexInGroup == -1) || (curIndexInGroup <= 0)) {
                nextIndex = curIndex + moveStep;
                nextIndexInGroup = -1;
            } else {
                nextIndexInGroup = curIndexInGroup + moveStep;
            }
        }
    } else {
        if ((step == FocusStep::UP_END) || (step == FocusStep::LEFT_END)) {
            moveStep = 1;
            nextIndex = 0;
            nextIndexInGroup = -1;
        } else if ((step == FocusStep::DOWN_END) || (step == FocusStep::RIGHT_END)) {
            moveStep = -1;
            nextIndex = maxListItemIndex_;
            nextIndexInGroup = -1;
        } else if ((isVertical && (step == FocusStep::DOWN)) || (!isVertical && step == FocusStep::RIGHT)) {
            if (curIndexInGroup == -1) {
                moveStep = lanes_;
                nextIndex = GetNextLineFocusIndex(curIndex);
                nextIndexInGroup = -1;
            } else {
                moveStep = curListItemGroupPara.lanes;
                nextIndexInGroup = curIndexInGroup + moveStep;
                VerifyFocusIndex(nextIndex, nextIndexInGroup, curListItemGroupPara);
            }
        } else if ((isVertical && step == FocusStep::UP) || (!isVertical && step == FocusStep::LEFT)) {
            if (curIndexInGroup == -1) {
                moveStep = -lanes_;
                nextIndex = curIndex + moveStep;
                nextIndexInGroup = -1;
            } else {
                moveStep = -curListItemGroupPara.lanes;
                nextIndexInGroup = curIndexInGroup + moveStep;
                VerifyFocusIndex(nextIndex, nextIndexInGroup, curListItemGroupPara);
            }
        } else if ((isVertical && (step == FocusStep::RIGHT)) || (!isVertical && step == FocusStep::DOWN)) {
            moveStep = 1;
            if (((curIndexInGroup == -1) && ((curIndex - (lanes_ - 1)) % lanes_ != 0)) ||
                ((curIndexInGroup != -1) &&
                    ((curIndexInGroup - (curListItemGroupPara.lanes - 1)) % curListItemGroupPara.lanes == 0))) {
                nextIndex = curIndex + moveStep;
                nextIndexInGroup = -1;
            } else if ((curIndexInGroup != -1) &&
                       ((curIndexInGroup - (curListItemGroupPara.lanes - 1)) % curListItemGroupPara.lanes != 0)) {
                nextIndexInGroup = curIndexInGroup + moveStep;
            }
        } else if ((isVertical && step == FocusStep::LEFT) || (!isVertical && step == FocusStep::UP)) {
            moveStep = -1;
            if (((curIndexInGroup == -1) && (curIndex % lanes_ != 0)) ||
                ((curIndexInGroup != -1) && (curIndexInGroup % curListItemGroupPara.lanes == 0))) {
                nextIndex = curIndex + moveStep;
                nextIndexInGroup = -1;
            } else if ((curIndexInGroup != -1) && (curIndexInGroup % curListItemGroupPara.lanes != 0)) {
                nextIndexInGroup = curIndexInGroup + moveStep;
            }
        } else if (step == FocusStep::TAB) {
            moveStep = 1;
            if ((curIndexInGroup == -1) || (curIndexInGroup >= curListItemGroupPara.itemEndIndex)) {
                nextIndex = curIndex + moveStep;
                nextIndexInGroup = -1;
            } else {
                nextIndexInGroup = curIndexInGroup + moveStep;
            }
        } else if (step == FocusStep::SHIFT_TAB) {
            moveStep = -1;
            if ((curIndexInGroup == -1) || (curIndexInGroup <= 0)) {
                nextIndex = curIndex + moveStep;
                nextIndexInGroup = -1;
            } else {
                nextIndexInGroup = curIndexInGroup + moveStep;
            }
        }
    }
    while (nextIndex >= 0 && nextIndex <= maxListItemIndex_) {
        if ((nextIndex == curIndex) && (curIndexInGroup == nextIndexInGroup)) {
            return nullptr;
        }
        auto nextFocusNode =
            ScrollAndFindFocusNode(nextIndex, curIndex, nextIndexInGroup, curIndexInGroup, moveStep, step);
        if (nextFocusNode.Upgrade()) {
            return nextFocusNode;
        }
        if (nextIndexInGroup > -1) {
            nextIndexInGroup += moveStep;
        } else {
            nextIndex += moveStep;
        }
    }
    return nullptr;
}

void ListPattern::VerifyFocusIndex(int32_t& nextIndex, int32_t& nextIndexInGroup, const ListItemGroupPara& param)
{
    if (nextIndexInGroup < 0) {
        nextIndex--;
        nextIndexInGroup = -1;
    } else if (nextIndexInGroup > param.itemEndIndex) {
        if (param.lanes > 1 &&
            nextIndexInGroup <= param.itemEndIndex + param.lanes - param.itemEndIndex % param.lanes - 1) {
            nextIndexInGroup = param.itemEndIndex;
        } else {
            nextIndex++;
            nextIndexInGroup = -1;
        }
    }
}

int32_t ListPattern::GetNextLineFocusIndex(int32_t currIndex)
{
    int32_t nextIndex = currIndex + lanes_;
    if (nextIndex <= maxListItemIndex_) {
        return nextIndex;
    }
    auto it1 = itemPosition_.find(currIndex);
    if (it1 == itemPosition_.end()) {
        return nextIndex;
    }
    auto it2 = itemPosition_.find(maxListItemIndex_);
    if (it2 == itemPosition_.end()) {
        return maxListItemIndex_;
    }
    if (NearEqual(it1->second.startPos, it2->second.startPos)) {
        return nextIndex;
    }
    return maxListItemIndex_;
}

WeakPtr<FocusHub> ListPattern::GetChildFocusNodeByIndex(int32_t tarMainIndex, int32_t tarGroupIndex)
{
    auto listFrame = GetHost();
    CHECK_NULL_RETURN(listFrame, nullptr);
    auto listFocus = listFrame->GetFocusHub();
    CHECK_NULL_RETURN(listFocus, nullptr);
    WeakPtr<FocusHub> target;
    listFocus->AnyChildFocusHub([&target, tarMainIndex, tarGroupIndex](const RefPtr<FocusHub>& childFocus) {
        if (!childFocus->IsFocusable()) {
            return false;
        }
        auto childFrame = childFocus->GetFrameNode();
        if (!childFrame) {
            return false;
        }
        auto childPattern = childFrame->GetPattern();
        if (!childPattern) {
            return false;
        }
        auto childItemPattern = AceType::DynamicCast<ListItemPattern>(childPattern);
        if (!childItemPattern) {
            auto parentNode = childFrame->GetParentFrameNode();
            CHECK_NULL_RETURN(parentNode, false);
            auto parentPattern = AceType::DynamicCast<ListItemGroupPattern>(parentNode->GetPattern());
            CHECK_NULL_RETURN(parentPattern, false);
            if (parentPattern->GetIndexInList() == tarMainIndex) {
                if ((parentPattern->GetHeaderNode() == childFrame && tarGroupIndex == -1) ||
                    (parentPattern->GetFooterNode() == childFrame &&
                     tarGroupIndex == parentPattern->GetTotalItemCount())) {
                    target = childFocus;
                    return true;
                }
            }
            return false;
        }
        auto curIndex = childItemPattern->GetIndexInList();
        auto curIndexInGroup = childItemPattern->GetIndexInListItemGroup();
        if (curIndex == tarMainIndex && curIndexInGroup == tarGroupIndex) {
            target = childFocus;
            return true;
        }
        return false;
    });
    return target;
}

bool ListPattern::ScrollToNode(const RefPtr<FrameNode>& focusFrameNode)
{
    CHECK_NULL_RETURN(focusFrameNode, false);
    auto focusPattern = focusFrameNode->GetPattern<ListItemPattern>();
    CHECK_NULL_RETURN(focusPattern, false);
    auto curIndex = focusPattern->GetIndexInList();
    SetAccessibilityScrollSource(AccessibilityScrollSource::USER); // triggered by smart gesture
    ScrollToIndex(curIndex, smooth_, GetScrollToNodeAlign());
    auto pipeline = GetContext();
    if (pipeline) {
        pipeline->FlushUITasks();
    }
    return true;
}

ScrollOffsetAbility ListPattern::GetScrollOffsetAbility(bool isAccessibility)
{
    return {
        [wp = WeakClaim(this), isAccessibility](float moveOffset) -> bool {
            auto pattern = wp.Upgrade();
            CHECK_NULL_RETURN(pattern, false);
            if (isAccessibility) {
                pattern->SetAccessibilityScrollSource(AccessibilityScrollSource::ACCESSIBILITY);
            } else {
                pattern->SetAccessibilityScrollSource(AccessibilityScrollSource::FOCUS);
            }
            pattern->ScrollBy(-moveOffset);
            return true;
        },
        GetAxis(),
        IsScrollSnapAlignCenter() ? 0 : contentStartOffset_,
        IsScrollSnapAlignCenter() ? 0 : contentEndOffset_,
    };
}

namespace {
bool IsActiveVisibleOnMainTree(const RefPtr<FrameNode>& node)
{
    return node && node->IsActive() && node->IsVisible() && node->IsOnMainTree();
}

bool IsHeaderOrFooterFocusTarget(const RefPtr<FrameNode>& target, const ListItemGroupPattern& group)
{
    const auto header = group.GetHeader();
    const auto footer = group.GetFooter();
    const auto host = group.GetHost();
    for (RefPtr<UINode> node = target; node && node != host; node = node->GetParent()) {
        if (node == header || node == footer) {
            return true;
        }
    }
    return false;
}

RefPtr<FrameNode> FindFocusItemGroup(const FrameNode& list, const RefPtr<FrameNode>& target)
{
    auto child = target;
    for (auto parent = child->GetParentFrameNode(); parent; parent = parent->GetParentFrameNode()) {
        if (AceType::RawPtr(parent) == &list) {
            // When the Group itself draws focus, its rectangle already includes both ends.
            return child != target && child->GetTag() == V2::LIST_ITEM_GROUP_ETS_TAG ? child : nullptr;
        }
        child = parent;
    }
    return nullptr;
}

RefPtr<ListItemGroupPattern> GetVisibleFocusItemGroup(const ListPattern& list, const RefPtr<FrameNode>& target)
{
    auto host = list.GetHost();
    CHECK_NULL_RETURN(host && target, nullptr);
    auto groupNode = FindFocusItemGroup(*host, target);
    CHECK_NULL_RETURN(IsActiveVisibleOnMainTree(groupNode), nullptr);
    auto group = groupNode->GetPattern<ListItemGroupPattern>();
    CHECK_NULL_RETURN(group, nullptr);
    const auto& positions = list.GetItemPosition();
    const auto position = positions.find(group->GetIndexInList());
    if (position == positions.end() || !position->second.isGroup || position->second.id != groupNode->GetId()) {
        return nullptr;
    }
    return group;
}

struct FocusStickyGroup {
    RefPtr<ListItemGroupPattern> group;
    V2::StickyStyle style;
};

std::optional<FocusStickyGroup> GetFocusStickyGroup(const ListPattern& list, const RefPtr<FrameNode>& target)
{
    const auto property = list.GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(property, std::nullopt);
    const auto sticky = property->GetStickyStyle().value_or(V2::StickyStyle::NONE);
    if (sticky == V2::StickyStyle::NONE) {
        return std::nullopt;
    }
    auto group = GetVisibleFocusItemGroup(list, target);
    if (!group || IsHeaderOrFooterFocusTarget(target, *group)) {
        return std::nullopt;
    }
    return FocusStickyGroup { std::move(group), sticky };
}

struct FocusRange {
    float start = 0.0f;
    float end = 0.0f;

    float Length() const
    {
        return std::max(end - start, 0.0f);
    }

    bool Contains(float point) const
    {
        return GreatOrEqual(end, start) && GreatOrEqual(point, start) && LessOrEqual(point, end);
    }

    FocusRange Shifted(float offset) const
    {
        return { start + offset, end + offset };
    }
};

struct FocusStickyAlignmentInfo {
    // Physical main-axis intervals relative to the List content origin.
    FocusRange target;
    FocusRange currentSafeViewport;
    FocusRange normalStickyViewport;
    FocusRange normalStickySafeViewport;
};

std::optional<FocusRange> GetNormalStickyRange(const ListItemGroupPattern& group, bool header,
    const FocusScrollGeometry& geometry, Axis axis, FocusRange& currentRange)
{
    if (!group.GetStickyOffset(header)) {
        return std::nullopt;
    }
    // Resolving a custom header or footer can render it and change the layout record.
    const auto node = AceType::DynamicCast<FrameNode>(header ? group.GetHeaderNode() : group.GetFooterNode());
    const auto& stickyOffset = group.GetStickyOffset(header);
    if (!stickyOffset || !IsActiveVisibleOnMainTree(node) || stickyOffset->nodeId != node->GetId() ||
        !node->GetRenderContext() || !std::isfinite(stickyOffset->normalOffset)) {
        return std::nullopt;
    }
    const auto start = GetMainAxisOffset(node->GetTransformRelativeOffset(), axis) - geometry.viewportStartInWindow;
    const auto end = start + node->GetPaintRectWithTransform().GetSize().MainSize(axis);
    if (!std::isfinite(start) || !std::isfinite(end) || !GreatNotEqual(end, start)) {
        return std::nullopt;
    }
    currentRange = { start, end };
    const auto normalRange = currentRange.Shifted(stickyOffset->normalOffset);
    return std::isfinite(normalRange.start) && std::isfinite(normalRange.end) ?
        std::optional<FocusRange>(normalRange) : std::nullopt;
}

FocusRange IntersectFocusRanges(FocusRange first, FocusRange second)
{
    return { std::max(first.start, second.start), std::min(first.end, second.end) };
}

std::optional<FocusRange> GetBaseFocusViewport(const FocusScrollGeometry& geometry, const MoveOffsetParam& param,
    bool reverse, ScrollAlign align)
{
    if (!std::isfinite(param.contentStartOffset) || !std::isfinite(param.contentEndOffset)) {
        return std::nullopt;
    }
    const double margin = param.noNeedMargin ? 0.0 : geometry.focusMargin;
    const double startInset = std::max(margin, static_cast<double>(param.contentStartOffset));
    const double endInset = std::max(margin, static_cast<double>(param.contentEndOffset));
    // Match fixed alignment's logical safe interval before intersecting it with sticky bands.
    if (align != ScrollAlign::AUTO && LessOrEqual(geometry.viewportLength - endInset, startInset)) {
        return std::nullopt;
    }
    return FocusRange { static_cast<float>(reverse ? endInset : startInset),
        static_cast<float>(geometry.viewportLength - (reverse ? startInset : endInset)) };
}

std::optional<FocusStickyAlignmentInfo> GetFocusStickyAlignmentInfo(const FocusStickyGroup& stickyGroup,
    const FocusScrollGeometry& geometry, Axis axis, bool reverse, FocusRange baseSafeViewport)
{
    FocusRange currentViewport { 0.0f, geometry.viewportLength };
    auto normalStickyViewport = currentViewport;
    bool hasStickyRange = false;
    for (const bool header : { true, false }) {
        if (stickyGroup.style != V2::StickyStyle::BOTH &&
            stickyGroup.style != (header ? V2::StickyStyle::HEADER : V2::StickyStyle::FOOTER)) {
            continue;
        }
        FocusRange currentRange;
        const auto normalRange = GetNormalStickyRange(*stickyGroup.group, header, geometry, axis, currentRange);
        if (!normalRange) {
            continue;
        }
        hasStickyRange = true;
        const bool inViewport = GreatNotEqual(currentRange.end, 0.0f) &&
            LessNotEqual(currentRange.start, geometry.viewportLength);
        const bool atPhysicalStart = header != reverse;
        if (atPhysicalStart) {
            normalStickyViewport.start = std::max(normalStickyViewport.start, normalRange->end);
            if (inViewport) {
                currentViewport.start = std::max(currentViewport.start, currentRange.end);
            }
        } else {
            normalStickyViewport.end = std::min(normalStickyViewport.end, normalRange->start);
            if (inViewport) {
                currentViewport.end = std::min(currentViewport.end, currentRange.start);
            }
        }
    }
    if (!hasStickyRange) {
        return std::nullopt;
    }

    const FocusRange target { geometry.targetStartInViewport, geometry.targetStartInViewport + geometry.targetLength };
    return FocusStickyAlignmentInfo { target, IntersectFocusRanges(baseSafeViewport, currentViewport),
        normalStickyViewport, IntersectFocusRanges(baseSafeViewport, normalStickyViewport) };
}

struct FocusAlignmentOffsets {
    // Physical displacements for the two logical alignment choices.
    float startAlignmentOffset;
    float endAlignmentOffset;
};

std::optional<FocusAlignmentOffsets> GetFocusStickyOffsets(const FocusStickyAlignmentInfo& info, bool reverse)
{
    const auto offsetToViewportStart = info.normalStickySafeViewport.start - info.target.start;
    const auto offsetToViewportEnd = info.normalStickySafeViewport.end - info.target.end;
    if (!std::isfinite(offsetToViewportStart) || !std::isfinite(offsetToViewportEnd)) {
        return std::nullopt;
    }
    return reverse ? FocusAlignmentOffsets { offsetToViewportEnd, offsetToViewportStart }
                   : FocusAlignmentOffsets { offsetToViewportStart, offsetToViewportEnd };
}

bool IsFocusRangeFullyExposed(FocusRange target, FocusRange viewport)
{
    return viewport.Contains(target.start) && viewport.Contains(target.end);
}

std::optional<float> GetStickyCenterOffsetWhenNeeded(const FocusScrollGeometry& geometry,
    const FocusMoveOffsetParam& param, const FocusStickyAlignmentInfo& info)
{
    const auto& visible = info.currentSafeViewport;
    if (GreatNotEqual(visible.end, visible.start) &&
        (IsFocusRangeFullyExposed(info.target, visible) || IsFocusRangeFullyExposed(visible, info.target))) {
        return 0.0f;
    }
    // Sticky content only affects visibility. Center in the whole List without a second visibility check.
    auto center = param;
    center.mode = FocusScrollMode::ALWAYS;
    return ScrollableUtils::GetFocusMoveOffset(geometry, center);
}

float GetExposedFocusScore(FocusRange target, FocusRange viewport)
{
    // A zero-length target is exposed when its point touches or lies within the visible interval.
    return NearZero(target.Length()) ? (viewport.Contains(target.start) ? 1.0f : 0.0f) :
        IntersectFocusRanges(target, viewport).Length();
}

float ClampFocusOffsetToKnownListBounds(const ListPattern& list, float currentDelta, float offset, bool reverse)
{
    const auto logicalOffset = reverse ? -offset : offset;
    const auto overflow = list.GetOutBoundaryOffset(currentDelta - logicalOffset);
    const float clipped = Positive(logicalOffset) ?
        std::max(0.0f, logicalOffset - static_cast<float>(overflow.start)) :
        std::min(0.0f, logicalOffset + static_cast<float>(overflow.end));
    return reverse ? -clipped : clipped;
}

int32_t CompareFocusExposure(float firstOffset, float secondOffset, FocusRange target,
    FocusRange safeViewport, FocusRange viewport)
{
    for (const auto& range : { safeViewport, viewport }) {
        const auto first = GetExposedFocusScore(target.Shifted(firstOffset), range);
        const auto second = GetExposedFocusScore(target.Shifted(secondOffset), range);
        if (!NearEqual(first, second)) {
            return GreatNotEqual(first, second) ? 1 : -1;
        }
    }
    return 0;
}

void TraceFocusStickyViewport(const FrameNode& target, const ListItemGroupPattern& group, ScrollAlign align,
    const FocusStickyAlignmentInfo& info)
{
    ACE_LAYOUT_SCOPED_TRACE("Configured focus scroll group:target:%d groupIndex:%d align:%d "
        "currentSafePx:[%f,%f] normalSafePx:[%f,%f] normalViewportPx:[%f,%f]",
        target.GetId(), group.GetIndexInList(), static_cast<int32_t>(align),
        info.currentSafeViewport.start, info.currentSafeViewport.end, info.normalStickySafeViewport.start,
        info.normalStickySafeViewport.end, info.normalStickyViewport.start, info.normalStickyViewport.end);
}

float SelectAutoFocusOffset(const ListPattern& list, float currentDelta, const FocusStickyAlignmentInfo& info,
    const FocusAlignmentOffsets& offsets, bool reverse)
{
    const auto start = ClampFocusOffsetToKnownListBounds(list, currentDelta, offsets.startAlignmentOffset, reverse);
    const auto end = ClampFocusOffsetToKnownListBounds(list, currentDelta, offsets.endAlignmentOffset, reverse);
    const auto comparison =
        CompareFocusExposure(end, start, info.target, info.normalStickySafeViewport, info.normalStickyViewport);
    const bool preferEnd = comparison > 0 || (comparison == 0 && LessNotEqual(std::abs(end), std::abs(start)));
    const auto bestOffset = preferEnd ? end : start;
    // The current position is the improvement baseline, not a third alignment candidate.
    const auto improvement =
        CompareFocusExposure(bestOffset, 0.0f, info.target, info.normalStickySafeViewport, info.normalStickyViewport);
    const auto selectedOffset = improvement > 0 ? bestOffset : 0.0f;
    // These offsets use physical coordinates. The layer trace shows the request after applying IsReverse().
    // START/END with WHEN_NEEDED can use this comparison and still request their specified offset.
    ACE_LAYOUT_SCOPED_TRACE("Configured focus scroll group:candidates startReachablePhysicalOffsetPx:%f "
        "endReachablePhysicalOffsetPx:%f autoCandidatePhysicalOffsetPx:%f", start, end, selectedOffset);
    return selectedOffset;
}
} // namespace

std::optional<float> ListPattern::GetFocusMoveOffset(
    const RefPtr<FrameNode>& target, const FocusMoveOffsetParam& param) const
{
    const auto geometry = ScrollableUtils::GetFocusScrollGeometry(GetHost(), target, param.axis);
    CHECK_NULL_RETURN(geometry, std::nullopt);
    const bool centerWhenNeeded = param.align == ScrollAlign::CENTER && param.mode == FocusScrollMode::WHEN_NEEDED;
    if (!centerWhenNeeded && param.align != ScrollAlign::START && param.align != ScrollAlign::END) {
        return ScrollableUtils::GetFocusMoveOffset(*geometry, param);
    }
    const auto stickyGroup = GetFocusStickyGroup(*this, target);
    if (!stickyGroup) {
        return ScrollableUtils::GetFocusMoveOffset(*geometry, param);
    }
    const MoveOffsetParam insets {
        .contentStartOffset = param.contentStartOffset, .contentEndOffset = param.contentEndOffset
    };
    const auto baseViewport = GetBaseFocusViewport(*geometry, insets, param.isReverse, param.align);
    CHECK_NULL_RETURN(baseViewport, std::nullopt);
    const auto info = GetFocusStickyAlignmentInfo(*stickyGroup, *geometry, param.axis, param.isReverse, *baseViewport);
    if (!info) {
        return ScrollableUtils::GetFocusMoveOffset(*geometry, param);
    }
    if (centerWhenNeeded) {
        TraceFocusStickyViewport(*target, *stickyGroup->group, param.align, *info);
        return GetStickyCenterOffsetWhenNeeded(*geometry, param, *info);
    }
    if (param.mode == FocusScrollMode::WHEN_NEEDED &&
        IsFocusRangeFullyExposed(info->target, info->currentSafeViewport)) {
        TraceFocusStickyViewport(*target, *stickyGroup->group, param.align, *info);
        return 0.0f;
    }
    const auto offsets = GetFocusStickyOffsets(*info, param.isReverse);
    CHECK_NULL_RETURN(offsets, std::nullopt);
    ACE_LAYOUT_SCOPED_TRACE("Configured focus scroll group:target:%d groupIndex:%d align:%d "
        "currentSafePx:[%f,%f] normalSafePx:[%f,%f] normalViewportPx:[%f,%f] "
        "startPhysicalOffsetPx:%f endPhysicalOffsetPx:%f",
        target->GetId(), stickyGroup->group->GetIndexInList(), static_cast<int32_t>(param.align),
        info->currentSafeViewport.start, info->currentSafeViewport.end, info->normalStickySafeViewport.start,
        info->normalStickySafeViewport.end, info->normalStickyViewport.start, info->normalStickyViewport.end,
        offsets->startAlignmentOffset, offsets->endAlignmentOffset);
    if (param.mode == FocusScrollMode::WHEN_NEEDED &&
        NearZero(SelectAutoFocusOffset(*this, currentDelta_, *info, *offsets, param.isReverse))) {
        return 0.0f;
    }
    return param.align == ScrollAlign::START ? offsets->startAlignmentOffset : offsets->endAlignmentOffset;
}

std::optional<float> ListPattern::TryGetFocusAutoScrollOffset(
    const RefPtr<FrameNode>& target, const MoveOffsetParam& param) const
{
    const auto stickyGroup = GetFocusStickyGroup(*this, target);
    CHECK_NULL_RETURN(stickyGroup, std::nullopt);
    const auto axis = GetAxis();
    const auto geometry = ScrollableUtils::GetFocusScrollGeometry(GetHost(), target, axis);
    CHECK_NULL_RETURN(geometry, std::nullopt);
    const bool reverse = IsReverse();
    const auto baseViewport = GetBaseFocusViewport(*geometry, param, reverse, ScrollAlign::AUTO);
    CHECK_NULL_RETURN(baseViewport, std::nullopt);
    const auto info = GetFocusStickyAlignmentInfo(*stickyGroup, *geometry, axis, reverse, *baseViewport);
    CHECK_NULL_RETURN(info, std::nullopt);
    TraceFocusStickyViewport(*target, *stickyGroup->group, ScrollAlign::AUTO, *info);
    if (IsFocusRangeFullyExposed(info->target, info->currentSafeViewport)) {
        return 0.0f;
    }
    const auto offsets = GetFocusStickyOffsets(*info, reverse);
    CHECK_NULL_RETURN(offsets, std::nullopt);
    return SelectAutoFocusOffset(*this, currentDelta_, *info, *offsets, reverse);
}

std::function<bool(int32_t)> ListPattern::GetScrollIndexAbility()
{
    return [wp = WeakClaim(this)](int32_t index) -> bool {
        auto pattern = wp.Upgrade();
        CHECK_NULL_RETURN(pattern, false);
        pattern->SetAccessibilityScrollSource(AccessibilityScrollSource::FOCUS);
        if (index == FocusHub::SCROLL_TO_HEAD) {
            // When the focus framework calls to find Head and Tail, it should reset. Otherwise, due to scrolling, the
            // newly acquired focus will immediately lose focus and set depend to SELF.
            pattern->ResetFocusIndex();
            pattern->ResetGroupFocusIndex();
            pattern->ScrollToIndex(0, false, ScrollAlign::START);
        } else if (index == FocusHub::SCROLL_TO_TAIL) {
            pattern->ResetFocusIndex();
            pattern->ResetGroupFocusIndex();
            pattern->ScrollToIndex(ListLayoutAlgorithm::LAST_ITEM, false, ScrollAlign::END);
        } else {
            pattern->ScrollToIndex(index, false, ScrollAlign::AUTO);
        }
        return true;
    };
}

WeakPtr<FocusHub> ListPattern::ScrollAndFindFocusNode(int32_t nextIndex, int32_t curIndex, int32_t& nextIndexInGroup,
    int32_t curIndexInGroup, int32_t moveStep, FocusStep step)
{
    SetAccessibilityScrollSource(AccessibilityScrollSource::FOCUS);
    bool isScrollIndex = ScrollListForFocus(nextIndex, curIndex, nextIndexInGroup);
    bool needFindNextFocusNode = ScrollListItemGroupForFocus(
        nextIndex, curIndex, nextIndexInGroup, curIndexInGroup, moveStep, step, isScrollIndex);

    return needFindNextFocusNode ? GetChildFocusNodeByIndex(nextIndex, nextIndexInGroup) : nullptr;
}

bool ListPattern::ScrollListForFocus(int32_t nextIndex, int32_t curIndex, int32_t nextIndexInGroup)
{
    auto isScrollIndex = false;
    auto pipeline = GetContext();
    CHECK_NULL_RETURN(pipeline, isScrollIndex);
    if (nextIndex < startIndex_ && nextIndexInGroup == -1) {
        isScrollIndex = true;
        ScrollToIndex(nextIndex, false, ScrollAlign::START);
        pipeline->FlushUITasks();
    } else if (nextIndex > endIndex_ && nextIndexInGroup == -1) {
        isScrollIndex = true;
        ScrollToIndex(nextIndex, false, ScrollAlign::END);
        pipeline->FlushUITasks();
    } else if (nextIndexInGroup == -1 && HandleDisplayedChildFocus(nextIndex, curIndex)) {
        isScrollIndex = true;
        pipeline->FlushUITasks();
    }
    return isScrollIndex;
}

bool ListPattern::HandleDisplayedChildFocus(int32_t nextIndex, int32_t curIndex)
{
    auto iter = itemPosition_.find(nextIndex);
    if (iter == itemPosition_.end()) {
        return false;
    }
    float targetPos = 0.0f;
    float startPos = iter->second.startPos;
    float endPos = iter->second.endPos;
    ScrollAlign align = ScrollAlign::AUTO;
    if (iter->second.isGroup) {
        auto host = GetHost();
        CHECK_NULL_RETURN(host, false);
        auto itemGroupWrapper = host->GetChildByIndex(nextIndex);
        CHECK_NULL_RETURN(itemGroupWrapper, false);
        auto itemGroup = itemGroupWrapper->GetHostNode();
        CHECK_NULL_RETURN(itemGroup, false);
        auto groupPattern = itemGroup->GetPattern<ListItemGroupPattern>();
        CHECK_NULL_RETURN(groupPattern, false);
        int32_t indexInGroup = nextIndex < curIndex ? groupPattern->GetEndIndexInGroup() : 0;
        if (!GetListItemGroupAnimatePosWithIndexInGroup(nextIndex, indexInGroup, startPos, align, targetPos)) {
            targetPos = startPos;
        }
    } else {
        GetListItemAnimatePos(startPos, endPos, align, targetPos);
    }
    if (Positive(targetPos)) {
        ScrollToIndex(nextIndex, false, ScrollAlign::END);
        return iter->second.isGroup;
    } else if (Negative(targetPos)) {
        ScrollToIndex(nextIndex, false, ScrollAlign::START);
        return iter->second.isGroup;
    }
    return false;
}

ScrollAlign ListPattern::CalcAlignForFocusToGroupItem(int32_t moveStep, FocusStep step) const
{
    // Extract method only for ScrollListItemGroupForFocus.
    ScrollAlign scrollAlign = ScrollAlign::END;
    if ((step == FocusStep::UP_END) || (step == FocusStep::LEFT_END) || (step == FocusStep::DOWN_END) ||
        (step == FocusStep::RIGHT_END)) {
        scrollAlign = moveStep < 0 ? ScrollAlign::END : ScrollAlign::START;
    } else {
        scrollAlign = moveStep < 0 ? ScrollAlign::START : ScrollAlign::END;
    }
    return scrollAlign;
}

int32_t ListPattern::CalcNextIndexInGroup(int32_t nextIndex, int32_t curIndex, int32_t curIndexInGroup,
    int32_t moveStep, ListItemGroupPara& nextListItemGroupPara) const
{
    // Extract method only for ScrollListItemGroupForFocus.
    int32_t nextIndexInGroup = -1;
    if (nextIndex != curIndex) {
        nextIndexInGroup = moveStep < 0 ? nextListItemGroupPara.itemEndIndex : 0;
    }
    if (moveStep == -1) {
        if (curIndexInGroup == -1 && nextListItemGroupPara.hasFooter) {
            nextIndexInGroup = nextListItemGroupPara.itemEndIndex + 1;
        }
    } else if (moveStep == 1) {
        if (!nextListItemGroupPara.hasHeader) {
            nextIndexInGroup = 0;
        } else {
            nextIndexInGroup = -1;
        }
    }
    return nextIndexInGroup;
}

bool ListPattern::ScrollListItemGroupForFocus(int32_t nextIndex, int32_t curIndex, int32_t& nextIndexInGroup,
    int32_t curIndexInGroup, int32_t moveStep, FocusStep step, bool isScrollIndex)
{
    auto pipeline = GetContext();
    CHECK_NULL_RETURN(pipeline, true);
    RefPtr<FrameNode> nextIndexNode;
    auto isNextInGroup = IsListItemGroup(nextIndex, nextIndexNode);
    if (!isNextInGroup || !nextIndexNode) {
        nextIndexInGroup = -1;
        return true;
    }
    auto nextListItemGroupPara = GetListItemGroupParameter(nextIndexNode);
    if (nextIndexInGroup == -1) {
        nextIndexInGroup = CalcNextIndexInGroup(nextIndex, curIndex, curIndexInGroup, moveStep, nextListItemGroupPara);
        if ((nextIndexInGroup < nextListItemGroupPara.displayStartIndex) ||
            (nextIndexInGroup > nextListItemGroupPara.displayEndIndex) || (isScrollIndex)) {
            ScrollAlign align = CalcAlignForFocusToGroupItem(moveStep, step);
            ScrollToItemInGroup(nextIndex, nextIndexInGroup, false, align);
            pipeline->FlushUITasks();
        }
    } else if (nextIndexInGroup > nextListItemGroupPara.itemEndIndex) {
        if (nextListItemGroupPara.hasFooter) {
            ScrollToIndex(nextIndex, false, ScrollAlign::END);
            pipeline->FlushUITasks();
        } else {
            nextIndexInGroup = -1;
            return false;
        }
    } else if ((nextIndexInGroup < curIndexInGroup) && (nextIndexInGroup < nextListItemGroupPara.displayStartIndex)) {
        ScrollToItemInGroup(nextIndex, nextIndexInGroup, false, ScrollAlign::START);
        pipeline->FlushUITasks();
    } else if ((nextIndexInGroup > curIndexInGroup) && (nextIndexInGroup > nextListItemGroupPara.displayEndIndex)) {
        ScrollToItemInGroup(nextIndex, nextIndexInGroup, false, ScrollAlign::END);
        pipeline->FlushUITasks();
    }
    return true;
}

void ListPattern::OnAnimateStop()
{
    if (!startingFastScroll_ && fastScrollPreparation_ && !childrenSize_ && posMap_) {
        posMap_->RemoveUnpositionedEntries();
    }
    if (!GetIsDragging() || GetScrollAbort()) {
        scrollStop_ = true;
        MarkDirtyNodeSelf();
        isScrollEnd_ = true;
    }
    ScrollablePattern::OnAnimateStop();
}

int32_t ListPattern::GetFirstIndex() const
{
    return startIndex_;
}

void ListPattern::ScrollTo(float position)
{
    StopAnimate();
    ScheduleCapiScrollCommand(true);
    jumpIndex_.reset();
    targetIndex_.reset();
    currentDelta_ = 0.0f;
    SetAnimateCanOverScroll(GetCanStayOverScroll());
    auto totalHeight = GetTotalHeight();
    if (Positive(totalHeight) && Positive(contentMainSize_)) {
        bool overStart = false;
        bool overEnd = false;
        if (GetCanStayOverScroll()) {
            auto maxOffset = totalHeight - contentMainSize_;
            overStart = LessNotEqual(position, -contentStartOffset_);
            overEnd = GreatNotEqual(position, maxOffset);
        }
        if (overStart || overEnd) {
            ACE_ENGINE_HISTOGRAM_ENUMERATION(SCROLLABLE_LIST "ScrollToCanOverOutOfRange",
                static_cast<int32_t>(overStart ? ListScrollToOutOfRangeType::OVER_START
                                               : ListScrollToOutOfRangeType::OVER_END),
                static_cast<int32_t>(ListScrollToOutOfRangeType::OVER_END));
        } else {
            ACE_ENGINE_HISTOGRAM_ENUMERATION(SCROLLABLE_LIST "ScrollToCanOverOutOfRange",
                static_cast<int32_t>(ListScrollToOutOfRangeType::NORMAL),
                static_cast<int32_t>(ListScrollToOutOfRangeType::OVER_END));
        }
    }
    UpdateCurrentOffset(GetTotalOffset() - position, SCROLL_FROM_JUMP);
    SetIsOverScroll(GetCanStayOverScroll());
    MarkDirtyNodeSelf();
    isScrollEnd_ = true;
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    ContentChangeReport(host, ContentChangeManager::SCROLL_TO, false);
}

void ListPattern::ResetScrollToIndexParams()
{
    targetIndex_.reset();
    targetIndexInGroup_.reset();
    scrollAlign_ = ScrollAlign::START;
}

ListFastScrollPreparation& ListPattern::GetOrCreateFastScrollPreparation()
{
    if (!fastScrollPreparation_) {
        fastScrollPreparation_ = std::make_unique<ListFastScrollPreparation>();
    }
    return *fastScrollPreparation_;
}

void ListPattern::CancelFastScrollForTargetChange()
{
    if (HasFastScrollRequest()) {
        StopScrollableAndAnimate();
    }
    CancelFastScroll();
}

void ListPattern::CancelFastScroll()
{
    if (fastScrollPreparation_ && !childrenSize_ && posMap_) {
        posMap_->RemoveUnpositionedEntries();
    }
    ScrollablePattern::CancelFastScroll();
    fastScrollPreparation_.reset();
}

void ListPattern::SetLayoutAlgorithmFastScrollParams(const RefPtr<ListLayoutAlgorithm>& algorithm)
{
    algorithm->SetFastScrollSkip(std::exchange(fastScrollSkip_, false));
    const auto* preparation = GetFastScrollPreparation();
    // The final animation frame still needs the nested known-size coordinates after clearing its target.
    algorithm->SetFastScrollKnownMainSize(
        childrenSize_ && preparation && preparation->preparation == FastScrollPreparation::READY);
    if (const auto* request = GetFastScrollRequest()) {
        algorithm->SetFastScrollTarget(request->index, request->align);
        algorithm->SetFastScrollMode(request->fastScrollMode);
        if (preparation && preparation->NeedsPreparation()) {
            algorithm->SetFastScrollPreparationOffset(request->extraOffset);
        }
    }
    if (preparation && preparation->preparedLayouts && !preparation->NeedsPreparation()) {
        algorithm->SetFastScrollPreparedLayouts(preparation->preparedLayouts);
    }
}

void ListPattern::ScrollToIndexFastScroll(int32_t index, bool smooth, ScrollAlign align,
    std::optional<float> extraOffset, FastScrollMode mode)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    if (!IsFastScrollEnabled(mode) || !smooth || host->GetTag() != V2::LIST_ETS_TAG) {
        ScrollToIndex(index, smooth, align, extraOffset);
        return;
    }
    int32_t count = host->GetTotalChildCount() - itemStartIndex_;
    if (index == ListLayoutAlgorithm::LAST_ITEM) {
        index = count - 1;
    }
    if (index < 0 || index >= count || !std::isfinite(extraOffset.value_or(0.0f))) {
        return;
    }
    StopScrollableAndAnimate();
    InitializeFastScrollRequest(index, align, extraOffset.value_or(0.0f), mode);
    if (childrenSize_ || MarkFastScrollVisibleTargetPrepared()) {
        TryStartFastScroll();
    }
    MarkDirtyNodeSelf();
}

void ListPattern::InitializeFastScrollRequest(int32_t index, ScrollAlign align, float extraOffset, FastScrollMode mode)
{
    CancelFastScroll();
    ResetScrollToIndexParams();
    jumpIndex_.reset();
    jumpIndexInGroup_.reset();
    scrollTarget_.reset();
    ResetExtraOffset();
    ResetLastSnapTargetIndex();
    predictSnapOffset_.reset();
    currentDelta_ = 0.0f;
    smooth_ = true;
    scrollTarget_ = ScrollToIndexTarget { index, extraOffset, align, 0.0f };
    scrollTarget_->fastScrollMode = mode;
    if (childrenSize_) {
        GetOrCreateFastScrollPreparation().preparation = FastScrollPreparation::READY;
    } else {
        GetOrCreateFastScrollPreparation().preparation = align == ScrollAlign::AUTO ?
            FastScrollPreparation::NEED_TARGET : FastScrollPreparation::NEED_WINDOW;
    }
}

bool ListPattern::MarkFastScrollVisibleTargetPrepared()
{
    const auto* request = GetFastScrollRequest();
    CHECK_NULL_RETURN(request, false);
    if (!isInitialized_ || prevMeasureBreak_ ||
        !Positive(contentMainSize_) || !NearZero(request->extraOffset)) {
        return false;
    }
    auto item = itemPosition_.find(request->index);
    if (item == itemPosition_.end() || item->second.isGroup || item->second.isLazyChild) {
        return false;
    }
    GetOrCreateFastScrollPreparation().preparation = FastScrollPreparation::READY;
    return true;
}

bool ListPattern::EstimateFastScrollPositions(int32_t firstMeasured, int32_t lastMeasured)
{
    CHECK_NULL_RETURN(posMap_, false);
    auto& request = *GetFastScrollRequest();
    if (childrenSize_) {
        return !Negative(posMap_->GetPositionInfo(request.index).mainSize);
    }
    if (GetFastScrollPreparation()->preparation == FastScrollPreparation::READY &&
        NearZero(request.extraOffset) && itemPosition_.count(request.index)) {
        return true;
    }
    if (GetFastScrollPreparation()->estimated && NearEqual(GetFastScrollPreparation()->estimatedSpace, spaceWidth_) &&
        !Negative(posMap_->GetPositionInfo(request.index).mainSize)) {
        return true;
    }
    posMap_->UpdateTotalCount(maxListItemIndex_ + 1);
    const auto anchor = itemPosition_.begin();
    const auto previous = posMap_->GetPositionInfo(anchor->first);
    const float previousPos = NonNegative(previous.mainPos) ? previous.mainPos :
        std::max(0.0f, static_cast<float>(currentOffset_ + anchor->second.startPos));
    ListPositionMap::EstimateRange range {
        std::min(anchor->first, request.index), std::max(anchor->first, request.index)
    };
    if (firstMeasured >= 0) {
        range.startIndex = std::min(range.startIndex, firstMeasured);
    }
    range.endIndex = std::max(range.endIndex, lastMeasured);
    const auto sample = posMap_->GetAverageRowHeight(lanes_);
    if (!sample || !posMap_->EstimatePositions(range, sample.value(), lanes_, spaceWidth_,
        lanesItemRange_, isStackFromEnd_)) {
        return false;
    }
    currentOffset_ += posMap_->GetPositionInfo(anchor->first).mainPos - previousPos;
    GetOrCreateFastScrollPreparation().estimated = true;
    GetOrCreateFastScrollPreparation().estimatedSpace = spaceWidth_;
    return true;
}

void ListPattern::ResolveFastScrollAlign()
{
    auto* request = GetFastScrollRequest();
    CHECK_NULL_VOID(request);
    if (request->align != ScrollAlign::AUTO ||
        GetFastScrollPreparation()->preparation == FastScrollPreparation::NEED_TARGET) {
        return;
    }
    auto info = posMap_->GetPositionInfo(request->index);
    float start = info.mainPos - currentOffset_;
    float end = start + info.mainSize;
    auto iter = itemPosition_.find(request->index);
    if (iter != itemPosition_.end() && (!childrenSize_ || iter->second.isGroup)) {
        start = iter->second.startPos;
        end = iter->second.endPos;
    }
    float target = CalculateTargetPos(start, end);
    float endTarget = 0.0f;
    GetListItemAnimatePos(start, end, ScrollAlign::END, endTarget);
    request->align = NearEqual(target, endTarget) ? ScrollAlign::END : ScrollAlign::START;
    if (NearZero(target) && request->align == ScrollAlign::START) {
        float startTarget = 0.0f;
        GetListItemAnimatePos(start, end, ScrollAlign::START, startTarget);
        // AUTO keeps an already visible item in place; do not reapply extraOffset each frame.
        request->extraOffset -= startTarget;
    }
}

bool ListPattern::GetFastScrollTargetPosition(float& position) const
{
    const auto* target = GetFastScrollRequest();
    CHECK_NULL_RETURN(target, false);
    auto info = posMap_->GetPositionInfo(target->index);
    if (Negative(info.mainSize)) {
        return false;
    }
    float start = info.mainPos - currentOffset_;
    float end = start + info.mainSize;
    auto iter = itemPosition_.find(target->index);
    if (iter != itemPosition_.end() && (!childrenSize_ || iter->second.isGroup)) {
        start = iter->second.startPos;
        end = iter->second.endPos;
    }
    GetListItemAnimatePos(start, end, target->align, position);
    position += target->extraOffset;
    if ((Positive(position) && IsAtBottom()) || (Negative(position) && IsAtTop())) {
        position = 0.0f;
    }
    position += currentOffset_;
    return std::isfinite(position);
}

bool ListPattern::HandleFastScrollTargetReached(float position)
{
    if (!NearEqual(position, currentOffset_, 0.1f)) {
        return false;
    }
    if (AnimateRunning()) {
        StopAnimate();
    } else {
        CancelFastScroll();
    }
    return true;
}

void ListPattern::UpdateFastScrollPositionMap()
{
    if (!GetFastScrollRequest() || prevMeasureBreak_) {
        return;
    }
    auto& request = *GetFastScrollRequest();
    if (request.index > maxListItemIndex_) {
        StopAnimate();
        return;
    }
    if (GetFastScrollPreparation()->preparation == FastScrollPreparation::UNSUPPORTED ||
        (lanes_ > 1 && GetFastScrollPreparation()->NeedsPreparation()) ||
        itemPosition_.empty()) {
        return;
    }
    if (lanes_ > 1 && !childrenSize_ && lanesItemRange_.empty()) {
        return;
    }
    if (!EstimateFastScrollPositions()) {
        TAG_LOGW(AceLogTag::ACE_LIST, "Fast scroll position estimation failed; cancel request.");
        CancelFastScroll();
    }
}

bool ListPattern::FallbackFastScroll()
{
    const auto* request = GetFastScrollRequest();
    if (!request || prevMeasureBreak_ ||
        GetFastScrollPreparation()->preparation != FastScrollPreparation::UNSUPPORTED) {
        return false;
    }
    const auto target = *request;
    ScrollToIndex(target.index, true, target.align, target.extraOffset);
    return true;
}

void ListPattern::TryStartFastScroll()
{
    const auto* request = GetFastScrollRequest();
    if (!request || prevMeasureBreak_ || itemPosition_.empty() || !Positive(contentMainSize_)) {
        return;
    }
    ResolveFastScrollAlign();
    if (GetFastScrollPreparation()->NeedsPreparation()) {
        MarkDirtyNodeSelf();
        return;
    }
    if (Positive(request->viewportSize) || GetFastScrollPreparation()->preparation != FastScrollPreparation::READY) {
        return;
    }
    float position = 0.0f;
    if (GetFastScrollTargetPosition(position) && !HandleFastScrollTargetReached(position)) {
        StartFastScrollAnimation(position);
    }
}

void ListPattern::UpdateFastScrollAnimation(float coordinateCorrection)
{
    const auto* request = GetFastScrollRequest();
    CHECK_NULL_VOID(request);
    if (!Positive(request->viewportSize) || GetFastScrollPreparation()->preparation != FastScrollPreparation::READY) {
        return;
    }
    float position = 0.0f;
    if (!GetFastScrollTargetPosition(position)) {
        return;
    }
    if (HandleFastScrollTargetReached(position)) {
        return;
    }
    if (!NearZero(coordinateCorrection, 0.1f) ||
        !NearEqual(request->targetOffset, position, 0.1f) ||
        !NearEqual(request->viewportSize, contentMainSize_)) {
        if (HasKnownFastScrollRowMismatch()) {
            return;
        }
        StartFastScrollAnimation(position);
    }
}

bool ListPattern::HasKnownFastScrollRowMismatch() const
{
    if (!childrenSize_ || lanes_ <= 1 || itemPosition_.empty()) {
        return false;
    }
    auto previous = itemPosition_.begin();
    auto previousInfo = posMap_->GetPositionInfo(previous->first);
    for (auto item = std::next(previous); item != itemPosition_.end(); ++item) {
        const auto info = posMap_->GetPositionInfo(item->first);
        if (item->first == previous->first + 1 &&
            NearEqual(previous->second.startPos, item->second.startPos) !=
            NearEqual(previousInfo.mainPos, info.mainPos)) {
            // Keep legacy CMS topology unchanged, but do not endlessly retarget across incompatible rows.
            return true;
        }
        previous = item;
        previousInfo = info;
    }
    return false;
}

void ListPattern::ApplyFastScrollLayoutResult(const RefPtr<ListLayoutAlgorithm>& algorithm)
{
    if (childrenSize_ || !GetFastScrollRequest() || !posMap_) {
        return;
    }
    const auto& target = *GetFastScrollRequest();
    if (!algorithm->MatchesFastScrollTarget(target.index, target.align, target.extraOffset)) {
        return;
    }
    const auto* result = algorithm->GetFastScrollMeasureResult();
    CHECK_NULL_VOID(result);
    if (result->status == FastScrollMeasureStatus::INVALID) {
        TAG_LOGW(AceLogTag::ACE_LIST, "Invalid fast scroll measurement; cancel request.");
        CancelFastScroll();
        return;
    }
    const auto& measuredPositions = result->measuredSizes;
    for (const auto& [index, measured] : measuredPositions) {
        // The visible layout runs after preparation and may have refined a lazy section again.
        if (itemPosition_.count(index)) {
            continue;
        }
        auto info = posMap_->GetPositionInfo(index);
        info.mainSize = measured.mainSize;
        info.isGroup = measured.isGroup;
        info.isLazyChild = measured.isLazyChild;
        posMap_->UpdatePos(index, info);
    }
    if (algorithm->HasFastScrollPreparationRequest() || result->status == FastScrollMeasureStatus::UNSUPPORTED) {
        ApplyFastScrollPreparationResult(algorithm);
    }
}

void ListPattern::ApplyFastScrollPreparationResult(const RefPtr<ListLayoutAlgorithm>& algorithm)
{
    auto* request = GetFastScrollRequest();
    CHECK_NULL_VOID(request);
    const auto* result = algorithm->GetFastScrollMeasureResult();
    CHECK_NULL_VOID(result);
    const auto& measuredPositions = result->measuredSizes;
    const bool targetMeasured = measuredPositions.count(request->index);
    if (result->status == FastScrollMeasureStatus::UNSUPPORTED) {
        GetOrCreateFastScrollPreparation().preparation = FastScrollPreparation::UNSUPPORTED;
    } else if (result->status == FastScrollMeasureStatus::COMPLETE) {
        GetOrCreateFastScrollPreparation().preparation = FastScrollPreparation::READY;
    } else {
        GetOrCreateFastScrollPreparation().preparation = targetMeasured ?
            FastScrollPreparation::NEED_WINDOW : FastScrollPreparation::NEED_TARGET;
    }
    GetOrCreateFastScrollPreparation().preparedLayouts = algorithm->GetFastScrollPreparedLayouts();
    GetOrCreateFastScrollPreparation().estimated = false;
    if (!measuredPositions.empty() && !itemPosition_.empty()) {
        const bool positioned = EstimateFastScrollPositions(
            measuredPositions.begin()->first, measuredPositions.rbegin()->first);
        if (!positioned) {
            TAG_LOGW(AceLogTag::ACE_LIST, "Fast scroll prepared position estimation failed; cancel request.");
            CancelFastScroll();
        }
    }
}

void ListPattern::ScrollToIndex(int32_t index, bool smooth, ScrollAlign align, std::optional<float> extraOffset)
{
    if (!smooth) {
        ScheduleCapiScrollCommand(true);
    }
    SetScrollSource(SCROLL_FROM_JUMP);
    // When snap align scrolling with the mouse wheel, do not interrupt the animation.
    if (!smooth && !lastSnapTargetIndex_.has_value()) {
        ResetScrollToIndexParams();
        StopAnimate();
    }
    if (index >= 0 || index == ListLayoutAlgorithm::LAST_ITEM) {
        currentDelta_ = 0.0f;
        smooth_ = smooth;
        if (smooth_) {
            SetExtraOffset(extraOffset);
            // Smooth animation scrolling: updates only the session-level query state (FLING semantics)
            SetScrollSourceForQuery(SCROLL_FROM_ANIMATION_SPRING);
            if (!AnimateToTarget(index, std::nullopt, align)) {
                CancelFastScrollForTargetChange();
                targetIndex_ = index;
                scrollAlign_ = align;
            }
        } else {
            if (extraOffset.has_value()) {
                currentDelta_ = extraOffset.value();
            }
            jumpIndex_ = index;
            scrollAlign_ = align;
            jumpIndexInGroup_.reset();
            auto host = GetHost();
            CHECK_NULL_VOID(host);
            ACE_ENGINE_HISTOGRAM_BOOLEAN("Scrollable.Scroller.ScrollToIndex",
                (index >= 0 && std::isfinite(currentDelta_) && !NearZero(currentDelta_) &&
                    index >= host->GetTotalChildCount() - itemStartIndex_) ? 0 : 1);
            ContentChangeReport(host, ContentChangeManager::SCROLL_TO_INDEX, false);
        }
        MarkDirtyNodeSelf();
    }
    isScrollEnd_ = true;
    FireAndCleanScrollingListener();
}

bool ListPattern::CheckTargetValid(int32_t index, int32_t indexInGroup)
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    auto totalItemCount = host->GetTotalChildCount();
    if ((index < 0) || (index >= totalItemCount)) {
        return false;
    }
    auto groupWrapper = host->GetOrCreateChildByIndex(index);
    CHECK_NULL_RETURN(groupWrapper, false);
    if (groupWrapper->GetHostTag() != V2::LIST_ITEM_GROUP_ETS_TAG) {
        return false;
    }
    auto groupNode = groupWrapper->GetHostNode();
    CHECK_NULL_RETURN(groupNode, false);
    auto groupPattern = groupNode->GetPattern<ListItemGroupPattern>();
    CHECK_NULL_RETURN(groupPattern, false);
    auto groupItemCount = groupWrapper->GetTotalChildCount() - groupPattern->GetItemStartIndex();
    if ((indexInGroup < 0) || (indexInGroup >= groupItemCount)) {
        return false;
    }
    return true;
}

void ListPattern::ScrollToItemInGroup(int32_t index, int32_t indexInGroup, bool smooth, ScrollAlign align)
{
    if (!smooth) {
        ScheduleCapiScrollCommand(true);
    }
    SetScrollSource(SCROLL_FROM_JUMP);
    if (!smooth) {
        StopAnimate();
        targetIndex_.reset();
        targetIndexInGroup_.reset();
    }
    if (index >= 0 || index == ListLayoutAlgorithm::LAST_ITEM) {
        currentDelta_ = 0.0f;
        smooth_ = smooth;
        if (smooth_) {
            if (!AnimateToTarget(index, indexInGroup, align) && CheckTargetValid(index, indexInGroup)) {
                CancelFastScrollForTargetChange();
                targetIndex_ = index;
                currentDelta_ = 0;
                targetIndexInGroup_ = indexInGroup;
                scrollAlign_ = align;
            }
        } else {
            jumpIndex_ = index;
            jumpIndexInGroup_ = indexInGroup;
            scrollAlign_ = align;
            if (align == ScrollAlign::AUTO && !isInitialized_) {
                scrollAlign_ = ScrollAlign::END;
            }
        }
        MarkDirtyNodeSelf();
    }
    isScrollEnd_ = true;
    FireAndCleanScrollingListener();
}

bool ListPattern::GetListItemAnimatePos(float startPos, float endPos, ScrollAlign align, float& targetPos) const
{
    switch (align) {
        case ScrollAlign::START:
        case ScrollAlign::NONE:
            targetPos = startPos;
            if (!IsScrollSnapAlignCenter() || childrenSize_) {
                targetPos -= contentStartOffset_;
            }
            break;
        case ScrollAlign::CENTER:
            targetPos = (endPos + startPos) / 2.0f - contentMainSize_ / 2.0f;
            break;
        case ScrollAlign::END:
            targetPos = endPos - contentMainSize_;
            if (!IsScrollSnapAlignCenter() || childrenSize_) {
                targetPos += contentEndOffset_;
            }
            break;
        case ScrollAlign::AUTO:
            targetPos = CalculateTargetPos(startPos, endPos);
            break;
    }
    return true;
}

bool ListPattern::GetListItemGroupAnimatePosWithoutIndexInGroup(
    int32_t index, float startPos, float endPos, ScrollAlign align, float& targetPos) const
{
    if (index < 0) {
        return false;
    }
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    auto groupWrapper = host->GetChildByIndex(index);
    CHECK_NULL_RETURN(groupWrapper, false);
    auto groupNode = groupWrapper->GetHostNode();
    CHECK_NULL_RETURN(groupNode, false);
    auto groupPattern = groupNode->GetPattern<ListItemGroupPattern>();
    CHECK_NULL_RETURN(groupPattern, false);
    auto groupLayoutProperty = groupNode->GetLayoutProperty<ListItemGroupLayoutProperty>();
    CHECK_NULL_RETURN(groupLayoutProperty, false);
    auto visible = groupLayoutProperty->GetVisibility().value_or(VisibleType::VISIBLE);

    switch (align) {
        case ScrollAlign::START:
        case ScrollAlign::NONE:
            if (visible != VisibleType::GONE && !groupPattern->IsDisplayStart()) {
                return false;
            }
            targetPos = startPos;
            if (!IsScrollSnapAlignCenter() || childrenSize_) {
                targetPos -= contentStartOffset_;
            }
            break;
        case ScrollAlign::CENTER:
            if (visible != VisibleType::GONE && (!groupPattern->IsDisplayStart() || !groupPattern->IsDisplayEnd())) {
                return false;
            }
            targetPos = (endPos + startPos) / 2.0f - contentMainSize_ / 2.0f;
            break;
        case ScrollAlign::END:
            if (visible != VisibleType::GONE && !groupPattern->IsDisplayEnd()) {
                return false;
            }
            targetPos = endPos - contentMainSize_;
            if (!IsScrollSnapAlignCenter() || childrenSize_) {
                targetPos += contentEndOffset_;
            }
            break;
        case ScrollAlign::AUTO:
            if (targetIndex_.has_value()) {
                targetPos = CalculateTargetPos(startPos, endPos);
                return true;
            }
            return false;
    }

    return true;
}

bool ListPattern::GetListItemGroupAnimatePosWithIndexInGroup(
    int32_t index, int32_t indexInGroup, float startPos, ScrollAlign align, float& targetPos) const
{
    if (index < 0) {
        return false;
    }
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    auto groupWrapper = host->GetChildByIndex(index);
    CHECK_NULL_RETURN(groupWrapper, false);
    auto groupNode = groupWrapper->GetHostNode();
    CHECK_NULL_RETURN(groupNode, false);
    auto groupPattern = groupNode->GetPattern<ListItemGroupPattern>();
    CHECK_NULL_RETURN(groupPattern, false);
    auto listLayoutProperty = host->GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(listLayoutProperty, false);
    auto stickyStyle = listLayoutProperty->GetStickyStyle().value_or(V2::StickyStyle::NONE);
    auto itemsPosInGroup = groupPattern->GetItemPosition();
    auto it = itemsPosInGroup.find(indexInGroup);
    if (it == itemsPosInGroup.end()) {
        return false;
    }
    auto axis = GetAxis();
    std::optional<float> padding;
    std::optional<float> margin;
    if (axis == Axis::HORIZONTAL) {
        padding = IsReverse() ? groupWrapper->GetGeometryNode()->GetPadding()->right
                              : groupWrapper->GetGeometryNode()->GetPadding()->left;
        margin = IsReverse() ? groupWrapper->GetGeometryNode()->GetMargin()->right
                             : groupWrapper->GetGeometryNode()->GetMargin()->left;
    } else {
        padding = groupWrapper->GetGeometryNode()->GetPadding()->top;
        margin = groupWrapper->GetGeometryNode()->GetMargin()->top;
    }
    auto marginValue = margin.value_or(0.f);
    auto paddingValue = padding.value_or(0.f);
    if (align == ScrollAlign::CENTER) {
        targetPos = paddingValue + marginValue + startPos + (it->second.startPos + it->second.endPos) / 2.0f -
                    contentMainSize_ / 2.0f;
    } else {
        float itemStartPos = paddingValue + marginValue + startPos + it->second.startPos;
        float itemEndPos = paddingValue + marginValue + startPos + it->second.endPos;
        if (stickyStyle == V2::StickyStyle::HEADER || stickyStyle == V2::StickyStyle::BOTH) {
            itemStartPos -= groupPattern->GetHeaderMainSize();
        }
        if (stickyStyle == V2::StickyStyle::FOOTER || stickyStyle == V2::StickyStyle::BOTH) {
            itemEndPos += groupPattern->GetFooterMainSize();
        }
        if (align == ScrollAlign::AUTO) {
            targetPos = CalculateTargetPos(itemStartPos, itemEndPos);
        } else {
            if (!IsScrollSnapAlignCenter() || childrenSize_) {
                itemStartPos -= contentStartOffset_;
                itemEndPos += contentEndOffset_;
            }
            targetPos = align == ScrollAlign::END ? itemEndPos - contentMainSize_ : itemStartPos;
        }
    }
    return true;
}

bool ListPattern::AnimateToTarget(int32_t index, std::optional<int32_t> indexInGroup, ScrollAlign align)
{
    auto iter = itemPosition_.find(index);
    if (iter == itemPosition_.end()) {
        return false;
    }
    float targetPos = 0.0f;
    if (iter->second.isGroup) {
        if (indexInGroup.has_value()) {
            if (!GetListItemGroupAnimatePosWithIndexInGroup(index, indexInGroup.value(), iter->second.startPos,
                align, targetPos)) {
                return false;
            }
        } else {
            if (!GetListItemGroupAnimatePosWithoutIndexInGroup(index, iter->second.startPos, iter->second.endPos,
                align, targetPos)) {
                return false;
            }
        }
    } else {
        if (indexInGroup.has_value()) {
            return false;
        }
        GetListItemAnimatePos(iter->second.startPos, iter->second.endPos, align, targetPos);
    }
    float extraOffset = 0.0f;
    if (GetExtraOffset().has_value()) {
        extraOffset = GetExtraOffset().value();
        targetPos += extraOffset;
        ResetExtraOffset();
    }
    if (lastSnapTargetIndex_.has_value()) {
        if ((Positive(targetPos) && IsAtBottom()) || (Negative(targetPos) && IsAtTop())) {
            ResetLastSnapTargetIndex();
            return true;
        }
    }
    if (!NearZero(targetPos)) {
        AnimateTo(targetPos + currentOffset_, -1, nullptr, true, false, false);
        if (predictSnapOffset_.has_value() && AnimateRunning()) {
            scrollSnapVelocity_ = 0.0f;
            predictSnapOffset_.reset();
            snapTrigOnScrollStart_ = false;
        }
        if (!indexInGroup.has_value()) {
            scrollTarget_ = { index, extraOffset, align, targetPos + currentOffset_ };
        }
    } else {
        ResetScrollToIndexParams();
        StopAnimate();
    }
    return true;
}

void ListPattern::ScrollPage(bool reverse, bool smooth, AccessibilityScrollType scrollType)
{
    float distance = reverse ? contentMainSize_ : -contentMainSize_;
    if (scrollType == AccessibilityScrollType::SCROLL_HALF) {
        distance = distance / 2.f;
    }
    if (smooth) {
        float position = -GetTotalOffset() + distance;
        if (scrollType == AccessibilityScrollType::SCROLL_HALF) {
            AnimateTo(-position, HALF_PAGE_SCROLL_DURATION, Curves::LINEAR, false, false, false);
        } else {
            AnimateTo(-position, -1, nullptr, true, false, false);
        }
    } else {
        StopAnimate();
        ScheduleCapiScrollCommand(false);
        UpdateCurrentOffset(distance, SCROLL_FROM_JUMP);
        isScrollEnd_ = true;
    }
}

void ListPattern::ScrollBy(float offset)
{
    StopAnimate();
    SetIsOverScroll(false);
    UpdateCurrentOffset(-offset, SCROLL_FROM_JUMP);
    isScrollEnd_ = true;
}

std::optional<ScrollingConfig> ListPattern::CreateScrollingConfig(
    SmartGestureDirection direction, double distance) const
{
    if (LessOrEqual(distance, 0.0)) {
        return std::nullopt;
    }
    return ScrollingConfig { .distance = distance, .direction = direction };
}

bool ListPattern::CalculateScrollingDistanceToIndex(int32_t index, ScrollAlign align, float& targetPos,
    bool isForceLayoutTarget) const
{
    auto iter = itemPosition_.find(index);
    if (iter == itemPosition_.end()) {
        CHECK_NULL_RETURN(isForceLayoutTarget, false);
        targetIndex_ = index;
        isLayoutListForFocus_ = true;
        auto host = GetHost();
        CHECK_NULL_RETURN(host, false);
        auto pipeline = GetContext();
        CHECK_NULL_RETURN(pipeline, false);
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
        pipeline->FlushUITasks();
        iter = itemPosition_.find(index);
        if (iter == itemPosition_.end()) {
            return false;
        }
    }
    if (iter->second.isGroup) {
        return GetListItemGroupAnimatePosWithoutIndexInGroup(index, iter->second.startPos, iter->second.endPos,
            align, targetPos);
    }
    return GetListItemAnimatePos(iter->second.startPos, iter->second.endPos, align, targetPos);
}

std::optional<int32_t> ListPattern::GetDefaultScrollTargetIndex(
    SmartGestureDirection direction, ScrollAlign align, int32_t anchorIndex) const
{
    if (anchorIndex < 0 || anchorIndex > maxListItemIndex_) {
        return std::nullopt;
    }
    auto iter = itemPosition_.find(anchorIndex);
    if (iter == itemPosition_.end()) {
        return std::nullopt;
    }

    int32_t targetIndex = anchorIndex;
    if (direction == SmartGestureDirection::FORWARD) {
        if (align == ScrollAlign::START) {
            targetIndex = anchorIndex + 1;
        } else if (align == ScrollAlign::END) {
            auto isAligned = LessOrEqual(iter->second.endPos, contentMainSize_ - contentEndOffset_);
            targetIndex = isAligned ? anchorIndex + 1 : anchorIndex;
        } else {
            auto itemCenterPos = (iter->second.startPos + iter->second.endPos) / 2.0f;
            targetIndex = LessOrEqual(itemCenterPos, contentMainSize_ / 2.0f) ? anchorIndex + 1 : anchorIndex;
        }
    } else if (direction == SmartGestureDirection::BACKWARD) {
        if (align == ScrollAlign::START) {
            auto isAligned = GreatOrEqual(iter->second.startPos, contentStartOffset_);
            targetIndex = isAligned ? anchorIndex - 1 : anchorIndex;
        } else if (align == ScrollAlign::END) {
            targetIndex = anchorIndex - 1;
        } else {
            auto itemCenterPos = (iter->second.startPos + iter->second.endPos) / 2.0f;
            targetIndex = GreatOrEqual(itemCenterPos, contentMainSize_ / 2.0f) ? anchorIndex - 1 : anchorIndex;
        }
    } else {
        return std::nullopt;
    }

    return std::clamp(targetIndex, 0, maxListItemIndex_);
}

double ListPattern::GetAverageScrollingDistance() const
{
    if (itemPosition_.empty()) {
        return 0.0;
    }
    float itemsSize = itemPosition_.rbegin()->second.endPos - itemPosition_.begin()->second.startPos;
    return (itemsSize + spaceWidth_) / itemPosition_.size();
}

Offset ListPattern::GetCurrentOffset() const
{
    if (GetAxis() == Axis::HORIZONTAL) {
        return { GetTotalOffset(), 0.0 };
    }
    return { 0.0, GetTotalOffset() };
}

void ListPattern::HandleScrollBarOutBoundary()
{
    if (itemPosition_.empty()) {
        return;
    }
    if (!GetScrollBar() && !GetScrollBarProxy()) {
        return;
    }
    if (!isScrollable_) {
        ScrollablePattern::HandleScrollBarOutBoundary(0);
        return;
    }
    auto res = GetOutBoundaryOffset(0.0f);
    float overScroll = std::max(res.start, res.end);
    ScrollablePattern::HandleScrollBarOutBoundary(overScroll);
}

float ListPattern::GetListCrossAxisSize() const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, 0.0f);

    auto size = host->GetGeometryNode()->GetFrameSize();
    auto layoutProperty = host->GetLayoutProperty();
    if (layoutProperty) {
        auto padding = layoutProperty->CreatePaddingAndBorder();
        MinusPaddingToSize(padding, size);
    }
    return GetCrossAxisSize(size, GetAxis());
}

void ListPattern::ApplyRtlTransform(float& mainPos, float mainSize) const
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto layoutProperty = host->GetLayoutProperty();
    CHECK_NULL_VOID(layoutProperty);

    SizeF listMainSize = host->GetGeometryNode()->GetFrameSize();
    auto padding = layoutProperty->CreatePaddingAndBorder();
    MinusPaddingToSize(padding, listMainSize);

    if (GetAxis() == Axis::VERTICAL) {
        mainPos += padding.top.value_or(0.0f);
    } else if (IsRTL()) {
        mainPos = listMainSize.Width() - mainPos - mainSize + padding.left.value_or(0.0f);
    } else {
        mainPos += padding.left.value_or(0.0f);
    }
}

int32_t ListPattern::CalculateLaneNumber(int32_t index, const ListLayoutAlgorithm::PositionMap& itemPosition) const
{
    auto iter = itemPosition.find(index);
    if (lanes_ <= 1 || iter == itemPosition.end()) {
        return 0;
    }
    float currentStartPos = iter->second.startPos;
    int32_t lane = 0;
    // Traverse backwards to count items before current position in the same row
    auto rit = std::make_reverse_iterator(iter);
    for (; rit != itemPosition.rend(); ++rit) {
        if (!NearEqual(rit->second.startPos, currentStartPos)) {
            break;
        }
        lane++;
    }
    return lane % lanes_;
}

void ListPattern::CalculateCrossAxisPosition(int32_t lane, float listCrossSize,
    float& crossPos, float& crossSize) const
{
    float availableCrossSize = listCrossSize - (lanes_ - 1) * laneGutter_;
    float columnWidth = availableCrossSize / lanes_;

    if (GetAxis() == Axis::VERTICAL) {
        if (IsRTL()) {
            crossPos = listCrossSize - (lane + 1) * columnWidth - lane * laneGutter_;
        } else {
            crossPos = lane * (columnWidth + laneGutter_);
        }
        crossSize = columnWidth;
    } else {
        crossPos = lane * (columnWidth + laneGutter_);
        crossSize = columnWidth;
    }
}

RectF ListPattern::GetItemRectWithItemPosition(
    int32_t index, const std::map<int32_t, ListItemInfo>& itemPosition) const
{
    auto iter = itemPosition.find(index);
    if (iter == itemPosition.end()) {
        return RectF();
    }

    // calc main axis position and size
    float mainPos = iter->second.startPos;
    float mainSize = iter->second.endPos - iter->second.startPos;
    ApplyRtlTransform(mainPos, mainSize);

    //calc cross axis position and size
    float listCrossSize = GetListCrossAxisSize();
    int32_t lane = CalculateLaneNumber(index, itemPosition);

    float crossPos = 0.0f;
    float crossSize = 0.0f;
    CalculateCrossAxisPosition(lane, listCrossSize, crossPos, crossSize);

    if (GetAxis() == Axis::VERTICAL) {
        return RectF(crossPos, mainPos, crossSize, mainSize);
    } else {
        return RectF(mainPos, crossPos, mainSize, crossSize);
    }
}

bool ListPattern::GetDummyItemRect(int32_t index, RectF& rect) const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    auto listLayoutProperty = host->GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(listLayoutProperty, false);
    if (!listLayoutProperty->GetSupportLazyLoadingEmptyBranch().value_or(false)) {
        return false;
    }

    if (itemPosition_.count(index) != 0) {
        rect = GetItemRectWithItemPosition(index, itemPosition_);
    } else if (cachedItemPosition_.count(index) != 0) {
        rect = GetItemRectWithItemPosition(index, cachedItemPosition_);
    } else {
        return false;
    }

    return true;
}

Rect ListPattern::GetItemRect(int32_t index) const
{
    if (index < 0 || index < startIndex_ || index > endIndex_) {
        return Rect();
    }
    auto host = GetHost();
    CHECK_NULL_RETURN(host, Rect());
    auto item = host->GetChildByIndex(index + itemStartIndex_);
    CHECK_NULL_RETURN(item, Rect());
    auto itemGeometry = item->GetGeometryNode();
    CHECK_NULL_RETURN(itemGeometry, Rect());
    return Rect(itemGeometry->GetFrameRect().GetX(), itemGeometry->GetFrameRect().GetY(),
        itemGeometry->GetFrameRect().Width(), itemGeometry->GetFrameRect().Height());
}

int32_t ListPattern::GetItemIndex(double x, double y) const
{
    for (int32_t index = startIndex_; index <= endIndex_; ++index) {
        Rect rect = GetItemRect(index);
        if (rect.IsInRegion({x, y})) {
            return index;
        }
    }
    return -1;
}

ListItemIndex ListPattern::GetItemIndexInGroup(double x, double y) const
{
    ListItemIndex itemIndex = { -1, -1, -1 };

    auto host = GetHost();
    CHECK_NULL_RETURN(host, itemIndex);
    for (int32_t index = startIndex_; index <= endIndex_; ++index) {
        auto item = host->GetChildByIndex(index);
        if (!AceType::InstanceOf<FrameNode>(item)) {
            continue;
        }
        auto itemFrameNode = AceType::DynamicCast<FrameNode>(item);
        auto groupItemPattern  = itemFrameNode->GetPattern<ListItemGroupPattern>();
        if (groupItemPattern) {
            if (GetGroupItemIndex(x, y, itemFrameNode, index, itemIndex)) {
                return itemIndex;
            }
        } else {
            Rect rect = GetItemRect(index);
            if (rect.IsInRegion({x, y})) {
                itemIndex.index = index;
                return itemIndex;
            }
        }
    }
    return itemIndex;
}

bool ListPattern::GetGroupItemIndex(double x, double y, RefPtr<FrameNode> itemFrameNode,
    int32_t& index, ListItemIndex& itemIndex) const
{
    auto groupItemPattern = itemFrameNode->GetPattern<ListItemGroupPattern>();
    Rect rect = GetItemRect(index);
    if (groupItemPattern && rect.IsInRegion({x, y})) {
        itemIndex.index = index;
        for (int32_t groupIndex = groupItemPattern->GetDisplayStartIndexInGroup();
            groupIndex <= groupItemPattern->GetDisplayEndIndexInGroup(); ++groupIndex) {
            Rect groupRect = GetItemRectInGroup(index, groupIndex);
            if (groupRect.IsInRegion({x, y})) {
                itemIndex.index = index;
                itemIndex.area = 1; // item area
                itemIndex.indexInGroup = groupIndex;
                return true;
            }
        }

        int32_t areaValue = 0;
        if (GetAxis() == Axis::VERTICAL) {
            areaValue = ProcessAreaVertical(x, y, rect, index, groupItemPattern);
        } else {
            areaValue = ProcessAreaHorizontal(x, y, rect, index, groupItemPattern);
        }
        if (areaValue != -1) {
            itemIndex.index = index;
            itemIndex.area = areaValue;
            itemIndex.indexInGroup = -1;
            return true;
        }
    }

    return false;
}

int32_t ListPattern::ProcessAreaVertical(double& x, double& y, Rect& groupRect, int32_t& index,
    RefPtr<ListItemGroupPattern> groupItemPattern) const
{
    if (groupItemPattern->GetTotalItemCount() > 0) { // has item
        Rect firstRect = GetItemRectInGroup(index, 0); //first item Rect
        Rect endRect = GetItemRectInGroup(index, groupItemPattern->GetDisplayEndIndexInGroup()); //end item Rect

        if (groupItemPattern->IsHasHeader() && LessOrEqual(y, firstRect.Top()) && GreatOrEqual(y, groupRect.Top())) {
            return  DEFAULT_HEADER_VALUE;
        }

        if (groupItemPattern->IsHasFooter() && GreatOrEqual(y, endRect.Bottom()) &&
            LessOrEqual(y, groupRect.Bottom())) {
            return  DEFAULT_FOOTER_VALUE;
        }
    } else if (groupItemPattern->IsHasHeader() || groupItemPattern->IsHasFooter()) {
        float headerHeight = groupItemPattern->GetHeaderMainSize();
        float footerHeight = groupItemPattern->GetFooterMainSize();
        float topPaddng = 0.0f;
        float bottomPaddng = 0.0f;
        auto padding = GetPaddingFromHost(groupItemPattern->GetHost());
        if (padding) {
            topPaddng = padding->top.value_or(0.0f);
            bottomPaddng = padding->bottom.value_or(0.0f);
        }
        if (LessOrEqual(y, groupRect.Top() + headerHeight + topPaddng)  && GreatOrEqual(y, groupRect.Top())) { //header
            return  DEFAULT_HEADER_VALUE;
        } else if (GreatOrEqual(y, groupRect.Bottom() - footerHeight - bottomPaddng) &&
            LessOrEqual(y, groupRect.Bottom())) {
            return  DEFAULT_FOOTER_VALUE;
        }
    } else if (GreatOrEqual(y, groupRect.Top())  && LessOrEqual(y, groupRect.Bottom())) {
        return  0;
    }

    return -1;
}

int32_t ListPattern::ProcessAreaHorizontal(double& x, double& y, Rect& groupRect, int32_t& index,
    RefPtr<ListItemGroupPattern> groupItemPattern) const
{
    if (groupItemPattern->GetTotalItemCount() > 0) { // has item
        Rect firstRect = GetItemRectInGroup(index, 0); //first item Rect
        Rect endRect = GetItemRectInGroup(index, groupItemPattern->GetDisplayEndIndexInGroup()); //end item Rect

        if (groupItemPattern->IsHasHeader() && LessOrEqual(x, firstRect.Left()) && GreatOrEqual(x, groupRect.Left())) {
            return  DEFAULT_HEADER_VALUE;
        }

        if (groupItemPattern->IsHasFooter() && GreatOrEqual(x, endRect.Right()) && LessOrEqual(x, groupRect.Right())) {
            return  DEFAULT_FOOTER_VALUE;
        }
    } else if (groupItemPattern->IsHasHeader() || groupItemPattern->IsHasFooter()) {
        float headerHeight = groupItemPattern->GetHeaderMainSize();
        float footerHeight = groupItemPattern->GetFooterMainSize();
        float leftPaddng = 0.0f;
        float rightPaddng = 0.0f;
        auto padding = GetPaddingFromHost(groupItemPattern->GetHost());
        if (padding) {
            leftPaddng = padding->left.value_or(0.0f);
            rightPaddng = padding->right.value_or(0.0f);
        }
        if (LessOrEqual(x, groupRect.Left() + headerHeight + leftPaddng)  && GreatOrEqual(x, groupRect.Left())) {
            return  DEFAULT_HEADER_VALUE;
        } else if (GreatOrEqual(x, groupRect.Right() - footerHeight - rightPaddng) &&
            LessOrEqual(x, groupRect.Right())) {
            return  DEFAULT_FOOTER_VALUE;
        }
    } else if (GreatOrEqual(x, groupRect.Left())  && LessOrEqual(x, groupRect.Right())) {
        return  0;
    }

    return -1;
}

Rect ListPattern::GetItemRectInGroup(int32_t index, int32_t indexInGroup) const
{
    if (index < 0 || indexInGroup < 0 || index < startIndex_ || index > endIndex_) {
        return Rect();
    }
    auto host = GetHost();
    CHECK_NULL_RETURN(host, Rect());
    auto itemGroupWrapper = host->GetChildByIndex(index);
    CHECK_NULL_RETURN(itemGroupWrapper, Rect());
    auto itemGroup = itemGroupWrapper->GetHostNode();
    CHECK_NULL_RETURN(itemGroup, Rect());
    if (!(itemGroup->GetHostTag() == V2::LIST_ITEM_GROUP_ETS_TAG)) {
        return Rect();
    }
    auto itemGroupGeometry = itemGroup->GetGeometryNode();
    CHECK_NULL_RETURN(itemGroupGeometry, Rect());
    auto groupPattern = itemGroup->GetPattern<ListItemGroupPattern>();
    CHECK_NULL_RETURN(groupPattern, Rect());
    if (indexInGroup < groupPattern->GetDisplayStartIndexInGroup() ||
        indexInGroup > groupPattern->GetDisplayEndIndexInGroup()) {
        return Rect();
    }
    auto prop = host->GetLayoutProperty<ListLayoutProperty>();
    bool show = prop ? prop->GetShowCachedItemsValue(false) : false;
    bool isCache = groupPattern->GetItemPosition().empty() && !show;
    auto groupItem = itemGroup->GetChildByIndex(indexInGroup + groupPattern->GetItemStartIndex(), isCache);
    CHECK_NULL_RETURN(groupItem, Rect());
    auto groupItemGeometry = groupItem->GetGeometryNode();
    CHECK_NULL_RETURN(groupItemGeometry, Rect());
    return Rect(itemGroupGeometry->GetFrameRect().GetX() + groupItemGeometry->GetFrameRect().GetX(),
        itemGroupGeometry->GetFrameRect().GetY() + groupItemGeometry->GetFrameRect().GetY(),
        groupItemGeometry->GetFrameRect().Width(), groupItemGeometry->GetFrameRect().Height());
}

bool ListPattern::CalculateJumpOffset()
{
    for (const auto& pos : itemPosition_) {
        if (pos.second.groupInfo && !pos.second.groupInfo.value().atStart) {
            continue;
        }
        ListPositionInfo info = posMap_->GetPositionInfo(pos.first);
        if (!Negative(info.mainSize)) {
            currentOffset_ = info.mainPos - pos.second.startPos;
            return true;
        }
    }
    return false;
}

float ListPattern::UpdateTotalOffset(const RefPtr<ListLayoutAlgorithm>& listLayoutAlgorithm, bool isJump)
{
    if (prevMeasureBreak_) {
        ApplyFastScrollLayoutResult(listLayoutAlgorithm);
        return 0;
    }
    float relativeOffset = listLayoutAlgorithm->GetCurrentOffset();
    double prevOffset = currentOffset_;
    if (childrenSize_) {
        listTotalHeight_ = posMap_->GetTotalHeight();
        currentOffset_ = itemPosition_.empty() ? 0.0f :
            posMap_->GetPos(itemPosition_.begin()->first, itemPosition_.begin()->second.startPos);
    } else {
        if (isJump && !needReEstimateOffset_) {
            if (CalculateJumpOffset()) {
                relativeOffset = 0.0f;
            } else {
                needReEstimateOffset_ = true;
            }
        }
        if (needReEstimateOffset_) {
            const auto* request = GetFastScrollRequest();
            const auto groupFlags =
                request && lanes_ > 1 ? posMap_->GetItemGroupFlags() : ListPositionMap::ItemGroupFlags {};
            if (request) {
                GetOrCreateFastScrollPreparation().estimated = false;
            }
            posMap_->ClearPosMap();
            auto calculate = ListHeightOffsetCalculator(itemPosition_, spaceWidth_, lanes_, GetAxis(), itemStartIndex_);
            calculate.SetPosMap(posMap_, true);
            calculate.GetEstimateHeightAndOffset(GetHost());
            currentOffset_ = calculate.GetEstimateOffset();
            listTotalHeight_ = calculate.GetEstimateHeight();
            posMap_->UpdateItemGroupFlags(groupFlags); // Preserve scanned types after the LazyForEach estimate.
            needReEstimateOffset_ = false;
            heightEstimated_ = true;
            relativeOffset = 0;
        }
        CalculateCurrentOffset(relativeOffset, listLayoutAlgorithm->GetRecycledItemPosition());
    }
    float preparationCorrection = 0.0f;
    if (GetFastScrollRequest()) {
        const double offsetBeforePreparation = currentOffset_;
        ApplyFastScrollLayoutResult(listLayoutAlgorithm);
        UpdateFastScrollPositionMap();
        preparationCorrection = currentOffset_ - offsetBeforePreparation;
    }
    CheckAndUpdateAnimateTo(relativeOffset, prevOffset);
    return currentOffset_ - prevOffset - preparationCorrection;
}

void ListPattern::CheckAndUpdateAnimateTo(float relativeOffset, double prevOffset)
{
    if (const auto* request = GetFastScrollRequest()) {
        if (Positive(request->viewportSize)) {
            UpdateFastScrollAnimation(currentOffset_ - relativeOffset - prevOffset);
        }
        return;
    }
    if (!scrollTarget_) {
        return;
    }
    auto& target = scrollTarget_.value();
    auto posInfo = posMap_->GetPositionInfo(target.index);
    if (Negative(posInfo.mainPos)) {
        return;
    }
    float startPos = posInfo.mainPos - currentOffset_;
    float targetPos = 0.0f;
    GetListItemAnimatePos(startPos + target.extraOffset, startPos + posInfo.mainSize + target.extraOffset,
        target.align, targetPos);
    targetPos += currentOffset_;
    const float epsilon = 0.1f;
    if (!NearEqual(relativeOffset + static_cast<float>(prevOffset), currentOffset_, epsilon) ||
        !NearEqual(target.targetOffset, targetPos, epsilon)) {
        target.targetOffset = targetPos;
        if (NearEqual(currentOffset_, targetPos)) {
            StopAnimate();
        } else {
            AnimateTo(targetPos, -1, nullptr, true, false, false);
        }
    }
}

void ListPattern::CalculateCurrentOffset(float delta, const ListLayoutAlgorithm::PositionMap& recycledItemPosition)
{
    posMap_->UpdateTotalCount(maxListItemIndex_ + 1);
    if (itemPosition_.empty()) {
        return;
    }
    auto itemPos = itemPosition_;
    for (auto& [index, pos] : recycledItemPosition) {
        itemPos.try_emplace(index, pos);
    }
    float startPos = itemPos.begin()->second.startPos;
    int32_t startIndex = itemPos.begin()->first;
    auto& groupInfo = itemPos.begin()->second.groupInfo;
    bool groupAtStart = (!groupInfo || groupInfo.value().atStart);
    if (startIndex == 0 && groupAtStart) {
        // startPos has a small accuracy error.
        currentOffset_ = NearZero(startPos) ? 0.0f : -startPos;
        UpdatePosMap(itemPos);
        return;
    }
    currentOffset_ += delta;
    auto res = posMap_->GetStartIndexAndPos();
    if (res.first >= 0) {
        auto iter = itemPos.lower_bound(res.first);
        // skip same line for lanes
        if (iter != itemPos.end() && iter->first == res.first) {
            do {
                startPos = iter->second.startPos;
                iter++;
            } while (iter != itemPos.end() && NearEqual(iter->second.startPos, startPos));
        }
        if (iter != itemPos.end()) {
            groupAtStart = iter->second.groupInfo ? iter->second.groupInfo.value().atStart : true;
            startPos = iter->second.startPos;
            if (GetFastScrollRequest()) {
                posMap_->UpdateFastScrollPosMapStart(
                    delta, currentOffset_, spaceWidth_, iter->first, startPos, groupAtStart);
            } else {
                posMap_->UpdatePosMapStart(delta, currentOffset_, spaceWidth_, iter->first, startPos, groupAtStart);
            }
        }
    }
    UpdatePosMap(itemPos);
}

void ListPattern::UpdatePosMap(const ListLayoutAlgorithm::PositionMap& itemPos)
{
    for (auto& [index, pos] : itemPos) {
        float height = pos.endPos - pos.startPos;
        if (pos.groupInfo) {
            bool groupAtStart = pos.groupInfo.value().atStart;
            if (groupAtStart) {
                posMap_->UpdatePos(index, { currentOffset_ + pos.startPos, height, pos.isGroup, pos.isLazyChild });
            } else {
                posMap_->UpdatePosWithCheck(
                    index, { currentOffset_ + pos.startPos, height, pos.isGroup, pos.isLazyChild });
            }
        } else {
            posMap_->UpdatePos(index, { currentOffset_ + pos.startPos, height, pos.isGroup, pos.isLazyChild });
        }
    }
    auto& endGroupInfo = itemPos.rbegin()->second.groupInfo;
    bool groupAtEnd = (!endGroupInfo || endGroupInfo.value().atEnd);
    if (GetFastScrollRequest()) {
        posMap_->UpdateFastScrollPosMapEnd(itemPos.rbegin()->first, spaceWidth_, groupAtEnd);
    } else {
        posMap_->UpdatePosMapEnd(itemPos.rbegin()->first, spaceWidth_, groupAtEnd);
    }
}

void ListPattern::UpdateChildPosInfo(int32_t index, float delta, float sizeChange)
{
    if (itemPosition_.find(index) == itemPosition_.end()) {
        return;
    }
    auto posInfo = posMap_->GetPositionInfo(index);
    auto prevPosInfo = posMap_->GetPositionInfo(index - 1);
    delta = isStackFromEnd_ ? -(delta + sizeChange) : delta;
    if (Negative(prevPosInfo.mainPos)) {
        posMap_->UpdatePos(index,
            { posInfo.mainPos + delta, posInfo.mainSize + sizeChange, posInfo.isGroup, posInfo.isLazyChild });
    }
    if (index == GetStartIndex()) {
        sizeChange += delta;
        float startPos = itemPosition_.begin()->second.startPos;
        auto iter = itemPosition_.begin();
        while (iter != itemPosition_.end() && NearEqual(startPos, iter->second.startPos)) {
            iter->second.startPos += delta;
            iter++;
        }
    }
    if (index == GetEndIndex()) {
        float endPos = itemPosition_.rbegin()->second.endPos;
        auto iter = itemPosition_.rbegin();
        while (iter != itemPosition_.rend() && NearEqual(endPos, iter->second.endPos)) {
            iter->second.endPos += sizeChange;
            iter++;
        }
    }
    CalculateCurrentOffset(0.0f, ListLayoutAlgorithm::PositionMap());
}

void ListPattern::UpdateScrollBarOffset()
{
    CheckScrollBarOff();
    if (!GetScrollBar() && !GetScrollBarProxy()) {
        heightEstimated_ = false;
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    const auto& geometryNode = host->GetGeometryNode();
    auto frameSize = geometryNode->GetFrameSize();
    Size size(frameSize.Width(), frameSize.Height());
    if (itemPosition_.empty()) {
        UpdateScrollBarRegion(0.f, 0.f, size, Offset(0.0f, 0.0f));
        heightEstimated_ = false;
        return;
    }
    float currentOffset = 0.0f;
    float estimatedHeight = 0.0f;
    if (childrenSize_ || heightEstimated_) {
        currentOffset = currentOffset_;
        estimatedHeight = listTotalHeight_;
        heightEstimated_ = false;
    } else {
        auto calculate = ListHeightOffsetCalculator(itemPosition_, spaceWidth_, lanes_, GetAxis(), itemStartIndex_);
        calculate.SetPosMap(posMap_);
        calculate.GetEstimateHeightAndOffset(host);
        currentOffset = calculate.GetEstimateOffset();
        estimatedHeight = calculate.GetEstimateHeight();
    }
    if (GetAlwaysEnabled()) {
        estimatedHeight = estimatedHeight - spaceWidth_;
    }

    // calculate padding offset of list
    auto layoutPriority = host->GetLayoutProperty();
    CHECK_NULL_VOID(layoutPriority);
    auto padding = layoutPriority->CreatePaddingAndBorder();
    auto paddingMain = GetAxis() == Axis::VERTICAL ? padding.Height() : padding.Width();

    auto mainSize = GetAxis() == Axis::VERTICAL ? size.Height() : size.Width();
    if (IsNeedAddContentOffset(LessOrEqual(estimatedHeight + paddingMain, mainSize))) {
        currentOffset += contentStartOffset_;
        estimatedHeight += contentStartOffset_ + contentEndOffset_;
    }
    float expandHeight = ScrollableUtils::CheckHeightExpansion(layoutPriority, GetAxis());
    estimatedHeight -= expandHeight;

    UpdateScrollBarRegion(currentOffset, estimatedHeight + paddingMain, size, Offset(0.0f, 0.0f));
}

float ListPattern::GetTotalHeight() const
{
    auto currentOffset = GetTotalOffset();
    if (endIndex_ >= maxListItemIndex_) {
        return currentOffset + endMainPos_ + contentEndOffset_;
    }
    if (itemPosition_.empty()) {
        return 0.0f;
    }
    int32_t remainCount = maxListItemIndex_ - endIndex_;
    float itemsSize = itemPosition_.rbegin()->second.endPos - itemPosition_.begin()->second.startPos + spaceWidth_;
    float remainOffset = itemsSize / itemPosition_.size() * remainCount - spaceWidth_;
    return currentOffset + endMainPos_ + remainOffset + contentEndOffset_;
}

void ListPattern::TriggerModifyDone()
{
    OnModifyDone();
}

void ListPattern::SetChainAnimationCallback()
{
    CHECK_NULL_VOID(chainAnimation_);
    chainAnimation_->SetAnimationCallback([weak = AceType::WeakClaim(this)]() {
        auto list = weak.Upgrade();
        CHECK_NULL_VOID(list);
        list->MarkDirtyNodeSelf();
    });
    auto scrollEffect = AceType::DynamicCast<ScrollSpringEffect>(GetScrollEdgeEffect());
    CHECK_NULL_VOID(scrollEffect);
    scrollEffect->SetOnWillStartSpringCallback([weak = AceType::WeakClaim(this)]() {
        auto list = weak.Upgrade();
        CHECK_NULL_VOID(list);
        if (!list->dragFromSpring_ && list->chainAnimation_) {
            auto delta = list->chainAnimation_->SetControlIndex(list->IsAtTop() ? 0 : list->maxListItemIndex_);
            list->currentDelta_ -= delta;
            list->dragFromSpring_ = true;
        }
    });
}

void ListPattern::SetChainAnimation()
{
    auto listLayoutProperty = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_VOID(listLayoutProperty);
    auto edgeEffect = GetEdgeEffect();
    int32_t lanes = std::max(listLayoutProperty->GetLanes().value_or(1), 1);
    bool autoLanes = listLayoutProperty->HasLaneMinLength() || listLayoutProperty->HasLaneMaxLength();
    bool animation = listLayoutProperty->GetChainAnimation().value_or(false);
    bool enable = edgeEffect == EdgeEffect::SPRING && lanes == 1 && !autoLanes && animation;
    if (!enable || GetEffectEdge() != EffectEdge::ALL) {
        chainAnimation_.Reset();
        return;
    }
    auto space = listLayoutProperty->GetSpace()
                     .value_or(listLayoutProperty->GetSpaceWidth().value_or(CHAIN_INTERVAL_DEFAULT))
                     .ConvertToPx();
    if (Negative(space)) {
        space = CHAIN_INTERVAL_DEFAULT.ConvertToPx();
    }
    if (!chainAnimation_ || space != chainAnimation_->GetSpace()) {
        springProperty_ =
            AceType::MakeRefPtr<SpringProperty>(CHAIN_SPRING_MASS, CHAIN_SPRING_STIFFNESS, CHAIN_SPRING_DAMPING);
        if (chainAnimationOptions_.has_value()) {
            float maxSpace = chainAnimationOptions_.value().maxSpace.ConvertToPx();
            float minSpace = chainAnimationOptions_.value().minSpace.ConvertToPx();
            minSpace = Negative(minSpace) ? 0.0f : minSpace;
            minSpace = GreatNotEqual(minSpace, space) ? space : minSpace;
            maxSpace = LessNotEqual(maxSpace, space) ? space : maxSpace;
            springProperty_->SetStiffness(chainAnimationOptions_.value().stiffness);
            springProperty_->SetDamping(chainAnimationOptions_.value().damping);
            chainAnimation_ = AceType::MakeRefPtr<ChainAnimation>(space, maxSpace, minSpace, springProperty_);
            auto conductivity = chainAnimationOptions_.value().conductivity;
            if (LessNotEqual(conductivity, 0) || GreatNotEqual(conductivity, 1)) {
                conductivity = ChainAnimation::DEFAULT_CONDUCTIVITY;
            }
            chainAnimation_->SetConductivity(conductivity);
            auto intensity = chainAnimationOptions_.value().intensity;
            if (LessNotEqual(intensity, 0) || GreatNotEqual(intensity, 1)) {
                intensity = ChainAnimation::DEFAULT_INTENSITY;
            }
            chainAnimation_->SetIntensity(intensity);
            auto effect = chainAnimationOptions_.value().edgeEffect;
            chainAnimation_->SetEdgeEffect(effect == 1 ? ChainEdgeEffect::STRETCH : ChainEdgeEffect::DEFAULT);
        } else {
            auto minSpace = space * DEFAULT_MIN_SPACE_SCALE;
            auto maxSpace = space * DEFAULT_MAX_SPACE_SCALE;
            chainAnimation_ = AceType::MakeRefPtr<ChainAnimation>(space, maxSpace, minSpace, springProperty_);
        }
        SetChainAnimationCallback();
    }
}

void ListPattern::SetChainAnimationOptions(const ChainAnimationOptions& options)
{
    chainAnimationOptions_ = options;
    if (chainAnimation_) {
        auto listLayoutProperty = GetLayoutProperty<ListLayoutProperty>();
        CHECK_NULL_VOID(listLayoutProperty);
        auto space = listLayoutProperty->GetSpaceWidth()
                         .value_or(listLayoutProperty->GetSpace().value_or(CHAIN_INTERVAL_DEFAULT))
                         .ConvertToPx();
        if (Negative(space)) {
            space = CHAIN_INTERVAL_DEFAULT.ConvertToPx();
        }
        float maxSpace = options.maxSpace.ConvertToPx();
        float minSpace = options.minSpace.ConvertToPx();
        minSpace = Negative(minSpace) ? 0.0f : minSpace;
        minSpace = GreatNotEqual(minSpace, space) ? space : minSpace;
        maxSpace = LessNotEqual(maxSpace, space) ? space : maxSpace;
        chainAnimation_->SetSpace(space, maxSpace, minSpace);
        auto conductivity = chainAnimationOptions_.value().conductivity;
        if (LessNotEqual(conductivity, 0) || GreatNotEqual(conductivity, 1)) {
            conductivity = ChainAnimation::DEFAULT_CONDUCTIVITY;
        }
        chainAnimation_->SetConductivity(conductivity);
        auto intensity = chainAnimationOptions_.value().intensity;
        if (LessNotEqual(intensity, 0) || GreatNotEqual(intensity, 1)) {
            intensity = ChainAnimation::DEFAULT_INTENSITY;
        }
        chainAnimation_->SetIntensity(intensity);
        auto effect = options.edgeEffect;
        chainAnimation_->SetEdgeEffect(effect == 1 ? ChainEdgeEffect::STRETCH : ChainEdgeEffect::DEFAULT);
    }
    if (springProperty_) {
        springProperty_->SetStiffness(chainAnimationOptions_.value().stiffness);
        springProperty_->SetDamping(chainAnimationOptions_.value().damping);
    }
}

void ListPattern::OnTouchDown(const TouchEventInfo& info)
{
    ScrollablePattern::OnTouchDown(info);
    auto& touches = info.GetTouches();
    if (touches.empty()) {
        return;
    }
    auto offset = touches.front().GetLocalLocation();
    float startPosition = GetAxis() == Axis::HORIZONTAL ? offset.GetX() : offset.GetY();
    ProcessDragStart(startPosition);
}

void ListPattern::ProcessDragStart(float startPosition)
{
    CHECK_NULL_VOID(chainAnimation_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto globalOffset = host->GetTransformRelativeOffset();
    int32_t index = -1;
    auto offset = startPosition - GetMainAxisOffset(globalOffset, GetAxis());
    auto it = std::find_if(
        itemPosition_.begin(), itemPosition_.end(), [offset](auto pos) { return offset <= pos.second.endPos; });
    if (it != itemPosition_.end()) {
        index = it->first;
    } else if (!itemPosition_.empty()) {
        index = itemPosition_.rbegin()->first + 1;
    }
    dragFromSpring_ = false;
    float delta = chainAnimation_->SetControlIndex(index);
    currentDelta_ -= delta;
    chainAnimation_->SetMaxIndex(maxListItemIndex_);
}

void ListPattern::ProcessDragUpdate(float dragOffset, int32_t source)
{
    CHECK_NULL_VOID(chainAnimation_);
    if (source == SCROLL_FROM_BAR || source == SCROLL_FROM_AXIS || source == SCROLL_FROM_BAR_FLING) {
        return;
    }
    if (NeedScrollSnapAlignEffect()) {
        auto delta = 0.0f;
        if (chainAnimation_->GetControlIndex() < startIndex_ - 1) {
            delta = chainAnimation_->SetControlIndex(std::max(startIndex_ - 1, 0));
        }
        if (chainAnimation_->GetControlIndex() > endIndex_ + 1) {
            delta = chainAnimation_->SetControlIndex(std::min(endIndex_ + 1, maxListItemIndex_));
        }
        if (!NearZero(delta)) {
            auto scrollableEvent = GetScrollableEvent();
            CHECK_NULL_VOID(scrollableEvent);
            auto scrollable = scrollableEvent->GetScrollable();
            CHECK_NULL_VOID(scrollable);
            scrollable->UpdateScrollSnapStartOffset(delta);
            currentDelta_ -= delta;
        }
    }
    float overOffset = 0.0f;
    if (!itemPosition_.empty()) {
        auto res = GetOutBoundaryOffset(0.0f, true);
        overOffset = std::max(res.start, res.end);
        if (!NearZero(res.end)) {
            overOffset = -overOffset;
        }
    }
    if (source == SCROLL_FROM_UPDATE && !NearZero(overOffset)) {
        dragOffset = 0.0f;
    }
    chainAnimation_->SetDelta(-dragOffset, overOffset);
    if (source == SCROLL_FROM_UPDATE && GetCanOverScroll()) {
        float tempDelta = currentDelta_;
        currentDelta_ -= dragOffset;
        bool isAtEdge = IsAtTop() || IsAtBottom(true);
        currentDelta_ = tempDelta;
        SetCanOverScroll(isAtEdge);
    }
}

float ListPattern::GetChainDelta(int32_t index) const
{
    CHECK_NULL_RETURN(chainAnimation_, 0.0f);
    float chainDelta = chainAnimation_->GetValue(index);
    auto pipeline = GetContext();
    if (pipeline && pipeline->GetPixelRoundMode() == PixelRoundMode::PIXEL_ROUND_AFTER_MEASURE) {
        chainDelta = Round(chainDelta);
    }
    return chainDelta;
}

void ListPattern::MultiSelectWithoutKeyboard(const RectF& selectedZone)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    std::list<RefPtr<FrameNode>> childrens;
    host->GenerateOneDepthVisibleFrame(childrens);
    for (const auto& item : childrens) {
        if (item->GetTag() == V2::LIST_ITEM_GROUP_ETS_TAG) {
            auto itemGroupPattern = item->GetPattern<ListItemGroupPattern>();
            CHECK_NULL_VOID(itemGroupPattern);
            auto itemGroupGeometry = item->GetGeometryNode();
            CHECK_NULL_VOID(itemGroupGeometry);
            auto itemGroupRect = itemGroupGeometry->GetFrameRect();
            if (!selectedZone.IsIntersectWith(itemGroupRect)) {
                continue;
            }
            HandleCardModeSelectedEvent(selectedZone, item, itemGroupRect.GetOffset());
            continue;
        }
        auto itemPattern = item->GetPattern<ListItemPattern>();
        CHECK_NULL_VOID(itemPattern);
        if (!itemPattern->Selectable()) {
            continue;
        }

        auto itemGeometry = item->GetGeometryNode();
        CHECK_NULL_VOID(itemGeometry);

        auto itemRect = itemGeometry->GetFrameRect();
        if (!selectedZone.IsIntersectWith(itemRect)) {
            itemPattern->MarkIsSelected(false);
        } else {
            itemPattern->MarkIsSelected(true);
        }
    }

    DrawSelectedZone(selectedZone);
}

void ListPattern::HandleCardModeSelectedEvent(
    const RectF& selectedZone, const RefPtr<FrameNode>& itemGroupNode, const OffsetF& groupOffset)
{
    CHECK_NULL_VOID(itemGroupNode);
    std::list<RefPtr<FrameNode>> childrens;
    itemGroupNode->GenerateOneDepthVisibleFrame(childrens);
    for (const auto& item : childrens) {
        auto itemPattern = item->GetPattern<ListItemPattern>();
        if (!itemPattern) {
            continue;
        }
        if (!itemPattern->Selectable()) {
            continue;
        }
        auto itemGeometry = item->GetGeometryNode();
        CHECK_NULL_VOID(itemGeometry);
        auto context = item->GetRenderContext();
        CHECK_NULL_VOID(context);
        auto itemRect = itemGeometry->GetFrameRect();
        RectF itemRectInGroup(itemRect.GetX() + groupOffset.GetX(),
            itemRect.GetY() + groupOffset.GetY(), itemRect.Width(), itemRect.Height());
        if (!selectedZone.IsIntersectWith(itemRectInGroup)) {
            itemPattern->MarkIsSelected(false);
        } else {
            itemPattern->MarkIsSelected(true);
        }
    }
}

void ListPattern::ClearMultiSelect()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    std::list<RefPtr<FrameNode>> children;
    host->GenerateOneDepthAllFrame(children);
    for (const auto& child : children) {
        if (!child) {
            continue;
        }
        auto itemPattern = child->GetPattern<ListItemPattern>();
        if (itemPattern) {
            itemPattern->MarkIsSelected(false);
            continue;
        }
        auto itemGroupPattern = child->GetPattern<ListItemGroupPattern>();
        if (itemGroupPattern) {
            std::list<RefPtr<FrameNode>> itemChildren;
            child->GenerateOneDepthAllFrame(itemChildren);
            for (const auto& item : itemChildren) {
                if (!item) {
                    continue;
                }
                itemPattern = item->GetPattern<ListItemPattern>();
                if (itemPattern) {
                    itemPattern->MarkIsSelected(false);
                }
            }
        }
    }

    ClearSelectedZone();
}

bool ListPattern::IsItemSelected(float offsetX, float offsetY)
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    auto node = host->FindChildByPosition(offsetX, offsetY);
    CHECK_NULL_RETURN(node, false);
    auto itemPattern = node->GetPattern<ListItemPattern>();
    if (itemPattern) {
        return itemPattern->IsSelected();
    }
    auto itemGroupPattern = node->GetPattern<ListItemGroupPattern>();
    if (itemGroupPattern) {
        auto itemNode = node->FindChildByPosition(offsetX, offsetY);
        CHECK_NULL_RETURN(itemNode, false);
        itemPattern = itemNode->GetPattern<ListItemPattern>();
        CHECK_NULL_RETURN(itemPattern, false);
        return itemPattern->IsSelected();
    }
    return false;
}

void ListPattern::SetSwiperItem(WeakPtr<ListItemPattern> swiperItem)
{
    // swiper item only can be replaced when no other items be dragged
    if (canReplaceSwiperItem_) {
        if (swiperItem != swiperItem_) {
            auto item = swiperItem_.Upgrade();
            if (item) {
                item->ResetSwipeStatus();
            }
            swiperItem_ = std::move(swiperItem);
        }
        canReplaceSwiperItem_ = false;
    }
    FireAndCleanScrollingListener();
    UpdateBackPressCallback();
}

WeakPtr<ListItemPattern> ListPattern::GetSwiperItem() const
{
    if (!swiperItem_.Upgrade()) {
        return nullptr;
    }
    return swiperItem_;
}

void ListPattern::SetSwiperItemEnd(WeakPtr<ListItemPattern> swiperItem)
{
    if (swiperItem == swiperItem_) {
        canReplaceSwiperItem_ = true;
    }
}

bool ListPattern::IsCurrentSwiperItem(WeakPtr<ListItemPattern> swiperItem)
{
    if (!swiperItem_.Upgrade()) {
        return true;
    }
    return swiperItem == swiperItem_;
}

bool ListPattern::CanReplaceSwiperItem()
{
    auto listItemPattern = swiperItem_.Upgrade();
    if (!listItemPattern) {
        canReplaceSwiperItem_ = true;
        return canReplaceSwiperItem_;
    }
    auto host = listItemPattern->GetHost();
    if (!host || !host->IsOnMainTree()) {
        canReplaceSwiperItem_ = true;
        return canReplaceSwiperItem_;
    }
    return canReplaceSwiperItem_;
}

bool ListPattern::NeedBackPressHandler() const
{
    return SelectableContainerPattern::NeedBackPressHandler() ||
           (GetBackPressCloseSwipeAction() && GetSwiperItem().Upgrade());
}

bool ListPattern::HandleBackPress()
{
    if (CloseSwipeActionOnBackPressed()) {
        return true;
    }
    return ExitSwipeSelectModeOnBackPressed();
}

bool ListPattern::CloseSwipeActionOnBackPressed()
{
    if (!GetBackPressCloseSwipeAction()) {
        return false;
    }
    auto swiperItem = GetSwiperItem().Upgrade();
    if (!swiperItem) {
        return false;
    }
    return !swiperItem->CloseSwipeAction(nullptr);
}

void ListPattern::UpdateBackPressCloseSwipeActionCallback()
{
    UpdateBackPressCallback();
}

int32_t ListPattern::GetItemIndexByPosition(float xOffset, float yOffset) const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, GetStartIndex());
    auto listProperty = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(listProperty, GetStartIndex());
    auto globalOffset = host->GetTransformRelativeOffset();
    float relativeX = xOffset - globalOffset.GetX();
    float relativeY = yOffset - globalOffset.GetY();
    float mainOffset = GetAxis() == Axis::VERTICAL ? relativeY : relativeX;
    float crossOffset = GetAxis() == Axis::VERTICAL ? relativeX : relativeY;
    float mainSize = GetMainAxisSize(GetContentSize(), GetAxis());
    float crossSize = GetCrossAxisSize(GetContentSize(), GetAxis());
    if (TextDirection::RTL == listProperty->GetNonAutoLayoutDirection()) {
        if (Axis::VERTICAL == GetAxis()) {
            crossOffset = crossSize - crossOffset;
        } else {
            mainOffset = mainSize - mainOffset;
        }
    }
    int32_t lanesOffset = 0;
    if (lanes_ > 1 && !NearZero(crossSize + laneGutter_)) {
        lanesOffset = static_cast<int32_t>(crossOffset / ((crossSize + laneGutter_) / lanes_));
    }
    for (auto& pos : itemPosition_) {
        if (mainOffset <= pos.second.endPos + spaceWidth_ / 2) { /* 2:half */
            return std::min(pos.first + lanesOffset, maxListItemIndex_ + 1);
        }
    }
    if (!itemPosition_.empty()) {
        return itemPosition_.rbegin()->first + 1;
    }
    return 0;
}

std::string static FocusWrapModeToString(FocusWrapMode mode)
{
    switch (mode) {
        case FocusWrapMode::WRAP_WITH_ARROW:
            return "WRAP_WITH_ARROW";
        default:
            return "DEFAULT";
    }
}

void ListPattern::ToJsonValue(std::unique_ptr<JsonValue>& json, const InspectorFilter& filter) const
{
    SelectableContainerPattern::ToJsonValue(json, filter);
    /* no fixed attr below, just return */
    if (filter.IsFastFilter()) {
        return;
    }
    json->PutExtAttr("multiSelectable", multiSelectable_, filter);
    json->PutExtAttr("startIndex", startIndex_, filter);
    if (!itemPosition_.empty()) {
        json->PutExtAttr("itemStartPos", itemPosition_.begin()->second.startPos, filter);
    }
    json->PutExtAttr("maintainVisibleContentPosition", maintainVisibleContentPosition_, filter);
    auto nestedScrollOptions = JsonUtil::Create(true);
    auto nestedScroll = GetNestedScroll();
    nestedScrollOptions->Put("scrollForward", nestedScroll.GetNestedScrollModeStr(nestedScroll.forward).c_str());
    nestedScrollOptions->Put("scrollBackward", nestedScroll.GetNestedScrollModeStr(nestedScroll.backward).c_str());
    json->PutExtAttr("nestedScroll", nestedScrollOptions, filter);
    json->PutExtAttr("focusWrapMode", FocusWrapModeToString(focusWrapMode_).c_str(), filter);
    auto speed = scrollable_ ? scrollable_->GetListSnapSpeed() : listSnapSpeed_;
    if (speed == ScrollSnapAnimationSpeed::NORMAL) {
        json->PutExtAttr("scrollSnapAnimationSpeed", "ScrollSnapAnimationSpeed.NORMAL", filter);
    } else if (speed == ScrollSnapAnimationSpeed::SLOW) {
        json->PutExtAttr("scrollSnapAnimationSpeed", "ScrollSnapAnimationSpeed.SLOW", filter);
    }
}

void ListPattern::FromJson(const std::unique_ptr<JsonValue>& json)
{
    ScrollToIndex(json->GetInt("startIndex"));
    if (json->Contains("itemStartPos")) {
        ScrollBy(-json->GetDouble("itemStartPos"));
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    host->GetRenderContext()->UpdateClipEdge(true);
    ScrollablePattern::FromJson(json);
}

ListItemGroupPara ListPattern::GetListItemGroupParameter(const RefPtr<FrameNode>& node)
{
    ListItemGroupPara listItemGroupPara = { -1, -1, -1, -1 };
    auto curFrameParent = node->GetParent();
    auto curFrameParentNode = AceType::DynamicCast<FrameNode>(curFrameParent);
    while (curFrameParent && (!curFrameParentNode)) {
        curFrameParent = curFrameParent->GetParent();
        curFrameParentNode = AceType::DynamicCast<FrameNode>(curFrameParent);
    }
    CHECK_NULL_RETURN(curFrameParentNode, listItemGroupPara);
    if (curFrameParentNode->GetTag() == V2::LIST_ITEM_GROUP_ETS_TAG) {
        auto itemGroupPattern = curFrameParentNode->GetPattern<ListItemGroupPattern>();
        CHECK_NULL_RETURN(itemGroupPattern, listItemGroupPara);
        listItemGroupPara.displayEndIndex = itemGroupPattern->GetDisplayEndIndexInGroup();
        listItemGroupPara.displayStartIndex = itemGroupPattern->GetDisplayStartIndexInGroup();
        listItemGroupPara.lanes = itemGroupPattern->GetLanesInGroup();
        listItemGroupPara.itemEndIndex = itemGroupPattern->GetEndIndexInGroup();
        listItemGroupPara.hasHeader = itemGroupPattern->IsHasHeader();
        listItemGroupPara.hasFooter = itemGroupPattern->IsHasFooter();
    }
    return listItemGroupPara;
}

bool ListPattern::IsListItemGroup(int32_t listIndex, RefPtr<FrameNode>& node)
{
    auto listFrame = GetHost();
    CHECK_NULL_RETURN(listFrame, false);
    auto listFocus = listFrame->GetFocusHub();
    CHECK_NULL_RETURN(listFocus, false);
    bool isItemGroup = false;
    listFocus->AnyChildFocusHub([&isItemGroup, &node, listIndex](const RefPtr<FocusHub>& childFocus) {
        if (!childFocus->IsFocusable()) {
            return false;
        }
        if (auto childFrame = childFocus->GetFrameNode()) {
            if (auto childPattern = AceType::DynamicCast<ListItemPattern>(childFrame->GetPattern())) {
                auto curIndex = childPattern->GetIndexInList();
                auto curIndexInGroup = childPattern->GetIndexInListItemGroup();
                if (curIndex == listIndex) {
                    node = childFrame;
                    isItemGroup = curIndexInGroup > -1;
                    return true;
                }
            }
        }
        return false;
    });
    return isItemGroup;
}

void ListPattern::RefreshLanesItemRange()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto updatePos = host->GetChildrenUpdated();
    if (updatePos == -1) {
        return;
    }
    host->ChildrenUpdatedFrom(-1);
    if (updatePos == 0) {
        lanesItemRange_.clear();
        return;
    }
    for (auto it = lanesItemRange_.begin(); it != lanesItemRange_.end();) {
        if (it->second < updatePos) {
            it++;
        } else if (it->first >= updatePos) {
            it = lanesItemRange_.erase(it);
        } else {
            it->second = updatePos - 1;
            it++;
        }
    }
}

std::string ListPattern::ProvideRestoreInfo()
{
    return std::to_string(startIndex_);
}

void ListPattern::CloseAllSwipeActions(OnFinishFunc&& onFinishCallback)
{
    auto item = swiperItem_.Upgrade();
    if (item) {
        item->CloseSwipeAction(std::move(onFinishCallback));
    }
}

void ListPattern::OnRestoreInfo(const std::string& restoreInfo)
{
    jumpIndex_ = StringUtils::StringToInt(restoreInfo);
}

void ListPattern::DumpAdvanceListConfiguration(std::unique_ptr<JsonValue>& json, const ParamConfig& config)
{
    const bool isPublicTree = config.IsPublicTree();
    const bool visual = !isPublicTree || config.visualProperties;
    const bool functional = !isPublicTree || config.functionalProperties;
    if (visual) {
        if (isPublicTree) {
            json->Put("lanes", lanes_);
            json->Put("laneGutter", laneGutter_);
        } else {
            json->Put("lanes", std::to_string(lanes_).c_str());
            json->Put("laneGutter", std::to_string(laneGutter_).c_str());
        }
    }
    if (!isPublicTree) {
        json->Put("dragFromSpring", dragFromSpring_);
        json->Put("isScrollEnd", isScrollEnd_);
    }
    if (visual) {
        json->Put("IsAtTop", IsAtTop());
        json->Put("IsAtBottom", IsAtBottom());
    }
    if (functional) {
        json->Put("multiSelectable", multiSelectable_);
    }
    if (visual) {
        json->Put("chainAnimation", chainAnimation_);
    }
    if (functional) {
        json->Put("maintainVisibleContentPosition", maintainVisibleContentPosition_);
    }
    if (!isPublicTree) {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        auto listLayoutProperty = host->GetLayoutProperty<ListLayoutProperty>();
        if (listLayoutProperty) {
            listLayoutProperty->DumpInfo(json);
        }
        return;
    }
    if (config.visualProperties) {
        DumpAdvanceVisualProperties(json, config);
    }
    if (config.functionalProperties) {
        DumpAdvanceFunctionalProperties(json, config);
    }
}

void ListPattern::DumpAdvanceInfo(std::unique_ptr<JsonValue>& json, const ParamConfig& config)
{
    ScrollablePattern::DumpAdvanceInfo(json, config);
    if (!config.IsPublicTree()) {
        json->Put("maxListItemIndex", maxListItemIndex_);
        json->Put("startIndex", startIndex_);
        json->Put("endIndex", endIndex_);
        json->Put("centerIndex", centerIndex_);
    }
    if (!config.IsPublicTree() || config.visualProperties) {
        json->Put("startMainPos", startMainPos_);
        json->Put("endMainPos", endMainPos_);
        json->Put("currentOffset", currentOffset_);
        json->Put("contentMainSize", contentMainSize_);
        // Preserve resolved offsets over the layout property's configured strings in public output.
        if (config.IsPublicTree() && json->Contains("contentStartOffset")) {
            json->Replace("contentStartOffset", contentStartOffset_);
        } else {
            json->Put("contentStartOffset", contentStartOffset_);
        }
        if (config.IsPublicTree() && json->Contains("contentEndOffset")) {
            json->Replace("contentEndOffset", contentEndOffset_);
        } else {
            json->Put("contentEndOffset", contentEndOffset_);
        }
    }
    if (!config.IsPublicTree()) {
        DumpAdvanceDiagnostics(json);
    }
    DumpAdvanceListConfiguration(json, config);
}

void ListPattern::DumpAdvanceDiagnostics(std::unique_ptr<JsonValue>& json)
{
    json->Put("currentDelta", currentDelta_);
    json->Put("crossMatchChild", crossMatchChild_);
    json->Put("smooth", smooth_);
    json->Put("jumpIndex", jumpIndex_.has_value() ? std::to_string(jumpIndex_.value()).c_str() : "null");
    json->Put(
        "jumpIndexInGroup", jumpIndexInGroup_.has_value() ? std::to_string(jumpIndexInGroup_.value()).c_str() : "null");
    json->Put("targetIndex", targetIndex_.has_value() ? std::to_string(targetIndex_.value()).c_str() : "null");
    json->Put("predictSnapOffset",
        predictSnapOffset_.has_value() ? std::to_string(predictSnapOffset_.value()).c_str() : "null");
    json->Put("predictSnapEndPos",
        predictSnapEndPos_.has_value() ? std::to_string(predictSnapEndPos_.value()).c_str() : "null");
    json->Put("paintStateFlag", paintStateFlag_);
    json->Put("isFramePaintStateValid", isFramePaintStateValid_);
    CreatePositionInfo(json);
    json->Put("scrollStop", scrollStop_);
    std::unique_ptr<JsonValue> lanesChildrenArray = JsonUtil::CreateArray(true);
    for (auto item : lanesItemRange_) {
        std::unique_ptr<JsonValue> child = JsonUtil::Create(true);
        child->Put("lanesItemRange.first", std::to_string(item.first).c_str());
        child->Put("lanesItemRange.second", std::to_string(item.second).c_str());
        lanesChildrenArray->Put(child);
    }
    json->Put("lanesItemRange", lanesChildrenArray);
}

void ListPattern::DumpAdvanceVisualProperties(std::unique_ptr<JsonValue>& json, const ParamConfig& config)
{
    auto property = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_VOID(property);
    auto visualConfig = config;
    visualConfig.functionalProperties = false;
    property->DumpInfo(json, visualConfig);
}

void ListPattern::DumpAdvanceFunctionalProperties(std::unique_ptr<JsonValue>& json, const ParamConfig& config)
{
    auto property = GetLayoutProperty<ListLayoutProperty>();
    if (property) {
        auto functionalConfig = config;
        functionalConfig.visualProperties = false;
        property->DumpInfo(json, functionalConfig);
        json->Put("stackFromEnd", property->GetStackFromEndValue(false));
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto hub = host->GetEventHub<ListEventHub>();
    CHECK_NULL_VOID(hub);
    json->Put("hasOnScrollIndex", static_cast<bool>(hub->GetOnScrollIndex()));
    json->Put("hasOnScrollChange", static_cast<bool>(hub->GetOnScrollVisibleContentChange()));
}

void ListPattern::DumpAdvanceInfo()
{
    ScrollablePattern::DumpAdvanceInfo();
    DumpLog::GetInstance().AddDesc("maxListItemIndex:" + std::to_string(maxListItemIndex_));
    DumpLog::GetInstance().AddDesc("startIndex:" + std::to_string(startIndex_));
    DumpLog::GetInstance().AddDesc("endIndex:" + std::to_string(endIndex_));
    DumpLog::GetInstance().AddDesc("centerIndex:" + std::to_string(centerIndex_));
    DumpLog::GetInstance().AddDesc("startMainPos:" + std::to_string(startMainPos_));
    DumpLog::GetInstance().AddDesc("endMainPos:" + std::to_string(endMainPos_));
    DumpLog::GetInstance().AddDesc("currentOffset:" + std::to_string(currentOffset_));
    DumpLog::GetInstance().AddDesc("contentMainSize:" + std::to_string(contentMainSize_));
    DumpLog::GetInstance().AddDesc("contentStartOffset:" + std::to_string(contentStartOffset_));
    DumpLog::GetInstance().AddDesc("contentEndOffset:" + std::to_string(contentEndOffset_));
    DumpLog::GetInstance().AddDesc("currentDelta:" + std::to_string(currentDelta_));
    DumpLog::GetInstance().AddDesc("stackFromEnd:" + std::to_string(isStackFromEnd_));
    crossMatchChild_ ? DumpLog::GetInstance().AddDesc("crossMatchChild:true")
                     : DumpLog::GetInstance().AddDesc("crossMatchChild:false");
    smooth_ ? DumpLog::GetInstance().AddDesc("smooth:true") : DumpLog::GetInstance().AddDesc("smooth:false");
    if (jumpIndex_.has_value()) {
        DumpLog::GetInstance().AddDesc("jumpIndex:" + std::to_string(jumpIndex_.value()));
    } else {
        DumpLog::GetInstance().AddDesc("jumpIndex:null");
    }
    if (jumpIndexInGroup_.has_value()) {
        DumpLog::GetInstance().AddDesc("jumpIndexInGroup:" + std::to_string(jumpIndexInGroup_.value()));
    } else {
        DumpLog::GetInstance().AddDesc("jumpIndexInGroup:null");
    }
    if (targetIndex_.has_value()) {
        DumpLog::GetInstance().AddDesc("targetIndex:" + std::to_string(targetIndex_.value()));
    } else {
        DumpLog::GetInstance().AddDesc("targetIndex:null");
    }
    if (predictSnapOffset_.has_value()) {
        DumpLog::GetInstance().AddDesc("predictSnapOffset:" + std::to_string(predictSnapOffset_.value()));
    } else {
        DumpLog::GetInstance().AddDesc("predictSnapOffset:null");
    }
    if (predictSnapEndPos_.has_value()) {
        DumpLog::GetInstance().AddDesc("predictSnapEndPos:" + std::to_string(predictSnapEndPos_.value()));
    } else {
        DumpLog::GetInstance().AddDesc("predictSnapEndPos:null");
    }
    // DumpLog::GetInstance().AddDesc("scrollAlign:%{public}d", scrollAlign_);
    paintStateFlag_ ? DumpLog::GetInstance().AddDesc("paintStateFlag:true")
                    : DumpLog::GetInstance().AddDesc("paintStateFlag:false");
    isFramePaintStateValid_ ? DumpLog::GetInstance().AddDesc("isFramePaintStateValid:true")
                            : DumpLog::GetInstance().AddDesc("isFramePaintStateValid:false");
    for (auto item : itemPosition_) {
        DumpLog::GetInstance().AddDesc("------------------------------------------");
        DumpLog::GetInstance().AddDesc("itemPosition.first:" + std::to_string(item.first));
        DumpLog::GetInstance().AddDesc("startPos:" + std::to_string(item.second.startPos));
        DumpLog::GetInstance().AddDesc("endPos:" + std::to_string(item.second.endPos));
        DumpLog::GetInstance().AddDesc("isGroup:" + std::to_string(item.second.isGroup));
        DumpLog::GetInstance().AddDesc("isLazyChild:" + std::to_string(item.second.isLazyChild));
    }
    DumpLog::GetInstance().AddDesc("------------------------------------------");
    scrollStop_ ? DumpLog::GetInstance().AddDesc("scrollStop:true")
                : DumpLog::GetInstance().AddDesc("scrollStop:false");
    for (auto item : lanesItemRange_) {
        DumpLog::GetInstance().AddDesc("------------------------------------------");
        DumpLog::GetInstance().AddDesc("lanesItemRange.first:" + std::to_string(item.first));
        DumpLog::GetInstance().AddDesc("lanesItemRange.second:" + std::to_string(item.second));
    }
    DumpLog::GetInstance().AddDesc("------------------------------------------");
    DumpLog::GetInstance().AddDesc("lanes:" + std::to_string(lanes_));
    DumpLog::GetInstance().AddDesc("laneGutter:" + std::to_string(laneGutter_));
    dragFromSpring_ ? DumpLog::GetInstance().AddDesc("dragFromSpring:true")
                    : DumpLog::GetInstance().AddDesc("dragFromSpring:false");
    isScrollEnd_ ? DumpLog::GetInstance().AddDesc("isScrollEnd:true")
                 : DumpLog::GetInstance().AddDesc("isScrollEnd:false");
    IsAtTop() ? DumpLog::GetInstance().AddDesc("IsAtTop:true") : DumpLog::GetInstance().AddDesc("IsAtTop:false");
    IsAtBottom() ? DumpLog::GetInstance().AddDesc("IsAtBottom:true")
                 : DumpLog::GetInstance().AddDesc("IsAtBottom:false");
    multiSelectable_ ? DumpLog::GetInstance().AddDesc("multiSelectable:true")
                     : DumpLog::GetInstance().AddDesc("multiSelectable:false");
    chainAnimation_ ? DumpLog::GetInstance().AddDesc("chainAnimation:true")
                     : DumpLog::GetInstance().AddDesc("chainAnimation:false");
    maintainVisibleContentPosition_ ? DumpLog::GetInstance().AddDesc("maintainVisibleContentPosition:true")
                                   : DumpLog::GetInstance().AddDesc("maintainVisibleContentPosition:false");
    auto property = GetLayoutProperty<ListLayoutProperty>();
    if (property) {
        property->DumpInfo();
    }
}

void ListPattern::GetEventDumpInfo()
{
    ScrollablePattern::GetEventDumpInfo();
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto hub = host->GetEventHub<ListEventHub>();
    CHECK_NULL_VOID(hub);
    auto onScrollIndex = hub->GetOnScrollIndex();
    onScrollIndex ? DumpLog::GetInstance().AddDesc("hasOnScrollIndex: true")
                  : DumpLog::GetInstance().AddDesc("hasOnScrollIndex: false");
    auto onJSFrameNodeScrollIndex = hub->GetJSFrameNodeOnListScrollIndex();
    onJSFrameNodeScrollIndex ? DumpLog::GetInstance().AddDesc("nodeOnScrollIndex: true")
                             : DumpLog::GetInstance().AddDesc("nodeOnScrollIndex: false");
    auto onScrollVisibleContentChange = hub->GetOnScrollVisibleContentChange();
    onScrollVisibleContentChange ? DumpLog::GetInstance().AddDesc("hasOnScrollChange: true")
                                 : DumpLog::GetInstance().AddDesc("hasOnScrollChange: false");
    auto onJSFrameNodeScrollVisibleContentChange = hub->GetJSFrameNodeOnScrollVisibleContentChange();
    onJSFrameNodeScrollVisibleContentChange
        ? DumpLog::GetInstance().AddDesc("nodeOnScrollChange: true")
        : DumpLog::GetInstance().AddDesc("nodeOnScrollChange: false");
}

void ListPattern::GetEventDumpInfo(std::unique_ptr<JsonValue>& json)
{
    ScrollablePattern::GetEventDumpInfo(json);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto hub = host->GetEventHub<ListEventHub>();
    CHECK_NULL_VOID(hub);
    auto onScrollIndex = hub->GetOnScrollIndex();
    json->Put("hasOnScrollIndex", onScrollIndex ? "true" : "false");
    auto onJSFrameNodeScrollIndex = hub->GetJSFrameNodeOnListScrollIndex();
    json->Put("nodeOnScrollIndex", onJSFrameNodeScrollIndex ? "true" : "false");
    auto onScrollVisibleContentChange = hub->GetOnScrollVisibleContentChange();
    json->Put("hasOnScrollChange", onScrollVisibleContentChange ? "true" : "false");
    auto onJSFrameNodeScrollVisibleContentChange = hub->GetJSFrameNodeOnScrollVisibleContentChange();
    json->Put("nodeOnScrollChange", onJSFrameNodeScrollVisibleContentChange ? "true" : "false");
}

DisplayMode ListPattern::GetDefaultScrollBarDisplayMode() const
{
    auto defaultDisplayMode = DisplayMode::OFF;
    if (Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_TEN)) {
        defaultDisplayMode = DisplayMode::AUTO;
    }
    return defaultDisplayMode;
}

std::vector<RefPtr<FrameNode>> ListPattern::GetVisibleSelectedItems()
{
    std::vector<RefPtr<FrameNode>> children;
    auto host = GetHost();
    CHECK_NULL_RETURN(host, children);
    for (int32_t index = startIndex_; index <= endIndex_; ++index) {
        auto item = host->GetChildByIndex(index + itemStartIndex_);
        if (!AceType::InstanceOf<FrameNode>(item)) {
            continue;
        }
        auto itemFrameNode = AceType::DynamicCast<FrameNode>(item);
        auto itemPattern = itemFrameNode->GetPattern<ListItemPattern>();
        if (!itemPattern) {
            continue;
        }
        if (!itemPattern->IsSelected()) {
            continue;
        }
        children.emplace_back(itemFrameNode);
    }
    return children;
}

RefPtr<FrameNode> ListPattern::GetSelectableItemAtIndex(int32_t index) const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, nullptr);
    const auto resolvedItemInfo = swipeResolvedItemIndex_;
    if (index < startIndex_ || index > endIndex_ || itemPosition_.find(index) == itemPosition_.end()) {
        return nullptr;
    }
    auto itemWrapper = host->GetChildByIndex(index + itemStartIndex_);
    CHECK_NULL_RETURN(itemWrapper, nullptr);
    auto itemNode = itemWrapper->GetHostNode();
    CHECK_NULL_RETURN(itemNode, nullptr);
    auto itemPattern = itemNode->GetPattern<ListItemPattern>();
    if (itemPattern) {
        return itemNode;
    }

    auto groupPattern = itemNode->GetPattern<ListItemGroupPattern>();
    CHECK_NULL_RETURN(groupPattern, nullptr);
    if (!resolvedItemInfo.has_value() || resolvedItemInfo->index != index || resolvedItemInfo->indexInGroup < 0) {
        return nullptr;
    }
    auto listProperty = GetLayoutProperty<ListLayoutProperty>();
    bool showCachedItems = listProperty ? listProperty->GetShowCachedItemsValue(false) : false;
    bool isCache = groupPattern->GetItemPosition().empty() && !showCachedItems;
    auto groupItemWrapper = itemNode->GetChildByIndex(
        resolvedItemInfo->indexInGroup + groupPattern->GetItemStartIndex(), isCache);
    CHECK_NULL_RETURN(groupItemWrapper, nullptr);
    auto groupItemNode = groupItemWrapper->GetHostNode();
    if (!groupItemNode) {
        groupItemNode = AceType::DynamicCast<FrameNode>(groupItemWrapper);
    }
    CHECK_NULL_RETURN(groupItemNode, nullptr);
    return groupItemNode;
}

bool ListPattern::NeedJudgeWithHotZone()
{
    if (!IsDefaultMultiSelectStyleEnabled()) {
        return false;
    }
    auto listProperty = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(listProperty, true);
    auto lanes = listProperty->GetLanes();
    return !lanes.has_value() || lanes.value() == 1;
}

int32_t ListPattern::GetItemAtPosition(float offsetX, float offsetY) const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, -1);
    swipeResolvedItemIndex_.reset();
    auto hostOffset = host->GetTransformRelativeOffset();
    auto mainIndex = GetItemIndexByPosition(offsetX + hostOffset.GetX(), offsetY + hostOffset.GetY());
    auto itemIndex = GetItemIndexInGroup(offsetX, offsetY);
    if (itemIndex.index < 0) {
        itemIndex.index = mainIndex;
    }
    if (itemIndex.index < 0) {
        return -1;
    }
    if (itemIndex.area != -1 && itemIndex.area != 1) {
        return -1;
    }

    Rect itemRect = itemIndex.indexInGroup >= 0 ? GetItemRectInGroup(itemIndex.index, itemIndex.indexInGroup)
                                                : GetItemRect(itemIndex.index);
    if (LessOrEqual(itemRect.Width(), 0.0) || LessOrEqual(itemRect.Height(), 0.0)) {
        return -1;
    }

    swipeResolvedItemIndex_ = itemIndex;
    auto itemNode = GetSelectableItemAtIndex(itemIndex.index);
    auto itemPattern = itemNode ? itemNode->GetPattern<ListItemPattern>() : nullptr;
    if (itemPattern && !itemPattern->Selectable()) {
        return -1;
    }
    return itemIndex.index;
}

bool ListPattern::IsPointInHotZone(const PointF& localPoint, const Rect& itemRect, float hotZoneWidth) const
{
    if (GetAxis() == Axis::HORIZONTAL) {
        auto hotZoneTop = std::max(0.0f, static_cast<float>(itemRect.Height()) - hotZoneWidth);
        return !LessNotEqual(localPoint.GetY(), hotZoneTop) && !LessNotEqual(localPoint.GetX(), 0.0f) &&
               !GreatNotEqual(localPoint.GetX(), static_cast<float>(itemRect.Width())) &&
               !GreatNotEqual(localPoint.GetY(), static_cast<float>(itemRect.Height()));
    }
    auto hotZoneLeft = std::max(0.0f, static_cast<float>(itemRect.Width()) - hotZoneWidth);
    return !LessNotEqual(localPoint.GetX(), hotZoneLeft) && !LessNotEqual(localPoint.GetY(), 0.0f) &&
           !GreatNotEqual(localPoint.GetY(), static_cast<float>(itemRect.Height())) &&
           !GreatNotEqual(localPoint.GetX(), static_cast<float>(itemRect.Width()));
}

bool ListPattern::IsInEditModeHotZone(const PointF& point) const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    swipeResolvedItemIndex_.reset();
    auto hostOffset = host->GetTransformRelativeOffset();
    auto mainIndex = GetItemIndexByPosition(point.GetX() + hostOffset.GetX(), point.GetY() + hostOffset.GetY());
    auto itemIndex = GetItemIndexInGroup(point.GetX(), point.GetY());
    if (itemIndex.index < 0) {
        itemIndex.index = mainIndex;
    }
    if (itemIndex.index < 0 || (itemIndex.area != -1 && itemIndex.area != 1)) {
        return false;
    }

    Rect itemRect = itemIndex.indexInGroup >= 0 ? GetItemRectInGroup(itemIndex.index, itemIndex.indexInGroup)
                                                : GetItemRect(itemIndex.index);
    if (LessOrEqual(itemRect.Width(), 0.0) || LessOrEqual(itemRect.Height(), 0.0)) {
        return false;
    }

    swipeResolvedItemIndex_ = itemIndex;
    auto itemNode = GetSelectableItemAtIndex(itemIndex.index);
    auto itemPattern = itemNode ? itemNode->GetPattern<ListItemPattern>() : nullptr;
    if (itemPattern && !itemPattern->Selectable()) {
        return false;
    }

    PointF localPoint(point.GetX() - static_cast<float>(itemRect.Left()),
        point.GetY() - static_cast<float>(itemRect.Top()));
    auto hotZoneWidth = GetEditModeCheckBoxHotZoneWidthPx(host);
    return IsPointInHotZone(localPoint, itemRect, hotZoneWidth);
}

void ListPattern::MarkSwipeItemSelected(int32_t index, bool isSelected)
{
    auto itemNode = GetSelectableItemAtIndex(index);
    CHECK_NULL_VOID(itemNode);
    auto itemPattern = itemNode->GetPattern<ListItemPattern>();
    CHECK_NULL_VOID(itemPattern);
    if (!itemPattern->Selectable()) {
        return;
    }
    itemPattern->MarkIsSelected(isSelected);
}

SelectableContainerPattern::SwipeSelectStateKey ListPattern::GetSwipeSelectStateKeyAtPosition(
    float offsetX, float offsetY) const
{
    auto index = GetItemAtPosition(offsetX, offsetY);
    if (index < 0) {
        return {};
    }
    if (swipeResolvedItemIndex_.has_value()) {
        return { swipeResolvedItemIndex_->index, swipeResolvedItemIndex_->indexInGroup };
    }
    return { index, -1 };
}

SelectableContainerPattern::SwipeSelectStateKey ListPattern::GetSwipeSelectStateKeyNearPosition(
    float offsetX, float offsetY) const
{
    auto key = GetSwipeSelectStateKeyAtPosition(offsetX, offsetY);
    if (key.IsValid() && GetSelectableItemAtStateKey(key)) {
        return key;
    }

    auto host = GetHost();
    CHECK_NULL_RETURN(host, SwipeSelectStateKey());
    SwipeSelectStateKey nearestKey;
    double nearestDistance = std::numeric_limits<double>::max();
    auto updateNearestKey = [this, offsetX, offsetY, &nearestKey, &nearestDistance](const SwipeSelectStateKey& stateKey,
                                const Rect& itemRect) {
        if (!stateKey.IsValid() || LessOrEqual(itemRect.Width(), 0.0) || LessOrEqual(itemRect.Height(), 0.0)) {
            return;
        }
        auto itemNode = GetSelectableItemAtStateKey(stateKey);
        auto itemPattern = itemNode ? itemNode->GetPattern<ListItemPattern>() : nullptr;
        if (!itemPattern || !itemPattern->Selectable()) {
            return;
        }
        double dx = 0.0;
        if (LessNotEqual(offsetX, itemRect.Left())) {
            dx = itemRect.Left() - offsetX;
        } else if (GreatNotEqual(offsetX, itemRect.Right())) {
            dx = offsetX - itemRect.Right();
        }
        double dy = 0.0;
        if (LessNotEqual(offsetY, itemRect.Top())) {
            dy = itemRect.Top() - offsetY;
        } else if (GreatNotEqual(offsetY, itemRect.Bottom())) {
            dy = offsetY - itemRect.Bottom();
        }
        double distance = dx * dx + dy * dy;
        if (LessNotEqual(distance, nearestDistance)) {
            nearestDistance = distance;
            nearestKey = stateKey;
        }
    };

    for (int32_t index = startIndex_; index <= endIndex_; ++index) {
        auto itemWrapper = host->GetChildByIndex(index + itemStartIndex_);
        CHECK_NULL_CONTINUE(itemWrapper);
        auto itemNode = itemWrapper->GetHostNode();
        CHECK_NULL_CONTINUE(itemNode);
        auto itemPattern = itemNode->GetPattern<ListItemPattern>();
        if (itemPattern) {
            updateNearestKey({ index, -1 }, GetItemRect(index));
            continue;
        }
        auto groupPattern = itemNode->GetPattern<ListItemGroupPattern>();
        CHECK_NULL_CONTINUE(groupPattern);
        for (int32_t groupIndex = groupPattern->GetDisplayStartIndexInGroup();
             groupIndex <= groupPattern->GetDisplayEndIndexInGroup(); ++groupIndex) {
            updateNearestKey({ index, groupIndex }, GetItemRectInGroup(index, groupIndex));
        }
    }

    if (nearestKey.IsValid()) {
        swipeResolvedItemIndex_ = { nearestKey.index, nearestKey.indexInGroup >= 0 ? 1 : -1, nearestKey.indexInGroup };
    }
    return nearestKey;
}

SelectableContainerPattern::SwipeSelectStateKey ListPattern::GetSwipeSelectStateKeyAtIndex(int32_t index) const
{
    if (swipeResolvedItemIndex_.has_value() && swipeResolvedItemIndex_->index == index) {
        return { swipeResolvedItemIndex_->index, swipeResolvedItemIndex_->indexInGroup };
    }
    return { index, -1 };
}

RefPtr<FrameNode> ListPattern::GetSelectableItemAtStateKey(const SwipeSelectStateKey& stateKey) const
{
    if (!stateKey.IsValid()) {
        return nullptr;
    }
    swipeResolvedItemIndex_ = { stateKey.index, stateKey.indexInGroup >= 0 ? 1 : -1, stateKey.indexInGroup };
    return GetSelectableItemAtIndex(stateKey.index);
}

void ListPattern::MarkSwipeItemSelectedByStateKey(const SwipeSelectStateKey& stateKey, bool isSelected)
{
    auto itemNode = GetSelectableItemAtStateKey(stateKey);
    CHECK_NULL_VOID(itemNode);
    auto itemPattern = itemNode->GetPattern<ListItemPattern>();
    CHECK_NULL_VOID(itemPattern);
    if (!itemPattern->Selectable()) {
        return;
    }
    itemPattern->MarkIsSelected(isSelected);
}

void ListPattern::BuildSwipeSelectStateKeysInRange(const SwipeSelectStateKey& startKey,
    const SwipeSelectStateKey& endKey, std::vector<SwipeSelectStateKey>& keys) const
{
    if (!startKey.IsValid() || !endKey.IsValid()) {
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto rangeStartKey = endKey < startKey ? endKey : startKey;
    auto rangeEndKey = startKey < endKey ? endKey : startKey;
    for (int32_t index = startIndex_; index <= endIndex_; ++index) {
        auto itemWrapper = host->GetChildByIndex(index + itemStartIndex_);
        CHECK_NULL_CONTINUE(itemWrapper);
        auto itemNode = itemWrapper->GetHostNode();
        CHECK_NULL_CONTINUE(itemNode);
        auto itemPattern = itemNode->GetPattern<ListItemPattern>();
        if (itemPattern) {
            SwipeSelectStateKey stateKey { index, -1 };
            if (!(stateKey < rangeStartKey) && !(rangeEndKey < stateKey)) {
                keys.emplace_back(stateKey);
            }
            continue;
        }
        auto groupPattern = itemNode->GetPattern<ListItemGroupPattern>();
        CHECK_NULL_CONTINUE(groupPattern);
        for (int32_t groupIndex = groupPattern->GetDisplayStartIndexInGroup();
             groupIndex <= groupPattern->GetDisplayEndIndexInGroup(); ++groupIndex) {
            SwipeSelectStateKey stateKey { index, groupIndex };
            if (!(stateKey < rangeStartKey) && !(rangeEndKey < stateKey)) {
                keys.emplace_back(stateKey);
            }
        }
    }
}

void ListPattern::ApplyEditModeToVisibleItems()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    bool needReserveCheckBoxSpace = NeedJudgeWithHotZone();
    std::list<RefPtr<FrameNode>> children;
    host->GenerateOneDepthAllFrame(children);
    for (const auto& child : children) {
        SetEditModeForListItemOrGroup(child, true, needReserveCheckBoxSpace);
    }
    ApplyEditModeToCachedItems(true);
}

void ListPattern::RemoveEditModeFromItems()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    std::list<RefPtr<FrameNode>> children;
    host->GenerateOneDepthAllFrame(children);
    for (const auto& child : children) {
        SetEditModeForListItemOrGroup(child, false, false);
    }
    ApplyEditModeToCachedItems(false);
}

void ListPattern::ApplyEditModeToCachedItems(bool enabled)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto layoutProperty = host->GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_VOID(layoutProperty);
    if (itemPosition_.empty()) {
        return;
    }
    bool needReserveCheckBoxSpace = enabled && NeedJudgeWithHotZone();
    auto cachedLines = std::max(layoutProperty->GetCachedCountWithDefault(), 0);
    bool showCached = layoutProperty->GetShowCachedItemsValue(false);
    auto cachedItems = static_cast<int64_t>(cachedLines) * std::max(lanes_, 1);

    auto startIndex = itemPosition_.begin()->first;
    auto cacheStartIndex = static_cast<int32_t>(std::max<int64_t>(startIndex - cachedItems, 0));
    for (int32_t index = startIndex - 1; index >= cacheStartIndex; --index) {
        auto childWrapper = host->GetChildByIndex(index + itemStartIndex_, !showCached);
        if (!childWrapper) {
            continue;
        }
        auto child = childWrapper->GetHostNode();
        if (child) {
            SetEditModeForListItemOrGroup(child, enabled, needReserveCheckBoxSpace);
        }
    }

    int32_t totalCount = std::max(maxListItemIndex_ + 1, 0);
    auto endIndex = itemPosition_.rbegin()->first;
    auto cacheEndIndex = static_cast<int32_t>(std::min<int64_t>(endIndex + cachedItems + 1, totalCount));
    for (int32_t index = endIndex + 1; index < cacheEndIndex; ++index) {
        auto childWrapper = host->GetChildByIndex(index + itemStartIndex_, !showCached);
        if (!childWrapper) {
            continue;
        }
        auto child = childWrapper->GetHostNode();
        if (child) {
            SetEditModeForListItemOrGroup(child, enabled, needReserveCheckBoxSpace);
        }
    }
}

RefPtr<ListChildrenMainSize> ListPattern::GetOrCreateListChildrenMainSize()
{
    if (childrenSize_) {
        return childrenSize_;
    }
    childrenSize_ = AceType::MakeRefPtr<ListChildrenMainSize>();
    auto callback = [weakPattern = WeakClaim(this)](std::tuple<int32_t, int32_t, int32_t> change, ListChangeFlag flag) {
        auto pattern = weakPattern.Upgrade();
        CHECK_NULL_VOID(pattern);
        auto context = pattern->GetContext();
        CHECK_NULL_VOID(context);
        context->AddBuildFinishCallBack([weakPattern, change, flag]() {
            auto pattern = weakPattern.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->OnChildrenSizeChanged(change, flag);
        });
        context->RequestFrame();
    };
    childrenSize_->SetOnDataChange(callback);
    UpdateChildrenMainSizeRoundingMode();
    return childrenSize_;
}

void ListPattern::UpdateChildrenMainSizeRoundingModeMultiThread()
{
    auto node = GetHost();
    CHECK_NULL_VOID(node);
    node->PostAfterAttachMainTreeTask([weak = AceType::WeakClaim(AceType::RawPtr(node))]() {
        auto node = weak.Upgrade();
        CHECK_NULL_VOID(node);
        auto pattern = node->GetPattern<ListPattern>();
        CHECK_NULL_VOID(pattern);
        CHECK_NULL_VOID(pattern->childrenSize_);
        auto pipeline = node->GetContext();
        if (pipeline && pipeline->GetPixelRoundMode() == PixelRoundMode::PIXEL_ROUND_AFTER_MEASURE) {
            pattern->childrenSize_->SetIsRoundingMode();
        }
    });
}

void ListPattern::UpdateChildrenMainSizeRoundingMode()
{
    auto node = GetHost();
    FREE_NODE_CHECK(node, UpdateChildrenMainSizeRoundingMode);
    auto pipeline = GetContext();
    if (pipeline && pipeline->GetPixelRoundMode() == PixelRoundMode::PIXEL_ROUND_AFTER_MEASURE) {
        childrenSize_->SetIsRoundingMode();
    }
}

void ListPattern::OnChildrenSizeChanged(std::tuple<int32_t, int32_t, int32_t> change, ListChangeFlag flag)
{
    if (!posMap_) {
        posMap_ = MakeRefPtr<ListPositionMap>();
    }
    posMap_->MarkDirty(flag);
    MarkDirtyNodeSelf();
}

void ListPattern::SetListChildrenMainSize(RefPtr<ListChildrenMainSize>& childrenSize)
{
    childrenSize_ = childrenSize;
    OnChildrenSizeChanged({ -1, -1, -1 }, LIST_UPDATE_CHILD_SIZE);
    auto pipeline = GetContext();
    if (pipeline && pipeline->GetPixelRoundMode() == PixelRoundMode::PIXEL_ROUND_AFTER_MEASURE) {
        childrenSize_->SetIsRoundingMode();
    }
}

void ListPattern::SetListChildrenMainSize(float defaultSize, const std::vector<float>& mainSize)
{
    childrenSize_ = AceType::MakeRefPtr<ListChildrenMainSize>(mainSize, defaultSize);
    OnChildrenSizeChanged({ -1, -1, -1 }, LIST_UPDATE_CHILD_SIZE);
    auto pipeline = GetContext();
    if (pipeline && pipeline->GetPixelRoundMode() == PixelRoundMode::PIXEL_ROUND_AFTER_MEASURE) {
        childrenSize_->SetIsRoundingMode();
    }
}

void ListPattern::ResetChildrenSize()
{
    if (childrenSize_) {
        childrenSize_ = nullptr;
        MarkDirtyNodeSelf();
        OnChildrenSizeChanged({ -1, -1, -1 }, LIST_UPDATE_CHILD_SIZE);
    }
}

void ListPattern::ReportStatisticEventScrollVisibleContentChange()
{
    if (maxListItemIndex_ < 0) {
        auto context = GetContext();
        CHECK_NULL_VOID(context);
        context->GetStatisticEventReporter()->SendEvent(StatisticEventType::SCROLL_VISIBLE_CONTENT_CHANGE);
    }
}

void ListPattern::OnScrollVisibleContentChange(const RefPtr<ListEventHub>& listEventHub, bool indexChanged)
{
    CHECK_NULL_VOID(listEventHub);
    bool startChanged = UpdateStartListItemIndex();
    bool endChanged = UpdateEndListItemIndex();
    auto onScrollVisibleContentChange = listEventHub->GetOnScrollVisibleContentChange();
    auto OnJSFrameNodeScrollVisibleContentChange = listEventHub->GetJSFrameNodeOnScrollVisibleContentChange();
    if (onScrollVisibleContentChange) {
        if (indexChanged || startChanged || endChanged) {
            ReportStatisticEventScrollVisibleContentChange();
            onScrollVisibleContentChange(startInfo_, endInfo_);
            ReportOnItemListScrollEvent("onScrollVisibleContentChange", startInfo_.index, endInfo_.index);
            groupIndexChanged_ = true;
        }
    }
    if (OnJSFrameNodeScrollVisibleContentChange) {
        if (indexChanged || startChanged || endChanged) {
            ReportStatisticEventScrollVisibleContentChange();
            OnJSFrameNodeScrollVisibleContentChange(startInfo_, endInfo_);
        }
    }
}

float ListPattern::GetScrollUpdateFriction(float overScroll)
{
    return ScrollablePattern::CalculateFriction(std::abs(overScroll) / contentMainSize_);
}

void ListPattern::NotifyDataChange(int32_t index, int32_t count)
{
    if (focusIndex_.has_value() && focusIndex_.value() >= index) {
        focusIndex_ = focusIndex_.value() + count;
        if (focusIndex_ < 0) {
            focusIndex_ = 0;
        }
    }

    if (!maintainVisibleContentPosition_ || itemPosition_.empty() || count == 0) {
        return;
    }
    if (index == 0 && count > 0 && IsBackToTopRunning()) {
        SetUseTotalOffset(false);
    }
    auto startIndex = itemPosition_.begin()->first;
    auto endIndex = itemPosition_.rbegin()->first;
    if (!CheckDataChangeOutOfStart(index, count, startIndex, endIndex)) {
        return;
    }
    count = !isStackFromEnd_ ? std::max(count, index - startIndex) : - std::max(count, endIndex - index);
    int32_t mod = 0;
    if (count < 0 && lanes_ > 1 && !(itemPosition_.begin()->second.isGroup)) {
        mod = -count % lanes_;
    }
    auto prevPosMap = std::move(itemPosition_);
    for (auto &pos : prevPosMap) {
        if (mod > 0) {
            mod--;
        } else {
            itemPosition_[pos.first + count] = pos.second;
        }
    }
    needReEstimateOffset_ = true;
}

bool ListPattern::CheckDataChangeOutOfStart(int32_t index, int32_t count, int32_t startIndex, int32_t endIndex)
{
    if (((count > 0 && index > startIndex) || (count < 0 && index >= startIndex)) && !isStackFromEnd_) {
        return false;
    }
    if (((count > 0 && index < endIndex) || (count < 0 && index <= endIndex)) && isStackFromEnd_) {
        return false;
    }
    return true;
}

void ListPattern::CreatePositionInfo(std::unique_ptr<JsonValue>& json)
{
    std::unique_ptr<JsonValue> children = JsonUtil::CreateArray(true);
    for (auto item : itemPosition_) {
        std::unique_ptr<JsonValue> child = JsonUtil::Create(true);
        child->Put("itemPosition.first", std::to_string(item.first).c_str());
        child->Put("startPos", std::to_string(item.second.startPos).c_str());
        child->Put("endPos", std::to_string(item.second.endPos).c_str());
        child->Put("isGroup", std::to_string(item.second.isGroup).c_str());
        child->Put("isLazyChild", std::to_string(item.second.isLazyChild).c_str());
        children->Put(child);
    }
    json->Put("itemPosition", children);
}

void ListPattern::DumpInfo()
{
    auto property = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_VOID(property);
    DumpLog::GetInstance().AddDesc(
        std::string("ListCacheCount: ")
        .append(std::to_string(property->GetCachedCountWithDefault())));
}

void ListPattern::DumpAdvanceInfo(std::unique_ptr<JsonValue>& json)
{
    ListPattern::DumpAdvanceInfo(json, ParamConfig());
}

void ListPattern::DumpSimplifyInfo(std::shared_ptr<JsonValue>& json)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto listLayoutProperty = host->GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_VOID(listLayoutProperty);
    auto axis = listLayoutProperty->GetListDirection().value_or(Axis::VERTICAL);
    json->Put("isScrollable",
        isScrollable_ ? (IsAtTop() ? "scrollBackward" : (IsAtBottom() ? "scrollForward" : "scrollBidirectional"))
                      : "false");
    json->Put("scrollDirection", (axis == Axis::VERTICAL) ? "vertical" : "horizontal");
}

SizeF ListPattern::GetChildrenExpandedSize()
{
    auto viewSize = GetViewSizeMinusPadding();
    auto axis = GetAxis();
    float estimatedHeight = 0.0f;
    if (childrenSize_) {
        estimatedHeight = listTotalHeight_;
    } else if (!itemPosition_.empty()) {
        auto calculate = ListHeightOffsetCalculator(itemPosition_, spaceWidth_, lanes_, axis, itemStartIndex_);
        calculate.SetPosMap(posMap_);
        calculate.GetEstimateHeightAndOffset(GetHost());
        estimatedHeight = calculate.GetEstimateHeight();
    }

    if (axis == Axis::VERTICAL) {
        return SizeF(viewSize.Width(), estimatedHeight);
    } else if (axis == Axis::HORIZONTAL) {
        return SizeF(estimatedHeight, viewSize.Height());
    }
    return SizeF();
}

bool ListPattern::LayoutItemInGroupForFocus(int32_t indexInList, int32_t nextIndexInGroup, int32_t curIndexInGroup,
    const ListItemGroupPara& listItemGroupPara, int32_t maxListItemIndex)
{
    // nextIndexInGroup = -1 indicates the current position is Header; nextIndexInGroup = maxListItemIndex indicates the
    // current position is Footer.
    // Header and Footer will always be laid out, directly return true.
    if (nextIndexInGroup == -1 || nextIndexInGroup == maxListItemIndex) {
        return true;
    }
    ScrollAlign align = ScrollAlign::AUTO;
    // The second "||" condition indicates that currently only the footer or header is displayed,
    // without displaying any ListItems.
    if ((nextIndexInGroup < curIndexInGroup && nextIndexInGroup < listItemGroupPara.displayStartIndex) ||
        (nextIndexInGroup < curIndexInGroup &&
            listItemGroupPara.displayStartIndex == listItemGroupPara.displayEndIndex)) {
        align = ScrollAlign::START;
    } else if ((nextIndexInGroup > curIndexInGroup && nextIndexInGroup > listItemGroupPara.displayEndIndex) ||
               (nextIndexInGroup > curIndexInGroup &&
                   listItemGroupPara.displayStartIndex == listItemGroupPara.displayEndIndex)) {
        align = ScrollAlign::END;
    } else {
        return true;
    }

    if (!IsLayout(indexInList, nextIndexInGroup, align)) {
        // Do the Layout for indexInList
        isLayoutListForFocus_ = true;
        targetIndex_ = indexInList;
        targetIndexInGroup_ = nextIndexInGroup;
        scrollAlign_ = align;
        auto pipeline = GetContext();
        CHECK_NULL_RETURN(pipeline, false);
        MarkDirtyNodeSelf();
        pipeline->FlushUITasks();
        return false;
    }
    return true;
}

bool ListPattern::LayoutListForFocus(int32_t nextIndex, std::optional<int32_t> indexInGroup)
{
    if (!IsLayout(nextIndex, indexInGroup, ScrollAlign::AUTO)) {
        isLayoutListForFocus_ = true;
        targetIndex_ = nextIndex;
        if (nextIndex < startIndex_) {
            scrollAlign_ = ScrollAlign::START;
        } else if (nextIndex > endIndex_) {
            scrollAlign_ = ScrollAlign::END;
        }
        if (indexInGroup) {
            targetIndexInGroup_ = indexInGroup.value();
        }
        auto pipeline = GetContext();
        CHECK_NULL_RETURN(pipeline, false);
        MarkDirtyNodeSelf();
        pipeline->FlushUITasks();
        return false;
    }

    return true;
}

bool ListPattern::IsLayout(int32_t index, std::optional<int32_t> indexInGroup, ScrollAlign align)
{
    auto pipeline = GetContext();
    CHECK_NULL_RETURN(pipeline, false);
    auto iter = itemPosition_.find(index);
    if (iter == itemPosition_.end()) {
        return false;
    }
    float targetPos = 0.0f;
    if (iter->second.isGroup) {
        if (indexInGroup.has_value()) {
            if (!GetListItemGroupAnimatePosWithIndexInGroup(
                index, indexInGroup.value(), iter->second.startPos, align, targetPos)) {
                return false;
            }
        } else {
            if (!GetListItemGroupAnimatePosWithoutIndexInGroup(
                index, iter->second.startPos, iter->second.endPos, align, targetPos)) {
                return false;
            }
        }
    }
    return true;
}

int32_t ListPattern::GetNextMoveStepForMultiLanes(
    int32_t curIndex, FocusStep focusStep, bool isVertical, int32_t& nextIndex)
{
    // Only for DetermineMultiLaneStep.
    // In mixed layout scenarios(List include ListItem and ListItemGroup), when increment nextIndex, if during the loop
    // a ListItemGroup is encountered, move to this ListItemGroup directly.

    // Check if focusStep is within a valid range.
    bool isDown = true;
    if ((isVertical && (focusStep == FocusStep::DOWN)) || (!isVertical && focusStep == FocusStep::RIGHT)) {
        isDown = true;
    } else if ((isVertical && focusStep == FocusStep::UP) || (!isVertical && focusStep == FocusStep::LEFT)) {
        isDown = false;
    } else {
        return -1;
    }

    // Determine moveStep and loop range based on focusStep.
    int32_t moveStep = isDown ? lanes_ : -lanes_;
    int32_t loopStart = isDown ? curIndex + 1 : curIndex - 1;
    int32_t loopEnd = isDown ? curIndex + lanes_ - 1 : curIndex - lanes_ + 1;
    int32_t loopStep = isDown ? 1 : -1;

    for (int32_t loopIndex = loopStart; loopStep > 0 ? loopIndex <= loopEnd : loopIndex >= loopEnd;
        loopIndex += loopStep) {
        // Check if the index exists in itemPosition_ and cachedItemPosition_.
        auto it = itemPosition_.find(loopIndex);
        auto itCache = cachedItemPosition_.find(loopIndex);
        if (it == itemPosition_.end() && itCache == cachedItemPosition_.end()) {
            LayoutListForFocus(loopIndex, std::nullopt);
            it = itemPosition_.find(loopIndex);
            itCache = cachedItemPosition_.find(loopIndex);
            if (it == itemPosition_.end() && itCache == cachedItemPosition_.end()) {
                continue;
            }
        }

        // Check if the index corresponds to a ListItemGroup.
        if ((it != itemPosition_.end() && it->second.isGroup) ||
            (itCache != cachedItemPosition_.end() && itCache->second.isGroup)) {
            nextIndex = loopIndex;
            return (focusStep == FocusStep::DOWN || focusStep == FocusStep::RIGHT) ? 1 : -1;
        }
    }
    nextIndex = curIndex + moveStep;
    return moveStep;
}

WeakPtr<FocusHub> ListPattern::GetNextFocusNodeInList(FocusStep step, const WeakPtr<FocusHub>& currentFocusNode)
{
    auto curFocus = currentFocusNode.Upgrade();
    CHECK_NULL_RETURN(curFocus, nullptr);
    auto curFrame = curFocus->GetFrameNode();
    CHECK_NULL_RETURN(curFrame, nullptr);
    auto curPattern = curFrame->GetPattern();
    CHECK_NULL_RETURN(curPattern, nullptr);
    auto curIndex = GetCurrentFocusIndex(curPattern);

    int32_t moveStep = 0;
    int32_t nextIndex = curIndex;
    auto listProperty = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(listProperty, nullptr);
    auto isVertical = listProperty->GetListDirection().value_or(Axis::VERTICAL) == Axis::VERTICAL;

    AdjustFocusStepForRtl(step, isVertical);

    if (lanes_ <= 1) {
        DetermineSingleLaneStep(step, isVertical, curIndex, moveStep, nextIndex);
    } else {
        DetermineMultiLaneStep(step, isVertical, curIndex, moveStep, nextIndex);
    }

    bool loopFlag = true;
    while (nextIndex >= 0 && nextIndex <= maxListItemIndex_) {
        if (nextIndex == curIndex) {
            return nullptr;
        }
        LayoutListForFocus(nextIndex, std::nullopt);
        auto nextFocusNode = FindChildFocusNodeByIndex(nextIndex, step, curIndex);
        auto isDefault = GetFocusWrapMode() == FocusWrapMode::DEFAULT;
        if (nextFocusNode.Upgrade()) {
            const ListItemInfo* curPos = GetPosition(curIndex);
            const ListItemInfo* nextPos = GetPosition(nextIndex);
            const bool isForward = (isVertical && step == FocusStep::RIGHT) || (!isVertical && step == FocusStep::DOWN);
            const bool isBackward = (isVertical && step == FocusStep::LEFT) || (!isVertical && step == FocusStep::UP);
            if ((isForward || isBackward) && NextPositionBlocksMove(curPos, nextPos, isVertical) && isDefault) {
                return nullptr;
            }
            return nextFocusNode;
        }
        nextIndex += moveStep;
        HandleIndexToBounds(nextIndex, loopFlag);
    }

    return nullptr;
}

bool ListPattern::IsListItemGroupByIndex(int32_t index)
{
    if (index < 0) {
        return false;
    }
    auto list = GetHost();
    CHECK_NULL_RETURN(list, false);
    auto layoutWapper = list->GetChildByIndex(static_cast<uint32_t>(index));
    CHECK_NULL_RETURN(layoutWapper, false);
    auto frameNode = layoutWapper->GetHostNode();
    CHECK_NULL_RETURN(frameNode, false);
    return frameNode && frameNode->GetTag() == V2::LIST_ITEM_GROUP_ETS_TAG;
}

FocusStep static JudgeFocusStep(
    int32_t tarMainIndex, const FocusStep& step, int32_t curFocusIndex, FocusWrapMode focusWrapMode, bool isVertical)
{
    if (isVertical && focusWrapMode == FocusWrapMode::WRAP_WITH_ARROW) {
        if (curFocusIndex < tarMainIndex && step == FocusStep::RIGHT) {
            return FocusStep::UP_END;
        } else if (curFocusIndex > tarMainIndex && step == FocusStep::LEFT) {
            return FocusStep::DOWN_END;
        }
    }
    if (!isVertical && focusWrapMode == FocusWrapMode::WRAP_WITH_ARROW) {
        if (curFocusIndex < tarMainIndex && step == FocusStep::DOWN) {
            return FocusStep::LEFT_END;
        } else if (curFocusIndex > tarMainIndex && step == FocusStep::UP) {
            return FocusStep::RIGHT_END;
        }
    }
    return step;
}

WeakPtr<FocusHub> ListPattern::FindChildFocusNodeByIndex(
    int32_t tarMainIndex, const FocusStep& step, int32_t curFocusIndex)
{
    auto focusWrapMode = GetFocusWrapMode();
    auto listProperty = GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_RETURN(listProperty, nullptr);
    auto isVertical = listProperty->GetListDirection().value_or(Axis::VERTICAL) == Axis::VERTICAL;
    // Only for GetNextFocusNodeInList.
    auto listFrame = GetHost();
    CHECK_NULL_RETURN(listFrame, nullptr);
    auto listFocus = listFrame->GetFocusHub();
    CHECK_NULL_RETURN(listFocus, nullptr);
    WeakPtr<FocusHub> target;
    listFocus->AnyChildFocusHub([&target, tarMainIndex, step, curFocusIndex, focusWrapMode, isVertical](
        const RefPtr<FocusHub>& childFocus) {
        if (!childFocus->IsFocusable()) {
            return false;
        }
        auto childFrame = childFocus->GetFrameNode();
        if (!childFrame) {
            return false;
        }
        auto childPattern = childFrame->GetPattern();
        if (!childPattern) {
            return false;
        }
        auto childItemPattern = AceType::DynamicCast<ListItemPattern>(childPattern);
        if (!childItemPattern) {
            auto childItemGroupPattern = AceType::DynamicCast<ListItemGroupPattern>(childPattern);
            CHECK_NULL_RETURN(childItemGroupPattern, false);
            if (childItemGroupPattern->GetIndexInList() == tarMainIndex) {
                auto tempStep = JudgeFocusStep(tarMainIndex, step, curFocusIndex, focusWrapMode, isVertical);
                bool isFindTailOrHead = childItemGroupPattern->FindHeadOrTailChild(childFocus, tempStep, target);
                target = isFindTailOrHead ? target : childFocus;
                return true;
            }
            return false;
        }
        auto curIndex = childItemPattern->GetIndexInList();
        if (curIndex == tarMainIndex) {
            auto isFindTailOrHead = childItemPattern->FindHeadOrTailChild(childFocus, step, target);
            target = !isFindTailOrHead ? childFocus : target;
            return true;
        }
        return false;
    });
    return target;
}

bool ListPattern::IsForwardStep(FocusStep step, bool isVertical, bool isDefault)
{
    if (step == FocusStep::TAB) {
        return true;
    }
    if (isVertical) {
        if ((step == FocusStep::DOWN) || (step == FocusStep::RIGHT && !isDefault)) {
            return true;
        }
    } else {
        if ((step == FocusStep::RIGHT) || (step == FocusStep::DOWN && !isDefault)) {
            return true;
        }
    }
    return false;
}

bool ListPattern::IsBackwardStep(FocusStep step, bool isVertical, bool isDefault)
{
    if (step == FocusStep::SHIFT_TAB) {
        return true;
    }
    if (isVertical) {
        if ((step == FocusStep::UP) || (step == FocusStep::LEFT && !isDefault)) {
            return true;
        }
    } else {
        if ((step == FocusStep::LEFT) || (step == FocusStep::UP && !isDefault)) {
            return true;
        }
    }
    return false;
}

void ListPattern::DetermineSingleLaneStep(
    FocusStep step, bool isVertical, int32_t curIndex, int32_t& moveStep, int32_t& nextIndex)
{
    // Only for GetNextFocusNodeInList
    auto isDefault = GetFocusWrapMode() == FocusWrapMode::DEFAULT;
    if (step == FocusStep::UP_END || step == FocusStep::LEFT_END) {
        moveStep = 1;
        nextIndex = 0;
        // Clear focus retention flag when HOME/END is pressed
        focusIndex_.reset();
    } else if (step == FocusStep::DOWN_END || step == FocusStep::RIGHT_END) {
        moveStep = -1;
        nextIndex = maxListItemIndex_;
    } else if (IsForwardStep(step, isVertical, isDefault)) {
        moveStep = 1;
        nextIndex = curIndex + moveStep;
    } else if (IsBackwardStep(step, isVertical, isDefault)) {
        moveStep = -1;
        nextIndex = curIndex + moveStep;
    }
}

void ListPattern::DetermineMultiLaneStep(
    FocusStep step, bool isVertical, int32_t curIndex, int32_t& moveStep, int32_t& nextIndex)
{
    // Only for GetNextFocusNodeInList.
    if ((step == FocusStep::UP_END) || (step == FocusStep::LEFT_END)) {
        moveStep = 1;
        nextIndex = 0;
        // Clear focus retention flag when HOME/END is pressed
        focusIndex_.reset();
    } else if ((step == FocusStep::DOWN_END) || (step == FocusStep::RIGHT_END)) {
        moveStep = -1;
        nextIndex = maxListItemIndex_;
    } else if ((isVertical && (step == FocusStep::DOWN)) || (!isVertical && step == FocusStep::RIGHT)) {
        if (IsListItemGroupByIndex(curIndex)) {
            // If the current item is a ListItemGroupPattern, the moveStep must be 1.
            moveStep = 1;
            nextIndex = nextIndex + moveStep;
        } else {
            // If the current item is a ListItem, the moveStep needs to be determined.
            // In the next step, sequentially check up to lanes-1. If a ListItemGroup is encountered, move only one
            // step. Otherwise, proceed according to the lanes.
            moveStep = GetNextMoveStepForMultiLanes(curIndex, step, isVertical, nextIndex);
        }
        nextIndex = AdjustNextIndexForEdgeRow(nextIndex, moveStep, curIndex);
    } else if ((isVertical && step == FocusStep::UP) || (!isVertical && step == FocusStep::LEFT)) {
        if (IsListItemGroupByIndex(curIndex)) {
            // If the current item is a ListItemGroupPattern, the moveStep must be 1.
            moveStep = -1;
            nextIndex = curIndex + moveStep;
        } else {
            moveStep = GetNextMoveStepForMultiLanes(curIndex, step, isVertical, nextIndex);
        }
    } else if ((isVertical && (step == FocusStep::RIGHT)) || (!isVertical && step == FocusStep::DOWN)) {
        moveStep = 1;
        nextIndex = GetCrossAxisNextIndex(curIndex, isVertical, moveStep, step);
    } else if ((isVertical && step == FocusStep::LEFT) || (!isVertical && step == FocusStep::UP)) {
        moveStep = -1;
        nextIndex = GetCrossAxisNextIndex(curIndex, isVertical, moveStep, step);
    } else if (step == FocusStep::TAB) {
        moveStep = 1;
        nextIndex = curIndex + 1;
    } else if (step == FocusStep::SHIFT_TAB) {
        moveStep = -1;
        nextIndex = curIndex - 1;
    }
}

int32_t ListPattern::GetCurrentFocusIndex(const RefPtr<Pattern>& curPattern)
{
    auto curItemPattern = AceType::DynamicCast<ListItemPattern>(curPattern);
    if (!curItemPattern) {
        auto curItemGroupPattern = AceType::DynamicCast<ListItemGroupPattern>(curPattern);
        CHECK_NULL_RETURN(curItemGroupPattern, -1);
        return curItemGroupPattern->GetIndexInList();
    }
    return curItemPattern->GetIndexInList();
}

void ListPattern::AdjustFocusStepForRtl(FocusStep& step, bool isVertical)
{
    auto listLayoutProperty = GetLayoutProperty<ListLayoutProperty>();
    bool isRtl = false;
    if (listLayoutProperty) {
        isRtl = TextDirection::RTL == listLayoutProperty->GetNonAutoLayoutDirection();
    }

    // FocusStep LEFT/RIGH reverse flag
    bool reverseHorizontal = false;
    // FocusStep UP/DOWN reverse flag
    bool reverseVertical = false;

    if ((!isRtl && !isVertical && isStackFromEnd_)) {
        reverseVertical = true;
    } else if ((!isRtl && isVertical && isStackFromEnd_) || (isRtl && !isStackFromEnd_)) {
        reverseHorizontal = true;
    } else if (isRtl && !isVertical && isStackFromEnd_) {
        reverseHorizontal = true;
        reverseVertical = true;
    }

    if (reverseHorizontal) {
        if (step == FocusStep::LEFT) {
            step = FocusStep::RIGHT;
        } else if (step == FocusStep::RIGHT) {
            step = FocusStep::LEFT;
        }
    }

    if (reverseVertical) {
        if (step == FocusStep::UP) {
            step = FocusStep::DOWN;
        } else if (step == FocusStep::DOWN) {
            step = FocusStep::UP;
        }
    }
}

bool ListPattern::IsListItem(const WeakPtr<FocusHub>& focusNode)
{
    // Determine if it is a list item.
    auto focusHub = focusNode.Upgrade();
    CHECK_NULL_RETURN(focusHub, false);
    auto frameNode = focusHub->GetFrameNode();
    return frameNode &&
           (frameNode->GetTag() == V2::LIST_ITEM_ETS_TAG || frameNode->GetTag() == V2::ARC_LIST_ITEM_ETS_TAG);
}

void ListPattern::AdjustScrollPosition(int32_t nextIndex, int32_t curIndex)
{
    // Only for GetNextFocusNodeInList
    // Adjust the scroll position.
    if (nextIndex < startIndex_) {
        ScrollToIndex(nextIndex, false, ScrollAlign::START);
    } else if (nextIndex > endIndex_) {
        ScrollToIndex(nextIndex, false, ScrollAlign::END);
    } else {
        HandleDisplayedChildFocus(nextIndex, curIndex);
    }
}

void ListPattern::HandleIndexToBounds(int32_t& nextIndex, bool& loopFlag)
{
    // Only for GetNextFocusNodeInList.
    // Handle boundary conditions.
    if ((nextIndex < 0 || nextIndex > maxListItemIndex_) && loopFlag) {
        loopFlag = false; // Single loop protection.
        nextIndex = (nextIndex < 0) ? 0 : maxListItemIndex_;
    }
}

int32_t ListPattern::GetCrossAxisNextIndex(int32_t curIndex, bool isVertical, int32_t moveStep, FocusStep step)
{
    // Only for DetermineMultiLaneStep
    auto focusWrapMode = GetFocusWrapMode();
    int32_t nextIndex = curIndex + moveStep;
    const bool isForward = (isVertical && step == FocusStep::RIGHT) || (!isVertical && step == FocusStep::DOWN);
    const bool isBackward = (isVertical && step == FocusStep::LEFT) || (!isVertical && step == FocusStep::UP);

    if (focusWrapMode == FocusWrapMode::WRAP_WITH_ARROW) {
        return nextIndex;
    }

    if (!isForward && !isBackward) {
        return nextIndex;
    }

    const bool isGroup = IsListItemGroupByIndex(curIndex);
    if (isGroup) {
        // Currently at a group or the last column, do not move.
        return curIndex;
    }

    // Check if the next position is a group or in the same column.
    const ListItemInfo* curPos = GetPosition(curIndex);
    const ListItemInfo* nextPos = GetPosition(nextIndex);
    if (NextPositionBlocksMove(curPos, nextPos, isVertical)) {
        return curIndex;
    }
    return nextIndex;
}

const ListItemInfo* ListPattern::GetPosition(int32_t index) const
{
    // Only for GetCrossAxisNextIndex
    auto it = itemPosition_.find(index);
    if (it != itemPosition_.end()) {
        return &it->second;
    }
    auto cachedIt = cachedItemPosition_.find(index);
    return (cachedIt != cachedItemPosition_.end()) ? &cachedIt->second : nullptr;
}

bool ListPattern::NextPositionBlocksMove(const ListItemInfo* curPos, const ListItemInfo* nextPos, bool isVertical) const
{
    // Only for GetCrossAxisNextIndex, determine if the next position blocks movement.

    if (!nextPos) {
        // No position information, allow movement (or handle externally).
        return false;
    }
    if (nextPos->isGroup) {
        // The next position is a group, block the movement.
        return true;
    }

    // Check if the current and next positions are in the same column.
    // If the endPos and startPos of two items are the same, it indicates they are in the same row or column, allowing
    // focus movement; otherwise, it is considered to have reached the first column (row) or the last column (row),
    // disallowing focus movement.
    return curPos && (!NearEqual(curPos->endPos, nextPos->endPos) && !NearEqual(curPos->startPos, nextPos->startPos));
}

int32_t ListPattern::AdjustNextIndexForEdgeRow(int32_t nextIndex, int32_t moveStep, int32_t curIndex)
{
    // Only for DetermineMultiLaneStep
    if (nextIndex >= maxListItemIndex_ && moveStep == lanes_) {
        auto row = maxListItemIndex_ / lanes_;
        auto curRow = curIndex / lanes_;
        if (curRow == row - 1) {
            return maxListItemIndex_;
        }
    }
    return nextIndex;
}

ScopeFocusAlgorithm ListPattern::GetScopeFocusAlgorithm()
{
    auto property = GetLayoutProperty<ListLayoutProperty>();
    if (!property) {
        return {};
    }
    return ScopeFocusAlgorithm(property->GetListDirection().value_or(Axis::VERTICAL) == Axis::VERTICAL, true,
        ScopeType::OTHERS,
        [wp = WeakClaim(this)](
            FocusStep step, const WeakPtr<FocusHub>& currFocusNode, WeakPtr<FocusHub>& nextFocusNode) -> bool {
            auto list = wp.Upgrade();
            if (list) {
                nextFocusNode = list->GetNextFocusNodeInList(step, currFocusNode);
            }
            return nextFocusNode.Upgrade() != currFocusNode.Upgrade();
        });
}

void ListPattern::UpdateDefaultColor()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto pipeline = host->GetContextWithCheck();
    CHECK_NULL_VOID(pipeline);
    auto theme = pipeline->GetTheme<ListTheme>();
    CHECK_NULL_VOID(theme);
    auto listLayoutProperty = host->GetLayoutProperty<ListLayoutProperty>();
    CHECK_NULL_VOID(listLayoutProperty);
    if (listLayoutProperty->GetDivider()->color != Color::TRANSPARENT &&
        (!listLayoutProperty->HasDividerColorSetByUser() ||
            !listLayoutProperty->GetDividerColorSetByUserValue(false))) {
        V2::ItemDivider divider = listLayoutProperty->GetDivider().value_or(V2::ItemDivider());
        divider.color = theme->GetDividerColor();
        listLayoutProperty->UpdateDivider(divider);
    }
}

void ListPattern::OnColorModeChange(uint32_t colorMode)
{
    Pattern::OnColorModeChange(colorMode);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    CHECK_NULL_VOID(SystemProperties::ConfigChangePerform());
    UpdateDefaultColor();
    auto paintProperty = GetPaintProperty<ScrollablePaintProperty>();
    CHECK_NULL_VOID(paintProperty);
    if (paintProperty->GetScrollBarProperty()) {
        SetScrollBar(paintProperty->GetScrollBarProperty());
    }
    host->MarkDirtyNode(PROPERTY_UPDATE_NORMAL);
}

void ListPattern::OnMidIndexChanged()
{
#ifdef SUPPORT_DIGITAL_CROWN
    if (!GetCrownEventDragging()) {
        return;
    }
    VibratorUtils::StartVibraFeedback(HAPTIC_STRENGTH1);
#endif
}

void ListPattern::SetFocusWrapMode(FocusWrapMode focusWrapMode)
{
    if (focusWrapMode != FocusWrapMode::DEFAULT && focusWrapMode != FocusWrapMode::WRAP_WITH_ARROW) {
        focusWrapMode_ = FocusWrapMode::DEFAULT;
    } else {
        focusWrapMode_ = focusWrapMode;
    }
}

FocusWrapMode ListPattern::GetFocusWrapMode() const
{
    return focusWrapMode_;
}

bool ListPattern::ScrollToLastFocusIndex(const KeyEvent& event)
{
    auto pipeline = GetContext();
    CHECK_NULL_RETURN(pipeline, false);
    CHECK_NULL_RETURN(pipeline->GetIsFocusActive(), false);
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    auto focusHub = host->GetFocusHub();
    CHECK_NULL_RETURN(focusHub, false);
    CHECK_NULL_RETURN(focusHub->IsCurrentFocus(), false);
    CHECK_NULL_RETURN(focusIndex_, false);
    auto focusIndex = focusIndex_.value();
    auto focusGroupIndex = focusGroupIndex_.value_or(-1);
    keyEvent_ = event;
    if (!IsInViewport(focusIndex) || !GetIsInViewInGroup(focusIndex, focusGroupIndex)) {
        StopAnimate();
        return UpdateStartIndex(focusIndex, focusGroupIndex);
    }
    return false;
}

bool ListPattern::IsInViewport(int32_t index) const
{
    return index >= startIndex_ && index <= endIndex_;
}

bool ListPattern::CheckValidInList(int32_t index)
{
    return index >= 0 && index <= maxListItemIndex_;
}

void ListPattern::AdjustFocusGroupIndex(int32_t index, int32_t& indexInGroup)
{
    if (!CheckValidInList(index) || indexInGroup < 0) {
        return;
    }

    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto child = host->GetOrCreateChildByIndex(index);
    CHECK_NULL_VOID(child);
    auto childNode = child->GetHostNode();
    CHECK_NULL_VOID(childNode);
    auto itemInGroup = AceType::DynamicCast<ListItemGroupPattern>(childNode->GetPattern());
    CHECK_NULL_VOID(itemInGroup);

    auto totalCount = child->GetTotalChildCount();
    auto footerCount = itemInGroup->GetFooter() ? 1 : 0;
    auto headerCount = itemInGroup->GetHeader() ? 1 : 0;
    if (indexInGroup >= totalCount - footerCount - headerCount) {
        indexInGroup = totalCount - 1;
    }
    if (indexInGroup < 0) {
        indexInGroup = 0;
    }
    focusGroupIndex_ = indexInGroup;
}

bool ListPattern::UpdateStartIndex(int32_t index, int32_t indexInGroup)
{
    if (!CheckValidInList(index)) {
        return false;
    }
    jumpIndex_ = index;

    if (focusGroupIndex_.has_value() && indexInGroup >= 0) {
        jumpIndexInGroup_ = indexInGroup;
    }

    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
    SetScrollSource(SCROLL_FROM_FOCUS_JUMP);
    SetAccessibilityScrollSource(AccessibilityScrollSource::FOCUS);

    auto pipeline = host->GetContext();
    CHECK_NULL_RETURN(pipeline, false);
    pipeline->FlushUITasks();
    const bool canRecordRecovery = CanRecordFocusRecovery(*host, index, indexInGroup);
    const bool handled = RestoreItemFocusAfterLayout(host, index, indexInGroup);
    if (canRecordRecovery && GetFocusScrollConfig()) {
        if (auto manager = pipeline->GetFocusManager()) {
            manager->RecordFocusScrollRecovery(host);
            TraceFocusScrollRecovery(host, index, indexInGroup);
        }
    }
    return handled;
}

bool ListPattern::CanRecordFocusRecovery(FrameNode& host, int32_t index, int32_t indexInGroup)
{
    if (!GetFocusScrollConfig() || host.GetTag() != V2::LIST_ETS_TAG) {
        return false;
    }
    const auto axis = GetAxis();
    if ((axis != Axis::VERTICAL && axis != Axis::HORIZONTAL) || jumpIndex_ || !IsInViewport(index) ||
        !itemPosition_.count(index)) {
        return false;
    }
    if (axis != Axis::HORIZONTAL || indexInGroup < 0) {
        return GetIsInViewInGroup(index, indexInGroup);
    }
    // An empty Group and one displaying only item 0 both report [0, 0]. Use the laid-out items
    // instead of comparing a horizontal footer's width with the Group's height.
    auto wrapper = host.GetChildByIndex(index + itemStartIndex_);
    auto groupNode = wrapper ? wrapper->GetHostNode() : nullptr;
    auto group = groupNode ? groupNode->GetPattern<ListItemGroupPattern>() : nullptr;
    return group && group->GetItemPosition().count(indexInGroup) != 0;
}

bool ListPattern::RestoreItemFocusAfterLayout(
    const RefPtr<FrameNode>& host, int32_t index, int32_t indexInGroup)
{
    RequestFocusForItem(index, focusGroupIndex_.has_value() && indexInGroup >= 0 ? indexInGroup : -1);
    if (!focusIndex_.has_value() || focusIndex_.value() < 0) {
        return false;
    }
    auto child = host->GetChildByIndex(static_cast<uint32_t>(focusIndex_.value() + itemStartIndex_));
    if (child && focusGroupIndex_.has_value()) {
        auto childNode = child->GetHostNode();
        CHECK_NULL_RETURN(childNode, false);
        auto itemInGroup = AceType::DynamicCast<ListItemGroupPattern>(childNode->GetPattern());
        CHECK_NULL_RETURN(itemInGroup, false);
        auto itemInGroupFocusHub = childNode->GetFocusHub();
        CHECK_NULL_RETURN(itemInGroupFocusHub, false);
        return itemInGroupFocusHub->GetNextFocusByStep(keyEvent_);
    }
    return false;
}

void ListPattern::ProcessFocusEvent(bool indexChanged)
{
    if (indexChanged && focusIndex_.has_value()) {
        FireFocus();
    }
}

void ListPattern::HandleFocusParentCheck(const RefPtr<FocusHub>& childFocusHub, const RefPtr<FocusHub>& focusHub)
{
    CHECK_NULL_VOID(focusHub);
    CHECK_NULL_VOID(childFocusHub);
    auto child = childFocusHub->GetFrameNode();
    CHECK_NULL_VOID(child);
    auto childNode = child->GetHostNode();
    CHECK_NULL_VOID(childNode);
    auto parentNode = childNode->GetParent();
    while (parentNode && !AceType::InstanceOf<FrameNode>(parentNode)) {
        if (AceType::InstanceOf<LazyForEachNode>(parentNode) ||
            AceType::InstanceOf<RepeatVirtualScroll2Node>(parentNode) ||
            AceType::InstanceOf<RepeatVirtualScrollNode>(parentNode)) {
            focusHub->LostChildFocusToSelf();
            return;
        }
        parentNode = parentNode->GetParent();
    }
}

void ListPattern::FireFocus()
{
    CHECK_NULL_VOID(focusIndex_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto focusHub = host->GetFocusHub();
    CHECK_NULL_VOID(focusHub);
    CHECK_NULL_VOID(focusHub->IsCurrentFocus());

    auto childFocusHub = focusHub->GetLastWeakFocusNode().Upgrade();
    if (childFocusHub && childFocusHub->IsCurrentFocus()) {
        // If the focus is on the group's header or footer, clear the focus retention state.
        // Otherwise, after user scrolling, the focus will return to the previously retained list item.
        if (CheckFocusOnHeaderOrFooter(childFocusHub)) {
            focusIndex_.reset();
            focusGroupIndex_.reset();
            return;
        }
    }

    if (IsInViewport(focusIndex_.value())) {
        if (focusGroupIndex_.has_value()) {
            auto groupWrapper = host->GetChildByIndex(focusIndex_.value() + itemStartIndex_);
            CHECK_NULL_VOID(groupWrapper);
            auto groupNode = groupWrapper->GetHostNode();
            CHECK_NULL_VOID(groupNode);
            auto groupPattern = groupNode->GetPattern<ListItemGroupPattern>();
            CHECK_NULL_VOID(groupPattern);
            FireFocusInListItemGroup(focusIndex_.value());
            return;
        }
        auto child = host->GetChildByIndex(focusIndex_.value() + itemStartIndex_);
        CHECK_NULL_VOID(child);
        auto childNode = child->GetHostNode();
        CHECK_NULL_VOID(childNode);
        auto childFocusHub = childNode->GetFocusHub();
        CHECK_NULL_VOID(childFocusHub);
        if (!childFocusHub->IsCurrentFocus()) {
            ResetFocusIndex();
            focusHub->SetFocusDependence(FocusDependence::AUTO);
            childFocusHub->RequestFocusImmediately(FocusReason::FOCUS_TRAVEL);
        }
    } else {
        auto childFocusHub = focusHub->GetLastWeakFocusNode().Upgrade();
        CHECK_NULL_VOID(childFocusHub);
        if (childFocusHub->IsCurrentFocus()) {
            HandleFocusParentCheck(childFocusHub, focusHub);
        }
    }
}

bool ListPattern::CheckFocusOnHeaderOrFooter(const RefPtr<FocusHub>& childFocusHub)
{
    CHECK_NULL_RETURN(childFocusHub, false);
    auto groupNode = childFocusHub->GetFrameNode();
    CHECK_NULL_RETURN(groupNode, false);
    auto groupPattern = groupNode->GetPattern<ListItemGroupPattern>();
    CHECK_NULL_RETURN(groupPattern, false);

    auto focus = childFocusHub->GetLastWeakFocusNode().Upgrade();
    CHECK_NULL_RETURN(focus, false);

    auto curFrame = focus->GetFrameNode();
    CHECK_NULL_RETURN(curFrame, false);
    auto curPattern = curFrame->GetPattern();
    CHECK_NULL_RETURN(curPattern, false);
    auto curItemPattern = AceType::DynamicCast<ListItemPattern>(curPattern);
    CHECK_NULL_RETURN(curFrame, false);

    if (groupPattern->GetHeaderNode() == curFrame || groupPattern->GetFooterNode() == curFrame) {
        return true;
    }
    return false;
}

RefPtr<FocusHub> ListPattern::GetChildFocusHubInGroup(int32_t indexInList, int32_t indexInListItemGroup) const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, nullptr);
    auto groupWrapper = host->GetChildByIndex(indexInList);
    CHECK_NULL_RETURN(groupWrapper, nullptr);
    auto groupNode = groupWrapper->GetHostNode();
    CHECK_NULL_RETURN(groupNode, nullptr);
    auto groupPattern = groupNode->GetPattern<ListItemGroupPattern>();
    CHECK_NULL_RETURN(groupPattern, nullptr);
    auto itemWrapper = groupNode->GetOrCreateChildByIndex(indexInListItemGroup + groupPattern->GetItemStartIndex());
    CHECK_NULL_RETURN(itemWrapper, nullptr);
    auto itemNode = itemWrapper->GetHostNode();
    CHECK_NULL_RETURN(itemNode, nullptr);
    return itemNode->GetFocusHub();
}

void ListPattern::FireFocusInListItemGroup(int32_t groupIndexInList)
{
    CHECK_NULL_VOID(focusIndex_);
    CHECK_NULL_VOID(focusGroupIndex_);
    if (groupIndexInList != focusIndex_.value()) {
        return;
    }

    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto focusHub = host->GetFocusHub();
    CHECK_NULL_VOID(focusHub);
    CHECK_NULL_VOID(focusHub->IsCurrentFocus());
    CHECK_NULL_VOID(focusGroupIndex_);
    if (GetIsInViewInGroup(focusIndex_.value(), focusGroupIndex_.value())) {
        auto childFocusHub = GetChildFocusHubInGroup(focusIndex_.value(), focusGroupIndex_.value());
        CHECK_NULL_VOID(childFocusHub);
        if (!childFocusHub->IsCurrentFocus()) {
            ResetFocusIndex();
            ResetGroupFocusIndex();
            ResetGroupIndexChanged();
            focusHub->SetFocusDependence(FocusDependence::AUTO);
            childFocusHub->RequestFocusImmediately(FocusReason::FOCUS_TRAVEL);
        }
    } else {
        auto childFocusHub = focusHub->GetLastWeakFocusNode().Upgrade();
        CHECK_NULL_VOID(childFocusHub);
        if (childFocusHub->IsCurrentFocus()) {
            focusHub->LostChildFocusToSelf();
        }
    }
}

bool ListPattern::GetIsInViewInGroup(int32_t groupIndex, int32_t index)
{
    auto result = true;
    if (index < 0) {
        return result;
    }
    auto host = GetHost();
    CHECK_NULL_RETURN(host, true);
    auto startWrapper = host->GetChildByIndex(groupIndex);
    bool startIsGroup = startWrapper && startWrapper->GetHostTag() == V2::LIST_ITEM_GROUP_ETS_TAG;
    if (startIsGroup) {
        auto groupNode = startWrapper->GetHostNode();
        CHECK_NULL_RETURN(groupNode, true);
        auto groupPattern = groupNode->GetPattern<ListItemGroupPattern>();
        CHECK_NULL_RETURN(groupPattern, true);
        result = groupPattern->IsInViewport(index);
    }
    return result;
}

void ListPattern::RequestFocusForItem(int32_t focusIndex, int32_t focusGroupIndex)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto child = host->GetChildByIndex(focusIndex);
    CHECK_NULL_VOID(child);
    auto childNode = child->GetHostNode();
    CHECK_NULL_VOID(childNode);
    if (focusGroupIndex >= 0) {
        auto itemInGroupFocusHub = GetChildFocusHubInGroup(focusIndex, focusGroupIndex);
        CHECK_NULL_VOID(itemInGroupFocusHub);
        if (!itemInGroupFocusHub->IsCurrentFocus() && itemInGroupFocusHub->IsFocusable()) {
            itemInGroupFocusHub->SetFocusDependence(FocusDependence::AUTO);
            itemInGroupFocusHub->RequestFocusImmediately();
        }
    } else {
        auto childFocusHub = childNode->GetFocusHub();
        CHECK_NULL_VOID(childFocusHub);
        if (!childFocusHub->IsCurrentFocus() && childFocusHub->IsFocusable()) {
            childFocusHub->SetFocusDependence(FocusDependence::AUTO);
            childFocusHub->RequestFocusImmediately();
        }
    }
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
}

int32_t ListPattern::GetFocusNodeIndex(const RefPtr<FocusHub>& focusNode)
{
    auto tarFrame = focusNode->GetFrameNode();
    CHECK_NULL_RETURN(tarFrame, -1);
    auto tarPattern = tarFrame->GetPattern();
    CHECK_NULL_RETURN(tarPattern, -1);
    auto tarItemPattern = AceType::DynamicCast<ListItemPattern>(tarPattern);
    if (!tarItemPattern) {
        auto tarGroupPattern = AceType::DynamicCast<ListItemGroupPattern>(tarPattern);
        CHECK_NULL_RETURN(tarGroupPattern, -1);
        return tarGroupPattern->GetIndexInList();
    }
    return tarItemPattern->GetIndexInList();
}

void ListPattern::ScrollToFocusNodeIndex(int32_t index)
{
    int32_t indexInGroup = -1;
    if (focusIndex_.has_value()) {
        index = focusIndex_.value();
        indexInGroup = focusGroupIndex_.value_or(-1);
    }

    bool canRecordRecovery = false;
    StopAnimate();
    if (!IsInViewport(index) || !GetIsInViewInGroup(index, indexInGroup)) {
        auto host = GetHost();
        CHECK_NULL_VOID(host);

        // If the group that needs to maintain focus is not mounted when DataChangeNotify occurs,
        // focusGroupIndex_ will not be updated. If the focus is on the last item of this group,
        // and that item is deleted, focusGroupIndex_ should be set to the new last item after deletion.
        AdjustFocusGroupIndex(index, indexInGroup);
        jumpIndex_ = index;
        if (indexInGroup >= 0) {
            jumpIndexInGroup_ = indexInGroup;
        }

        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
        SetScrollSource(SCROLL_FROM_FOCUS_JUMP);
        SetAccessibilityScrollSource(AccessibilityScrollSource::FOCUS);
        auto pipeline = host->GetContext();
        if (pipeline) {
            pipeline->FlushUITasks();
            canRecordRecovery = CanRecordFocusRecovery(*host, index, indexInGroup);
        }
    }
    RequestFocusForItem(index, indexInGroup);
    if (!canRecordRecovery || !GetFocusScrollConfig()) {
        return;
    }
    auto pipeline = GetContext();
    CHECK_NULL_VOID(pipeline);
    auto manager = pipeline->GetFocusManager();
    CHECK_NULL_VOID(manager);
    auto host = GetHost();
    manager->RecordFocusScrollRecovery(host);
    TraceFocusScrollRecovery(host, index, indexInGroup);
}

void ListPattern::UpdateGroupFocusIndexForDataChange(int32_t groupIndexInList, int32_t indexInGroup, int32_t count)
{
    if (focusIndex_.has_value() && focusIndex_.value() == groupIndexInList && focusGroupIndex_.has_value() &&
        focusGroupIndex_ >= indexInGroup) {
        focusGroupIndex_ = focusGroupIndex_.value() + count;
        if (focusGroupIndex_ < 0) {
            focusGroupIndex_ = 0;
        }
    }
}

void ListPattern::ResetForExtScroll()
{
    currentDelta_ = 0;
}

void ListPattern::ReportOnItemListEvent(const std::string& event)
{
#ifndef CROSS_PLATFORM
    if (!UiSessionManager::GetInstance()->GetComponentChangeEventRegistered()) {
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto nodeId = host->GetId();

    auto params = JsonUtil::Create();
    CHECK_NULL_VOID(params);
    auto listEvent = std::string("List.") + event;
    params->Put("name", listEvent.c_str());
    params->Put("nodeId", nodeId);

    auto result = JsonUtil::Create();
    CHECK_NULL_VOID(result);
    result->Put("result", params);
    UiSessionManager::GetInstance()->ReportComponentChangeEvent("result", result->ToString(),
        ComponentEventType::COMPONENT_EVENT_SCROLL);
#endif
}

void ListPattern::ReportOnItemListScrollEvent(const std::string& event, int32_t startindex, int32_t endindex)
{
#ifndef CROSS_PLATFORM
    if (!UiSessionManager::GetInstance()->GetComponentChangeEventRegistered()) {
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    std::string value = std::string("List.") + event;

    auto params = JsonUtil::Create();
    CHECK_NULL_VOID(params);
    params->Put("StartX", startindex);
    params->Put("StartY", endindex);

    auto eventData = JsonUtil::Create();
    CHECK_NULL_VOID(eventData);
    eventData->Put("name", value.c_str());
    eventData->Put("params", params);

    auto json = JsonUtil::Create();
    CHECK_NULL_VOID(json);
    json->Put("nodeId", host->GetId());
    json->Put("event", eventData);

    auto result = JsonUtil::Create();
    CHECK_NULL_VOID(result);
    result->Put("result", json);

    UiSessionManager::GetInstance()->ReportComponentChangeEvent("result", result->ToString(),
        ComponentEventType::COMPONENT_EVENT_SCROLL);
#endif
}

CommandResult ListPattern::OnInjectionEventWithResult(const std::string& command)
{
    return OnInjectionEventByRatioWithResult(command);
}

int32_t ListPattern::OnInjectionEvent(const std::string& command)
{
    return OnInjectionEventByRatio(command);
}

void ListPattern::PostAsyncLoadTask()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContext();
    CHECK_NULL_VOID(context);
    context->AddAsyncLoadTask([weak = AceType::WeakClaim(this)]() {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        if (pattern->prevMeasureBreak_) {
            pattern->MarkDirtyNodeSelf();
        }
    });
}

void ListPattern::PostponedTaskForIgnore(LayoutSafeAreaBundleType type)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    if (type != LayoutSafeAreaBundleType::CONTENT_CLIP_SAFE_AREA) {
        host->PostponedTaskForIgnoreDefault();
        return;
    }
    const auto safeAreaPad = host->GetAccumulatedSafeAreaExpand(true,
        { .type = NG::LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = NG::LAYOUT_SAFE_AREA_EDGE_ALL },
        IgnoreStrategy::AXIS_INSENSITIVE);
    if (safeAreaPad_.has_value() && safeAreaPad_ == safeAreaPad) {
        return;
    }
    safeAreaPad_ = safeAreaPad;
    if (!prevMeasureBreak_) {
        const auto& layoutProperty = host->GetLayoutProperty();
        CHECK_NULL_VOID(layoutProperty);
        // Mark container dirty to prevent skipMeasure or skipLayout.
        layoutProperty->UpdatePropertyChangeFlag(PROPERTY_UPDATE_MEASURE);
        host->SetLayoutDirtyMarked(true);
        host->CreateLayoutTask(true, LayoutType::NONE);
    }
}
} // namespace OHOS::Ace::NG
