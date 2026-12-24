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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_HANDEDNESS_HANDEDNESS_MANAGER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_HANDEDNESS_HANDEDNESS_MANAGER_H

#include <functional>
#include <optional>
#include <utility>

#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/rect_t.h"
#include "base/geometry/rect.h"
#include "base/memory/ace_type.h"
#include "core/common/window_size_breakpoint.h"
#include "core/components_ng/manager/handedness/handedness_types.h"

namespace OHOS::Ace::NG {
class PipelineContext;
class Pattern;
class FrameNode;

/**
 * @brief Manages operating hand state, anchor nodes, and holding hand queries
 *        for the handedness-follow feature.
 */
class ACE_FORCE_EXPORT HandednessManager : public virtual AceType {
    DECLARE_ACE_TYPE(HandednessManager, AceType);

public:
    using WebHandednessAnchorQueryFunc =
        std::optional<std::pair<int32_t, OffsetF>> (*)(const RefPtr<Pattern>&, int32_t);

    /**
     * @brief Web 链路：注册 Web 聚焦元素锚点查询函数（由 web 模块适配层在加载时注册）。
     *
     * 弹框领域通过函数指针调用，避免对 web 模块的编译期依赖。
     *
     * @param func 查询函数；传 nullptr 清除注册
     */
    void SetWebHandednessAnchorQueryFunc(WebHandednessAnchorQueryFunc func)
    {
        webHandednessAnchorQueryFunc_ = func;
    }

    explicit HandednessManager(const WeakPtr<PipelineContext>& context);
    ~HandednessManager() override = default;

    void SetOperatingHand(int32_t operatingHand);

    /**
     * @brief 触摸 DOWN 记录焦点节点，同时记录物理触点（display 坐标），不做几何计算。
     *
     * 不为抓取组件中心遍历祖先链做矩阵变换（GetTransformRectRelativeToWindow，
     * O(depth) 且逐级矩阵），而是直接记录触摸事件的屏幕坐标，换算到本 manager 窗口空间
     * 作为 DOWN 快照。组件 live 几何仍在弹窗布局查询时惰性计算（低频），快照只作为节点已销毁/
     * 不可信时的降级锚点。子窗（菜单 / 浮层）触摸额外记录浮层绑定目标 id（无几何），
     * 用于浮层内容销毁后仍能跟到绑定组件。
     */
    void SetLastFocusNodeId(int32_t nodeId, const OffsetF& touchPointDisplay);

    /**
     * @brief 手势胜出时记录响应节点（识别器挂载节点），作为权威锚点来源。
     *
     * 一次触摸序列（DOWN..UP）里可能有多个识别器先后胜出：被点/被滑的组件先胜，随后
     * 其祖先的 pan/swipe 识别器再胜（如滚动容器的 fling 在抬手时以滑动终点胜出）。
     * 只认序列内**第一个**胜出的组件，其余忽略；序列边界由 DOWN 时调用
     * ResetResponseSequence 重置。O(1)（子窗节点额外沿祖先链钉住浮层绑定目标）。
     */
    void SetResponseNodeId(int32_t nodeId, const OffsetF& touchPointDisplay);

    /**
     * @brief 触摸 DOWN 时重置「本序列已记录」标志，使本次序列第一个胜出的识别器成为锚点。
     *
     * 纯 O(1) 标志位，不做命中遍历、不做几何计算。
     */
    void ResetResponseSequence();

    int32_t GetOperatingHand() const { return operatingHand_; }
    int32_t GetLastFocusNodeId() const { return lastFocusNodeId_; }

    int32_t QueryHoldHandPosture();

    bool IsBreakpointMet();
    bool IsHandednessEnabled(WidthBreakpoint* width = nullptr) const;

    /**
     * @brief Query which side (LEFT/CENTER/RIGHT) the popup should be placed on for
     *        FOLLOW_GRIP_HAND mode, based on holding hand posture and operating hand.
     */
    PopupSide QueryPopupSideByHoldingHand();

    static PopupSide CalcPopupSide(int32_t posture, int32_t operatingHand);

    std::pair<int32_t, OffsetF> QueryAnchorPosition();

    std::pair<int32_t, OffsetF> QueryAnchorPosition(int32_t nodeId);

    /**
     * @brief UEA 拉起时刻由宿主经 launch want 传入的初始锚点（display 坐标）。
     *
     * 场景：主进程点击按钮拉起 UEC，UEC 内的 bindSheet 需跟随该按钮。拉起时刻 ≈ 点击时刻，
     * 该快照即弹窗应跟随的锚点，无需任何跨进程查询。
     */
    void SetLaunchAnchorFromHost(const OffsetF& displayAnchor)
    {
        launchAnchorFromHost_ = displayAnchor;
    }

    /**
     * @brief UEA 场景：本地无有效焦点节点时，取宿主拉起时传入的锚点。
     *
     * 宿主触摸不会进入 UEA 进程，UEA 的 lastFocusNodeId_ 恒为 -1。
     *
     * @return 有效锚点（本进程主窗空间）；宿主拉起时未传锚点返回 std::nullopt
     */
    std::optional<OffsetF> QueryAnchorPositionFromHost();

    static constexpr int32_t HOST_ANCHOR_ID = -2;
    std::pair<int32_t, OffsetF> QueryLayoutAnchor(int32_t nodeId);

    /**
     * @brief 以稳定节点（如 bindSheet 宿主）作为 will-dismiss 确认弹窗的锚点。
     *
     * 由组件在触发 will-dismiss 回调前调用：回调中应用弹出的确认弹窗应锚定到所属组件
     * （如 bindSheet 自身），而非驱逐交互（蒙层点击 / 返回手势 / 关闭按钮）的触点。
     * 每次驱逐尝试都会重设，触点坐标永远不会成为该弹窗的锚点；同时置位序列标志，
     * 阻止回调窗口期内的杂散手势覆盖该锚点，直到下一次触摸 DOWN 复位。
     */
    void SetDismissalAnchor(const RefPtr<FrameNode>& anchorNode);

private:
    WindowSizeBreakpoint QueryWindowSizeBreakpoint() const;
    int32_t QueryHoldHandPostureFromMsdp();

    /**
     * @brief 用物理触点（display 坐标）作为 DOWN 快照，不做几何计算。
     *
     * 触点换算到本 manager 窗口空间后存入 touchAnchorPos_。普通触摸不做任何树遍历（O(1)）；
     * 子窗（菜单 / 浮层）触摸额外沿祖先链记录浮层绑定目标的 id（见
     * CaptureOverlayBoundTargetId），供节点销毁后的降级锚点使用。
     */
    void CaptureTouchPointSnapshot(int32_t nodeId, const OffsetF& touchPointDisplay);

    /**
     * @brief DOWN 时仅记录浮层（菜单 / 气泡）绑定目标的 id，不做几何计算。
     *
     * 浮层内容（如触发弹窗的 MenuItem）会在弹窗首次布局前随浮层关闭而销毁，届时
     * 无法再从祖先链反查绑定关系。故在浮层仍存活时沿祖先链找到 MenuWrapper/Bubble
     * 的 targetId 并记录；live 中心在查询时惰性计算。仅指针 + pattern 检查，无矩阵。
     */
    void CaptureOverlayBoundTargetId(const RefPtr<FrameNode>& frameNode);

    /**
     * @brief 手势胜出节点是否为纯浮层容器（半模态 SheetWrapper / SheetMask、MenuWrapper、
     *        气泡宿主）。
     *
     * 用户点击蒙层关闭半模态、或用返回手势收起半模态时，胜出的识别器挂在浮层容器本身，
     * 并未与任何内容组件交互。此时没有有意义的锚点，弹窗应居中而非跟随触点。
     */
    bool IsStructuralOverlayNode(const RefPtr<FrameNode>& frameNode);

    /**
     * @brief 胜出节点是否值得在 accept 时刻 eager 解析浮层绑定（菜单 / 气泡）。
     *
     * 子窗浮层（菜单 / 气泡独立窗口）恒需要；主窗浮层（菜单挂在主窗 overlay）以菜单内容
     * 标签判定，避免普通页面点击在 accept 路径上做祖先遍历，保持 O(1)。
     */
    bool ShouldCaptureOverlayBinding(const RefPtr<FrameNode>& frameNode);

    /**
     * @brief 查询侧判断锚点节点是否为浮层内容（祖先链上有 MenuWrapper / Bubble）。
     *
     * 只有浮层内容在绑定无法解析时才应降级到触点快照；普通页面组件必须使用其 live 几何，
     * 否则弹窗会跟随手指位置而不是组件中心。查询侧低频调用，允许祖先遍历。
     */
    bool IsOverlayContentNode(const RefPtr<FrameNode>& frameNode);

    /**
     * @brief 查询侧判断当前锚点节点的 live 几何是否可信。
     *
     * 返回 false 的情形：节点正在移除、不可见、非 active、脱离主树、矩形为空。
     * 此时 live 坐标不能代表用户触摸的组件位置，应降级到 DOWN 快照。
     * 透明度不参与判断：opacity 不改变几何位置，被浮层遮住/淡出的组件其 rect 仍然有效。
     */
    bool IsAnchorNodeTrustworthy(const RefPtr<FrameNode>& frameNode, const RectF& nodeRect);

    /**
     * @brief 手势胜出时（浮层必存活）eager 捕获浮层绑定目标组件的中心。
     *
     * 浮层内容随浮层关闭而消失，若等到弹窗首次布局再惰性解析绑定关系，跨进程 / 慢路径下
     * 浮层子树可能已拆除，绑定关系随之丢失。故在 accept 时刻一次性解析并缓存中心，查询侧
     * 不再依赖浮层子树是否存活（节点仍在则跟随其当前位置）。
     */
    void CaptureOverlayBoundAnchor(const RefPtr<FrameNode>& frameNode);

    /**
     * @brief 查询侧惰性解析浮层（菜单 / 气泡）绑定的目标组件中心。
     *
     * 触摸节点位于瞬态浮层内时，浮层内容本身会随浮层关闭而消失，且其 live 坐标系
     * 可能不可信（子窗 origin / 绘制偏移）；浮层绑定的目标组件稳定存在，是弹窗应
     * 跟随的锚点。仅在查询时（低频）遍历祖先链，保持 DOWN 路径 O(1)。
     *
     * @return 绑定组件中心（本 manager 窗口空间）；非浮层内容或目标已销毁返回 std::nullopt
     */
    std::optional<OffsetF> ResolveOverlayBoundAnchor(const RefPtr<FrameNode>& frameNode);

    /**
     * @brief 查询侧降级锚点：优先菜单绑定组件快照，其次触摸节点 DOWN 快照。
     *
     * 仅当查询的 targetId 与最近一次触摸记录的节点一致时返回，避免跨触摸串用。
     */
    std::optional<OffsetF> GetFallbackAnchor(int32_t targetId);

    /**
     * @brief 计算节点中心在本 manager 窗口空间下的坐标（transform-aware + 跨窗平移）。
     */
    std::optional<OffsetF> ComputeNodeCenterInManagerWindow(const RefPtr<FrameNode>& frameNode);

    /**
     * @brief 查询侧解析浮层内容（菜单 / 气泡）的锚点，非浮层内容返回 std::nullopt。
     */
    std::optional<OffsetF> QueryOverlayAnchor(const RefPtr<FrameNode>& frameNode, int32_t targetId);

    /**
     * @brief 查询 accept 时刻捕获的浮层绑定锚点：绑定节点仍可信则用其当前位置，否则用捕获位置。
     */
    std::optional<OffsetF> QueryCapturedOverlayAnchor();

    /**
     * @brief 计算 live 锚点中心的几何（transform 优先，退化用布局几何），并回填有效矩形。
     *
     * 返回 std::nullopt 表示无布局几何可用。
     */
    std::optional<OffsetF> ComputeLiveAnchorCenter(
        const RefPtr<FrameNode>& frameNode, RectF& effectiveRect);

    /**
     * @brief 查询侧计算普通组件的 live 锚点（几何 + 可信性 + 跨窗平移 + 降级）。
     *
     * 返回 std::nullopt 表示无法计算（无渲染上下文）。
     */
    std::optional<OffsetF> ComputeLiveAnchor(const RefPtr<FrameNode>& frameNode, int32_t targetId);

    /**
     * @brief 取节点所在窗口边界节点（沿坐标祖先链）。
     */
    RefPtr<FrameNode> FindWindowBoundaryNode(const RefPtr<FrameNode>& frameNode);

    /**
     * @brief 将锚点从节点所在窗口空间平移到本 manager 窗口空间。
     *
     * 返回 std::nullopt 表示跨窗平移不可用（窗口 origin 差为 0），调用方应降级。
     */
    std::optional<OffsetF> TranslateToManagerWindow(const RefPtr<FrameNode>& boundaryNode,
        const RefPtr<FrameNode>& frameNode, const OffsetF& center);
    static std::optional<OffsetF> TranslateWindowOffset(
        const Rect& nodeWindowRect, const Rect& managerWindowRect, const OffsetF& center);

    WeakPtr<PipelineContext> context_;
    int32_t operatingHand_ = 0;
    int32_t lastFocusNodeId_ = -1;
    int32_t touchAnchorNodeId_ = -1;
    OffsetF touchAnchorPos_ { 0.0f, 0.0f };
    // True once a gesture has won in the current DOWN..UP sequence. Only the first winner is
    // recorded as the anchor; later winners (ancestor pan / fling) are ignored until the next
    // DOWN resets it via ResetResponseSequence.
    bool responseSequenceRecorded_ = false;
    int32_t boundAnchorNodeId_ = -1;
    OffsetF boundAnchorPos_ { 0.0f, 0.0f };
    // Launch-time anchor (display coordinates) passed in via the launch want by the host.
    std::optional<OffsetF> launchAnchorFromHost_;
    // Overlay (menu / popup) bound target id pinned at DOWN while the menu is still alive;
    // its live center is resolved lazily at query time (see GetFallbackAnchor).
    int32_t overlayBoundTargetId_ = -1;
    WebHandednessAnchorQueryFunc webHandednessAnchorQueryFunc_ = nullptr;
};

} // namespace OHOS::Ace::NG
#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_HANDEDNESS_HANDEDNESS_MANAGER_H
