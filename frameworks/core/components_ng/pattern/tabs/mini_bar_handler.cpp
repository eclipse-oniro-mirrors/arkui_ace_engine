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

#include "core/components_ng/pattern/tabs/mini_bar_handler.h"

#include <algorithm>

#include "base/thread/task_executor.h"
#include "base/utils/utils.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/layout/layout_algorithm.h"
#include "core/components_ng/layout/layout_wrapper.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/swiper/swiper_pattern.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_controller.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/property/border_property.h"
#include "core/components_ng/property/layout_constraint.h"
#include "core/components_ng/render/animation_utils.h"
#include "core/components_ng/render/render_context.h"
#include "core/components/common/properties/shadow.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {
struct MiniBarPositionContext {
    GeometryNode* tabBarGeo = nullptr;
    GeometryNode* miniBarGeo = nullptr;
    RefPtr<MiniBarHandler> handler;
    SizeF frameSize;
    bool isRtl = false;
    SizeF tabBarSize;
    SizeF miniBarSize;
    OffsetF tabBarOffset;
    float gap = 0.0f;
    float sideMargin = 0.0f;
    bool miniBarExpanded = false;
    float tabBarFullWidth = -1.0f;
};

namespace {
constexpr char MINI_BAR_SUBSTRATE_ETS_TAG[] = "MiniBarSubstrate";

// The MiniBar node is a sibling of the TabBar (not its descendant), so the
// UINode inBottomTabBar flag inherited from the parent Tabs stays false and
// MaterialProcessor's scope gate would suppress its system material. Mark the
// node here on attach with the same bottom-Tabs condition TabBarPattern uses.
class MiniBarSubstratePattern : public StackPattern {
public:
    MiniBarSubstratePattern() = default;
    ~MiniBarSubstratePattern() override = default;

    void OnAttachToMainTree() override
    {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        auto tabs = AceType::DynamicCast<TabsNode>(host->GetParent());
        CHECK_NULL_VOID(tabs);
        auto layoutProperty = AceType::DynamicCast<TabsLayoutProperty>(tabs->GetLayoutProperty());
        CHECK_NULL_VOID(layoutProperty);
        if (layoutProperty->GetAxis().value_or(Axis::HORIZONTAL) == Axis::HORIZONTAL &&
            layoutProperty->GetTabBarPosition().value_or(BarPosition::START) == BarPosition::END) {
            host->SetInBottomTabBar(true);
        }
    }
};
// The collapsed MiniBar is a round button whose size equals the floating
// TabBar height (48vp when a MiniBar is active, developer-settable), so it
// visually matches the bar height. Used as the fallback when the bar is not measured yet.
constexpr Dimension MINI_BAR_COLLAPSE_HEIGHT = 56.0_vp;
constexpr Dimension MINI_BAR_TWO_LINE_COLLAPSE_HEIGHT = 40.0_vp;
constexpr uint32_t MINI_BAR_SHADOW_COLOR = 0x12050505;
constexpr double MINI_BAR_SHADOW_BLUR_RADIUS = 48.0;
constexpr Dimension MINI_BAR_SHADOW_OFFSET_Y = 8.0_vp;
const Dimension FLOATING_STYLE_TAB_BAR_MINIMUM_WIDTH_BP_320_440 = Dimension(202, DimensionUnit::VP);
const Dimension FLOATING_STYLE_MARGIN_16 = Dimension(16, DimensionUnit::VP);
const Dimension FLOATING_STYLE_MARGIN_24 = Dimension(24, DimensionUnit::VP);
const Dimension FLOATING_STYLE_MARGIN_32 = Dimension(32, DimensionUnit::VP);
const Dimension FLOATING_STYLE_SPACE_8 = Dimension(8, DimensionUnit::VP);
const Dimension BREAKPOINT_440 = Dimension(440, DimensionUnit::VP);
const Dimension BREAKPOINT_600 = Dimension(600, DimensionUnit::VP);
const Dimension BREAKPOINT_840 = Dimension(840, DimensionUnit::VP);
constexpr float DISPLAY_RATIO_THRESHOLD = 0.8f;
constexpr int32_t MINI_BAR_ITEM_COUNT_THRESHOLD = 5;
const Dimension MINI_BAR_SINGLE_LINE_MAX_WIDTH_4 = Dimension(264, DimensionUnit::VP);
const Dimension MINI_BAR_SINGLE_LINE_MAX_WIDTH_5 = Dimension(296, DimensionUnit::VP);
const Dimension MINI_BAR_DOUBLE_LINE_MAX_WIDTH_4 = Dimension(328, DimensionUnit::VP);
const Dimension MINI_BAR_DOUBLE_LINE_MAX_WIDTH_5 = Dimension(360, DimensionUnit::VP);

// The computed width is clamped into the [min, max] band.
float ClampedWidthPx(float widthPx, float minPx, float maxPx)
{
    return std::clamp(widthPx, minPx, maxPx);
}

// Developer-set width in px, or -1 when unset/negative. Percentage dimensions
// are resolved against the frame width.
float DevWidthPx(const std::optional<Dimension>& width, float frameWidthPx)
{
    if (!width.has_value() || !width->IsNonNegative()) {
        return -1.0f;
    }
    if (width->Unit() == DimensionUnit::PERCENT) {
        return width->Value() * frameWidthPx / 100.0f;
    }
    return width->ConvertToPx();
}

// ---- Layout helpers (moved from TabsLayoutAlgorithm) ----
constexpr int32_t COUNT_2 = 2;
constexpr int32_t COUNT_5 = 5;
constexpr float MINI_BAR_FOLD_OVERSHOOT = 0.25f;
const Dimension BREAKPOINT_1140 = Dimension(1140, DimensionUnit::VP);
const Dimension MINI_BAR_SQUEEZE_ITEM_WIDTH = Dimension(48, DimensionUnit::VP);
// FLOATING_BAR_SCALE_ENLARGED comes from tabs_pattern.h (no local redefinition).

float CalcFloatingBarScaleOverhang(const SizeF& frameSize, const SizeF& tabBarSize)
{
    if (LessNotEqual(frameSize.Width(), BREAKPOINT_1140.ConvertToPx())) {
        return 0.0f;
    }
    return tabBarSize.Width() * (FLOATING_BAR_SCALE_ENLARGED - 1.0f) / COUNT_2;
}

OffsetF CalcMiniBarGroupCenteredOffset(const MiniBarPositionContext& ctx)
{
    float windowCenter = ctx.frameSize.Width() / 2.0f;
    float groupWidth = ctx.tabBarSize.Width() + ctx.gap + ctx.miniBarSize.Width();
    float groupLeft = windowCenter - groupWidth / 2.0f;
    return OffsetF(groupLeft + ctx.tabBarSize.Width() + ctx.gap,
        ctx.tabBarOffset.GetY() + (ctx.tabBarSize.Height() - ctx.miniBarSize.Height()) / 2.0f);
}

OffsetF CalcMiniBarEdgesOffset(const MiniBarPositionContext& ctx)
{
    float y = ctx.tabBarOffset.GetY() + (ctx.tabBarSize.Height() - ctx.miniBarSize.Height()) / 2.0f;
    float x = ctx.isRtl ? ctx.sideMargin : ctx.frameSize.Width() - ctx.miniBarSize.Width() - ctx.sideMargin;
    return OffsetF(x, y);
}

void PositionMiniBarTwoLine(const MiniBarPositionContext& ctx)
{
    float miniProgress = ctx.handler->GetFoldProgress();
    float fullBarWidth = GreatNotEqual(ctx.tabBarFullWidth, 0.0f)
        ? ctx.tabBarFullWidth : ctx.tabBarSize.Width();
    float tabXCollapsed = (ctx.frameSize.Width() - fullBarWidth) / 2.0f;
    float groupWidth = ctx.tabBarSize.Width() + ctx.gap + ctx.miniBarSize.Width();
    float groupLeft = (ctx.frameSize.Width() - groupWidth) / 2.0f;
    float tabXExpanded = ctx.isRtl ? groupLeft + ctx.gap + ctx.miniBarSize.Width() : groupLeft;
    float tabX = tabXCollapsed + (tabXExpanded - tabXCollapsed) * miniProgress;
    ctx.tabBarGeo->SetMarginFrameOffset(OffsetF(tabX, ctx.tabBarOffset.GetY()));
    float miniXCollapsed = (ctx.frameSize.Width() - ctx.miniBarSize.Width()) / 2.0f;
    float miniXExpanded = ctx.isRtl ? groupLeft : groupLeft + ctx.tabBarSize.Width() + ctx.gap;
    float miniX = miniXCollapsed + (miniXExpanded - miniXCollapsed) * miniProgress;
    float miniYCollapsed = ctx.tabBarOffset.GetY() - ctx.miniBarSize.Height() - ctx.gap;
    float miniYExpanded =
        ctx.tabBarOffset.GetY() + (ctx.tabBarSize.Height() - ctx.miniBarSize.Height()) / 2.0f;
    float miniY = miniYCollapsed + (miniYExpanded - miniYCollapsed) * miniProgress;
    ctx.miniBarGeo->SetMarginFrameOffset(OffsetF(miniX, miniY));
}

void PositionMiniBarGroupCentered(const MiniBarPositionContext& ctx)
{
    auto offset = CalcMiniBarGroupCenteredOffset(ctx);
    ctx.tabBarGeo->SetMarginFrameOffset(
        OffsetF(offset.GetX() - ctx.tabBarSize.Width() - ctx.gap, ctx.tabBarOffset.GetY()));
    ctx.miniBarGeo->SetMarginFrameOffset(offset);
}

void PositionMiniBarSplit(const MiniBarPositionContext& ctx)
{
    if (ctx.miniBarExpanded) {
        float overhang = CalcFloatingBarScaleOverhang(ctx.frameSize, ctx.tabBarSize);
        float tabX = ctx.isRtl
            ? ctx.frameSize.Width() - ctx.tabBarSize.Width() - ctx.sideMargin - overhang
            : ctx.sideMargin + overhang;
        ctx.tabBarGeo->SetMarginFrameOffset(OffsetF(tabX, ctx.tabBarOffset.GetY()));
    } else {
        ctx.tabBarGeo->SetMarginFrameOffset(
            OffsetF((ctx.frameSize.Width() - ctx.tabBarSize.Width()) / 2.0f, ctx.tabBarOffset.GetY()));
    }
    ctx.miniBarGeo->SetMarginFrameOffset(CalcMiniBarEdgesOffset(ctx));
}

void PositionMiniBarEdges(const MiniBarPositionContext& ctx)
{
    float overhang = CalcFloatingBarScaleOverhang(ctx.frameSize, ctx.tabBarSize);
    float tabX = ctx.isRtl
        ? ctx.frameSize.Width() - ctx.tabBarSize.Width() - ctx.sideMargin - overhang
        : ctx.sideMargin + overhang;
    ctx.tabBarGeo->SetMarginFrameOffset(OffsetF(tabX, ctx.tabBarOffset.GetY()));
    ctx.miniBarGeo->SetMarginFrameOffset(CalcMiniBarEdgesOffset(ctx));
}
} // namespace

// Fold/unfold animation tuning (moved from tabs_pattern.cpp).
namespace {
constexpr int32_t MINI_BAR_FOLD_ANIMATION_DURATION = 1000;
constexpr float MINI_BAR_FOLD_SPRING_VELOCITY = 0.0f;
constexpr float MINI_BAR_FOLD_SPRING_MASS = 1.0f;
constexpr float MINI_BAR_FOLD_SPRING_STIFFNESS = 170.0f;
constexpr float MINI_BAR_FOLD_SPRING_DAMPING = 18.0f;
constexpr float MINI_BAR_TWO_LINE_TAB_SPRING_STIFFNESS = 273.0f;
constexpr float MINI_BAR_TWO_LINE_TAB_SPRING_DAMPING = 25.0f;
constexpr int32_t MINI_BAR_FOLD_EXPAND_DELAY = 150;
const Dimension MINI_BAR_TWO_LINE_MAX_WIDTH = Dimension(600, DimensionUnit::VP);

AnimationOption CreateSpringAnimationOptions(
    float stiffness, float damping, int32_t delay, int32_t duration = MINI_BAR_FOLD_ANIMATION_DURATION)
{
    AnimationOption options;
    options.SetCurve(AceType::MakeRefPtr<InterpolatingSpring>(MINI_BAR_FOLD_SPRING_VELOCITY,
        MINI_BAR_FOLD_SPRING_MASS, stiffness, damping));
    options.SetDuration(duration);
    options.SetDelay(delay);
    options.SetIteration(1);
    return options;
}
} // namespace

MiniBarHandler::MiniBarHandler(const WeakPtr<TabsPattern>& tabsPattern) : tabsPattern_(tabsPattern) {}

void MiniBarHandler::Init(const MiniBarParameters& params)
{
    bool styleChanged = params_.miniBarStyle != params.miniBarStyle;
    bool wasTwoLine =
        params_.barLayoutMode.value_or(TabsMiniBarLayoutMode::HORIZONTAL) != TabsMiniBarLayoutMode::HORIZONTAL;
    MiniBarParameters merged = params;
    if (!merged.contentNode) {
        merged.contentNode = params_.contentNode;
    }
    params_ = merged;
    bool isTwoLine =
        params_.barLayoutMode.value_or(TabsMiniBarLayoutMode::HORIZONTAL) != TabsMiniBarLayoutMode::HORIZONTAL;
    if (styleChanged || wasTwoLine != isTwoLine) {
        float progress = (GetStyle() == TabsMiniBarStyle::EXPAND) ? 1.0f : 0.0f;
        SetFoldProgress(progress);
        SetTabFoldProgress(progress);
        auto tabsPattern = tabsPattern_.Upgrade();
        auto tabsNode = tabsPattern ? AceType::DynamicCast<TabsNode>(tabsPattern->GetHost()) : nullptr;
        if (tabsNode) {
            tabsNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        }
    }
    SetupAndAttachMiniBarSubstrate();
    SetupMiniBarSubstrate();
    CreateMiniBarExpandNode();
    UpdateMiniBarHitTestBehavior();
}

void MiniBarHandler::Reset()
{
    params_ = MiniBarParameters();
    lastContentNodeId_ = -1;
    foldProgress_ = 0.0f;
    tabFoldProgress_ = 0.0f;
    expandedHeightPx_ = 0.0f;
    styleReportInitialized_ = false;
    lastTabBarFullWidthPx_ = -1.0f;
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    if (tabsNode->HasMiniBarNode()) {
        auto miniBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetMiniBar());
        if (miniBarNode) {
            tabsNode->RemoveChild(miniBarNode);
        }
        auto itemIndex = tabsNode->GetItemIndex();
        itemIndex.miniBarIndex = -1;
        tabsNode->SetItemIndex(itemIndex);
    }
}

const MiniBarParameters& MiniBarHandler::GetParameters() const
{
    return params_;
}

void MiniBarHandler::SetStyle(TabsMiniBarStyle style)
{
    params_.miniBarStyle = style;
}

TabsMiniBarStyle MiniBarHandler::GetStyle() const
{
    return params_.miniBarStyle.value_or(TabsMiniBarStyle::COLLAPSE);
}

void MiniBarHandler::SetFoldProgress(float progress)
{
    foldProgress_ = std::clamp(progress, -0.25f, 1.25f);
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto miniBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetMiniBar());
    CHECK_NULL_VOID(miniBarNode);
    auto renderContext = miniBarNode->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    renderContext->SetClipToBounds(foldProgress_ < 1.0f);
    UpdateMiniBarSubstrateVisual(renderContext, true);
    UpdateMiniBarHitTestBehavior();
}

float MiniBarHandler::GetFoldProgress() const
{
    return foldProgress_;
}

void MiniBarHandler::SetTabFoldProgress(float progress)
{
    // Same bounded overshoot as the MiniBar progress so the bar-side spring
    // can bounce symmetrically.
    tabFoldProgress_ = std::clamp(progress, -0.25f, 1.25f);
}

float MiniBarHandler::GetTabFoldProgress() const
{
    return tabFoldProgress_;
}

float MiniBarHandler::GetCollapseWidthPx(float frameWidthPx) const
{
    return IsTwoLineLayout(frameWidthPx) ? CalcTwoLineBarWidthPx(frameWidthPx) : GetTabBarHeightPx();
}

float MiniBarHandler::GetWidthPxAtProgress(float progress, float frameWidthPx, float frameHeightPx) const
{
    float collapseWidth = GetCollapseWidthPx(frameWidthPx);
    float expandedWidth = GetExpandedWidthPx(frameWidthPx, frameHeightPx);
    if (LessOrEqual(expandedWidth, 0.0f)) {
        return collapseWidth;
    }
    return collapseWidth + (expandedWidth - collapseWidth) * progress;
}

float MiniBarHandler::GetCurrentWidthPx(float frameWidthPx, float frameHeightPx) const
{
    return GetWidthPxAtProgress(foldProgress_, frameWidthPx, frameHeightPx);
}

float MiniBarHandler::GetCurrentHeightPx(float frameWidthPx)
{
    bool isTwoLine = IsTwoLineLayout(frameWidthPx);
    float collapseHeight = isTwoLine ? MINI_BAR_TWO_LINE_COLLAPSE_HEIGHT.ConvertToPx() : GetTabBarHeightPx();
    if (LessOrEqual(expandedHeightPx_, 0.0f)) {
        return collapseHeight;
    }
    return collapseHeight + (expandedHeightPx_ - collapseHeight) * foldProgress_;
}

bool MiniBarHandler::IsTwoLineLayout(float frameWidthPx) const
{
    if (params_.barLayoutMode.value_or(TabsMiniBarLayoutMode::HORIZONTAL) == TabsMiniBarLayoutMode::HORIZONTAL) {
        return false;
    }
    return frameWidthPx <= 0.0f || LessNotEqual(frameWidthPx, BREAKPOINT_600.ConvertToPx());
}

float MiniBarHandler::GetExpandedHeightPx() const
{
    return expandedHeightPx_;
}

void MiniBarHandler::SetExpandedHeightPx(float heightPx)
{
    if (GreatNotEqual(heightPx, 0.0f)) {
        expandedHeightPx_ = std::max(heightPx, GetTabBarHeightPx());
    }
}

// Width model: the developer width wins (capped at 328vp); otherwise the
// width is derived from the window geometry. In two-line layout the MiniBar
// matches the TabBar width (full available width minus margins).
float MiniBarHandler::CalcTwoLineBarWidthPx(float frameWidthPx) const
{
    float marginPx = GetMarginPx(frameWidthPx);
    float maxWidthPx = GetMaxWidthPx(frameWidthPx);
    float devWidth = DevWidthPx(SelectDevWidth(frameWidthPx, 0.0f), frameWidthPx);
    if (devWidth >= 0.0f) {
        return devWidth;
    }
    return ClampedWidthPx(frameWidthPx - marginPx * 2.0f,
        static_cast<float>(FLOATING_STYLE_TAB_BAR_MINIMUM_WIDTH_BP_320_440.ConvertToPx()), maxWidthPx);
}

float MiniBarHandler::GetTwoLineBarWidthPx(float frameWidthPx) const
{
    return CalcTwoLineBarWidthPx(frameWidthPx);
}

float MiniBarHandler::GetExpandedWidthPx(float frameWidthPx, float frameHeightPx) const
{
    float tabBarHeightPx = GetTabBarHeightPx();
    float marginPx = GetMarginPx(frameWidthPx);
    float spacePx = GetSpacePx(frameWidthPx);
    float devWidth = DevWidthPx(SelectDevWidth(frameWidthPx, frameHeightPx), frameWidthPx);
    float width = 0.0f;
    if (devWidth >= 0.0f) {
        width = devWidth;
    } else if (IsTwoLineLayout(frameWidthPx)) {
        width = CalcTwoLineBarWidthPx(frameWidthPx) - tabBarHeightPx - spacePx;
    } else {
        width = ClampedWidthPx(frameWidthPx - marginPx * 2.0f - tabBarHeightPx - spacePx,
            static_cast<float>(FLOATING_STYLE_TAB_BAR_MINIMUM_WIDTH_BP_320_440.ConvertToPx()),
            GetMaxWidthPx(frameWidthPx));
    }
    float budgetPx = frameWidthPx - marginPx * 2.0f - tabBarHeightPx - spacePx;
    return std::clamp(width, tabBarHeightPx, std::max(budgetPx, tabBarHeightPx));
}

std::optional<Dimension> MiniBarHandler::SelectDevWidth(
    float frameWidthPx, float frameHeightPx) const
{
    float bp440 = BREAKPOINT_440.ConvertToPx();
    float bp600 = BREAKPOINT_600.ConvertToPx();
    float bp840 = BREAKPOINT_840.ConvertToPx();
    if (LessNotEqual(frameWidthPx, bp440)) {
        return params_.smallWidth;
    }
    bool ratioLessThan08 = LessOrEqual(frameWidthPx, 0.0f) ? true
        : LessNotEqual(frameHeightPx / frameWidthPx, DISPLAY_RATIO_THRESHOLD);
    bool isMedium = (GreatOrEqual(frameWidthPx, bp440) && LessNotEqual(frameWidthPx, bp600)) ||
                    (ratioLessThan08 && GreatOrEqual(frameWidthPx, bp600) && LessNotEqual(frameWidthPx, bp840));
    if (isMedium) {
        return params_.mediumWidth;
    }
    return params_.largeWidth;
}

float MiniBarHandler::GetMarginPx(float frameWidthPx)
{
    if (LessNotEqual(frameWidthPx, BREAKPOINT_600.ConvertToPx())) {
        return FLOATING_STYLE_MARGIN_16.ConvertToPx();
    }
    if (LessNotEqual(frameWidthPx, BREAKPOINT_840.ConvertToPx())) {
        return FLOATING_STYLE_MARGIN_24.ConvertToPx();
    }
    return FLOATING_STYLE_MARGIN_32.ConvertToPx();
}

void MiniBarHandler::SetupAndAttachMiniBarSubstrate()
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    if (tabsNode->HasMiniBarNode()) {
        auto existedNode = tabsNode->GetMiniBar();
        if (existedNode) {
            auto itemIndex = tabsNode->GetItemIndex();
            itemIndex.miniBarIndex = tabsNode->GetChildIndexById(existedNode->GetId());
            tabsNode->SetItemIndex(itemIndex);
            auto existedFrameNode = AceType::DynamicCast<FrameNode>(existedNode);
            if (existedFrameNode) {
                existedFrameNode->SetActive(true);
            }
            return;
        }
    }
    auto miniBarNode = FrameNode::GetOrCreateFrameNode(MINI_BAR_SUBSTRATE_ETS_TAG, tabsNode->GetMiniBarId(),
        []() { return AceType::MakeRefPtr<MiniBarSubstratePattern>(); });
    CHECK_NULL_VOID(miniBarNode);
    miniBarNode->MountToParent(tabsNode);
    auto itemIndex = tabsNode->GetItemIndex();
    itemIndex.miniBarIndex = tabsNode->GetChildIndexById(miniBarNode->GetId());
    tabsNode->SetItemIndex(itemIndex);
    tabsNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void MiniBarHandler::SetupMiniBarSubstrate()
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto miniBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetMiniBar());
    CHECK_NULL_VOID(miniBarNode);
    auto renderContext = miniBarNode->GetRenderContext();
    CHECK_NULL_VOID(renderContext);

    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    auto tabBarRenderContext = tabBar ? tabBar->GetRenderContext() : nullptr;
    if (tabBarRenderContext) {
        Color bg = Color::TRANSPARENT;
        if (tabBarRenderContext->GetBackgroundColor().has_value()) {
            bg = tabBarRenderContext->GetBackgroundColor().value();
        }
        renderContext->UpdateBackgroundColor(bg);
        if (tabBarRenderContext->GetBackBlurStyle().has_value()) {
            renderContext->UpdateBackBlurStyle(tabBarRenderContext->GetBackBlurStyle().value());
        } else {
            renderContext->UpdateBackBlurStyle(std::nullopt);
        }
    }
    UpdateMiniBarSubstrateVisual(renderContext, true);
    renderContext->SetClipToBounds(true);
}

void MiniBarHandler::UpdateMiniBarSubstrateVisual(const RefPtr<RenderContext>& renderContext, bool withShadow)
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    CHECK_NULL_VOID(host);
    float frameWidthPx = host->GetGeometryNode() ? host->GetGeometryNode()->GetFrameSize().Width() : 0.0f;
    ApplySubstrateRadius(renderContext, GetCurrentHeightPx(frameWidthPx));
    if (withShadow) {
        Shadow shadow(MINI_BAR_SHADOW_BLUR_RADIUS, 0.0,
            Offset(0.0f, MINI_BAR_SHADOW_OFFSET_Y.ConvertToPx()), Color(MINI_BAR_SHADOW_COLOR));
        renderContext->UpdateBackShadow(shadow);
    }
}

void MiniBarHandler::ApplySubstrateRadius(const RefPtr<RenderContext>& renderContext, float heightPx)
{
    CHECK_NULL_VOID(renderContext);
    // The substrate corner radius is half of its current height so the
    // capsule shape survives the fold animation.
    BorderRadiusProperty radius;
    radius.SetRadius(Dimension(std::max(heightPx, 0.0f) / 2.0f, DimensionUnit::PX));
    renderContext->UpdateBorderRadius(radius);
}

void MiniBarHandler::UpdateSubstrateRadius(float heightPx)
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto miniBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetMiniBar());
    CHECK_NULL_VOID(miniBarNode);
    ApplySubstrateRadius(miniBarNode->GetRenderContext(), heightPx);
}

void MiniBarHandler::CreateMiniBarExpandNode()
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto miniBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetMiniBar());
    CHECK_NULL_VOID(miniBarNode);
    if (!params_.contentNode) {
        return;
    }
    if (lastContentNodeId_ >= 0) {
        return;
    }
    while (miniBarNode->TotalChildCount() > 0) {
        miniBarNode->RemoveChildAtIndex(0);
    }
    params_.contentNode->MountToParent(miniBarNode);
    lastContentNodeId_ = params_.contentNode->GetId();
}

void MiniBarHandler::UpdateMiniBarHitTestBehavior()
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto miniBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetMiniBar());
    CHECK_NULL_VOID(miniBarNode);
    if (!params_.contentNode) {
        miniBarNode->SetHitTestMode(HitTestMode::HTMNONE);
        return;
    }
    bool isCollapsed = LessNotEqual(foldProgress_, 0.5f);
    miniBarNode->SetHitTestMode(isCollapsed ? HitTestMode::HTMBLOCK : HitTestMode::HTMBLOCK_HIERARCHY);
}

float MiniBarHandler::GetCollapseHeightPx()
{
    return MINI_BAR_COLLAPSE_HEIGHT.ConvertToPx();
}

float MiniBarHandler::GetTabBarHeightPx() const
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_RETURN(tabsPattern, GetCollapseHeightPx());
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_RETURN(tabsNode, GetCollapseHeightPx());
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_RETURN(tabBar, GetCollapseHeightPx());
    auto tabBarGeometry = tabBar->GetGeometryNode();
    CHECK_NULL_RETURN(tabBarGeometry, GetCollapseHeightPx());
    float heightPx = tabBarGeometry->GetFrameSize().Height();
    return GreatNotEqual(heightPx, 0.0f) ? heightPx : GetCollapseHeightPx();
}

float MiniBarHandler::GetSpacePx(float frameWidthPx)
{
    return FLOATING_STYLE_SPACE_8.ConvertToPx();
}

int32_t MiniBarHandler::GetTabBarItemCount() const
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_RETURN(tabsPattern, 0);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_RETURN(tabsNode, 0);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_RETURN(tabBar, 0);
    int32_t selectedMaskId = tabsNode->GetSelectedMaskId();
    int32_t unselectedMaskId = tabsNode->GetUnselectedMaskId();
    int32_t indicatorId = tabsNode->GetIndicatorId();
    int32_t count = 0;
    for (const auto& child : tabBar->GetChildren()) {
        if (!child) {
            continue;
        }
        int32_t childId = child->GetId();
        if (childId == selectedMaskId || childId == unselectedMaskId || childId == indicatorId) {
            continue;
        }
        ++count;
    }
    return count;
}

float MiniBarHandler::GetMaxWidthPx(float frameWidthPx) const
{
    bool isTwoLine = IsTwoLineLayout(frameWidthPx);
    int32_t itemCount = GetTabBarItemCount();
    if (isTwoLine) {
        return itemCount >= MINI_BAR_ITEM_COUNT_THRESHOLD
            ? MINI_BAR_DOUBLE_LINE_MAX_WIDTH_5.ConvertToPx()
            : MINI_BAR_DOUBLE_LINE_MAX_WIDTH_4.ConvertToPx();
    }
    return itemCount >= MINI_BAR_ITEM_COUNT_THRESHOLD
        ? MINI_BAR_SINGLE_LINE_MAX_WIDTH_5.ConvertToPx()
        : MINI_BAR_SINGLE_LINE_MAX_WIDTH_4.ConvertToPx();
}

// ---- Layout integration (moved from TabsLayoutAlgorithm) ----
MiniBarLayoutStrategy MiniBarHandler::CalcLayoutStrategy(
    float windowWidth, bool hasMiniBar, bool isTwoLineLayout)
{
    if (!hasMiniBar) {
        return MiniBarLayoutStrategy::NONE;
    }
    if (isTwoLineLayout && LessNotEqual(windowWidth, BREAKPOINT_600.ConvertToPx())) {
        return MiniBarLayoutStrategy::MINI_BAR_TWO_LINE_1;
    }
    return MiniBarLayoutStrategy::MINI_BAR_1;
}

bool MiniBarHandler::ShouldSqueezeToRoundButton(
    float finalWidth, int32_t barItemSize, MiniBarLayoutStrategy strategy) const
{
    if (!GreatNotEqual(finalWidth, 0.0f)) {
        return false;
    }
    if (!params_.contentNode ||
        !GreatNotEqual(tabFoldProgress_, -MINI_BAR_FOLD_OVERSHOOT)) {
        return false;
    }
    if (strategy == MiniBarLayoutStrategy::MINI_BAR_1 ||
        strategy == MiniBarLayoutStrategy::MINI_BAR_2 ||
        strategy == MiniBarLayoutStrategy::MINI_BAR_TWO_LINE_1 ||
        strategy == MiniBarLayoutStrategy::MINI_BAR_TWO_LINE_2) {
        return true;
    }
    float squeezeItemWidth = GreatNotEqual(barItemSize, 0)
        ? finalWidth / static_cast<float>(barItemSize)
        : finalWidth;
    return LessNotEqual(squeezeItemWidth, MINI_BAR_SQUEEZE_ITEM_WIDTH.ConvertToPx());
}

bool MiniBarHandler::ShouldSqueezeTabBarItems() const
{
    if (!params_.contentNode) {
        return false;
    }
    // Any fold progress means the bar animates toward (or rests in) the
    // round-button shape where the items no longer fit - for both the
    // single-line layout and the two-line layout's expanded state (spec 3/4)
    return GreatNotEqual(tabFoldProgress_, 0.0f);
}

int32_t MiniBarHandler::GetSqueezeItemIndex(
    float allocatedWidth, int32_t indicator, int32_t childCount) const
{
    if (!LessNotEqual(allocatedWidth, MINI_BAR_SQUEEZE_ITEM_WIDTH.ConvertToPx())) {
        return -1;
    }
    if (indicator < 0 || indicator >= childCount) {
        return -1;
    }
    return indicator;
}

std::optional<float> MiniBarHandler::CalcFloatingBarWidth(
    float tabsWidth, float tabsHeight, float barHeight, int32_t barItemSize,
    float floatingBarMargin, const std::optional<float>& devBarWidth) const
{
    barHeight = std::min(barHeight, tabsHeight);
    float tabBarMargin = floatingBarMargin;
    float tabBarSpace = GetSpacePx(tabsWidth);
    bool isTwoLineLayout = IsTwoLineLayout(tabsWidth);
    float maxWidthPx = isTwoLineLayout
        ? (barItemSize >= COUNT_5 ? MINI_BAR_DOUBLE_LINE_MAX_WIDTH_5.ConvertToPx()
                                  : MINI_BAR_DOUBLE_LINE_MAX_WIDTH_4.ConvertToPx())
        : (barItemSize >= COUNT_5 ? MINI_BAR_SINGLE_LINE_MAX_WIDTH_5.ConvertToPx()
                                  : MINI_BAR_SINGLE_LINE_MAX_WIDTH_4.ConvertToPx());
    float minWidthPx = static_cast<float>(FLOATING_STYLE_TAB_BAR_MINIMUM_WIDTH_BP_320_440.ConvertToPx());
    float formulaWidth = 0.0f;
    if (isTwoLineLayout) {
        formulaWidth = std::clamp(tabsWidth - tabBarMargin * COUNT_2, minWidthPx, maxWidthPx);
    } else {
        formulaWidth = std::clamp(
            tabsWidth - tabBarMargin * COUNT_2 - barHeight - tabBarSpace, minWidthPx, maxWidthPx);
    }
    if (devBarWidth.has_value()) {
        float cap = isTwoLineLayout ? tabsWidth - tabBarMargin * COUNT_2 : formulaWidth;
        return std::min(devBarWidth.value(), cap);
    }
    return formulaWidth;
}

void MiniBarHandler::Measure(
    LayoutWrapper* layoutWrapper, LayoutConstraintF childLayoutConstraint, const SizeF& idealSize)
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    if (!tabsNode->HasMiniBarNode()) {
        return;
    }
    auto miniBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetMiniBar());
    CHECK_NULL_VOID(miniBarNode);
    CHECK_NULL_VOID(layoutWrapper);
    auto miniBarWrapper = layoutWrapper->GetOrCreateChildByIndex(
        tabsNode->GetItemIndex().miniBarIndex);
    CHECK_NULL_VOID(miniBarWrapper);
    if (!params_.contentNode) {
        // Null builder: keep the substrate zero-sized so the TabBar layout stays untouched.
        auto geo = miniBarWrapper->GetGeometryNode();
        if (geo) {
            geo->SetFrameSize(SizeF());
        }
        return;
    }
    if (GreatOrEqual(foldProgress_, 1.0f)) {
        MeasureExpanded(miniBarWrapper, childLayoutConstraint, idealSize);
    } else {
        MeasureFolded(miniBarWrapper, childLayoutConstraint, idealSize);
    }
    // The substrate radius must follow the height the layout actually produced.
    auto miniBarGeometryNode = miniBarWrapper->GetGeometryNode();
    if (miniBarGeometryNode) {
        UpdateSubstrateRadius(miniBarGeometryNode->GetFrameSize().Height());
    }
}

void MiniBarHandler::MeasureFolded(const RefPtr<LayoutWrapper>& miniBarWrapper,
    LayoutConstraintF childLayoutConstraint, const SizeF& idealSize)
{
    childLayoutConstraint.selfIdealSize.SetWidth(GetCurrentWidthPx(idealSize.Width(), idealSize.Height()));
    childLayoutConstraint.selfIdealSize.SetHeight(GetCurrentHeightPx(idealSize.Width()));
    miniBarWrapper->Measure(childLayoutConstraint);
}

void MiniBarHandler::MeasureExpanded(const RefPtr<LayoutWrapper>& miniBarWrapper,
    LayoutConstraintF childLayoutConstraint, const SizeF& idealSize)
{
    // The width model always yields a formula- or developer-derived width, so an
    // expanded MiniBar measures at that width, or at the content width when none
    // is configured.
    float expandedWidth = GetExpandedWidthPx(idealSize.Width(), idealSize.Height());
    if (LessOrEqual(expandedWidth, 0.0f)) {
        childLayoutConstraint.selfIdealSize.SetWidth(std::nullopt);
    } else {
        childLayoutConstraint.selfIdealSize.SetWidth(GetCurrentWidthPx(idealSize.Width(), idealSize.Height()));
    }
    childLayoutConstraint.selfIdealSize.SetHeight(std::nullopt);
    float barHeightPx = GetTabBarHeightPx();
    if (GreatNotEqual(barHeightPx, 0.0f)) {
        childLayoutConstraint.maxSize.SetHeight(std::min(childLayoutConstraint.maxSize.Height(), barHeightPx));
    }
    miniBarWrapper->Measure(childLayoutConstraint);
    auto miniBarGeometryNode = miniBarWrapper->GetGeometryNode();
    CHECK_NULL_VOID(miniBarGeometryNode);
    // The expanded MiniBar shares the floating bar's height. With barHeight('auto') the
    // bar can be taller than the MiniBar content (e.g. 64vp vs a 56vp builder), which made
    // the fold/unfold animation overshoot and settle below the bar height.
    if (LessNotEqual(miniBarGeometryNode->GetFrameSize().Height(), barHeightPx)) {
        childLayoutConstraint.selfIdealSize.SetHeight(barHeightPx);
        miniBarWrapper->Measure(childLayoutConstraint);
        miniBarGeometryNode = miniBarWrapper->GetGeometryNode();
        CHECK_NULL_VOID(miniBarGeometryNode);
    }
    SetExpandedHeightPx(miniBarGeometryNode->GetFrameSize().Height());
}

bool MiniBarHandler::SetupPosition(LayoutWrapper* layoutWrapper,
    const RefPtr<LayoutWrapper>& tabBarWrapper, MiniBarLayoutStrategy strategy,
    float floatingBarMargin, float tabBarFullWidth, MiniBarPositionContext& ctx)
{
    if (strategy == MiniBarLayoutStrategy::NONE) {
        return false;
    }
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_RETURN(tabsPattern, false);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_RETURN(tabsNode, false);
    auto itemIndex = tabsNode->GetItemIndex();
    if (itemIndex.miniBarIndex < 0) {
        return false;
    }
    auto miniBarWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex.miniBarIndex);
    CHECK_NULL_RETURN(miniBarWrapper, false);
    auto miniBarGeometryNode = miniBarWrapper->GetGeometryNode();
    CHECK_NULL_RETURN(miniBarGeometryNode, false);
    auto tabBarGeometryNode = tabBarWrapper ? tabBarWrapper->GetGeometryNode() : RefPtr<GeometryNode>();
    CHECK_NULL_RETURN(tabBarGeometryNode, false);
    if (!params_.contentNode) {
        return false;
    }
    auto layoutProperty = layoutWrapper->GetLayoutProperty();
    CHECK_NULL_RETURN(layoutProperty, false);
    ctx.tabBarGeo = AceType::RawPtr(tabBarGeometryNode);
    ctx.miniBarGeo = AceType::RawPtr(miniBarGeometryNode);
    ctx.handler = AceType::Claim(this);
    ctx.frameSize = layoutWrapper->GetGeometryNode()->GetFrameSize();
    ctx.isRtl = layoutProperty->GetNonAutoLayoutDirection() == TextDirection::RTL;
    ctx.tabBarSize = ctx.tabBarGeo->GetMarginFrameSize();
    ctx.miniBarSize = ctx.miniBarGeo->GetMarginFrameSize();
    ctx.tabBarOffset = ctx.tabBarGeo->GetMarginFrameOffset();
    ctx.gap = GetSpacePx(ctx.frameSize.Width());
    ctx.sideMargin = floatingBarMargin;
    ctx.miniBarExpanded = GreatNotEqual(foldProgress_, 0.5f);
    ctx.tabBarFullWidth = tabBarFullWidth;
    return true;
}

void MiniBarHandler::Position(LayoutWrapper* layoutWrapper, const RefPtr<LayoutWrapper>& tabBarWrapper,
    MiniBarLayoutStrategy strategy, float floatingBarMargin, float tabBarFullWidth)
{
    if (strategy == MiniBarLayoutStrategy::NONE) {
        return;
    }
    MiniBarPositionContext ctx;
    if (!SetupPosition(layoutWrapper, tabBarWrapper, strategy, floatingBarMargin, tabBarFullWidth, ctx)) {
        return;
    }
    switch (strategy) {
        case MiniBarLayoutStrategy::MINI_BAR_TWO_LINE_1:
        case MiniBarLayoutStrategy::MINI_BAR_TWO_LINE_2:
            PositionMiniBarTwoLine(ctx);
            break;
        case MiniBarLayoutStrategy::MINI_BAR_1:
            PositionMiniBarEdges(ctx);
            break;
        case MiniBarLayoutStrategy::MINI_BAR_2:
            if (ctx.miniBarExpanded) {
                PositionMiniBarGroupCentered(ctx);
            } else {
                PositionMiniBarSplit(ctx);
            }
            break;
        case MiniBarLayoutStrategy::MINI_BAR_3:
            PositionMiniBarSplit(ctx);
            break;
        case MiniBarLayoutStrategy::MINI_BAR_4:
        default:
            PositionMiniBarEdges(ctx);
            break;
    }
}

void MiniBarHandler::Layout(LayoutWrapper* layoutWrapper, MiniBarLayoutStrategy strategy)
{
    if (strategy == MiniBarLayoutStrategy::NONE) {
        return;
    }
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto itemIndex = tabsNode->GetItemIndex();
    if (itemIndex.miniBarIndex < 0) {
        return;
    }
    auto miniBarWrapper = layoutWrapper->GetOrCreateChildByIndex(itemIndex.miniBarIndex);
    CHECK_NULL_VOID(miniBarWrapper);
    miniBarWrapper->Layout();
}

void MiniBarHandler::UpdateFoldedTabBarColumn(const RefPtr<FrameNode>& tabBar,
    const RefPtr<TabBarPattern>& tabBarPattern, int32_t index, int32_t indicator,
    bool isFolded, bool labelHidden, float tabFoldProgress, float labelProgress)
{
    auto columnNode = AceType::DynamicCast<FrameNode>(tabBar->GetChildAtIndex(index));
    if (!columnNode) {
        return;
    }
    constexpr float MINI_BAR_FOLDED_ITEM_SCALE = 0.4f;
    bool isSelected = (index == indicator);
    bool columnShouldBeVisible = !isFolded || isSelected;
    if (columnNode->IsVisible() != columnShouldBeVisible) {
        columnNode->GetLayoutProperty()->UpdateVisibility(
            columnShouldBeVisible ? VisibleType::VISIBLE : VisibleType::GONE);
        columnNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
    auto columnRenderContext = columnNode->GetRenderContext();
    if (columnRenderContext) {
        float itemScale = isSelected ? 1.0f
            : 1.0f - (1.0f - MINI_BAR_FOLDED_ITEM_SCALE) * tabFoldProgress;
        columnRenderContext->UpdateTransformScale({ itemScale, itemScale });
        if (!isSelected) {
            columnRenderContext->UpdateOpacity(1.0 - tabFoldProgress);
        }
    }
    auto textNode = tabBarPattern->GetTabBarItemType(columnNode->GetId()) == TabBarParamType::NORMAL
                        ? TabBarPattern::GetTextNodeFromColumn(columnNode)
                        : nullptr;
    if (!textNode) {
        return;
    }
    bool wasVisible = textNode->IsVisible();
    bool shouldBeVisible = !labelHidden;
    if (wasVisible != shouldBeVisible) {
        textNode->GetLayoutProperty()->UpdateVisibility(
            shouldBeVisible ? VisibleType::VISIBLE : VisibleType::GONE);
        textNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
    auto textRenderContext = textNode->GetRenderContext();
    if (textRenderContext) {
        textRenderContext->UpdateOpacity(1.0 - labelProgress);
    }
}

void MiniBarHandler::UpdateFoldedTabBarItems()
{
    constexpr float MINI_BAR_FOLDED_GONE_PROGRESS = 0.95f;
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto tabBarPattern = tabBar->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    if (!params_.contentNode) {
        return;
    }
    float tabFoldProgress = tabFoldProgress_;
    bool isTwoLine = IsTwoLineLayoutCurrent();
    float miniFoldProgress = foldProgress_;
    float labelProgress = isTwoLine ? std::max(tabFoldProgress, miniFoldProgress) : tabFoldProgress;
    bool isFolded = GreatNotEqual(tabFoldProgress, MINI_BAR_FOLDED_GONE_PROGRESS);
    bool labelHidden = GreatNotEqual(labelProgress, MINI_BAR_FOLDED_GONE_PROGRESS);
    int32_t indicator = tabBarPattern->GetIndicator();
    int32_t childCount = tabBarPattern->GetChildrenSize();
    for (int32_t i = 0; i < childCount; ++i) {
        UpdateFoldedTabBarColumn(
            tabBar, tabBarPattern, i, indicator, isFolded, labelHidden, tabFoldProgress, labelProgress);
    }
}

// ---- Lifecycle / state machine (moved from TabsPattern) ----
void MiniBarHandler::BindController()
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    auto controller = AceType::DynamicCast<TabsControllerNG>(swiperPattern->GetSwiperController());
    CHECK_NULL_VOID(controller);

    auto weak = WeakClaim(this);
    // Controller entries may be invoked off the UI thread; the fold and
    // show/hide state is posted to the UI thread before it is applied.
    auto postToUI = [weak](const std::function<void()>& task) {
        auto handler = weak.Upgrade();
        CHECK_NULL_VOID(handler);
        auto tabsPattern = handler->tabsPattern_.Upgrade();
        auto host = tabsPattern ? tabsPattern->GetHost() : nullptr;
        auto pipeline = host ? host->GetContextRefPtr() : nullptr;
        auto taskExecutor = pipeline ? pipeline->GetTaskExecutor() : nullptr;
        if (!taskExecutor || taskExecutor->WillRunOnCurrentThread(TaskExecutor::TaskType::UI)) {
            task();
            return;
        }
        taskExecutor->PostTask(task, TaskExecutor::TaskType::UI, "ArkUITabsMiniBarController");
    };
    controller->SetChangeMiniBarStyleImpl([weak, postToUI](TabsMiniBarStyle style) {
        postToUI([weak, style]() {
            auto handler = weak.Upgrade();
            CHECK_NULL_VOID(handler);
            handler->ChangeStyle(style, TabsMiniBarChangeMode::APP_TRIGGER);
        });
    });
}

void MiniBarHandler::ChangeStyle(TabsMiniBarStyle style, TabsMiniBarChangeMode mode)
{
    CHECK_NULL_VOID(params_.contentNode);
    if (GetStyle() == style) {
        return;
    }
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    CHECK_NULL_VOID(host);
    auto hostFrameSize = host->GetGeometryNode() ? host->GetGeometryNode()->GetFrameSize() : SizeF();
    float frameWidthPx = hostFrameSize.Width();
    float frameHeightPx = hostFrameSize.Height();
    if (mode != TabsMiniBarChangeMode::NORMAL) {
        miniBarAppStyle_ = style;
        miniBarAppStyleInitialized_ = true;
    }
    float targetProgress = (style == TabsMiniBarStyle::EXPAND) ? 1.0f : 0.0f;
    float miniBarWidthVp = PipelineBase::Px2VpWithCurrentDensity(
        GetWidthPxAtProgress(targetProgress, frameWidthPx, frameHeightPx));
    float tabBarWidthVp = GetTargetTabBarWidthVp(style);
    if (params_.onBarStyleChange) {
        TabsMiniBarStyle tabBarStyle =
            style == TabsMiniBarStyle::EXPAND ? TabsMiniBarStyle::COLLAPSE : TabsMiniBarStyle::EXPAND;
        params_.onBarStyleChange(style, tabBarStyle, miniBarWidthVp, tabBarWidthVp, mode);
    }
    RecordReportedStyle(style, miniBarWidthVp, tabBarWidthVp);
    TabsMiniBarStyle currentStyle = GetStyle();
    SetStyle(style);
    UpdateStyleProperty(style);
    if (params_.onMiniBarAnimationStart) {
        params_.onMiniBarAnimationStart(currentStyle, miniBarWidthVp);
    }
    HandleTabBarAnimationStartEvent(style, tabBarWidthVp);
    FoldUnfold(style == TabsMiniBarStyle::COLLAPSE, style, mode);
}

void MiniBarHandler::FoldUnfold(bool isMiniBarFolded, TabsMiniBarStyle style, TabsMiniBarChangeMode mode)
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    CHECK_NULL_VOID(host);
    InitFoldUnfoldProperties();
    auto pipeline = host->GetContextRefPtr();
    float targetProgress = isMiniBarFolded ? 0.0f : 1.0f;
    if (!miniBarFoldProperty_ || !pipeline || mode == TabsMiniBarChangeMode::NORMAL) {
        SetFoldProgress(targetProgress);
        SetTabFoldProgress(targetProgress);
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        HandleMiniBarAnimationEndEvent(style);
        return;
    }
    FoldUnfoldAnimation(isMiniBarFolded, style, mode);
}

bool MiniBarHandler::IsDisplayed() const
{
    return params_.contentNode != nullptr;
}

bool MiniBarHandler::IsTabBarFoldedToCircle() const
{
    if (!params_.contentNode) {
        return false;
    }
    return GreatNotEqual(tabFoldProgress_, 0.5f);
}

bool MiniBarHandler::IsTwoLineLayoutCurrent() const
{
    if (params_.barLayoutMode.value_or(TabsMiniBarLayoutMode::HORIZONTAL) == TabsMiniBarLayoutMode::HORIZONTAL) {
        return false;
    }
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_RETURN(tabsPattern, false);
    auto host = tabsPattern->GetHost();
    CHECK_NULL_RETURN(host, false);
    auto geometry = host->GetGeometryNode();
    CHECK_NULL_RETURN(geometry, false);
    float widthPx = geometry->GetFrameSize().Width();
    return LessNotEqual(widthPx, MINI_BAR_TWO_LINE_MAX_WIDTH.ConvertToPx());
}

void MiniBarHandler::OnMiniBarClicked()
{
    CHECK_NULL_VOID(params_.contentNode);
    if (GetStyle() != TabsMiniBarStyle::EXPAND) {
        ChangeStyle(TabsMiniBarStyle::EXPAND, TabsMiniBarChangeMode::USER_CLICK);
    }
}

void MiniBarHandler::OnTabBarClicked()
{
    CHECK_NULL_VOID(params_.contentNode);
    if (!IsTabBarFoldedToCircle()) {
        return;
    }
    ChangeStyle(TabsMiniBarStyle::COLLAPSE, TabsMiniBarChangeMode::USER_CLICK);
}

void MiniBarHandler::ScheduleWidthEnforce(float widthPx)
{
    CHECK_NULL_VOID(params_.contentNode);
    if (NearEqual(widthPx, miniBarLastWidthPx_)) {
        return;
    }
    miniBarLastWidthPx_ = widthPx;
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    auto context = host ? host->GetContextRefPtr() : nullptr;
    CHECK_NULL_VOID(context);
    auto weak = WeakClaim(this);
    context->AddAfterLayoutTask([weak]() {
        auto handler = weak.Upgrade();
        CHECK_NULL_VOID(handler);
        handler->EnforceExpandedAtWideWidth();
    });
}

void MiniBarHandler::UpdateStyleProperty(TabsMiniBarStyle style)
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto property = tabsPattern->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(property);
    if (!property->HasBarFloatingStyle()) {
        return;
    }
    auto barFloatingStyle = property->GetBarFloatingStyleValue();
    if (!barFloatingStyle.miniBar.has_value()) {
        return;
    }
    barFloatingStyle.miniBar->miniBarStyle = style;
    property->UpdateBarFloatingStyle(barFloatingStyle);
}

void MiniBarHandler::Teardown(float baseFloatingScale)
{
    miniBarAnimationGeneration_++;
    StopFoldAnimations();
    RestoreGroupRenderProps(baseFloatingScale);
    Reset();
    ResetClickEvent();
    miniBarFoldProperty_.Reset();
    tabBarFoldProperty_.Reset();
}

void MiniBarHandler::ResetFoldProperties()
{
    miniBarFoldProperty_.Reset();
    tabBarFoldProperty_.Reset();
}

void MiniBarHandler::FoldUnfoldAnimation(bool isMiniBarFolded, TabsMiniBarStyle style, TabsMiniBarChangeMode mode)
{
    StopFoldAnimations();
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    CHECK_NULL_VOID(host);
    auto pipeline = host->GetContextRefPtr();
    CHECK_NULL_VOID(pipeline);
    // Generation token: a newer request invalidates tasks still sitting in
    // the after-layout queue, so same-frame toggles cannot stack animations
    // or fire stale finish callbacks.
    uint64_t generation = ++miniBarAnimationGeneration_;
    auto weak = WeakClaim(this);
    pipeline->AddAfterLayoutTask([weak, isMiniBarFolded, style, mode, generation]() {
        auto handler = weak.Upgrade();
        CHECK_NULL_VOID(handler);
        handler->LaunchNormalModeAnimation(isMiniBarFolded, style, mode, generation);
    });
}

void MiniBarHandler::StopFoldAnimations()
{
    if (miniBarFoldAnimation_) {
        AnimationUtils::StopAnimation(miniBarFoldAnimation_);
        miniBarFoldAnimation_ = nullptr;
    }
    if (tabBarFoldAnimation_) {
        AnimationUtils::StopAnimation(tabBarFoldAnimation_);
        tabBarFoldAnimation_ = nullptr;
    }
}

void MiniBarHandler::LaunchNormalModeAnimation(
    bool isMiniBarFolded, TabsMiniBarStyle style, TabsMiniBarChangeMode mode, uint64_t generation)
{
    if (generation != miniBarAnimationGeneration_) {
        return;
    }
    StopFoldAnimations();
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    CHECK_NULL_VOID(host);
    auto pipeline = host->GetContextRefPtr();
    CHECK_NULL_VOID(pipeline);
    float targetProgress = isMiniBarFolded ? 0.0f : 1.0f;
    StartFoldChannelAnimations(isMiniBarFolded, style, generation, targetProgress, pipeline);
    if (!miniBarFoldAnimation_ || !tabBarFoldAnimation_) {
        miniBarAnimationGeneration_++;
        SetFoldProgress(targetProgress);
        SetTabFoldProgress(targetProgress);
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        HandleMiniBarAnimationEndEvent(style);
    }
}

void MiniBarHandler::StartFoldChannelAnimations(bool isMiniBarFolded, TabsMiniBarStyle style,
    uint64_t generation, float targetProgress, const RefPtr<PipelineContext>& pipeline)
{
    bool isTwoLine = IsTwoLineLayoutCurrent();
    float tabStiffness = isTwoLine ? MINI_BAR_TWO_LINE_TAB_SPRING_STIFFNESS : MINI_BAR_FOLD_SPRING_STIFFNESS;
    float tabDamping = isTwoLine ? MINI_BAR_TWO_LINE_TAB_SPRING_DAMPING : MINI_BAR_FOLD_SPRING_DAMPING;
    int32_t miniBarDelay = isTwoLine && !isMiniBarFolded ? MINI_BAR_FOLD_EXPAND_DELAY : 0;
    int32_t tabBarDelay = isTwoLine && isMiniBarFolded ? MINI_BAR_FOLD_EXPAND_DELAY : 0;
    AnimationOption miniBarOption = CreateSpringAnimationOptions(
        MINI_BAR_FOLD_SPRING_STIFFNESS, MINI_BAR_FOLD_SPRING_DAMPING, miniBarDelay);
    AnimationOption tabBarOption = CreateSpringAnimationOptions(tabStiffness, tabDamping, tabBarDelay);
    auto weak = WeakClaim(this);
    auto pendingChannels = std::make_shared<int32_t>(2);
    auto finishChannel = [weak, style, generation, targetProgress, pendingChannels](bool isTabChannel) {
        auto handler = weak.Upgrade();
        CHECK_NULL_VOID(handler);
        if (generation != handler->miniBarAnimationGeneration_) {
            return;
        }
        if (isTabChannel) {
            handler->SetTabFoldProgress(targetProgress);
        } else {
            handler->SetFoldProgress(targetProgress);
        }
        auto tabsPattern = handler->tabsPattern_.Upgrade();
        auto host = tabsPattern ? tabsPattern->GetHost() : nullptr;
        if (host) {
            host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        }
        if (--(*pendingChannels) == 0) {
            handler->HandleMiniBarAnimationEndEvent(style);
        }
    };
    miniBarFoldAnimation_ = AnimationUtils::StartAnimation(miniBarOption,
        [weak, targetProgress]() {
            auto handler = weak.Upgrade();
            CHECK_NULL_VOID(handler);
            CHECK_NULL_VOID(handler->miniBarFoldProperty_);
            handler->miniBarFoldProperty_->Set(targetProgress);
        },
        [finishChannel]() { finishChannel(false); }, nullptr, pipeline);
    tabBarFoldAnimation_ = AnimationUtils::StartAnimation(tabBarOption,
        [weak, targetProgress]() {
            auto handler = weak.Upgrade();
            CHECK_NULL_VOID(handler);
            CHECK_NULL_VOID(handler->tabBarFoldProperty_);
            handler->tabBarFoldProperty_->Set(targetProgress);
        },
        [finishChannel]() { finishChannel(true); }, nullptr, pipeline);
}

void MiniBarHandler::InitFoldUnfoldProperties()
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    CHECK_NULL_VOID(host);
    auto renderContext = host->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    if (!miniBarFoldProperty_) {
        auto propertyCallback = [weak = WeakClaim(this)](float value) {
            auto handler = weak.Upgrade();
            CHECK_NULL_VOID(handler);
            handler->OnMiniBarFoldProgressUpdate(value);
        };
        miniBarFoldProperty_ = AceType::MakeRefPtr<NodeAnimatablePropertyFloat>(
            foldProgress_, std::move(propertyCallback));
        renderContext->AttachNodeAnimatableProperty(miniBarFoldProperty_);
    }
    if (!tabBarFoldProperty_) {
        auto tabBarCallback = [weak = WeakClaim(this)](float value) {
            auto handler = weak.Upgrade();
            CHECK_NULL_VOID(handler);
            handler->OnTabBarFoldProgressUpdate(value);
        };
        tabBarFoldProperty_ = AceType::MakeRefPtr<NodeAnimatablePropertyFloat>(
            tabFoldProgress_, std::move(tabBarCallback));
        renderContext->AttachNodeAnimatableProperty(tabBarFoldProperty_);
    }
}

void MiniBarHandler::OnTabBarFoldProgressUpdate(float progress)
{
    SetTabFoldProgress(progress);
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    CHECK_NULL_VOID(host);
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void MiniBarHandler::OnMiniBarFoldProgressUpdate(float progress)
{
    SetFoldProgress(progress);
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    CHECK_NULL_VOID(host);
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void MiniBarHandler::HandleTabBarAnimationStartEvent(TabsMiniBarStyle style, float tabBarWidthVp)
{
    if (params_.onTabBarAnimationStart) {
        params_.onTabBarAnimationStart(style, tabBarWidthVp);
    }
}

float MiniBarHandler::GetTargetTabBarWidthVp(TabsMiniBarStyle style) const
{
    if (style == TabsMiniBarStyle::EXPAND) {
        return PipelineBase::Px2VpWithCurrentDensity(GetTabBarHeightPx());
    }
    if (lastTabBarFullWidthPx_ > 0.0f) {
        return PipelineBase::Px2VpWithCurrentDensity(lastTabBarFullWidthPx_);
    }
    return GetCurrentTabBarWidthVp();
}

float MiniBarHandler::GetCurrentTabBarWidthVp() const
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_RETURN(tabsPattern, 0.0f);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_RETURN(tabsNode, 0.0f);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_RETURN(tabBar, 0.0f);
    auto geometryNode = tabBar->GetGeometryNode();
    CHECK_NULL_RETURN(geometryNode, 0.0f);
    return PipelineBase::Px2VpWithCurrentDensity(geometryNode->GetFrameSize().Width());
}

void MiniBarHandler::HandleMiniBarAnimationEndEvent(TabsMiniBarStyle style)
{
    if (params_.onMiniBarAnimationEnd) {
        params_.onMiniBarAnimationEnd(style);
    }
}

void MiniBarHandler::InitClickEvent()
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto miniBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetMiniBar());
    CHECK_NULL_VOID(miniBarNode);
    if (miniBarClickEvent_ && miniBarClickNodeId_ == miniBarNode->GetId()) {
        return;
    }
    ResetClickEvent();
    auto gestureHub = miniBarNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gestureHub);
    auto clickCallback = [weak = WeakClaim(this)](GestureEvent& /* info */) {
        auto handler = weak.Upgrade();
        CHECK_NULL_VOID(handler);
        handler->OnMiniBarClicked();
    };
    miniBarClickEvent_ = AceType::MakeRefPtr<ClickEvent>(std::move(clickCallback));
    gestureHub->AddClickEvent(miniBarClickEvent_);
    miniBarClickNodeId_ = miniBarNode->GetId();
}

void MiniBarHandler::ResetClickEvent()
{
    auto tabsPattern = tabsPattern_.Upgrade();
    auto tabsNode = tabsPattern ? AceType::DynamicCast<TabsNode>(tabsPattern->GetHost()) : nullptr;
    auto miniBarNode = tabsNode ? AceType::DynamicCast<FrameNode>(tabsNode->GetMiniBar()) : nullptr;
    if (miniBarNode && miniBarClickEvent_ && miniBarNode->GetId() == miniBarClickNodeId_) {
        auto gestureHub = miniBarNode->GetOrCreateGestureEventHub();
        if (gestureHub) {
            gestureHub->RemoveClickEvent(miniBarClickEvent_);
        }
    }
    miniBarClickEvent_.Reset();
    miniBarClickNodeId_ = -1;
}

void MiniBarHandler::RestoreGroupRenderProps(float baseFloatingScale)
{
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsPattern->GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto restore = [](const RefPtr<UINode>& node, float baseScale) {
        auto frameNode = AceType::DynamicCast<FrameNode>(node);
        CHECK_NULL_VOID(frameNode);
        auto renderContext = frameNode->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        auto translateValue = renderContext->GetTransformTranslateValue(TranslateOptions(0.0f, 0.0f, 0.0f));
        renderContext->UpdateTransformScale({ baseScale, baseScale });
        renderContext->UpdateOpacity(1.0f);
        renderContext->UpdateTransformTranslate(TranslateOptions(translateValue.x,
            CalcDimension(0.0f), translateValue.z));
    };
    restore(tabsNode->GetTabBar(), baseFloatingScale);
    restore(tabsNode->GetMiniBar(), 1.0f);
}

void MiniBarHandler::EnforceExpandedAtWideWidth()
{
    CHECK_NULL_VOID(params_.contentNode);
    if (GetStyle() != miniBarAppStyle_) {
        ChangeStyle(miniBarAppStyle_, TabsMiniBarChangeMode::NORMAL);
    }
}

void MiniBarHandler::ScheduleBarStyleReport()
{
    CHECK_NULL_VOID(params_.contentNode);
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    auto context = host ? host->GetContextRefPtr() : nullptr;
    CHECK_NULL_VOID(context);
    auto weak = WeakClaim(this);
    context->AddAfterLayoutTask([weak]() {
        auto handler = weak.Upgrade();
        CHECK_NULL_VOID(handler);
        handler->ReportBarStyleChangeIfChanged();
    });
}

void MiniBarHandler::RecordReportedStyle(TabsMiniBarStyle style, float miniBarWidthVp, float tabBarWidthVp)
{
    styleReportInitialized_ = true;
    lastReportedStyle_ = style;
    lastReportedMiniBarWidthVp_ = miniBarWidthVp;
    lastReportedTabBarWidthVp_ = tabBarWidthVp;
}

void MiniBarHandler::ReportBarStyleChangeIfChanged()
{
    if (!params_.onBarStyleChange || !params_.contentNode) {
        return;
    }
    auto tabsPattern = tabsPattern_.Upgrade();
    CHECK_NULL_VOID(tabsPattern);
    auto host = tabsPattern->GetHost();
    CHECK_NULL_VOID(host);
    auto geometryNode = host->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    float frameWidthPx = geometryNode->GetFrameSize().Width();
    float frameHeightPx = geometryNode->GetFrameSize().Height();
    TabsMiniBarStyle style = GetStyle();
    float endpointProgress = (style == TabsMiniBarStyle::EXPAND) ? 1.0f : 0.0f;
    float miniBarWidthVp = PipelineBase::Px2VpWithCurrentDensity(
        GetWidthPxAtProgress(endpointProgress, frameWidthPx, frameHeightPx));
    float tabBarWidthVp = GetTargetTabBarWidthVp(style);
    if (styleReportInitialized_ && style == lastReportedStyle_ &&
        NearEqual(miniBarWidthVp, lastReportedMiniBarWidthVp_) &&
        NearEqual(tabBarWidthVp, lastReportedTabBarWidthVp_)) {
            return;
    }
    TabsMiniBarStyle tabBarStyle =
        style == TabsMiniBarStyle::EXPAND ? TabsMiniBarStyle::COLLAPSE : TabsMiniBarStyle::EXPAND;
    params_.onBarStyleChange(style, tabBarStyle, miniBarWidthVp, tabBarWidthVp, TabsMiniBarChangeMode::NORMAL);
    RecordReportedStyle(style, miniBarWidthVp, tabBarWidthVp);
}

MiniBarParameters MiniBarHandler::AdjustParamsForWideWidth(const MiniBarParameters& params)
{
    auto miniBarParams = params;
    if (!miniBarAppStyleInitialized_ && params.miniBarStyle.has_value()) {
        miniBarAppStyle_ = params.miniBarStyle.value();
        miniBarAppStyleInitialized_ = true;
    }
    if (!miniBarParams.miniBarStyle.has_value()) {
        miniBarParams.miniBarStyle = GetStyle();
    }
    return miniBarParams;
}
} // namespace OHOS::Ace::NG
