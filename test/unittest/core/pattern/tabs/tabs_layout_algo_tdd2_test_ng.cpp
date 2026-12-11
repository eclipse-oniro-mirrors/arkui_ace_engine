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

#include "gtest/gtest.h"
#include "tabs_test_ng.h"

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/dialog/dialog_theme.h"
#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_layout_algorithm.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_declaration.h"
#include "core/components_ng/syntax/shallow_builder.h"

namespace OHOS::Ace::NG {
namespace {
constexpr float TABS_WIDTH_DEFAULT = 720.0f;
constexpr float TABS_HEIGHT_DEFAULT = 400.0f;
constexpr float TAB_BAR_WIDTH = 300.0f;
constexpr float TAB_BAR_HEIGHT = 56.0f;
constexpr int32_t SWIPER_TAB_CONTENT_COUNT = 2;
constexpr float FLOATING_BOTTOM_MARGIN_PX = 28.0f;   // FLOATING_BAR_BOTTOM_MARGIN
constexpr float FLOATING_TOP_PADDING_PX = 10.0f;

RefPtr<Theme> GetLayoutAlgoTdd2Theme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return AceType::MakeRefPtr<DialogTheme>();
}

// Create a child LayoutWrapperNode around a plain frame node.
RefPtr<LayoutWrapperNode> MakeChildWrapper(const std::string& tag, float width, float height)
{
    auto node = FrameNode::CreateFrameNode(
        tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto geo = AceType::MakeRefPtr<GeometryNode>();
    geo->SetFrameSize(SizeF(width, height));
    auto prop = AceType::MakeRefPtr<LayoutProperty>();
    auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(node, geo, prop);
    wrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(nullptr));
    return wrapper;
}

// Tabs host wrapper with TabsLayoutProperty, geometry frame size (width, height)
// and itemIndex_ pointing at tabBarIndex=2 (bgMaskIndex configurable).
struct LayoutAlgoTdd2Ctx {
    RefPtr<TabsLayoutAlgorithm> algo;
    RefPtr<TabsNode> tabsNode;
    RefPtr<GeometryNode> geometryNode;
    RefPtr<TabsLayoutProperty> layoutProperty;
    std::unique_ptr<LayoutWrapperNode> layoutWrapper;

    void Build(float width, float height, int32_t bgMaskIndex = -1)
    {
        algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
        ItemIndex itemIndex;
        itemIndex.bgMaskIndex = bgMaskIndex;
        algo->SetItemIndex(itemIndex);
        tabsNode = AceType::MakeRefPtr<TabsNode>(
            V2::TABS_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<TabsPattern>(), true);
        geometryNode = AceType::MakeRefPtr<GeometryNode>();
        geometryNode->SetFrameSize(SizeF(width, height));
        layoutProperty = AceType::MakeRefPtr<TabsLayoutProperty>();
        LayoutConstraintF constraint;
        constraint.selfIdealSize.SetWidth(width);
        constraint.selfIdealSize.SetHeight(height);
        constraint.maxSize.SetWidth(width);
        constraint.maxSize.SetHeight(height);
        layoutProperty->UpdateLayoutConstraint(constraint);
        layoutProperty->UpdateContentConstraint();
        layoutWrapper = std::make_unique<LayoutWrapperNode>(tabsNode, geometryNode, layoutProperty);
        layoutWrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(algo));
    }
};
} // namespace

class TabsLayoutAlgoTdd2TestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetLayoutAlgoTdd2Theme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetLayoutAlgoTdd2Theme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }
    static void TearDownTestSuite()
    {
        TestNG::TearDownTestSuite();
        g_isConfigChangePerform = false;
    }
};

// ===================== LayoutSidebarForAnimation =====================

/**
 * @tc.name: LayoutSidebarForAnimation001
 * @tc.desc: LayoutSidebarForAnimation lays the sidebar out at the padding origin and
 *           the divider right after the sidebar's width.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, LayoutSidebarForAnimation001, TestSize.Level1)
{
    LayoutAlgoTdd2Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    auto tabsPattern = ctx.tabsNode->GetPattern<TabsPattern>();
    ASSERT_NE(tabsPattern, nullptr);
    auto sideBarNode = FrameNode::CreateFrameNode(
        "SideBar", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto dividerNode = FrameNode::CreateFrameNode(
        "SideBarDivider", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    sideBarNode->MountToParent(ctx.tabsNode);
    dividerNode->MountToParent(ctx.tabsNode);
    tabsPattern->sideBarNode_ = sideBarNode;
    tabsPattern->sideBarDividerNode_ = dividerNode;

    auto sideBarWrapper = MakeChildWrapper("SideBar", 200.0f, TABS_HEIGHT_DEFAULT);
    auto dividerWrapper = MakeChildWrapper("SideBarDivider", 1.0f, TABS_HEIGHT_DEFAULT);
    ctx.layoutWrapper->AppendChild(sideBarWrapper);
    ctx.layoutWrapper->AppendChild(dividerWrapper);

    ctx.algo->LayoutSidebarForAnimation(ctx.layoutWrapper.get(), ctx.layoutProperty, ctx.geometryNode);
    EXPECT_EQ(sideBarWrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));
    EXPECT_EQ(dividerWrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(200.0f, 0.0f));
}

// ===================== UpdateBarMargin =====================

/**
 * @tc.name: UpdateBarMarginDefault001
 * @tc.desc: UpdateBarMargin subtracts the default bottom margin from the offset;
 *           >=600vp width records the computed margin, <600vp clears it.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, UpdateBarMarginDefault001, TestSize.Level1)
{
    // Medium width (>= 600vp): default 28vp margin subtracted, floating margin 0.
    LayoutAlgoTdd2Ctx ctx;
    ctx.Build(700.0f, TABS_HEIGHT_DEFAULT);
    auto tabBarWrapper = MakeChildWrapper(V2::TAB_BAR_ETS_TAG, TAB_BAR_WIDTH, TAB_BAR_HEIGHT);
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(tabBarWrapper);
    OffsetF barOffset(10.0f, 10.0f);
    ctx.algo->UpdateBarMargin(ctx.layoutWrapper.get(), barOffset);
    EXPECT_FLOAT_EQ(barOffset.GetY(), 10.0f - FLOATING_BOTTOM_MARGIN_PX);
    auto tabsPattern = ctx.tabsNode->GetPattern<TabsPattern>();
    ASSERT_NE(tabsPattern, nullptr);
    ASSERT_TRUE(tabsPattern->floatingBarMargin_.has_value());
    EXPECT_FLOAT_EQ(tabsPattern->floatingBarMargin_.value(), 0.0f);
    EXPECT_FLOAT_EQ(tabsPattern->baseFloatingScale_, FLOATING_BAR_SCALE);

    // Small width (< 600vp): floating margin cleared.
    LayoutAlgoTdd2Ctx smallCtx;
    smallCtx.Build(400.0f, TABS_HEIGHT_DEFAULT);
    auto smallBarWrapper = MakeChildWrapper(V2::TAB_BAR_ETS_TAG, TAB_BAR_WIDTH, TAB_BAR_HEIGHT);
    smallCtx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    smallCtx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    smallCtx.layoutWrapper->AppendChild(smallBarWrapper);
    OffsetF smallOffset(10.0f, 10.0f);
    smallCtx.algo->UpdateBarMargin(smallCtx.layoutWrapper.get(), smallOffset);
    auto smallPattern = smallCtx.tabsNode->GetPattern<TabsPattern>();
    ASSERT_NE(smallPattern, nullptr);
    EXPECT_FALSE(smallPattern->floatingBarMargin_.has_value());
}

/**
 * @tc.name: UpdateBarMarginCustomBottomMargin001
 * @tc.desc: A configured non-negative barFloatingStyle.barBottomMargin overrides the
 *           default bottom margin.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, UpdateBarMarginCustomBottomMargin001, TestSize.Level1)
{
    LayoutAlgoTdd2Ctx ctx;
    ctx.Build(700.0f, TABS_HEIGHT_DEFAULT);
    BarFloatingStyleParameters style;
    style.barBottomMargin = Dimension(10.0f, DimensionUnit::VP);
    ctx.layoutProperty->UpdateBarFloatingStyle(style);
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper(V2::TAB_BAR_ETS_TAG, TAB_BAR_WIDTH, TAB_BAR_HEIGHT));

    OffsetF barOffset(10.0f, 10.0f);
    ctx.algo->UpdateBarMargin(ctx.layoutWrapper.get(), barOffset);
    EXPECT_FLOAT_EQ(barOffset.GetY(), 0.0f);
    EXPECT_FLOAT_EQ(barOffset.GetX(), 10.0f);
}

/**
 * @tc.name: UpdateBarMarginScaleEnabled001
 * @tc.desc: Width >= 1140vp enables the enlarged scale: extra bottom margin is added
 *           and the floating margin includes the bar enlargement offset.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, UpdateBarMarginScaleEnabled001, TestSize.Level1)
{
    LayoutAlgoTdd2Ctx ctx;
    ctx.Build(1200.0f, TABS_HEIGHT_DEFAULT);
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper(V2::TAB_BAR_ETS_TAG, TAB_BAR_WIDTH, TAB_BAR_HEIGHT));

    OffsetF barOffset(10.0f, 10.0f);
    ctx.algo->UpdateBarMargin(ctx.layoutWrapper.get(), barOffset);
    // default 28 + barHeight * (1.15 - 1) / 2 = 28 + 56 * 0.075 = 32.2
    EXPECT_FLOAT_EQ(barOffset.GetY(), 10.0f - 32.2f);
    auto tabsPattern = ctx.tabsNode->GetPattern<TabsPattern>();
    ASSERT_NE(tabsPattern, nullptr);
    ASSERT_TRUE(tabsPattern->floatingBarMargin_.has_value());
    // margin = min(0, (1200-300)/2) + 300 * 0.075 = 22.5
    EXPECT_FLOAT_EQ(tabsPattern->floatingBarMargin_.value(), 22.5f);
    EXPECT_FLOAT_EQ(tabsPattern->baseFloatingScale_, FLOATING_BAR_SCALE_ENLARGED);
}

// ===================== LayoutBackgroundMask =====================

/**
 * @tc.name: LayoutBackgroundMaskBottom001
 * @tc.desc: Floating bottom bar positions the mask at frame bottom minus mask height,
 *           shifted by the padding offset.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, LayoutBackgroundMaskBottom001, TestSize.Level1)
{
    LayoutAlgoTdd2Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT, 2);
    ctx.algo->SetIsFloatingBar(true);
    PaddingProperty padding;
    padding.top = CalcLength(Dimension(FLOATING_TOP_PADDING_PX, DimensionUnit::VP));
    ctx.layoutProperty->UpdatePadding(padding);
    auto bgMaskWrapper = MakeChildWrapper("BackgroundMask", TABS_WIDTH_DEFAULT, TAB_BAR_HEIGHT);
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(bgMaskWrapper);

    ctx.algo->LayoutBackgroundMask(ctx.layoutWrapper.get());
    // offset = (0, frameHeight - maskHeight + paddingY) = (0, 400 - 56 + 10)
    EXPECT_EQ(bgMaskWrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(0.0f, 354.0f));
}

/**
 * @tc.name: LayoutBackgroundMaskTopBar001
 * @tc.desc: Floating top bar with a configured maskHeight positions the mask at the
 *           top padding origin.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, LayoutBackgroundMaskTopBar001, TestSize.Level1)
{
    LayoutAlgoTdd2Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT, 2);
    ctx.algo->SetIsFloatingTopBar(true);
    BarTopFloatingStyleParameters topStyle;
    topStyle.maskHeight = Dimension(100.0f, DimensionUnit::VP);
    ctx.layoutProperty->UpdateBarTopFloatingStyle(topStyle);
    PaddingProperty padding;
    padding.top = CalcLength(Dimension(FLOATING_TOP_PADDING_PX, DimensionUnit::VP));
    ctx.layoutProperty->UpdatePadding(padding);
    auto bgMaskWrapper = MakeChildWrapper("BackgroundMask", TABS_WIDTH_DEFAULT, 100.0f);
    bgMaskWrapper->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 999.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(bgMaskWrapper);

    ctx.algo->LayoutBackgroundMask(ctx.layoutWrapper.get());
    EXPECT_EQ(bgMaskWrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(0.0f, 10.0f));
}

// ===================== ApplySafeAreaPaddingForTabBar =====================

namespace {
// Build a swiper node with two TabContent children and one plain child.
struct SwiperTabContentTree {
    RefPtr<FrameNode> swiperNode;
    std::vector<RefPtr<FrameNode>> tabContentNodes;
    RefPtr<FrameNode> plainChild;
    RefPtr<LayoutWrapperNode> swiperWrapper;

    void Build()
    {
        swiperNode = FrameNode::GetOrCreateFrameNode(
            V2::SWIPER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<Pattern>(); });
        for (int32_t i = 0; i < SWIPER_TAB_CONTENT_COUNT; ++i) {
            auto tabContentNode = TabContentNode::GetOrCreateTabContentNode(
                V2::TAB_CONTENT_ITEM_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
                []() -> RefPtr<Pattern> {
                    auto shallowBuilder = AceType::MakeRefPtr<ShallowBuilder>(nullptr);
                    return AceType::MakeRefPtr<TabContentPattern>(shallowBuilder);
                });
            tabContentNode->MountToParent(swiperNode);
            tabContentNodes.push_back(tabContentNode);
        }
        plainChild = FrameNode::CreateFrameNode(
            "PlainChild", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
        plainChild->MountToParent(swiperNode);
        auto geo = AceType::MakeRefPtr<GeometryNode>();
        swiperWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
            swiperNode, geo, AceType::MakeRefPtr<LayoutProperty>());
        swiperWrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(nullptr));
    }
};
} // namespace

/**
 * @tc.name: ApplySafeAreaPaddingForTabBarHorizontal001
 * @tc.desc: Horizontal axis applies top (START) / bottom (END) padding of
 *           tabBarSize + dividerWidth to each TabContent, saves the original padding
 *           and skips non-TabContent children.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, ApplySafeAreaPaddingForTabBarHorizontal001, TestSize.Level1)
{
    SwiperTabContentTree tree;
    tree.Build();
    // Pre-existing user padding is saved before the first application.
    PaddingProperty original;
    original.left = CalcLength(Dimension(5.0f, DimensionUnit::VP));
    tree.tabContentNodes[0]->GetLayoutProperty()->UpdateSafeAreaPadding(original);
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    RefPtr<LayoutWrapper> swiperWrapper = tree.swiperWrapper;
    algo->ApplySafeAreaPaddingForTabBar(
        swiperWrapper, SizeF(TABS_WIDTH_DEFAULT, TAB_BAR_HEIGHT), 2.0f, Axis::HORIZONTAL, BarPosition::START, 0.0f);

    auto firstProp = tree.tabContentNodes[0]->GetLayoutProperty();
    ASSERT_NE(firstProp, nullptr);
    const auto& padding = firstProp->GetSafeAreaPaddingProperty();
    ASSERT_NE(padding, nullptr);
    ASSERT_TRUE(padding->top.has_value());
    EXPECT_FLOAT_EQ(padding->top->GetDimension().Value(), 58.0f);
    const auto& expandOpts = firstProp->GetSafeAreaExpandOpts();
    ASSERT_NE(expandOpts, nullptr);
    EXPECT_EQ(expandOpts->edges, SAFE_AREA_EDGE_TOP);
    EXPECT_EQ(expandOpts->type, SAFE_AREA_TYPE_SYSTEM);
    auto firstPattern = tree.tabContentNodes[0]->GetPattern<TabContentPattern>();
    ASSERT_NE(firstPattern, nullptr);
    EXPECT_TRUE(firstPattern->IsSafeAreaPaddingAppliedByTabs());
    ASSERT_TRUE(firstPattern->GetSavedSafeAreaPadding().has_value());
    EXPECT_FLOAT_EQ(firstPattern->GetSavedSafeAreaPadding()->left->GetDimension().Value(), 5.0f);
    // Non-TabContent children are skipped.
    EXPECT_EQ(tree.plainChild->GetLayoutProperty()->GetSafeAreaPaddingProperty(), nullptr);

    algo->ApplySafeAreaPaddingForTabBar(
        swiperWrapper, SizeF(TABS_WIDTH_DEFAULT, TAB_BAR_HEIGHT), 2.0f, Axis::HORIZONTAL, BarPosition::END, 0.0f);
    ASSERT_TRUE(padding->bottom.has_value());
    EXPECT_FLOAT_EQ(padding->bottom->GetDimension().Value(), 58.0f);
    EXPECT_EQ(expandOpts->edges, SAFE_AREA_EDGE_BOTTOM);
}

/**
 * @tc.name: ApplySafeAreaPaddingForTabBarVertical001
 * @tc.desc: Vertical axis applies left (START) / right (END) padding.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, ApplySafeAreaPaddingForTabBarVertical001, TestSize.Level1)
{
    SwiperTabContentTree tree;
    tree.Build();
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    RefPtr<LayoutWrapper> swiperWrapper = tree.swiperWrapper;
    algo->ApplySafeAreaPaddingForTabBar(
        swiperWrapper, SizeF(50.0f, TABS_HEIGHT_DEFAULT), 2.0f, Axis::VERTICAL, BarPosition::START, 0.0f);
    auto prop = tree.tabContentNodes[0]->GetLayoutProperty();
    const auto& padding = prop->GetSafeAreaPaddingProperty();
    ASSERT_NE(padding, nullptr);
    ASSERT_TRUE(padding->left.has_value());
    EXPECT_FLOAT_EQ(padding->left->GetDimension().Value(), 52.0f);

    algo->ApplySafeAreaPaddingForTabBar(
        swiperWrapper, SizeF(50.0f, TABS_HEIGHT_DEFAULT), 2.0f, Axis::VERTICAL, BarPosition::END, 0.0f);
    ASSERT_TRUE(padding->right.has_value());
    EXPECT_FLOAT_EQ(padding->right->GetDimension().Value(), 52.0f);
}

// ===================== MeasureBackgroundMask =====================

/**
 * @tc.name: MeasureBackgroundMaskTopBarNoMask001
 * @tc.desc: Floating top bar without maskHeight hides the background mask.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, MeasureBackgroundMaskTopBarNoMask001, TestSize.Level1)
{
    LayoutAlgoTdd2Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT, 2);
    ctx.algo->SetIsFloatingTopBar(true);
    auto bgMaskWrapper = MakeChildWrapper("BackgroundMask", TABS_WIDTH_DEFAULT, 100.0f);
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(bgMaskWrapper);

    ctx.algo->MeasureBackgroundMask(
        ctx.layoutWrapper.get(), SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT), SizeF(TABS_WIDTH_DEFAULT, 56.0f));
    EXPECT_EQ(bgMaskWrapper->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::GONE);
}

/**
 * @tc.name: MeasureBackgroundMaskFloating001
 * @tc.desc: Floating bar with a configured maskHeight measures the mask with
 *           parentWidth x maskHeight (barBottomMargin + tabBarHeight + over-bar 16px).
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, MeasureBackgroundMaskFloating001, TestSize.Level1)
{
    LayoutAlgoTdd2Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT, 2);
    ctx.algo->SetIsFloatingBar(true);
    BarFloatingStyleParameters style;
    style.maskHeight = Dimension(50.0f, DimensionUnit::VP);
    ctx.layoutProperty->UpdateBarFloatingStyle(style);
    auto bgMaskWrapper = MakeChildWrapper("BackgroundMask", TABS_WIDTH_DEFAULT, 100.0f);
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(bgMaskWrapper);

    ctx.algo->MeasureBackgroundMask(
        ctx.layoutWrapper.get(), SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT), SizeF(TABS_WIDTH_DEFAULT, 56.0f));
    auto constraint = bgMaskWrapper->GetLayoutProperty()->GetLayoutConstraint();
    ASSERT_TRUE(constraint.has_value());
    EXPECT_FLOAT_EQ(constraint->selfIdealSize.Width().value_or(0.0f), TABS_WIDTH_DEFAULT);
    EXPECT_FLOAT_EQ(constraint->selfIdealSize.Height().value_or(0.0f), 50.0f);
}

// ===================== MeasureTabBar =====================

/**
 * @tc.name: MeasureTabBarNotFloatingClearsStyle001
 * @tc.desc: Non-floating measure returns the bar size and clears the leftover
 *           floating-bar padding / border radius / clip edge.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, MeasureTabBarNotFloatingClearsStyle001, TestSize.Level1)
{
    LayoutAlgoTdd2Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT, 2);
    ctx.algo->SetIsFloatingBar(false);
    ctx.algo->SetIsFloatingTopBar(false);
    ctx.algo->SetLastFloatingBar(true);
    ctx.algo->SetLastFloatingTopBar(true);
    auto tabBarWrapper = MakeChildWrapper(V2::TAB_BAR_ETS_TAG, TABS_WIDTH_DEFAULT, TAB_BAR_HEIGHT);
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(tabBarWrapper);
    auto tabBarNode = tabBarWrapper->GetHostNode();
    ASSERT_NE(tabBarNode, nullptr);
    PaddingProperty padding;
    padding.left = CalcLength(Dimension(10.0f, DimensionUnit::VP));
    padding.top = CalcLength(Dimension(10.0f, DimensionUnit::VP));
    tabBarNode->GetLayoutProperty()->UpdatePadding(padding);
    auto renderContext = tabBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    BorderRadiusProperty radius;
    radius.SetRadius(Dimension(28.0f));
    renderContext->UpdateBorderRadius(radius);
    renderContext->UpdateClipEdge(true);

    LayoutConstraintF constraint;
    constraint.maxSize.SetWidth(TABS_WIDTH_DEFAULT);
    constraint.maxSize.SetHeight(TAB_BAR_HEIGHT);
    auto tabBarSize = ctx.algo->MeasureTabBar(ctx.layoutWrapper.get(), constraint);
    EXPECT_FLOAT_EQ(tabBarSize.Width(), TABS_WIDTH_DEFAULT);
    EXPECT_FLOAT_EQ(tabBarSize.Height(), TAB_BAR_HEIGHT);
    EXPECT_FALSE(renderContext->GetClipEdge());
    EXPECT_FALSE(renderContext->GetBorderRadius().has_value());
    const auto& cleared = tabBarNode->GetLayoutProperty()->GetPaddingProperty();
    EXPECT_TRUE(cleared == nullptr || !cleared->left.has_value());
}

/**
 * @tc.name: MeasureTabBarFloating001
 * @tc.desc: Floating measure applies the capsule padding, the computed bar width as
 *           ideal size and the rounded border radius.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd2TestNg, MeasureTabBarFloating001, TestSize.Level1)
{
    LayoutAlgoTdd2Ctx ctx;
    ctx.Build(400.0f, 1000.0f, 2);
    ctx.algo->SetIsFloatingBar(true);
    ctx.algo->SetBarItemSize(2);
    auto tabBarWrapper = MakeChildWrapper(V2::TAB_BAR_ETS_TAG, 168.0f, TAB_BAR_HEIGHT);
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(MakeChildWrapper("dummy", 0.0f, 0.0f));
    ctx.layoutWrapper->AppendChild(tabBarWrapper);
    auto tabBarNode = tabBarWrapper->GetHostNode();
    ASSERT_NE(tabBarNode, nullptr);

    LayoutConstraintF constraint;
    constraint.maxSize.SetWidth(400.0f);
    constraint.maxSize.SetHeight(1000.0f);
    auto tabBarSize = ctx.algo->MeasureTabBar(ctx.layoutWrapper.get(), constraint);
    EXPECT_FLOAT_EQ(tabBarSize.Width(), 168.0f);
    // The wrapper's layout property receives the floating padding and ideal size.
    auto barLayoutProperty = tabBarWrapper->GetLayoutProperty();
    const auto& padding = barLayoutProperty->GetPaddingProperty();
    ASSERT_NE(padding, nullptr);
    ASSERT_TRUE(padding->left.has_value());
    EXPECT_FLOAT_EQ(padding->left->GetDimension().Value(), 12.0f);
    ASSERT_TRUE(padding->top.has_value());
    EXPECT_FLOAT_EQ(padding->top->GetDimension().Value(), 4.0f);
    auto barConstraint = barLayoutProperty->GetLayoutConstraint();
    ASSERT_TRUE(barConstraint.has_value());
    EXPECT_FLOAT_EQ(barConstraint->selfIdealSize.Width().value_or(0.0f), 168.0f);
    EXPECT_FLOAT_EQ(barConstraint->selfIdealSize.Height().value_or(0.0f), TAB_BAR_HEIGHT);
    auto renderContext = tabBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->GetClipEdge());
    auto radius = renderContext->GetBorderRadius();
    ASSERT_TRUE(radius.has_value());
    ASSERT_TRUE(radius->radiusTopLeft.has_value());
    EXPECT_FLOAT_EQ(radius->radiusTopLeft->Value(), TAB_BAR_HEIGHT / 2.0f);
}
} // namespace OHOS::Ace::NG
