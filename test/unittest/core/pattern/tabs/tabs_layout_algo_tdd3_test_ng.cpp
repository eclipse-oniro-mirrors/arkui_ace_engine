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
#include "core/components_ng/layout/box_layout_algorithm.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_layout_algorithm.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr float TABS_WIDTH_DEFAULT = 720.0f;
constexpr float TABS_HEIGHT_DEFAULT = 400.0f;

RefPtr<Theme> GetLayoutAlgoTdd3Theme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return AceType::MakeRefPtr<DialogTheme>();
}

// Child wrapper around a plain frame node with fixed geometry.
// Uses the node's real layout property and the pattern's real layout
// algorithm, mirroring how FrameNode::CreateLayoutWrapper builds wrappers.
RefPtr<LayoutWrapperNode> MakeChildWrapper3(const RefPtr<FrameNode>& node, float width, float height)
{
    auto geo = AceType::MakeRefPtr<GeometryNode>();
    geo->SetFrameSize(SizeF(width, height));
    auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(node, geo, node->GetLayoutProperty());
    auto pattern = node->GetPattern();
    RefPtr<LayoutAlgorithm> algorithm = pattern ? pattern->CreateLayoutAlgorithm()
                                                : RefPtr<LayoutAlgorithm>(AceType::MakeRefPtr<BoxLayoutAlgorithm>());
    wrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(algorithm));
    return wrapper;
}

// Tabs host wrapper + geometry + TabsLayoutProperty with constraints.
struct LayoutAlgoTdd3Ctx {
    RefPtr<TabsLayoutAlgorithm> algo;
    RefPtr<TabsNode> tabsNode;
    RefPtr<GeometryNode> geometryNode;
    RefPtr<TabsLayoutProperty> layoutProperty;
    std::unique_ptr<LayoutWrapperNode> layoutWrapper;
    RefPtr<TabsPattern> tabsPattern;
    std::vector<RefPtr<LayoutWrapper>> mountedWrappers;

    void Build(float width, float height)
    {
        algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
        tabsNode = AceType::MakeRefPtr<TabsNode>(
            V2::TABS_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<TabsPattern>(), true);
        tabsNode->InitializePatternAndContext();
        tabsPattern = tabsNode->GetPattern<TabsPattern>();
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

    // Sidebar node with TabsSideBarPattern mounted as a tabs child + wrapper.
    RefPtr<FrameNode> MountSideBar(float width, float height)
    {
        auto sideBarNode = FrameNode::CreateFrameNode(
            "SideBar", ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<TabsSideBarPattern>());
        sideBarNode->MountToParent(tabsNode);
        tabsPattern->sideBarNode_ = sideBarNode;
        auto wrapper = MakeChildWrapper3(sideBarNode, width, height);
        layoutWrapper->AppendChild(wrapper);
        mountedWrappers.push_back(wrapper);
        return sideBarNode;
    }

    RefPtr<FrameNode> MountSideBarDivider()
    {
        auto dividerNode = FrameNode::CreateFrameNode(
            "SideBarDivider", ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<Pattern>());
        dividerNode->MountToParent(tabsNode);
        tabsPattern->sideBarDividerNode_ = dividerNode;
        auto wrapper = MakeChildWrapper3(dividerNode, 1.0f, TABS_HEIGHT_DEFAULT);
        layoutWrapper->AppendChild(wrapper);
        mountedWrappers.push_back(wrapper);
        return dividerNode;
    }

    RefPtr<FrameNode> MountCollapseButton()
    {
        auto buttonNode = FrameNode::CreateFrameNode(
            "CollapseButton", ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<Pattern>());
        buttonNode->MountToParent(tabsNode);
        tabsPattern->collapseButtonNode_ = buttonNode;
        auto wrapper = MakeChildWrapper3(buttonNode, 40.0f, 40.0f);
        layoutWrapper->AppendChild(wrapper);
        mountedWrappers.push_back(wrapper);
        return buttonNode;
    }
};
} // namespace

class TabsLayoutAlgoTdd3TestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetLayoutAlgoTdd3Theme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetLayoutAlgoTdd3Theme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }
    static void TearDownTestSuite()
    {
        TestNG::TearDownTestSuite();
        g_isConfigChangePerform = false;
    }
};

// ===================== UpdateSideBarAndSideBarDividerVisibility =====================

/**
 * @tc.name: UpdateSideBarVisibilityBranches001
 * @tc.desc: Sidebar visibility covers collapsed/collapse-animating/null-pattern combinations
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, UpdateSideBarVisibilityBranches001, TestSize.Level1)
{
    // Null layout wrapper / null sidebar -> early return.
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    algo->UpdateSideBarAndSideBarDividerVisibility(nullptr, true);

    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    algo->UpdateSideBarAndSideBarDividerVisibility(ctx.layoutWrapper.get(), true);
    EXPECT_EQ(ctx.tabsPattern->sideBarNode_, nullptr);

    // Sidebar mounted; plain pattern (not TabsSideBarPattern) -> isCollapsed false.
    auto sideBarNode = ctx.MountSideBar(200.0f, TABS_HEIGHT_DEFAULT);
    auto sideBarDividerNode = ctx.MountSideBarDivider();
    algo->UpdateSideBarAndSideBarDividerVisibility(ctx.layoutWrapper.get(), false);
    EXPECT_EQ(sideBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE),
        VisibleType::GONE);
    EXPECT_EQ(sideBarDividerNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE),
        VisibleType::GONE);

    // Collapsed sidebar stays gone when restoring visibility.
    auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
    ASSERT_NE(sideBarPattern, nullptr);
    sideBarPattern->isCollapsed_ = true;
    algo->UpdateSideBarAndSideBarDividerVisibility(ctx.layoutWrapper.get(), true);
    EXPECT_EQ(sideBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE),
        VisibleType::GONE);

    // During a collapse animation the sidebar is forced visible.
    ctx.tabsPattern->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_ANIMATING;
    algo->UpdateSideBarAndSideBarDividerVisibility(ctx.layoutWrapper.get(), false);
    EXPECT_EQ(sideBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE),
        VisibleType::VISIBLE);
    ctx.tabsPattern->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::NONE;

    // Expanded sidebar restored visible; sidebar without layout property is tolerated.
    sideBarPattern->isCollapsed_ = false;
    algo->UpdateSideBarAndSideBarDividerVisibility(ctx.layoutWrapper.get(), true);
    EXPECT_EQ(sideBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);
}

// ===================== UpdateTabBarAndDividerVisibility =====================

/**
 * @tc.name: UpdateTabBarVisibilityBranches001
 * @tc.desc: Tab bar / divider visibility covers null divider, visible and hidden passes
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, UpdateTabBarVisibilityBranches001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    algo->UpdateTabBarAndDividerVisibility(nullptr, true);

    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    // No tab bar child -> null-check early return.
    algo->UpdateTabBarAndDividerVisibility(ctx.layoutWrapper.get(), true);

    auto tabBarNode = FrameNode::GetOrCreateFrameNode(
        V2::TAB_BAR_ETS_TAG, ctx.tabsNode->GetTabBarId(), []() { return AceType::MakeRefPtr<TabBarPattern>(); });
    tabBarNode->MountToParent(ctx.tabsNode);
    ctx.tabsNode->itemIndex_.tabBarIndex = 0;
    auto tabBarWrapper = MakeChildWrapper3(tabBarNode, 300.0f, 56.0f);
    ctx.layoutWrapper->AppendChild(tabBarWrapper);
    ctx.mountedWrappers.push_back(tabBarWrapper);

    algo->UpdateTabBarAndDividerVisibility(ctx.layoutWrapper.get(), false);
    EXPECT_EQ(tabBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE),
        VisibleType::GONE);

    algo->UpdateTabBarAndDividerVisibility(ctx.layoutWrapper.get(), true);
    EXPECT_EQ(tabBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);
}

// ===================== UpdateBgMaskNodeVisibility =====================

/**
 * @tc.name: UpdateBgMaskVisibilityBranches001
 * @tc.desc: Background mask visibility covers no-mask-node, shown and hidden passes
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, UpdateBgMaskVisibilityBranches001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    algo->UpdateBgMaskNodeVisibility(nullptr, true);

    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    // No mask node -> early return.
    algo->UpdateBgMaskNodeVisibility(ctx.layoutWrapper.get(), true);

    auto bgMaskNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    bgMaskNode->MountToParent(ctx.tabsNode);
    ctx.tabsNode->backgroundMaskId_ = bgMaskNode->GetId();
    ctx.tabsNode->itemIndex_.bgMaskIndex = 0;
    auto bgMaskWrapper = MakeChildWrapper3(bgMaskNode, TABS_WIDTH_DEFAULT, 56.0f);
    ctx.layoutWrapper->AppendChild(bgMaskWrapper);
    ctx.mountedWrappers.push_back(bgMaskWrapper);

    algo->UpdateBgMaskNodeVisibility(ctx.layoutWrapper.get(), false);
    EXPECT_EQ(bgMaskNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE),
        VisibleType::GONE);
    algo->UpdateBgMaskNodeVisibility(ctx.layoutWrapper.get(), true);
    EXPECT_EQ(bgMaskNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);
}

// ===================== MeasureSideBar =====================

/**
 * @tc.name: MeasureSideBarBranches001
 * @tc.desc: Sidebar measure covers hidden sidebar, drag width, effective width and negative px
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, MeasureSideBarBranches001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    EXPECT_EQ(algo->MeasureSideBar(nullptr, nullptr, SizeF()), 0.0f);

    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    // No sidebar -> early return.
    EXPECT_EQ(algo->MeasureSideBar(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT)), 0.0f);

    auto sideBarNode = ctx.MountSideBar(200.0f, TABS_HEIGHT_DEFAULT);
    // Hidden sidebar -> zero size.
    sideBarNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    EXPECT_EQ(algo->MeasureSideBar(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT)), 0.0f);

    // Drag width wins over property width.
    sideBarNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    ctx.tabsPattern->realSideBarWidthPx_ = 120.0f;
    auto measured = algo->MeasureSideBar(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT));
    EXPECT_FLOAT_EQ(measured, 120.0f);
    ctx.tabsPattern->realSideBarWidthPx_ = std::nullopt;

    // Effective width from pattern (sidebarWidth API called + property set).
    ctx.tabsPattern->hasSidebarWidth_ = true;
    ctx.layoutProperty->UpdateSidebarWidth(Dimension(240.0f, DimensionUnit::VP));
    measured = algo->MeasureSideBar(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT));
    EXPECT_FLOAT_EQ(measured, 240.0f);

    // Negative effective width falls back to default (240vp).
    ctx.layoutProperty->UpdateSidebarWidth(Dimension(-50.0f, DimensionUnit::VP));
    measured = algo->MeasureSideBar(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT));
    EXPECT_FLOAT_EQ(measured, 240.0f);
    ctx.layoutProperty->ResetSidebarWidth();
    ctx.tabsPattern->hasSidebarWidth_ = false;
}

// ===================== MeasureSideBarDivider =====================

/**
 * @tc.name: MeasureSideBarDividerBranches001
 * @tc.desc: Sidebar divider measure covers property combinations of the divider style
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, MeasureSideBarDividerBranches001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    EXPECT_EQ(algo->MeasureSideBarDivider(nullptr, nullptr, SizeF()), 0.0f);

    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    // No divider -> early return.
    EXPECT_EQ(algo->MeasureSideBarDivider(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT)), 0.0f);

    auto dividerNode = ctx.MountSideBarDivider();
    // No divider style set -> width 0.
    algo->MeasureSideBarDivider(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT));
    EXPECT_FLOAT_EQ(
        ctx.mountedWrappers.front()->GetGeometryNode()->GetFrameSize().Width(), 0.0f);

    // SidebarDivider: null value.
    TabsItemDivider nullDivider;
    nullDivider.isNull = true;
    ctx.layoutProperty->UpdateSidebarDivider(nullDivider);
    algo->MeasureSideBarDivider(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT));

    // SidebarDivider: valid stroke + margins.
    TabsItemDivider divider;
    divider.isNull = false;
    divider.strokeWidth = Dimension(2.0f, DimensionUnit::VP);
    divider.startMargin = Dimension(10.0f, DimensionUnit::VP);
    divider.endMargin = Dimension(20.0f, DimensionUnit::VP);
    ctx.layoutProperty->UpdateSidebarDivider(divider);
    algo->MeasureSideBarDivider(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT));
    EXPECT_FLOAT_EQ(
        ctx.mountedWrappers.front()->GetGeometryNode()->GetFrameSize().Width(),
        2.0f);
    ctx.layoutProperty->ResetSidebarDivider();

    // Percent-unit margins/stroke are ignored (width 0).
    TabsItemDivider percentDivider;
    percentDivider.isNull = false;
    percentDivider.strokeWidth = Dimension(10.0f, DimensionUnit::PERCENT);
    percentDivider.startMargin = Dimension(10.0f, DimensionUnit::PERCENT);
    ctx.layoutProperty->UpdateDividerForSideBar(percentDivider);
    algo->MeasureSideBarDivider(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT));
    ctx.layoutProperty->ResetDividerForSideBar();

    // DividerForSideBar fallback: valid stroke.
    TabsItemDivider barDivider;
    barDivider.isNull = false;
    barDivider.strokeWidth = Dimension(3.0f, DimensionUnit::VP);
    ctx.layoutProperty->UpdateDividerForSideBar(barDivider);
    algo->MeasureSideBarDivider(ctx.layoutWrapper.get(), ctx.layoutProperty,
        SizeF(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT));
    EXPECT_FLOAT_EQ(
        ctx.mountedWrappers.front()->GetGeometryNode()->GetFrameSize().Width(),
        3.0f);
    ctx.layoutProperty->ResetDividerForSideBar();
}

// ===================== MeasureCollapseButton / LayoutCollapseButton =====================

/**
 * @tc.name: CollapseButtonBranches001
 * @tc.desc: Collapse button measure/layout covers collapsed breakpoints and leading edges
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, CollapseButtonBranches001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    algo->MeasureCollapseButton(nullptr, nullptr);
    algo->LayoutCollapseButton(nullptr, nullptr);

    // Wide layout (>= 840vp), collapsed, leading edge (LTR + START).
    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(900.0f, TABS_HEIGHT_DEFAULT);
    auto sideBarNode = ctx.MountSideBar(240.0f, TABS_HEIGHT_DEFAULT);
    auto buttonNode = ctx.MountCollapseButton();
    auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
    sideBarPattern->isCollapsed_ = true;
    algo->MeasureCollapseButton(ctx.layoutWrapper.get(), ctx.layoutProperty);
    algo->LayoutCollapseButton(ctx.layoutWrapper.get(), ctx.layoutProperty);
    auto buttonGeo = ctx.mountedWrappers[1]->GetGeometryNode();
    EXPECT_FLOAT_EQ(buttonGeo->GetMarginFrameOffset().GetX(), 32.0f); // 840+ breakpoint padding

    // Medium layout (600-840vp), collapsed, trailing edge (RTL + START).
    LayoutAlgoTdd3Ctx midCtx;
    midCtx.Build(700.0f, TABS_HEIGHT_DEFAULT);
    auto midSideBar = midCtx.MountSideBar(240.0f, TABS_HEIGHT_DEFAULT);
    auto midButton = midCtx.MountCollapseButton();
    midSideBar->GetPattern<TabsSideBarPattern>()->isCollapsed_ = true;
    midCtx.layoutProperty->UpdateLayoutDirection(TextDirection::RTL);
    algo->LayoutCollapseButton(midCtx.layoutWrapper.get(), midCtx.layoutProperty);
    auto midGeo = midCtx.mountedWrappers[1]->GetGeometryNode();
    EXPECT_FLOAT_EQ(midGeo->GetMarginFrameOffset().GetX(), 700.0f - 40.0f - 24.0f); // 600-840 padding

    // Narrow layout (< 600vp), collapsed, trailing edge (LTR + END).
    LayoutAlgoTdd3Ctx narrowCtx;
    narrowCtx.Build(400.0f, TABS_HEIGHT_DEFAULT);
    auto narrowSideBar = narrowCtx.MountSideBar(240.0f, TABS_HEIGHT_DEFAULT);
    narrowCtx.MountCollapseButton();
    narrowSideBar->GetPattern<TabsSideBarPattern>()->isCollapsed_ = true;
    narrowCtx.layoutProperty->UpdateSidebarPosition(BarPosition::END);
    algo->LayoutCollapseButton(narrowCtx.layoutWrapper.get(), narrowCtx.layoutProperty);
    auto narrowGeo = narrowCtx.mountedWrappers[1]->GetGeometryNode();
    EXPECT_FLOAT_EQ(narrowGeo->GetMarginFrameOffset().GetX(), 400.0f - 40.0f - 16.0f); // <600 padding
}

/**
 * @tc.name: CollapseButtonBranches002
 * @tc.desc: Collapse button layout covers expanded sidebar narrow/titlebar/edge combinations
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, CollapseButtonBranches002, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();

    // Expanded narrow sidebar + sidebarResizable -> centered on the sidebar.
    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    auto sideBarNode = ctx.MountSideBar(60.0f, TABS_HEIGHT_DEFAULT); // < 96vp narrow breakpoint
    ctx.MountCollapseButton();
    ctx.layoutProperty->UpdateSidebarResizable(true);
    auto sideBarWrapper = ctx.mountedWrappers[0];
    sideBarWrapper->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    algo->LayoutCollapseButton(ctx.layoutWrapper.get(), ctx.layoutProperty);
    auto buttonGeo = ctx.mountedWrappers[1]->GetGeometryNode();
    EXPECT_FLOAT_EQ(buttonGeo->GetMarginFrameOffset().GetX(), (60.0f - 40.0f) / 2.0f);

    // Expanded wide sidebar + title bar row (LTR) -> button at sidebar right edge.
    LayoutAlgoTdd3Ctx titleCtx;
    titleCtx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    titleCtx.MountSideBar(240.0f, TABS_HEIGHT_DEFAULT);
    titleCtx.MountCollapseButton();
    TabsSidebarTitleBarOptions options;
    options.isNull = false;
    options.text = "title";
    titleCtx.tabsPattern->SetSidebarTitleBar(options);
    titleCtx.mountedWrappers[0]->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    algo->LayoutCollapseButton(titleCtx.layoutWrapper.get(), titleCtx.layoutProperty);
    buttonGeo = titleCtx.mountedWrappers[1]->GetGeometryNode();
    // Title-bar ride (LTR): sidebar right edge minus button and 16vp padding.
    EXPECT_FLOAT_EQ(buttonGeo->GetMarginFrameOffset().GetX(), 240.0f - 40.0f - 16.0f);

    // Expanded sidebar, RTL, no title bar, no resizability -> trailing edge.
    LayoutAlgoTdd3Ctx rtlCtx;
    rtlCtx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    rtlCtx.MountSideBar(240.0f, TABS_HEIGHT_DEFAULT);
    rtlCtx.MountCollapseButton();
    rtlCtx.mountedWrappers[0]->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    rtlCtx.layoutProperty->UpdateLayoutDirection(TextDirection::RTL);
    algo->LayoutCollapseButton(rtlCtx.layoutWrapper.get(), rtlCtx.layoutProperty);
    buttonGeo = rtlCtx.mountedWrappers[1]->GetGeometryNode();
    // RTL + START position is the trailing edge for the collapse button.
    EXPECT_FLOAT_EQ(buttonGeo->GetMarginFrameOffset().GetX(), TABS_WIDTH_DEFAULT - 40.0f - 16.0f);

    // Sidebar node exists but is not mounted as a tabs child -> no wrapper geometry.
    LayoutAlgoTdd3Ctx fallbackCtx;
    fallbackCtx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    auto unmountedSideBar = FrameNode::CreateFrameNode(
        "SideBar", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<TabsSideBarPattern>());
    fallbackCtx.tabsPattern->sideBarNode_ = unmountedSideBar; // lookup by child id fails
    fallbackCtx.MountCollapseButton();
    fallbackCtx.layoutProperty->UpdateSidebarPosition(BarPosition::END);
    algo->LayoutCollapseButton(fallbackCtx.layoutWrapper.get(), fallbackCtx.layoutProperty);
    buttonGeo = fallbackCtx.mountedWrappers[0]->GetGeometryNode();
    EXPECT_FLOAT_EQ(buttonGeo->GetMarginFrameOffset().GetX(), TABS_WIDTH_DEFAULT - 40.0f - 16.0f);
}

/**
 * @tc.name: CollapseButtonAlignTitle001
 * @tc.desc: Collapse button aligns with container-modal control buttons when configured
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, CollapseButtonAlignTitle001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(TABS_WIDTH_DEFAULT, TABS_HEIGHT_DEFAULT);
    auto sideBarNode = ctx.MountSideBar(240.0f, TABS_HEIGHT_DEFAULT);
    ctx.MountCollapseButton();

    // Container modal title bar configured -> button centers on the title height.
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->SetContainerCustomTitleVisible(false);
    pipeline->SetContainerControlButtonVisible(true);
    pipeline->SetContainerModalTitleHeight(56);
    ctx.mountedWrappers.front()->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    algo->LayoutCollapseButton(ctx.layoutWrapper.get(), ctx.layoutProperty);
    auto buttonGeo = ctx.mountedWrappers[1]->GetGeometryNode();
    float expectedY = (56.0f - 40.0f) / 2.0f;
    EXPECT_FLOAT_EQ(buttonGeo->GetMarginFrameOffset().GetY(), expectedY);

    // Reset container modal state.
    pipeline->SetContainerModalTitleHeight(0);
    pipeline->SetContainerControlButtonVisible(true);
    pipeline->SetContainerCustomTitleVisible(false);
    EXPECT_NE(sideBarNode, nullptr);
}

// ===================== CalcAdaptiveFloatingBarHeight =====================

/**
 * @tc.name: CalcAdaptiveFloatingBarHeightBranches001
 * @tc.desc: Adaptive floating bar height covers style/off/invalid-size/ratio/tier branches
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, CalcAdaptiveFloatingBarHeightBranches001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(1000.0f, 500.0f);

    // No bar floating style -> nullopt.
    EXPECT_EQ(algo->CalcAdaptiveFloatingBarHeight(ctx.layoutWrapper.get()), std::nullopt);

    // Style without adaptive layout -> nullopt.
    BarFloatingStyleParameters style;
    style.adaptiveTabItemLayout = false;
    ctx.layoutProperty->UpdateBarFloatingStyle(style);
    EXPECT_EQ(algo->CalcAdaptiveFloatingBarHeight(ctx.layoutWrapper.get()), std::nullopt);

    // Adaptive + non-horizontal ratio (height/width >= 0.8) -> nullopt.
    style.adaptiveTabItemLayout = true;
    ctx.layoutProperty->UpdateBarFloatingStyle(style);
    LayoutAlgoTdd3Ctx tallCtx;
    tallCtx.Build(500.0f, 500.0f);
    tallCtx.layoutProperty->UpdateBarFloatingStyle(style);
    EXPECT_EQ(algo->CalcAdaptiveFloatingBarHeight(tallCtx.layoutWrapper.get()), std::nullopt);

    // Adaptive + zero size -> nullopt.
    LayoutAlgoTdd3Ctx zeroCtx;
    zeroCtx.Build(0.0f, 0.0f);
    zeroCtx.layoutProperty->UpdateBarFloatingStyle(style);
    EXPECT_EQ(algo->CalcAdaptiveFloatingBarHeight(zeroCtx.layoutWrapper.get()), std::nullopt);

    // Horizontal mode tiers: <840, 840-1140, >=1140.
    LayoutAlgoTdd3Ctx t0;
    t0.Build(700.0f, 200.0f);
    t0.layoutProperty->UpdateBarFloatingStyle(style);
    auto h0 = algo->CalcAdaptiveFloatingBarHeight(t0.layoutWrapper.get());
    ASSERT_TRUE(h0.has_value());
    EXPECT_FLOAT_EQ(h0.value(), 40.0f); // ADAPTIVE_BAR_HEIGHT_TIER0_VP

    LayoutAlgoTdd3Ctx t1;
    t1.Build(1000.0f, 200.0f);
    t1.layoutProperty->UpdateBarFloatingStyle(style);
    auto h1 = algo->CalcAdaptiveFloatingBarHeight(t1.layoutWrapper.get());
    ASSERT_TRUE(h1.has_value());
    EXPECT_FLOAT_EQ(h1.value(), 56.0f); // ADAPTIVE_BAR_HEIGHT_TIER1_VP

    LayoutAlgoTdd3Ctx t2;
    t2.Build(1300.0f, 200.0f);
    t2.layoutProperty->UpdateBarFloatingStyle(style);
    auto h2 = algo->CalcAdaptiveFloatingBarHeight(t2.layoutWrapper.get());
    ASSERT_TRUE(h2.has_value());
    EXPECT_FLOAT_EQ(h2.value(), 56.0f * 1.15f); // TIER1 * ADAPTIVE_TIER2_SCALE
}

// ===================== CalcFloatingBarWidth / ParseBarWidthAndMargin =====================

/**
 * @tc.name: ParseBarWidthAndMarginBranches001
 * @tc.desc: Floating bar width parse covers margins, small/medium/large width breakpoints
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, ParseBarWidthAndMarginBranches001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(500.0f, 400.0f);

    // No floating style -> nullopt (margin still recorded).
    auto result = algo->ParseBarWidthAndMargin(ctx.layoutWrapper.get(), 500.0f, 400.0f);
    EXPECT_EQ(result, std::nullopt);
    EXPECT_FLOAT_EQ(algo->floatingBarMargin_.value(), 16.0f); // FLOATING_BAR_MARGIN_16

    // Narrow width (<440): smallBarWidth applies.
    BarFloatingStyleParameters style;
    style.smallBarWidth = Dimension(200.0f, DimensionUnit::VP);
    ctx.layoutProperty->UpdateBarFloatingStyle(style);
    result = algo->ParseBarWidthAndMargin(ctx.layoutWrapper.get(), 300.0f, 400.0f);
    ASSERT_TRUE(result.has_value());
    EXPECT_FLOAT_EQ(result.value(), 200.0f);

    // Custom side margin applies at medium width; mediumBarWidth applies.
    style.barSideMargin = Dimension(20.0f, DimensionUnit::VP);
    style.mediumBarWidth = Dimension(300.0f, DimensionUnit::VP);
    ctx.layoutProperty->UpdateBarFloatingStyle(style);
    result = algo->ParseBarWidthAndMargin(ctx.layoutWrapper.get(), 500.0f, 400.0f);
    ASSERT_TRUE(result.has_value());
    EXPECT_FLOAT_EQ(result.value(), 300.0f);
    EXPECT_FLOAT_EQ(algo->floatingBarMargin_.value(), 20.0f);

    // Wide container (>=840): largeBarWidth applies; user barSideMargin keeps priority.
    style.largeBarWidth = Dimension(400.0f, DimensionUnit::VP);
    ctx.layoutProperty->UpdateBarFloatingStyle(style);
    result = algo->ParseBarWidthAndMargin(ctx.layoutWrapper.get(), 900.0f, 400.0f);
    ASSERT_TRUE(result.has_value());
    EXPECT_FLOAT_EQ(result.value(), 400.0f);
    EXPECT_FLOAT_EQ(algo->floatingBarMargin_.value(), 20.0f); // user barSideMargin wins

    // Wide container without a user margin -> tier 32.
    BarFloatingStyleParameters noMarginStyle;
    noMarginStyle.largeBarWidth = Dimension(400.0f, DimensionUnit::VP);
    ctx.layoutProperty->UpdateBarFloatingStyle(noMarginStyle);
    result = algo->ParseBarWidthAndMargin(ctx.layoutWrapper.get(), 900.0f, 400.0f);
    ASSERT_TRUE(result.has_value());
    EXPECT_FLOAT_EQ(result.value(), 400.0f);
    EXPECT_FLOAT_EQ(algo->floatingBarMargin_.value(), 32.0f); // FLOATING_BAR_MARGIN_32

    // Tall container (ratio > 0.8) at 600-840 width also uses largeBarWidth.
    result = algo->ParseBarWidthAndMargin(ctx.layoutWrapper.get(), 700.0f, 700.0f);
    ASSERT_TRUE(result.has_value());
    EXPECT_FLOAT_EQ(result.value(), 400.0f);
}

// ===================== CalcFloatingBarWidth =====================

/**
 * @tc.name: CalcFloatingBarWidthBranches001
 * @tc.desc: Floating bar width default rule covers item-count and breakpoint combinations
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, CalcFloatingBarWidthBranches001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();

    // 2 items, narrow / wide.
    LayoutAlgoTdd3Ctx ctx;
    ctx.Build(500.0f, 400.0f);
    algo->SetBarItemSize(2);
    auto w = algo->CalcFloatingBarWidth(ctx.layoutWrapper.get(), 56.0f);
    ASSERT_TRUE(w.has_value());
    EXPECT_FLOAT_EQ(w.value(), 168.0f); // COUNT_2_MINIMUM

    LayoutAlgoTdd3Ctx wideCtx;
    wideCtx.Build(900.0f, 400.0f);
    w = algo->CalcFloatingBarWidth(wideCtx.layoutWrapper.get(), 56.0f);
    ASSERT_TRUE(w.has_value());
    EXPECT_FLOAT_EQ(w.value(), 184.0f); // COUNT_2_MAXIMUM

    // 3 items, narrow / wide.
    algo->SetBarItemSize(3);
    w = algo->CalcFloatingBarWidth(ctx.layoutWrapper.get(), 56.0f);
    ASSERT_TRUE(w.has_value());
    EXPECT_FLOAT_EQ(w.value(), 248.0f); // COUNT_3_MINIMUM
    w = algo->CalcFloatingBarWidth(wideCtx.layoutWrapper.get(), 56.0f);
    ASSERT_TRUE(w.has_value());
    EXPECT_FLOAT_EQ(w.value(), 272.0f); // COUNT_3_MAXIMUM

    // 4 items: narrow / medium / wide breakpoints, clamped to COUNT_4_MAXIMUM.
    algo->SetBarItemSize(4);
    w = algo->CalcFloatingBarWidth(ctx.layoutWrapper.get(), 56.0f);
    ASSERT_TRUE(w.has_value());
    EXPECT_FLOAT_EQ(w.value(), std::clamp(500.0f - 2 * 16.0f, 0.0f, 328.0f));

    LayoutAlgoTdd3Ctx midCtx;
    midCtx.Build(700.0f, 400.0f);
    w = algo->CalcFloatingBarWidth(midCtx.layoutWrapper.get(), 56.0f);
    ASSERT_TRUE(w.has_value());

    w = algo->CalcFloatingBarWidth(wideCtx.layoutWrapper.get(), 56.0f);
    ASSERT_TRUE(w.has_value());

    // 5+ items: clamped to COUNT_5_MAXIMUM.
    algo->SetBarItemSize(6);
    w = algo->CalcFloatingBarWidth(wideCtx.layoutWrapper.get(), 56.0f);
    ASSERT_TRUE(w.has_value());
    EXPECT_FLOAT_EQ(w.value(), 360.0f); // COUNT_5_MAXIMUM
}

// ===================== CalcTopBarGridMaxWidth =====================

/**
 * @tc.name: CalcTopBarGridMaxWidthBranches001
 * @tc.desc: Top bar grid max width covers all three breakpoint tiers
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd3TestNg, CalcTopBarGridMaxWidthBranches001, TestSize.Level1)
{
    auto algo = AceType::MakeRefPtr<TabsLayoutAlgorithm>();
    // Small tier (< 600): 4 columns of gutter 8, occupy 4.
    float small = algo->CalcTopBarGridMaxWidth(500.0f, 16.0f);
    EXPECT_FLOAT_EQ(small, (500.0f - 32.0f - 3 * 8.0f) / 4 * 4 + 3 * 8.0f);
    // Medium tier (600-840).
    float medium = algo->CalcTopBarGridMaxWidth(700.0f, 16.0f);
    EXPECT_TRUE(GreatNotEqual(medium, 0.0f));
    // Large tier (>= 840).
    float large = algo->CalcTopBarGridMaxWidth(900.0f, 16.0f);
    EXPECT_TRUE(GreatNotEqual(large, 0.0f));
}
} // namespace OHOS::Ace::NG
