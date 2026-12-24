/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include <algorithm>
#include <numeric>

#include "core/components_ng/pattern/tabs/tab_bar_layout_algorithm.h"

#include "base/geometry/axis.h"
#include "base/geometry/dimension.h"
#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/size_t.h"
#include "base/log/ace_trace.h"
#include "base/utils/utils.h"
#include "core/common/container.h"
#include "core/components/common/layout/grid_layout_info.h"
#include "core/components/common/layout/grid_system_manager.h"
#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/layout/layout_algorithm.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_property.h"
#include "core/components_ng/pattern/tabs/mini_bar_handler.h"
#include "core/components_ng/pattern/tabs/tab_bar_paint_property.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/badge/badge_model_ng.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/property/layout_constraint.h"
#include "core/components_ng/property/measure_property.h"
#include "core/components_ng/property/measure_utils.h"
#include "core/components_ng/property/position_property.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int8_t MASK_COUNT = 2;
constexpr int8_t SM_COLUMN_NUM = 4;
constexpr int8_t MD_COLUMN_NUM = 8;
constexpr int8_t LG_COLUMN_NUM = 12;
constexpr int8_t TWO = 2;
constexpr int8_t FOCUS_BOARD = 2;
constexpr int8_t IMAGE_INDICATOR_COUNT = 1;

const Dimension FLOATING_BAR_HEIGHT = Dimension(56, Ace::DimensionUnit::VP);

// Adaptive bottom floating bar constants. Kept in sync with TabsLayoutAlgorithm
// (tabs_layout_algorithm.cpp) which owns the canonical Tabs-level definitions.
const Dimension ADAPTIVE_DEFAULT_MAX_WIDTH = Dimension(536, Ace::DimensionUnit::VP);
const Dimension ADAPTIVE_BREAKPOINT_1140_VP = Dimension(1140, Ace::DimensionUnit::VP);
constexpr float ADAPTIVE_WIDTH_HEIGHT_RATIO = 0.8f;
constexpr float ADAPTIVE_TIER2_SCALE = 1.15f;
// Min item padding when the natural-width bar overflows: pads shrink 16vp → 8vp before truncation.
const Dimension ADAPTIVE_MIN_PADDING = Dimension(8, Ace::DimensionUnit::VP);

bool HasSymmetricExtensibleItem(const RefPtr<TabBarPattern>& tabBarPattern,
    const std::vector<int32_t>& effectiveChildIndices, int32_t effectiveChildCount)
{
    for (int32_t index = 0; index < effectiveChildCount && effectiveChildCount > TWO; index++) {
        auto childIndex = effectiveChildIndices[index];
        if (tabBarPattern->GetTabBarStyle(childIndex) == TabBarStyle::BOTTOMTABBATSTYLE &&
            tabBarPattern->GetBottomTabBarStyle(childIndex).symmetricExtensible) {
            return true;
        }
    }
    return false;
}
} // namespace

void TabBarLayoutAlgorithm::Measure(LayoutWrapper* layoutWrapper)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    axis_ = layoutProperty->GetAxis().value_or(Axis::HORIZONTAL);
    auto tabsNode = AceType::DynamicCast<TabsNode>(host->GetParent());
    CHECK_NULL_VOID(tabsNode);
    auto tabsLayoutProperty = AceType::DynamicCast<TabsLayoutProperty>(tabsNode->GetLayoutProperty());
    CHECK_NULL_VOID(tabsLayoutProperty);
    auto tabsDirection = tabsLayoutProperty->GetNonAutoLayoutDirection();
    auto tabBarDirection = layoutProperty->GetLayoutDirection();
    isRTL_ = tabBarDirection == TextDirection::RTL ||
             (tabBarDirection == TextDirection::AUTO && tabsDirection == TextDirection::RTL);
    auto constraint = layoutProperty->GetLayoutConstraint();
    auto idealSize =
        CreateIdealSize(constraint.value(), axis_, layoutProperty->GetMeasureType(MeasureType::MATCH_PARENT));

    childCount_ = layoutWrapper->GetTotalChildCount() - MASK_COUNT - IMAGE_INDICATOR_COUNT;
    UpdateEffectiveChildIndices(layoutWrapper);
    if (childCount_ <= 0 || effectiveChildIndices_.empty()) {
        return;
    }

    if (axis_ == Axis::VERTICAL && constraint->selfIdealSize.Width().has_value() &&
        constraint->selfIdealSize.Width().value() < constraint->parentIdealSize.Width().value_or(0.0f) &&
        constraint->selfIdealSize.Width().value() > tabTheme->GetHorizontalBottomTabMinWidth().ConvertToPx()) {
        // Vertical tab bar may apply LayoutMode.AUTO
        ApplyLayoutMode(layoutWrapper, constraint->selfIdealSize.Width().value());
    }
    if (constraint->selfIdealSize.Width().has_value() &&
        constraint->selfIdealSize.Width().value() > constraint->parentIdealSize.Width().value_or(0.0f)) {
        idealSize.SetWidth(static_cast<float>(
            axis_ == Axis::HORIZONTAL                         ? constraint->parentIdealSize.Width().value_or(0.0f)
            : tabBarStyle_ == TabBarStyle::BOTTOMTABBATSTYLE ? tabTheme->GetTabBarDefaultWidth().ConvertToPx()
                                                             : tabTheme->GetTabBarDefaultHeight().ConvertToPx()));
    }
    if (constraint->selfIdealSize.Height().has_value() &&
        constraint->selfIdealSize.Height().value() > constraint->parentIdealSize.Height().value_or(0.0f)) {
        float height = axis_ == Axis::HORIZONTAL
                           ? (tabBarStyle_ == TabBarStyle::BOTTOMTABBATSTYLE &&
                                         Container::GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWELVE)
                                     ? tabTheme->GetBottomTabBarDefaultWidth().ConvertToPx()
                                     : tabTheme->GetTabBarDefaultHeight().ConvertToPx())
                           : constraint->parentIdealSize.Height().value_or(0.0f);

        idealSize.SetHeight(static_cast<float>(height));
    }
    if (!constraint->selfIdealSize.Width().has_value()) {
        auto defaultWidth = idealSize.Width().value_or(0.f);
        if (axis_ == Axis::VERTICAL) {
            defaultWidth = static_cast<float>(tabBarStyle_ == TabBarStyle::BOTTOMTABBATSTYLE
                                                  ? tabTheme->GetTabBarDefaultWidth().ConvertToPx()
                                                  : tabTheme->GetTabBarDefaultHeight().ConvertToPx());
        }
        idealSize.SetWidth(std::clamp(defaultWidth, constraint->minSize.Width(), constraint->maxSize.Width()));
    }
    if (!constraint->selfIdealSize.Height().has_value()) {
        if (axis_ == Axis::HORIZONTAL) {
            if (isFloatingBar_) {
                defaultHeight_ = static_cast<float>(FLOATING_BAR_HEIGHT.ConvertToPx());
            } else {
                defaultHeight_ = (tabBarStyle_ == TabBarStyle::BOTTOMTABBATSTYLE &&
                                     Container::GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWELVE))
                                     ? static_cast<float>(tabTheme->GetBottomTabBarDefaultWidth().ConvertToPx())
                                     : static_cast<float>(tabTheme->GetTabBarDefaultHeight().ConvertToPx());
            }
        }
        auto idealHeight = idealSize.Height().value_or(0.f);
        idealSize.SetHeight(std::clamp(idealHeight, constraint->minSize.Height(), constraint->maxSize.Height()));
    }

    auto tabBarFocusNode = host->GetFocusHub();
    if ((axis_ == Axis::VERTICAL && NearZero(idealSize.ConvertToSizeT().Width())) ||
        (axis_ == Axis::HORIZONTAL && NearZero(idealSize.ConvertToSizeT().Height()))) {
        layoutWrapper->SetActive(false);
        geometryNode->SetFrameSize(SizeF());
        if (tabBarFocusNode) {
            tabBarFocusNode->SetFocusable(false, false);
        }
        return;
    } else {
        layoutWrapper->SetActive(true);
        if (tabBarFocusNode) {
            tabBarFocusNode->SetFocusable(true, false);
        }
    }

    auto frameSize = idealSize.ConvertToSizeT();
    auto padding = layoutProperty->CreatePaddingAndBorder();
    verticalPadding_ = padding.Height();
    auto contentSize = frameSize;
    MinusPaddingToNonNegativeSize(padding, contentSize);
    contentMainSize_ = GetContentMainSize(layoutWrapper, contentSize);
    // Adaptive bottom floating bar: collapse the bar width to the sum of item natural
    // widths (capped by maxWidth, default 536vp / tier-2 x1.15), instead of force-splitting.
    bool adaptiveBottomShrink = false;
    float adaptiveMaxWidthPx = 0.0f;
    if (isFloatingBar_ && axis_ == Axis::HORIZONTAL &&
        tabsLayoutProperty && tabsLayoutProperty->HasBarFloatingStyle()) {
        auto barFloatingStyle = tabsLayoutProperty->GetBarFloatingStyleValue();
        if (barFloatingStyle.adaptiveTabItemLayout.value_or(false)) {
            adaptiveBottomShrink = true;
            // Determine maxWidth (user-set or default 536vp), with tier-2 x1.15.
            float tabWidth = frameSize.Width();
            float tabsHeight = 0.0f;
            auto tabsFrameNode = AceType::DynamicCast<FrameNode>(host->GetParent());
            if (tabsFrameNode) {
                auto tabsGeo = tabsFrameNode->GetGeometryNode();
                if (tabsGeo) {
                    tabWidth = std::max(tabWidth, tabsGeo->GetMarginFrameSize().Width());
                    tabsHeight = tabsGeo->GetMarginFrameSize().Height();
                }
            }
            if (barFloatingStyle.maxWidth.has_value() &&
                barFloatingStyle.maxWidth->IsNonNegative()) {
                adaptiveMaxWidthPx = barFloatingStyle.maxWidth.value().ConvertToPxWithSize(tabWidth);
            } else {
                adaptiveMaxWidthPx = ADAPTIVE_DEFAULT_MAX_WIDTH.ConvertToPxWithSize(tabWidth);
            }
            float bp1140 = ADAPTIVE_BREAKPOINT_1140_VP.ConvertToPx();
            if (GreatOrEqual(tabWidth, bp1140) &&
                tabWidth > 0.0f &&
                LessNotEqual(tabsHeight / tabWidth, ADAPTIVE_WIDTH_HEIGHT_RATIO)) {
                adaptiveMaxWidthPx *= ADAPTIVE_TIER2_SCALE;
            }
        }
    }
    if (adaptiveBottomShrink) {
        MeasureAdaptiveNaturalWidth(layoutWrapper, frameSize, adaptiveMaxWidthPx);
    } else if (layoutProperty->GetTabBarMode().value_or(TabBarMode::FIXED) == TabBarMode::FIXED) {
        MeasureFixedMode(layoutWrapper, contentSize);
    } else {
        MeasureScrollableMode(layoutWrapper, contentSize);
    }
    if (isFloatingTopBar_ && axis_ == Axis::HORIZONTAL && !visibleItemPosition_.empty()) {
        float contentStart = visibleItemPosition_.begin()->second.startPos;
        float contentEnd = visibleItemPosition_.rbegin()->second.endPos;
        float contentWidth = contentEnd - contentStart + padding.Width();
        bool isScrolling = LessNotEqual(contentStart, 0.0f) || GreatNotEqual(contentEnd, contentMainSize_);
        if (!isScrolling && GreatNotEqual(contentWidth, 0.0f) && LessNotEqual(contentWidth, frameSize.Width())) {
            frameSize.SetWidth(contentWidth);
            float offset = 0.0f;
            for (auto& [index, pos] : visibleItemPosition_) {
                float itemWidth = pos.endPos - pos.startPos;
                pos.startPos = offset;
                pos.endPos = offset + itemWidth;
                offset += itemWidth;
            }
        }
    }
    if (visibleItemPosition_.empty()) {
        layoutWrapper->SetActiveChildRange(-1, -1);
    } else {
        layoutWrapper->SetActiveChildRange(visibleItemPosition_.begin()->first, visibleItemPosition_.rbegin()->first);
    }
    if (defaultHeight_ || maxHeight_) {
        auto frameHeight = 0.0f;
        if (isBarAdaptiveHeight_ && isNoMinHeightLimit_) {
            frameHeight = maxHeight_.value_or(0.0f) + verticalPadding_;
        } else {
            frameHeight = std::max(defaultHeight_.value_or(0.0f), maxHeight_.value_or(0.0f) + verticalPadding_);
        }
        frameSize.SetHeight(std::clamp(frameHeight, constraint->minSize.Height(), constraint->maxSize.Height()));
    }
    CheckBorderAndPadding(frameSize, padding);
    geometryNode->SetFrameSize(frameSize);
    MeasureMask(layoutWrapper);
    MeasureSubTabBarImageIndicator(layoutWrapper);
}

float TabBarLayoutAlgorithm::GetContentMainSize(LayoutWrapper* layoutWrapper, const SizeF& contentSize)
{
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, 0.0f);
    if (axis_ == Axis::HORIZONTAL) {
        // Apply grid column options to the tab bar
        barGridMargin_ = ApplyBarGridAlign(layoutProperty, contentSize);
        return Positive(contentSize.Width() - barGridMargin_ * TWO) ? contentSize.Width() - barGridMargin_ * TWO : 0.0f;
    } else {
        barGridMargin_ = 0.0f;
        return contentSize.Height();
    }
}

void TabBarLayoutAlgorithm::UpdateEffectiveChildIndices(LayoutWrapper* layoutWrapper)
{
    effectiveChildIndices_.clear();
    effectiveChildIndexSet_.clear();
    for (int32_t index = 0; index < childCount_; index++) {
        auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(index);
        if (childWrapper && childWrapper->GetHostNode() && !childWrapper->GetHostNode()->IsVisible()) {
            continue;
        }
        effectiveChildIndices_.push_back(index);
        effectiveChildIndexSet_.insert(index);
    }
}

void TabBarLayoutAlgorithm::MeasureFixedItems(
    LayoutWrapper* layoutWrapper, const LayoutConstraintF& childLayoutConstraint, float allocatedWidth,
    int32_t squeezeIndex)
{
    int32_t effectiveChildCount = static_cast<int32_t>(effectiveChildIndices_.size());
    for (int32_t index = 0; index < effectiveChildCount; index++) {
        auto childIndex = effectiveChildIndices_[index];
        auto itemConstraint = childLayoutConstraint;
        if (squeezeIndex >= 0) {
            itemConstraint.selfIdealSize.SetWidth(childIndex == squeezeIndex ? contentMainSize_ : 0.0f);
        }
        MeasureItem(layoutWrapper, itemConstraint, childIndex);
        visibleItemPosition_[childIndex] = { allocatedWidth * index, allocatedWidth * (index + 1) };
    }
}

void TabBarLayoutAlgorithm::MeasureFixedMode(LayoutWrapper* layoutWrapper, SizeF frameSize)
{
    auto childLayoutConstraint = GetChildConstraint(layoutWrapper, frameSize);
    visibleItemLength_.clear();
    visibleChildrenMainSize_ = 0.0f;
    int32_t effectiveChildCount = static_cast<int32_t>(effectiveChildIndices_.size());
    if (axis_ == Axis::HORIZONTAL) {
        auto allocatedWidth = contentMainSize_ / effectiveChildCount;

        auto host = layoutWrapper->GetHostNode();
        CHECK_NULL_VOID(host);
        auto tabBarPattern = host->GetPattern<TabBarPattern>();
        CHECK_NULL_VOID(tabBarPattern);
        auto tabsNode = AceType::DynamicCast<TabsNode>(host->GetParent());
        auto tabsPattern = tabsNode ? tabsNode->GetPattern<TabsPattern>() : nullptr;
        auto miniBarHandler = tabsPattern ? tabsPattern->GetMiniBarHandler() : nullptr;
        bool shouldSqueeze = isFloatingBar_ && effectiveChildCount > 0 && miniBarHandler &&
            miniBarHandler->ShouldSqueezeTabBarItems();
        int32_t squeezeIndex = shouldSqueeze
            ? miniBarHandler->GetSqueezeItemIndex(
                allocatedWidth, tabBarPattern->GetIndicator(),
                static_cast<int32_t>(layoutWrapper->GetTotalChildCount()))
            : -1;
        ApplyLayoutMode(layoutWrapper, squeezeIndex >= 0 ? contentMainSize_ : allocatedWidth);

        auto isApplySymmetricExtensible =
            HasSymmetricExtensibleItem(tabBarPattern, effectiveChildIndices_, effectiveChildCount);
        if (!isApplySymmetricExtensible && squeezeIndex < 0) {
            childLayoutConstraint.selfIdealSize.SetWidth(allocatedWidth);
        }
        MeasureFixedItems(layoutWrapper, childLayoutConstraint, allocatedWidth, squeezeIndex);
        if (isApplySymmetricExtensible) {
            ApplySymmetricExtensible(layoutWrapper, allocatedWidth);
            if (isBarAdaptiveHeight_) {
                MeasureMaxHeight(layoutWrapper, childLayoutConstraint);
            }
        }
        if (isApplySymmetricExtensible || isBarAdaptiveHeight_) {
            MeasureItemSecond(layoutWrapper, childLayoutConstraint, frameSize);
        }
    } else {
        for (int32_t index = 0; index < effectiveChildCount; index++) {
            auto childIndex = effectiveChildIndices_[index];
            MeasureItem(layoutWrapper, childLayoutConstraint, childIndex);
        }
    }

    visibleItemPosition_.clear();
    auto currentOffset =
        (axis_ == Axis::VERTICAL && tabBarStyle_ == TabBarStyle::BOTTOMTABBATSTYLE) ? contentMainSize_ / 4 : 0.0f;
    for (int32_t index = 0; index < effectiveChildCount; index++) {
        auto childIndex = effectiveChildIndices_[index];
        visibleItemPosition_[childIndex] = { currentOffset, currentOffset + visibleItemLength_[childIndex] };
        currentOffset += visibleItemLength_[childIndex];
    }
}

void TabBarLayoutAlgorithm::UpdateMaxLines(LayoutWrapper* layoutWrapper, int32_t index)
{
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    CHECK_NULL_VOID((tabBarStyle_ == TabBarStyle::SUBTABBATSTYLE) && (NeedAdaptForAging(host)
        && (axis_ == Axis::VERTICAL)));
    CHECK_NULL_VOID(layoutWrapper);
    auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(index);
    CHECK_NULL_VOID(childWrapper);
    auto textWrapper = childWrapper->GetOrCreateChildByIndex(1);
    CHECK_NULL_VOID(textWrapper);
    auto textLayoutProperty = AceType::DynamicCast<TextLayoutProperty>(textWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(textLayoutProperty);
    textLayoutProperty->UpdateMaxLines(TWO);
}

void TabBarLayoutAlgorithm::MeasureScrollableMode(LayoutWrapper* layoutWrapper, SizeF frameSize)
{
    auto childLayoutConstraint = GetChildConstraint(layoutWrapper, frameSize);
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    ScrollableBarModeOptions layoutStyle;
    auto effectiveChildCount = static_cast<int32_t>(effectiveChildIndices_.size());
    if (axis_ == Axis::HORIZONTAL) {
        auto host = layoutWrapper->GetHostNode();
        CHECK_NULL_VOID(host);
        auto tabTheme = host->GetTheme<TabTheme>(true);
        CHECK_NULL_VOID(tabTheme);
        ScrollableBarModeOptions defaultOptions;
        defaultOptions.margin = tabTheme->GetTabBarDefaultMargin();
        layoutStyle = layoutProperty->GetScrollableBarModeOptions().value_or(defaultOptions);
        scrollMargin_ = layoutStyle.margin.ConvertToPx();
        MeasureVisibleItems(layoutWrapper, childLayoutConstraint);

        useItemWidth_ = true;
        if (GreatNotEqual(visibleChildrenMainSize_, contentMainSize_) ||
            effectiveChildCount > static_cast<int32_t>(visibleItemPosition_.size())) {
            useItemWidth_ = false;
        } else {
            visibleChildrenMainSize_ -= scrollMargin_ * TWO;
            if (layoutStyle.nonScrollableLayoutStyle.value_or(LayoutStyle::ALWAYS_CENTER) ==
                LayoutStyle::ALWAYS_CENTER) {
                useItemWidth_ = false;
            } else if (layoutStyle.nonScrollableLayoutStyle.value() == LayoutStyle::ALWAYS_AVERAGE_SPLIT) {
                HandleAlwaysAverageSplitLayoutStyle(layoutWrapper);
            } else if (layoutStyle.nonScrollableLayoutStyle.value() == LayoutStyle::SPACE_BETWEEN_OR_CENTER) {
                HandleSpaceBetweenOrCenterLayoutStyle(layoutWrapper);
            }
            scrollMargin_ = 0.0f;
        }

        if (isBarAdaptiveHeight_ || useItemWidth_) {
            MeasureItemSecond(layoutWrapper, childLayoutConstraint, frameSize);
        }
    } else {
        MeasureVisibleItems(layoutWrapper, childLayoutConstraint);
    }

    if (LessOrEqual(visibleChildrenMainSize_, contentMainSize_) &&
        effectiveChildCount == static_cast<int32_t>(visibleItemPosition_.size())) {
        visibleItemPosition_.clear();
        float currentOffset = GetCurrentOffset(layoutProperty, layoutStyle);
        for (int32_t index = 0; index < effectiveChildCount; index++) {
            auto childIndex = effectiveChildIndices_[index];
            visibleItemPosition_[childIndex] = { currentOffset, currentOffset + visibleItemLength_[childIndex] };
            currentOffset += visibleItemLength_[childIndex];
        }
    }
}

float TabBarLayoutAlgorithm::GetCurrentOffset(
    RefPtr<TabBarLayoutProperty>& layoutProperty, ScrollableBarModeOptions& layoutStyle)
{
    float currentOffset = (contentMainSize_ - visibleChildrenMainSize_) / TWO;
    if (layoutStyle.nonScrollableLayoutStyle.has_value()) {
        return currentOffset;
    }
    Alignment alignment = Alignment::CENTER;
    if (layoutProperty->GetPositionProperty()) {
        alignment = layoutProperty->GetPositionProperty()->GetAlignment().value_or(Alignment::CENTER);
    }
    if (axis_ == Axis::HORIZONTAL) {
        float margin = layoutStyle.margin.ConvertToPx();
        currentOffset = (1.0 + alignment.GetHorizontal()) * (contentMainSize_ - visibleChildrenMainSize_) / TWO;
        currentOffset -= alignment.GetHorizontal() * margin;
    } else {
        currentOffset = (1.0 + alignment.GetVertical()) * (contentMainSize_ - visibleChildrenMainSize_) / TWO;
    }
    return currentOffset;
}

void TabBarLayoutAlgorithm::CheckBorderAndPadding(SizeF& frameSize, const PaddingPropertyF& padding)
{
    if (GreatNotEqual(padding.Width(), frameSize.Width())) {
        frameSize.SetWidth(padding.Width());
    }
    if (GreatNotEqual(padding.Height(), frameSize.Height())) {
        frameSize.SetHeight(padding.Height());
    }
}

bool TabBarLayoutAlgorithm::NeedAdaptForAging(RefPtr<FrameNode> host)
{
    CHECK_NULL_RETURN(host, false);
    auto pipeline = host->GetContext();
    CHECK_NULL_RETURN(pipeline, false);
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_RETURN(tabTheme, false);

    if (GreatOrEqual(pipeline->GetFontScaleFromEnv(host), tabTheme->GetSubTabBarBigFontSizeScale())) {
        return true;
    }
    return false;
}

bool TabBarLayoutAlgorithm::GetBarAdaptiveHeight(LayoutWrapper* layoutWrapper)
{
    CHECK_NULL_RETURN(defaultHeight_, false);
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, false);
    auto isBarAdaptiveHeight = layoutProperty->GetBarAdaptiveHeight().value_or(false);

    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_RETURN(host, isBarAdaptiveHeight);
    auto pipeline = host->GetContext();
    CHECK_NULL_RETURN(pipeline, isBarAdaptiveHeight);
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_RETURN(tabTheme, isBarAdaptiveHeight);
    if (tabBarStyle_ == TabBarStyle::SUBTABBATSTYLE &&
        GreatOrEqual(pipeline->GetFontScaleFromEnv(host), tabTheme->GetsubTabBarThirdLargeFontSizeScale())) {
        isBarAdaptiveHeight = true;
    }
    return isBarAdaptiveHeight;
}

bool TabBarLayoutAlgorithm::GetNoMinHeightLimit(LayoutWrapper* layoutWrapper)
{
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, false);
    auto isNoMinHeightLimit = layoutProperty->GetNoMinHeightLimit().value_or(false);
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_RETURN(host, isNoMinHeightLimit);
    auto pipeline = host->GetContext();
    CHECK_NULL_RETURN(pipeline, isNoMinHeightLimit);
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_RETURN(tabTheme, isNoMinHeightLimit);
    if (tabBarStyle_ == TabBarStyle::SUBTABBATSTYLE &&
        GreatOrEqual(pipeline->GetFontScaleFromEnv(host), tabTheme->GetsubTabBarThirdLargeFontSizeScale())) {
        isNoMinHeightLimit = true;
    }
    return isNoMinHeightLimit;
}

// Shrink the adaptive item's icon/text horizontal margins to marginPx (16vp→8vp when overflow).
void TabBarLayoutAlgorithm::ShrinkAdaptiveItemPadding(const RefPtr<FrameNode>& columnNode, float marginPx)
{
    CHECK_NULL_VOID(columnNode);
    auto iconNode = TabBarPattern::GetIconNodeFromColumn(columnNode);
    auto textNode = TabBarPattern::GetTextNodeFromColumn(columnNode);
    bool hasIcon = iconNode != nullptr;
    bool hasText = textNode != nullptr;
    if (hasIcon) {
        MarginProperty iconMargin;
        iconMargin.left = CalcLength(marginPx, DimensionUnit::PX);
        iconMargin.right = CalcLength(0, DimensionUnit::PX);
        if (iconNode->GetTag() == V2::SYMBOL_ETS_TAG) {
            auto prop = iconNode->GetLayoutProperty<TextLayoutProperty>();
            if (prop) {
                prop->UpdateMargin(iconMargin);
            }
        } else {
            auto prop = iconNode->GetLayoutProperty<ImageLayoutProperty>();
            if (prop) {
                prop->UpdateMargin(iconMargin);
            }
        }
    }
    if (hasText) {
        MarginProperty textMargin;
        if (hasIcon) {
            textMargin.left = CalcLength(0, DimensionUnit::PX);
            textMargin.right = CalcLength(marginPx, DimensionUnit::PX);
        } else {
            textMargin.left = CalcLength(marginPx, DimensionUnit::PX);
            textMargin.right = CalcLength(marginPx, DimensionUnit::PX);
        }
        auto prop = textNode->GetLayoutProperty<TextLayoutProperty>();
        if (prop) {
            prop->UpdateMargin(textMargin);
        }
    }
}

void TabBarLayoutAlgorithm::EnableAdaptiveTextEllipsis(const RefPtr<FrameNode>& columnNode)
{
    CHECK_NULL_VOID(columnNode);
    auto textNode = TabBarPattern::GetTextNodeFromColumn(columnNode);
    CHECK_NULL_VOID(textNode);
    auto prop = textNode->GetLayoutProperty<TextLayoutProperty>();
    CHECK_NULL_VOID(prop);
    prop->UpdateMaxLines(1);
    prop->UpdateTextOverflow(TextOverflow::ELLIPSIS);
}

// Adaptive bottom floating bar: measure items at their natural width (no selfIdealSize
// width) and collapse the bar width to the sum of item widths (capped by maxWidthPx).
void TabBarLayoutAlgorithm::MeasureAdaptiveNaturalWidth(
    LayoutWrapper* layoutWrapper, SizeF& frameSize, float maxWidthPx)
{
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto padding = layoutProperty->CreatePaddingAndBorder();
    // No selfIdealSize width → items measure at intrinsic width; cap maxSize at maxWidthPx to bound overlong items.
    auto childLayoutConstraint = layoutProperty->CreateChildConstraint();
    childLayoutConstraint.maxSize.SetWidth(maxWidthPx);
    // Prefer resolved defaultHeight_ (set in Measure for floating bars), else current frameSize height.
    childLayoutConstraint.parentIdealSize = OptionalSizeF(frameSize);
    childLayoutConstraint.selfIdealSize.SetHeight(
        defaultHeight_.value_or(frameSize.Height()));
    visibleItemLength_.clear();
    visibleChildrenMainSize_ = 0.0f;
    int32_t effectiveChildCount = static_cast<int32_t>(effectiveChildIndices_.size());
    if (effectiveChildCount <= 0) {
        return;
    }

    // Helper: measure all items at their natural width, fill widths[], return total content width.
    auto measureAll = [&](std::vector<float>& widths) -> float {
        visibleItemLength_.clear();
        visibleChildrenMainSize_ = 0.0f;
        for (int32_t i = 0; i < effectiveChildCount; ++i) {
            MeasureItem(layoutWrapper, childLayoutConstraint, effectiveChildIndices_[i]);
        }
        widths.assign(effectiveChildCount, 0.0f);
        for (int32_t i = 0; i < effectiveChildCount; ++i) {
            auto it = visibleItemLength_.find(effectiveChildIndices_[i]);
            widths[i] = (it != visibleItemLength_.end()) ? it->second : 0.0f;
        }
        return visibleChildrenMainSize_ + padding.Width();
    };
    auto layoutContiguous = [&](const std::vector<float>& widths) {
        visibleItemPosition_.clear();
        float pos = 0.0f;
        for (int32_t i = 0; i < effectiveChildCount; ++i) {
            auto idx = effectiveChildIndices_[i];
            float w = (i < static_cast<int32_t>(widths.size())) ? widths[i] : 0.0f;
            visibleItemPosition_[idx] = { pos, pos + w };
            pos += w;
        }
    };

    // Phase 1: natural width with default 16vp item padding; if it fits, collapse to content.
    std::vector<float> naturalWidths;
    float contentWidth16 = measureAll(naturalWidths);
    if (!GreatNotEqual(contentWidth16, maxWidthPx)) {
        float finalWidth = std::min(contentWidth16, maxWidthPx);
        frameSize.SetWidth(finalWidth);
        layoutContiguous(naturalWidths);
        contentMainSize_ = finalWidth - padding.Width();
        return;
    }

    // Phase 2: shrink item padding (icon/text margins) 16vp → 8vp and re-measure.
    float minPaddingPx = ADAPTIVE_MIN_PADDING.ConvertToPx();
    for (int32_t i = 0; i < effectiveChildCount; ++i) {
        auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(effectiveChildIndices_[i]);
        auto columnNode = childWrapper ? childWrapper->GetHostNode() : nullptr;
        ShrinkAdaptiveItemPadding(columnNode, minPaddingPx);
    }
    std::vector<float> shrunkWidths;
    float contentWidth8 = measureAll(shrunkWidths);
    if (!GreatNotEqual(contentWidth8, maxWidthPx)) {
        float finalWidth = std::min(contentWidth8, maxWidthPx);
        frameSize.SetWidth(finalWidth);
        layoutContiguous(shrunkWidths);
        contentMainSize_ = finalWidth - padding.Width();
        return;
    }

    float contentMain = maxWidthPx - padding.Width();
    contentMain = Positive(contentMain) ? contentMain : 0.0f;

    // Phase 3a: >5 tabs overflowing maxWidth → evenly distribute (no truncation).
    if (effectiveChildCount > 5) {
        float allocated = contentMain / static_cast<float>(effectiveChildCount);
        childLayoutConstraint.selfIdealSize.SetWidth(allocated);
        visibleItemLength_.clear();
        visibleChildrenMainSize_ = 0.0f;
        for (int32_t i = 0; i < effectiveChildCount; ++i) {
            MeasureItem(layoutWrapper, childLayoutConstraint, effectiveChildIndices_[i]);
        }
        std::vector<float> evenWidths(effectiveChildCount, allocated);
        for (int32_t i = 0; i < effectiveChildCount; ++i) {
            auto it = visibleItemLength_.find(effectiveChildIndices_[i]);
            evenWidths[i] = (it != visibleItemLength_.end()) ? it->second : allocated;
        }
        frameSize.SetWidth(maxWidthPx);
        layoutContiguous(evenWidths);
        contentMainSize_ = contentMain;
        return;
    }

    // Phase 3b (≤5 tabs): enable ellipsis, then truncate progressively so long labels clip to "...".
    for (int32_t i = 0; i < effectiveChildCount; ++i) {
        auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(effectiveChildIndices_[i]);
        auto columnNode = childWrapper ? childWrapper->GetHostNode() : nullptr;
        EnableAdaptiveTextEllipsis(columnNode);
    }

    // Sort item indices by shrunk width descending (longest first).
    std::vector<int32_t> sortedIdx(effectiveChildCount);
    std::iota(sortedIdx.begin(), sortedIdx.end(), 0);
    std::sort(sortedIdx.begin(), sortedIdx.end(),
        [&](int32_t a, int32_t b) { return shrunkWidths[a] > shrunkWidths[b]; });

    // Truncate the k longest items to equal width: avail = (contentMain - sumRest) / k.
    // Stop when the (k+1)th item fits untruncated, or k == count (all truncated).
    std::vector<float> targetWidths = shrunkWidths;
    bool found = false;
    for (int32_t k = 1; k <= effectiveChildCount; ++k) {
        float sumRest = 0.0f;
        for (int32_t j = k; j < effectiveChildCount; ++j) {
            sumRest += shrunkWidths[sortedIdx[j]];
        }
        float avail = (contentMain - sumRest) / static_cast<float>(k);
        if (k == effectiveChildCount || avail >= shrunkWidths[sortedIdx[k]]) {
            for (int32_t j = 0; j < k; ++j) {
                targetWidths[sortedIdx[j]] = avail;
            }
            found = true;
            break;
        }
    }
    if (!found) {
        // Fallback: even split.
        float avail = contentMain / static_cast<float>(effectiveChildCount);
        for (int32_t i = 0; i < effectiveChildCount; ++i) {
            targetWidths[i] = avail;
        }
    }

    // Re-measure with selfIdealSize width = targetWidths so ellipsis clips text.
    visibleItemLength_.clear();
    visibleChildrenMainSize_ = 0.0f;
    std::vector<float> finalWidths(effectiveChildCount, 0.0f);
    for (int32_t i = 0; i < effectiveChildCount; ++i) {
        childLayoutConstraint.selfIdealSize.SetWidth(targetWidths[i]);
        MeasureItem(layoutWrapper, childLayoutConstraint, effectiveChildIndices_[i]);
        auto it = visibleItemLength_.find(effectiveChildIndices_[i]);
        finalWidths[i] = (it != visibleItemLength_.end()) ? it->second : targetWidths[i];
    }
    frameSize.SetWidth(maxWidthPx);
    layoutContiguous(finalWidths);
    contentMainSize_ = contentMain;
}

LayoutConstraintF TabBarLayoutAlgorithm::GetChildConstraint(LayoutWrapper* layoutWrapper, SizeF& frameSize)
{
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_RETURN(layoutProperty, {});
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_RETURN(host, {});
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_RETURN(tabTheme, {});
    auto focusBoardPadding = tabTheme->GetBoardFocusPadding().ConvertToPx();
    auto childLayoutConstraint = layoutProperty->CreateChildConstraint();
    if (axis_ == Axis::HORIZONTAL) {
        isBarAdaptiveHeight_ = GetBarAdaptiveHeight(layoutWrapper);
        isNoMinHeightLimit_ = GetNoMinHeightLimit(layoutWrapper);
        childLayoutConstraint.maxSize.SetWidth(Infinity<float>());
        if (tabBarStyle_ == TabBarStyle::SUBTABBATSTYLE) {
            childLayoutConstraint.minSize.SetWidth(tabTheme->GetSubTabBarMinWidth().ConvertToPx());
        }
        if (!defaultHeight_.has_value()) {
            childLayoutConstraint.parentIdealSize = OptionalSizeF(frameSize);
            childLayoutConstraint.selfIdealSize.SetHeight(frameSize.Height());
        } else if (!isBarAdaptiveHeight_) {
            frameSize.SetHeight(defaultHeight_.value() - verticalPadding_);
            frameSize.MinusHeight(focusBoardPadding * FOCUS_BOARD);
            childLayoutConstraint.parentIdealSize = OptionalSizeF(frameSize);
            childLayoutConstraint.selfIdealSize.SetHeight(frameSize.Height());
        }
    } else {
        childLayoutConstraint.parentIdealSize = OptionalSizeF(frameSize);
        if (layoutProperty->GetTabBarMode().value_or(TabBarMode::FIXED) == TabBarMode::FIXED) {
            frameSize.SetHeight(tabBarStyle_ == TabBarStyle::BOTTOMTABBATSTYLE
                                    ? frameSize.Height() / TWO / childCount_
                                    : frameSize.Height() / childCount_);
            childLayoutConstraint.selfIdealSize = OptionalSizeF(frameSize);
        } else {
            frameSize.MinusWidth(focusBoardPadding * FOCUS_BOARD);
            childLayoutConstraint.maxSize.SetHeight(Infinity<float>());
            childLayoutConstraint.selfIdealSize.SetWidth(frameSize.Width());
        }
    }
    return childLayoutConstraint;
}

void TabBarLayoutAlgorithm::MeasureVisibleItems(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint)
{
    visibleItemLength_.clear();
    visibleChildrenMainSize_ = scrollMargin_ * TWO;
    startMainPos_ = 0.0f;
    endMainPos_ = contentMainSize_;

    if (targetIndex_) {
        targetIndex_ = targetIndex_.value() % childCount_;
        if (effectiveChildIndexSet_.count(targetIndex_.value())) {
            MeasureTargetIndex(layoutWrapper, childLayoutConstraint);
            return;
        }
    } else if (jumpIndex_) {
        if (jumpIndex_.value() >= childCount_) {
            jumpIndex_ = 0;
        }
        if (effectiveChildIndexSet_.count(jumpIndex_.value())) {
            MeasureJumpIndex(layoutWrapper, childLayoutConstraint);
            if (GreatNotEqual(visibleChildrenMainSize_, scrollMargin_ * TWO)) {
                jumpIndex_.reset();
            }
            return;
        }
    } else if (focusIndex_) {
        if (effectiveChildIndexSet_.count(focusIndex_.value())) {
            MeasureFocusIndex(layoutWrapper, childLayoutConstraint);
            return;
        }
    }
    MeasureWithOffset(layoutWrapper, childLayoutConstraint);
}

void TabBarLayoutAlgorithm::MeasureTargetIndex(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint)
{
    MeasureWithOffset(layoutWrapper, childLayoutConstraint);
    if (visibleItemLength_.find(targetIndex_.value()) == visibleItemLength_.end()) {
        return;
    }
    if (GreatOrEqual(visibleItemLength_[targetIndex_.value()], endMainPos_ - startMainPos_)) {
        return;
    }

    if (visibleItemPosition_.empty()) {
        return;
    }
    auto iter = visibleItemPosition_.find(targetIndex_.value());
    if (iter == visibleItemPosition_.end()) {
        return;
    }
    auto space = ((endMainPos_ - startMainPos_) - visibleItemLength_[targetIndex_.value()]) / TWO;
    startMainPos_ = std::min(startMainPos_, iter->second.startPos - space);
    endMainPos_ = std::max(endMainPos_, iter->second.endPos + space);
    auto startIndex = visibleItemPosition_.begin()->first - 1;
    auto startPos = visibleItemPosition_.begin()->second.startPos;
    auto endIndex = visibleItemPosition_.rbegin()->first + 1;
    auto endPos = visibleItemPosition_.rbegin()->second.endPos;
    LayoutForward(layoutWrapper, childLayoutConstraint, endIndex, endPos);
    LayoutBackward(layoutWrapper, childLayoutConstraint, startIndex, startPos);

    startMainPos_ = 0.0f;
    endMainPos_ = contentMainSize_;
    AdjustPosition(layoutWrapper, childLayoutConstraint, startIndex, endIndex, startPos, endPos);
}

void TabBarLayoutAlgorithm::MeasureJumpIndex(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint)
{
    visibleItemPosition_.clear();
    MeasureItem(layoutWrapper, childLayoutConstraint, jumpIndex_.value());
    if (visibleItemLength_.find(jumpIndex_.value()) == visibleItemLength_.end()) {
        return;
    }
    if (GreatOrEqual(visibleItemLength_[jumpIndex_.value()], endMainPos_ - startMainPos_)) {
        visibleItemPosition_[jumpIndex_.value()] = { 0.0f, visibleItemLength_[jumpIndex_.value()] };
        return;
    }

    auto startIndex = jumpIndex_.value() - 1;
    auto startPos = ((endMainPos_ - startMainPos_) - visibleItemLength_[jumpIndex_.value()]) / TWO;
    auto endIndex = jumpIndex_.value() + 1;
    auto endPos = ((endMainPos_ - startMainPos_) + visibleItemLength_[jumpIndex_.value()]) / TWO;
    visibleItemPosition_[jumpIndex_.value()] = { startPos, endPos };
    LayoutForward(layoutWrapper, childLayoutConstraint, endIndex, endPos);
    LayoutBackward(layoutWrapper, childLayoutConstraint, startIndex, startPos);

    AdjustPosition(layoutWrapper, childLayoutConstraint, startIndex, endIndex, startPos, endPos);
}

void TabBarLayoutAlgorithm::MeasureFocusIndex(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint)
{
    if (visibleItemPosition_.empty()) {
        return;
    }
    auto startIndex = focusIndex_.value();
    auto startPos = endMainPos_;
    auto endIndex = focusIndex_.value();
    auto endPos = 0.0f;

    auto iter = visibleItemPosition_.find(focusIndex_.value());
    if ((iter != visibleItemPosition_.end() && LessNotEqual(iter->second.startPos, 0.0f)) ||
        focusIndex_.value() < visibleItemPosition_.begin()->first) {
        if (focusIndex_.value() == 0) {
            endPos += scrollMargin_;
        }
        startIndex = endIndex - 1;
        startPos = endPos;
    } else if ((iter != visibleItemPosition_.end() && GreatNotEqual(iter->second.endPos, contentMainSize_)) ||
               focusIndex_.value() > visibleItemPosition_.rbegin()->first) {
        if (focusIndex_.value() == childCount_ - 1) {
            startPos -= scrollMargin_;
        }
        endIndex = startIndex + 1;
        endPos = startPos;
    } else {
        return;
    }
    visibleItemPosition_.clear();
    LayoutForward(layoutWrapper, childLayoutConstraint, endIndex, endPos);
    LayoutBackward(layoutWrapper, childLayoutConstraint, startIndex, startPos);
    if (!canOverScroll_) {
        AdjustPosition(layoutWrapper, childLayoutConstraint, startIndex, endIndex, startPos, endPos);
    }
}

void TabBarLayoutAlgorithm::MeasureWithOffset(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint)
{
    auto startIndex = -1;
    auto startPos = scrollMargin_;
    auto endIndex = 0;
    auto endPos = scrollMargin_;
    if (isRTL_ && axis_ == Axis::HORIZONTAL) {
        currentDelta_ = -currentDelta_;
    }
    if (NonNegative(currentDelta_)) {
        if (!visibleItemPosition_.empty()) {
            endIndex = visibleItemPosition_.begin()->first;
            endPos = visibleItemPosition_.begin()->second.startPos;
        }
        startIndex = endIndex - 1;
        startPos = endPos;
    } else {
        if (!visibleItemPosition_.empty()) {
            startIndex = visibleItemPosition_.rbegin()->first;
            startPos = visibleItemPosition_.rbegin()->second.endPos;
        }
        endIndex = startIndex + 1;
        endPos = startPos;
    }

    startPos += currentDelta_;
    endPos += currentDelta_;
    visibleItemPosition_.clear();
    LayoutForward(layoutWrapper, childLayoutConstraint, endIndex, endPos);
    LayoutBackward(layoutWrapper, childLayoutConstraint, startIndex, startPos);

    if (!canOverScroll_) {
        AdjustPosition(layoutWrapper, childLayoutConstraint, startIndex, endIndex, startPos, endPos);
    }
}

void TabBarLayoutAlgorithm::AdjustPosition(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint,
    int32_t startIndex, int32_t endIndex, float startPos, float endPos)
{
    if (GreatNotEqual(startPos, startMainPos_ + scrollMargin_)) {
        auto offset = startPos - startMainPos_ - scrollMargin_;
        for (auto& pos : visibleItemPosition_) {
            pos.second.startPos -= offset;
            pos.second.endPos -= offset;
        }
        endPos -= offset;
        LayoutForward(layoutWrapper, childLayoutConstraint, endIndex, endPos);
    } else if (LessNotEqual(endPos, endMainPos_ - scrollMargin_)) {
        auto offset = endMainPos_ - scrollMargin_ - endPos;
        for (auto& pos : visibleItemPosition_) {
            pos.second.startPos += offset;
            pos.second.endPos += offset;
        }
        startPos += offset;
        LayoutBackward(layoutWrapper, childLayoutConstraint, startIndex, startPos);
    }
}

void TabBarLayoutAlgorithm::LayoutForward(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint,
    int32_t& endIndex, float& endPos)
{
    // 1.When first item is invisible and located to the right or below the tab bar, measure at least one item.
    // 2.When set the height of tab bar to auto, measure all items to find max height of items.
    // 3.If target index exists, measure items from the end index to target index.
    while (endIndex < childCount_ && (endIndex == 0 || LessNotEqual(endPos, endMainPos_) || isBarAdaptiveHeight_ ||
        (targetIndex_ && endIndex <= targetIndex_.value()))) {
        if (endIndex < 0) {
            endIndex = 0;
            continue;
        }
        if (!effectiveChildIndexSet_.count(endIndex)) {
            endIndex++;
            continue;
        }
        MeasureItem(layoutWrapper, childLayoutConstraint, endIndex);
        visibleItemPosition_[endIndex] = { endPos, endPos + visibleItemLength_[endIndex] };
        endPos += visibleItemLength_[endIndex];
        if (endIndex < childCount_ - 1 && LessOrEqual(endPos, startMainPos_) && !isBarAdaptiveHeight_ &&
            !targetIndex_.has_value()) {
            visibleChildrenMainSize_ -= visibleItemLength_[endIndex];
            visibleItemLength_.erase(endIndex);
            visibleItemPosition_.erase(endIndex);
        }
        endIndex++;
    }
}

void TabBarLayoutAlgorithm::LayoutBackward(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint,
    int32_t& startIndex, float& startPos)
{
    // 1.When last item is invisible and located to the left or above the tab bar, measure at least one item.
    // 2.When set the height of tab bar to auto, measure all items to find max height of items.
    // 3.If target index exists, measure items from the start index to target index.
    while (startIndex >= 0 && (startIndex == childCount_ - 1 || GreatNotEqual(startPos, startMainPos_) ||
        isBarAdaptiveHeight_ || (targetIndex_ && startIndex >= targetIndex_.value()))) {
        if (startIndex >= childCount_) {
            startIndex = childCount_ - 1;
            continue;
        }
        if (!effectiveChildIndexSet_.count(startIndex)) {
            startIndex--;
            continue;
        }
        MeasureItem(layoutWrapper, childLayoutConstraint, startIndex);
        visibleItemPosition_[startIndex] = { startPos - visibleItemLength_[startIndex], startPos };
        startPos -= visibleItemLength_[startIndex];
        if (startIndex > 0 && GreatOrEqual(startPos, endMainPos_) && !isBarAdaptiveHeight_ &&
            !targetIndex_.has_value()) {
            visibleChildrenMainSize_ -= visibleItemLength_[startIndex];
            visibleItemLength_.erase(startIndex);
            visibleItemPosition_.erase(startIndex);
        }
        startIndex--;
    }
}

void TabBarLayoutAlgorithm::MeasureItem(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint,
    int32_t index)
{
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabBarPattern = host->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(index);
    CHECK_NULL_VOID (childWrapper);
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    if (tabBarPattern->GetTabBarStyle(index) == TabBarStyle::BOTTOMTABBATSTYLE && axis_ == Axis::HORIZONTAL) {
        ResetBottomTabItemMargin(childWrapper->GetHostNode());
    }
    if (layoutProperty->GetTabBarMode().value_or(TabBarMode::FIXED) == TabBarMode::SCROLLABLE &&
        axis_ == Axis::HORIZONTAL) {
        ResetScrollableMarqueeOverflow(childWrapper->GetHostNode());
    }
    UpdateMaxLines(layoutWrapper, index);
    SetTabBarMargin(childWrapper, index);
    childWrapper->Measure(childLayoutConstraint);
    auto geometryNode = childWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    visibleItemLength_[index] = geometryNode->GetMarginFrameSize().MainSize(axis_);
    visibleChildrenMainSize_ += visibleItemLength_[index];
    if (isBarAdaptiveHeight_) {
        maxHeight_ = std::max(maxHeight_.value_or(0.0f), geometryNode->GetMarginFrameSize().MainSize(Axis::VERTICAL));
    }
}

void TabBarLayoutAlgorithm::SetTabBarMargin(RefPtr<LayoutWrapper> layoutWrapper, int32_t index)
{
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabBarPattern = host->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    CHECK_NULL_VOID(tabBarPattern->GetTabBarStyle(index) == TabBarStyle::SUBTABBATSTYLE);
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(index);
    CHECK_NULL_VOID (childWrapper);

    auto textWrapper = childWrapper->GetOrCreateChildByIndex(1);
    CHECK_NULL_VOID(textWrapper);
    auto textLayoutProperty = AceType::DynamicCast<TextLayoutProperty>(textWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(textLayoutProperty);
    if (NeedAdaptForAging(host)) {
        textLayoutProperty->UpdateMargin({ CalcLength(tabTheme->GetSubTabBarLeftRightMargin()),
            CalcLength(tabTheme->GetSubTabBarLeftRightMargin()), {}, {}, {}, {} });
    } else {
        textLayoutProperty->UpdateMargin({ CalcLength(0.0_vp), CalcLength(0.0_vp), {}, {}, {}, {} });
    }
}

void TabBarLayoutAlgorithm::MeasureItemSecond(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint,
    SizeF& frameSize)
{
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabBarPattern = host->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);

    visibleChildrenMainSize_ = scrollMargin_ * TWO;
    if (isBarAdaptiveHeight_) {
        if (isNoMinHeightLimit_) {
            frameSize.SetHeight(maxHeight_.value_or(0.0f));
        } else {
            frameSize.SetHeight(std::max(defaultHeight_.value_or(0.0f) - verticalPadding_, maxHeight_.value_or(0.0f)));
        }
        childLayoutConstraint.parentIdealSize = OptionalSizeF(frameSize);
        childLayoutConstraint.selfIdealSize.SetHeight(frameSize.Height());
    }
    for (auto& iter : visibleItemPosition_) {
        childLayoutConstraint.selfIdealSize.SetWidth(visibleItemLength_[iter.first]);
        auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(iter.first);
        CHECK_NULL_VOID(childWrapper);
        auto columnFrameNode = childWrapper->GetHostNode();
        if (columnFrameNode) {
            auto iconFrameNode = TabBarPattern::GetIconNodeFromColumn(columnFrameNode);
            if (iconFrameNode && iconFrameNode->GetTag() == V2::SYMBOL_ETS_TAG) {
                childWrapper->GetLayoutProperty()->UpdatePropertyChangeFlag(PROPERTY_UPDATE_MEASURE);
            }
        }
        childWrapper->Measure(childLayoutConstraint);
        auto geometryNode = childWrapper->GetGeometryNode();
        CHECK_NULL_VOID(geometryNode);
        visibleChildrenMainSize_ += geometryNode->GetMarginFrameSize().MainSize(axis_);
        tabBarPattern->UpdateSymbolEffect(iter.first);
    }
}

void TabBarLayoutAlgorithm::MeasureMask(LayoutWrapper* layoutWrapper) const
{
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto maskLayoutConstraint = layoutProperty->CreateChildConstraint();
    auto selectedMaskWrapper = layoutWrapper->GetOrCreateChildByIndex(childCount_);
    CHECK_NULL_VOID(selectedMaskWrapper);
    maskLayoutConstraint.selfIdealSize = OptionalSizeF(selectedMaskWrapper->GetGeometryNode()->GetFrameSize());
    selectedMaskWrapper->Measure(maskLayoutConstraint);

    auto unselectedMaskWrapper = layoutWrapper->GetOrCreateChildByIndex(childCount_ + 1);
    CHECK_NULL_VOID(unselectedMaskWrapper);
    maskLayoutConstraint.selfIdealSize = OptionalSizeF(unselectedMaskWrapper->GetGeometryNode()->GetFrameSize());
    unselectedMaskWrapper->Measure(maskLayoutConstraint);
}

void TabBarLayoutAlgorithm::MeasureMaxHeight(LayoutWrapper* layoutWrapper, LayoutConstraintF& childLayoutConstraint)
{
    auto effectiveChildCount = static_cast<int32_t>(effectiveChildIndices_.size());
    for (int32_t index = 0; index < effectiveChildCount; ++index) {
        auto childIndex = effectiveChildIndices_[index];
        auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(childIndex);
        CHECK_NULL_VOID(childWrapper);
        if (static_cast<int32_t>(visibleItemLength_.size()) == effectiveChildCount) {
            childLayoutConstraint.selfIdealSize.SetWidth(visibleItemLength_[childIndex]);
        }
        childWrapper->Measure(childLayoutConstraint);
        auto geometryNode = childWrapper->GetGeometryNode();
        CHECK_NULL_VOID(geometryNode);
        maxHeight_ = std::max(maxHeight_.value_or(0.0f), geometryNode->GetMarginFrameSize().MainSize(Axis::VERTICAL));
    }
}

void TabBarLayoutAlgorithm::HandleAlwaysAverageSplitLayoutStyle(LayoutWrapper* layoutWrapper)
{
    std::map<int32_t, float> originalVisibleItemLength;
    auto effectiveChildCount = static_cast<int32_t>(effectiveChildIndices_.size());
    for (int32_t index = 0; index < effectiveChildCount; index++) {
        auto childIndex = effectiveChildIndices_[index];
        originalVisibleItemLength[childIndex] = visibleItemLength_[childIndex];
        visibleItemLength_[childIndex] = 0.0f;
    }

    bool hasLongItem = false;
    int32_t remainingChildCount = effectiveChildCount;
    auto totalWidth = contentMainSize_ - scrollMargin_ * TWO;
    auto allocatedItemWidth = 0.0f;

    /* Calculate the widths of long items. A long item refers to an item whose length is above the average,
        so remainingChildCount can't be zero */
    do {
        allocatedItemWidth = totalWidth / remainingChildCount;
        hasLongItem = false;
        for (int32_t index = 0; index < effectiveChildCount; index++) {
            auto childIndex = effectiveChildIndices_[index];
            if (NearZero(visibleItemLength_[childIndex]) &&
                GreatNotEqual(originalVisibleItemLength[childIndex], allocatedItemWidth)) {
                visibleItemLength_[childIndex] = originalVisibleItemLength[childIndex];
                hasLongItem = true;
                remainingChildCount--;
                totalWidth -= originalVisibleItemLength[childIndex];
            }
        }
    } while (hasLongItem && remainingChildCount > 0 && Positive(totalWidth));

    // Calculate the widths of other items
    for (int32_t index = 0; index < effectiveChildCount; index++) {
        auto childIndex = effectiveChildIndices_[index];
        if (NearZero(visibleItemLength_[childIndex])) {
            visibleItemLength_[childIndex] = allocatedItemWidth;
        }
    }
}

void TabBarLayoutAlgorithm::HandleSpaceBetweenOrCenterLayoutStyle(LayoutWrapper* layoutWrapper)
{
    if (GreatNotEqual(visibleChildrenMainSize_, contentMainSize_ / TWO)) {
        useItemWidth_ = false;
        return;
    }
    auto effectiveChildCount = static_cast<int32_t>(effectiveChildIndices_.size());
    auto additionalWidth = (contentMainSize_ / TWO - visibleChildrenMainSize_) / effectiveChildCount;

    for (int32_t index = 0; index < effectiveChildCount; ++index) {
        auto childIndex = effectiveChildIndices_[index];
        visibleItemLength_[childIndex] += additionalWidth;
    }
}

void TabBarLayoutAlgorithm::ApplyLayoutMode(LayoutWrapper* layoutWrapper, float allocatedWidth)
{
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    auto tabBarPattern = host->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);

    bool isVertical = LessOrEqual(allocatedWidth, tabTheme->GetHorizontalBottomTabMinWidth().ConvertToPx());

    // Calculate the initial buffer and initial space request of each item.
    for (int32_t index = 0; index < static_cast<int32_t>(effectiveChildIndices_.size()); ++index) {
        auto childIndex = effectiveChildIndices_[index];
        auto bottomTabBarStyle = tabBarPattern->GetBottomTabBarStyle(childIndex);
        if (tabBarPattern->GetTabBarStyle(childIndex) != TabBarStyle::BOTTOMTABBATSTYLE ||
            bottomTabBarStyle.layoutMode != LayoutMode::AUTO) {
            continue;
        }
        auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(childIndex);
        CHECK_NULL_VOID(childWrapper);
        auto childNode = childWrapper->GetHostNode();
        CHECK_NULL_VOID(childNode);
        auto linearLayoutProperty = AceType::DynamicCast<LinearLayoutProperty>(childWrapper->GetLayoutProperty());
        CHECK_NULL_VOID(linearLayoutProperty);
        auto textFrameNode = TabBarPattern::GetTextNodeFromColumn(childNode);
        auto textLayoutProperty = textFrameNode ? textFrameNode->GetLayoutProperty<TextLayoutProperty>() : nullptr;
        if (isVertical) {
            linearLayoutProperty->UpdateFlexDirection(FlexDirection::COLUMN);
            linearLayoutProperty->UpdateSpace(tabTheme->GetBottomTabBarSpace());
            linearLayoutProperty->UpdateMainAxisAlign(bottomTabBarStyle.verticalAlign);
            linearLayoutProperty->UpdateCrossAxisAlign(FlexAlign::CENTER);
            linearLayoutProperty->SetIsVertical(true);
            if (textLayoutProperty) {
                textLayoutProperty->UpdateTextAlign(TextAlign::CENTER);
            }
        } else {
            linearLayoutProperty->UpdateFlexDirection(FlexDirection::ROW);
            linearLayoutProperty->UpdateSpace(tabTheme->GetHorizontalBottomTabBarSpace());
            linearLayoutProperty->UpdateMainAxisAlign(FlexAlign::CENTER);
            linearLayoutProperty->UpdateCrossAxisAlign(bottomTabBarStyle.verticalAlign);
            linearLayoutProperty->SetIsVertical(false);
            if (textLayoutProperty) {
                textLayoutProperty->UpdateTextAlign(TextAlign::LEFT);
            }
        }
        // Sync layout direction to contentChild when badge is present
        SyncBadgeContentChildLayout(childNode, isVertical, tabTheme, bottomTabBarStyle);
        if (!tabBarPattern->GetBottomTabLabelStyle(childNode->GetId()).fontSize.has_value() &&
            Container::GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWELVE)) {
            textLayoutProperty->UpdateFontSize(
                isVertical ? tabTheme->GetBottomTabTextSize() : tabTheme->GetBottomTabHorizontalTextSize());
        }
    }
}

void TabBarLayoutAlgorithm::ResetBottomTabItemMargin(const RefPtr<FrameNode>& columnFrameNode)
{
    CHECK_NULL_VOID(columnFrameNode);
    ResetIconMargin(TabBarPattern::GetIconNodeFromColumn(columnFrameNode));
    auto textFrameNode = TabBarPattern::GetTextNodeFromColumn(columnFrameNode);
    if (textFrameNode) {
        auto textLayoutProperty = textFrameNode->GetLayoutProperty<TextLayoutProperty>();
        if (textLayoutProperty) {
            textLayoutProperty->UpdateMargin(
                { CalcLength(0.0_vp), CalcLength(0.0_vp), {}, {}, {}, {} });
        }
    }
}

void TabBarLayoutAlgorithm::ResetIconMargin(const RefPtr<FrameNode>& iconFrameNode)
{
    CHECK_NULL_VOID(iconFrameNode);
    static const MarginProperty zeroMargin = { CalcLength(0.0_vp), CalcLength(0.0_vp), {}, {}, {}, {} };
    if (iconFrameNode->GetTag() == V2::SYMBOL_ETS_TAG) {
        auto symbolLayoutProperty = iconFrameNode->GetLayoutProperty<TextLayoutProperty>();
        if (symbolLayoutProperty) {
            symbolLayoutProperty->UpdateMargin(zeroMargin);
        }
    } else {
        auto imageLayoutProperty = iconFrameNode->GetLayoutProperty<ImageLayoutProperty>();
        if (imageLayoutProperty) {
            imageLayoutProperty->UpdateMargin(zeroMargin);
        }
    }
}

void TabBarLayoutAlgorithm::ResetScrollableMarqueeOverflow(const RefPtr<FrameNode>& columnFrameNode)
{
    CHECK_NULL_VOID(columnFrameNode);
    auto textFrameNode = TabBarPattern::GetTextNodeFromColumn(columnFrameNode);
    CHECK_NULL_VOID(textFrameNode);
    auto textLayoutProperty = textFrameNode->GetLayoutProperty<TextLayoutProperty>();
    if (textLayoutProperty &&
        textLayoutProperty->GetTextOverflow().value_or(TextOverflow::NONE) == TextOverflow::MARQUEE) {
        textLayoutProperty->UpdateTextOverflow(TextOverflow::NONE);
    }
}

void TabBarLayoutAlgorithm::SyncBadgeContentChildLayout(const RefPtr<FrameNode>& childNode, bool isVertical,
    const RefPtr<TabTheme>& tabTheme, const BottomTabBarStyle& bottomTabBarStyle)
{
    CHECK_NULL_VOID(childNode);
    CHECK_NULL_VOID(tabTheme);
    auto& columnChildren = childNode->GetChildren();
    if (columnChildren.empty()) {
        return;
    }
    auto firstChild = AceType::DynamicCast<FrameNode>(columnChildren.front());
    if (!firstChild || firstChild->GetTag() != BADGE_ETS_TAG) {
        return;
    }
    auto& badgeChildren = firstChild->GetChildren();
    if (badgeChildren.empty()) {
        return;
    }
    auto contentChild = AceType::DynamicCast<FrameNode>(badgeChildren.front());
    CHECK_NULL_VOID(contentChild);
    auto contentChildLayout = contentChild->GetLayoutProperty<LinearLayoutProperty>();
    CHECK_NULL_VOID(contentChildLayout);
    if (isVertical) {
        contentChildLayout->UpdateFlexDirection(FlexDirection::COLUMN);
        contentChildLayout->UpdateSpace(tabTheme->GetBottomTabBarSpace());
        contentChildLayout->UpdateMainAxisAlign(bottomTabBarStyle.verticalAlign);
        contentChildLayout->UpdateCrossAxisAlign(FlexAlign::CENTER);
        contentChildLayout->SetIsVertical(true);
    } else {
        contentChildLayout->UpdateFlexDirection(FlexDirection::ROW);
        contentChildLayout->UpdateSpace(tabTheme->GetHorizontalBottomTabBarSpace());
        contentChildLayout->UpdateMainAxisAlign(FlexAlign::CENTER);
        contentChildLayout->UpdateCrossAxisAlign(bottomTabBarStyle.verticalAlign);
        contentChildLayout->SetIsVertical(false);
    }
    // Sync RTL direction to badge node on every layout pass so that runtime direction
    // changes are reflected without requiring a badge property update. contentChild direction
    // is intentionally left to system/app-level resolution for consistency with non-badge items.
    auto badgeLayoutProp = firstChild->GetLayoutProperty<BadgeLayoutProperty>();
    if (badgeLayoutProp) {
        badgeLayoutProp->UpdateLayoutDirection(isRTL_ ? TextDirection::RTL : TextDirection::LTR);
    }
}

void TabBarLayoutAlgorithm::ApplySymmetricExtensible(LayoutWrapper* layoutWrapper, float allocatedWidth)
{
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabBarPattern = host->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    auto effectiveChildCount = static_cast<int32_t>(effectiveChildIndices_.size());
    if (effectiveChildCount <= TWO || effectiveChildCount > static_cast<int32_t>(visibleItemLength_.size())) {
        for (int32_t index = 0; index < effectiveChildCount; ++index) {
            auto childIndex = effectiveChildIndices_[index];
            if (visibleItemLength_.count(childIndex)) {
                visibleItemLength_[childIndex] = allocatedWidth;
            }
        }
        return;
    }

    std::vector<float> leftBuffers(effectiveChildCount);
    std::vector<float> rightBuffers(effectiveChildCount);
    std::vector<float> spaceRequests(effectiveChildCount);

    // Calculate the initial buffer and initial space request of each item.
    for (int32_t index = 0; index < effectiveChildCount; ++index) {
        auto childIndex = effectiveChildIndices_[index];
        auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(childIndex);
        CHECK_NULL_VOID(childWrapper);
        auto linearLayoutProperty = AceType::DynamicCast<LinearLayoutProperty>(childWrapper->GetLayoutProperty());
        CHECK_NULL_VOID(linearLayoutProperty);
        if (GreatNotEqual(visibleItemLength_[childIndex], allocatedWidth)) {
            if (tabBarPattern->GetTabBarStyle(childIndex) == TabBarStyle::BOTTOMTABBATSTYLE &&
                tabBarPattern->GetBottomTabBarStyle(childIndex).symmetricExtensible && index > 0 &&
                index < effectiveChildCount - 1) {
                spaceRequests[index] = (visibleItemLength_[childIndex] - allocatedWidth) / TWO;
            }
        } else {
            if (tabBarPattern->GetTabBarStyle(childIndex) == TabBarStyle::BOTTOMTABBATSTYLE) {
                leftBuffers[index] = index == 0 ? 0.0f : (allocatedWidth - visibleItemLength_[childIndex]) / TWO;
                rightBuffers[index] =
                    index == effectiveChildCount - 1 ? 0.0f : (allocatedWidth - visibleItemLength_[childIndex]) / TWO;
            }
        }
    }

    // Decide the used buffer and used space request of each item.
    for (int32_t index = 1; index < effectiveChildCount - 1; ++index) {
        auto actualRequest = std::min(std::min(rightBuffers[index - 1], leftBuffers[index + 1]), spaceRequests[index]);
        spaceRequests[index] = actualRequest;
        rightBuffers[index - 1] = actualRequest;
        leftBuffers[index + 1] = actualRequest;
    }

    spaceRequests[0] = 0.0f;
    spaceRequests[effectiveChildCount - 1] = 0.0f;

    leftBuffers[1] = 0.0f;
    rightBuffers[effectiveChildCount - TWO] = 0.0f;

    CalculateItemWidthsForSymmetricExtensible(layoutWrapper, spaceRequests, leftBuffers, rightBuffers, allocatedWidth);
}

void TabBarLayoutAlgorithm::CalculateItemWidthsForSymmetricExtensible(LayoutWrapper* layoutWrapper,
    const std::vector<float>& spaceRequests, const std::vector<float>& leftBuffers,
    const std::vector<float>& rightBuffers, float allocatedWidth)
{
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabBarPattern = host->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    auto effectiveChildCount = static_cast<int32_t>(effectiveChildIndices_.size());
    if ((static_cast<int32_t>(spaceRequests.size()) != effectiveChildCount) ||
        (static_cast<int32_t>(leftBuffers.size()) != effectiveChildCount) ||
        (static_cast<int32_t>(rightBuffers.size()) != effectiveChildCount) ||
        (static_cast<int32_t>(visibleItemLength_.size()) != effectiveChildCount)) {
        return;
    }

    for (int32_t index = 0; index < effectiveChildCount; ++index) {
        auto childIndex = effectiveChildIndices_[index];
        if (tabBarPattern->GetTabBarStyle(childIndex) != TabBarStyle::BOTTOMTABBATSTYLE) {
            visibleItemLength_[childIndex] = allocatedWidth;
            continue;
        }
        if (!NearZero(spaceRequests[index])) {
            visibleItemLength_[childIndex] = allocatedWidth + spaceRequests[index] * TWO;
        } else if (!NearZero(leftBuffers[index]) || !NearZero(rightBuffers[index])) {
            visibleItemLength_[childIndex] = allocatedWidth - leftBuffers[index] - rightBuffers[index];
            auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(childIndex);
            CHECK_NULL_VOID(childWrapper);
            // Adjust margin to keep the position of current item.
            auto leftMargin = rightBuffers[index];
            auto rightMargin = leftBuffers[index];
            if (GreatNotEqual(leftMargin, rightMargin)) {
                leftMargin -= rightMargin;
                rightMargin = 0.0f;
            } else {
                rightMargin -= leftMargin;
                leftMargin = 0.0f;
            }
            UpdateChildMarginProperty(rightMargin, leftMargin, childWrapper);
        } else {
            visibleItemLength_[childIndex] = allocatedWidth;
        }
    }
}

void TabBarLayoutAlgorithm::UpdateChildMarginProperty(
    float rightMargin, float leftMargin, const RefPtr<LayoutWrapper>& childWrapper)
{
    auto linearLayoutProperty = AceType::DynamicCast<LinearLayoutProperty>(childWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(linearLayoutProperty);
    auto columnFrameNode = childWrapper->GetHostNode();
    CHECK_NULL_VOID(columnFrameNode);
    auto textFrameNode = TabBarPattern::GetTextNodeFromColumn(columnFrameNode);
    CHECK_NULL_VOID(textFrameNode);
    auto textLayoutProperty = textFrameNode->GetLayoutProperty<TextLayoutProperty>();
    CHECK_NULL_VOID(textLayoutProperty);
    textLayoutProperty->UpdateMargin(
        { CalcLength(Dimension(leftMargin)), CalcLength(Dimension(rightMargin)), {}, {}, {}, {} });
    auto iconFrameNode = TabBarPattern::GetIconNodeFromColumn(columnFrameNode);
    CHECK_NULL_VOID(iconFrameNode);
    if (iconFrameNode->GetTag() == V2::SYMBOL_ETS_TAG) {
        auto symbolLayoutProperty = iconFrameNode->GetLayoutProperty<TextLayoutProperty>();
        if (symbolLayoutProperty) {
            symbolLayoutProperty->UpdateMargin(
                { CalcLength(Dimension(leftMargin)), CalcLength(Dimension(rightMargin)), {}, {}, {}, {} });
            if (linearLayoutProperty->GetFlexDirection().value_or(FlexDirection::COLUMN) == FlexDirection::ROW) {
                symbolLayoutProperty->UpdateMargin({ CalcLength(Dimension(leftMargin)), {}, {}, {}, {}, {} });
                textLayoutProperty->UpdateMargin({ {}, CalcLength(Dimension(rightMargin)), {}, {}, {}, {} });
            }
        }
    } else {
        auto imageLayoutProperty = iconFrameNode->GetLayoutProperty<ImageLayoutProperty>();
        if (imageLayoutProperty) {
            imageLayoutProperty->UpdateMargin(
                { CalcLength(Dimension(leftMargin)), CalcLength(Dimension(rightMargin)), {}, {}, {}, {} });
            if (linearLayoutProperty->GetFlexDirection().value_or(FlexDirection::COLUMN) == FlexDirection::ROW) {
                imageLayoutProperty->UpdateMargin({ CalcLength(Dimension(leftMargin)), {}, {}, {}, {}, {} });
                textLayoutProperty->UpdateMargin({ {}, CalcLength(Dimension(rightMargin)), {}, {}, {}, {} });
            }
        }
    }
}

float TabBarLayoutAlgorithm::ApplyBarGridAlign(
    const RefPtr<TabBarLayoutProperty>& layoutProperty, const SizeF& contentSize) const
{
    if (!layoutProperty->GetBarGridAlign()) {
        return 0.0f;
    }
    auto option = layoutProperty->GetBarGridAlign().value();
    auto gridSizeType = GetGridSizeType(contentSize);
    int32_t columnNum = -1;
    if (gridSizeType == GridSizeType::SM) {
        columnNum = option.sm;
        if (columnNum > SM_COLUMN_NUM) {
            return 0.0f;
        }
    } else if (gridSizeType == GridSizeType::MD) {
        columnNum = option.md;
        if (columnNum > MD_COLUMN_NUM) {
            return 0.0f;
        }
    } else if (gridSizeType == GridSizeType::LG) {
        columnNum = option.lg;
        if (columnNum > LG_COLUMN_NUM) {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
    if (columnNum < 0 || columnNum % 2) {
        return 0.0f;
    }
    auto gridWidth = GetGridWidth(option, contentSize, columnNum);
    return (contentSize.Width() - gridWidth) / TWO;
}

void TabBarLayoutAlgorithm::Layout(LayoutWrapper* layoutWrapper)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    axis_ = layoutProperty->GetAxis().value_or(Axis::HORIZONTAL);
    if ((axis_ == Axis::VERTICAL && NearZero(geometryNode->GetFrameSize().Width())) ||
        (axis_ == Axis::HORIZONTAL && NearZero(geometryNode->GetFrameSize().Height()))) {
        return;
    }
    childCount_ = layoutWrapper->GetTotalChildCount() - MASK_COUNT - IMAGE_INDICATOR_COUNT;
    if (childCount_ <= 0) {
        return;
    }
    if (visibleItemPosition_.empty()) {
        return;
    }

    auto contentSize = geometryNode->GetPaddingSize();
    auto childOffset = OffsetF(0.0f, 0.0f);
    if (geometryNode->GetPadding()) {
        auto left = geometryNode->GetPadding()->left.value_or(0.0f);
        auto top = geometryNode->GetPadding()->top.value_or(0.0f);
        childOffset += OffsetF(left, top);
    }
    if (isRTL_ && axis_ == Axis::HORIZONTAL) {
        childOffset +=
            OffsetF(0.0f, contentSize.Width() - visibleItemPosition_.begin()->second.startPos - barGridMargin_, axis_);
    } else {
        childOffset += OffsetF(barGridMargin_, 0.0f);
        childOffset += OffsetF(0.0f, visibleItemPosition_.begin()->second.startPos, axis_);
    }
    LayoutChildren(layoutWrapper, contentSize, childOffset);
}

void TabBarLayoutAlgorithm::LayoutChildren(LayoutWrapper* layoutWrapper, const SizeF& contentSize, OffsetF& childOffset)
{
    std::map<int32_t, OffsetF> childOffsetDelta;
    for (auto& iter : visibleItemPosition_) {
        auto pos = iter.first;
        auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(pos);
        if (!childWrapper) {
            continue;
        }
        auto childGeometryNode = childWrapper->GetGeometryNode();
        auto childFrameSize = childGeometryNode->GetMarginFrameSize();
        if (isRTL_ && axis_ == Axis::HORIZONTAL) {
            childOffset -= OffsetF(0.0f, childFrameSize.MainSize(axis_), axis_);
        }
        OffsetF centerOffset =
            OffsetF((contentSize.CrossSize(axis_) - childFrameSize.CrossSize(axis_)) / 2.0, 0.0f, axis_);
        childOffsetDelta[pos] = childOffset + centerOffset - childGeometryNode->GetMarginFrameOffset();
        childGeometryNode->SetMarginFrameOffset(childOffset + centerOffset);
        childWrapper->Layout();
        if (!isRTL_ || axis_ != Axis::HORIZONTAL) {
            childOffset += OffsetF(0.0f, childFrameSize.MainSize(axis_), axis_);
        }
    }
    LayoutMask(layoutWrapper, childOffsetDelta);
    LayoutSubTabBarImageIndicator(layoutWrapper);
}

void TabBarLayoutAlgorithm::LayoutMask(LayoutWrapper* layoutWrapper,
    const std::map<int32_t, OffsetF>& childOffsetDelta)
{
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto selectedMaskWrapper = layoutWrapper->GetOrCreateChildByIndex(childCount_);
    CHECK_NULL_VOID(selectedMaskWrapper);
    auto unselectedMaskWrapper = layoutWrapper->GetOrCreateChildByIndex(childCount_ + 1);
    CHECK_NULL_VOID(unselectedMaskWrapper);
    for (int32_t i = 0; i < MASK_COUNT; i++) {
        auto currentWrapper = (i == 0 ? selectedMaskWrapper : unselectedMaskWrapper);
        auto currentMask = (i == 0 ? layoutProperty->GetSelectedMask().value_or(-1)
                                   : layoutProperty->GetUnselectedMask().value_or(-1));
        if (currentMask < 0) {
            currentWrapper->GetGeometryNode()->SetFrameSize(SizeF());
            currentWrapper->Layout();
            currentWrapper->SetActive(false);
        } else {
            auto offset = currentWrapper->GetGeometryNode()->GetMarginFrameOffset();
            auto iter = childOffsetDelta.find(currentMask);
            if (iter != childOffsetDelta.end()) {
                offset += iter->second;
            }
            currentWrapper->GetGeometryNode()->SetMarginFrameOffset(offset);
            auto imageWrapper = currentWrapper->GetOrCreateChildByIndex(0);
            CHECK_NULL_VOID(imageWrapper);
            auto imageNode = imageWrapper->GetHostNode();
            CHECK_NULL_VOID(imageNode);
            auto imageRenderContext = imageNode->GetRenderContext();
            CHECK_NULL_VOID(imageRenderContext);
            imageRenderContext->SetVisible(true);
            currentWrapper->Layout();
            currentWrapper->SetActive(true);
        }
    }
}

GridSizeType TabBarLayoutAlgorithm::GetGridSizeType(const SizeF& frameSize) const
{
    auto gridColumnInfo = GridSystemManager::GetInstance().GetInfoByType(GridColumnType::TAB_BAR);
    CHECK_NULL_RETURN(gridColumnInfo, GridSizeType::UNDEFINED);
    auto parent = gridColumnInfo->GetParent();
    CHECK_NULL_RETURN(parent, GridSizeType::UNDEFINED);
    parent->BuildColumnWidth(frameSize.Width());
    return parent->GetSizeType();
}

float TabBarLayoutAlgorithm::GetGridWidth(
    const BarGridColumnOptions& option, const SizeF& frameSize, int32_t columns) const
{
    auto gridColumnInfo = GridSystemManager::GetInstance().GetInfoByType(GridColumnType::TAB_BAR);
    CHECK_NULL_RETURN(gridColumnInfo, 0.0f);
    auto parent = gridColumnInfo->GetParent();
    CHECK_NULL_RETURN(parent, 0.0f);
    parent->SetGutterWidth(option.gutter);
    parent->SetMarginLeft(option.margin);
    parent->SetMarginRight(option.margin);
    parent->BuildColumnWidth(frameSize.Width());
    if (columns < 0) {
        return gridColumnInfo->GetMaxWidth();
    }
    return gridColumnInfo->GetWidth(columns);
}

void TabBarLayoutAlgorithm::MeasureSubTabBarImageIndicator(LayoutWrapper* layoutWrapper) const
{
    CHECK_NULL_VOID(layoutWrapper);
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabBarPattern = host->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    auto indicatorIndex = layoutWrapper->GetTotalChildCount() - 1;
    auto indicatorWrapper = layoutWrapper->GetOrCreateChildByIndex(indicatorIndex);
    CHECK_NULL_VOID(indicatorWrapper);
    auto index = layoutProperty->GetIndicatorValue(0);
    auto indicatorStyle = tabBarPattern->GetIndicatorStyleByIndex(index);
    auto indicatorProp = indicatorWrapper->GetLayoutProperty();
    CHECK_NULL_VOID(indicatorProp);
    if (tabBarPattern->NeedShowImageIndicator(index)) {
        auto subTabBarWrapper = layoutWrapper->GetOrCreateChildByIndex(index);
        CHECK_NULL_VOID(subTabBarWrapper);
        auto indicatorWidth = indicatorStyle.width.ConvertToPx();
        if (NearZero(indicatorWidth)) {
            auto textWrapper = subTabBarWrapper->GetOrCreateChildByIndex(1);
            CHECK_NULL_VOID(textWrapper);
            auto textGeometryNode = textWrapper->GetGeometryNode();
            CHECK_NULL_VOID(textGeometryNode);
            auto textFrameSize = textGeometryNode->GetFrameSize();
            indicatorWidth = textFrameSize.Width();
        }
        indicatorProp->UpdateUserDefinedIdealSize(
            CalcSize(NG::CalcLength(indicatorWidth, DimensionUnit::PX), NG::CalcLength(indicatorStyle.height)));
    } else {
        indicatorProp->UpdateUserDefinedIdealSize(CalcSize(NG::CalcLength(0), NG::CalcLength(0)));
    }
    auto childLayoutConstraint = layoutProperty->CreateChildConstraint();
    indicatorWrapper->Measure(childLayoutConstraint);
}

void TabBarLayoutAlgorithm::LayoutSubTabBarImageIndicator(LayoutWrapper* layoutWrapper) const
{
    CHECK_NULL_VOID(layoutWrapper);
    auto layoutProperty = AceType::DynamicCast<TabBarLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto tabBarPattern = host->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    auto indicatorIndex = layoutWrapper->GetTotalChildCount() - 1;
    auto indicatorWrapper = layoutWrapper->GetOrCreateChildByIndex(indicatorIndex);
    CHECK_NULL_VOID(indicatorWrapper);
    auto indicatorGeometryNode = indicatorWrapper->GetGeometryNode();
    CHECK_NULL_VOID(indicatorGeometryNode);
    auto index = layoutProperty->GetIndicatorValue(0);
    auto subTabBarStyle = tabBarPattern->GetIndicatorStyleByIndex(index);
    if (tabBarPattern->NeedShowImageIndicator(index)) {
        OffsetF indicatorOffset;
        auto rect = layoutProperty->GetIndicatorRect(index);
        auto indicatorFrameSize = indicatorGeometryNode->GetFrameSize();
        indicatorOffset.SetX(rect.GetX() + rect.Width() / TWO - indicatorFrameSize.Width() / TWO);
        indicatorOffset.SetY(rect.GetY() + subTabBarStyle.marginTop.ConvertToPx());
        indicatorGeometryNode->SetMarginFrameOffset(indicatorOffset);
    } else {
        indicatorGeometryNode->SetMarginFrameOffset(OffsetF());
    }
    indicatorWrapper->Layout();
}
} // namespace OHOS::Ace::NG
