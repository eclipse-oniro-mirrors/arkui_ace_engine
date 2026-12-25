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

#include "core/components_ng/manager/handedness/handedness_manager.h"

#ifdef MSDP_MOTION_EXISTS
#include "motion_client.h"
#include "motion_agent_type.h"
#include "motion_callback_stub.h"
#endif

#include "base/log/log.h"
#include "core/common/container.h"
#include "core/common/container_consts.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/handedness/handedness_config.h"
#include "core/components_ng/pattern/menu/menu_tag_constants.h"
#include "core/pipeline/base/element_register.h"
#include "core/pipeline_ng/pipeline_context.h"

#ifdef MSDP_MOTION_EXISTS
namespace OHOS::Ace::NG {
class HandednessMotionCallback : public Msdp::MotionCallbackStub {
public:
    HandednessMotionCallback() = default;
    ~HandednessMotionCallback() override = default;
    void OnMotionChanged(const Msdp::MotionEvent& event) override {}
};
} // namespace OHOS::Ace::NG
#endif

namespace OHOS::Ace::NG {

HandednessManager::HandednessManager(const WeakPtr<PipelineContext>& context) : context_(context) {}

void HandednessManager::SetOperatingHand(int32_t operatingHand)
{
    operatingHand_ = operatingHand;
}

void HandednessManager::SetLastFocusNodeId(int32_t nodeId, const OffsetF& touchPointDisplay)
{
    lastFocusNodeId_ = nodeId;
    // O(1) DOWN path: record the physical touch point instead of walking the ancestor chain
    // (GetTransformRectRelativeToWindow is O(depth) with a matrix transform per level) to
    // compute the component center. Live geometry is still computed lazily at query time
    // (popup layout, low frequency); this snapshot is only the fallback used when the touched
    // node has been destroyed or is no longer trustworthy by then.
    CaptureTouchPointSnapshot(nodeId, touchPointDisplay);
    if (touchAnchorNodeId_ >= 0) {
        auto node = DynamicCast<FrameNode>(ElementRegister::GetInstance()->GetNodeById(nodeId));
        if (node && node->GetInstanceId() >= MIN_SUBCONTAINER_ID) {
            CaptureOverlayBoundTargetId(node);
        }
    }
}

void HandednessManager::SetResponseNodeId(int32_t nodeId, const OffsetF& touchPointDisplay)
{
    if (nodeId < 0) {
        return;
    }
    // One touch sequence (DOWN..UP) can make several recognizers win: the clicked / swiped
    // component first, then its ancestors' pan / swipe recognizers (e.g. a scroll container's
    // fling accepts on UP at the swipe's end point). Only the first winner of the sequence is
    // the component the user actually interacted with; ignore the rest until the next DOWN
    // resets the flag via ResetResponseSequence.
    if (responseSequenceRecorded_) {
        return;
    }
    auto frameNode = DynamicCast<FrameNode>(ElementRegister::GetInstance()->GetNodeById(nodeId));
    // A gesture winning on a pure overlay container (sheet wrapper / mask, menu wrapper, popup
    // host) means the user did not interact with any content component — e.g. tapping the
    // half-modal sheet's mask or swiping back to dismiss it. There is no meaningful anchor then:
    // clear the record so the popup stays centered instead of following the finger to one side.
    if (frameNode && IsStructuralOverlayNode(frameNode)) {
        lastFocusNodeId_ = -1;
        touchAnchorNodeId_ = -1;
        boundAnchorNodeId_ = -1;
        overlayBoundTargetId_ = -1;
        responseSequenceRecorded_ = true;
        return;
    }
    // Authoritative anchor source: the first component whose recognizer wins the gesture.
    // Record the click position at the same time as the fallback snapshot, so the existing
    // "node destroyed / untrustworthy" degradation still works without the DOWN record.
    lastFocusNodeId_ = nodeId;
    responseSequenceRecorded_ = true;
    CaptureTouchPointSnapshot(nodeId, touchPointDisplay);
    // Eagerly resolve the overlay binding here, while the menu / popup subtree is guaranteed
    // alive (the user is interacting with it right now). Resolving lazily at popup layout time
    // races with the overlay teardown: on the cross-process (UEC) path the query can arrive
    // hundreds of ms later, after the menu is gone, and the binding is lost — the popup then
    // follows the raw touch point to the wrong side.
    if (touchAnchorNodeId_ >= 0 && ShouldCaptureOverlayBinding(frameNode)) {
        CaptureOverlayBoundAnchor(frameNode);
    }
}

bool HandednessManager::IsStructuralOverlayNode(const RefPtr<FrameNode>& frameNode)
{
    CHECK_NULL_RETURN(frameNode, false);
    // Literal tags used by the sheet implementation (see sheet_manager.cpp / sheet_view.cpp).
    static constexpr char SHEET_WRAPPER_TAG[] = "SheetWrapper";
    static constexpr char SHEET_MASK_TAG[] = "SheetMask";
    const auto& tag = frameNode->GetTag();
    if (tag == SHEET_WRAPPER_TAG || tag == SHEET_MASK_TAG || tag == MENU_WRAPPER_ETS_TAG) {
        return true;
    }
    // The popup host node itself (content clicks win on the content child, not on the host).
    if (HasBubblePattern(frameNode)) {
        return true;
    }
    // A dialog mask is itself a dialog node (isMask): tapping it dismisses the dialog. The
    // raw click position is never a meaningful anchor — recording it would make the next
    // popup (e.g. a re-triggered will-dismiss confirmation) drift to a random point, so it
    // is cleared like other structural surfaces instead.
    return IsDialogMaskNode(frameNode);
}

bool HandednessManager::ShouldCaptureOverlayBinding(const RefPtr<FrameNode>& frameNode)
{
    CHECK_NULL_RETURN(frameNode, false);
    // Subwindow touches (menu / popup rendered in its own window) always need the binding.
    if (frameNode->GetInstanceId() >= MIN_SUBCONTAINER_ID) {
        return true;
    }
    // Menus are also mounted in the main window's overlay; the winning node there is the menu
    // item (or the menu panel). Restrict the ancestor walk to known menu content so ordinary
    // page clicks stay O(1) on the accept path.
    const auto& tag = frameNode->GetTag();
    return tag == MENU_ITEM_ETS_TAG || tag == MENU_ETS_TAG || tag == MENU_ITEM_GROUP_ETS_TAG;
}

void HandednessManager::ResetResponseSequence()
{
    responseSequenceRecorded_ = false;
}

void HandednessManager::CaptureTouchPointSnapshot(int32_t nodeId, const OffsetF& touchPointDisplay)
{
    touchAnchorNodeId_ = -1;
    boundAnchorNodeId_ = -1;
    overlayBoundTargetId_ = -1;
    if (nodeId < 0) {
        return;
    }
    auto pipeline = context_.Upgrade();
    CHECK_NULL_VOID(pipeline);
    // Restore display-pixel coordinates before subtracting the window origin:
    // PipelineContext::OnTouchEvent dispatches CreateScalePoint(GetViewScale()) events,
    // which divided screenX/screenY by viewScale (pipeline_ng/pipeline_context.cpp).
    // screenX originates from MMI DisplayX (mmi_event_convertor.cpp), i.e. display
    // coordinates valid for every window in this display; viewScale is 1.0 on standard
    // devices, so this multiply is a no-op there. O(1): no tree walk.
    auto viewScale = pipeline->GetViewScale();
    auto windowRect = pipeline->GetCurrentWindowRect();
    auto displayX = viewScale > 0.0f ? touchPointDisplay.GetX() * viewScale : touchPointDisplay.GetX();
    auto displayY = viewScale > 0.0f ? touchPointDisplay.GetY() * viewScale : touchPointDisplay.GetY();
    touchAnchorNodeId_ = nodeId;
    touchAnchorPos_ = OffsetF(displayX - windowRect.Left(), displayY - windowRect.Top());
}

void HandednessManager::CaptureOverlayBoundTargetId(const RefPtr<FrameNode>& frameNode)
{
    CHECK_NULL_VOID(frameNode);
    // The touched node may sit inside a transient overlay that dismisses itself when its
    // content is clicked (menu / popup). The overlay content — and the ancestor chain that
    // would let us resolve its bound target — is destroyed before the new popup's first
    // layout queries the anchor, so the relationship must be pinned here, while the menu is
    // still alive. Only the target id is recorded (pointer + pattern checks, no geometry);
    // the live center is computed lazily at query time.
    overlayBoundTargetId_ = GetOverlayBoundTargetId(frameNode);
}

void HandednessManager::CaptureOverlayBoundAnchor(const RefPtr<FrameNode>& frameNode)
{
    // The touched node may sit inside a transient overlay that dismisses itself when its
    // content is clicked (menu / popup). That content is destroyed before the new popup's
    // first layout queries the anchor, but the overlay's bound target normally outlives it.
    CaptureOverlayBoundTargetId(frameNode);
    if (overlayBoundTargetId_ < 0) {
        return;
    }
    auto targetNode = DynamicCast<FrameNode>(ElementRegister::GetInstance()->GetNodeById(overlayBoundTargetId_));
    auto center = ComputeNodeCenterInManagerWindow(targetNode);
    if (center) {
        boundAnchorNodeId_ = overlayBoundTargetId_;
        boundAnchorPos_ = center.value();
    }
}

bool HandednessManager::IsOverlayContentNode(const RefPtr<FrameNode>& frameNode)
{
    auto current = frameNode;
    while (current) {
        if (IsMenuWrapperPattern(current) || HasBubblePattern(current)) {
            return true;
        }
        current = current->GetAncestorNodeOfFrame(true);
    }
    return false;
}

std::optional<OffsetF> HandednessManager::ResolveOverlayBoundAnchor(const RefPtr<FrameNode>& frameNode)
{
    CHECK_NULL_RETURN(frameNode, std::nullopt);
    // Overlay content (menu / popup) is transient and its live geometry can be in an
    // unreliable space (subwindow origin, paint offset). The overlay's bound target — the
    // component that opened the menu / hosts the popup — is stable and is what the popup
    // should visually follow. Resolve it here (query time, low frequency) instead of on the
    // touch DOWN hot path, so DOWN stays O(1). If the overlay is already gone, the caller
    // degrades to the DOWN touch snapshot.
    int32_t targetId = GetOverlayBoundTargetId(frameNode);
    if (targetId < 0) {
        return std::nullopt;
    }
    auto targetNode = DynamicCast<FrameNode>(ElementRegister::GetInstance()->GetNodeById(targetId));
    if (!targetNode) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT,
            "Handedness: resolve_failed, reason=bound_target_not_found, overlayNodeId=%{public}d, "
            "boundTargetId=%{public}d", frameNode->GetId(), targetId);
        return std::nullopt;
    }
    // The binding resolution above is the authoritative source; what can go stale between
    // overlay open and popup query is the bound host's STATE, not its identity — menu
    // teardown may detach / rebuild / hide the host, leaving a rect that no longer
    // represents where the component visually is. Validate the same way the live path does:
    // a trustworthy host uses its CURRENT position (it may legitimately have moved with a
    // re-layout); an untrustworthy one makes the caller degrade to the touch snapshot.
    return ComputeNodeCenterInManagerWindow(targetNode);
}

std::optional<OffsetF> HandednessManager::ComputeNodeCenterInManagerWindow(const RefPtr<FrameNode>& frameNode)
{
    CHECK_NULL_RETURN(frameNode, std::nullopt);
    auto nodeRect = frameNode->GetTransformRectRelativeToWindow();
    if (!IsAnchorNodeTrustworthy(frameNode, nodeRect)) {
        return std::nullopt;
    }
    OffsetF center(nodeRect.Left() + nodeRect.Width() / 2.0f, nodeRect.Top() + nodeRect.Height() / 2.0f);
    return TranslateToManagerWindow(FindWindowBoundaryNode(frameNode), frameNode, center).value_or(center);
}

std::optional<OffsetF> HandednessManager::GetFallbackAnchor(int32_t targetId)
{
    if (targetId < 0 || targetId != touchAnchorNodeId_) {
        return std::nullopt;
    }
    // Prefer the menu's bound component: the MenuItem that was touched is gone, but the
    // component that opened the menu normally still exists and is what the popup should
    // visually follow.
    if (boundAnchorNodeId_ >= 0) {
        TAG_LOGI(AceLogTag::ACE_LAYOUT,
            "Handedness: fallback, source=menu_bound, nodeId=%{public}d, anchor=(%{public}f, %{public}f)",
            boundAnchorNodeId_, boundAnchorPos_.GetX(), boundAnchorPos_.GetY());
        return boundAnchorPos_;
    }
    // The overlay's bound target was pinned by id at DOWN (the MenuItem itself is gone by
    // query time). Resolve its live center now; it normally survives the menu dismissal.
    if (overlayBoundTargetId_ >= 0) {
        auto targetNode = DynamicCast<FrameNode>(ElementRegister::GetInstance()->GetNodeById(overlayBoundTargetId_));
        if (auto center = ComputeNodeCenterInManagerWindow(targetNode)) {
            return center;
        }
    }
    return touchAnchorPos_;
}

bool HandednessManager::IsAnchorNodeTrustworthy(const RefPtr<FrameNode>& frameNode, const RectF& nodeRect)
{
    CHECK_NULL_RETURN(frameNode, false);
    if (frameNode->IsRemoving()) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT, "Handedness: untrustworthy, reason=removing, nodeId=%{public}d",
            frameNode->GetId());
        return false;
    }
    if (!frameNode->IsVisibleAndActive()) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT,
            "Handedness: untrustworthy, reason=invisible_or_inactive, nodeId=%{public}d, "
            "visible=%{public}d, active=%{public}d", frameNode->GetId(),
            static_cast<int32_t>(frameNode->IsVisible()), static_cast<int32_t>(frameNode->IsActive()));
        return false;
    }
    if (!frameNode->IsOnMainTree()) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT, "Handedness: untrustworthy, reason=not_on_main_tree, nodeId=%{public}d",
            frameNode->GetId());
        return false;
    }
    if (LessOrEqual(nodeRect.Width(), 0.0f) || LessOrEqual(nodeRect.Height(), 0.0f)) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT,
            "Handedness: untrustworthy, reason=empty_rect, nodeId=%{public}d, rect=(%{public}f x %{public}f)",
            frameNode->GetId(), nodeRect.Width(), nodeRect.Height());
        return false;
    }
    // 真实可见性：节点可能已挂树且属性可见，但被祖先视口(List/Scroll 等)裁剪或滚动出可视区，
    // 此时 live 几何不代表用户看到的组件位置，应降级到 DOWN 快照。
    // 阈值取 0.1：既能抓住"仅剩窄条"的滑出场景(如可见比例 5.5%)，又不会误伤半可见按钮(约 50%)。
    constexpr double ANCHOR_VISIBLE_RATIO_MIN = 0.1;
    RectF visibleRect;
    RectF fullFrameRect;
    frameNode->GetVisibleRect(visibleRect, fullFrameRect);
    double frameArea = static_cast<double>(fullFrameRect.Width()) * static_cast<double>(fullFrameRect.Height());
    double visibleArea = static_cast<double>(visibleRect.Width()) * static_cast<double>(visibleRect.Height());
    double visibleRatio = GreatNotEqual(frameArea, 0.0) ? visibleArea / frameArea : 0.0;
    if (visibleRect.IsEmpty() || LessOrEqual(visibleRatio, ANCHOR_VISIBLE_RATIO_MIN)) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT,
            "Handedness: untrustworthy, reason=not_visible_enough, nodeId=%{public}d, "
            "visible=(%{public}f x %{public}f), frame=(%{public}f x %{public}f), ratio=%{public}f",
            frameNode->GetId(), visibleRect.Width(), visibleRect.Height(), fullFrameRect.Width(),
            fullFrameRect.Height(), visibleRatio);
        return false;
    }
    return true;
}

WindowSizeBreakpoint HandednessManager::QueryWindowSizeBreakpoint() const
{
    auto pipeline = context_.Upgrade();
    if (!pipeline || pipeline->IsDisplayInForceSplitMode()) {
        return {};
    }
    auto container = Container::GetContainer(pipeline->GetInstanceId());
    auto rect = container ? container->GetUIExtensionHostWindowRect() : Rect();
    if (!rect.IsValid()) {
        rect = pipeline->GetCurrentWindowRect();
    }
    auto density = pipeline->GetWindowDensity();
    if (LessOrEqual(density, 1.0)) {
        density = pipeline->GetDensity();
    }
    return { CalcHandednessWidthBreakpoint(rect, density), CalcHandednessHeightBreakpoint(rect) };
}

namespace {
bool MeetsHandednessBreakpoint(const WindowSizeBreakpoint& bp)
{
    return bp.widthBreakpoint != WidthBreakpoint::UNDEFINED &&
        (bp.widthBreakpoint >= WidthBreakpoint::WIDTH_LG ||
            (bp.widthBreakpoint >= WidthBreakpoint::WIDTH_MD && bp.heightBreakpoint >= HeightBreakpoint::HEIGHT_MD));
}
}

bool HandednessManager::IsBreakpointMet()
{
    return MeetsHandednessBreakpoint(QueryWindowSizeBreakpoint());
}

bool HandednessManager::IsHandednessEnabled(WidthBreakpoint* width) const
{
    if (IsScreenReaderEnabled()) {
        return false;
    }
    const auto bp = QueryWindowSizeBreakpoint();
    if (width) {
        *width = bp.widthBreakpoint;
    }
    return MeetsHandednessBreakpoint(bp);
}

int32_t HandednessManager::QueryHoldHandPosture()
{
    return QueryHoldHandPostureFromMsdp();
}

int32_t HandednessManager::QueryHoldHandPostureFromMsdp()
{
#ifdef MSDP_MOTION_EXISTS
    auto callback = sptr<HandednessMotionCallback>(new HandednessMotionCallback());
    auto& motionClient = Msdp::MotionClient::GetInstance();
    int32_t ret = motionClient.SubscribeCallback(Msdp::MOTION_TYPE_HOLDING_HAND, callback);
    if (ret != 0) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT,
            "Handedness: degrade, reason=msdp_subscribe_failed, ret=%{public}d", ret);
        return 0;
    }
    auto event = motionClient.GetMotionData(Msdp::MOTION_TYPE_HOLDING_HAND);
    motionClient.UnsubscribeCallback(Msdp::MOTION_TYPE_HOLDING_HAND, callback);
    int32_t posture = event.status >= 0 ? event.status : 0;
    return posture;
#else
    TAG_LOGW(AceLogTag::ACE_LAYOUT, "Handedness: degrade, reason=msdp_unavailable");
    return 0;
#endif
}

PopupSide HandednessManager::CalcPopupSide(int32_t posture, int32_t operatingHand)
{
    if (posture == 1) {
        // Left hand holding: operating hand is left or unrecognized -> LEFT; otherwise CENTER.
        return (operatingHand == 1 || operatingHand == 0) ? PopupSide::LEFT : PopupSide::CENTER;
    }
    if (posture == 2) {
        // Right hand holding: operating hand is right or unrecognized -> RIGHT; otherwise CENTER.
        return (operatingHand == 2 || operatingHand == 0) ? PopupSide::RIGHT : PopupSide::CENTER;
    }
    if (posture == 3) {
        // Both hands holding: follow the operating hand.
        if (operatingHand == 1) {
            return PopupSide::LEFT;
        }
        if (operatingHand == 2) {
            return PopupSide::RIGHT;
        }
        return PopupSide::CENTER;
    }
    // posture == 0/16 or query failure: unknown posture, keep CENTER.
    return PopupSide::CENTER;
}

PopupSide HandednessManager::QueryPopupSideByHoldingHand()
{
    if (!IsHandednessEnabled()) {
        return PopupSide::CENTER;
    }
    int32_t posture = QueryHoldHandPostureFromMsdp();
    TAG_LOGI(AceLogTag::ACE_LAYOUT,
        "Handedness: query, mode=FOLLOW_GRIP_HAND, posture=%{public}d, operatingHand=%{public}d",
        posture, operatingHand_);
    return CalcPopupSide(posture, operatingHand_);
}

std::pair<int32_t, OffsetF> HandednessManager::QueryAnchorPosition()
{
    return QueryAnchorPosition(-1);
}

std::pair<int32_t, OffsetF> HandednessManager::QueryAnchorPosition(int32_t nodeId)
{
    constexpr int32_t INVALID_NODE_ID = -1;
    if (!IsHandednessEnabled()) {
        return { INVALID_NODE_ID, OffsetF(0, 0) };
    }
    // 传 -1 时走原有逻辑，使用 lastFocusNodeId_
    int32_t targetId = (nodeId < 0) ? lastFocusNodeId_ : nodeId;
    if (targetId < 0) {
        TAG_LOGI(AceLogTag::ACE_LAYOUT, "Handedness: skip, reason=no_anchor_node");
        return { INVALID_NODE_ID, OffsetF(0, 0) };
    }
    auto node = ElementRegister::GetInstance()->GetNodeById(targetId);
    if (!node) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT,
            "Handedness: degrade, reason=node_not_found, nodeId=%{public}d", targetId);
        if (auto fallback = GetFallbackAnchor(targetId)) {
            return { targetId, fallback.value() };
        }
        return { INVALID_NODE_ID, OffsetF(0, 0) };
    }
    auto frameNode = DynamicCast<FrameNode>(node);
    if (!frameNode) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT,
            "Handedness: degrade, reason=not_frame_node, nodeId=%{public}d", targetId);
        return { INVALID_NODE_ID, OffsetF(0, 0) };
    }
    static constexpr char UI_EXTENSION_COMPONENT_UEC_TAG[] = "UIExtensionComponent";
    if (targetId == touchAnchorNodeId_ && frameNode->GetTag() == UI_EXTENSION_COMPONENT_UEC_TAG) {
        return { targetId, touchAnchorPos_ };
    }
    if (webHandednessAnchorQueryFunc_ != nullptr) {
        auto webAnchor = webHandednessAnchorQueryFunc_(frameNode->GetPattern(), targetId);
        if (webAnchor.has_value() && webAnchor->first >= 0) {
            return webAnchor.value();
        }
    }
    if (auto overlayAnchor = QueryOverlayAnchor(frameNode, targetId)) {
        return { targetId, overlayAnchor.value() };
    }
    auto liveAnchor = ComputeLiveAnchor(frameNode, targetId);
    if (!liveAnchor.has_value()) {
        return { INVALID_NODE_ID, OffsetF(0, 0) };
    }
    return { targetId, liveAnchor.value() };
}

std::optional<OffsetF> HandednessManager::QueryOverlayAnchor(const RefPtr<FrameNode>& frameNode, int32_t targetId)
{
    // Overlay content (menu / popup): follow the component the overlay is bound to — e.g. a
    // dialog opened from a menu item should still sit at the component that was long-pressed.
    // The binding resolution is authoritative; what can go stale is the bound host's STATE
    // (menu teardown detaches / hides / destroys it, degrading its rect), so the resolved
    // live center is trust-checked inside ResolveOverlayBoundAnchor: a trustworthy host uses
    // its CURRENT position, an untrustworthy / destroyed one degrades to the accept-time
    // touch snapshot before trusting the transient node's own geometry.
    if (targetId == touchAnchorNodeId_ && boundAnchorNodeId_ >= 0) {
        return QueryCapturedOverlayAnchor();
    }
    if (auto boundAnchor = ResolveOverlayBoundAnchor(frameNode)) {
        return boundAnchor;
    }
    // Only overlay content (menu / popup) may degrade to the accept-time touch snapshot when its
    // binding cannot be resolved. A normal page component must use its live geometry below,
    // otherwise the popup would follow the finger instead of the component's center.
    if (targetId == touchAnchorNodeId_ && IsOverlayContentNode(frameNode)) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT,
            "Handedness: fallback, source=touch_snapshot, reason=no_binding, nodeId=%{public}d, "
            "anchor=(%{public}f, %{public}f)",
            targetId, touchAnchorPos_.GetX(), touchAnchorPos_.GetY());
        return touchAnchorPos_;
    }
    return std::nullopt;
}

std::optional<OffsetF> HandednessManager::QueryCapturedOverlayAnchor()
{
    // Captured eagerly at gesture-accept time, while the overlay was still alive. If the
    // bound component still exists and is trustworthy, follow its CURRENT position (it may
    // legitimately have moved); otherwise use the captured position.
    auto boundNode = DynamicCast<FrameNode>(ElementRegister::GetInstance()->GetNodeById(boundAnchorNodeId_));
    return ComputeNodeCenterInManagerWindow(boundNode).value_or(boundAnchorPos_);
}

RefPtr<FrameNode> HandednessManager::FindWindowBoundaryNode(const RefPtr<FrameNode>& frameNode)
{
    // Determine the window the node actually renders in by walking the same coordinate
    // ancestor chain GetTransformRectRelativeToWindow uses, up to the window boundary node.
    // Do NOT trust frameNode->GetContext() alone: a node first attached to the main tree and
    // later re-parented into a subwindow keeps a stale context (AttachToMainTree early-returns
    // once onMainTree_ is true), which silently disables the cross-window translation.
    auto boundaryNode = frameNode;
    auto coordAncestor = frameNode->GetCoordinateAncestorNodeOfFrame(true);
    while (coordAncestor) {
        boundaryNode = coordAncestor;
        if (boundaryNode->IsWindowBoundary()) {
            break;
        }
        coordAncestor = boundaryNode->GetCoordinateAncestorNodeOfFrame(true);
    }
    return boundaryNode;
}

std::optional<OffsetF> HandednessManager::TranslateToManagerWindow(const RefPtr<FrameNode>& boundaryNode,
    const RefPtr<FrameNode>& frameNode, const OffsetF& center)
{
    auto windowContext = boundaryNode->GetContext();
    auto nodeContext = frameNode->GetContext();
    auto managerPipeline = context_.Upgrade();
    auto translateContext = windowContext ? windowContext : nodeContext;
    if (!translateContext || !managerPipeline ||
        translateContext->GetInstanceId() == managerPipeline->GetInstanceId()) {
        return center;
    }
    return TranslateWindowOffset(
        translateContext->GetCurrentWindowRect(), managerPipeline->GetCurrentWindowRect(), center);
}

std::optional<OffsetF> HandednessManager::TranslateWindowOffset(
    const Rect& nodeWindowRect, const Rect& managerWindowRect, const OffsetF& center)
{
    auto deltaX = nodeWindowRect.Left() - managerWindowRect.Left();
    auto deltaY = nodeWindowRect.Top() - managerWindowRect.Top();
    // A zero delta means the cross-window translation is unavailable (e.g. a subwindow
    // pipeline whose GetCurrentWindowRect() reports origin (0,0), or a menu panel positioned
    // by a paint offset the live rect does not include). The live center is then still in the
    // other window's space and would be off by that window's origin.
    if (NearEqual(deltaX, 0.0f) && NearEqual(deltaY, 0.0f)) {
        return std::nullopt;
    }
    return OffsetF(center.GetX() + deltaX, center.GetY() + deltaY);
}

std::optional<OffsetF> HandednessManager::ComputeLiveAnchorCenter(
    const RefPtr<FrameNode>& frameNode, RectF& effectiveRect)
{
    // Transform-aware geometry (same as the accessibility focus rect): the rect includes
    // rotation/scale/translate, so the visual center stays correct for transformed nodes.
    auto nodeRect = frameNode->GetTransformRectRelativeToWindow();
    if (GreatNotEqual(nodeRect.Width(), 0.0f) && GreatNotEqual(nodeRect.Height(), 0.0f)) {
        effectiveRect = nodeRect;
        return OffsetF(nodeRect.Left() + nodeRect.Width() / 2.0f,
            nodeRect.Top() + nodeRect.Height() / 2.0f);
    }
    // No render context yet (node not painted): fall back to the layout geometry.
    auto geoNode = frameNode->GetGeometryNode();
    CHECK_NULL_RETURN(geoNode, std::nullopt);
    auto frameRect = geoNode->GetFrameRect();
    auto nodeOffset = frameNode->GetOffsetRelativeToWindow();
    effectiveRect = RectF(nodeOffset.GetX(), nodeOffset.GetY(), frameRect.Width(), frameRect.Height());
    return OffsetF(nodeOffset.GetX() + frameRect.Width() / 2.0f,
        nodeOffset.GetY() + frameRect.Height() / 2.0f);
}

std::optional<OffsetF> HandednessManager::ComputeLiveAnchor(const RefPtr<FrameNode>& frameNode, int32_t targetId)
{
    RectF effectiveRect;
    auto centerOpt = ComputeLiveAnchorCenter(frameNode, effectiveRect);
    if (!centerOpt.has_value()) {
        return std::nullopt;
    }
    auto center = centerOpt.value();
    float centerX = center.GetX();
    float centerY = center.GetY();
    // The node may still resolve but no longer represent the touched component (being removed,
    // hidden, inactive, transparent, zero-sized). Its live center is then meaningless; prefer
    // the geometry snapshotted at touch DOWN.
    if (!IsAnchorNodeTrustworthy(frameNode, effectiveRect)) {
        if (auto fallback = GetFallbackAnchor(targetId)) {
            TAG_LOGW(AceLogTag::ACE_LAYOUT,
                "Handedness: degrade, reason=live_node_untrustworthy, nodeId=%{public}d, "
                "fallbackAnchor=(%{public}f, %{public}f)",
                targetId, fallback->GetX(), fallback->GetY());
            return fallback;
        }
    }
    auto boundaryNode = FindWindowBoundaryNode(frameNode);
    // Detached: the coordinate ancestor chain ends at a business node (e.g. a dismissed
    // Menu) instead of the window boundary, so the rect above is NOT window space and the
    // side check would be wrong. Fall back to the geometry snapshotted at touch DOWN.
    // Attached 判据：系统窗口场景节点被 SetWindowBoundary 标记；普通 app 的窗口根是
    // V2::ROOT_ETS_TAG("root") 且不会被标记，走到 root 即视为已挂树（frame_node.cpp 同款范式）。
    bool attachedToWindow = boundaryNode->IsWindowBoundary() || boundaryNode->GetTag() == V2::ROOT_ETS_TAG;
    if (!attachedToWindow) {
        if (auto fallback = GetFallbackAnchor(targetId)) {
            TAG_LOGW(AceLogTag::ACE_LAYOUT,
                "Handedness: degrade, reason=node_detached, nodeId=%{public}d, boundaryTag=%{public}s, "
                "fallbackAnchor=(%{public}f, %{public}f)",
                targetId, boundaryNode->GetTag().c_str(), fallback->GetX(), fallback->GetY());
            return fallback;
        }
    }
    auto translated = TranslateToManagerWindow(boundaryNode, frameNode, center);
    if (!translated.has_value()) {
        if (auto fallback = GetFallbackAnchor(targetId)) {
            TAG_LOGW(AceLogTag::ACE_LAYOUT,
                "Handedness: degrade, reason=cross_window_translate_unavailable, nodeId=%{public}d, "
                "fallbackAnchor=(%{public}f, %{public}f), liveCenter=(%{public}f, %{public}f)",
                targetId, fallback->GetX(), fallback->GetY(), centerX, centerY);
            return fallback;
        }
        return center;
    }
    return translated;
}

std::optional<OffsetF> HandednessManager::QueryAnchorPositionFromHost()
{
    // The host snapshots its anchor into the launch want (display coordinates) at the very
    // moment the UEC is launched — i.e. the button click that triggers the popup. No
    // cross-process query is involved; convert the snapshot into this window's space.
    auto pipeline = context_.Upgrade();
    if (!pipeline || !launchAnchorFromHost_.has_value() || !IsHandednessEnabled()) {
        return std::nullopt;
    }
    auto windowRect = pipeline->GetCurrentWindowRect();
    return OffsetF(launchAnchorFromHost_->GetX() - windowRect.Left(),
        launchAnchorFromHost_->GetY() - windowRect.Top());
}

std::pair<int32_t, OffsetF> HandednessManager::QueryLayoutAnchor(int32_t nodeId)
{
    if (nodeId == HOST_ANCHOR_ID || (nodeId == -1 && lastFocusNodeId_ < 0)) {
        auto anchor = QueryAnchorPositionFromHost();
        return { anchor ? HOST_ANCHOR_ID : -1, anchor.value_or(OffsetF()) };
    }
    return QueryAnchorPosition(nodeId);
}

void HandednessManager::SetDismissalAnchor(const RefPtr<FrameNode>& anchorNode)
{
    CHECK_NULL_VOID(anchorNode);
    auto center = ComputeNodeCenterInManagerWindow(anchorNode);
    if (!center) {
        TAG_LOGW(AceLogTag::ACE_LAYOUT,
            "Handedness: dismiss_anchor_skip, reason=untrustworthy, nodeId=%{public}d", anchorNode->GetId());
        return;
    }
    lastFocusNodeId_ = anchorNode->GetId();
    touchAnchorNodeId_ = anchorNode->GetId();
    touchAnchorPos_ = center.value();
    boundAnchorNodeId_ = -1;
    overlayBoundTargetId_ = -1;
    responseSequenceRecorded_ = true;
}

} // namespace OHOS::Ace::NG
