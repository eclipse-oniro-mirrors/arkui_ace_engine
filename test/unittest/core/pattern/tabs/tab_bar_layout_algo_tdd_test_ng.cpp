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

#include "tabs_test_ng.h"

#include "core/components_ng/pattern/badge/badge_pattern.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/tabs/tab_bar_layout_algorithm.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/text/text_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
// LayoutWrapperNode::Measure would run the host pattern's layout algorithm; the stub
// fixes the measured frame size instead so item widths are deterministic.
class StubItemWrapper : public LayoutWrapperNode {
    DECLARE_ACE_TYPE(StubItemWrapper, LayoutWrapperNode);
public:
    using LayoutWrapperNode::LayoutWrapperNode;
    float stubWidth_ = 100.0f;
    float stubHeight_ = 48.0f;
    void Measure(const std::optional<LayoutConstraintF>& parentConstraint) override
    {
        float width = stubWidth_;
        if (parentConstraint.has_value() && parentConstraint->selfIdealSize.Width().has_value()) {
            width = parentConstraint->selfIdealSize.Width().value();
        }
        GetGeometryNode()->SetFrameSize(SizeF(width, stubHeight_));
    }
};

class TestTabBarWrapper : public LayoutWrapperNode {
    DECLARE_ACE_TYPE(TestTabBarWrapper, LayoutWrapperNode);
public:
    using LayoutWrapperNode::LayoutWrapperNode;
};

RefPtr<FrameNode> MakeIconNode(bool symbol)
{
    if (symbol) {
        return FrameNode::CreateFrameNode(
            V2::SYMBOL_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    }
    return FrameNode::CreateFrameNode(
        V2::IMAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ImagePattern>());
}

RefPtr<FrameNode> MakeTextNode()
{
    return FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
}

// Column shaped like a tab bar item: [icon?, text?] directly or wrapped in a badge.
RefPtr<FrameNode> MakeItemColumn(bool withIcon, bool symbolIcon, bool withText, bool withBadge)
{
    auto column = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(false));
    if (withBadge) {
        auto badge = FrameNode::CreateFrameNode(
            V2::BADGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<BadgePattern>());
        badge->MountToParent(column);
        auto content = FrameNode::CreateFrameNode(
            V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<LinearLayoutPattern>(false));
        content->MountToParent(badge);
        if (withIcon) {
            MakeIconNode(symbolIcon)->MountToParent(content);
        }
        if (withText) {
            MakeTextNode()->MountToParent(content);
        }
        return column;
    }
    if (withIcon) {
        MakeIconNode(symbolIcon)->MountToParent(column);
    }
    if (withText) {
        MakeTextNode()->MountToParent(column);
    }
    return column;
}

// A tab bar node mounted under the fixture tabs node, wrapped with stub item wrappers.
// Three extra dummy wrappers stand in for the two masks and the image indicator.
struct BarAlgoCtx {
    RefPtr<FrameNode> tabBarNode;
    RefPtr<TabBarPattern> pattern;
    RefPtr<TabBarLayoutAlgorithm> algo;
    std::unique_ptr<TestTabBarWrapper> root;
    std::vector<RefPtr<StubItemWrapper>> items;
    std::vector<RefPtr<StubItemWrapper>> dummies;
    RefPtr<TabBarLayoutProperty> prop;

    void Build(const RefPtr<UINode>& parent, const std::vector<float>& widths, float itemHeight = 48.0f)
    {
        pattern = AceType::MakeRefPtr<TabBarPattern>();
        tabBarNode = FrameNode::CreateFrameNode(
            V2::TAB_BAR_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
        tabBarNode->MountToParent(parent);
        algo = AceType::MakeRefPtr<TabBarLayoutAlgorithm>();
        root = std::make_unique<TestTabBarWrapper>(
            tabBarNode, AceType::MakeRefPtr<GeometryNode>(), tabBarNode->GetLayoutProperty());
        root->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(algo));
        prop = AceType::DynamicCast<TabBarLayoutProperty>(tabBarNode->GetLayoutProperty());
        ASSERT_NE(prop, nullptr);
        for (auto width : widths) {
            auto column = MakeItemColumn(true, false, true, false);
            column->MountToParent(tabBarNode);
            auto item = AceType::MakeRefPtr<StubItemWrapper>(
                column, AceType::MakeRefPtr<GeometryNode>(), column->GetLayoutProperty());
            item->stubWidth_ = width;
            item->stubHeight_ = itemHeight;
            root->AppendChild(item);
            items.emplace_back(item);
        }
        for (int32_t i = 0; i < MASK_COUNT + IMAGE_INDICATOR_COUNT; ++i) {
            auto dummy = AceType::MakeRefPtr<StubItemWrapper>(
                nullptr, AceType::MakeRefPtr<GeometryNode>(), AceType::MakeRefPtr<TabBarLayoutProperty>());
            root->AppendChild(dummy);
            dummies.emplace_back(dummy);
        }
    }

    void SetConstraint(std::optional<float> width, std::optional<float> height, float parentWidth = 400.0f)
    {
        LayoutConstraintF constraint;
        if (width.has_value()) {
            constraint.selfIdealSize.SetWidth(width.value());
        }
        if (height.has_value()) {
            constraint.selfIdealSize.SetHeight(height.value());
        }
        constraint.maxSize.SetSizeT(SizeF(1000.0f, 1000.0f));
        constraint.percentReference.SetSizeT(SizeF(400.0f, 400.0f));
        constraint.parentIdealSize.SetSize(SizeF(parentWidth, 400.0f));
        prop->UpdateLayoutConstraint(constraint);
        prop->UpdateContentConstraint();
    }
};
} // namespace

class TabBarLayoutAlgoTddTestNg : public TabsTestNg {
public:
    void SetUp() override {}
    void TearDown() override {}
};

// ===================== ShrinkAdaptiveItemPadding =====================

/**
 * @tc.name: ShrinkAdaptiveItemPaddingArms001
 * @tc.desc: Adaptive padding shrink handles image, symbol, text-only and icon-less columns
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, ShrinkAdaptiveItemPaddingArms001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabBarLayoutAlgorithm>();
    const float marginPx = 8.0f;

    // Image icon + text: the icon keeps the shrunk margin, the text keeps the outer margin.
    auto imageColumn = MakeItemColumn(true, false, true, false);
    algo->ShrinkAdaptiveItemPadding(imageColumn, marginPx);
    auto imageIconProp = AceType::DynamicCast<FrameNode>(imageColumn->GetChildren().front())
                             ->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(imageIconProp, nullptr);
    ASSERT_NE(imageIconProp->GetMarginProperty(), nullptr);
    ASSERT_TRUE(imageIconProp->GetMarginProperty()->left.has_value());
    EXPECT_FLOAT_EQ(imageIconProp->GetMarginProperty()->left.value().GetDimension().ConvertToPx(), marginPx);
    auto textProp = AceType::DynamicCast<FrameNode>(imageColumn->GetChildren().back())
                        ->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textProp->GetMarginProperty(), nullptr);
    ASSERT_TRUE(textProp->GetMarginProperty()->right.has_value());
    EXPECT_FLOAT_EQ(textProp->GetMarginProperty()->right.value().GetDimension().ConvertToPx(), marginPx);

    // Symbol icon + text: the symbol text layout property receives the icon margin.
    auto symbolColumn = MakeItemColumn(true, true, true, false);
    algo->ShrinkAdaptiveItemPadding(symbolColumn, marginPx);
    auto symbolProp = AceType::DynamicCast<FrameNode>(symbolColumn->GetChildren().front())
                          ->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(symbolProp, nullptr);
    ASSERT_NE(symbolProp->GetMarginProperty(), nullptr);
    ASSERT_TRUE(symbolProp->GetMarginProperty()->left.has_value());
    EXPECT_FLOAT_EQ(symbolProp->GetMarginProperty()->left.value().GetDimension().ConvertToPx(), marginPx);

    // Text only: the first child doubles as the icon, so the text keeps the outer margin.
    auto textOnlyColumn = MakeItemColumn(false, false, true, false);
    algo->ShrinkAdaptiveItemPadding(textOnlyColumn, marginPx);
    auto onlyTextProp = AceType::DynamicCast<FrameNode>(textOnlyColumn->GetChildren().front())
                            ->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(onlyTextProp->GetMarginProperty(), nullptr);
    ASSERT_TRUE(onlyTextProp->GetMarginProperty()->right.has_value());
    EXPECT_FLOAT_EQ(onlyTextProp->GetMarginProperty()->right.value().GetDimension().ConvertToPx(), marginPx);

    // Icon only: no text node, no text margin is touched.
    auto iconOnlyColumn = MakeItemColumn(true, false, false, false);
    algo->ShrinkAdaptiveItemPadding(iconOnlyColumn, marginPx);
    auto iconOnlyProp = AceType::DynamicCast<FrameNode>(iconOnlyColumn->GetChildren().front())
                            ->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(iconOnlyProp->GetMarginProperty(), nullptr);

    // Empty column: nothing happens.
    auto emptyColumn = MakeItemColumn(false, false, false, false);
    algo->ShrinkAdaptiveItemPadding(emptyColumn, marginPx);
    EXPECT_TRUE(emptyColumn->GetChildren().empty());
}

// ===================== SyncBadgeContentChildLayout =====================

/**
 * @tc.name: SyncBadgeContentChildLayoutArms002
 * @tc.desc: Badge content child layout sync handles vertical, horizontal and guard arms
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, SyncBadgeContentChildLayoutArms002, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto algo = AceType::MakeRefPtr<TabBarLayoutAlgorithm>();
    auto tabTheme = frameNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);
    BottomTabBarStyle bottomStyle;
    bottomStyle.verticalAlign = FlexAlign::CENTER;

    // Vertical badge column: the content child is switched to a vertical layout.
    auto verticalColumn = MakeItemColumn(true, false, true, true);
    algo->SyncBadgeContentChildLayout(verticalColumn, true, tabTheme, bottomStyle);
    auto badge = AceType::DynamicCast<FrameNode>(verticalColumn->GetChildren().front());
    auto contentChild = AceType::DynamicCast<FrameNode>(badge->GetChildren().front());
    auto verticalLayout = contentChild->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(verticalLayout, nullptr);
    EXPECT_EQ(verticalLayout->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::COLUMN);
    EXPECT_TRUE(verticalLayout->IsVertical());
    auto badgeLayout = badge->GetLayoutProperty<BadgeLayoutProperty>();
    ASSERT_NE(badgeLayout, nullptr);
    EXPECT_EQ(badgeLayout->GetLayoutDirection(), TextDirection::LTR);

    // Horizontal badge column: the content child is switched to a row layout.
    auto horizontalColumn = MakeItemColumn(true, false, true, true);
    algo->SyncBadgeContentChildLayout(horizontalColumn, false, tabTheme, bottomStyle);
    badge = AceType::DynamicCast<FrameNode>(horizontalColumn->GetChildren().front());
    contentChild = AceType::DynamicCast<FrameNode>(badge->GetChildren().front());
    auto horizontalLayout = contentChild->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(horizontalLayout, nullptr);
    EXPECT_EQ(horizontalLayout->GetFlexDirectionValue(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_FALSE(horizontalLayout->IsVertical());

    // RTL direction is synced to the badge node.
    algo->isRTL_ = true;
    auto rtlColumn = MakeItemColumn(true, false, true, true);
    algo->SyncBadgeContentChildLayout(rtlColumn, false, tabTheme, bottomStyle);
    badge = AceType::DynamicCast<FrameNode>(rtlColumn->GetChildren().front());
    EXPECT_EQ(badge->GetLayoutProperty<BadgeLayoutProperty>()->GetLayoutDirection(), TextDirection::RTL);
    algo->isRTL_ = false;

    // Guard arms: empty column, non badge first child, badge without children.
    auto emptyColumn = MakeItemColumn(false, false, false, false);
    algo->SyncBadgeContentChildLayout(emptyColumn, true, tabTheme, bottomStyle);
    auto plainColumn = MakeItemColumn(true, false, true, false);
    algo->SyncBadgeContentChildLayout(plainColumn, true, tabTheme, bottomStyle);
    auto bareBadgeColumn = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(false));
    auto bareBadge = FrameNode::CreateFrameNode(
        V2::BADGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<BadgePattern>());
    bareBadge->MountToParent(bareBadgeColumn);
    algo->SyncBadgeContentChildLayout(bareBadgeColumn, true, tabTheme, bottomStyle);
    EXPECT_TRUE(bareBadge->GetChildren().empty());
}

// ===================== Reset margins / marquee overflow =====================

/**
 * @tc.name: ResetBottomTabItemMarginArms003
 * @tc.desc: Margin and marquee resets cover the symbol, image and missing node arms
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, ResetBottomTabItemMarginArms003, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabBarLayoutAlgorithm>();

    // Image icon + text: both margins are reset.
    auto imageColumn = MakeItemColumn(true, false, true, false);
    algo->ResetBottomTabItemMargin(imageColumn);
    auto textProp = AceType::DynamicCast<FrameNode>(imageColumn->GetChildren().back())
                        ->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textProp->GetMarginProperty(), nullptr);
    ASSERT_TRUE(textProp->GetMarginProperty()->left.has_value());
    EXPECT_FLOAT_EQ(textProp->GetMarginProperty()->left.value().GetDimension().ConvertToPx(), 0.0f);

    // Symbol icon: the symbol text layout property margin is reset.
    auto symbolColumn = MakeItemColumn(true, true, true, false);
    algo->ResetIconMargin(AceType::DynamicCast<FrameNode>(symbolColumn->GetChildren().front()));
    auto symbolProp = AceType::DynamicCast<FrameNode>(symbolColumn->GetChildren().front())
                          ->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(symbolProp->GetMarginProperty(), nullptr);
    ASSERT_TRUE(symbolProp->GetMarginProperty()->left.has_value());
    EXPECT_FLOAT_EQ(symbolProp->GetMarginProperty()->left.value().GetDimension().ConvertToPx(), 0.0f);

    // Column without text: only the icon margin is reset.
    auto iconOnlyColumn = MakeItemColumn(true, false, false, false);
    algo->ResetBottomTabItemMargin(iconOnlyColumn);
    EXPECT_EQ(iconOnlyColumn->GetChildren().size(), 1u);

    // Marquee overflow is reset only when the text currently overflows with MARQUEE.
    auto marqueeColumn = MakeItemColumn(false, false, true, false);
    auto marqueeText = AceType::DynamicCast<FrameNode>(marqueeColumn->GetChildren().front());
    marqueeText->GetLayoutProperty<TextLayoutProperty>()->UpdateTextOverflow(TextOverflow::MARQUEE);
    algo->ResetScrollableMarqueeOverflow(marqueeColumn);
    EXPECT_EQ(marqueeText->GetLayoutProperty<TextLayoutProperty>()->GetTextOverflowValue(TextOverflow::NONE),
        TextOverflow::NONE);

    auto plainTextColumn = MakeItemColumn(false, false, true, false);
    auto plainText = AceType::DynamicCast<FrameNode>(plainTextColumn->GetChildren().front());
    algo->ResetScrollableMarqueeOverflow(plainTextColumn);
    EXPECT_FALSE(plainText->GetLayoutProperty<TextLayoutProperty>()->GetTextOverflow().has_value());

    // A column without any text node is a no-op.
    auto noTextColumn = MakeItemColumn(true, false, false, false);
    algo->ResetScrollableMarqueeOverflow(noTextColumn);
    EXPECT_EQ(noTextColumn->GetChildren().size(), 1u);
}

// ===================== Aging helpers =====================

/**
 * @tc.name: NeedAdaptForAgingFontScale004
 * @tc.desc: The aging helpers react to the pipeline font scale
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, NeedAdaptForAgingFontScale004, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    auto pipeline = frameNode_->GetContext();
    ASSERT_NE(pipeline, nullptr);
    auto algo = AceType::MakeRefPtr<TabBarLayoutAlgorithm>();
    algo->SetTabBarStyle(TabBarStyle::SUBTABBATSTYLE);

    pipeline->fontScale_ = 0.5f;
    EXPECT_FALSE(algo->NeedAdaptForAging(frameNode_));
    pipeline->fontScale_ = MAX_FONT_SIZE_SCALE;
    EXPECT_TRUE(algo->NeedAdaptForAging(frameNode_));
    pipeline->fontScale_ = 1.0f;

    // The sub tab adaptive height / no-min-height limits also react to the big font scale.
    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 100.0f, 100.0f });
    ctx.SetConstraint(400.0f, std::nullopt);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    ctx.algo->SetTabBarStyle(TabBarStyle::SUBTABBATSTYLE);
    ctx.algo->Measure(ctx.root.get());
    pipeline->fontScale_ = MAX_FONT_SIZE_SCALE;
    EXPECT_TRUE(ctx.algo->GetBarAdaptiveHeight(ctx.root.get()));
    EXPECT_TRUE(ctx.algo->GetNoMinHeightLimit(ctx.root.get()));
    pipeline->fontScale_ = 1.0f;
    EXPECT_FALSE(ctx.algo->GetBarAdaptiveHeight(ctx.root.get()));
    EXPECT_FALSE(ctx.algo->GetNoMinHeightLimit(ctx.root.get()));
}

// ===================== Adaptive natural width =====================

/**
 * @tc.name: AdaptiveNaturalWidthFits005
 * @tc.desc: Adaptive items narrower than maxWidth collapse the bar to their natural width
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, AdaptiveNaturalWidthFits005, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    frameNode_->GetGeometryNode()->SetFrameSize(SizeF(400.0f, 400.0f));
    BarFloatingStyleParameters style;
    style.adaptiveTabItemLayout = true;
    style.maxWidth = Dimension(2000.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);

    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 300.0f, 300.0f, 300.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.algo->SetIsFloatingBar(true);
    ctx.algo->Measure(ctx.root.get());
    EXPECT_FLOAT_EQ(ctx.root->GetGeometryNode()->GetFrameSize().Width(), 900.0f);
    EXPECT_EQ(ctx.algo->visibleItemPosition_.size(), 3u);
    EXPECT_FLOAT_EQ(ctx.algo->visibleItemPosition_[0].startPos, 0.0f);
    EXPECT_FLOAT_EQ(ctx.algo->visibleItemPosition_[2].endPos, 900.0f);

    // Tier-2 scale: a wide tabs frame (>=1140vp, height/width <= 0.8) boosts maxWidth by 1.15.
    frameNode_->GetGeometryNode()->SetFrameSize(SizeF(1200.0f, 800.0f));
    BarAlgoCtx wideCtx;
    wideCtx.Build(frameNode_, { 300.0f, 300.0f, 300.0f });
    wideCtx.SetConstraint(1200.0f, 56.0f);
    wideCtx.prop->UpdateAxis(Axis::HORIZONTAL);
    wideCtx.algo->SetIsFloatingBar(true);
    wideCtx.algo->Measure(wideCtx.root.get());
    EXPECT_FLOAT_EQ(wideCtx.root->GetGeometryNode()->GetFrameSize().Width(), 900.0f);
}

/**
 * @tc.name: AdaptiveNaturalWidthEvenSplit006
 * @tc.desc: More than five overflowing adaptive items share the bar width evenly
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, AdaptiveNaturalWidthEvenSplit006, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    frameNode_->GetGeometryNode()->SetFrameSize(SizeF(400.0f, 400.0f));
    BarFloatingStyleParameters style;
    style.adaptiveTabItemLayout = true;
    style.maxWidth = Dimension(500.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);

    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 300.0f, 300.0f, 300.0f, 300.0f, 300.0f, 300.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.algo->SetIsFloatingBar(true);
    ctx.algo->Measure(ctx.root.get());
    // Phase 1 and 2 overflow, six items are split evenly into maxWidth.
    EXPECT_FLOAT_EQ(ctx.root->GetGeometryNode()->GetFrameSize().Width(), 500.0f);
    EXPECT_EQ(ctx.algo->visibleItemLength_.size(), 6u);
    for (const auto& [index, length] : ctx.algo->visibleItemLength_) {
        EXPECT_FLOAT_EQ(length, 500.0f / 6.0f);
    }
    EXPECT_FLOAT_EQ(ctx.algo->visibleItemPosition_.rbegin()->second.endPos, 500.0f);

    // A symbol icon column takes the symbol branch of the padding shrink.
    auto symbolColumn = MakeItemColumn(true, true, true, false);
    symbolColumn->MountToParent(ctx.tabBarNode);
    ctx.algo->ShrinkAdaptiveItemPadding(symbolColumn, 8.0f);
    auto symbolProp = AceType::DynamicCast<FrameNode>(symbolColumn->GetChildren().front())
                          ->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(symbolProp, nullptr);
    EXPECT_NE(symbolProp->GetMarginProperty(), nullptr);
}

/**
 * @tc.name: AdaptiveNaturalWidthTruncate007
 * @tc.desc: Fewer than six overflowing adaptive items truncate the longest labels
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, AdaptiveNaturalWidthTruncate007, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    frameNode_->GetGeometryNode()->SetFrameSize(SizeF(400.0f, 400.0f));
    BarFloatingStyleParameters style;
    style.adaptiveTabItemLayout = true;
    style.maxWidth = Dimension(500.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);

    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 300.0f, 300.0f, 100.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.algo->SetIsFloatingBar(true);
    ctx.algo->Measure(ctx.root.get());
    EXPECT_FLOAT_EQ(ctx.root->GetGeometryNode()->GetFrameSize().Width(), 500.0f);
    // The two long items are clipped to the shared target width, the short one is untouched.
    EXPECT_FLOAT_EQ(ctx.algo->visibleItemLength_[0], 200.0f);
    EXPECT_FLOAT_EQ(ctx.algo->visibleItemLength_[1], 200.0f);
    EXPECT_FLOAT_EQ(ctx.algo->visibleItemLength_[2], 100.0f);
    // The text of every item gained an ellipsis overflow.
    for (const auto& item : ctx.items) {
        auto textNode = AceType::DynamicCast<FrameNode>(item->GetHostNode()->GetChildren().back());
        ASSERT_NE(textNode, nullptr);
        EXPECT_EQ(textNode->GetLayoutProperty<TextLayoutProperty>()->GetTextOverflowValue(TextOverflow::NONE),
            TextOverflow::ELLIPSIS);
        EXPECT_EQ(textNode->GetLayoutProperty<TextLayoutProperty>()->GetMaxLinesValue(0), 1);
    }
}

// ===================== Scrollable mode =====================

/**
 * @tc.name: ScrollableSpaceBetween008
 * @tc.desc: SPACE_BETWEEN_OR_CENTER keeps the natural item widths and centers the content
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, ScrollableSpaceBetween008, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 100.0f, 100.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    ScrollableBarModeOptions options;
    options.margin = 0.0_vp;
    options.nonScrollableLayoutStyle = LayoutStyle::SPACE_BETWEEN_OR_CENTER;
    ctx.prop->UpdateScrollableBarModeOptions(options);
    ctx.algo->Measure(ctx.root.get());
    EXPECT_TRUE(ctx.algo->useItemWidth_);
    // The content is centered: first item starts at (400 - 200) / 2.
    EXPECT_FLOAT_EQ(ctx.algo->visibleItemPosition_[0].startPos, 100.0f);
    EXPECT_FLOAT_EQ(ctx.algo->visibleItemPosition_[1].endPos, 300.0f);
}

/**
 * @tc.name: ScrollableOverflowKeepsNatural009
 * @tc.desc: Overflowing scrollable items disable the item width usage
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, ScrollableOverflowKeepsNatural009, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 300.0f, 300.0f, 300.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    ctx.algo->Measure(ctx.root.get());
    EXPECT_FALSE(ctx.algo->useItemWidth_);
    // Only the first two items are laid out from offset 0.
    EXPECT_EQ(ctx.algo->visibleItemPosition_.size(), 2u);
    EXPECT_FLOAT_EQ(ctx.algo->visibleItemPosition_[1].endPos, 600.0f);
}

/**
 * @tc.name: ScrollTargetIndexArms010
 * @tc.desc: A target index recenters the measured items around the target
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, ScrollTargetIndexArms010, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 100.0f, 100.0f, 100.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    ctx.algo->SetTargetIndex(1);
    ctx.algo->Measure(ctx.root.get());
    // All three items fit, the target is centered: 50..150..250..350.
    EXPECT_EQ(ctx.algo->visibleItemPosition_.size(), 3u);
    EXPECT_FLOAT_EQ(ctx.algo->visibleItemPosition_[1].startPos, 150.0f);

    // The target extends the forward loop: even overflowing items are measured.
    BarAlgoCtx wideCtx;
    wideCtx.Build(frameNode_, { 300.0f, 300.0f, 300.0f });
    wideCtx.SetConstraint(400.0f, 56.0f);
    wideCtx.prop->UpdateAxis(Axis::HORIZONTAL);
    wideCtx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    wideCtx.algo->SetTargetIndex(2);
    wideCtx.algo->Measure(wideCtx.root.get());
    EXPECT_EQ(wideCtx.algo->visibleItemLength_.count(2), 1u);
    EXPECT_FLOAT_EQ(wideCtx.algo->visibleItemLength_[2], 300.0f);

    // Target on an invisible item falls back to the plain offset layout: the item is skipped.
    BarAlgoCtx invisibleCtx;
    invisibleCtx.Build(frameNode_, { 100.0f, 100.0f, 100.0f });
    invisibleCtx.SetConstraint(400.0f, 56.0f);
    invisibleCtx.prop->UpdateAxis(Axis::HORIZONTAL);
    invisibleCtx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    auto invisibleColumn = invisibleCtx.items[2]->GetHostNode();
    invisibleColumn->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    invisibleCtx.algo->SetTargetIndex(2);
    invisibleCtx.algo->Measure(invisibleCtx.root.get());
    EXPECT_EQ(invisibleCtx.algo->visibleItemPosition_.size(), 2u);
    EXPECT_EQ(invisibleCtx.algo->visibleItemLength_.count(2), 0u);
}

/**
 * @tc.name: ScrollJumpIndexArms011
 * @tc.desc: An out of range jump index is clamped and the jumped item is centered
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, ScrollJumpIndexArms011, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 100.0f, 100.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    ctx.algo->SetJumpIndex(5); // >= child count: reset to 0 and measured.
    ctx.algo->Measure(ctx.root.get());
    EXPECT_EQ(ctx.algo->visibleItemPosition_.size(), 2u);
    // The jumped item stays inside the content with its neighbour behind it.
    EXPECT_GE(ctx.algo->visibleItemPosition_[0].startPos, 0.0f);
    EXPECT_LE(ctx.algo->visibleItemPosition_[1].endPos, 400.0f);
    EXPECT_GT(ctx.algo->visibleItemPosition_[1].startPos, ctx.algo->visibleItemPosition_[0].startPos);
}

/**
 * @tc.name: ScrollFocusIndexArms012
 * @tc.desc: Focus index paths recentre the first item and extend past the last item
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, ScrollFocusIndexArms012, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();

    // Fresh measure with a focus index returns before any position is filled.
    BarAlgoCtx freshCtx;
    freshCtx.Build(frameNode_, { 100.0f, 100.0f });
    freshCtx.SetConstraint(400.0f, 56.0f);
    freshCtx.prop->UpdateAxis(Axis::HORIZONTAL);
    freshCtx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    freshCtx.algo->SetFocusIndex(0);
    freshCtx.algo->Measure(freshCtx.root.get());
    EXPECT_TRUE(freshCtx.algo->visibleItemPosition_.empty());

    // Without a focus index the positions are filled, then the focused first item re-anchors them.
    freshCtx.algo->focusIndex_ = std::nullopt;
    freshCtx.algo->Measure(freshCtx.root.get());
    EXPECT_EQ(freshCtx.algo->visibleItemPosition_.size(), 2u);
    freshCtx.algo->SetFocusIndex(0);
    freshCtx.algo->Measure(freshCtx.root.get());
    EXPECT_EQ(freshCtx.algo->visibleItemPosition_.count(0), 1u);

    // Wide items: only the first two are measured, the focus on the last item extends forward.
    BarAlgoCtx wideCtx;
    wideCtx.Build(frameNode_, { 200.0f, 200.0f, 200.0f, 200.0f });
    wideCtx.SetConstraint(400.0f, 56.0f);
    wideCtx.prop->UpdateAxis(Axis::HORIZONTAL);
    wideCtx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    wideCtx.algo->Measure(wideCtx.root.get());
    // The third wide item overflows: only the first two are kept.
    EXPECT_EQ(wideCtx.algo->visibleItemPosition_.size(), 2u);
    wideCtx.algo->SetFocusIndex(3);
    wideCtx.algo->Measure(wideCtx.root.get());
    // The previously unmeasured last item is appended at the end of the content.
    EXPECT_EQ(wideCtx.algo->visibleItemPosition_.count(3), 1u);
    EXPECT_FLOAT_EQ(wideCtx.algo->visibleItemPosition_[3].startPos, 200.0f);
}

/**
 * @tc.name: ScrollDeltaBackwardErase013
 * @tc.desc: A shrunk item scrolled below the viewport is dropped from the visible map
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, ScrollDeltaBackwardErase013, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 300.0f, 300.0f, 300.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    ctx.algo->Measure(ctx.root.get());
    EXPECT_EQ(ctx.algo->visibleItemPosition_.size(), 2u);

    // Shrink the second item and scroll backwards: it lands below the content end and is erased.
    ctx.items[1]->stubWidth_ = 100.0f;
    ctx.algo->SetCurrentDelta(-50.0f);
    ctx.algo->Measure(ctx.root.get());
    EXPECT_EQ(ctx.algo->visibleItemPosition_.count(1), 0u);
    EXPECT_EQ(ctx.algo->visibleItemLength_.count(1), 0u);
    EXPECT_EQ(ctx.algo->visibleItemPosition_.count(0), 1u);

    // Over-scroll keeps the position map untouched by the adjust step.
    ctx.algo->SetCanOverScroll(true);
    ctx.algo->SetCurrentDelta(0.0f);
    ctx.algo->Measure(ctx.root.get());
    EXPECT_FALSE(ctx.algo->visibleItemPosition_.empty());
}

// ===================== Fixed mode: layout mode / symmetric extensible =====================

/**
 * @tc.name: VerticalNarrowBarApplyLayoutMode014
 * @tc.desc: A vertical bar narrower than the parent applies the auto layout mode
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, VerticalNarrowBarApplyLayoutMode014, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 100.0f, 100.0f, 100.0f });
    ctx.SetConstraint(100.0f, 400.0f);
    ctx.prop->UpdateAxis(Axis::VERTICAL);
    ctx.prop->UpdateTabBarMode(TabBarMode::FIXED);
    for (uint32_t i = 0; i < 3; ++i) {
        ctx.pattern->SetTabBarStyle(TabBarStyle::BOTTOMTABBATSTYLE, i);
        BottomTabBarStyle bottomStyle;
        bottomStyle.layoutMode = LayoutMode::AUTO;
        bottomStyle.verticalAlign = FlexAlign::CENTER;
        ctx.pattern->SetBottomTabBarStyle(bottomStyle, i);
    }
    ctx.algo->Measure(ctx.root.get());
    for (const auto& item : ctx.items) {
        auto layout = item->GetHostNode()->GetLayoutProperty<LinearLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        // The width is above the horizontal minimum: the row layout is applied.
        EXPECT_EQ(layout->GetFlexDirectionValue(FlexDirection::COLUMN), FlexDirection::ROW);
        auto textNode = AceType::DynamicCast<FrameNode>(item->GetHostNode()->GetChildren().back());
        ASSERT_NE(textNode, nullptr);
        EXPECT_EQ(textNode->GetLayoutProperty<TextLayoutProperty>()->GetTextAlignValue(TextAlign::LEFT),
            TextAlign::LEFT);
    }

    // The direct call with a tiny width applies the vertical layout.
    BarAlgoCtx verticalCtx;
    verticalCtx.Build(frameNode_, { 100.0f, 100.0f });
    verticalCtx.SetConstraint(100.0f, 400.0f);
    verticalCtx.prop->UpdateAxis(Axis::VERTICAL);
    for (uint32_t i = 0; i < 2; ++i) {
        verticalCtx.pattern->SetTabBarStyle(TabBarStyle::BOTTOMTABBATSTYLE, i);
        BottomTabBarStyle bottomStyle;
        bottomStyle.layoutMode = LayoutMode::AUTO;
        bottomStyle.verticalAlign = FlexAlign::CENTER;
        verticalCtx.pattern->SetBottomTabBarStyle(bottomStyle, i);
    }
    verticalCtx.algo->Measure(verticalCtx.root.get());
    verticalCtx.algo->ApplyLayoutMode(verticalCtx.root.get(), 0.0f);
    for (const auto& item : verticalCtx.items) {
        auto layout = item->GetHostNode()->GetLayoutProperty<LinearLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_EQ(layout->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::COLUMN);
        EXPECT_TRUE(layout->IsVertical());
    }
}

/**
 * @tc.name: SymmetricExtensibleItems015
 * @tc.desc: Symmetric extensible bottom items share the bar width and update margins
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, SymmetricExtensibleItems015, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 100.0f, 100.0f, 100.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.prop->UpdateTabBarMode(TabBarMode::FIXED);
    for (uint32_t i = 0; i < 3; ++i) {
        ctx.pattern->SetTabBarStyle(TabBarStyle::BOTTOMTABBATSTYLE, i);
        BottomTabBarStyle bottomStyle;
        bottomStyle.layoutMode = LayoutMode::AUTO;
        bottomStyle.symmetricExtensible = true;
        ctx.pattern->SetBottomTabBarStyle(bottomStyle, i);
    }
    ctx.algo->Measure(ctx.root.get());
    // The symmetric items are all stretched to the full bar width.
    for (const auto& [index, length] : ctx.algo->visibleItemLength_) {
        EXPECT_FLOAT_EQ(length, 400.0f / 3.0f);
    }

    // UpdateChildMarginProperty covers the symbol and image arms in both directions.
    auto symbolColumn = MakeItemColumn(true, true, true, false);
    symbolColumn->GetLayoutProperty<LinearLayoutProperty>()->UpdateFlexDirection(FlexDirection::ROW);
    auto symbolWrapper = AceType::MakeRefPtr<StubItemWrapper>(
        symbolColumn, AceType::MakeRefPtr<GeometryNode>(), symbolColumn->GetLayoutProperty());
    ctx.algo->UpdateChildMarginProperty(6.0f, 4.0f, symbolWrapper);
    auto symbolProp = AceType::DynamicCast<FrameNode>(symbolColumn->GetChildren().front())
                          ->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(symbolProp->GetMarginProperty(), nullptr);
    EXPECT_FLOAT_EQ(symbolProp->GetMarginProperty()->left.value().GetDimension().ConvertToPx(), 4.0f);

    // Default column direction is ROW: the image keeps the left margin only.
    auto imageColumn = MakeItemColumn(true, false, true, false);
    auto imageWrapper = AceType::MakeRefPtr<StubItemWrapper>(
        imageColumn, AceType::MakeRefPtr<GeometryNode>(), imageColumn->GetLayoutProperty());
    ctx.algo->UpdateChildMarginProperty(6.0f, 4.0f, imageWrapper);
    auto imageProp = AceType::DynamicCast<FrameNode>(imageColumn->GetChildren().front())
                         ->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(imageProp, nullptr);
    ASSERT_NE(imageProp->GetMarginProperty(), nullptr);
    ASSERT_TRUE(imageProp->GetMarginProperty()->left.has_value());
    EXPECT_FLOAT_EQ(imageProp->GetMarginProperty()->left.value().GetDimension().ConvertToPx(), 4.0f);
    auto imageTextProp = AceType::DynamicCast<FrameNode>(imageColumn->GetChildren().back())
                             ->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(imageTextProp->GetMarginProperty(), nullptr);
    ASSERT_TRUE(imageTextProp->GetMarginProperty()->right.has_value());
    EXPECT_FLOAT_EQ(imageTextProp->GetMarginProperty()->right.value().GetDimension().ConvertToPx(), 6.0f);

    // Column direction keeps both margins on the icon.
    auto columnDirWrapper = AceType::MakeRefPtr<StubItemWrapper>(
        imageColumn, AceType::MakeRefPtr<GeometryNode>(), imageColumn->GetLayoutProperty());
    imageColumn->GetLayoutProperty<LinearLayoutProperty>()->UpdateFlexDirection(FlexDirection::COLUMN);
    ctx.algo->UpdateChildMarginProperty(6.0f, 4.0f, columnDirWrapper);
    ASSERT_TRUE(imageProp->GetMarginProperty()->right.has_value());
    EXPECT_FLOAT_EQ(imageProp->GetMarginProperty()->right.value().GetDimension().ConvertToPx(), 6.0f);
}

// ===================== RTL and layout phase =====================

/**
 * @tc.name: RtlMeasureAndLayout016
 * @tc.desc: RTL directions cover the measure offset flip and the mirrored layout
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, RtlMeasureAndLayout016, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 100.0f, 100.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    ctx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    ctx.prop->UpdateLayoutDirection(TextDirection::RTL);
    ctx.algo->Measure(ctx.root.get());
    ctx.algo->Layout(ctx.root.get());
    EXPECT_EQ(ctx.algo->visibleItemPosition_.size(), 2u);
    auto firstOffset = ctx.items[0]->GetGeometryNode()->GetMarginFrameOffset();
    auto secondOffset = ctx.items[1]->GetGeometryNode()->GetMarginFrameOffset();
    // RTL: the first item is placed behind the second one.
    EXPECT_GT(firstOffset.GetX(), secondOffset.GetX());

    // RTL vertical bar: the vertical arms of the direction checks run.
    BarAlgoCtx verticalCtx;
    verticalCtx.Build(frameNode_, { 100.0f, 100.0f });
    verticalCtx.SetConstraint(100.0f, 400.0f);
    verticalCtx.prop->UpdateAxis(Axis::VERTICAL);
    verticalCtx.prop->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    verticalCtx.prop->UpdateLayoutDirection(TextDirection::RTL);
    verticalCtx.algo->Measure(verticalCtx.root.get());
    verticalCtx.algo->Layout(verticalCtx.root.get());
    EXPECT_EQ(verticalCtx.algo->visibleItemPosition_.size(), 2u);
}

/**
 * @tc.name: LayoutWithoutVisibleItems017
 * @tc.desc: Layout returns early when no item position is available
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, LayoutWithoutVisibleItems017, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    BarAlgoCtx ctx;
    ctx.Build(frameNode_, { 100.0f, 100.0f });
    ctx.SetConstraint(400.0f, 56.0f);
    ctx.prop->UpdateAxis(Axis::HORIZONTAL);
    // No measure ran: the empty position map keeps the layout from touching children.
    ctx.algo->Layout(ctx.root.get());
    EXPECT_TRUE(ctx.algo->visibleItemPosition_.empty());
    EXPECT_FLOAT_EQ(ctx.items[0]->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
}

// ===================== Full pipeline: invisible items and focus hub =====================

/**
 * @tc.name: PipelineInvisibleItems018
 * @tc.desc: A remeasure with every item gone keeps the tab bar inactive
 * @tc.type: FUNC
 */
HWTEST_F(TabBarLayoutAlgoTddTestNg, PipelineInvisibleItems018, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    // Hide every item column of the tab bar.
    for (const auto& child : tabBarNode_->GetChildren()) {
        auto column = AceType::DynamicCast<FrameNode>(child);
        if (column && column->GetTag() == V2::COLUMN_ETS_TAG) {
            column->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        }
    }
    tabBarNode_->GetLayoutProperty<TabBarLayoutProperty>()->UpdateTabBarHeight(Dimension(41.0f));
    FlushUITasks();
    EXPECT_TRUE(tabBarNode_->GetChildren().size() >= TABCONTENT_NUMBER);

    // Bring the items back and give the tab bar a focus hub for the next measure.
    for (const auto& child : tabBarNode_->GetChildren()) {
        auto column = AceType::DynamicCast<FrameNode>(child);
        if (column && column->GetTag() == V2::COLUMN_ETS_TAG) {
            column->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
        }
    }
    tabBarNode_->GetOrCreateFocusHub();
    tabBarNode_->GetLayoutProperty<TabBarLayoutProperty>()->UpdateTabBarHeight(Dimension(42.0f));
    FlushUITasks();
    auto focusHub = tabBarNode_->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    EXPECT_TRUE(focusHub->IsFocusable());
}
} // namespace OHOS::Ace::NG
