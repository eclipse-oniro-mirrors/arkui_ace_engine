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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_TABS_MINI_BAR_HANDLER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_TABS_MINI_BAR_HANDLER_H

#include "base/memory/referenced.h"
#include "core/components_ng/pattern/tabs/tabs_declaration.h"
#include "core/components_ng/pattern/tabs/tabs_model.h"
#include "core/components_ng/render/animation_utils.h"

namespace OHOS::Ace::NG {

class TabsPattern;
class TabBarPattern;
class MiniBarHandler;
class RenderContext;
class LayoutWrapper;
class GeometryNode;

// Aggregated positioning context shared across MiniBar position helpers.
// Filled by MiniBarHandler::SetupPosition and read by the position branches,
// so each helper only takes `const MiniBarPositionContext&` (one parameter).
// Defined in the .cpp anonymous namespace; only forward-declared here so the
// private SetupPosition signature can reference it without bloating this header.
struct MiniBarPositionContext;

class MiniBarHandler : public AceType {
    DECLARE_ACE_TYPE(MiniBarHandler, AceType);

public:
    explicit MiniBarHandler(const WeakPtr<TabsPattern>& tabsPattern);
    ~MiniBarHandler() override = default;

    void Init(const MiniBarParameters& params);
    void Reset();
    const MiniBarParameters& GetParameters() const;
    void SetupMiniBarSubstrate();

    void SetStyle(TabsMiniBarStyle style);
    TabsMiniBarStyle GetStyle() const;
    void SetFoldProgress(float progress);
    float GetFoldProgress() const;
    void SetTabFoldProgress(float progress);
    float GetTabFoldProgress() const;

    static float GetCollapseHeightPx();
    static float GetSpacePx(float frameWidthPx);
    static float GetMarginPx(float frameWidthPx);
    // Band- and display-ratio-aware expanded width with developer-override
    // priority and clamped window-derived fallbacks.
    float GetExpandedWidthPx(float frameWidthPx, float frameHeightPx) const;
    // The collapsed MiniBar round button sizes to the floating TabBar height;
    // falls back to the 48vp default before the bar is measured.
    float GetTabBarHeightPx() const;
    // Max expanded bar width per spec: single-line 264vp(≤4)/296vp(≥5),
    // double-line 328vp(≤4)/360vp(≥5).
    float GetMaxWidthPx(float frameWidthPx) const;

    bool IsTwoLineLayout(float frameWidthPx) const;
    float GetTwoLineBarWidthPx(float frameWidthPx) const;

    float GetCurrentWidthPx(float frameWidthPx, float frameHeightPx) const;
    float GetWidthPxAtProgress(float progress, float frameWidthPx, float frameHeightPx) const;
    float GetCurrentHeightPx(float frameWidthPx);
    float GetExpandedHeightPx() const;
    void SetExpandedHeightPx(float heightPx);
    // Re-applies the half-height substrate corner radius for the given measured
    // height. The layout calls this after each MiniBar measure so a viewport or
    // host-height change that does not fire a fold event cannot leave a stale
    // radius behind (the substrate would stay nearly rectangular).
    void UpdateSubstrateRadius(float heightPx);

    // ---- Lifecycle / state machine (moved from TabsPattern) ----
    // Registers the ChangeMiniBarStyle implementation on the Tabs controller
    // (posts to the UI thread when invoked off-thread).
    void BindController();
    // Requests a fold/expansion with the given trigger mode. Dedups on the
    // effective target progress, fires the onBarStyleChange /
    // onMiniBarAnimationStart callbacks, then drives the fold animation.
    void ChangeStyle(TabsMiniBarStyle style, TabsMiniBarChangeMode mode);
    // True when the MiniBar config exists and has a contentNode.
    bool IsDisplayed() const;
    // True when the TabBar has folded to a round button (tabFoldProgress > 0.5).
    bool IsTabBarFoldedToCircle() const;
    // True when the MiniBar is in two-line layout mode and the width is below
    // the two-line breakpoint.
    bool IsTwoLineLayoutCurrent() const;
    // Click handlers; the MiniBar click expands it, the TabBar click collapses it.
    void OnMiniBarClicked();
    void OnTabBarClicked();
    // Schedules (debounced) a NORMAL-mode force-expand/restore for the latest
    // measured width so a viewport change restores the app-style at wide widths.
    void ScheduleWidthEnforce(float widthPx);
    // Updates the miniBarStyle field on the Tabs layout property.
    void UpdateStyleProperty(TabsMiniBarStyle style);
    // Full teardown: invalidate queued tasks, stop animations, restore the
    // TabBar/MiniBar render state, reset the handler and click events.
    // baseFloatingScale is the Tabs host's current floating-bar scale.
    void Teardown(float baseFloatingScale);
    // Resets only the fold-animation NodeAnimatableProperty handles (used by
    // TabsPattern when leaving the floating-bar mode without a full teardown).
    void ResetFoldProperties();
    // ---- Called directly by TabsPattern ----
    // Clamps/dev-orbits the incoming MiniBar parameters for very wide windows.
    MiniBarParameters AdjustParamsForWideWidth(const MiniBarParameters& params);
    // Attaches/detaches the MiniBar and TabBar click listeners.
    void InitClickEvent();
    void ResetClickEvent();
    // Restores the expanded style when the measured width exceeds the wide
    // breakpoint (called after layout from TabsPattern).
    void EnforceExpandedAtWideWidth();
    void ScheduleBarStyleReport();

    // ---- Layout integration (moved from TabsLayoutAlgorithm) ----
    // Picks the positioning strategy from the active MiniBar config + width.
    static MiniBarLayoutStrategy CalcLayoutStrategy(
        float windowWidth, bool hasMiniBar, bool isTwoLineLayout);
    // True when the MiniBar is folding/folded (both single-line and the
    // two-line expanded state) or when the per-item bar width collapses below
    // the round-button threshold, so the TabBar must squeeze to a circle.
    bool ShouldSqueezeToRoundButton(
        float finalWidth, int32_t barItemSize, MiniBarLayoutStrategy strategy) const;
    // True when the MiniBar is folding/folded and the bar items should collapse
    // onto the selected tab (both single-line and two-line expanded state).
    bool ShouldSqueezeTabBarItems() const;
    // Returns the index of the tab item that keeps its width when the bar
    // collapses to a round button (the currently selected tab), or -1 when the
    // allocated width is still large enough or the index is out of range.
    int32_t GetSqueezeItemIndex(float allocatedWidth, int32_t indicator, int32_t childCount) const;
    // Scales/fades the TabBar child items and their text labels according to the
    // current fold progress (called as an after-layout task by TabBarPattern).
    void UpdateFoldedTabBarItems();
    // MiniBar-specific floating-bar width derivation. Returns std::nullopt
    // when no MiniBar is active (caller falls back to the legacy formula).
    std::optional<float> CalcFloatingBarWidth(
        float tabsWidth, float tabsHeight, float barHeight,
        int32_t barItemSize, float floatingBarMargin,
        const std::optional<float>& devBarWidth) const;
    // Measures the MiniBar substrate against the parent constraint.
    void Measure(LayoutWrapper* layoutWrapper, LayoutConstraintF childLayoutConstraint, const SizeF& idealSize);
    // Positions the MiniBar (and re-anchors the TabBar) per the active
    // strategy; no-op when no MiniBar node is present. Does NOT call
    // miniBarWrapper->Layout() — call Layout() separately (mirrors the
    // original TabsLayoutAlgorithm position→Layout() ordering).
    void Position(LayoutWrapper* layoutWrapper, const RefPtr<LayoutWrapper>& tabBarWrapper,
        MiniBarLayoutStrategy strategy, float floatingBarMargin, float tabBarFullWidth);
    void SetLastTabBarFullWidthPx(float widthPx)
    {
        if (widthPx > 0.0f) {
            lastTabBarFullWidthPx_ = widthPx;
        }
    }
    // Lays out the MiniBar substrate (calls miniBarWrapper->Layout()).
    void Layout(LayoutWrapper* layoutWrapper, MiniBarLayoutStrategy strategy);

private:
    void MeasureExpanded(const RefPtr<LayoutWrapper>& miniBarWrapper, LayoutConstraintF childLayoutConstraint,
        const SizeF& idealSize);
    void MeasureFolded(const RefPtr<LayoutWrapper>& miniBarWrapper, LayoutConstraintF childLayoutConstraint,
        const SizeF& idealSize);
    void UpdateFoldedTabBarColumn(const RefPtr<FrameNode>& tabBar, const RefPtr<TabBarPattern>& tabBarPattern,
        int32_t index, int32_t indicator, bool isFolded, bool labelHidden,
        float tabFoldProgress, float labelProgress);
    bool SetupPosition(LayoutWrapper* layoutWrapper, const RefPtr<LayoutWrapper>& tabBarWrapper,
        MiniBarLayoutStrategy strategy, float floatingBarMargin, float tabBarFullWidth,
        MiniBarPositionContext& ctx);
    // Fold/unfold state-machine internals.
    void FoldUnfold(bool isMiniBarFolded, TabsMiniBarStyle style, TabsMiniBarChangeMode mode);
    void FoldUnfoldAnimation(bool isMiniBarFolded, TabsMiniBarStyle style, TabsMiniBarChangeMode mode);
    void StopFoldAnimations();
    void LaunchNormalModeAnimation(
        bool isMiniBarFolded, TabsMiniBarStyle style, TabsMiniBarChangeMode mode, uint64_t generation);
    void StartFoldChannelAnimations(bool isMiniBarFolded, TabsMiniBarStyle style, uint64_t generation,
        float targetProgress, const RefPtr<PipelineContext>& pipeline);
    void InitFoldUnfoldProperties();
    void OnTabBarFoldProgressUpdate(float progress);
    void OnMiniBarFoldProgressUpdate(float progress);
    void HandleTabBarAnimationStartEvent(TabsMiniBarStyle style, float tabBarWidthVp);
    void HandleMiniBarAnimationEndEvent(TabsMiniBarStyle style);
    float GetCurrentTabBarWidthVp() const;
    void ReportBarStyleChangeIfChanged();
    void RecordReportedStyle(TabsMiniBarStyle style, float miniBarWidthVp, float tabBarWidthVp);
    float GetTargetTabBarWidthVp(TabsMiniBarStyle style) const;
    float GetCollapseWidthPx(float frameWidthPx) const;
    void RestoreGroupRenderProps(float baseFloatingScale);
    void ApplySubstrateRadius(const RefPtr<RenderContext>& renderContext, float heightPx);
    // Two-line expanded width model.
    float CalcTwoLineBarWidthPx(float frameWidthPx) const;
    // Selects the developer-set width for the current breakpoint per spec:
    // smallWidth < 440vp, mediumWidth 440-600 or 600-840(ratio<0.8), largeWidth >840 or 600-840(ratio>0.8).
    std::optional<Dimension> SelectDevWidth(float frameWidthPx, float frameHeightPx) const;
    void SetupAndAttachMiniBarSubstrate();
    void UpdateMiniBarSubstrateVisual(const RefPtr<RenderContext>& renderContext, bool withShadow);
    void CreateMiniBarExpandNode();
    void UpdateMiniBarHitTestBehavior();
    int32_t GetTabBarItemCount() const;

    WeakPtr<TabsPattern> tabsPattern_;
    MiniBarParameters params_;
    int32_t lastContentNodeId_ = -1;
    float foldProgress_ = 0.0f;
    float tabFoldProgress_ = 0.0f;
    float expandedHeightPx_ = 0.0f;
    // Fold/unfold animation state (moved from TabsPattern).
    RefPtr<NodeAnimatablePropertyFloat> miniBarFoldProperty_;
    RefPtr<NodeAnimatablePropertyFloat> tabBarFoldProperty_;
    std::shared_ptr<AnimationUtils::Animation> miniBarFoldAnimation_;
    std::shared_ptr<AnimationUtils::Animation> tabBarFoldAnimation_;
    RefPtr<ClickEvent> miniBarClickEvent_;
    int32_t miniBarClickNodeId_ = -1;
    uint64_t miniBarAnimationGeneration_ = 0;
    TabsMiniBarStyle miniBarAppStyle_ = TabsMiniBarStyle::COLLAPSE;
    bool miniBarAppStyleInitialized_ = false;
    float miniBarLastWidthPx_ = -1.0f;
    float lastTabBarFullWidthPx_ = -1.0f;
    bool styleReportInitialized_ = false;
    TabsMiniBarStyle lastReportedStyle_ = TabsMiniBarStyle::COLLAPSE;
    float lastReportedMiniBarWidthVp_ = 0.0f;
    float lastReportedTabBarWidthVp_ = 0.0f;
};
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_TABS_MINI_BAR_HANDLER_H
