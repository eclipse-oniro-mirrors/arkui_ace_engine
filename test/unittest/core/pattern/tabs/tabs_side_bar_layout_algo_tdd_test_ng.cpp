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

#include "test/mock/base/mock_system_properties.h"
#include "test/mock/core/common/mock_theme_manager.h"
#include "test/mock/core/pipeline/mock_pipeline_context.h"

#include "core/components/dialog/dialog_theme.h"
#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/layout/layout_algorithm.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_layout_algorithm.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"

namespace OHOS::Ace::NG {
namespace {
constexpr float SIDEBAR_WIDTH = 720.0f;
constexpr float SIDEBAR_HEIGHT = 400.0f;
constexpr float HEADER_HEIGHT = 100.0f;
constexpr float BOTTOM_BAR_HEIGHT = 50.0f;
// Mirrors the constants in tabs_side_bar_layout_algorithm.cpp (dipScale = 1.0 in tests).
constexpr float SIDEBAR_PADDING_PX = 16.0f;          // SIDEBAR_PADDING
constexpr float MASK_EXTRA_HEIGHT_PX = 32.0f;        // GRADUAL_BLUR_MASK_EXTRA_HEIGHT
constexpr float TAB_LIST_BOTTOM_MARGIN_PX = 4.0f;    // TAB_LIST_BOTTOM_MARGIN
constexpr float HEADER_MARGIN_BOTTOM_PX = 8.0f;      // theme sideBarHeaderMarginBottom
constexpr float TITLE_BAR_ROW_HEIGHT_VP = 56.0f;     // 40vp collapse button + 2 * 8vp padding

RefPtr<Theme> GetSideBarAlgoTheme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return AceType::MakeRefPtr<DialogTheme>();
}

struct SideBarChild {
    RefPtr<FrameNode> node;
    RefPtr<LayoutWrapperNode> wrapper;
};

// Sidebar host wrapper with TabsSideBarPattern, so the private measure/layout helpers of
// TabsSideBarLayoutAlgorithm can be exercised directly through the private-access macro.
struct SideBarAlgoCtx {
    RefPtr<TabsSideBarLayoutAlgorithm> algo;
    RefPtr<FrameNode> sideBarNode;
    RefPtr<TabsSideBarPattern> pattern;
    std::unique_ptr<LayoutWrapperNode> layoutWrapper;
    SizeF size;

    void Build(float width = SIDEBAR_WIDTH, float height = SIDEBAR_HEIGHT)
    {
        size = SizeF(width, height);
        algo = AceType::MakeRefPtr<TabsSideBarLayoutAlgorithm>();
        sideBarNode = FrameNode::CreateFrameNode(V2::TABS_SIDE_BAR_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsSideBarPattern>());
        ASSERT_NE(sideBarNode, nullptr);
        pattern = sideBarNode->GetPattern<TabsSideBarPattern>();
        ASSERT_NE(pattern, nullptr);
        auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
        geometryNode->SetFrameSize(size);
        auto layoutProperty = AceType::MakeRefPtr<LayoutProperty>();
        LayoutConstraintF constraint;
        constraint.selfIdealSize.SetWidth(width);
        constraint.selfIdealSize.SetHeight(height);
        constraint.maxSize.SetWidth(width);
        constraint.maxSize.SetHeight(height);
        layoutProperty->UpdateLayoutConstraint(constraint);
        layoutProperty->UpdateContentConstraint();
        layoutWrapper = std::make_unique<LayoutWrapperNode>(sideBarNode, geometryNode, layoutProperty);
        layoutWrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(algo));
    }

    // Mount a child node to the sidebar host and append the matching wrapper, keeping the
    // node/wrapper child indexes in sync. The node geometry height feeds Layout(), while the
    // wrapper geometry height is returned by the container measure helpers.
    SideBarChild AddChild(const std::string& tag, float childHeight, bool visible = true)
    {
        SideBarChild child;
        child.node = FrameNode::CreateFrameNode(tag, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<Pattern>());
        child.node->MountToParent(sideBarNode);
        child.node->GetGeometryNode()->SetFrameSize(SizeF(SIDEBAR_WIDTH, childHeight));
        if (visible) {
            child.node->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
        }
        auto geo = AceType::MakeRefPtr<GeometryNode>();
        geo->SetFrameSize(SizeF(SIDEBAR_WIDTH, childHeight));
        child.wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(child.node, geo, child.node->GetLayoutProperty());
        child.wrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(nullptr));
        layoutWrapper->AppendChild(child.wrapper);
        return child;
    }

    // Node referenced by the pattern but never mounted to the sidebar host.
    RefPtr<FrameNode> CreateUnattachedNode(const std::string& tag)
    {
        return FrameNode::CreateFrameNode(tag, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<Pattern>());
    }
};
} // namespace

class TabsSideBarLayoutAlgoTddTestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetSideBarAlgoTheme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetSideBarAlgoTheme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }
    static void TearDownTestSuite()
    {
        TestNG::TearDownTestSuite();
        g_isConfigChangePerform = false;
    }
};

// ===================== Measure =====================

/**
 * @tc.name: SideBarMeasureBottomFixedHeight001
 * @tc.desc: Measure adds TAB_LIST_BOTTOM_MARGIN for a non-zero bottom bar height and keeps
 *           bottomFixedHeight at 0 when the bottom bar container is hidden
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarMeasureBottomFixedHeight001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    auto header = ctx.AddChild("HeaderContainer", HEADER_HEIGHT);
    ctx.pattern->headerContainerNode_ = header.node;
    auto tabList = ctx.AddChild(V2::TABS_SIDE_BAR_TAB_LIST_TAG, 0.0f);
    ctx.pattern->tabListNode_ = tabList.node;
    auto bottomBar = ctx.AddChild("BottomBarContainer", BOTTOM_BAR_HEIGHT);
    ctx.pattern->bottomBarContainerNode_ = bottomBar.node;

    // Visible bottom bar: bottom = bottomBarHeight + margin, top = headerHeight + theme margin.
    ctx.algo->Measure(ctx.layoutWrapper.get());
    auto padding = tabList.node->GetLayoutProperty()->GetSafeAreaPaddingProperty();
    ASSERT_NE(padding, nullptr);
    ASSERT_TRUE(padding->top.has_value());
    EXPECT_FLOAT_EQ(padding->top->GetDimension().Value(), HEADER_HEIGHT + HEADER_MARGIN_BOTTOM_PX);
    ASSERT_TRUE(padding->bottom.has_value());
    EXPECT_FLOAT_EQ(padding->bottom->GetDimension().Value(), BOTTOM_BAR_HEIGHT + TAB_LIST_BOTTOM_MARGIN_PX);

    // Hidden bottom bar: no bottom bar height, the bottom margin is not added.
    bottomBar.node->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    ctx.algo->Measure(ctx.layoutWrapper.get());
    padding = tabList.node->GetLayoutProperty()->GetSafeAreaPaddingProperty();
    ASSERT_NE(padding, nullptr);
    ASSERT_TRUE(padding->bottom.has_value());
    EXPECT_FLOAT_EQ(padding->bottom->GetDimension().Value(), 0.0f);
    ASSERT_TRUE(padding->top.has_value());
    EXPECT_FLOAT_EQ(padding->top->GetDimension().Value(), HEADER_HEIGHT + HEADER_MARGIN_BOTTOM_PX);
}

// ===================== MeasureHeaderContainer =====================

/**
 * @tc.name: SideBarMeasureHeaderContainerIndex001
 * @tc.desc: MeasureHeaderContainer returns 0 when the header container is not a host child
 *           and returns the measured height when it is attached
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarMeasureHeaderContainerIndex001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    // Header container held by the pattern but not mounted to the host: index -1, height 0.
    auto unattached = ctx.CreateUnattachedNode("HeaderContainer");
    ctx.pattern->headerContainerNode_ = unattached;
    EXPECT_FLOAT_EQ(ctx.algo->MeasureHeaderContainer(ctx.layoutWrapper.get(), ctx.size), 0.0f);

    // Attached and visible: the measured container height is returned.
    auto header = ctx.AddChild("HeaderContainer", HEADER_HEIGHT);
    ctx.pattern->headerContainerNode_ = header.node;
    EXPECT_FLOAT_EQ(ctx.algo->MeasureHeaderContainer(ctx.layoutWrapper.get(), ctx.size), HEADER_HEIGHT);
}

/**
 * @tc.name: SideBarMeasureHeaderTitleBarRow001
 * @tc.desc: MeasureHeaderContainer writes the ideal size to the title bar row when present,
 *           and skips rows without a LinearLayoutProperty or a null row
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarMeasureHeaderTitleBarRow001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    auto header = ctx.AddChild("HeaderContainer", HEADER_HEIGHT);
    ctx.pattern->headerContainerNode_ = header.node;

    // Row node with a LinearLayoutProperty receives ideal size (contentWidth x row height).
    auto rowNode = FrameNode::GetOrCreateFrameNode("TitleBarRow", ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ctx.pattern->titleBarRowNode_ = rowNode;
    EXPECT_FLOAT_EQ(ctx.algo->MeasureHeaderContainer(ctx.layoutWrapper.get(), ctx.size), HEADER_HEIGHT);
    auto rowProp = rowNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(rowProp, nullptr);
    const auto& calcLayout = rowProp->GetCalcLayoutConstraint();
    ASSERT_NE(calcLayout, nullptr);
    ASSERT_TRUE(calcLayout->selfIdealSize.has_value());
    const auto& idealWidth = calcLayout->selfIdealSize->Width();
    ASSERT_TRUE(idealWidth.has_value());
    EXPECT_FLOAT_EQ(idealWidth->GetDimension().Value(), SIDEBAR_WIDTH - 2.0f * SIDEBAR_PADDING_PX);
    EXPECT_EQ(idealWidth->GetDimension().Unit(), DimensionUnit::PX);
    const auto& idealHeight = calcLayout->selfIdealSize->Height();
    ASSERT_TRUE(idealHeight.has_value());
    EXPECT_FLOAT_EQ(idealHeight->GetDimension().Value(), TITLE_BAR_ROW_HEIGHT_VP);
    EXPECT_EQ(idealHeight->GetDimension().Unit(), DimensionUnit::VP);

    // Row without a LinearLayoutProperty and a null row are skipped without side effects.
    ctx.pattern->titleBarRowNode_ = ctx.CreateUnattachedNode("TitleBarRowPlain");
    EXPECT_FLOAT_EQ(ctx.algo->MeasureHeaderContainer(ctx.layoutWrapper.get(), ctx.size), HEADER_HEIGHT);
    ctx.pattern->titleBarRowNode_ = nullptr;
    EXPECT_FLOAT_EQ(ctx.algo->MeasureHeaderContainer(ctx.layoutWrapper.get(), ctx.size), HEADER_HEIGHT);
}

// ===================== MeasureHeaderContainerMaskNode =====================

/**
 * @tc.name: SideBarMeasureHeaderMaskVisibility001
 * @tc.desc: Header masks are INVISIBLE for a zero header height or a disabled scroll effect,
 *           and stay unmeasured when the mask is not a host child
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarMeasureHeaderMaskVisibility001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    // Mask nodes held by the pattern but not mounted to the sidebar host.
    auto maskBlur = ctx.CreateUnattachedNode("HeaderMaskBlur");
    auto mask = ctx.CreateUnattachedNode("HeaderMask");
    ctx.pattern->headerContainerMaskBlurNode_ = maskBlur;
    ctx.pattern->headerContainerMaskNode_ = mask;
    auto showMasks = [&maskBlur, &mask]() {
        maskBlur->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
        mask->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    };

    // Zero header height: masks forced INVISIBLE even with the scroll effect enabled.
    showMasks();
    ctx.pattern->isScrollEffectEnabled_ = true;
    ctx.algo->MeasureHeaderContainerMaskNode(ctx.layoutWrapper.get(), ctx.size, 0.0f);
    EXPECT_EQ(maskBlur->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);
    EXPECT_EQ(mask->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);

    // Non-zero height with the effect disabled: masks stay INVISIBLE.
    showMasks();
    ctx.pattern->isScrollEffectEnabled_ = false;
    ctx.algo->MeasureHeaderContainerMaskNode(ctx.layoutWrapper.get(), ctx.size, HEADER_HEIGHT);
    EXPECT_EQ(mask->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);

    // Effect enabled but the mask is not a host child: VISIBLE without being measured.
    showMasks();
    ctx.pattern->isScrollEffectEnabled_ = true;
    ctx.algo->MeasureHeaderContainerMaskNode(ctx.layoutWrapper.get(), ctx.size, HEADER_HEIGHT);
    EXPECT_EQ(mask->GetLayoutProperty()->GetVisibilityValue(VisibleType::INVISIBLE), VisibleType::VISIBLE);
    EXPECT_FALSE(mask->GetLayoutProperty()->GetLayoutConstraint().has_value());
}

/**
 * @tc.name: SideBarMeasureHeaderMaskMeasure001
 * @tc.desc: Attached header masks become VISIBLE and are measured with the sidebar width and
 *           header height plus the extra mask height
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarMeasureHeaderMaskMeasure001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    auto maskBlur = ctx.AddChild("HeaderMaskBlur", 0.0f, false);
    auto mask = ctx.AddChild("HeaderMask", 0.0f, false);
    ctx.pattern->headerContainerMaskBlurNode_ = maskBlur.node;
    ctx.pattern->headerContainerMaskNode_ = mask.node;
    ctx.pattern->isScrollEffectEnabled_ = true;

    ctx.algo->MeasureHeaderContainerMaskNode(ctx.layoutWrapper.get(), ctx.size, HEADER_HEIGHT);
    EXPECT_EQ(mask.node->GetLayoutProperty()->GetVisibilityValue(VisibleType::INVISIBLE), VisibleType::VISIBLE);
    EXPECT_EQ(maskBlur.node->GetLayoutProperty()->GetVisibilityValue(VisibleType::INVISIBLE), VisibleType::VISIBLE);
    // Measured with full sidebar width and headerHeight + extra mask height.
    auto constraint = maskBlur.node->GetLayoutProperty()->GetLayoutConstraint();
    ASSERT_TRUE(constraint.has_value());
    EXPECT_FLOAT_EQ(constraint->selfIdealSize.Width().value_or(0.0f), SIDEBAR_WIDTH);
    EXPECT_FLOAT_EQ(constraint->selfIdealSize.Height().value_or(0.0f), HEADER_HEIGHT + MASK_EXTRA_HEIGHT_PX);
    constraint = mask.node->GetLayoutProperty()->GetLayoutConstraint();
    ASSERT_TRUE(constraint.has_value());
    EXPECT_FLOAT_EQ(constraint->selfIdealSize.Width().value_or(0.0f), SIDEBAR_WIDTH);
    EXPECT_FLOAT_EQ(constraint->selfIdealSize.Height().value_or(0.0f), HEADER_HEIGHT + MASK_EXTRA_HEIGHT_PX);
}

// ===================== MeasureBottomBarContainer =====================

/**
 * @tc.name: SideBarMeasureBottomBarContainer001
 * @tc.desc: MeasureBottomBarContainer returns 0 for an unattached or hidden container and the
 *           measured height for an attached visible one
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarMeasureBottomBarContainer001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    // Bottom bar container not a host child: index -1, height 0.
    auto unattached = ctx.CreateUnattachedNode("BottomBarContainer");
    ctx.pattern->bottomBarContainerNode_ = unattached;
    EXPECT_FLOAT_EQ(ctx.algo->MeasureBottomBarContainer(ctx.layoutWrapper.get(), ctx.size), 0.0f);

    // Attached and visible: the measured container height is returned.
    auto bottomBar = ctx.AddChild("BottomBarContainer", BOTTOM_BAR_HEIGHT);
    ctx.pattern->bottomBarContainerNode_ = bottomBar.node;
    EXPECT_FLOAT_EQ(ctx.algo->MeasureBottomBarContainer(ctx.layoutWrapper.get(), ctx.size), BOTTOM_BAR_HEIGHT);

    // Hidden container: treated as zero height.
    bottomBar.node->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    EXPECT_FLOAT_EQ(ctx.algo->MeasureBottomBarContainer(ctx.layoutWrapper.get(), ctx.size), 0.0f);
}

// ===================== MeasureBottomBarMaskNode =====================

/**
 * @tc.name: SideBarMeasureBottomMaskVisibility001
 * @tc.desc: Bottom masks are INVISIBLE for a zero bottom bar height or a disabled bottom bar
 *           scroll effect, and stay unmeasured when the mask is not a host child
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarMeasureBottomMaskVisibility001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    // Mask nodes held by the pattern but not mounted to the sidebar host.
    auto maskBlur = ctx.CreateUnattachedNode("BottomMaskBlur");
    auto mask = ctx.CreateUnattachedNode("BottomMask");
    ctx.pattern->bottomBarMaskBlurNode_ = maskBlur;
    ctx.pattern->bottomBarMaskNode_ = mask;
    auto showMasks = [&maskBlur, &mask]() {
        maskBlur->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
        mask->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    };

    // Zero bottom bar height: masks forced INVISIBLE even with the effect enabled.
    showMasks();
    ctx.pattern->isBottomBarScrollEffectEnabled_ = true;
    ctx.algo->MeasureBottomBarMaskNode(ctx.layoutWrapper.get(), ctx.size, 0.0f);
    EXPECT_EQ(maskBlur->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);
    EXPECT_EQ(mask->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);

    // Non-zero height with the effect disabled: masks stay INVISIBLE.
    showMasks();
    ctx.pattern->isBottomBarScrollEffectEnabled_ = false;
    ctx.algo->MeasureBottomBarMaskNode(ctx.layoutWrapper.get(), ctx.size, BOTTOM_BAR_HEIGHT);
    EXPECT_EQ(mask->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);

    // Effect enabled but the mask is not a host child: VISIBLE without being measured.
    showMasks();
    ctx.pattern->isBottomBarScrollEffectEnabled_ = true;
    ctx.algo->MeasureBottomBarMaskNode(ctx.layoutWrapper.get(), ctx.size, BOTTOM_BAR_HEIGHT);
    EXPECT_EQ(mask->GetLayoutProperty()->GetVisibilityValue(VisibleType::INVISIBLE), VisibleType::VISIBLE);
    EXPECT_FALSE(mask->GetLayoutProperty()->GetLayoutConstraint().has_value());
}

/**
 * @tc.name: SideBarMeasureBottomMaskMeasure001
 * @tc.desc: Attached bottom masks become VISIBLE and are measured with the sidebar width and
 *           bottom bar height plus the extra mask height
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarMeasureBottomMaskMeasure001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    auto maskBlur = ctx.AddChild("BottomMaskBlur", 0.0f, false);
    auto mask = ctx.AddChild("BottomMask", 0.0f, false);
    ctx.pattern->bottomBarMaskBlurNode_ = maskBlur.node;
    ctx.pattern->bottomBarMaskNode_ = mask.node;
    ctx.pattern->isBottomBarScrollEffectEnabled_ = true;

    ctx.algo->MeasureBottomBarMaskNode(ctx.layoutWrapper.get(), ctx.size, BOTTOM_BAR_HEIGHT);
    EXPECT_EQ(mask.node->GetLayoutProperty()->GetVisibilityValue(VisibleType::INVISIBLE), VisibleType::VISIBLE);
    EXPECT_EQ(maskBlur.node->GetLayoutProperty()->GetVisibilityValue(VisibleType::INVISIBLE), VisibleType::VISIBLE);
    // Measured with full sidebar width and bottomBarHeight + extra mask height.
    auto constraint = maskBlur.node->GetLayoutProperty()->GetLayoutConstraint();
    ASSERT_TRUE(constraint.has_value());
    EXPECT_FLOAT_EQ(constraint->selfIdealSize.Width().value_or(0.0f), SIDEBAR_WIDTH);
    EXPECT_FLOAT_EQ(constraint->selfIdealSize.Height().value_or(0.0f), BOTTOM_BAR_HEIGHT + MASK_EXTRA_HEIGHT_PX);
    constraint = mask.node->GetLayoutProperty()->GetLayoutConstraint();
    ASSERT_TRUE(constraint.has_value());
    EXPECT_FLOAT_EQ(constraint->selfIdealSize.Width().value_or(0.0f), SIDEBAR_WIDTH);
    EXPECT_FLOAT_EQ(constraint->selfIdealSize.Height().value_or(0.0f), BOTTOM_BAR_HEIGHT + MASK_EXTRA_HEIGHT_PX);
}

// ===================== MeasureTabList =====================

/**
 * @tc.name: SideBarMeasureTabList001
 * @tc.desc: MeasureTabList returns early without touching safe-area padding when the tab list
 *           is not a host child, and writes the fixed heights when it is attached
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarMeasureTabList001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    // Tab list not a host child: early return, no safe-area padding written.
    auto unattached = ctx.CreateUnattachedNode(V2::TABS_SIDE_BAR_TAB_LIST_TAG);
    ctx.pattern->tabListNode_ = unattached;
    ctx.algo->MeasureTabList(ctx.layoutWrapper.get(), ctx.size, HEADER_HEIGHT, BOTTOM_BAR_HEIGHT);
    EXPECT_EQ(unattached->GetLayoutProperty()->GetSafeAreaPaddingProperty(), nullptr);

    // Attached tab list: receives the fixed heights as safe-area padding.
    auto tabList = ctx.AddChild(V2::TABS_SIDE_BAR_TAB_LIST_TAG, 0.0f);
    ctx.pattern->tabListNode_ = tabList.node;
    ctx.algo->MeasureTabList(ctx.layoutWrapper.get(), ctx.size, HEADER_HEIGHT, BOTTOM_BAR_HEIGHT);
    auto padding = tabList.node->GetLayoutProperty()->GetSafeAreaPaddingProperty();
    ASSERT_NE(padding, nullptr);
    ASSERT_TRUE(padding->top.has_value());
    EXPECT_FLOAT_EQ(padding->top->GetDimension().Value(), HEADER_HEIGHT);
    ASSERT_TRUE(padding->bottom.has_value());
    EXPECT_FLOAT_EQ(padding->bottom->GetDimension().Value(), BOTTOM_BAR_HEIGHT);
}

// ===================== LayoutChild =====================

/**
 * @tc.name: SideBarLayoutChild001
 * @tc.desc: LayoutChild skips a child that is not a host child and applies the offset to an
 *           attached child
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarLayoutChild001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    // Child not a host child: offset is not applied.
    auto unattached = ctx.CreateUnattachedNode("HeaderContainer");
    auto geo = AceType::MakeRefPtr<GeometryNode>();
    auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(unattached, geo, unattached->GetLayoutProperty());
    wrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(nullptr));
    ctx.algo->LayoutChild(ctx.layoutWrapper.get(), ctx.sideBarNode, unattached, OffsetF(SIDEBAR_PADDING_PX, 24.0f));
    EXPECT_EQ(geo->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));

    // Attached child: the margin frame offset is applied.
    auto header = ctx.AddChild("HeaderContainer", HEADER_HEIGHT);
    ctx.algo->LayoutChild(ctx.layoutWrapper.get(), ctx.sideBarNode, header.node, OffsetF(SIDEBAR_PADDING_PX, 24.0f));
    EXPECT_EQ(header.wrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(SIDEBAR_PADDING_PX, 24.0f));
}

// ===================== Layout =====================

/**
 * @tc.name: SideBarLayoutPositions001
 * @tc.desc: Layout positions the header/tab list at the side padding origin and the bottom bar
 *           and its masks at the bottom of the sidebar
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarLayoutAlgoTddTestNg, SideBarLayoutPositions001, TestSize.Level1)
{
    SideBarAlgoCtx ctx;
    ctx.Build();
    auto header = ctx.AddChild("HeaderContainer", HEADER_HEIGHT);
    ctx.pattern->headerContainerNode_ = header.node;
    auto tabList = ctx.AddChild(V2::TABS_SIDE_BAR_TAB_LIST_TAG, 0.0f);
    ctx.pattern->tabListNode_ = tabList.node;
    auto bottomBar = ctx.AddChild("BottomBarContainer", BOTTOM_BAR_HEIGHT);
    ctx.pattern->bottomBarContainerNode_ = bottomBar.node;
    auto bottomMaskBlur = ctx.AddChild("BottomMaskBlur", 0.0f, false);
    ctx.pattern->bottomBarMaskBlurNode_ = bottomMaskBlur.node;
    auto bottomMask = ctx.AddChild("BottomMask", 0.0f, false);
    ctx.pattern->bottomBarMaskNode_ = bottomMask.node;

    ctx.algo->Layout(ctx.layoutWrapper.get());
    EXPECT_EQ(header.wrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(SIDEBAR_PADDING_PX, 0.0f));
    EXPECT_EQ(tabList.wrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(SIDEBAR_PADDING_PX, 0.0f));
    // Bottom bar sits at (padding, sidebarHeight - bottomBarHeight).
    EXPECT_EQ(bottomBar.wrapper->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(SIDEBAR_PADDING_PX, SIDEBAR_HEIGHT - BOTTOM_BAR_HEIGHT));
    // Masks sit at (0, sidebarHeight - bottomBarHeight - extra mask height).
    EXPECT_EQ(bottomMaskBlur.wrapper->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(0.0f, SIDEBAR_HEIGHT - BOTTOM_BAR_HEIGHT - MASK_EXTRA_HEIGHT_PX));
    EXPECT_EQ(bottomMask.wrapper->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(0.0f, SIDEBAR_HEIGHT - BOTTOM_BAR_HEIGHT - MASK_EXTRA_HEIGHT_PX));
}
} // namespace OHOS::Ace::NG
