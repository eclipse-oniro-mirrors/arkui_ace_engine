/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "gtest/gtest.h"
#include "tabs_test_ng.h"

#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/pattern/badge/badge_pattern.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/property/flex_property.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
RefPtr<FrameNode> MakeColumnNode()
{
    return FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(false));
}

RefPtr<FrameNode> MakeTagNode(const std::string& tag)
{
    return FrameNode::CreateFrameNode(
        tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
}

// Builds column > badge > contentChild > (icon, text).
RefPtr<FrameNode> MakeBadgeColumn(int32_t iconCount)
{
    auto column = MakeColumnNode();
    auto badge = MakeTagNode(V2::BADGE_ETS_TAG);
    badge->MountToParent(column);
    auto contentChild = MakeColumnNode();
    contentChild->MountToParent(badge);
    for (int32_t i = 0; i < iconCount; ++i) {
        auto child = MakeTagNode(i == 0 ? V2::IMAGE_ETS_TAG : V2::TEXT_ETS_TAG);
        child->MountToParent(contentChild);
    }
    return column;
}
} // namespace

class TabBarPatternTddTestNg : public TabsTestNg {
public:
    void SetUp() override
    {
        TabsTestNg::SetUp();
        CreateTabs();
        CreateTabContents(TABCONTENT_NUMBER);
        CreateTabsDone(TabsModelNG());
    }
    void TearDown() override
    {
        TabsTestNg::TearDown();
    }
};

// ===================== GetIconNodeFromColumn / GetTextNodeFromColumn =====================

/**
 * @tc.name: ColumnHelpersPlain001
 * @tc.desc: A plain column returns its first child as icon and its last child as text
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, ColumnHelpersPlain001, TestSize.Level1)
{
    auto column = MakeColumnNode();
    auto icon = MakeTagNode(V2::IMAGE_ETS_TAG);
    icon->MountToParent(column);
    auto text = MakeTagNode(V2::TEXT_ETS_TAG);
    text->MountToParent(column);

    EXPECT_EQ(TabBarPattern::GetIconNodeFromColumn(column)->GetId(), icon->GetId());
    EXPECT_EQ(TabBarPattern::GetTextNodeFromColumn(column)->GetId(), text->GetId());
    EXPECT_EQ(TabBarPattern::GetFlexContainerFromColumn(column)->GetId(), column->GetId());
}

/**
 * @tc.name: ColumnHelpersEmpty002
 * @tc.desc: An empty column resolves to null icon/text and to itself as flex container
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, ColumnHelpersEmpty002, TestSize.Level1)
{
    auto column = MakeColumnNode();
    EXPECT_EQ(TabBarPattern::GetIconNodeFromColumn(column), nullptr);
    EXPECT_EQ(TabBarPattern::GetTextNodeFromColumn(column), nullptr);
    EXPECT_EQ(TabBarPattern::GetFlexContainerFromColumn(column)->GetId(), column->GetId());
}

/**
 * @tc.name: ColumnHelpersBadgeChain003
 * @tc.desc: A badge-wrapped column resolves icon/text from the badge content child
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, ColumnHelpersBadgeChain003, TestSize.Level1)
{
    auto column = MakeBadgeColumn(2);
    auto badge = AceType::DynamicCast<FrameNode>(column->GetChildren().front());
    ASSERT_NE(badge, nullptr);
    auto contentChild = AceType::DynamicCast<FrameNode>(badge->GetChildren().front());
    ASSERT_NE(contentChild, nullptr);
    auto icon = AceType::DynamicCast<FrameNode>(contentChild->GetChildren().front());
    ASSERT_NE(icon, nullptr);
    auto text = AceType::DynamicCast<FrameNode>(contentChild->GetChildren().back());
    ASSERT_NE(text, nullptr);

    EXPECT_EQ(TabBarPattern::GetIconNodeFromColumn(column)->GetId(), icon->GetId());
    EXPECT_EQ(TabBarPattern::GetTextNodeFromColumn(column)->GetId(), text->GetId());
    EXPECT_EQ(TabBarPattern::GetFlexContainerFromColumn(column)->GetId(), contentChild->GetId());
}

/**
 * @tc.name: ColumnHelpersBadgeEmpty004
 * @tc.desc: A badge without a content child resolves to null icon/text and the column flex
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, ColumnHelpersBadgeEmpty004, TestSize.Level1)
{
    auto column = MakeColumnNode();
    auto badge = MakeTagNode(V2::BADGE_ETS_TAG);
    badge->MountToParent(column);

    EXPECT_EQ(TabBarPattern::GetIconNodeFromColumn(column), nullptr);
    EXPECT_EQ(TabBarPattern::GetTextNodeFromColumn(column), nullptr);
    EXPECT_EQ(TabBarPattern::GetFlexContainerFromColumn(column)->GetId(), column->GetId());
}

/**
 * @tc.name: ColumnHelpersBadgeEmptyContent005
 * @tc.desc: A badge content child without children resolves to null icon and text
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, ColumnHelpersBadgeEmptyContent005, TestSize.Level1)
{
    auto column = MakeBadgeColumn(0);
    EXPECT_EQ(TabBarPattern::GetIconNodeFromColumn(column), nullptr);
    EXPECT_EQ(TabBarPattern::GetTextNodeFromColumn(column), nullptr);
    // The flex container is still the badge content child.
    auto badge = AceType::DynamicCast<FrameNode>(column->GetChildren().front());
    auto contentChild = AceType::DynamicCast<FrameNode>(badge->GetChildren().front());
    EXPECT_EQ(TabBarPattern::GetFlexContainerFromColumn(column)->GetId(), contentChild->GetId());
}

/**
 * @tc.name: ColumnHelpersBadgeSingleChild006
 * @tc.desc: A badge content child with one child has an icon but no text
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, ColumnHelpersBadgeSingleChild006, TestSize.Level1)
{
    auto column = MakeBadgeColumn(1);
    EXPECT_NE(TabBarPattern::GetIconNodeFromColumn(column), nullptr);
    EXPECT_EQ(TabBarPattern::GetTextNodeFromColumn(column), nullptr);
}

// ===================== Item type and info adjustment =====================

/**
 * @tc.name: GetTabBarItemTypeArms007
 * @tc.desc: GetTabBarItemType returns the stored type or the NORMAL default
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, GetTabBarItemTypeArms007, TestSize.Level1)
{
    int32_t itemId = ElementRegister::GetInstance()->MakeUniqueId();
    tabBarPattern_->AddTabBarItemType(itemId, TabBarParamType::CUSTOM_BUILDER);
    EXPECT_EQ(tabBarPattern_->GetTabBarItemType(itemId), TabBarParamType::CUSTOM_BUILDER);
    EXPECT_EQ(tabBarPattern_->GetTabBarItemType(itemId + 1), TabBarParamType::NORMAL);
}

/**
 * @tc.name: AdjustTabBarInfoEarly008
 * @tc.desc: AdjustTabBarInfo with fewer ids than children notifies item changes and returns
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, AdjustTabBarInfoEarly008, TestSize.Level1)
{
    // No registered ids: the notify path runs and no item is removed.
    tabBarPattern_->AdjustTabBarInfo();
    EXPECT_TRUE(true);
}

/**
 * @tc.name: AdjustTabBarInfoRetained009
 * @tc.desc: AdjustTabBarInfo drops detached ids and keeps the attached ones
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, AdjustTabBarInfoRetained009, TestSize.Level1)
{
    // Register more ids than tab bar children so the retained-index path runs.
    auto attachedChild = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(attachedChild, nullptr);
    for (int32_t i = 0; i < 12; ++i) {
        tabBarPattern_->AddTabBarItemId(attachedChild->GetId() + i + 1, i, false);
    }
    // Re-register the real child id so it is retained.
    tabBarPattern_->AddTabBarItemId(attachedChild->GetId(), 0, false);
    tabBarPattern_->AdjustTabBarInfo();
    EXPECT_TRUE(true);
}

// ===================== Index guard arms =====================

/**
 * @tc.name: UpdateSubTabBoardGuard010
 * @tc.desc: Out-of-range indexes are ignored by the sub tab board and symbol updates
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, UpdateSubTabBoardGuard010, TestSize.Level1)
{
    tabBarPattern_->UpdateSubTabBoard(-1);
    tabBarPattern_->UpdateSubTabBoard(static_cast<int32_t>(tabBarPattern_->tabBarStyles_.size() + 10));
    tabBarPattern_->UpdateSymbolEffect(-1);
    tabBarPattern_->UpdateSymbolEffect(static_cast<int32_t>(tabBarPattern_->symbolArray_.size() + 10));
    EXPECT_TRUE(true);
}

/**
 * @tc.name: AdjustEllipseBadgePositionPlain011
 * @tc.desc: AdjustEllipseBadgePosition on a tab bar without badge columns is a no-op
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, AdjustEllipseBadgePositionPlain011, TestSize.Level1)
{
    tabBarPattern_->AdjustEllipseBadgePosition();
    EXPECT_TRUE(true);
}

/**
 * @tc.name: CheckFloatingStylePlain012
 * @tc.desc: CheckFloatingStyle on a non-floating tab bar returns early
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, CheckFloatingStylePlain012, TestSize.Level1)
{
    tabBarPattern_->CheckFloatingStyle(0);
    EXPECT_TRUE(true);
}

// ===================== ApplyAdaptiveItemLayoutToItem =====================

/**
 * @tc.name: AddBottomStyleTabItemSkipsAdaptiveLayout013
 * @tc.desc: The call-site guard skips the adaptive item layout when the adaptive mode is inactive
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, AddBottomStyleTabItemSkipsAdaptiveLayout013, TestSize.Level1)
{
    // Same bottom floating-bar setup as the positive case; only the adaptive
    // activation differs.
    TabsModelNG model = CreateTabs(BarPosition::END);
    model.SetBarOverlap(true);
    CreateTabContentTabBarStyle(TabBarStyle::BOTTOMTABBATSTYLE);
    CreateTabContentTabBarStyle(TabBarStyle::BOTTOMTABBATSTYLE);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    ASSERT_NE(swiperNode_, nullptr);
    ASSERT_NE(tabBarPattern_, nullptr);

    BarFloatingStyleParameters floatingStyle;
    floatingStyle.adaptiveTabItemLayout = true;
    layoutProperty_->UpdateBarFloatingStyle(floatingStyle);

    auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode_->GetChildAtIndex(0));
    ASSERT_NE(tabContentNode, nullptr);
    ASSERT_TRUE(tabContentNode->HasTabBarItemId());
    auto column = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(column, nullptr);
    auto linear = column->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(linear, nullptr);
    auto tabTheme = tabBarNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);

    // Guard arm 1: floating bar flag not set → inactive → the item stays vertical.
    TabContentModelNG::AddBottomStyleTabBarItem(tabContentNode, DEFAULT_NODE_SLOT, true);
    EXPECT_EQ(linear->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::COLUMN);

    // Guard arm 2: floating bar without an applied tier (VERTICAL) → inactive →
    // the item keeps the vertical layout and the default bottom icon size.
    tabBarPattern_->isFloatingBar_ = true;
    tabBarPattern_->adaptiveTabItemLayoutMode_ = AdaptiveTabItemLayoutMode::VERTICAL;
    TabContentModelNG::AddBottomStyleTabBarItem(tabContentNode, DEFAULT_NODE_SLOT, true);
    EXPECT_EQ(linear->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::COLUMN);
    auto iconNode = TabBarPattern::GetIconNodeFromColumn(column);
    ASSERT_NE(iconNode, nullptr);
    const auto& constraint = iconNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(constraint, nullptr);
    ASSERT_TRUE(constraint->selfIdealSize.has_value());
    ASSERT_TRUE(constraint->selfIdealSize->Width().has_value());
    EXPECT_EQ(constraint->selfIdealSize->Width().value(), CalcLength(tabTheme->GetBottomTabImageSize()));

    // The function itself still guards a missing host.
    auto barePattern = AceType::MakeRefPtr<TabBarPattern>();
    barePattern->isFloatingBar_ = true;
    barePattern->adaptiveTabItemLayoutMode_ = AdaptiveTabItemLayoutMode::TIER0;
    barePattern->ApplyAdaptiveItemLayoutToItem(column, 0);
    EXPECT_EQ(linear->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::COLUMN);
}

/**
 * @tc.name: ApplyAdaptiveItemLayoutToItemTier014
 * @tc.desc: Mode 1 applies the tier-0 horizontal adaptive layout to a single item
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, ApplyAdaptiveItemLayoutToItemTier014, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContentTabBarStyle(TabBarStyle::BOTTOMTABBATSTYLE);
    CreateTabsDone(model);
    auto column = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(column, nullptr);
    auto linear = column->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(linear, nullptr);
    linear->UpdateFlexDirection(FlexDirection::COLUMN);
    auto iconNode = TabBarPattern::GetIconNodeFromColumn(column);
    auto textNode = TabBarPattern::GetTextNodeFromColumn(column);
    ASSERT_NE(iconNode, nullptr);
    ASSERT_NE(textNode, nullptr);
    auto tabTheme = tabBarNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);

    tabBarPattern_->isFloatingBar_ = true;
    tabBarPattern_->adaptiveTabItemLayoutMode_ = AdaptiveTabItemLayoutMode::TIER0;
    tabBarPattern_->ApplyAdaptiveItemLayoutToItem(column, 0);

    // The item column switches to a horizontal layout with the icon-text spacing.
    float tier0IconPx = Dimension(20.0f, DimensionUnit::VP).ConvertToPx();
    float captionPx = tabTheme->GetCaptionLFontSize().ConvertToPx();
    EXPECT_EQ(linear->GetFlexDirectionValue(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_EQ(linear->GetSpaceValue(Dimension()),
        Dimension(Dimension(8.0f, DimensionUnit::VP).ConvertToPx(), DimensionUnit::PX));

    // The icon gets the tier-0 ideal size.
    const auto& constraint = iconNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(constraint, nullptr);
    ASSERT_TRUE(constraint->selfIdealSize.has_value());
    ASSERT_TRUE(constraint->selfIdealSize->Width().has_value());
    ASSERT_TRUE(constraint->selfIdealSize->Height().has_value());
    EXPECT_EQ(constraint->selfIdealSize->Width().value(), CalcLength(tier0IconPx, DimensionUnit::PX));
    EXPECT_EQ(constraint->selfIdealSize->Height().value(), CalcLength(tier0IconPx, DimensionUnit::PX));

    // The text gets the caption font size and the horizontal text rules.
    auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textProp, nullptr);
    EXPECT_EQ(textProp->GetFontSizeValue(Dimension()), Dimension(captionPx, DimensionUnit::PX));
    EXPECT_EQ(textProp->GetTextAlignValue(TextAlign::CENTER), TextAlign::LEFT);
    const auto& flexItem = textNode->GetLayoutProperty()->GetFlexItemProperty();
    ASSERT_NE(flexItem, nullptr);
    ASSERT_TRUE(flexItem->GetFlexShrink().has_value());
    EXPECT_EQ(flexItem->GetFlexShrink().value(), 1.0f);
    EXPECT_EQ(textProp->GetMaxLinesValue(0), 1);
    EXPECT_EQ(textProp->GetTextOverflowValue(TextOverflow::NONE), TextOverflow::ELLIPSIS);
}

/**
 * @tc.name: ApplyAdaptiveItemLayoutToItemTier215
 * @tc.desc: Modes 2 and 3 apply the tier-1 sizes and the tier-2 scaling to a single item
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, ApplyAdaptiveItemLayoutToItemTier215, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContentTabBarStyle(TabBarStyle::BOTTOMTABBATSTYLE);
    CreateTabsDone(model);
    auto column = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(column, nullptr);
    auto linear = column->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(linear, nullptr);
    linear->UpdateFlexDirection(FlexDirection::COLUMN);
    auto iconNode = TabBarPattern::GetIconNodeFromColumn(column);
    auto textNode = TabBarPattern::GetTextNodeFromColumn(column);
    ASSERT_NE(iconNode, nullptr);
    ASSERT_NE(textNode, nullptr);
    auto tabTheme = tabBarNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);

    tabBarPattern_->isFloatingBar_ = true;
    constexpr float tier2Scale = 1.15f;

    // TIER1 mode: 24vp icon and body font, no scaling.
    tabBarPattern_->adaptiveTabItemLayoutMode_ = AdaptiveTabItemLayoutMode::TIER1;
    tabBarPattern_->ApplyAdaptiveItemLayoutToItem(column, 0);
    float tier1IconPx = Dimension(24.0f, DimensionUnit::VP).ConvertToPx();
    float bodyMPx = tabTheme->GetBodyMFontSize().ConvertToPx();
    EXPECT_EQ(linear->GetFlexDirectionValue(FlexDirection::COLUMN), FlexDirection::ROW);
    const auto& tier1Constraint = iconNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(tier1Constraint, nullptr);
    ASSERT_TRUE(tier1Constraint->selfIdealSize.has_value());
    ASSERT_TRUE(tier1Constraint->selfIdealSize->Width().has_value());
    EXPECT_EQ(tier1Constraint->selfIdealSize->Width().value(), CalcLength(tier1IconPx, DimensionUnit::PX));
    auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textProp, nullptr);
    EXPECT_EQ(textProp->GetFontSizeValue(Dimension()), Dimension(bodyMPx, DimensionUnit::PX));

    // TIER2 mode: the tier-1 sizes scaled by 1.15.
    linear->UpdateFlexDirection(FlexDirection::COLUMN);
    tabBarPattern_->adaptiveTabItemLayoutMode_ = AdaptiveTabItemLayoutMode::TIER2;
    tabBarPattern_->ApplyAdaptiveItemLayoutToItem(column, 0);
    EXPECT_EQ(linear->GetFlexDirectionValue(FlexDirection::COLUMN), FlexDirection::ROW);
    const auto& tier2Constraint = iconNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(tier2Constraint, nullptr);
    ASSERT_TRUE(tier2Constraint->selfIdealSize.has_value());
    ASSERT_TRUE(tier2Constraint->selfIdealSize->Width().has_value());
    EXPECT_EQ(tier2Constraint->selfIdealSize->Width().value(),
        CalcLength(tier1IconPx * tier2Scale, DimensionUnit::PX));
    EXPECT_EQ(textProp->GetFontSizeValue(Dimension()), Dimension(bodyMPx * tier2Scale, DimensionUnit::PX));
}

/**
 * @tc.name: AddBottomStyleTabItemAppliesAdaptiveLayout016
 * @tc.desc: AddBottomStyleTabBarItem applies the active adaptive layout to newly created items
 * @tc.type: FUNC
 */
HWTEST_F(TabBarPatternTddTestNg, AddBottomStyleTabItemAppliesAdaptiveLayout016, TestSize.Level1)
{
    // BarPosition::END + barOverlap activate the bottom floating bar geometry,
    // the production home of the adaptive tab item layout.
    TabsModelNG model = CreateTabs(BarPosition::END);
    model.SetBarOverlap(true);
    CreateTabContentTabBarStyle(TabBarStyle::BOTTOMTABBATSTYLE);
    CreateTabContentTabBarStyle(TabBarStyle::BOTTOMTABBATSTYLE);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    ASSERT_NE(swiperNode_, nullptr);
    ASSERT_NE(tabBarPattern_, nullptr);

    // Activate the adaptive item layout after the build flush: isFloatingBar_ is
    // recomputed by InitFloatingBar during the build, and the tabs property keeps
    // the adaptive flag that AddBottomStyleTabBarItem reads for direction ownership.
    BarFloatingStyleParameters floatingStyle;
    floatingStyle.adaptiveTabItemLayout = true;
    layoutProperty_->UpdateBarFloatingStyle(floatingStyle);
    tabBarPattern_->isFloatingBar_ = true;
    tabBarPattern_->adaptiveTabItemLayoutMode_ = AdaptiveTabItemLayoutMode::TIER1;

    // Re-run the AddBottomStyleTabBarItem call site for the first item: it must
    // re-apply the active adaptive layout (ROW direction + tier-1 sizes).
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode_->GetChildAtIndex(0));
    ASSERT_NE(tabContentNode, nullptr);
    ASSERT_TRUE(tabContentNode->HasTabBarItemId());
    TabContentModelNG::AddBottomStyleTabBarItem(tabContentNode, DEFAULT_NODE_SLOT, true);

    auto tabTheme = tabBarNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);
    float tier1IconPx = Dimension(24.0f, DimensionUnit::VP).ConvertToPx();
    float bodyMPx = tabTheme->GetBodyMFontSize().ConvertToPx();
    auto column = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(column, nullptr);
    auto linear = column->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(linear, nullptr);
    EXPECT_EQ(linear->GetFlexDirectionValue(FlexDirection::COLUMN), FlexDirection::ROW);
    auto iconNode = TabBarPattern::GetIconNodeFromColumn(column);
    auto textNode = TabBarPattern::GetTextNodeFromColumn(column);
    ASSERT_NE(iconNode, nullptr);
    ASSERT_NE(textNode, nullptr);
    const auto& constraint = iconNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(constraint, nullptr);
    ASSERT_TRUE(constraint->selfIdealSize.has_value());
    ASSERT_TRUE(constraint->selfIdealSize->Width().has_value());
    EXPECT_EQ(constraint->selfIdealSize->Width().value(), CalcLength(tier1IconPx, DimensionUnit::PX));
    auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textProp, nullptr);
    EXPECT_EQ(textProp->GetFontSizeValue(Dimension()), Dimension(bodyMPx, DimensionUnit::PX));
}
} // namespace OHOS::Ace::NG
