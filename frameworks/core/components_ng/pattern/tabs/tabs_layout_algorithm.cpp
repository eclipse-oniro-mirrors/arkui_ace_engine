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

#include "core/components_ng/pattern/tabs/tabs_layout_algorithm.h"

#include "core/components/common/properties/color.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"
#include "core/components_ng/pattern/tabs/mini_bar_handler.h"
#include "core/components_ng/pattern/tabs/tabs_declaration.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_tab_list_pattern.h"
#include "core/components_ng/property/calc_length.h"
#include "core/components_ng/property/measure_utils.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "ui/base/geometry/ng/offset_t.h"
#include "ui/base/geometry/ng/size_t.h"
#include "ui/properties/safe_area_insets.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t COUNT_2 = 2;
constexpr int32_t COUNT_3 = 3;
constexpr int32_t COUNT_4 = 4;

const Dimension FLOATING_BAR_HEIGHT = Dimension(56, Ace::DimensionUnit::VP);
const Dimension FLOATING_BAR_BOTTOM_MARGIN = Dimension(28, Ace::DimensionUnit::VP);
const Dimension FLOATING_BAR_TOP_MARGIN = Dimension(32, Ace::DimensionUnit::VP);
const Dimension BG_MASK_OVER_BAR = Dimension(16, Ace::DimensionUnit::VP);
const Dimension SAFE_AREA_PADDING_EXTRA = Dimension(16, Ace::DimensionUnit::VP);
const Dimension SAFE_AREA_PADDING_TOP_EXTRA = Dimension(8, Ace::DimensionUnit::VP);

// Restore the edge(s) currently owned by Tabs in 'padding' back to the user's original
// values saved on the TabContentPattern. Edges the user never set are removed
// (reset to no value), NOT forced to zero. Used when the tab bar direction changes
// (barPosition/axis switch) so the padding Tabs wrote for the old direction does
// not leak into the new direction; edges Tabs does not own are kept untouched.
// If the current value of a Tabs-owned edge differs from what Tabs last wrote, the
// user has dynamically updated that edge in between — the saved snapshot is
// refreshed with the user's latest value and the edge keeps it, instead of
// restoring the stale first-application snapshot.
void RestoreTabsOwnedEdges(PaddingProperty& padding, const RefPtr<TabContentPattern>& tabContentPattern)
{
    const uint32_t ownedEdges = tabContentPattern->GetAppliedSafeAreaEdgesByTabs();
    if (ownedEdges == SAFE_AREA_EDGE_NONE) {
        return;
    }
    const auto& systemValue = tabContentPattern->GetAppliedSafeAreaValueByTabs();
    const auto& userPadding = tabContentPattern->GetSavedSafeAreaPadding();
    auto restoreEdge = [&padding, &tabContentPattern, &systemValue, &userPadding](
                           std::optional<CalcLength> PaddingProperty::* edge, uint32_t edgeFlag) {
        const auto& current = padding.*edge;
        // Case 1: the value on this edge is NOT what Tabs wrote last time, so the
        // user has updated it while Tabs owned the edge. Remember the user's
        // latest value in the snapshot and keep the value in place.
        if (current.has_value() && systemValue.has_value() &&
            current->ToString() != systemValue->ToString()) {
            tabContentPattern->RefreshSavedSafeAreaEdgeValue(edgeFlag, current.value());
            return;
        }
        // Case 2: Tabs' own value is still there. Restore this edge from the
        // user's original snapshot, or clear it if the user never set it.
        if (userPadding.has_value() && (userPadding.value().*edge).has_value()) {
            padding.*edge = (userPadding.value().*edge);
        } else {
            (padding.*edge).reset();
        }
    };
    if (ownedEdges & SAFE_AREA_EDGE_TOP) {
        restoreEdge(&PaddingProperty::top, SAFE_AREA_EDGE_TOP);
    }
    if (ownedEdges & SAFE_AREA_EDGE_BOTTOM) {
        restoreEdge(&PaddingProperty::bottom, SAFE_AREA_EDGE_BOTTOM);
    }
    if (ownedEdges & SAFE_AREA_EDGE_START) {
        restoreEdge(&PaddingProperty::left, SAFE_AREA_EDGE_START);
    }
    if (ownedEdges & SAFE_AREA_EDGE_END) {
        restoreEdge(&PaddingProperty::right, SAFE_AREA_EDGE_END);
    }
}

const Dimension FLOATING_BAR_TOP_HEIGHT = Dimension(54, Ace::DimensionUnit::VP);
const Dimension FLOATING_BAR_TOP_BAR_MARGIN_H = Dimension(4, Ace::DimensionUnit::VP);

const Dimension GRID_GUTTER_8 = Dimension(8, Ace::DimensionUnit::VP);
const Dimension GRID_GUTTER_12 = Dimension(12, Ace::DimensionUnit::VP);
const Dimension GRID_GUTTER_16 = Dimension(16, Ace::DimensionUnit::VP);
constexpr int32_t GRID_COLS_4 = 4;
constexpr int32_t GRID_COLS_8 = 8;
constexpr int32_t GRID_COLS_12 = 12;
constexpr int32_t GRID_OCCUPY_4 = 4;
constexpr int32_t GRID_OCCUPY_8 = 8;
constexpr int32_t GRID_OCCUPY_10 = 10;

const Dimension FLOATING_BAR_MARGIN_16 = Dimension(16, Ace::DimensionUnit::VP);
const Dimension FLOATING_BAR_MARGIN_24 = Dimension(24, Ace::DimensionUnit::VP);
const Dimension FLOATING_BAR_MARGIN_32 = Dimension(32, Ace::DimensionUnit::VP);
const Dimension FLOATING_BAR_SPACING_12 = Dimension(12, Ace::DimensionUnit::VP);

const Dimension BREAKPOINT_440 = Dimension(440, Ace::DimensionUnit::VP);
const Dimension BREAKPOINT_600 = Dimension(600, Ace::DimensionUnit::VP);
const Dimension BREAKPOINT_840 = Dimension(840, Ace::DimensionUnit::VP);
const Dimension BREAKPOINT_1140 = Dimension(1140, Ace::DimensionUnit::VP);

const Dimension COUNT_2_MINIMUM = Dimension(168, Ace::DimensionUnit::VP);
const Dimension COUNT_2_MAXIMUM = Dimension(184, Ace::DimensionUnit::VP);
const Dimension COUNT_3_MINIMUM = Dimension(248, Ace::DimensionUnit::VP);
const Dimension COUNT_3_MAXIMUM = Dimension(272, Ace::DimensionUnit::VP);
const Dimension COUNT_4_MAXIMUM = Dimension(328, Ace::DimensionUnit::VP);
const Dimension COUNT_5_MAXIMUM = Dimension(360, Ace::DimensionUnit::VP);
// Floating-bar width-model constants.
const Dimension MINI_BAR_BAR_HEIGHT = Dimension(56, Ace::DimensionUnit::VP);

const Dimension FLOATING_BAR_PADDING_4 = Dimension(4, Ace::DimensionUnit::VP);
const Dimension FLOATING_BAR_PADDING_12 = Dimension(12, Ace::DimensionUnit::VP);

// Adaptive tab item layout bar-height tiers for the bottom floating bar; kept in sync with TabBarPattern::UpdateAdaptiveTabItemLayout.
// Applies only when adaptiveTabItemLayout is enabled and horizontal-mode holds (height/width < 0.8 and width >= 600vp).
constexpr float ADAPTIVE_WIDTH_HEIGHT_RATIO = 0.8f;
const Dimension ADAPTIVE_BREAKPOINT_600_VP = Dimension(600, Ace::DimensionUnit::VP);
const Dimension ADAPTIVE_BREAKPOINT_840_VP = Dimension(840, Ace::DimensionUnit::VP);
const Dimension ADAPTIVE_BREAKPOINT_1140_VP = Dimension(1140, Ace::DimensionUnit::VP);
const Dimension ADAPTIVE_BAR_HEIGHT_TIER0_VP = Dimension(40, Ace::DimensionUnit::VP);
const Dimension ADAPTIVE_BAR_HEIGHT_TIER1_VP = Dimension(56, Ace::DimensionUnit::VP);
constexpr float ADAPTIVE_TIER2_SCALE = 1.15f;
// Default maxWidth (536vp) for the adaptive bar when FloatingTabBarStyle.maxWidth is unset; scaled by ADAPTIVE_TIER2_SCALE in tier 2.
const Dimension ADAPTIVE_DEFAULT_MAX_WIDTH = Dimension(536, Ace::DimensionUnit::VP);


const Dimension SIDE_BAR_DEFAULT_WIDTH = 240.0_vp;
const Dimension COLLAPSE_BUTTON_SIZE = 40.0_vp;
const Dimension COLLAPSE_BUTTON_PADDING = 16.0_vp;
const Dimension COLLAPSE_BUTTON_VERTICAL_PADDING = 8.0_vp;
// Sidebar width at/below which the narrow layout applies (collapse button centers horizontally inside the sidebar).
const Dimension SIDEBAR_NARROW_WIDTH_BREAKPOINT = 96.0_vp;

constexpr int32_t SWIPER_INDEX = 0;
constexpr int32_t SIDEBAR_DIVIDER_INDEX = 1;
constexpr int32_t SIDEBAR_INDEX = 2;
constexpr int32_t EFFECT_NODE_INDEX = 3;
} // namespace

void TabsLayoutAlgorithm::UpdateSideBarAndSideBarDividerVisibility(LayoutWrapper* layoutWrapper, bool isVisible)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabsPattern = host->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto sideBar = tabsPattern->GetSideBarNode();
    CHECK_NULL_VOID(sideBar);
    // If the sidebar was collapsed by the showSidebarControlButton, keep it collapsed
    // when the layout algorithm restores visibility (e.g. switching back from bottom tab bar).
    // However, during the collapse/expand animation, keep sidebar VISIBLE so RSNode can
    // animate the transform translate. The animation handler manages visibility separately.
    bool isCollapsed = false;
    auto sideBarPattern = sideBar->GetPattern<TabsSideBarPattern>();
    if (sideBarPattern) {
        isCollapsed = sideBarPattern->IsCollapsed();
    }
    bool isCollapseAnimating = tabsPattern->IsSidebarCollapseSwitchBusy();
    bool effectiveVisible = isCollapseAnimating || (isVisible && !isCollapsed);
    auto sideBarDivider = tabsPattern->GetSideBarDividerNode();
    if (sideBarDivider) {
        auto property = sideBarDivider->GetLayoutProperty();
        if (property) {
            property->UpdateVisibility(effectiveVisible ? VisibleType::VISIBLE : VisibleType::GONE);
        }
    }
    auto property = sideBar->GetLayoutProperty();
    if (property) {
        property->UpdateVisibility(effectiveVisible ? VisibleType::VISIBLE : VisibleType::GONE);
    }
    if (!isVisible) {
        return;
    }
    // When sidebar becomes visible, apply visibility + section grouping +
    // customization. RefreshSidebarTabVisibilityAndLayout() does three-way dispatch:
    //   - Has tabViewCustomization → ApplyTabViewCustomization (Level 3)
    //   - No customization, has sections → RebuildSections (Level 1/2)
    //   - No customization, no sections → direct visibility update (Level 1)
    auto sidebarPattern = sideBar->GetPattern<TabsSideBarPattern>();
    CHECK_NULL_VOID(sidebarPattern);
    auto sidebarTabList = sidebarPattern->GetTabListNode();
    CHECK_NULL_VOID(sidebarTabList);
    auto tabListPattern = sidebarTabList->GetPattern<TabsSideBarTabListPattern>();
    CHECK_NULL_VOID(tabListPattern);
    tabListPattern->RefreshSidebarTabVisibilityAndLayout();
}

void TabsLayoutAlgorithm::UpdateTabBarAndDividerVisibility(LayoutWrapper* layoutWrapper, bool isVisible)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto host = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(host);
    auto divider = AceType::DynamicCast<FrameNode>(host->GetDivider());
    if (divider) {
        auto property = divider->GetLayoutProperty();
        if (property) {
            property->UpdateVisibility(isVisible ? VisibleType::VISIBLE : VisibleType::GONE);
        }
    }
    auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto tabBarProperty = tabBar->GetLayoutProperty();
    if (tabBarProperty) {
        tabBarProperty->UpdateVisibility(isVisible ? VisibleType::VISIBLE : VisibleType::GONE);
    }
    if (!isVisible) {
        return;
    }
    // When bottom tab bar becomes visible, delegate per-item defaultVisibility filtering to TabBarPattern
    RefreshTabBarItemsDefaultVisibility(layoutWrapper);
}

void TabsLayoutAlgorithm::RefreshTabBarItemsDefaultVisibility(LayoutWrapper* layoutWrapper)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto host = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(host);
    auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto tabBarPattern = tabBar->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    // Delegates per-item defaultVisibility filtering to TabBarPattern; no-ops in
    // SIDEBAR bar style (filtered inside ApplyDefaultVisibility).
    tabBarPattern->ApplyDefaultVisibility();
}

void TabsLayoutAlgorithm::UpdateBgMaskNodeVisibility(LayoutWrapper* layoutWrapper, bool isVisible)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto host = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(host);
    if (!host->HasBackgroundMaskNode()) {
        return;
    }
    auto bgMaskNode = AceType::DynamicCast<FrameNode>(host->GetBackgroundMask());
    CHECK_NULL_VOID(bgMaskNode);
    auto property = bgMaskNode->GetLayoutProperty();
    CHECK_NULL_VOID(property);
    property->UpdateVisibility(isVisible ? VisibleType::VISIBLE : VisibleType::GONE);
}

float TabsLayoutAlgorithm::MeasureSideBar(
    LayoutWrapper* layoutWrapper, const RefPtr<TabsLayoutProperty>& layoutProperty, const SizeF& idealSize)
{
    CHECK_NULL_RETURN(layoutWrapper, 0.0f);
    auto host = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_RETURN(host, 0.0f);
    auto tabsPattern = host->GetPattern<TabsPattern>();
    CHECK_NULL_RETURN(tabsPattern, 0.0f);
    auto sideBar = tabsPattern->GetSideBarNode();
    CHECK_NULL_RETURN(sideBar, 0.0f);
    auto index = host->GetChildIndexById(sideBar->GetId());
    if (index < 0) {
        return 0.0f;
    }
    auto sideBarWrapper = layoutWrapper->GetOrCreateChildByIndex(index);
    CHECK_NULL_RETURN(sideBarWrapper, 0.0f);
    auto geometryNode = sideBarWrapper->GetGeometryNode();
    CHECK_NULL_RETURN(geometryNode, 0.0f);
    if (sideBar->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE) != VisibleType::VISIBLE) {
        geometryNode->SetFrameSize(SizeF(0.0f, 0.0f));
        return 0.0f;
    }
    auto childLayoutConstraint = layoutProperty->CreateChildConstraint();
    // Calculate effective sidebar width:
    // 1. If a drag width has been set (realSideBarWidthPx has value), use it
    // 2. Otherwise, use effective sidebarWidth (or barWidth if sidebarWidth never called) from pattern
    // 3. Otherwise default 240vp
    float sideBarWidthPx = SIDE_BAR_DEFAULT_WIDTH.ConvertToPx();
    const auto& realSideBarWidthPx = tabsPattern->GetRealSideBarWidthPx();
    bool hasDragWidth = realSideBarWidthPx.has_value();
    if (hasDragWidth) {
        sideBarWidthPx = realSideBarWidthPx.value();
    } else {
        auto effectiveWidth = tabsPattern->GetEffectiveSidebarWidth();
        if (effectiveWidth.has_value()) {
            auto px = ConvertToPx(effectiveWidth.value(), childLayoutConstraint.scaleProperty, idealSize.Width());
            if (px.has_value() && GreatOrEqual(px.value(), 0.0f)) {
                sideBarWidthPx = px.value();
            }
        }
    }
    // Clamp to container width to prevent overflow on rotation/resize.
    sideBarWidthPx = std::min(sideBarWidthPx, idealSize.Width());
    childLayoutConstraint.selfIdealSize.SetWidth(sideBarWidthPx);
    childLayoutConstraint.selfIdealSize.SetHeight(idealSize.Height());
    sideBarWrapper->Measure(childLayoutConstraint);
    return geometryNode->GetFrameSize().Width();
}

float TabsLayoutAlgorithm::MeasureSideBarDivider(
    LayoutWrapper* layoutWrapper, const RefPtr<TabsLayoutProperty>& layoutProperty, const SizeF& idealSize)
{
    CHECK_NULL_RETURN(layoutWrapper, 0.0f);
    auto host = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_RETURN(host, 0.0f);
    auto tabsPattern = host->GetPattern<TabsPattern>();
    CHECK_NULL_RETURN(tabsPattern, 0.0f);
    auto sideBarDivider = tabsPattern->GetSideBarDividerNode();
    CHECK_NULL_RETURN(sideBarDivider, 0.0f);
    auto index = host->GetChildIndexById(sideBarDivider->GetId());
    if (index < 0) {
        return 0.0f;
    }
    auto sideBarDividerWrapper = layoutWrapper->GetOrCreateChildByIndex(index);
    CHECK_NULL_RETURN(sideBarDividerWrapper, 0.0f);
    auto geometryNode = sideBarDividerWrapper->GetGeometryNode();
    CHECK_NULL_RETURN(geometryNode, 0.0f);
    auto childLayoutConstraint = layoutProperty->CreateChildConstraint();
    if (sideBarDivider->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE) != VisibleType::VISIBLE) {
        geometryNode->SetFrameSize(SizeF(0.0f, 0.0f));
        return 0.0f;
    }
    // Sidebar divider spec:
    // - not set / undefined / null → not shown (width 0)
    // - valid DividerStyle (strokeWidth is required) → width = strokeWidth
    // - strokeWidth <= 0 or percent → effective width = 0
    // startMargin maps to top margin, endMargin maps to bottom margin.
    float dividerWidthPx = 0.0f;
    float startMarginPx = 0.0f;
    float endMarginPx = 0.0f;
    do {
        // Prefer sidebarDivider, fall back to divider (barDivider) for backward compatibility.
        TabsItemDivider divider;
        if (layoutProperty->HasSidebarDivider()) {
            divider = layoutProperty->GetSidebarDividerValue();
        } else if (layoutProperty->HasDividerForSideBar()) {
            divider = layoutProperty->GetDividerForSideBarValue();
        } else {
            break;
        }
        if (divider.isNull) {
            break;
        }
        if (divider.strokeWidth.Value() > 0.0f && divider.strokeWidth.Unit() != DimensionUnit::PERCENT) {
            dividerWidthPx = divider.strokeWidth.ConvertToPx();
        }
        if (divider.startMargin.Value() > 0.0f && divider.startMargin.Unit() != DimensionUnit::PERCENT) {
            startMarginPx = divider.startMargin.ConvertToPx();
        }
        if (divider.endMargin.Value() > 0.0f && divider.endMargin.Unit() != DimensionUnit::PERCENT) {
            endMarginPx = divider.endMargin.ConvertToPx();
        }
    } while (false);
    childLayoutConstraint.selfIdealSize.SetWidth(dividerWidthPx);
    float dividerHeight = idealSize.Height() - startMarginPx - endMarginPx;
    childLayoutConstraint.selfIdealSize.SetHeight(dividerHeight > 0.0f ? dividerHeight : 0.0f);
    sideBarDividerWrapper->Measure(childLayoutConstraint);
    return geometryNode->GetFrameSize().Width();
}

SizeF TabsLayoutAlgorithm::MeasureSwiperInSideBarMode(
    const RefPtr<TabsLayoutProperty>& layoutProperty, const RefPtr<LayoutWrapper>& swiperWrapper,
    const SizeF& idealSize, const float sideBarWidth, const float dividerWidth)
{
    /*
     * When the width or height of tabs are set to auto, WRAP_CONTENT, FIX_AT_IDEAL_SIZE,
     * the size of the tabs adaptive child nodes is required, but the constraints are different.
     *
     * 1. When set to auto, the maxSize of tabcontent is the idealsize of the tabs,
     *    and the maxSize of tabs will exceed the parent node size.
     *
     * 2. When set to WRAP_CONTENT,
     *    the maxSize of tabcontent should be tabs size minus the rest of the tabs node size,
     *    the maxSize of tabs is equal to the size of the parent node;
     *
     * 3. When set to FIX_AT_IDEAL_SIZE, there is no limit to the maxSize of tabcontent/tabs.
     */
    bool autoWidth = layoutProperty->GetWidthAutoValue(false) || IsWidthFixOrWrap();
    SizeF parentIdealSize = idealSize;
    auto childLayoutConstraint = layoutProperty->CreateChildConstraint();
    childLayoutConstraint.parentIdealSize = OptionalSizeF(idealSize);

    // If the width or height is set to FIX_AT_IDEAL_SIZE, the maxSize should be set to infinite.
    SetFixAtIdealSizeMaxSize(childLayoutConstraint);

    /*
     * If the width or height is set to WRAP_CONTENT,
     * the maxSize of tabs should be idealsize,
     * and the maxSize of tabcontent should be tabs size minus the rest of the tabs node size.
     */
    auto paddingWidth = layoutProperty->CreatePaddingAndBorder().Width();

    // vertical & not overlap
    auto style = layoutProperty->GetSidebarDisplayStyle().value_or(SidebarDisplayStyle::EMBED);
    auto idealWidth = (style == SidebarDisplayStyle::DISPLACE)
        ? idealSize.Width() : idealSize.Width() - sideBarWidth - dividerWidth;
    SetWrapContentMaxWidth(childLayoutConstraint, (idealWidth - paddingWidth));
    if (!autoWidth) {
        childLayoutConstraint.selfIdealSize.SetWidth(idealWidth);
    }
    childLayoutConstraint.selfIdealSize.SetHeight(idealSize.Height());
    parentIdealSize.SetWidth(idealWidth);

    childLayoutConstraint.parentIdealSize = OptionalSizeF(parentIdealSize);
    swiperWrapper->Measure(childLayoutConstraint);

    return swiperWrapper->GetGeometryNode()->GetMarginFrameSize();
}

void TabsLayoutAlgorithm::MeasureCollapseButton(
    LayoutWrapper* layoutWrapper, const RefPtr<TabsLayoutProperty>& layoutProperty)
{
    CHECK_NULL_VOID(layoutWrapper);
    CHECK_NULL_VOID(layoutProperty);
    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(tabsNode);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    // Measure collapse button (direct child of tabsNode, stays visible when sidebar collapsed)
    auto buttonNode = tabsPattern->GetCollapseButtonNode();
    CHECK_NULL_VOID(buttonNode);
    auto buttonIndex = tabsNode->GetChildIndexById(buttonNode->GetId());
    if (buttonIndex < 0) {
        return;
    }
    auto buttonWrapper = layoutWrapper->GetOrCreateChildByIndex(buttonIndex);
    CHECK_NULL_VOID(buttonWrapper);
    auto buttonLayoutConstraint = layoutProperty->CreateChildConstraint();
    buttonLayoutConstraint.selfIdealSize.SetWidth(COLLAPSE_BUTTON_SIZE.ConvertToPx());
    buttonLayoutConstraint.selfIdealSize.SetHeight(COLLAPSE_BUTTON_SIZE.ConvertToPx());
    buttonWrapper->Measure(buttonLayoutConstraint);
}

void TabsLayoutAlgorithm::LayoutCollapseButton(
    LayoutWrapper* layoutWrapper, const RefPtr<TabsLayoutProperty>& layoutProperty)
{
    CHECK_NULL_VOID(layoutWrapper);
    CHECK_NULL_VOID(layoutProperty);
    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(tabsNode);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto layoutWrapperGeo = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(layoutWrapperGeo);
    auto sideBar = tabsPattern->GetSideBarNode();
    CHECK_NULL_VOID(sideBar);
    // Layout collapse button (top corner of tabsNode, independent of sidebar)
    auto buttonNode = tabsPattern->GetCollapseButtonNode();
    CHECK_NULL_VOID(buttonNode);
    auto buttonIndex = tabsNode->GetChildIndexById(buttonNode->GetId());
    if (buttonIndex < 0) {
        return;
    }
    auto buttonWrapper = layoutWrapper->GetOrCreateChildByIndex(buttonIndex);
    CHECK_NULL_VOID(buttonWrapper);
    auto buttonGeo = buttonWrapper->GetGeometryNode();
    CHECK_NULL_VOID(buttonGeo);
    auto frameSize = layoutWrapperGeo->GetFrameSize();
    if (frameSize.IsPositive()) {
        MinusPaddingToSize(layoutProperty->CreatePaddingAndBorder(), frameSize);
    }
    float buttonSize = COLLAPSE_BUTTON_SIZE.ConvertToPx();
    float verticalPadding = COLLAPSE_BUTTON_VERTICAL_PADDING.ConvertToPx();
    auto paddingOffset = layoutProperty->CreatePaddingAndBorder().Offset();
    bool isRTL = layoutProperty->GetNonAutoLayoutDirection() == TextDirection::RTL;
    auto sideBarPattern = sideBar->GetPattern<TabsSideBarPattern>();
    bool isCollapsed = sideBarPattern ? sideBarPattern->IsCollapsed() : false;
    float buttonY = verticalPadding + paddingOffset.GetY();
    if (sideBarPattern && sideBarPattern->ShouldAlignWithControlButtons()) {
        auto pipeline = tabsNode->GetContext();
        int32_t titleHeight = pipeline ? pipeline->GetContainerModalTitleHeight() : 0;
        if (titleHeight > 0) {
            buttonY = (static_cast<float>(titleHeight) - buttonSize) / 2.0f + paddingOffset.GetY();
        }
    }
    bool hasTitleBarRow = tabsPattern->HasSidebarTitleBar();
    auto sideBarPosition = layoutProperty->GetSidebarPositionValue(BarPosition::START);
    bool isLeadingEdge = (!isRTL && sideBarPosition == BarPosition::START) ||
        (isRTL && sideBarPosition == BarPosition::END);
    // Take the sidebar geometry from the layout wrapper (unlike the original
    // inline block in LayoutInSideBarMode, it is not available from an outer
    // scope here — this helper also runs in the bottom-tab-bar arrangement).
    auto sideBarIndex = tabsNode->GetChildIndexById(sideBar->GetId());
    auto sideBarWrapper = sideBarIndex >= 0 ? layoutWrapper->GetOrCreateChildByIndex(sideBarIndex) : nullptr;
    auto sideBarGeo = sideBarWrapper ? sideBarWrapper->GetGeometryNode() : nullptr;
    OffsetF buttonOffset;
    if (isCollapsed) {
        float tabsWidth = frameSize.Width();
        float breakpoint600 = BREAKPOINT_600.ConvertToPx();
        float breakpoint840 = BREAKPOINT_840.ConvertToPx();
        float padding = FLOATING_BAR_MARGIN_16.ConvertToPx();
        if (GreatOrEqual(tabsWidth, breakpoint840)) {
            padding = FLOATING_BAR_MARGIN_32.ConvertToPx();
        } else if (GreatOrEqual(tabsWidth, breakpoint600)) {
            padding = FLOATING_BAR_MARGIN_24.ConvertToPx();
        }
        if (isLeadingEdge) {
            buttonOffset = OffsetF(padding + paddingOffset.GetX(), buttonY);
        } else {
            buttonOffset = OffsetF(frameSize.Width() - buttonSize - padding + paddingOffset.GetX(), buttonY);
        }
    } else if (sideBarGeo) {
        float sideBarX = sideBarGeo->GetMarginFrameOffset().GetX();
        float sideBarWidth = sideBarGeo->GetMarginFrameSize().Width();
        float narrowBreakpointPx = SIDEBAR_NARROW_WIDTH_BREAKPOINT.ConvertToPx();
        // When the sidebar is expanded but narrow (width <= 96vp breakpoint), center the collapse button horizontally (28vp padding each side at 96vp: (96-40)/2 = 28) regardless of a titlebar row; otherwise fall back to the titlebar-aware edge ride (16vp) or the floating-bar position.
        // Guard: the narrow-centering behavior is a sidebarResizable feature; without it, keep the legacy edge/titlebar-aware layout.
        bool sidebarResizable = layoutProperty->GetSidebarResizableValue(false);
        if (sidebarResizable && GreatOrEqual(narrowBreakpointPx, sideBarWidth)) {
            float centeredX = sideBarX + (sideBarWidth - buttonSize) / 2.0f;
            buttonOffset = OffsetF(centeredX, buttonY);
        } else if (hasTitleBarRow) {
            float padding = COLLAPSE_BUTTON_PADDING.ConvertToPx();
            if (isRTL) {
                buttonOffset = OffsetF(sideBarX + padding, buttonY);
            } else {
                buttonOffset = OffsetF(sideBarX + sideBarWidth - buttonSize - padding, buttonY);
            }
        } else {
            float padding = FLOATING_BAR_MARGIN_16.ConvertToPx();
            if (isLeadingEdge) {
                buttonOffset = OffsetF(padding + paddingOffset.GetX(), buttonY);
            } else {
                buttonOffset = OffsetF(frameSize.Width() - buttonSize - padding + paddingOffset.GetX(), buttonY);
            }
        }
    } else {
        float padding = FLOATING_BAR_MARGIN_16.ConvertToPx();
        if (isLeadingEdge) {
            buttonOffset = OffsetF(padding + paddingOffset.GetX(), buttonY);
        } else {
            buttonOffset = OffsetF(frameSize.Width() - buttonSize - padding + paddingOffset.GetX(), buttonY);
        }
    }
    buttonGeo->SetMarginFrameOffset(buttonOffset);
    buttonWrapper->Layout();
}

void TabsLayoutAlgorithm::MeasureInSideBarMode(LayoutWrapper* layoutWrapper,
    const RefPtr<TabsLayoutProperty>& layoutProperty, const SizeF& idealSize, bool needMeasureEnterComponents)
{
    CHECK_NULL_VOID(layoutWrapper);
    CHECK_NULL_VOID(layoutProperty);
    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(tabsNode);
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);

    float sideBarWidth = MeasureSideBar(layoutWrapper, layoutProperty, idealSize);
    float dividerStrokeWidth = MeasureSideBarDivider(layoutWrapper, layoutProperty, idealSize);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    // The sidebar's layout slot is not (yet / anymore) part of the visual
    // layout here — measure the swiper with the full container width while the
    // sidebar itself keeps its geometry for the slide:
    // - collapse, animation running (pass-2 re-entrant layout and any layout
    //   during the animation): the sidebar is on its way out, so its slot is
    //   already released in the "to" state;
    // - expand, request pending (pass-1 "from" state): the sidebar was just
    //   revealed, but the "from" state still has the content spanning the full
    //   width. Releasing the slot here keeps the pass-1 content at its
    //   collapsed-steady size; pass 2 (inside the animation closure, where
    //   this flag is off) squeezes it to the "to" state, giving the implicit
    //   animation a from->to delta to interpolate while the sidebar slides in.
    bool sidebarSlotReleased = tabsPattern &&
        ((tabsPattern->IsOnSidebarCollapseSwitchAnimation() &&
             tabsPattern->IsSidebarCollapseSwitchToCollapsed()) ||
            (tabsPattern->IsSidebarCollapseSwitchRequested() &&
                !tabsPattern->IsSidebarCollapseSwitchToCollapsed()));
    if (sidebarSlotReleased) {
        sideBarWidth = 0.0f;
        dividerStrokeWidth = 0.0f;
    }

    auto swiperWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.swiperIndex);
    if (swiperWrapper) {
        swiperWrapper->GetLayoutProperty()->UpdateLayoutDirection(layoutProperty->GetNonAutoLayoutDirection());
    }
    if (swiperWrapper && swiperWrapper->GetHostNode() && swiperWrapper->GetHostNode()->TotalChildCount() > 0) {
        MeasureSwiperInSideBarMode(
            layoutProperty, swiperWrapper, idealSize, sideBarWidth, dividerStrokeWidth);
    } else if (swiperWrapper && swiperWrapper->GetGeometryNode()) {
        swiperWrapper->GetGeometryNode()->SetFrameSize(SizeF());
    }
    // Measure collapse button (direct child of tabsNode, stays visible when sidebar collapsed)
    MeasureCollapseButton(layoutWrapper, layoutProperty);
    if (tabsNode->HasEffectNode()) {
        auto effectWrapper = layoutWrapper->GetChildByIndex(tabsNode->GetEffectNodeIndex());
        if (effectWrapper) {
            MeasureEffectNode(layoutProperty, effectWrapper, idealSize);
        }
    }
    if (!needMeasureEnterComponents) {
        return;
    }
    // Animation start layout (fromMode=SIDEBAR → toMode=BOTTOM): additionally measure the
    // entering bottom-tabbar components so they have geometry for the enter animation.
    // Per spec the tabbar (and effectNode/bgMaskNode) width reference is the whole tabs
    // container width, same as a normal bottom-mode layout pass.
    // Re-entrant layout during animation (now in toMode=SIDEBAR): also measure the exiting
    // bottom-tabbar components so they keep proper geometry while animating out.
    auto enterConstraint = layoutProperty->CreateChildConstraint();
    enterConstraint.parentIdealSize = OptionalSizeF(idealSize);
    SizeF enterTabBarSize = MeasureTabBar(layoutWrapper, enterConstraint);
    auto enterDividerWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.dividerIndex);
    if (enterDividerWrapper) {
        MeasureDivider(layoutProperty, enterDividerWrapper, idealSize);
    }
    // effectNode and backgroundMask node must also be measured with the same size
    // reference as the tabbar (the whole tabs container), so they have geometry for
    // the enter animation.
    MeasureBackgroundMask(layoutWrapper, idealSize, enterTabBarSize);
}

bool TabsLayoutAlgorithm::CheckIfNeedModeChangeAnimation(const RefPtr<TabsLayoutProperty>& layoutProperty,
    const RefPtr<TabsPattern>& tabsPattern, bool displayModeChanged, bool firstLayout)
{
    // Determine whether to animate the display mode switch.
    // Skip animation on first layout and when an external animation closure is active
    // (e.g., dynamic component rotation, split-window transitions).
    // Non-floating tabbar only animates when it's a bottom tabbar (horizontal + barPosition=END);
    // other positions (vertical, or barPosition=START) get a one-frame switch via the non-animate path.
    CHECK_NULL_RETURN(tabsPattern, false);
    CHECK_NULL_RETURN(layoutProperty, false);
    bool isHorizontal = layoutProperty->GetAxis().value_or(Axis::HORIZONTAL) == Axis::HORIZONTAL;
    bool isBarPositionEnd = layoutProperty->GetTabBarPosition().value_or(BarPosition::START) == BarPosition::END;
    bool isAnimatableTabBar = tabsPattern->IsFloatingBar() || (isHorizontal && isBarPositionEnd);
    return displayModeChanged && !firstLayout
        && !AnimationUtils::IsImplicitAnimationOpen() && isAnimatableTabBar;
}

void TabsLayoutAlgorithm::Measure(LayoutWrapper* layoutWrapper)
{
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto axis = layoutProperty->GetAxis().value_or(Axis::HORIZONTAL);
    auto constraint = layoutProperty->GetLayoutConstraint();
    auto tabsIdealSize = CreateIdealSizeByPercentRef(constraint.value(), Axis::HORIZONTAL,
        layoutProperty->GetMeasureType(MeasureType::MATCH_PARENT));
    auto layoutPolicy = layoutProperty->GetLayoutPolicyProperty();
    if (layoutPolicy.has_value()) {
        widthLayoutPolicy_ = layoutPolicy->GetLayoutPolicy(true).value_or(LayoutCalPolicy::NO_MATCH);
        heightLayoutPolicy_ = layoutPolicy->GetLayoutPolicy(false).value_or(LayoutCalPolicy::NO_MATCH);
    }
    ApplyMatchParentIdealSizeByLayoutPolicy(tabsIdealSize, constraint.value(), layoutPolicy, axis, true, true);
    auto idealSize = tabsIdealSize.ConvertToSizeT();
    if (GreaterOrEqualToInfinity(idealSize.Width()) || GreaterOrEqualToInfinity(idealSize.Height())) {
        geometryNode->SetFrameSize(SizeF());
        return;
    }
    geometryNode->SetFrameSize(idealSize);
    MinusPaddingToSize(layoutProperty->CreatePaddingAndBorder(), idealSize);

    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(tabsNode);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto preDisplayMode = tabsPattern->GetCurrentBarDisplayMode();
    auto curDisplayMode = tabsPattern->CalculateTabBarDisplayMode(idealSize.Width());
    // Absorb the sidebar collapse/expand switch into the display-mode
    // determination (single point):
    // - expanding (switch animation in flight): the "to" mode is SIDEBAR —
    //   break through the collapsed-state masking on purpose so
    //   displayModeChanged fires and the standard machinery below switches the
    //   mode and notifies the developer at animation start;
    // - currently SIDEBAR and the bottom bar actually shows/showed: the pure
    //   breakpoint calculation keeps returning SIDEBAR, but the tabs actually
    //   displays the bottom-tab-bar arrangement — both at the collapse pass-2
    //   switch moment (switch animation in flight + the bar actually
    //   participates, frozen at switch start: a mid-animation flip of
    //   showBottomBarOnSidebarCollapse must not change the running switch) and
    //   in the collapsed steady state (mode already switched). Masking keeps
    //   the steady mode from being misread as a breakpoint-driven change.
    if (tabsPattern->IsOnSidebarCollapseSwitchAnimation() &&
        !tabsPattern->IsSidebarCollapseSwitchToCollapsed()) {
        curDisplayMode = TabBarDisplayMode::SIDEBAR;
    } else if (curDisplayMode == TabBarDisplayMode::SIDEBAR &&
        (tabsPattern->IsBottomBarShownAfterCollapse() ||
            (tabsPattern->IsOnSidebarCollapseSwitchAnimation() &&
                tabsPattern->IsSidebarCollapseSwitchWithBottomBar()))) {
        curDisplayMode = TabBarDisplayMode::BOTTOMTABBAR;
    }
    // When first layout, if sideBar exists (using new displayMode feature), need to initialize visibility.
    // Also fire the callback on first layout if the developer registered one, so they receive
    // the initial displayMode (e.g. BOTTOMTABBAR when barStyle defaults to bottom).
    // Otherwise, keep original behavior to avoid affecting developers who don't use new features.
    bool firstLayout = !preDisplayMode.has_value();
    bool displayModeChanged = preDisplayMode.has_value() && preDisplayMode.value() != curDisplayMode;
    // Both kinds of display-mode animation — the breakpoint-driven switch and the
    // sidebar collapse/expand switch — share the same animate branch below; they
    // only differ inside it (which components are revealed and which after-layout
    // task starts the animation). The re-entrant layout inside each animation's
    // closure (FlushUITasks) always takes the non-animate else branch.
    bool breakpointAnimPending = CheckIfNeedModeChangeAnimation(
        layoutProperty, tabsPattern, displayModeChanged, firstLayout);
    // While a collapse/expand switch is requested or running, the breakpoint-driven
    // switch must not schedule its own animation — the switch owns this transition.
    breakpointAnimPending = breakpointAnimPending && !tabsPattern->IsSidebarCollapseSwitchBusy();
    if (breakpointAnimPending && preDisplayMode.has_value() &&
        (preDisplayMode.value() == TabBarDisplayMode::TOP_TABBAR || curDisplayMode == TabBarDisplayMode::TOP_TABBAR)) {
        breakpointAnimPending = false;
    }
    // The collapse/expand switch's pass 1 (request registered) is an animate pass
    // too: keep the "from" arrangement and hand over to the switch animation.
    bool shouldAnimate = breakpointAnimPending || tabsPattern->IsSidebarCollapseSwitchRequested();
    // During the animation closure's FlushUITasks re-entrant layout, the pattern flag is set,
    // so we take the non-animate path but must NOT touch visibility (the animation owns it).
    // The sidebar collapse/expand switch's pass 2 is the same kind of re-entrant
    // layout: the mode switch it observes there must not churn visibility —
    // the pass-1 request block and the finish callback own it.
    bool isReentrantDuringAnim = tabsPattern->IsOnDisplayModeSwitchAnimation() ||
        tabsPattern->IsOnSidebarCollapseSwitchAnimation();
    // Two-pass collapse/expand switch (showBottomBarOnSidebarCollapse): the click
    // registers a request; the pass-1 layout additionally measures+layouts the
    // entering component, and the pass-2 re-entrant layout (inside the animation
    // closure's FlushUITasks) runs in the "to" arrangement.
    bool collapseAnimRequested = tabsPattern->IsSidebarCollapseSwitchRequested();
    bool onCollapseBottomBarAnim = tabsPattern->IsOnSidebarCollapseSwitchAnimation();
    // The animation-start pass (either animation kind, see shouldAnimate above)
    // additionally measures+layouts the entering component. The re-entrant layout
    // inside the animation closure is NOT the start pass.
    measuringForAnimStart_ = shouldAnimate;
    bool needUpdateVisibility = (displayModeChanged || (firstLayout && tabsPattern->GetSideBarNode() != nullptr)) &&
        !isReentrantDuringAnim;

    bool preIsDisableSwipe = tabsPattern->GetIsRealDisableSwipe();
    TabBarDisplayMode effectiveMode = curDisplayMode;
    bool keepMode = layoutProperty->GetKeepTabBarInSideBarValue(false);

    if (shouldAnimate) {
        // Animate path: keep layout in the old mode ("from") for this pass so the
        // "from" state is captured. The after-layout task starts the animation
        // whose closure calls FlushUITasks, causing a re-entrant layout in the
        // "to" arrangement whose offset diffs are captured by the animation.
        effectiveMode = preDisplayMode.value_or(curDisplayMode);
        if (collapseAnimRequested) {
            // Internal subdivision — sidebar collapse/expand switch, pass 1: make
            // the entering components visible so they are measured+laid out with
            // valid geometry in the "from" arrangement, then start the switch
            // animation (initial transforms + animation whose closure re-enters
            // layout in the "to" arrangement via FlushUITasks).
            bool toCollapsed = tabsPattern->IsSidebarCollapseSwitchToCollapsed();
            if (toCollapsed) {
                // showBottomBarOnSidebarCollapse only decides whether the bottom
                // tab bar additionally joins the collapse switch, and only a
                // bottom-style bar (floating, or normal bar actually at the
                // bottom) joins; otherwise the sidebar-only slide runs and
                // there is nothing extra to reveal.
                if (tabsPattern->IsShowBottomBarOnSidebarCollapseEnabled() &&
                    tabsPattern->IsTabBarBottomStyle()) {
                    if (!keepMode) {
                        UpdateTabBarAndDividerVisibility(layoutWrapper, true);
                    } else {
                        RefreshTabBarItemsDefaultVisibility(layoutWrapper);
                    }
                    UpdateBgMaskNodeVisibility(layoutWrapper, true);
                }
            } else {
                UpdateSideBarAndSideBarDividerVisibility(layoutWrapper, true);
            }
            auto context = tabsNode->GetContext();
            CHECK_NULL_VOID(context);
            context->AddAfterLayoutTask(
                [weakTabsPattern = WeakPtr<TabsPattern>(tabsPattern)]() {
                    auto tabsPattern = weakTabsPattern.Upgrade();
                    CHECK_NULL_VOID(tabsPattern);
                    tabsPattern->StartSidebarCollapseSwitchAnimation();
                });
        } else {
            // Internal subdivision — breakpoint-driven display-mode switch: ensure
            // ALL components (both from-mode and to-mode) are visible so the
            // entering element can render during the animation. The entering
            // components were previously GONE because they belonged to the
            // non-active mode.
            auto fromMode = preDisplayMode.value();
            auto toMode = curDisplayMode;
            UpdateSideBarAndSideBarDividerVisibility(layoutWrapper, true);
            if (!keepMode) {
                UpdateTabBarAndDividerVisibility(layoutWrapper, true);
            } else {
                RefreshTabBarItemsDefaultVisibility(layoutWrapper);
            }
            UpdateBgMaskNodeVisibility(layoutWrapper, true);
            auto context = tabsNode->GetContext();
            CHECK_NULL_VOID(context);
            // Mark that the next layout pass should additionally measure/layout the entering
            // component (the one belonging to toMode) so it has geometry for the animation.
            // The pattern resets this flag after the animation-start layout pass.
            context->AddAfterLayoutTask(
                [weakTabsPattern = WeakPtr<TabsPattern>(tabsPattern), fromMode, toMode]() {
                    auto tabsPattern = weakTabsPattern.Upgrade();
                    CHECK_NULL_VOID(tabsPattern);
                    TAG_LOGI(AceLogTag::ACE_TABS, "Start Tabs displayMode change animation"
                        ", fromMode=%{public}d, toMode=%{public}d",
                        static_cast<int32_t>(fromMode), static_cast<int32_t>(toMode));
                    tabsPattern->StartDisplayModeSwitchAnimation(fromMode, toMode);
                });
        }
    } else {
        // Non-animate path: first layout, external animation active, or the re-entrant
        // layout inside either animation's closure (FlushUITasks; the corresponding
        // pattern flag is set so the animate path above is skipped). In the re-entrant
        // case, SetCurrentBarDisplayMode and FireBarDisplayModeChangeEvent are still
        // executed so the mode is updated and the developer callback fires at animation
        // start (matching Navigation's behavior), not at animation finish. This serves
        // both animation kinds uniformly — no internal subdivision is needed here:
        // visibility churn is suppressed for both by isReentrantDuringAnim, and
        // the "sidebar sliding out" transient is handled inside
        // MeasureInSideBarMode/LayoutOffsetListInSideBarMode.
        tabsPattern->SetCurrentBarDisplayMode(curDisplayMode);
        if (needUpdateVisibility) {
            UpdateSideBarAndSideBarDividerVisibility(layoutWrapper, curDisplayMode == TabBarDisplayMode::SIDEBAR);
            bool isBottomTopMode = curDisplayMode == TabBarDisplayMode::BOTTOMTABBAR ||
                curDisplayMode == TabBarDisplayMode::TOP_TABBAR;
            if (!keepMode) {
                UpdateTabBarAndDividerVisibility(layoutWrapper, isBottomTopMode);
            } else if (isBottomTopMode) {
                RefreshTabBarItemsDefaultVisibility(layoutWrapper);
            }
            UpdateBgMaskNodeVisibility(layoutWrapper,
                curDisplayMode == TabBarDisplayMode::BOTTOMTABBAR || curDisplayMode == TabBarDisplayMode::TOP_TABBAR);
        }
        if (firstLayout || displayModeChanged) {
            auto context = tabsNode->GetContext();
            CHECK_NULL_VOID(context);
            context->AddAfterLayoutTask([weakTabsPattern = WeakPtr<TabsPattern>(tabsPattern), curDisplayMode]() {
                auto tabsPattern = weakTabsPattern.Upgrade();
                CHECK_NULL_VOID(tabsPattern);
                tabsPattern->FireBarDisplayModeChangeEvent(curDisplayMode);
            });
        }
    }

    bool curIsDisableSwipe = tabsPattern->GetIsRealDisableSwipe();
    if (preIsDisableSwipe != curIsDisableSwipe) {
        auto context = tabsNode->GetContext();
        CHECK_NULL_VOID(context);
        context->AddAfterLayoutTask([weakTabsNode = WeakPtr(tabsNode)]() {
            auto tabsNode = weakTabsNode.Upgrade();
            CHECK_NULL_VOID(tabsNode);
            // for invoke TabsPattern::UpdateSwiperDisableSwipe again.
            tabsNode->MarkModifyDone();
            tabsNode->MarkDirtyNode();
        });
    }
    if (effectiveMode == TabBarDisplayMode::SIDEBAR) {
        MeasureInSideBarMode(layoutWrapper, layoutProperty, idealSize,
            shouldAnimate || isReentrantDuringAnim || keepMode || collapseAnimRequested || onCollapseBottomBarAnim);
        return;
    }

    auto childLayoutConstraint = layoutProperty->CreateChildConstraint();
    childLayoutConstraint.parentIdealSize = OptionalSizeF(idealSize);
    float dividerStrokeWidth = 0.0f;

    // The collapse button is a direct child of tabsNode and can be on screen
    // even in the bottom-tab-bar arrangement: in the collapsed-with-bottom-bar
    // state it is the expand entry. The helper no-ops when no button exists
    // (genuine bottom tab bar display), so call it unconditionally — e.g.
    // showSidebarControlButton flipping false->true re-creates the button in
    // the collapsed state and only this pass would give it geometry.
    MeasureCollapseButton(layoutWrapper, layoutProperty);
    bool hasActiveMiniBar = false;
    bool isTwoLineMiniBarMode = false;
    float miniBarReserveWidth = 0.0f;
    auto miniBarHandler = tabsPattern->GetMiniBarHandler();
    if (itemIndex_.miniBarIndex >= 0 && miniBarHandler && miniBarHandler->GetParameters().contentNode) {
        hasActiveMiniBar = true;
        const auto& miniBarParams = miniBarHandler->GetParameters();
        isTwoLineMiniBarMode = miniBarParams.barLayoutMode.value_or(TabsMiniBarLayoutMode::HORIZONTAL) !=
                               TabsMiniBarLayoutMode::HORIZONTAL;
        miniBarReserveWidth = miniBarHandler->GetTabBarHeightPx();
    }
    miniBarStrategy_ = MiniBarHandler::CalcLayoutStrategy(
        idealSize.Width(), hasActiveMiniBar, isTwoLineMiniBarMode);
    if (hasActiveMiniBar) {
        // Deferred on purpose: the after-layout task only applies the ≥840
        // force-expand / style restore in NORMAL mode (no animation), gated to
        // actual width changes.
        tabsPattern->ScheduleMiniBarWidthEnforce(idealSize.Width());
        miniBarHandler->ScheduleBarStyleReport();
    }
    // The MiniBar reserve shrinks the TabBar budget only: the MiniBar itself
    // measures with the full parent constraint and its own ideal width, and
    // the reserved budget never turns negative.
    auto tabBarLayoutConstraint = childLayoutConstraint;
    if (hasActiveMiniBar && miniBarStrategy_ == MiniBarLayoutStrategy::MINI_BAR_1 &&
        GreatNotEqual(miniBarReserveWidth, 0.0f)) {
        float sideMargin = floatingBarMargin_.value_or(FLOATING_BAR_MARGIN_16.ConvertToPx());
        float reservedMaxWidth = childLayoutConstraint.maxSize.Width() - miniBarReserveWidth -
            MiniBarHandler::GetSpacePx(idealSize.Width()) - sideMargin * 2.0f;
        tabBarLayoutConstraint.maxSize.SetWidth(std::max(reservedMaxWidth, 0.0f));
    }

    // Measure tab bar.
    SizeF tabBarSize = MeasureTabBar(layoutWrapper, tabBarLayoutConstraint);

    // Measure effect node.
    // Only measure effectNode when it actually exists — otherwise
    // GetOrCreateChildByIndex(effectIndex) may return a different child.
    if (tabsNode->HasEffectNode()) {
        auto effectWrapper = layoutWrapper->GetOrCreateChildByIndex(tabsNode->GetEffectNodeIndex());
        if (effectWrapper) {
            MeasureEffectNode(layoutProperty, effectWrapper, idealSize);
        }
    }

    // Measure backgroundMask node.
    MeasureBackgroundMask(layoutWrapper, idealSize, tabBarSize);

    MeasureMiniBar(layoutWrapper, childLayoutConstraint, idealSize);

    // Measure divider.
    auto dividerWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.dividerIndex);
    if (dividerWrapper) {
        dividerStrokeWidth = MeasureDivider(layoutProperty, dividerWrapper, idealSize);
    }

    auto computedMode = tabsPattern ? tabsPattern->GetComputedBarOverlapMode() : BarOverlapMode::STANDARD;
    bool barOverlap = (computedMode != BarOverlapMode::STANDARD) || isFloatingTopBar_;

    // Measure swiper.
    auto swiperWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.swiperIndex);
    if (swiperWrapper) {
        swiperWrapper->GetLayoutProperty()->UpdateLayoutDirection(layoutProperty->GetNonAutoLayoutDirection());
    }
    SizeF swiperSize;
    if (swiperWrapper && swiperWrapper->GetHostNode() && swiperWrapper->GetHostNode()->TotalChildCount() > 0) {
        swiperSize = MeasureSwiper(layoutProperty, swiperWrapper, idealSize, tabBarSize, dividerStrokeWidth);
    } else if (swiperWrapper && swiperWrapper->GetGeometryNode()) {
        swiperWrapper->GetGeometryNode()->SetFrameSize(SizeF());
    }

    auto paddingH = layoutProperty->CreatePaddingAndBorder().Width();
    auto paddingV = layoutProperty->CreatePaddingAndBorder().Height();
    bool isWidthNeedSetFrameWidth =
        layoutProperty->GetWidthAutoValue(false) ||
        widthLayoutPolicy_ == LayoutCalPolicy::FIX_AT_IDEAL_SIZE ||
        widthLayoutPolicy_ == LayoutCalPolicy::WRAP_CONTENT;
    bool isHeightNeedSetFrameWidth =
        layoutProperty->GetHeightAutoValue(false) ||
        heightLayoutPolicy_ == LayoutCalPolicy::FIX_AT_IDEAL_SIZE ||
        heightLayoutPolicy_ == LayoutCalPolicy::WRAP_CONTENT;
    // If the width or height is set to auto/FIX_AT_IDEAL_SIZE/WRAP_CONTENT, tabs need to reset frame size.
    if ((axis == Axis::VERTICAL) && isWidthNeedSetFrameWidth) {
        if (!barOverlap) {
            geometryNode->SetFrameWidth(tabBarSize.Width() + dividerStrokeWidth + swiperSize.Width() + paddingH);
        } else {
            geometryNode->SetFrameWidth(dividerStrokeWidth + swiperSize.Width() + paddingH);
        }
    } else if ((axis == Axis::HORIZONTAL) && isHeightNeedSetFrameWidth) {
        if (!barOverlap) {
            geometryNode->SetFrameHeight(tabBarSize.Height() + dividerStrokeWidth + swiperSize.Height() + paddingV);
        } else {
            geometryNode->SetFrameHeight(dividerStrokeWidth + swiperSize.Height() + paddingV);
        }
    }
    // Animation start layout (fromMode=BOTTOM → toMode=SIDEBAR): additionally measure the
    // entering sidebar + sidebarDivider with their target-mode sizes so they have geometry
    // for the enter animation.
    // Re-entrant layout during animation (now in toMode=BOTTOM): also measure the exiting
    // sidebar + sidebarDivider so they keep proper geometry while animating out.
    // Keep the exiting sidebar's geometry valid while it animates out in the
    // bottom-bar-arrangement layout.
    if (shouldAnimate || isReentrantDuringAnim || collapseAnimRequested || onCollapseBottomBarAnim) {
        MeasureSideBar(layoutWrapper, layoutProperty, idealSize);
        MeasureSideBarDivider(layoutWrapper, layoutProperty, idealSize);
    }
}

void TabsLayoutAlgorithm::LayoutInSideBarMode(LayoutWrapper* layoutWrapper)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(tabsNode);
    auto layoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(layoutProperty);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto sideBar = tabsPattern->GetSideBarNode();
    CHECK_NULL_VOID(sideBar);
    auto sideBarIndex = tabsNode->GetChildIndexById(sideBar->GetId());
    auto sideBarWrapper = layoutWrapper->GetOrCreateChildByIndex(sideBarIndex);
    CHECK_NULL_VOID(sideBarWrapper);
    auto sideBarDivider = tabsPattern->GetSideBarDividerNode();
    CHECK_NULL_VOID(sideBarDivider);
    auto sideBarDividerIndex = tabsNode->GetChildIndexById(sideBarDivider->GetId());
    auto sideBarDividerWrapper = layoutWrapper->GetOrCreateChildByIndex(sideBarDividerIndex);
    CHECK_NULL_VOID(sideBarDividerWrapper);
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto frameSize = geometryNode->GetFrameSize();
    auto swiperWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.swiperIndex);
    auto effectWrapper =
        tabsNode->HasEffectNode() ? layoutWrapper->GetChildByIndex(tabsNode->GetEffectNodeIndex()) : nullptr;
    if (!swiperWrapper || !sideBarDividerWrapper || !sideBarWrapper) {
        return;
    }

    // swiper sideBarDivider sideBar
    std::vector<OffsetF> offsetList = { OffsetF(), OffsetF(), OffsetF(), OffsetF() };
    if (frameSize.IsPositive()) {
        MinusPaddingToSize(layoutProperty->CreatePaddingAndBorder(), frameSize);
        offsetList = LayoutOffsetListInSideBarMode(layoutWrapper, sideBarWrapper, effectWrapper, frameSize);
    }

    auto swiperGeo = swiperWrapper->GetGeometryNode();
    if (swiperGeo) {
        swiperGeo->SetMarginFrameOffset(offsetList[SWIPER_INDEX]);
        swiperWrapper->Layout();
    }
    auto sideBarDividerGeo = sideBarDividerWrapper->GetGeometryNode();
    if (sideBarDividerGeo) {
        sideBarDividerGeo->SetMarginFrameOffset(offsetList[SIDEBAR_DIVIDER_INDEX]);
        sideBarDividerWrapper->Layout();
    }
    auto sideBarGeo = sideBarWrapper->GetGeometryNode();
    if (sideBarGeo) {
        sideBarGeo->SetMarginFrameOffset(offsetList[SIDEBAR_INDEX]);
        sideBarWrapper->Layout();
    }

    // Layout collapse button (top corner of tabsNode, independent of sidebar)
    LayoutCollapseButton(layoutWrapper, layoutProperty);
    if (measuringForAnimStart_ || tabsPattern->IsOnDisplayModeSwitchAnimation() ||
        tabsPattern->IsOnSidebarCollapseSwitchAnimation()) {
        // Animation-start or re-entrant layout: also layout the bottom-mode components
        // (tabbar + divider + effectNode + bgMaskNode) at their correct bottom-mode positions.
        LayoutBottomComponentsForAnimation(layoutWrapper, layoutProperty, tabsNode, geometryNode);
        LayoutBackgroundMask(layoutWrapper);
        measuringForAnimStart_ = false;
    } else if (effectWrapper) {
        bool keepMode = layoutProperty->GetKeepTabBarInSideBarValue(false);
        if (keepMode) {
            LayoutBottomComponentsForAnimation(layoutWrapper, layoutProperty, tabsNode, geometryNode);
        } else {
            auto geometryNode = effectWrapper->GetGeometryNode();
            CHECK_NULL_VOID(geometryNode);
            geometryNode->SetMarginFrameOffset(offsetList[EFFECT_NODE_INDEX]);
            effectWrapper->Layout();
        }
    }
}

void TabsLayoutAlgorithm::LayoutBottomComponentsForAnimation(LayoutWrapper* layoutWrapper,
    const RefPtr<TabsLayoutProperty>& layoutProperty, const RefPtr<TabsNode>& tabsNode,
    const RefPtr<GeometryNode>& geometryNode)
{
    auto tabBarWrapper = layoutWrapper->GetChildByIndex(itemIndex_.tabBarIndex);
    auto tabBarDividerWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.dividerIndex);
    auto effectWrapper = tabsNode->HasEffectNode()
        ? layoutWrapper->GetChildByIndex(tabsNode->GetEffectNodeIndex()) : nullptr;
    CHECK_NULL_VOID(tabBarWrapper);
    CHECK_NULL_VOID(tabBarDividerWrapper);

    auto frameSizeForBottom = geometryNode->GetFrameSize();
    std::vector<OffsetF> bottomOffsets = { OffsetF(), OffsetF(), OffsetF(), OffsetF() };
    if (frameSizeForBottom.IsPositive()) {
        MinusPaddingToSize(layoutProperty->CreatePaddingAndBorder(), frameSizeForBottom);
        bottomOffsets = LayoutOffsetList(layoutWrapper, tabBarWrapper, effectWrapper, frameSizeForBottom);
    }
    if (layoutProperty->GetNonAutoLayoutDirection() == TextDirection::RTL) {
        auto tabsWidth = geometryNode->GetFrameSize().Width();
        auto tabBarWidth = tabBarWrapper->GetGeometryNode()->GetMarginFrameSize().Width();
        auto& tabBarOffset = bottomOffsets[itemIndex_.tabBarIndex];
        tabBarOffset = OffsetF((tabsWidth - tabBarOffset.GetX() - tabBarWidth), tabBarOffset.GetY());
        auto dividerWidth = tabBarDividerWrapper->GetGeometryNode()->GetFrameSize().Width();
        auto& dividerOffset = bottomOffsets[itemIndex_.dividerIndex];
        dividerOffset = OffsetF((tabsWidth - dividerOffset.GetX() - dividerWidth), dividerOffset.GetY());
        if (effectWrapper) {
            auto effectWidth = effectWrapper->GetGeometryNode()->GetMarginFrameSize().Width();
            auto& effectOffset = bottomOffsets[itemIndex_.effectIndex];
            effectOffset = OffsetF((tabsWidth - effectOffset.GetX() - effectWidth), effectOffset.GetY());
        }
    }
    auto tabBarGeo = tabBarWrapper->GetGeometryNode();
    if (tabBarGeo) {
        tabBarGeo->SetMarginFrameOffset(bottomOffsets[itemIndex_.tabBarIndex]);
        tabBarWrapper->Layout();
    }
    auto tabBarDividerGeo = tabBarDividerWrapper->GetGeometryNode();
    if (tabBarDividerGeo) {
        tabBarDividerGeo->SetMarginFrameOffset(bottomOffsets[itemIndex_.dividerIndex]);
        tabBarDividerWrapper->Layout();
    }
    CHECK_NULL_VOID(effectWrapper);
    auto effectNodeGeo = effectWrapper->GetGeometryNode();
    if (effectNodeGeo) {
        effectNodeGeo->SetMarginFrameOffset(bottomOffsets[itemIndex_.effectIndex]);
        effectWrapper->Layout();
    }
}

void TabsLayoutAlgorithm::Layout(LayoutWrapper* layoutWrapper)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto frameSize = geometryNode->GetFrameSize();

    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(tabsNode);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto curDisplayMode = tabsPattern->GetCurrentBarDisplayMode().value_or(TabBarDisplayMode::BOTTOMTABBAR);
    if (curDisplayMode == TabBarDisplayMode::SIDEBAR) {
        LayoutInSideBarMode(layoutWrapper);
        return;
    }

    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    // Same as Measure: keep laying out the collapse button in the bottom-tab-bar
    // arrangement — in the collapsed-with-bottom-bar state it is the expand
    // entry, and a button (re-)created there must still be positioned.
    LayoutCollapseButton(layoutWrapper, layoutProperty);
    auto tabBarWrapper = layoutWrapper->GetChildByIndex(itemIndex_.tabBarIndex);
    auto dividerWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.dividerIndex);
    auto effectWrapper = tabsNode->HasEffectNode()
        ? layoutWrapper->GetChildByIndex(tabsNode->GetEffectNodeIndex()) : nullptr;
    auto swiperWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.swiperIndex);
    if (!tabBarWrapper || !dividerWrapper || !swiperWrapper) {
        return;
    }

    std::vector<OffsetF> offsetList = { OffsetF(), OffsetF(), OffsetF(), OffsetF() };
    if (frameSize.IsPositive()) {
        MinusPaddingToSize(layoutProperty->CreatePaddingAndBorder(), frameSize);
        offsetList = LayoutOffsetList(layoutWrapper, tabBarWrapper, effectWrapper, frameSize);
    }
    if (layoutProperty->GetNonAutoLayoutDirection() == TextDirection::RTL) {
        auto tabsWidth = geometryNode->GetFrameSize().Width();
        auto swiperWidth = swiperWrapper->GetGeometryNode()->GetFrameSize().Width();
        auto& swiperOffset = offsetList[itemIndex_.swiperIndex];
        swiperOffset = OffsetF((tabsWidth - swiperOffset.GetX() - swiperWidth), swiperOffset.GetY());
        auto dividerWidth = dividerWrapper->GetGeometryNode()->GetFrameSize().Width();
        auto& dividerOffset = offsetList[itemIndex_.dividerIndex];
        dividerOffset = OffsetF((tabsWidth - dividerOffset.GetX() - dividerWidth), dividerOffset.GetY());
        if (effectWrapper) {
            auto effectWidth = effectWrapper->GetGeometryNode()->GetMarginFrameSize().Width();
            auto& effectOffset = offsetList[itemIndex_.effectIndex];
            effectOffset = OffsetF((tabsWidth - effectOffset.GetX() - effectWidth), effectOffset.GetY());
        }
        auto tabBarWidth = tabBarWrapper->GetGeometryNode()->GetMarginFrameSize().Width();
        auto& tabBarOffset = offsetList[itemIndex_.tabBarIndex];
        tabBarOffset = OffsetF((tabsWidth - tabBarOffset.GetX() - tabBarWidth), tabBarOffset.GetY());
    }
    swiperWrapper->GetGeometryNode()->SetMarginFrameOffset(offsetList[itemIndex_.swiperIndex]);
    swiperWrapper->Layout();

    dividerWrapper->GetGeometryNode()->SetMarginFrameOffset(offsetList[itemIndex_.dividerIndex]);
    dividerWrapper->Layout();

    if (effectWrapper) {
        effectWrapper->GetGeometryNode()->SetMarginFrameOffset(offsetList[itemIndex_.effectIndex]);
        effectWrapper->Layout();
    }

    tabBarWrapper->GetGeometryNode()->SetMarginFrameOffset(offsetList[itemIndex_.tabBarIndex]);
    PositionMiniBar(layoutWrapper, tabBarWrapper);
    tabBarWrapper->Layout();

    LayoutMiniBar(layoutWrapper, tabBarWrapper);

    LayoutBackgroundMask(layoutWrapper);

    if (measuringForAnimStart_ || tabsPattern->IsOnDisplayModeSwitchAnimation() ||
        tabsPattern->IsSidebarCollapseSwitchRequested() ||
        tabsPattern->IsOnSidebarCollapseSwitchAnimation()) {
        LayoutSidebarForAnimation(layoutWrapper, layoutProperty, geometryNode);
        measuringForAnimStart_ = false;
    }

    auto host = layoutWrapper->GetHostNode();
    if (host) {
        auto tabsNode = AceType::DynamicCast<TabsNode>(host);
        if (tabsNode) {
            auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
            if (tabBar) {
                auto tabBarPattern = tabBar->GetPattern<TabBarPattern>();
                if (!tabBarPattern || !tabBarPattern->HasUserDefinedTranslate()) {
                    UpdateFloatingBarTransform(layoutWrapper);
                    ClampFloatingBarOffset(layoutWrapper);
                }
            }
        }
    }
}

void TabsLayoutAlgorithm::UpdateFloatingBarTransform(LayoutWrapper* layoutWrapper) const
{
    if (!isFloatingBar_ && !isFloatingTopBar_) {
        return;
    }
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabsPattern = host->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    if (tabsPattern->IsOnDisplayModeSwitchAnimation() ||
        tabsPattern->IsSidebarCollapseSwitchBusy() ||
        (isFloatingBar_ && tabsPattern->IsTabBarFollowingHand())) {
        return;
    }
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto tabBarWrapper = layoutWrapper->GetChildByIndex(itemIndex_.tabBarIndex);
    CHECK_NULL_VOID(tabBarWrapper);
    auto tabBar = tabBarWrapper->GetHostNode();
    CHECK_NULL_VOID(tabBar);
    auto renderContext = tabBar->GetRenderContext();
    CHECK_NULL_VOID(renderContext);

    std::optional<Dimension> offsetX;
    std::optional<Dimension> offsetY;
    bool isLocalizedOffsetX = false;
    if (isFloatingTopBar_) {
        auto style = layoutProperty->GetBarTopFloatingStyle();
        if (style.has_value()) {
            offsetX = style->offsetX;
            offsetY = style->offsetY;
            isLocalizedOffsetX = style->isLocalizedOffsetX;
        }
    } else {
        auto style = layoutProperty->GetBarFloatingStyle();
        if (style.has_value()) {
            offsetX = style->offsetX;
            offsetY = style->offsetY;
            isLocalizedOffsetX = style->isLocalizedOffsetX;
        }
    }
    auto tabsFrameSize = geometryNode->GetFrameSize();
    auto scaleProperty = ScaleProperty::CreateScaleProperty();
    double result = 0.0;
    float translateX = 0.0f;
    float translateY = 0.0f;
    if (offsetX.has_value() && offsetX->NormalizeToPx(scaleProperty.vpScale, scaleProperty.fpScale,
        scaleProperty.lpxScale, tabsFrameSize.Width(), result)) {
        translateX = static_cast<float>(result);
        if (isLocalizedOffsetX && layoutProperty->GetNonAutoLayoutDirection() == TextDirection::RTL) {
            translateX = -translateX;
        }
    }
    if (offsetY.has_value() && offsetY->NormalizeToPx(scaleProperty.vpScale, scaleProperty.fpScale,
        scaleProperty.lpxScale, tabsFrameSize.Height(), result)) {
        translateY = static_cast<float>(result);
    }
    renderContext->UpdateTransformTranslate({translateX, translateY, 0.0f});
    float scale = isFloatingTopBar_ ? 1.0f : tabsPattern->GetBaseFloatingScale();
    renderContext->UpdateTransformScale({scale, scale});
}

TabsLayoutAlgorithm::FloatingBarSafeBoundary
TabsLayoutAlgorithm::GetFloatingBarSafeBoundary(LayoutWrapper* layoutWrapper) const
{
    FloatingBarSafeBoundary boundary;
    CHECK_NULL_RETURN(layoutWrapper, boundary);
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_RETURN(host, boundary);
    auto pipeline = host->GetContext();
    CHECK_NULL_RETURN(pipeline, boundary);
    auto layoutProperty = layoutWrapper->GetLayoutProperty();
    CHECK_NULL_RETURN(layoutProperty, boundary);
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_RETURN(geometryNode, boundary);
    // 1. Developer-set safeAreaPadding (already in Tabs local coordinates).
    auto innerSafePadding = layoutProperty->GetOrCreateSafeAreaPadding();
    boundary.left = innerSafePadding.left.value_or(0.0f);
    boundary.right = innerSafePadding.right.value_or(0.0f);
    boundary.top = innerSafePadding.top.value_or(0.0f);
    boundary.bottom = innerSafePadding.bottom.value_or(0.0f);
    // 2. Tabs global frame rect (accumulate ancestor frame offsets).
    OffsetF tabsGlobalOffset = geometryNode->GetFrameRect().GetOffset();
    auto parent = host->GetAncestorNodeOfFrame(false);
    while (parent) {
        auto parentGeo = parent->GetGeometryNode();
        if (parentGeo) {
            tabsGlobalOffset += parentGeo->GetFrameRect().GetOffset();
        }
        parent = parent->GetAncestorNodeOfFrame(false);
    }
    float tabsGlobalLeft = tabsGlobalOffset.GetX();
    float tabsGlobalTop = tabsGlobalOffset.GetY();
    float tabsGlobalRight = tabsGlobalLeft + geometryNode->GetFrameSize().Width();
    float tabsGlobalBottom = tabsGlobalTop + geometryNode->GetFrameSize().Height();
    // 3. Container-modal title-bar avoidance.
    int32_t titleHeight = 0;
    if (pipeline->GetContainerCustomTitleVisible() || pipeline->GetContainerControlButtonVisible()) {
        titleHeight = pipeline->GetContainerModalTitleHeight();
    }
    if (titleHeight > 0 && LessNotEqual(tabsGlobalTop, static_cast<float>(titleHeight))) {
        boundary.top += static_cast<float>(titleHeight) - tabsGlobalTop;
    }
    // 4. expandSafeArea: mirror ExpandHelper (layout_wrapper.cpp). Inset::IsOverlapped
    //    is inlined (IsValid() && start <= pos <= end) because ace_kit is not linked.
    ApplyExpandSafeArea(boundary, layoutProperty, pipeline,
        tabsGlobalLeft, tabsGlobalTop, tabsGlobalRight, tabsGlobalBottom);
    boundary.left = std::max(0.0f, boundary.left);
    boundary.right = std::max(0.0f, boundary.right);
    boundary.top = std::max(0.0f, boundary.top);
    boundary.bottom = std::max(0.0f, boundary.bottom);
    return boundary;
}

void TabsLayoutAlgorithm::ApplyExpandSafeArea(FloatingBarSafeBoundary& boundary,
    const RefPtr<LayoutProperty>& layoutProperty, PipelineContext* pipeline,
    float tabsGlobalLeft, float tabsGlobalTop,
    float tabsGlobalRight, float tabsGlobalBottom) const
{
    const auto& opts = layoutProperty->GetSafeAreaExpandOpts();
    if (!opts || !opts->Expansive()) {
        return;
    }
    auto safeArea = pipeline->GetSafeArea();
    // TOP: expand = frame.Top() - safeArea.top_.start
    if ((opts->edges & SAFE_AREA_EDGE_TOP) && safeArea.top_.IsValid() &&
        GreatOrEqual(tabsGlobalTop, static_cast<float>(safeArea.top_.start)) &&
        LessOrEqual(tabsGlobalTop, static_cast<float>(safeArea.top_.end))) {
        boundary.expandTop = tabsGlobalTop - static_cast<float>(safeArea.top_.start);
        boundary.top += static_cast<float>(safeArea.top_.Length());
    }
    // BOTTOM: expand = safeArea.bottom_.end - frame.Bottom()
    if ((opts->edges & SAFE_AREA_EDGE_BOTTOM) && safeArea.bottom_.IsValid() &&
        GreatOrEqual(tabsGlobalBottom, static_cast<float>(safeArea.bottom_.start)) &&
        LessOrEqual(tabsGlobalBottom, static_cast<float>(safeArea.bottom_.end))) {
        boundary.expandBottom = static_cast<float>(safeArea.bottom_.end) - tabsGlobalBottom;
        boundary.bottom += static_cast<float>(safeArea.bottom_.Length());
    }
    // START: expand = frame.Left() - safeArea.left_.start
    if ((opts->edges & SAFE_AREA_EDGE_START) && safeArea.left_.IsValid() &&
        GreatOrEqual(tabsGlobalLeft, static_cast<float>(safeArea.left_.start)) &&
        LessOrEqual(tabsGlobalLeft, static_cast<float>(safeArea.left_.end))) {
        boundary.expandLeft = tabsGlobalLeft - static_cast<float>(safeArea.left_.start);
        boundary.left += static_cast<float>(safeArea.left_.Length());
    }
    // END: expand = safeArea.right_.end - frame.Right()
    if ((opts->edges & SAFE_AREA_EDGE_END) && safeArea.right_.IsValid() &&
        GreatOrEqual(tabsGlobalRight, static_cast<float>(safeArea.right_.start)) &&
        LessOrEqual(tabsGlobalRight, static_cast<float>(safeArea.right_.end))) {
        boundary.expandRight = static_cast<float>(safeArea.right_.end) - tabsGlobalRight;
        boundary.right += static_cast<float>(safeArea.right_.Length());
    }
}

void TabsLayoutAlgorithm::ClampFloatingBarOffset(LayoutWrapper* layoutWrapper) const
{
    if (!isFloatingBar_ && !isFloatingTopBar_) {
        return;
    }
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabsNode = AceType::DynamicCast<TabsNode>(host);
    CHECK_NULL_VOID(tabsNode);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto renderContext = tabBar->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    if (!renderContext->HasTransformTranslate()) {
        return;
    }
    auto translate = renderContext->GetTransformTranslate().value();
    float offsetX = translate.x.ConvertToPx();
    float offsetY = translate.y.ConvertToPx();
    auto tabBarGeo = tabBar->GetGeometryNode();
    auto tabsGeo = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(tabBarGeo);
    CHECK_NULL_VOID(tabsGeo);
    float barLeft = tabBarGeo->GetFrameOffset().GetX();
    float barTop = tabBarGeo->GetFrameOffset().GetY();
    float barWidth = tabBarGeo->GetFrameSize().Width();
    float barHeight = tabBarGeo->GetFrameSize().Height();
    float tabsWidth = tabsGeo->GetFrameSize().Width();
    float tabsHeight = tabsGeo->GetFrameSize().Height();

    auto boundary = GetFloatingBarSafeBoundary(layoutWrapper);

    float postTabsWidth = tabsWidth + boundary.expandLeft + boundary.expandRight;
    float postTabsHeight = tabsHeight + boundary.expandTop + boundary.expandBottom;

    float minOffsetX = std::max(-barLeft, boundary.left - barLeft);
    float maxOffsetX = std::min(postTabsWidth - barLeft - barWidth,
                                postTabsWidth - boundary.right - barLeft - barWidth);
    float minOffsetY = std::max(-barTop, boundary.top - barTop);
    float maxOffsetY = std::min(postTabsHeight - barTop - barHeight,
                                postTabsHeight - boundary.bottom - barTop - barHeight);

    float clampedX = std::clamp(offsetX, minOffsetX, std::max(minOffsetX, maxOffsetX));
    float clampedY = std::clamp(offsetY, minOffsetY, std::max(minOffsetY, maxOffsetY));

    if (!NearEqual(clampedX, offsetX) || !NearEqual(clampedY, offsetY)) {
        renderContext->UpdateTransformTranslate({clampedX, clampedY, 0.0f});
    }
}

void TabsLayoutAlgorithm::LayoutSidebarForAnimation(LayoutWrapper* layoutWrapper,
    const RefPtr<TabsLayoutProperty>& layoutProperty,
    const RefPtr<GeometryNode>& geometryNode)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(tabsNode);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto sideBar = tabsPattern->GetSideBarNode();
    auto sideBarDivider = tabsPattern->GetSideBarDividerNode();
    CHECK_NULL_VOID(sideBar);
    CHECK_NULL_VOID(sideBarDivider);
    auto sideBarIndex = tabsNode->GetChildIndexById(sideBar->GetId());
    auto sideBarWrapper = layoutWrapper->GetOrCreateChildByIndex(sideBarIndex);
    auto sideBarDividerIndex = tabsNode->GetChildIndexById(sideBarDivider->GetId());
    auto sideBarDividerWrapper = layoutWrapper->GetOrCreateChildByIndex(sideBarDividerIndex);
    CHECK_NULL_VOID(sideBarWrapper);
    CHECK_NULL_VOID(sideBarDividerWrapper);

    auto frameSizeForSideBar = geometryNode->GetFrameSize();
    if (!frameSizeForSideBar.IsPositive()) {
        return;
    }
    MinusPaddingToSize(layoutProperty->CreatePaddingAndBorder(), frameSizeForSideBar);
    auto effectWrapper =
        tabsNode->HasEffectNode() ? layoutWrapper->GetChildByIndex(tabsNode->GetEffectNodeIndex()) : nullptr;
    auto offsets = LayoutOffsetListInSideBarMode(layoutWrapper, sideBarWrapper, effectWrapper, frameSizeForSideBar);
    auto sideBarGeo = sideBarWrapper->GetGeometryNode();
    if (sideBarGeo) {
        sideBarGeo->SetMarginFrameOffset(offsets[SIDEBAR_INDEX]);
        sideBarWrapper->Layout();
    }
    auto sideBarDividerGeo = sideBarDividerWrapper->GetGeometryNode();
    if (sideBarDividerGeo) {
        sideBarDividerGeo->SetMarginFrameOffset(offsets[SIDEBAR_DIVIDER_INDEX]);
        sideBarDividerWrapper->Layout();
    }
}

void TabsLayoutAlgorithm::UpdateBarMargin(LayoutWrapper* layoutWrapper, OffsetF& barOffset) const
{
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto tabGeometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(tabGeometryNode);
    float barBottomMargin = FLOATING_BAR_BOTTOM_MARGIN.ConvertToPx();
    if (layoutProperty->HasBarFloatingStyle()) {
        auto barFloatingStyle = layoutProperty->GetBarFloatingStyleValue();
        if (barFloatingStyle.barBottomMargin.has_value() && barFloatingStyle.barBottomMargin->IsNonNegative()) {
            auto tabHeight = tabGeometryNode->GetFrameSize().Height();
            barBottomMargin = barFloatingStyle.barBottomMargin.value().ConvertToPxWithSize(tabHeight);
        }
    }
    auto tabWidth = tabGeometryNode->GetFrameSize().Width();
    auto floatingScaleEnabled = GreatOrEqual(tabWidth, BREAKPOINT_1140.ConvertToPx());
    if (floatingScaleEnabled) {
        auto tabBarWrapper = layoutWrapper->GetChildByIndex(itemIndex_.tabBarIndex);
        CHECK_NULL_VOID(tabBarWrapper);
        auto barGeometryNode = tabBarWrapper->GetGeometryNode();
        CHECK_NULL_VOID(barGeometryNode);
        auto barHeight = barGeometryNode->GetFrameSize().Height();
        barBottomMargin += (barHeight * (FLOATING_BAR_SCALE_ENLARGED - 1.0f) / COUNT_2);
    }

    barOffset -= OffsetF(0.0f, barBottomMargin);

    auto hostNode = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(hostNode);
    auto tabsPattern = hostNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    float margin = 0.0f;
    if (GreatOrEqual(tabWidth, BREAKPOINT_600.ConvertToPx())) {
        auto tabBarWrapper = layoutWrapper->GetChildByIndex(itemIndex_.tabBarIndex);
        CHECK_NULL_VOID(tabBarWrapper);
        auto barGeometryNode = tabBarWrapper->GetGeometryNode();
        CHECK_NULL_VOID(barGeometryNode);
        auto barWidth = barGeometryNode->GetFrameSize().Width();
        margin = std::min(floatingBarMargin_.value_or(margin), (tabWidth - barWidth) / COUNT_2);
        if (floatingScaleEnabled) {
            margin += (barWidth * (FLOATING_BAR_SCALE_ENLARGED - 1.0f) / COUNT_2);
        }
        tabsPattern->SetFloatingBarMargin(margin);
    } else {
        tabsPattern->SetFloatingBarMargin(std::nullopt);
    }

    tabsPattern->SetFloatingScaleEnabled(floatingScaleEnabled);
}

void TabsLayoutAlgorithm::UpdateTopBarMargin(LayoutWrapper* layoutWrapper, OffsetF& barOffset) const
{
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto tabGeometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(tabGeometryNode);
    float barTopMargin = FLOATING_BAR_TOP_MARGIN.ConvertToPx();
    auto barTopFloatingStyle = layoutProperty->GetBarTopFloatingStyle();
    if (barTopFloatingStyle.has_value() &&
        barTopFloatingStyle->barTopMargin.has_value() &&
        barTopFloatingStyle->barTopMargin->IsNonNegative()) {
        auto tabHeight = tabGeometryNode->GetFrameSize().Height();
        barTopMargin = barTopFloatingStyle->barTopMargin.value().ConvertToPxWithSize(tabHeight);
    }

    barOffset += OffsetF(0.0f, barTopMargin);
    auto tabsGeo = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(tabsGeo);
    auto tabsFrameSize = tabsGeo->GetMarginFrameSize();
    auto tabBarWrapper = layoutWrapper->GetChildByIndex(itemIndex_.tabBarIndex);
    CHECK_NULL_VOID(tabBarWrapper);
    auto tabBarGeo = tabBarWrapper->GetGeometryNode();
    CHECK_NULL_VOID(tabBarGeo);
    auto tabBarSize = tabBarGeo->GetMarginFrameSize();

    auto boundary = GetFloatingBarSafeBoundary(layoutWrapper);
    float effectiveTabsWidth = tabsFrameSize.Width() + boundary.expandLeft + boundary.expandRight;
    float effectiveTabsHeight = tabsFrameSize.Height() + boundary.expandTop + boundary.expandBottom;
    float minX = boundary.left;
    float maxX = effectiveTabsWidth - tabBarSize.Width() - boundary.right;
    float minY = boundary.top + barTopMargin;
    float maxY = effectiveTabsHeight - tabBarSize.Height() - boundary.bottom;
    if (LessNotEqual(maxX, minX)) {
        maxX = minX;
    }
    if (LessNotEqual(maxY, minY)) {
        maxY = minY;
    }
    if (LessNotEqual(barOffset.GetX(), minX)) {
        barOffset.SetX(minX);
    }
    if (GreatNotEqual(barOffset.GetX(), maxX)) {
        barOffset.SetX(maxX);
    }
    if (LessNotEqual(barOffset.GetY(), minY)) {
        barOffset.SetY(minY);
    }
    if (GreatNotEqual(barOffset.GetY(), maxY)) {
        barOffset.SetY(maxY);
    }
}

void TabsLayoutAlgorithm::LayoutBackgroundMask(LayoutWrapper* layoutWrapper)
{
    if (!isFloatingBar_ && !isFloatingTopBar_) {
        return;
    }
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    if (isFloatingTopBar_) {
        auto topStyle = layoutProperty->GetBarTopFloatingStyle();
        bool hasMask = topStyle.has_value() && topStyle->maskHeight.has_value() &&
            topStyle->maskHeight->IsNonNegative();
        if (!hasMask) {
            return;
        }
    }
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto frameSize = geometryNode->GetFrameSize();
    auto paddingOffset = layoutProperty->CreatePaddingAndBorder().Offset();
    auto axis = GetAxis(layoutWrapper);

    if (itemIndex_.bgMaskIndex < 0) {
        return;
    }
    auto bgMaskWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.bgMaskIndex);
    if (!bgMaskWrapper) {
        return;
    }
    auto bgMaskGeo = bgMaskWrapper->GetGeometryNode();
    auto bgMaskSize = bgMaskGeo ? bgMaskGeo->GetMarginFrameSize() : SizeF();
    if (bgMaskGeo) {
        if (isFloatingTopBar_) {
            bgMaskGeo->SetMarginFrameOffset(OffsetF(0.0f, paddingOffset.GetY()));
        } else {
            bgMaskGeo->SetMarginFrameOffset(OffsetF(0.0f,
                frameSize.CrossSize(axis) - bgMaskSize.CrossSize(axis) + paddingOffset.GetY()));
        }
    }
    bgMaskWrapper->Layout();
}

void TabsLayoutAlgorithm::CalcEffectNodeOffsetInSideBarMode(LayoutWrapper* layoutWrapper,
    const RefPtr<LayoutWrapper>& effectNodeWrapper, const SizeF& frameSize,
    const OffsetF& paddingOffset, std::vector<OffsetF>& offsetList) const
{
    CHECK_NULL_VOID(effectNodeWrapper);
    auto effectNodeGeometryNode = effectNodeWrapper->GetGeometryNode();
    CHECK_NULL_VOID(effectNodeGeometryNode);
    auto effectNodeFrameSize = effectNodeGeometryNode->GetMarginFrameSize();
    auto barPosition = GetBarPosition(layoutWrapper);
    if (barPosition == BarPosition::START) {
        offsetList[EFFECT_NODE_INDEX] = OffsetF(paddingOffset.GetX(), paddingOffset.GetY());
    } else {
        offsetList[EFFECT_NODE_INDEX] = OffsetF(paddingOffset.GetX(),
            frameSize.Height() - effectNodeFrameSize.Height() + paddingOffset.GetY());
    }
}

std::vector<OffsetF> TabsLayoutAlgorithm::LayoutOffsetListInSideBarMode(LayoutWrapper* layoutWrapper,
    const RefPtr<LayoutWrapper>& sideBarWrapper, const RefPtr<LayoutWrapper>& effectNodeWrapper,
    const SizeF& frameSize) const
{
    constexpr int32_t OFFSET_COUNT = 4;
    std::vector<OffsetF> offsetList(OFFSET_COUNT, OffsetF());
    CHECK_NULL_RETURN(layoutWrapper, offsetList);
    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_RETURN(tabsNode, offsetList);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_RETURN(tabsPattern, offsetList);
    auto sideBarGeometryNode = sideBarWrapper->GetGeometryNode();
    CHECK_NULL_RETURN(sideBarGeometryNode, offsetList);
    auto sideBarFrameSize = sideBarGeometryNode->GetMarginFrameSize();
    auto layoutProperty = DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, offsetList);
    // Use the measured side bar divider width (driven by Divider property).
    // Default is 0: when divider is not set/undefined/null, the sidebar divider is not shown.
    float dividerStrokeWidth = 0.0f;
    do {
        auto sideBarDivider = tabsPattern->GetSideBarDividerNode();
        CHECK_NULL_BREAK(sideBarDivider);
        auto sideBarDividerIndex = tabsNode->GetChildIndexById(sideBarDivider->GetId());
        if (sideBarDividerIndex < 0) {
            break;
        }
        auto sideBarDividerWrapper = layoutWrapper->GetOrCreateChildByIndex(sideBarDividerIndex);
        CHECK_NULL_BREAK(sideBarDividerWrapper);
        auto geo = sideBarDividerWrapper->GetGeometryNode();
        CHECK_NULL_BREAK(geo);
        dividerStrokeWidth = geo->GetMarginFrameSize().Width();
    } while (false);
    // The sidebar's layout slot is not (yet / anymore) part of the visual
    // layout: collapse-animating (on its way out) or expand-requested (pass-1
    // keeps the "from" full-width content; pass 2 squeezes it to the "to"
    // state) — the swiper is laid out at the padding origin with full width
    // (see the matching patch in MeasureInSideBarMode).
    bool sidebarSlotReleased = (tabsPattern->IsOnSidebarCollapseSwitchAnimation() &&
        tabsPattern->IsSidebarCollapseSwitchToCollapsed()) ||
        (tabsPattern->IsSidebarCollapseSwitchRequested() &&
            !tabsPattern->IsSidebarCollapseSwitchToCollapsed());
    auto sideBarPosition = layoutProperty->GetSidebarPositionValue(BarPosition::START);
    auto paddingOffset = layoutProperty->CreatePaddingAndBorder().Offset();
    // Apply the divider startMargin (top margin) to the vertical sidebar divider's Y offset.
    float dividerStartMarginPx = 0.0f;
    TabsItemDivider effectiveDivider;
    if (layoutProperty->HasSidebarDivider()) {
        effectiveDivider = layoutProperty->GetSidebarDividerValue();
    } else if (layoutProperty->HasDividerForSideBar()) {
        effectiveDivider = layoutProperty->GetDividerForSideBarValue();
    }
    if (!effectiveDivider.isNull && effectiveDivider.startMargin.Value() > 0.0f &&
        effectiveDivider.startMargin.Unit() != DimensionUnit::PERCENT) {
        dividerStartMarginPx = effectiveDivider.startMargin.ConvertToPx();
    }
    bool isRTL = layoutProperty->GetNonAutoLayoutDirection() == TextDirection::RTL;
    if ((!isRTL && sideBarPosition == BarPosition::START) || (isRTL && sideBarPosition == BarPosition::END)) {
        offsetList[SIDEBAR_INDEX] = paddingOffset;
        offsetList[SIDEBAR_DIVIDER_INDEX] = OffsetF(sideBarFrameSize.Width() + paddingOffset.GetX(),
            paddingOffset.GetY() + dividerStartMarginPx);
        offsetList[SWIPER_INDEX] = OffsetF(paddingOffset.GetX() + sideBarFrameSize.Width() + dividerStrokeWidth,
            paddingOffset.GetY());
    } else {
        auto style = layoutProperty->GetSidebarDisplayStyle().value_or(SidebarDisplayStyle::EMBED);
        if (style == SidebarDisplayStyle::DISPLACE) {
            offsetList[SWIPER_INDEX] = OffsetF(paddingOffset.GetX() - sideBarFrameSize.Width() - dividerStrokeWidth,
                paddingOffset.GetY());
        } else {
            offsetList[SWIPER_INDEX] = paddingOffset;
        }
        offsetList[SIDEBAR_INDEX] = OffsetF(frameSize.Width() - sideBarFrameSize.Width() + paddingOffset.GetX(),
            paddingOffset.GetY());
        offsetList[SIDEBAR_DIVIDER_INDEX] = OffsetF(frameSize.Width() - sideBarFrameSize.Width() - dividerStrokeWidth +
            paddingOffset.GetX(), paddingOffset.GetY() + dividerStartMarginPx);
    }
    if (sidebarSlotReleased) {
        offsetList[SWIPER_INDEX] = paddingOffset;
    }
    CalcEffectNodeOffsetInSideBarMode(layoutWrapper, effectNodeWrapper, frameSize, paddingOffset, offsetList);
    return offsetList;
}

// CalcMiniBarLayoutStrategy / ShouldSqueezeTabBarToRoundButton moved to MiniBarHandler.

void TabsLayoutAlgorithm::LayoutMiniBar(LayoutWrapper* layoutWrapper, const RefPtr<LayoutWrapper>& tabBarWrapper)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(tabsNode);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto handler = tabsPattern->GetMiniBarHandler();
    if (!handler || !isFloatingBar_ || itemIndex_.miniBarIndex < 0 ||
        miniBarStrategy_ == MiniBarLayoutStrategy::NONE) {
        return;
    }
    handler->Layout(layoutWrapper, miniBarStrategy_);
}

void TabsLayoutAlgorithm::PositionMiniBar(LayoutWrapper* layoutWrapper, const RefPtr<LayoutWrapper>& tabBarWrapper)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(tabsNode);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto handler = tabsPattern->GetMiniBarHandler();
    CHECK_NULL_VOID(handler);
    float floatingBarMargin = floatingBarMargin_.value_or(FLOATING_BAR_MARGIN_16.ConvertToPx());
    handler->SetLastTabBarFullWidthPx(tabBarFullWidth_);
    handler->Position(layoutWrapper, tabBarWrapper, miniBarStrategy_, floatingBarMargin, tabBarFullWidth_);
}

std::vector<OffsetF> TabsLayoutAlgorithm::LayoutOffsetList(
    LayoutWrapper* layoutWrapper, const RefPtr<LayoutWrapper>& tabBarWrapper,
    const RefPtr<LayoutWrapper>& effectNodeWrapper, const SizeF& frameSize) const
{
    std::vector<OffsetF> offsetList;
    OffsetF tabBarOffset;
    OffsetF dividerOffset;
    OffsetF swiperOffset;
    OffsetF effectOffset;
    auto axis = GetAxis(layoutWrapper);
    auto barPosition = GetBarPosition(layoutWrapper);
    auto divider = GetDivider(layoutWrapper);
    auto tabBarGeometryNode = tabBarWrapper->GetGeometryNode();
    auto effectNodeGeometryNode = effectNodeWrapper ? effectNodeWrapper->GetGeometryNode() : RefPtr<GeometryNode>();
    CHECK_NULL_RETURN(tabBarGeometryNode, offsetList);
    auto tabBarFrameSize = tabBarGeometryNode->GetMarginFrameSize();
    auto effectNodeFrameSize = effectNodeGeometryNode ? effectNodeGeometryNode->GetMarginFrameSize() : SizeF();
    auto dividerStrokeWidth = divider.isNull ? 0.0f : divider.strokeWidth.ConvertToPx();
    auto dividerStartMargin = divider.startMargin.ConvertToPx();
    auto layoutProperty = DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, offsetList);
    auto paddingOffset = layoutProperty->CreatePaddingAndBorder().Offset();
    auto host = layoutWrapper->GetHostNode();
    auto tabsPattern = host ? host->GetPattern<TabsPattern>() : nullptr;
    auto computedMode = tabsPattern ? tabsPattern->GetComputedBarOverlapMode() : BarOverlapMode::STANDARD;
    auto barOverlap = (computedMode != BarOverlapMode::STANDARD) || isFloatingTopBar_;

    if (axis == Axis::HORIZONTAL) {
        float barPosX = (frameSize.MainSize(axis) - tabBarFrameSize.MainSize(axis)) / 2 + paddingOffset.GetX();
        float effectPosX = (frameSize.MainSize(axis) - effectNodeFrameSize.MainSize(axis)) / 2 + paddingOffset.GetX();
        if (isFloatingTopBar_ || barPosition == BarPosition::START) {
            tabBarOffset = OffsetF(barPosX, paddingOffset.GetY());
            effectOffset = OffsetF(effectPosX, paddingOffset.GetY());
            dividerOffset = OffsetF(dividerStartMargin + paddingOffset.GetX(),
                tabBarFrameSize.CrossSize(axis) + paddingOffset.GetY());
            swiperOffset = barOverlap ? paddingOffset : OffsetF(paddingOffset.GetX(),
                tabBarFrameSize.CrossSize(axis) + dividerStrokeWidth + paddingOffset.GetY());
        } else {
            tabBarOffset = OffsetF(barPosX, frameSize.CrossSize(axis) -
                tabBarFrameSize.CrossSize(axis) + paddingOffset.GetY());
            effectOffset = OffsetF(effectPosX, frameSize.CrossSize(axis) -
                effectNodeFrameSize.CrossSize(axis) + paddingOffset.GetY());
            dividerOffset = OffsetF(dividerStartMargin + paddingOffset.GetX(), frameSize.CrossSize(axis) -
                tabBarFrameSize.CrossSize(axis) + paddingOffset.GetY() - dividerStrokeWidth);
            swiperOffset = paddingOffset;
        }
    } else {
        float barPosY = (frameSize.MainSize(axis) - tabBarFrameSize.MainSize(axis)) / 2 + paddingOffset.GetY();
        float effectPosY = (frameSize.MainSize(axis) - effectNodeFrameSize.MainSize(axis)) / 2 + paddingOffset.GetY();
        if (barPosition == BarPosition::START) {
            tabBarOffset = OffsetF(paddingOffset.GetX(), barPosY);
            effectOffset = OffsetF(paddingOffset.GetX(), effectPosY);
            dividerOffset = OffsetF(tabBarFrameSize.CrossSize(axis) + paddingOffset.GetX(),
                dividerStartMargin + paddingOffset.GetY());
            swiperOffset = barOverlap ? paddingOffset : OffsetF(tabBarFrameSize.CrossSize(axis) +
                paddingOffset.GetX() + dividerStrokeWidth, paddingOffset.GetY());
        } else {
            tabBarOffset = OffsetF(frameSize.CrossSize(axis) - tabBarFrameSize.CrossSize(axis) +
                paddingOffset.GetX(), barPosY);
            effectOffset = OffsetF(frameSize.CrossSize(axis) - effectNodeFrameSize.CrossSize(axis) +
                paddingOffset.GetX(), effectPosY);
            dividerOffset = OffsetF(frameSize.CrossSize(axis) - tabBarFrameSize.CrossSize(axis) +
                paddingOffset.GetX() - dividerStrokeWidth, dividerStartMargin + paddingOffset.GetY());
            swiperOffset = paddingOffset;
        }
    }
    offsetList.emplace_back(swiperOffset);
    if (itemIndex_.bgMaskIndex > 0) {
        offsetList.emplace_back(OffsetF());
    }
    offsetList.emplace_back(dividerOffset);
    if (isFloatingTopBar_) {
        UpdateTopBarMargin(layoutWrapper, tabBarOffset);
    } else if (isFloatingBar_) {
        UpdateBarMargin(layoutWrapper, tabBarOffset);
    }
    offsetList.emplace_back(tabBarOffset);
    offsetList.emplace_back(effectOffset);
    return offsetList;
}

BarPosition TabsLayoutAlgorithm::GetBarPosition(LayoutWrapper* layoutWrapper) const
{
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, BarPosition::START);
    return layoutProperty->GetTabBarPosition().value_or(BarPosition::START);
}

Axis TabsLayoutAlgorithm::GetAxis(LayoutWrapper* layoutWrapper) const
{
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, Axis::HORIZONTAL);
    return layoutProperty->GetAxis().value_or(Axis::HORIZONTAL);
}

TabsItemDivider TabsLayoutAlgorithm::GetDivider(LayoutWrapper* layoutWrapper) const
{
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    TabsItemDivider divider;
    CHECK_NULL_RETURN(layoutProperty, divider);
    return layoutProperty->GetDivider().value_or(divider);
}

float TabsLayoutAlgorithm::MeasureDivider(const RefPtr<TabsLayoutProperty>& layoutProperty,
    const RefPtr<LayoutWrapper>& dividerWrapper, const SizeF& idealSize)
{
    auto constraint = layoutProperty->GetLayoutConstraint();
    auto dividerIdealSize = CreateIdealSize(
        constraint.value(), Axis::HORIZONTAL, layoutProperty->GetMeasureType(MeasureType::MATCH_PARENT), true);
    TabsItemDivider defaultDivider;
    auto axis = layoutProperty->GetAxis().value_or(Axis::HORIZONTAL);
    auto parentWidth = idealSize.Width();
    auto parentHeight = idealSize.Height();
    auto divider = layoutProperty->GetDivider().value_or(defaultDivider);
    auto dividerStrokeWidth = divider.strokeWidth.ConvertToPx();
    auto dividerStartMargin = divider.startMargin.ConvertToPx();
    auto dividerEndMargin = divider.endMargin.ConvertToPx();

    if (axis == Axis::VERTICAL) {
        dividerIdealSize.SetWidth(dividerStrokeWidth);
        dividerIdealSize.SetHeight(parentHeight - dividerStartMargin - dividerEndMargin);
    } else if (axis == Axis::HORIZONTAL) {
        dividerIdealSize.SetWidth(parentWidth - dividerStartMargin - dividerEndMargin);
        dividerIdealSize.SetHeight(dividerStrokeWidth);
    }

    auto dividerLayoutConstraint = layoutProperty->CreateChildConstraint();
    dividerLayoutConstraint.selfIdealSize = OptionalSizeF(dividerIdealSize);
    dividerWrapper->Measure(dividerLayoutConstraint);

    return divider.isNull ? 0.0f : dividerStrokeWidth;
}

void TabsLayoutAlgorithm::MeasureEffectNode(const RefPtr<TabsLayoutProperty>& layoutProperty,
    const RefPtr<LayoutWrapper>& effectNodeWrapper, const SizeF& idealSize)
{
    auto constraint = layoutProperty->GetLayoutConstraint();
    
    auto effectNodeIdealSize = CreateIdealSize(
        constraint.value(), Axis::HORIZONTAL, layoutProperty->GetMeasureType(MeasureType::MATCH_PARENT), true);
    TabsEffectNodeOption defaultEffectNodeOption;
    auto axis = layoutProperty->GetAxis().value_or(Axis::HORIZONTAL);
    auto parentWidth = idealSize.Width();
    auto parentHeight = idealSize.Height();
    auto effectNodeOption = layoutProperty->GetEffectNodeOption().value_or(defaultEffectNodeOption);
    auto effectNodeWidth = effectNodeOption.strokeWidth.ConvertToPx();
    
    if (axis == Axis::VERTICAL) {
        effectNodeIdealSize.SetWidth(effectNodeWidth);
        effectNodeIdealSize.SetHeight(parentHeight);
    } else if (axis == Axis::HORIZONTAL) {
        effectNodeIdealSize.SetWidth(parentWidth);
        effectNodeIdealSize.SetHeight(effectNodeWidth);
    }
    
    auto effectNodeLayoutConstraint = layoutProperty->CreateChildConstraint();
    effectNodeLayoutConstraint.selfIdealSize = OptionalSizeF(effectNodeIdealSize);
    effectNodeWrapper->Measure(effectNodeLayoutConstraint);
}

SizeF TabsLayoutAlgorithm::MeasureSwiper(const RefPtr<TabsLayoutProperty>& layoutProperty,
    RefPtr<LayoutWrapper>& swiperWrapper, const SizeF& idealSize, const SizeF& tabBarSize, const float dividerWidth)
{
    auto axis = layoutProperty->GetAxis().value_or(Axis::HORIZONTAL);
    auto swiperHost = swiperWrapper->GetHostNode();
    auto swiperParent = swiperHost ? swiperHost->GetAncestorNodeOfFrame(false) : nullptr;
    auto tabsPattern = swiperParent ? swiperParent->GetPattern<TabsPattern>() : nullptr;
    auto computedMode = tabsPattern ? tabsPattern->GetComputedBarOverlapMode() : BarOverlapMode::STANDARD;
    auto barOverlap = (computedMode != BarOverlapMode::STANDARD) || isFloatingTopBar_;
    bool isSafeAreaPaddingMode = (computedMode == BarOverlapMode::SAFE_AREA_PADDING);
    auto barPosition = layoutProperty->GetTabBarPosition().value_or(BarPosition::START);

    /*
     * When the width or height of tabs are set to auto, WRAP_CONTENT, FIX_AT_IDEAL_SIZE,
     * the size of the tabs adaptive child nodes is required, but the constraints are different.
     *
     * 1. When set to auto, the maxSize of tabcontent is the idealsize of the tabs,
     *    and the maxSize of tabs will exceed the parent node size.
     *
     * 2. When set to WRAP_CONTENT,
     *    the maxSize of tabcontent should be tabs size minus the rest of the tabs node size,
     *    the maxSize of tabs is equal to the size of the parent node;
     *
     * 3. When set to FIX_AT_IDEAL_SIZE, there is no limit to the maxSize of tabcontent/tabs.
     */
    bool autoWidth = layoutProperty->GetWidthAutoValue(false) || IsWidthFixOrWrap();
    bool autoHeight = layoutProperty->GetHeightAutoValue(false) || IsHeightFixOrWrap();
    SizeF parentIdealSize = idealSize;
    auto childLayoutConstraint = layoutProperty->CreateChildConstraint();
    childLayoutConstraint.parentIdealSize = OptionalSizeF(idealSize);

    // If the width or height is set to FIX_AT_IDEAL_SIZE, the maxSize should be set to infinite.
    SetFixAtIdealSizeMaxSize(childLayoutConstraint);

    /*
     * If the width or height is set to WRAP_CONTENT,
     * the maxSize of tabs should be idealsize,
     * and the maxSize of tabcontent should be tabs size minus the rest of the tabs node size.
     */
    auto paddingWidth = layoutProperty->CreatePaddingAndBorder().Width();
    auto paddingHeight = layoutProperty->CreatePaddingAndBorder().Height();
    if (axis == Axis::HORIZONTAL) {
        if (!barOverlap) {
            auto idealHeight = idealSize.Height() - tabBarSize.Height() - dividerWidth;
            SetWrapContentMaxHeight(childLayoutConstraint, (idealHeight - paddingHeight));
            if (!autoHeight) {
                childLayoutConstraint.selfIdealSize.SetHeight(idealHeight);
            }
            childLayoutConstraint.selfIdealSize.SetWidth(idealSize.Width());
            parentIdealSize.SetHeight(idealHeight);
        } else {
            SetWrapContentMaxHeight(childLayoutConstraint, (idealSize.Height() - paddingHeight));
            if (!autoHeight) {
                childLayoutConstraint.selfIdealSize.SetHeight(idealSize.Height());
            }
            childLayoutConstraint.selfIdealSize.SetWidth(idealSize.Width());
            parentIdealSize.SetHeight(idealSize.Height());
        }
    } else if (axis == Axis::VERTICAL) {
        if (!barOverlap) {
            auto idealWidth = idealSize.Width() - tabBarSize.Width() - dividerWidth;
            SetWrapContentMaxWidth(childLayoutConstraint, (idealWidth - paddingWidth));
            if (!autoWidth) {
                childLayoutConstraint.selfIdealSize.SetWidth(idealWidth);
            }
            childLayoutConstraint.selfIdealSize.SetHeight(idealSize.Height());
            parentIdealSize.SetWidth(idealWidth);
        } else {
            SetWrapContentMaxWidth(childLayoutConstraint, (idealSize.Width() - paddingWidth));
            if (!autoWidth) {
                childLayoutConstraint.selfIdealSize.SetWidth(idealSize.Width());
            }
            childLayoutConstraint.selfIdealSize.SetHeight(idealSize.Height());
            parentIdealSize.SetWidth(idealSize.Width());
        }
    }
    childLayoutConstraint.parentIdealSize = OptionalSizeF(parentIdealSize);

    if (isSafeAreaPaddingMode) {
        float extraPadding = 0.0f;
        if (layoutProperty->HasBarFloatingStyle()) {
            float barBottomMargin = FLOATING_BAR_BOTTOM_MARGIN.ConvertToPx();
            auto barFloatingStyle = layoutProperty->GetBarFloatingStyleValue();
            if (barFloatingStyle.barBottomMargin.has_value() &&
                barFloatingStyle.barBottomMargin->IsNonNegative()) {
                barBottomMargin = barFloatingStyle.barBottomMargin.value()
                    .ConvertToPxWithSize(tabBarSize.Height());
            }
            extraPadding = barBottomMargin + SAFE_AREA_PADDING_EXTRA.ConvertToPx();
        } else if (isFloatingTopBar_) {
            float barTopMargin = FLOATING_BAR_TOP_MARGIN.ConvertToPx();
            auto barTopFloatingStyle = layoutProperty->GetBarTopFloatingStyle();
            if (barTopFloatingStyle.has_value() &&
                barTopFloatingStyle->barTopMargin.has_value() &&
                barTopFloatingStyle->barTopMargin->IsNonNegative()) {
                barTopMargin = barTopFloatingStyle->barTopMargin.value()
                    .ConvertToPxWithSize(tabBarSize.Height());
            }
            extraPadding = barTopMargin + SAFE_AREA_PADDING_TOP_EXTRA.ConvertToPx();
        }
        ApplySafeAreaPaddingForTabBar(swiperWrapper, tabBarSize, dividerWidth, axis, barPosition,
            extraPadding);
    } else {
        ResetSafeAreaPaddingForTabBar(swiperWrapper, axis, barPosition);
    }

    swiperWrapper->Measure(childLayoutConstraint);

    return swiperWrapper->GetGeometryNode()->GetMarginFrameSize();
}

void TabsLayoutAlgorithm::ApplySafeAreaPaddingForTabBar(RefPtr<LayoutWrapper>& swiperWrapper,
    const SizeF& tabBarSize, float dividerWidth, Axis axis, BarPosition barPosition, float extraPadding)
{
    auto swiperNode = swiperWrapper->GetHostNode();
    CHECK_NULL_VOID(swiperNode);
    auto swiperFrameNode = swiperNode;
    CHECK_NULL_VOID(swiperFrameNode);
    const auto& children = swiperFrameNode->GetChildren();
    for (const auto& child : children) {
        auto childFrameNode = AceType::DynamicCast<FrameNode>(child);
        auto childLayoutProperty = childFrameNode ? childFrameNode->GetLayoutProperty() : nullptr;
        auto tabContentPattern = childFrameNode ? childFrameNode->GetPattern<TabContentPattern>() : nullptr;
        if (!childFrameNode || !childLayoutProperty || !tabContentPattern) {
            continue;
        }
        const auto& existingPadding = childLayoutProperty->GetSafeAreaPaddingProperty();
        const auto& existingExpand = childLayoutProperty->GetSafeAreaExpandOpts();
        if (!tabContentPattern->IsSafeAreaPaddingAppliedByTabs()) {
            if (existingPadding) {
                tabContentPattern->SaveOriginalSafeAreaPadding(*existingPadding);
            }
            if (existingExpand) {
                tabContentPattern->SaveOriginalSafeAreaExpandOpts(*existingExpand);
            }
        }
        PaddingProperty safeAreaPadding = existingPadding ? *existingPadding : PaddingProperty();
        // Direction change (barPosition/axis) handling: when Tabs already applied
        // padding on the previous layout pass, the current property still carries
        // the values Tabs itself wrote for the OLD direction. Restore exactly the
        // edges Tabs owns to the user's original values (or remove them when the
        // user had none); edges Tabs does not own keep their current values so any
        // padding set by other mechanisms in the meantime is preserved.
        if (tabContentPattern->IsSafeAreaPaddingAppliedByTabs()) {
            RestoreTabsOwnedEdges(safeAreaPadding, tabContentPattern);
        }
        uint32_t expandEdges = SAFE_AREA_EDGE_NONE;
        if (axis == Axis::HORIZONTAL) {
            auto barSize = tabBarSize.Height() + dividerWidth + extraPadding;
            if (barPosition == BarPosition::START) {
                safeAreaPadding.top = CalcLength(barSize);
                expandEdges = SAFE_AREA_EDGE_TOP;
            } else {
                safeAreaPadding.bottom = CalcLength(barSize);
                expandEdges = SAFE_AREA_EDGE_BOTTOM;
            }
        } else {
            auto barSize = tabBarSize.Width() + dividerWidth + extraPadding;
            if (barPosition == BarPosition::START) {
                safeAreaPadding.left = CalcLength(barSize);
                expandEdges = SAFE_AREA_EDGE_START;
            } else {
                safeAreaPadding.right = CalcLength(barSize);
                expandEdges = SAFE_AREA_EDGE_END;
            }
        }
        childLayoutProperty->UpdateSafeAreaPadding(safeAreaPadding);
        SafeAreaExpandOpts expandOpts = { .type = SAFE_AREA_TYPE_SYSTEM, .edges = expandEdges };
        childLayoutProperty->UpdateSafeAreaExpandOpts(expandOpts);
        tabContentPattern->MarkSafeAreaPaddingAppliedByTabs();
        tabContentPattern->SaveAppliedSafeAreaEdgesByTabs(expandEdges);
        // The edge just written above always has a value; record it so the next
        // layout pass can tell user updates apart from Tabs' own writes.
        tabContentPattern->SaveAppliedSafeAreaValueByTabs(
            expandEdges == SAFE_AREA_EDGE_TOP ? safeAreaPadding.top.value()
            : expandEdges == SAFE_AREA_EDGE_BOTTOM ? safeAreaPadding.bottom.value()
            : expandEdges == SAFE_AREA_EDGE_START ? safeAreaPadding.left.value()
            : safeAreaPadding.right.value());
    }
}

// Restore original safeAreaPadding and expandSafeArea on TabContent nodes that were
// previously modified by ApplySafeAreaPaddingForTabBar. Only processes nodes where
// TabContentPattern::IsSafeAreaPaddingAppliedByTabs() is true, so nodes never touched
// by Tabs (e.g. user-set values) are not affected.
void TabsLayoutAlgorithm::ResetSafeAreaPaddingForTabBar(RefPtr<LayoutWrapper>& swiperWrapper,
    Axis axis, BarPosition barPosition)
{
    auto swiperNode = swiperWrapper->GetHostNode();
    CHECK_NULL_VOID(swiperNode);
    auto swiperFrameNode = swiperNode;
    CHECK_NULL_VOID(swiperFrameNode);
    const auto& children = swiperFrameNode->GetChildren();
    for (const auto& child : children) {
        auto childFrameNode = AceType::DynamicCast<FrameNode>(child);
        auto childLayoutProperty = childFrameNode ? childFrameNode->GetLayoutProperty() : nullptr;
        auto tabContentPattern = childFrameNode ? childFrameNode->GetPattern<TabContentPattern>() : nullptr;
        if (!childFrameNode || !childLayoutProperty || !tabContentPattern ||
            !tabContentPattern->IsSafeAreaPaddingAppliedByTabs()) {
            continue;
        }
        const auto& savedPadding = tabContentPattern->GetSavedSafeAreaPadding();
        if (savedPadding.has_value()) {
            childLayoutProperty->UpdateSafeAreaPadding(savedPadding.value());
        } else {
            childLayoutProperty->ResetSafeAreaPadding();
        }
        const auto& savedExpand = tabContentPattern->GetSavedSafeAreaExpandOpts();
        if (savedExpand.has_value()) {
            childLayoutProperty->UpdateSafeAreaExpandOpts(savedExpand.value());
        } else {
            SafeAreaExpandOpts noneOpts = { .type = SAFE_AREA_TYPE_NONE, .edges = SAFE_AREA_EDGE_NONE };
            childLayoutProperty->UpdateSafeAreaExpandOpts(noneOpts);
        }
        tabContentPattern->ResetSafeAreaPaddingAppliedByTabs();
    }
}

void TabsLayoutAlgorithm::MeasureBackgroundMask(
    LayoutWrapper* layoutWrapper, const SizeF& idealSize, const SizeF& tabBarSize)
{
    if (!isFloatingBar_ && !isFloatingTopBar_) {
        return;
    }
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto constraint = layoutProperty->GetLayoutConstraint();
    auto MaskNodeIdealSize = CreateIdealSize(
        constraint.value(), Axis::HORIZONTAL, layoutProperty->GetMeasureType(MeasureType::MATCH_PARENT), true);
    auto parentWidth = idealSize.Width();
    MaskNodeIdealSize.SetWidth(parentWidth);

    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    float tabWidth = geometryNode->GetMarginFrameSize().Width();
    float tabBarHeight = tabBarSize.Height();
    if (GreatOrEqual(tabWidth, BREAKPOINT_1140.ConvertToPx())) {
        tabBarHeight *= FLOATING_BAR_SCALE_ENLARGED;
    }

    if (itemIndex_.bgMaskIndex < 0) {
        return;
    }
    auto bgMaskWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.bgMaskIndex);
    if (!bgMaskWrapper) {
        return;
    }
    if (isFloatingTopBar_) {
        auto barTopFloatingStyle = layoutProperty->GetBarTopFloatingStyle();
        bool hasMask = barTopFloatingStyle.has_value() &&
            barTopFloatingStyle->maskHeight.has_value() &&
            barTopFloatingStyle->maskHeight->IsNonNegative();
        if (!hasMask) {
            if (bgMaskWrapper) {
                auto prop = bgMaskWrapper->GetLayoutProperty();
                if (prop) {
                    prop->UpdateVisibility(VisibleType::GONE);
                }
            }
            return;
        }
        auto tabGeometryNode = layoutWrapper->GetGeometryNode();
        CHECK_NULL_VOID(tabGeometryNode);
        auto tabHeight = tabGeometryNode->GetFrameSize().Height();
        float maskHeight = barTopFloatingStyle->maskHeight.value().ConvertToPxWithSize(tabHeight);
        maskHeight = std::min(maskHeight, idealSize.Height());
        MaskNodeIdealSize.SetHeight(maskHeight);
        auto maskConstraint = layoutProperty->CreateChildConstraint();
        maskConstraint.selfIdealSize = OptionalSizeF(MaskNodeIdealSize);
        bgMaskWrapper->Measure(maskConstraint);
    } else if (isFloatingBar_) {
        float maskHeight = FLOATING_BAR_BOTTOM_MARGIN.ConvertToPx() + tabBarHeight + BG_MASK_OVER_BAR.ConvertToPx();
        if (layoutProperty->HasBarFloatingStyle()) {
            auto tabGeometryNode = layoutWrapper->GetGeometryNode();
            CHECK_NULL_VOID(tabGeometryNode);
            auto tabHeight = tabGeometryNode->GetFrameSize().Height();
            auto barFloatingStyle = layoutProperty->GetBarFloatingStyleValue();
            if (barFloatingStyle.maskHeight.has_value() && barFloatingStyle.maskHeight->IsNonNegative()) {
                maskHeight = barFloatingStyle.maskHeight.value().ConvertToPxWithSize(tabHeight);
            } else {
                if (barFloatingStyle.barBottomMargin.has_value() && barFloatingStyle.barBottomMargin->IsNonNegative()) {
                    float barbottomMargin = barFloatingStyle.barBottomMargin.value().ConvertToPxWithSize(tabHeight);
                    maskHeight = barbottomMargin + tabBarHeight + BG_MASK_OVER_BAR.ConvertToPx();
                }
            }
        }
        maskHeight = std::min(maskHeight, idealSize.Height());
        MaskNodeIdealSize.SetHeight(maskHeight);
        auto maskConstraint = layoutProperty->CreateChildConstraint();
        maskConstraint.selfIdealSize = OptionalSizeF(MaskNodeIdealSize);
        bgMaskWrapper->Measure(maskConstraint);
    }
}

void TabsLayoutAlgorithm::MeasureMiniBar(
    LayoutWrapper* layoutWrapper, LayoutConstraintF childLayoutConstraint, const SizeF& idealSize)
{
    if (!isFloatingBar_ || itemIndex_.miniBarIndex < 0 ||
        miniBarStrategy_ == MiniBarLayoutStrategy::NONE) {
        return;
    }
    auto tabsNode = AceType::DynamicCast<TabsNode>(layoutWrapper->GetHostNode());
    CHECK_NULL_VOID(tabsNode);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto miniBarHandler = tabsPattern->GetMiniBarHandler();
    CHECK_NULL_VOID(miniBarHandler);
    miniBarHandler->Measure(layoutWrapper, childLayoutConstraint, idealSize);
}

// MeasureFoldedMiniBar / MeasureExpandedMiniBar moved to MiniBarHandler::MeasureFolded/MeasureExpanded.

SizeF TabsLayoutAlgorithm::MeasureTabBar(LayoutWrapper* layoutWrapper, LayoutConstraintF childLayoutConstraint)
{
    SizeF tabBarSize;
    auto tabBarWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex_.tabBarIndex);
    CHECK_NULL_RETURN(tabBarWrapper, tabBarSize);
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, tabBarSize);
    auto tabBarNode = tabBarWrapper->GetHostNode();
    CHECK_NULL_RETURN(tabBarNode, tabBarSize);
    auto tabBarRenderContext = tabBarNode->GetRenderContext();
    CHECK_NULL_RETURN(tabBarRenderContext, tabBarSize);

    if (!isFloatingBar_ && !isFloatingTopBar_) {
        // Clear the corresponding attributes when the floating state is disabled.
        // Must be done BEFORE the measure below; otherwise the tab bar is measured with the
        // stale floating padding (and the wrong result would be kept, since clearing it
        // afterwards does not trigger another layout pass).
        if (lastFloatingBar_ || lastFloatingTopBar_) {
            auto barLayoutProperty = tabBarNode->GetLayoutProperty();
            if (barLayoutProperty) {
                PaddingProperty padding;
                barLayoutProperty->UpdatePadding(padding);
            }
            BorderRadiusProperty radius;
            tabBarRenderContext->UpdateBorderRadius(radius);
            tabBarRenderContext->ResetBorderRadius();
            tabBarRenderContext->UpdateClipEdge(false);
        }
        tabBarWrapper->Measure(childLayoutConstraint);
        auto geometryNode = tabBarWrapper->GetGeometryNode();
        CHECK_NULL_RETURN(geometryNode, tabBarSize);
        return geometryNode->GetMarginFrameSize();
    }
    if (layoutWrapper->ConstraintChanged() && !isFloatingTopBar_) {
        auto hostNode = layoutWrapper->GetHostNode();
        CHECK_NULL_RETURN(hostNode, tabBarSize);
        auto tabsPattern = hostNode->GetPattern<TabsPattern>();
        CHECK_NULL_RETURN(tabsPattern, tabBarSize);
        tabsPattern->ResetTabBarFollowHandPosition();
    }

    auto barLayoutProperty = tabBarWrapper->GetLayoutProperty();
    CHECK_NULL_RETURN(barLayoutProperty, tabBarSize);
    auto constraint = barLayoutProperty->GetLayoutConstraint();
    float barHeight = FLOATING_BAR_HEIGHT.ConvertToPx();
    if (isFloatingTopBar_) {
        barHeight = FLOATING_BAR_TOP_HEIGHT.ConvertToPx();
        childLayoutConstraint.selfIdealSize.SetHeight(barHeight);
    } else if (layoutProperty->HasBarHeight()) {
        // User-set barHeight takes highest priority, let it flow through naturally
    } else if (isFloatingBar_ && miniBarStrategy_ != MiniBarLayoutStrategy::NONE) {
        barHeight = MINI_BAR_BAR_HEIGHT.ConvertToPx();
        childLayoutConstraint.selfIdealSize.SetHeight(barHeight);
    } else if (isFloatingBar_) {
        // Adaptive bottom floating bar height: per-tier height when adaptiveTabItemLayout is enabled and horizontal-mode holds; otherwise default FLOATING_BAR_HEIGHT.
        auto adaptiveHeight = CalcAdaptiveFloatingBarHeight(layoutWrapper);
        if (adaptiveHeight.has_value()) {
            barHeight = adaptiveHeight.value();
            childLayoutConstraint.selfIdealSize.SetHeight(barHeight);
        } else if (!constraint || !constraint->selfIdealSize.Height().has_value()) {
            childLayoutConstraint.selfIdealSize.SetHeight(FLOATING_BAR_HEIGHT.ConvertToPx());
        } else {
            barHeight = constraint->selfIdealSize.Height().value();
        }
    } else if (!constraint || !constraint->selfIdealSize.Height().has_value()) {
        childLayoutConstraint.selfIdealSize.SetHeight(FLOATING_BAR_HEIGHT.ConvertToPx());
    } else {
        barHeight = constraint->selfIdealSize.Height().value();
    }

    if (isFloatingTopBar_) {
        PaddingProperty padding;
        padding.SetEdges(CalcLength(FLOATING_BAR_TOP_BAR_MARGIN_H), CalcLength(FLOATING_BAR_TOP_BAR_MARGIN_H),
            CalcLength(FLOATING_BAR_PADDING_4), CalcLength(FLOATING_BAR_PADDING_4));
        barLayoutProperty->UpdatePadding(padding);
    } else if (barLayoutProperty && GreatNotEqual(barHeight, FLOATING_BAR_PADDING_4.ConvertToPx() * COUNT_2)) {
        PaddingProperty padding;
        padding.SetEdges(CalcLength(FLOATING_BAR_PADDING_12), CalcLength(FLOATING_BAR_PADDING_12),
            CalcLength(FLOATING_BAR_PADDING_4), CalcLength(FLOATING_BAR_PADDING_4));
        barLayoutProperty->UpdatePadding(padding);
    }

    if (layoutProperty->HasBarWidth() && layoutProperty->GetBarWidthValue().IsNonNegative()) {
        tabBarWrapper->Measure(childLayoutConstraint);
        auto barGeometry = tabBarWrapper->GetGeometryNode();
        float measuredWidth = barGeometry ? barGeometry->GetMarginFrameSize().Width() : 0.0f;
        tabBarFullWidth_ = measuredWidth;
        auto hostNode = layoutWrapper->GetHostNode();
        auto tabsPattern = hostNode ? hostNode->GetPattern<TabsPattern>() : nullptr;
        auto miniBarHandler = tabsPattern ? tabsPattern->GetMiniBarHandler() : nullptr;
        if (miniBarHandler &&
            miniBarHandler->ShouldSqueezeToRoundButton(measuredWidth, barItemSize_, miniBarStrategy_)) {
            float tabFoldProgress = miniBarHandler->GetTabFoldProgress();
            float squeezedWidth = measuredWidth + (barHeight - measuredWidth) * tabFoldProgress;
            childLayoutConstraint.selfIdealSize.SetWidth(squeezedWidth);
            tabBarWrapper->Measure(childLayoutConstraint);
        }
    } else if (isFloatingTopBar_) {
        float tabWidth = layoutWrapper->GetGeometryNode()->GetMarginFrameSize().Width();
        auto barTopFloatingStyle = layoutProperty->GetBarTopFloatingStyle();
        float barSideMargin = 0.0f;
        if (barTopFloatingStyle.has_value() && barTopFloatingStyle->barSideMargin.has_value() &&
            barTopFloatingStyle->barSideMargin->IsNonNegative()) {
            barSideMargin = barTopFloatingStyle->barSideMargin.value().ConvertToPxWithSize(tabWidth);
        } else {
            float breakpoint600 = BREAKPOINT_600.ConvertToPx();
            float breakpoint840 = BREAKPOINT_840.ConvertToPx();
            if (LessNotEqual(tabWidth, breakpoint600)) {
                barSideMargin = FLOATING_BAR_MARGIN_16.ConvertToPx();
            } else if (LessNotEqual(tabWidth, breakpoint840)) {
                barSideMargin = FLOATING_BAR_MARGIN_24.ConvertToPx();
            } else {
                barSideMargin = FLOATING_BAR_MARGIN_32.ConvertToPx();
            }
        }
        float gridMaxWidth = CalcTopBarGridMaxWidth(tabWidth, barSideMargin);
        auto innerSafePadding = layoutProperty->GetOrCreateSafeAreaPadding();
        float safeMaxWidth = tabWidth - innerSafePadding.left.value_or(0.0f) - innerSafePadding.right.value_or(0.0f);
        gridMaxWidth = std::min(gridMaxWidth, safeMaxWidth);
        if (barTopFloatingStyle.has_value()) {
            if (barTopFloatingStyle->maxWidth.has_value() &&
                barTopFloatingStyle->maxWidth->IsNonNegative()) {
                float maxWidthPx = barTopFloatingStyle->maxWidth.value().ConvertToPxWithSize(tabWidth);
                gridMaxWidth = std::min(gridMaxWidth, maxWidthPx);
            }
            if (barTopFloatingStyle->barWidth.has_value() &&
                barTopFloatingStyle->barWidth->IsNonNegative()) {
                float barWidthPx = barTopFloatingStyle->barWidth.value().ConvertToPxWithSize(tabWidth);
                childLayoutConstraint.selfIdealSize.SetWidth(std::min(barWidthPx, gridMaxWidth));
                tabBarWrapper->Measure(childLayoutConstraint);
            } else {
                childLayoutConstraint.maxSize.SetWidth(gridMaxWidth);
                childLayoutConstraint.selfIdealSize.SetWidth(std::nullopt);
                tabBarWrapper->Measure(childLayoutConstraint);
            }
        } else {
            childLayoutConstraint.maxSize.SetWidth(gridMaxWidth);
            childLayoutConstraint.selfIdealSize.SetWidth(std::nullopt);
            tabBarWrapper->Measure(childLayoutConstraint);
        }
    } else {
        std::optional<float> calcBarWidth = CalcFloatingBarWidth(layoutWrapper, barHeight);
        if (calcBarWidth.has_value()) {
            float finalWidth = calcBarWidth.value();
            if (isFloatingBar_ && layoutProperty->HasBarFloatingStyle()) {
                auto barFloatingStyle = layoutProperty->GetBarFloatingStyleValue();
                auto tabWidth = layoutWrapper->GetGeometryNode()->GetMarginFrameSize().Width();
                float maxWidthPx = 0.0f;
                bool hasMaxWidth = false;
                if (barFloatingStyle.maxWidth.has_value() && barFloatingStyle.maxWidth->IsNonNegative()) {
                    maxWidthPx = barFloatingStyle.maxWidth.value().ConvertToPxWithSize(tabWidth);
                    hasMaxWidth = true;
                } else if (barFloatingStyle.adaptiveTabItemLayout.value_or(false)) {
                    // Default maxWidth for the adaptive bottom floating bar (536vp).
                    maxWidthPx = ADAPTIVE_DEFAULT_MAX_WIDTH.ConvertToPxWithSize(tabWidth);
                    hasMaxWidth = true;
                }
                if (hasMaxWidth) {
                    // Tier 2 (>1140vp) scales maxWidth by 1.15, matching the tier-2 scaling in UpdateAdaptiveTabItemLayout.
                    float breakpoint1140 = ADAPTIVE_BREAKPOINT_1140_VP.ConvertToPx();
                    float tabsHeight = layoutWrapper->GetGeometryNode()->GetMarginFrameSize().Height();
                    if (GreatOrEqual(tabWidth, breakpoint1140) &&
                        LessNotEqual(tabsHeight / std::max(tabWidth, 1.0f), ADAPTIVE_WIDTH_HEIGHT_RATIO)) {
                        maxWidthPx *= ADAPTIVE_TIER2_SCALE;
                    }
                    finalWidth = std::min(finalWidth, maxWidthPx);
                }
            }
            if (miniBarStrategy_ != MiniBarLayoutStrategy::NONE) {
                finalWidth = std::min(finalWidth, childLayoutConstraint.maxSize.Width());
            }
            tabBarFullWidth_ = finalWidth;
            auto hostNode = layoutWrapper->GetHostNode();
            auto tabsPattern = hostNode ? hostNode->GetPattern<TabsPattern>() : nullptr;
            auto miniBarHandler = tabsPattern ? tabsPattern->GetMiniBarHandler() : nullptr;
            if (miniBarHandler &&
                miniBarHandler->ShouldSqueezeToRoundButton(finalWidth, barItemSize_, miniBarStrategy_)) {
                float tabFoldProgress = miniBarHandler->GetTabFoldProgress();
                finalWidth = finalWidth + (barHeight - finalWidth) * tabFoldProgress;
            }
            childLayoutConstraint.selfIdealSize.SetWidth(finalWidth);
        }
        tabBarWrapper->Measure(childLayoutConstraint);
    }
    auto geometryNode = tabBarWrapper->GetGeometryNode();
    CHECK_NULL_RETURN(geometryNode, tabBarSize);
    tabBarSize = geometryNode->GetMarginFrameSize();

    BorderRadiusProperty radius;
    radius.SetRadius(Dimension(tabBarSize.Height() / COUNT_2));
    tabBarRenderContext->UpdateBorderRadius(radius);
    tabBarRenderContext->UpdateClipEdge(true);

    return tabBarSize;
}

std::optional<float> TabsLayoutAlgorithm::CalcAdaptiveFloatingBarHeight(LayoutWrapper* layoutWrapper) const
{
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, std::nullopt);
    auto barFloatingStyle = layoutProperty->GetBarFloatingStyle();
    if (!barFloatingStyle.has_value() || !barFloatingStyle->adaptiveTabItemLayout.value_or(false)) {
        return std::nullopt;
    }
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_RETURN(geometryNode, std::nullopt);
    float tabsWidth = geometryNode->GetMarginFrameSize().Width();
    float tabsHeight = geometryNode->GetMarginFrameSize().Height();
    if (LessOrEqual(tabsWidth, 0.0f) || LessOrEqual(tabsHeight, 0.0f)) {
        return std::nullopt;
    }
    float breakpoint600 = ADAPTIVE_BREAKPOINT_600_VP.ConvertToPx();
    float breakpoint840 = ADAPTIVE_BREAKPOINT_840_VP.ConvertToPx();
    float breakpoint1140 = ADAPTIVE_BREAKPOINT_1140_VP.ConvertToPx();
    // Horizontal mode: height/width < 0.8 and width >= 600vp; per-tier height applies.
    bool isHorizontalMode = LessNotEqual(tabsHeight / tabsWidth, ADAPTIVE_WIDTH_HEIGHT_RATIO) &&
                            GreatOrEqual(tabsWidth, breakpoint600);
    if (!isHorizontalMode) {
        return std::nullopt;
    }
    float height = 0.0f;
    if (LessNotEqual(tabsWidth, breakpoint840)) {
        height = ADAPTIVE_BAR_HEIGHT_TIER0_VP.ConvertToPx();
    } else if (LessNotEqual(tabsWidth, breakpoint1140)) {
        height = ADAPTIVE_BAR_HEIGHT_TIER1_VP.ConvertToPx();
    } else {
        height = ADAPTIVE_BAR_HEIGHT_TIER1_VP.ConvertToPx() * ADAPTIVE_TIER2_SCALE;
    }
    return height;
}

std::optional<float> TabsLayoutAlgorithm::CalcFloatingBarWidth(LayoutWrapper* layoutWrapper, float barHeight)
{
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_RETURN(geometryNode, std::nullopt);
    float tabsWidth = geometryNode->GetMarginFrameSize().Width();
    float tabsHeight = geometryNode->GetMarginFrameSize().Height();

    auto devBarWidth = ParseBarWidthAndMargin(layoutWrapper, tabsWidth, tabsHeight);

    if (miniBarStrategy_ == MiniBarLayoutStrategy::NONE) {
        // Plain floating bar without a MiniBar: legacy default widths, the
        // MiniBar width model must not change this behavior.
        if (devBarWidth.has_value()) {
            return devBarWidth;
        }
        return CalcLegacyFloatingBarWidth(tabsWidth, tabsHeight, barHeight);
    }

    auto hostNode = layoutWrapper->GetHostNode();
    auto tabsPattern = hostNode ? hostNode->GetPattern<TabsPattern>() : nullptr;
    auto handler = tabsPattern ? tabsPattern->GetMiniBarHandler() : nullptr;
    CHECK_NULL_RETURN(handler, CalcLegacyFloatingBarWidth(tabsWidth, tabsHeight, barHeight));
    return handler->CalcFloatingBarWidth(tabsWidth, tabsHeight, barHeight, barItemSize_,
        floatingBarMargin_.value_or(0.0f), devBarWidth);
}

std::optional<float> TabsLayoutAlgorithm::CalcLegacyFloatingBarWidth(
    float tabsWidth, float tabsHeight, float barHeight)
{
    // Count-based defaults for a plain floating bar without a MiniBar.
    float breakpoint600 = BREAKPOINT_600.ConvertToPx();
    float breakpoint840 = BREAKPOINT_840.ConvertToPx();
    if (barItemSize_ <= COUNT_2) {
        return LessNotEqual(tabsWidth, breakpoint600) ? COUNT_2_MINIMUM.ConvertToPx()
            : COUNT_2_MAXIMUM.ConvertToPx();
    }

    if (barItemSize_ == COUNT_3) {
        return LessNotEqual(tabsWidth, breakpoint600) ? COUNT_3_MINIMUM.ConvertToPx()
            : COUNT_3_MAXIMUM.ConvertToPx();
    }

    barHeight = std::min(barHeight, tabsHeight);
    float sideMargin = floatingBarMargin_.value_or(0.0f);
    if (barItemSize_ < COUNT_4) {
        return std::nullopt;
    }
    float width = 0.0f;
    if (LessNotEqual(tabsWidth, breakpoint600)) {
        width = tabsWidth - COUNT_2 * sideMargin;
    } else if (LessNotEqual(tabsWidth, breakpoint840)) {
        width = tabsWidth - COUNT_2 * (sideMargin + FLOATING_BAR_SPACING_12.ConvertToPx() + barHeight);
    } else {
        width = (tabsWidth / COUNT_2 - COUNT_2 * sideMargin) * COUNT_2;
    }
    float maximum = barItemSize_ == COUNT_4 ? COUNT_4_MAXIMUM.ConvertToPx() : COUNT_5_MAXIMUM.ConvertToPx();
    return std::clamp(width, 0.0f, static_cast<float>(maximum));
}

std::optional<float> TabsLayoutAlgorithm::ParseBarWidthAndMargin(
    LayoutWrapper* layoutWrapper, float tabsWidth, float tabsHeight)
{
    auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, std::nullopt);
    auto barFloatingStyle = layoutProperty->GetBarFloatingStyle();

    float breakpoint440 = BREAKPOINT_440.ConvertToPx();
    float breakpoint600 = BREAKPOINT_600.ConvertToPx();
    float breakpoint840 = BREAKPOINT_840.ConvertToPx();
    // Margin calculate.
    if (LessNotEqual(tabsWidth, breakpoint600)) {
        floatingBarMargin_ = FLOATING_BAR_MARGIN_16.ConvertToPx();
    } else if (LessNotEqual(tabsWidth, breakpoint840)) {
        floatingBarMargin_ = FLOATING_BAR_MARGIN_24.ConvertToPx();
    } else {
        floatingBarMargin_ = FLOATING_BAR_MARGIN_32.ConvertToPx();
    }

    if (!barFloatingStyle.has_value()) {
        return std::nullopt;
    }
    // The values actively set by the interface take priority in taking effect.
    if (barFloatingStyle->barSideMargin.has_value() && barFloatingStyle->barSideMargin->IsNonNegative()) {
        floatingBarMargin_ = barFloatingStyle->barSideMargin.value().ConvertToPxWithSize(tabsWidth);
    }

    if (LessNotEqual(tabsWidth, breakpoint440) && barFloatingStyle->smallBarWidth.has_value() &&
        barFloatingStyle->smallBarWidth->IsNonNegative()) {
        return barFloatingStyle->smallBarWidth.value().ConvertToPxWithSize(tabsWidth);
    }

    bool displayRatioGreaterThan08 = NearZero(tabsWidth) ? true : GreatNotEqual(tabsHeight / tabsWidth, 0.8);
    bool isMediumWidth = (GreatOrEqual(tabsWidth, breakpoint440) && LessNotEqual(tabsWidth, breakpoint600)) ||
                         (!displayRatioGreaterThan08 && GreatOrEqual(tabsWidth, breakpoint600) &&
                             LessNotEqual(tabsWidth, breakpoint840));
    if (isMediumWidth && barFloatingStyle->mediumBarWidth.has_value() &&
        barFloatingStyle->mediumBarWidth->IsNonNegative()) {
        return barFloatingStyle->mediumBarWidth.value().ConvertToPxWithSize(tabsWidth);
    }

    bool isLargeWidth =
        GreatOrEqual(tabsWidth, breakpoint840) ||
        (displayRatioGreaterThan08 && GreatOrEqual(tabsWidth, breakpoint600) && LessNotEqual(tabsWidth, breakpoint840));
    if (isLargeWidth && barFloatingStyle->largeBarWidth.has_value() &&
        barFloatingStyle->largeBarWidth->IsNonNegative()) {
        return barFloatingStyle->largeBarWidth.value().ConvertToPxWithSize(tabsWidth);
    }

    return std::nullopt;
}

float TabsLayoutAlgorithm::CalcTopBarGridMaxWidth(float tabWidth, float barSideMargin)
{
    float breakpoint600 = BREAKPOINT_600.ConvertToPx();
    float breakpoint840 = BREAKPOINT_840.ConvertToPx();
    float margin = barSideMargin;
    float gutter = 0.0f;
    int32_t cols = 0;
    int32_t occupy = 0;
    if (LessNotEqual(tabWidth, breakpoint600)) {
        gutter = GRID_GUTTER_8.ConvertToPx();
        cols = GRID_COLS_4;
        occupy = GRID_OCCUPY_4;
    } else if (LessNotEqual(tabWidth, breakpoint840)) {
        gutter = GRID_GUTTER_12.ConvertToPx();
        cols = GRID_COLS_8;
        occupy = GRID_OCCUPY_8;
    } else {
        gutter = GRID_GUTTER_16.ConvertToPx();
        cols = GRID_COLS_12;
        occupy = GRID_OCCUPY_10;
    }
    float usableWidth = tabWidth - COUNT_2 * margin;
    if (cols <= 0) {
        return usableWidth;
    }
    float columnWidth = (usableWidth - (cols - 1) * gutter) / cols;
    float maxWidth = columnWidth * occupy + (occupy - 1) * gutter;
    return maxWidth;
}
} // namespace OHOS::Ace::NG
