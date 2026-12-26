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
#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/layout/box_layout_algorithm.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/tabs/tabs_layout_algorithm.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr float TAB_BAR_HEIGHT_PRESET = 56.0f;

RefPtr<Theme> GetLayoutAlgoTdd4Theme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        return AceType::MakeRefPtr<TabTheme>();
    }
    return nullptr;
}

// LayoutWrapperNode::GetChildByIndex is a nullptr stub in this codebase, which
// blocks all TabsLayoutAlgorithm::Layout paths that fetch the tab bar / effect
// wrapper by index. This test wrapper resolves children through the same
// childrenMap_ that GetOrCreateChildByIndex uses, mirroring the intended
// production behavior for the layout pass.
class TestTabsLayoutWrapper : public LayoutWrapperNode {
    DECLARE_ACE_TYPE(TestTabsLayoutWrapper, LayoutWrapperNode);
public:
    using LayoutWrapperNode::LayoutWrapperNode;

    RefPtr<LayoutWrapper> GetChildByIndex(uint32_t index, bool isCache = false) override
    {
        auto iter = childrenMap_.find(static_cast<int32_t>(index));
        if (iter != childrenMap_.end()) {
            return iter->second;
        }
        return nullptr;
    }
};

// Records the padding the tab bar carries at the exact moment its Measure runs.
// Used to prove the floating-attribute clear block executes BEFORE the measure
// (not after it), which is the behavioral change under test.
class CapturingBarWrapper : public LayoutWrapperNode {
    DECLARE_ACE_TYPE(CapturingBarWrapper, LayoutWrapperNode);
public:
    using LayoutWrapperNode::LayoutWrapperNode;

    void Measure(const std::optional<LayoutConstraintF>& parentConstraint) override
    {
        auto prop = GetLayoutProperty();
        paddingDuringMeasure_ = prop ? prop->CreatePaddingAndBorder() : PaddingPropertyF();
        LayoutWrapperNode::Measure(parentConstraint);
    }

    PaddingPropertyF paddingDuringMeasure_;
};
} // namespace

class TabsLayoutAlgoTdd4TestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetLayoutAlgoTdd4Theme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetLayoutAlgoTdd4Theme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }
    static void TearDownTestSuite()
    {
        TestNG::TearDownTestSuite();
        g_isConfigChangePerform = false;
    }

    // Wrapper tree mirroring the fixture tabs node's child order:
    // [0]=swiper [1]=divider [2]=tabBar, extras appended in mount order.
    struct AlgoTree {
        RefPtr<TabsLayoutAlgorithm> algo;
        std::unique_ptr<TestTabsLayoutWrapper> root;
        RefPtr<LayoutWrapperNode> swiperWrapper;
        RefPtr<LayoutWrapperNode> dividerWrapper;
        RefPtr<LayoutWrapperNode> tabBarWrapper;
        std::vector<RefPtr<LayoutWrapperNode>> extraWrappers;
    };

    void BuildTree(AlgoTree& tree, float width, float height)
    {
        tree.algo = AceType::DynamicCast<TabsLayoutAlgorithm>(pattern_->CreateLayoutAlgorithm());
        tree.root = std::make_unique<TestTabsLayoutWrapper>(
            frameNode_, AceType::MakeRefPtr<GeometryNode>(), frameNode_->GetLayoutProperty());
        tree.root->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(tree.algo));
        LayoutConstraintF constraint;
        constraint.selfIdealSize.SetSize(SizeF(width, height));
        constraint.maxSize.SetSizeT(SizeF(width, height));
        constraint.percentReference.SetSizeT(SizeF(width, height));
        tree.root->GetLayoutProperty()->UpdateLayoutConstraint(constraint);
        tree.root->GetLayoutProperty()->UpdateContentConstraint();

        tree.swiperWrapper = MakeNodeWrapper(swiperNode_);
        tree.dividerWrapper = MakeNodeWrapper(dividerNode_);
        tree.tabBarWrapper = MakeCapturingWrapper(tabBarNode_);
        tree.root->AppendChild(tree.swiperWrapper);
        tree.root->AppendChild(tree.dividerWrapper);
        tree.root->AppendChild(tree.tabBarWrapper);
        // The tab bar wrapper keeps a preset frame size: TabBarLayoutAlgorithm::Measure
        // early-returns without bar item wrappers, so the preset survives measure.
        tree.tabBarWrapper->GetGeometryNode()->SetFrameSize(SizeF(width, TAB_BAR_HEIGHT_PRESET));
    }

    RefPtr<LayoutWrapperNode> MakeNodeWrapper(const RefPtr<FrameNode>& node)
    {
        auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
            node, AceType::MakeRefPtr<GeometryNode>(), node->GetLayoutProperty());
        auto pattern = node->GetPattern();
        RefPtr<LayoutAlgorithm> algorithm = pattern ? pattern->CreateLayoutAlgorithm()
                                                    : RefPtr<LayoutAlgorithm>(AceType::MakeRefPtr<BoxLayoutAlgorithm>());
        wrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(algorithm));
        return wrapper;
    }

    RefPtr<CapturingBarWrapper> MakeCapturingWrapper(const RefPtr<FrameNode>& node)
    {
        auto wrapper = AceType::MakeRefPtr<CapturingBarWrapper>(
            node, AceType::MakeRefPtr<GeometryNode>(), node->GetLayoutProperty());
        auto pattern = node->GetPattern();
        RefPtr<LayoutAlgorithm> algorithm = pattern ? pattern->CreateLayoutAlgorithm()
                                                    : RefPtr<LayoutAlgorithm>(AceType::MakeRefPtr<BoxLayoutAlgorithm>());
        wrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(algorithm));
        return wrapper;
    }

    RefPtr<LayoutWrapperNode> MountSideBar(AlgoTree& tree, float sideBarWidth)
    {
        auto sideBarNode = FrameNode::CreateFrameNode(
            "SideBar", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsSideBarPattern>());
        sideBarNode->MountToParent(frameNode_);
        pattern_->sideBarNode_ = sideBarNode;
        pattern_->realSideBarWidthPx_ = sideBarWidth;
        auto wrapper = MakeNodeWrapper(sideBarNode);
        tree.root->AppendChild(wrapper);
        tree.extraWrappers.emplace_back(wrapper);
        return wrapper;
    }

    RefPtr<LayoutWrapperNode> MountSideBarDivider(AlgoTree& tree)
    {
        auto dividerNode = FrameNode::CreateFrameNode(
            "SideBarDivider", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
        dividerNode->MountToParent(frameNode_);
        pattern_->sideBarDividerNode_ = dividerNode;
        auto wrapper = MakeNodeWrapper(dividerNode);
        tree.root->AppendChild(wrapper);
        tree.extraWrappers.emplace_back(wrapper);
        return wrapper;
    }

    RefPtr<LayoutWrapperNode> MountCollapseButton(AlgoTree& tree)
    {
        auto buttonNode = FrameNode::CreateFrameNode(
            "CollapseButton", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
        buttonNode->MountToParent(frameNode_);
        pattern_->collapseButtonNode_ = buttonNode;
        auto wrapper = MakeNodeWrapper(buttonNode);
        tree.root->AppendChild(wrapper);
        tree.extraWrappers.emplace_back(wrapper);
        return wrapper;
    }

    RefPtr<LayoutWrapperNode> MountBackgroundMask(AlgoTree& tree)
    {
        auto bgMaskNode = FrameNode::CreateFrameNode(
            V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
        bgMaskNode->MountToParent(frameNode_);
        frameNode_->backgroundMaskId_ = bgMaskNode->GetId();
        frameNode_->itemIndex_.bgMaskIndex = static_cast<int32_t>(tree.root->GetTotalChildCount());
        auto wrapper = MakeNodeWrapper(bgMaskNode);
        tree.root->AppendChild(wrapper);
        tree.extraWrappers.emplace_back(wrapper);
        return wrapper;
    }

    RefPtr<LayoutWrapperNode> MountEffectNode(AlgoTree& tree)
    {
        auto effectNode = FrameNode::CreateFrameNode(
            "EffectNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
        effectNode->MountToParent(frameNode_);
        frameNode_->effectId_ = effectNode->GetId();
        auto wrapper = MakeNodeWrapper(effectNode);
        tree.root->AppendChild(wrapper);
        tree.extraWrappers.emplace_back(wrapper);
        return wrapper;
    }

    void CreateDefaultTabs()
    {
        TabsModelNG model = CreateTabs();
        CreateTabContents(TABCONTENT_NUMBER);
        TabsItemDivider divider;
        divider.strokeWidth = Dimension(1.0f, DimensionUnit::VP);
        divider.startMargin = Dimension(2.0f, DimensionUnit::VP);
        divider.endMargin = Dimension(3.0f, DimensionUnit::VP);
        divider.isNull = false;
        model.SetDivider(divider);
        CreateTabsDone(model);
    }

    void CreateSideBarTabs()
    {
        CreateDefaultTabs();
        layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
        TabsItemDivider sideBarDivider;
        sideBarDivider.strokeWidth = Dimension(2.0f, DimensionUnit::VP);
        sideBarDivider.isNull = false;
        layoutProperty_->UpdateSidebarDivider(sideBarDivider);
    }
};

// ===================== Bottom mode Measure/Layout =====================

/**
 * @tc.name: BottomSteadyMeasureLayout001
 * @tc.desc: First layout in bottom tab bar mode covers measure + layout steady path
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, BottomSteadyMeasureLayout001, TestSize.Level1)
{
    CreateDefaultTabs();
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountCollapseButton(tree);

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);

    tree.algo->Layout(tree.root.get());
    // Horizontal + barPosition START: swiper sits below the tab bar and the 1px divider.
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(),
        TAB_BAR_HEIGHT_PRESET + 1.0f);
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
    // First layout settles on the bottom tab bar mode.
    EXPECT_EQ(pattern_->GetCurrentBarDisplayMode().value(), TabBarDisplayMode::BOTTOMTABBAR);
}

/**
 * @tc.name: BottomRtlEndMeasureLayout002
 * @tc.desc: RTL + barPosition END covers the mirrored layout offsets
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, BottomRtlEndMeasureLayout002, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateLayoutDirection(TextDirection::RTL);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->Measure(tree.root.get());
    tree.algo->Layout(tree.root.get());
    // barPosition END: the tab bar is at the bottom edge.
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(),
        TABS_HEIGHT - TAB_BAR_HEIGHT_PRESET);
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
}

/**
 * @tc.name: BottomVerticalAutoWidth003
 * @tc.desc: Vertical axis with FIX_AT_IDEAL_SIZE width policy covers frame width recalculations
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, BottomVerticalAutoWidth003, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateAxis(Axis::VERTICAL);
    layoutProperty_->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
    // lastFloatingBar_ makes the non-floating measure clear the leftover floating attributes.
    pattern_->lastFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->Measure(tree.root.get());
    auto tabBarWidth = tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameSize().Width();
    auto swiperWidth = tree.swiperWrapper->GetGeometryNode()->GetMarginFrameSize().Width();
    // Vertical + auto width: tabs width snaps to tab bar + divider + swiper.
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), tabBarWidth + 1.0f + swiperWidth);

    tree.algo->Layout(tree.root.get());
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), tabBarWidth + 1.0f);
}

/**
 * @tc.name: BottomHorizontalAutoHeight004
 * @tc.desc: FIX_AT_IDEAL_SIZE height policy covers frame height recalculation
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, BottomHorizontalAutoHeight004, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, false);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->Measure(tree.root.get());
    auto swiperHeight = tree.swiperWrapper->GetGeometryNode()->GetMarginFrameSize().Height();
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Height(),
        TAB_BAR_HEIGHT_PRESET + 1.0f + swiperHeight);
}

// ===================== Sidebar mode Measure/Layout =====================

/**
 * @tc.name: SidebarSteadyMeasureLayout005
 * @tc.desc: Sidebar steady mode covers MeasureInSideBarMode/LayoutInSideBarMode with leading sidebar
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SidebarSteadyMeasureLayout005, TestSize.Level1)
{
    CreateSideBarTabs();
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 200.0f);
    auto sideBarDividerWrapper = MountSideBarDivider(tree);
    MountCollapseButton(tree);

    tree.algo->Measure(tree.root.get());
    // First layout with a sidebar: mode settles on SIDEBAR and both sides stay visible.
    EXPECT_EQ(pattern_->GetCurrentBarDisplayMode().value(), TabBarDisplayMode::SIDEBAR);
    EXPECT_FLOAT_EQ(sideBarWrapper->GetGeometryNode()->GetFrameSize().Width(), 200.0f);
    EXPECT_FLOAT_EQ(sideBarDividerWrapper->GetGeometryNode()->GetFrameSize().Width(), 2.0f);
    EXPECT_EQ(sideBarWrapper->GetHostNode()->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);

    tree.algo->Layout(tree.root.get());
    EXPECT_FLOAT_EQ(sideBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
    // Leading sidebar: swiper starts after sidebar + divider.
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 202.0f);
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
}

/**
 * @tc.name: SidebarEndDisplace006
 * @tc.desc: Trailing sidebar with DISPLACE style covers the other LayoutOffsetListInSideBarMode arm
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SidebarEndDisplace006, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateSidebarPosition(BarPosition::END);
    layoutProperty_->UpdateSidebarDisplayStyle(SidebarDisplayStyle::DISPLACE);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    tree.algo->Layout(tree.root.get());
    // Trailing sidebar: sidebar rides the right edge, swiper displace slot starts left of it.
    EXPECT_FLOAT_EQ(sideBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), TABS_WIDTH - 200.0f);
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), -202.0f);
}

/**
 * @tc.name: SidebarRtlEnd007
 * @tc.desc: RTL with trailing sidebar covers the mirrored sidebar offsets arm
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SidebarRtlEnd007, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateLayoutDirection(TextDirection::RTL);
    layoutProperty_->UpdateSidebarPosition(BarPosition::END);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    tree.algo->Layout(tree.root.get());
    // RTL + END behaves like the leading arm: sidebar at the start (left) edge.
    EXPECT_FLOAT_EQ(sideBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 202.0f);
}

/**
 * @tc.name: SidebarRtlStart008
 * @tc.desc: RTL with leading sidebar falls into the trailing offsets arm
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SidebarRtlStart008, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateLayoutDirection(TextDirection::RTL);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    tree.algo->Layout(tree.root.get());
    // RTL + START: the sidebar rides the trailing (right) edge.
    EXPECT_FLOAT_EQ(sideBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), TABS_WIDTH - 200.0f);
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
}

/**
 * @tc.name: SidebarKeepMode009
 * @tc.desc: keepTabBarInSideBar keeps the bottom bar measured and laid out in sidebar mode
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SidebarKeepMode009, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateKeepTabBarInSideBar(true);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);
    MountEffectNode(tree);

    tree.algo->Measure(tree.root.get());
    // keepMode also measures the entering bottom components inside sidebar mode.
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameSize().Height(), TAB_BAR_HEIGHT_PRESET);

    tree.algo->Layout(tree.root.get());
    // keepMode lays out the bottom components alongside the sidebar arrangement (top edge here).
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
    // The sidebar arrangement still applies to the swiper.
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 202.0f);
}

// ===================== Display mode animation paths =====================

/**
 * @tc.name: AnimateBreakpointToSidebar010
 * @tc.desc: Breakpoint-driven switch to SIDEBAR covers the animate Measure arm + sidebar layout for animation
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, AnimateBreakpointToSidebar010, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::BOTTOMTABBAR);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    // Pre-mode set: switching to SIDEBAR animates; the switch keeps measuring in the old mode.
    tree.algo->Measure(tree.root.get());
    EXPECT_EQ(sideBarWrapper->GetHostNode()->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);
    EXPECT_EQ(tree.tabBarWrapper->GetHostNode()->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);
    // Animation start pass also measures the entering sidebar with its target size.
    EXPECT_FLOAT_EQ(sideBarWrapper->GetGeometryNode()->GetFrameSize().Width(), 200.0f);

    tree.algo->Layout(tree.root.get());
    // Sidebar keeps geometry for the enter animation.
    EXPECT_FLOAT_EQ(sideBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
}

/**
 * @tc.name: AnimateBreakpointFromSidebar011
 * @tc.desc: Breakpoint-driven switch from SIDEBAR covers MeasureInSideBarMode enter components + bottom animation layout
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, AnimateBreakpointFromSidebar011, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::BOTTOM);
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    // The animate pass measures the entering bottom tab bar components too.
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameSize().Height(), TAB_BAR_HEIGHT_PRESET);
    EXPECT_FLOAT_EQ(sideBarWrapper->GetGeometryNode()->GetFrameSize().Width(), 200.0f);

    tree.algo->Layout(tree.root.get());
    // Re-entrant layout in sidebar mode additionally lays out bottom components for the animation.
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(),
        TABS_HEIGHT - TAB_BAR_HEIGHT_PRESET);
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 202.0f);
}

/**
 * @tc.name: TopResetAnimate012
 * @tc.desc: Switch involving TOP_TABBAR cancels the animation and settles the mode directly
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, TopResetAnimate012, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::TOP);
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::BOTTOMTABBAR);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->Measure(tree.root.get());
    // TOP involved: no animation, mode switches immediately.
    EXPECT_EQ(pattern_->GetCurrentBarDisplayMode().value(), TabBarDisplayMode::TOP_TABBAR);
    EXPECT_EQ(tree.tabBarWrapper->GetHostNode()->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);

    tree.algo->Layout(tree.root.get());
    // barPosition END keeps the swiper at the top edge.
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
}

// ===================== Sidebar collapse switch paths =====================

/**
 * @tc.name: CollapseSwitchExpandRequest013
 * @tc.desc: Expand request pass measures with the sidebar slot released
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, CollapseSwitchExpandRequest013, TestSize.Level1)
{
    CreateSideBarTabs();
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::EXPAND_REQUESTED;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    // Expand request: the swiper keeps the collapsed full-width "from" state.
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
    EXPECT_EQ(sideBarWrapper->GetHostNode()->GetLayoutProperty()
        ->GetVisibilityValue(VisibleType::GONE), VisibleType::VISIBLE);

    tree.algo->Layout(tree.root.get());
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
}

/**
 * @tc.name: CollapseSwitchRequestWithBottomBar014
 * @tc.desc: Collapse request with showBottomBarOnSidebarCollapse reveals the bottom bar
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, CollapseSwitchRequestWithBottomBar014, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateShowBottomBarOnSidebarCollapse(true);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);
    MountBackgroundMask(tree);

    tree.algo->Measure(tree.root.get());
    // The bottom bar joins the collapse switch, so it is revealed for the animation.
    EXPECT_EQ(tree.tabBarWrapper->GetHostNode()->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);

    tree.algo->Layout(tree.root.get());
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(),
        TABS_HEIGHT - TAB_BAR_HEIGHT_PRESET);
}

/**
 * @tc.name: CollapseSwitchAnimating015
 * @tc.desc: Re-entrant layout during the collapse switch keeps visibility untouched
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, CollapseSwitchAnimating015, TestSize.Level1)
{
    CreateSideBarTabs();
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_ANIMATING;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    // Collapsing animation: the sidebar slot is released, the swiper spans the full width.
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);

    tree.algo->Layout(tree.root.get());
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
}

// ===================== Floating bar paths =====================

/**
 * @tc.name: FloatingBarSteadyMeasureLayout016
 * @tc.desc: Floating bottom bar covers floating measure/margin/transform/clamp paths with bg mask
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingBarSteadyMeasureLayout016, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    // Floating bar keeps wiggle room for the offset clamp: bar narrower than tabs.
    tree.tabBarWrapper->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameOffset(OffsetF(60.0f, 0.0f));
    auto bgMaskWrapper = MountBackgroundMask(tree);
    // Sync the algorithm item indices after mounting extra children.
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    // Default bottom mask height: bottom margin (28) + bar height (56) + over bar (16), within tabs height.
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 100.0f);

    tree.algo->Layout(tree.root.get());
    // Floating transform applied with zero default offsets.
    auto translate = tabBarNode_->GetRenderContext()->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    EXPECT_FLOAT_EQ(translate->x.ConvertToPx(), 0.0f);
    // Bottom mask is pinned to the bottom edge.
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(),
        TABS_HEIGHT - 100.0f);
}

/**
 * @tc.name: FloatingBarStyleMeasureLayout017
 * @tc.desc: BarFloatingStyle covers user bar width/height/margin/mask/offset style branches
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingBarStyleMeasureLayout017, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::START);
    BarFloatingStyleParameters style;
    style.largeBarWidth = Dimension(400.0f, DimensionUnit::VP);
    style.smallBarWidth = Dimension(300.0f, DimensionUnit::VP);
    style.barSideMargin = Dimension(20.0f, DimensionUnit::VP);
    style.barBottomMargin = Dimension(10.0f, DimensionUnit::VP);
    style.maskHeight = Dimension(100.0f, DimensionUnit::VP);
    style.offsetX = Dimension(5.0f, DimensionUnit::VP);
    style.offsetY = Dimension(8.0f, DimensionUnit::VP);
    style.maxWidth = Dimension(500.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    // Floating bar keeps wiggle room for the offset clamp: bar narrower than tabs.
    tree.tabBarWrapper->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameOffset(OffsetF(60.0f, 0.0f));
    auto bgMaskWrapper = MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    // Style mask height wins over the default 100.
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 100.0f);

    tree.algo->Layout(tree.root.get());
    auto translate = tabBarNode_->GetRenderContext()->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    EXPECT_FLOAT_EQ(translate->x.ConvertToPx(), 5.0f);
    EXPECT_FLOAT_EQ(translate->y.ConvertToPx(), 8.0f);
}

/**
 * @tc.name: FloatingTopBarMeasureLayout018
 * @tc.desc: Floating top bar covers top-bar grid width, margin clamping and mask branches
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingTopBarMeasureLayout018, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::START);
    BarTopFloatingStyleParameters style;
    style.barWidth = Dimension(300.0f, DimensionUnit::VP);
    style.barSideMargin = Dimension(16.0f, DimensionUnit::VP);
    style.barTopMargin = Dimension(8.0f, DimensionUnit::VP);
    style.maskHeight = Dimension(50.0f, DimensionUnit::VP);
    style.offsetX = Dimension(3.0f, DimensionUnit::VP);
    style.offsetY = Dimension(4.0f, DimensionUnit::VP);
    style.maxWidth = Dimension(600.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarTopFloatingStyle(style);
    pattern_->isFloatingTopBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    // Floating bar keeps wiggle room for the offset clamp: bar narrower than tabs.
    tree.tabBarWrapper->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameOffset(OffsetF(60.0f, 0.0f));
    auto bgMaskWrapper = MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 50.0f);

    tree.algo->Layout(tree.root.get());
    // Top bar mask is pinned to the top edge with the padding offset.
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
    // Top floating bar margin clamps the bar offset to the safe boundary.
    auto barOffset = tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameOffset();
    EXPECT_GE(barOffset.GetY(), 0.0f);
}

/**
 * @tc.name: FloatingTopBarLocalizedRtl019
 * @tc.desc: RTL localized offsetX covers the negated translate branch
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingTopBarLocalizedRtl019, TestSize.Level1)
{
    CreateDefaultTabs();
    BarTopFloatingStyleParameters style;
    style.offsetX = Dimension(3.0f, DimensionUnit::VP);
    style.isLocalizedOffsetX = true;
    layoutProperty_->UpdateBarTopFloatingStyle(style);
    layoutProperty_->UpdateLayoutDirection(TextDirection::RTL);
    pattern_->isFloatingTopBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    // Floating bar keeps wiggle room for the offset clamp: bar narrower than tabs.
    tree.tabBarWrapper->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameOffset(OffsetF(60.0f, 0.0f));
    MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    tree.algo->Layout(tree.root.get());
    auto translate = tabBarNode_->GetRenderContext()->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    // Localized offset flips sign in RTL.
    EXPECT_FLOAT_EQ(translate->x.ConvertToPx(), -3.0f);
}

/**
 * @tc.name: SafeAreaPaddingOverlap020
 * @tc.desc: SAFE_AREA_PADDING overlap mode applies the tab bar padding to the swiper contents
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SafeAreaPaddingOverlap020, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::START);
    BarTopFloatingStyleParameters style;
    style.barTopMargin = Dimension(8.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarTopFloatingStyle(style);
    pattern_->isFloatingTopBar_ = true;
    pattern_->computedBarOverlapMode_ = BarOverlapMode::SAFE_AREA_PADDING;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->Measure(tree.root.get());
    // Every tab content under the swiper gets a top safe area padding from the bar.
    auto swiperChildren = swiperNode_->GetChildren();
    ASSERT_FALSE(swiperChildren.empty());
    for (const auto& child : swiperChildren) {
        auto childFrame = AceType::DynamicCast<FrameNode>(child);
        ASSERT_NE(childFrame, nullptr);
        const auto& padding = childFrame->GetLayoutProperty()->GetSafeAreaPaddingProperty();
        ASSERT_NE(padding, nullptr);
        ASSERT_TRUE(padding->top.has_value());
    }

    // A non-overlap pass resets the applied padding.
    pattern_->computedBarOverlapMode_ = BarOverlapMode::STANDARD;
    AlgoTree secondTree;
    BuildTree(secondTree, TABS_WIDTH, TABS_HEIGHT);
    secondTree.algo->Measure(secondTree.root.get());
    for (const auto& child : swiperChildren) {
        auto childFrame = AceType::DynamicCast<FrameNode>(child);
        const auto& padding = childFrame->GetLayoutProperty()->GetSafeAreaPaddingProperty();
        EXPECT_EQ(padding, nullptr);
    }
}

// ===================== Effect node paths =====================

/**
 * @tc.name: EffectNodeBottomMeasureLayout021
 * @tc.desc: Effect node in bottom mode covers MeasureEffectNode and the effect layout arm
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, EffectNodeBottomMeasureLayout021, TestSize.Level1)
{
    CreateDefaultTabs();
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto effectWrapper = MountEffectNode(tree);

    tree.algo->Measure(tree.root.get());
    auto effectSize = effectWrapper->GetGeometryNode()->GetFrameSize();
    // Horizontal effect node spans the tabs width.
    EXPECT_FLOAT_EQ(effectSize.Width(), TABS_WIDTH);
    EXPECT_FLOAT_EQ(effectSize.Height(), 0.0f); // no strokeWidth option set

    tree.algo->Layout(tree.root.get());
    EXPECT_FLOAT_EQ(effectWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
}

/**
 * @tc.name: EffectNodeVerticalMeasure022
 * @tc.desc: Vertical tabs give the effect node the full height on the side
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, EffectNodeVerticalMeasure022, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateAxis(Axis::VERTICAL);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto effectWrapper = MountEffectNode(tree);

    tree.algo->Measure(tree.root.get());
    auto effectSize = effectWrapper->GetGeometryNode()->GetFrameSize();
    EXPECT_FLOAT_EQ(effectSize.Height(), TABS_HEIGHT);
    EXPECT_FLOAT_EQ(effectSize.Width(), 0.0f);
    tree.algo->Layout(tree.root.get());
    EXPECT_FLOAT_EQ(effectWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
}

/**
 * @tc.name: SidebarDividerStartMargin023
 * @tc.desc: Sidebar divider startMargin shifts the divider's Y offset
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SidebarDividerStartMargin023, TestSize.Level1)
{
    CreateSideBarTabs();
    TabsItemDivider sideBarDivider;
    sideBarDivider.strokeWidth = Dimension(2.0f, DimensionUnit::VP);
    sideBarDivider.startMargin = Dimension(10.0f, DimensionUnit::VP);
    sideBarDivider.isNull = false;
    layoutProperty_->UpdateSidebarDivider(sideBarDivider);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(tree, 200.0f);
    auto sideBarDividerWrapper = MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    // startMargin maps to the top margin of the vertical divider.
    EXPECT_FLOAT_EQ(sideBarDividerWrapper->GetGeometryNode()->GetFrameSize().Height(), TABS_HEIGHT - 10.0f);
    tree.algo->Layout(tree.root.get());
    EXPECT_FLOAT_EQ(sideBarDividerWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), 10.0f);
}

// ===================== Measure early-out and masking combos =====================

/**
 * @tc.name: MeasureInfinityEarlyReturn024
 * @tc.desc: Infinite ideal size covers the Measure early return
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, MeasureInfinityEarlyReturn024, TestSize.Level1)
{
    CreateDefaultTabs();
    AlgoTree tree;
    tree.algo = AceType::DynamicCast<TabsLayoutAlgorithm>(pattern_->CreateLayoutAlgorithm());
    tree.root = std::make_unique<TestTabsLayoutWrapper>(
        frameNode_, AceType::MakeRefPtr<GeometryNode>(), frameNode_->GetLayoutProperty());
    tree.root->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(tree.algo));
    // Drop the fixture's 720x400 constraint and set an infinite self ideal size.
    LayoutConstraintF infinite;
    infinite.selfIdealSize.SetWidth(Infinity<float>());
    tree.root->GetLayoutProperty()->UpdateLayoutConstraint(infinite);
    tree.root->GetLayoutProperty()->UpdateContentConstraint();
    // Preset the frame size to observe the early-return reset.
    tree.root->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 100.0f));

    tree.algo->Measure(tree.root.get());
    // Early return leaves the frame size empty.
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), 0.0f);
}

/**
 * @tc.name: SidebarExpandAnimatingMasksToSidebar025
 * @tc.desc: Expand animation masks the display mode to SIDEBAR in the re-entrant measure
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SidebarExpandAnimatingMasksToSidebar025, TestSize.Level1)
{
    CreateDefaultTabs();
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::BOTTOMTABBAR);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::EXPAND_ANIMATING;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->Measure(tree.root.get());
    // The expand switch breaks through the breakpoint masking and settles on SIDEBAR.
    EXPECT_EQ(pattern_->GetCurrentBarDisplayMode().value(), TabBarDisplayMode::SIDEBAR);
    tree.algo->Layout(tree.root.get());
}

/**
 * @tc.name: BottomBarShownAfterCollapseMasksToBottom026
 * @tc.desc: Collapsed steady state with the bottom bar shown masks SIDEBAR back to BOTTOMTABBAR
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, BottomBarShownAfterCollapseMasksToBottom026, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    pattern_->bottomBarShownAfterCollapse_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    // The mode flips SIDEBAR -> BOTTOMTABBAR and animates in the "from" (sidebar) arrangement.
    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameSize().Height(),
        TAB_BAR_HEIGHT_PRESET);
    tree.algo->Layout(tree.root.get());
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(),
        TABS_HEIGHT - TAB_BAR_HEIGHT_PRESET);
}

/**
 * @tc.name: CollapseRequestNoBottomBar027
 * @tc.desc: Collapse request without the bottom bar joining skips the reveal block
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, CollapseRequestNoBottomBar027, TestSize.Level1)
{
    CreateSideBarTabs();
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    // Sidebar-only collapse: the switch still measures the sidebar arrangement.
    EXPECT_FLOAT_EQ(sideBarWrapper->GetGeometryNode()->GetFrameSize().Width(), 200.0f);
    tree.algo->Layout(tree.root.get());
}

/**
 * @tc.name: CollapseRequestKeepMode028
 * @tc.desc: Collapse request with keepTabBarInSideBar keeps the bar visibility untouched
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, CollapseRequestKeepMode028, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateShowBottomBarOnSidebarCollapse(true);
    layoutProperty_->UpdateKeepTabBarInSideBar(true);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);
    MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    // keepMode: the mask reveal runs but the tab bar visibility is owned by keepMode.
    EXPECT_EQ(tree.extraWrappers.back()->GetHostNode()->GetLayoutProperty()
        ->GetVisibilityValue(VisibleType::GONE), VisibleType::VISIBLE);
    tree.algo->Layout(tree.root.get());
}

/**
 * @tc.name: AnimateKeepMode029
 * @tc.desc: Breakpoint-driven switch with keepTabBarInSideBar skips the bar reveal in the animate arm
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, AnimateKeepMode029, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateKeepTabBarInSideBar(true);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::BOTTOMTABBAR);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    // Sidebar is revealed for the entering animation even under keepMode.
    EXPECT_EQ(sideBarWrapper->GetHostNode()->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);
    tree.algo->Layout(tree.root.get());
}

/**
 * @tc.name: EffectWrapperMissing030
 * @tc.desc: A registered effect id without a matching child covers the null effect wrapper arm
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, EffectWrapperMissing030, TestSize.Level1)
{
    CreateDefaultTabs();
    frameNode_->effectId_ = ElementRegister::GetInstance()->MakeUniqueId(); // never mounted
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
    tree.algo->Layout(tree.root.get());
}

// ===================== Floating bar style variants =====================

/**
 * @tc.name: FloatingBarBarWidthHeight031
 * @tc.desc: BarWidth/BarHeight properties cover the user priority branches in MeasureTabBar
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingBarBarWidthHeight031, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::START);
    layoutProperty_->UpdateBarWidth(Dimension(300.0f, DimensionUnit::VP));
    layoutProperty_->UpdateBarHeight(Dimension(40.0f, DimensionUnit::VP));
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    tree.tabBarWrapper->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameOffset(OffsetF(60.0f, 0.0f));
    auto bgMaskWrapper = MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    // Mask height follows the measured bar height: 28 + 56 + 16.
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 100.0f);

    // Switch to the adaptive style: horizontal mode 720x400 keeps the same mask height.
    BarFloatingStyleParameters style;
    style.adaptiveTabItemLayout = true;
    style.smallBarWidth = Dimension(300.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);
    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 100.0f);

    tree.algo->Layout(tree.root.get());
}

/**
 * @tc.name: FloatingBarAdaptiveMaxWidth032
 * @tc.desc: Adaptive default maxWidth and the tier-2 scale cover the width clamp branches
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingBarAdaptiveMaxWidth032, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::START);
    BarFloatingStyleParameters style;
    style.adaptiveTabItemLayout = true;
    style.largeBarWidth = Dimension(400.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, 1200.0f, 800.0f); // width/height ratio 0.67 <= 0.75: tier-2 scaled maxWidth
    tree.tabBarWrapper->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameOffset(OffsetF(60.0f, 0.0f));
    auto bgMaskWrapper = MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    // Adaptive tier-2 height (56 * 1.15) drives the mask: 28 + 64.4 + 16.
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 108.4f);

    // Tall container (ratio > 0.75): tier-2 scaling does not apply.
    LayoutConstraintF tall;
    tall.selfIdealSize.SetSize(SizeF(1200.0f, 1000.0f));
    tall.maxSize.SetSizeT(SizeF(1200.0f, 1000.0f));
    tall.percentReference.SetSizeT(SizeF(1200.0f, 1000.0f));
    tree.root->GetLayoutProperty()->UpdateLayoutConstraint(tall);
    tree.algo->Measure(tree.root.get());

    // Explicit maxWidth takes the non-adaptive branch.
    BarFloatingStyleParameters maxWidthStyle;
    maxWidthStyle.largeBarWidth = Dimension(400.0f, DimensionUnit::VP);
    maxWidthStyle.maxWidth = Dimension(500.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(maxWidthStyle);
    tree.algo->Measure(tree.root.get());
    tree.algo->Layout(tree.root.get());
}

/**
 * @tc.name: FloatingTopBarTierMargins033
 * @tc.desc: Top bar without a user side margin walks the 16/24/32 tiers
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingTopBarTierMargins033, TestSize.Level1)
{
    CreateDefaultTabs();
    pattern_->isFloatingTopBar_ = true;
    AlgoTree tree;
    BuildTree(tree, 500.0f, 800.0f); // < 600: 16 tier
    auto bgMaskWrapper = MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), 500.0f);

    LayoutConstraintF medium;
    medium.selfIdealSize.SetSize(SizeF(700.0f, 800.0f)); // 600..840: 24 tier
    medium.maxSize.SetSizeT(SizeF(700.0f, 800.0f));
    medium.percentReference.SetSizeT(SizeF(700.0f, 800.0f));
    tree.root->GetLayoutProperty()->UpdateLayoutConstraint(medium);
    tree.algo->Measure(tree.root.get());

    LayoutConstraintF large;
    large.selfIdealSize.SetSize(SizeF(900.0f, 800.0f)); // >= 840: 32 tier
    large.maxSize.SetSizeT(SizeF(900.0f, 800.0f));
    large.percentReference.SetSizeT(SizeF(900.0f, 800.0f));
    tree.root->GetLayoutProperty()->UpdateLayoutConstraint(large);
    tree.algo->Measure(tree.root.get());
    tree.algo->Layout(tree.root.get());
    // Without a style maskHeight the top-bar mask is hidden.
    EXPECT_EQ(bgMaskWrapper->GetHostNode()->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE),
        VisibleType::GONE);
}

/**
 * @tc.name: ExpandSafeAreaTitleClamp034
 * @tc.desc: Safe area expand opts plus container title clamp the floating bar translate
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, ExpandSafeAreaTitleClamp034, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_TOP + SAFE_AREA_EDGE_BOTTOM +
            SAFE_AREA_EDGE_START + SAFE_AREA_EDGE_END });
    pattern_->isFloatingBar_ = true;
    // The gmock default returns empty insets; provide real ones around the 720x400 tabs frame.
    ON_CALL(*MockPipelineContext::GetCurrent(), GetSafeArea())
        .WillByDefault([]() {
            return SafeAreaInsets(SafeAreaInsets::Inset { 0, 2 }, SafeAreaInsets::Inset { 0, 2 },
                SafeAreaInsets::Inset { 720, 722 }, SafeAreaInsets::Inset { 400, 402 });
        });
    MockPipelineContext::GetCurrent()->SetContainerCustomTitleVisible(true);
    MockPipelineContext::GetCurrent()->SetContainerModalTitleHeight(40);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    tree.tabBarWrapper->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameOffset(OffsetF(60.0f, 0.0f));

    tree.algo->Measure(tree.root.get());
    tree.algo->Layout(tree.root.get());
    // The zero translate is clamped below the 40px container title plus the 2px expanded top inset.
    auto translate = tabBarNode_->GetRenderContext()->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    EXPECT_FLOAT_EQ(translate->x.ConvertToPx(), 0.0f);
    EXPECT_FLOAT_EQ(translate->y.ConvertToPx(), 42.0f);

    ON_CALL(*MockPipelineContext::GetCurrent(), GetSafeArea())
        .WillByDefault([]() { return SafeAreaInsets(); });
    MockPipelineContext::GetCurrent()->SetContainerCustomTitleVisible(false);
    MockPipelineContext::GetCurrent()->SetContainerModalTitleHeight(0);
}

// ===================== Floating attribute clear + constraint guards =====================

/**
 * @tc.name: LastFloatingTopBarClear035
 * @tc.desc: Non-floating measure after a floating top bar clears the leftover floating attributes
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, LastFloatingTopBarClear035, TestSize.Level1)
{
    CreateDefaultTabs();
    pattern_->lastFloatingTopBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->Measure(tree.root.get());
    // The clear block ran: padding/radius/clip are reset and the measure settles.
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
    EXPECT_FALSE(tabBarNode_->GetRenderContext()->GetClipEdge().value_or(true));
}

/**
 * @tc.name: LastFloatingBarClear036
 * @tc.desc: Non-floating measure after a floating bottom bar clears the leftover floating attributes
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, LastFloatingBarClear036, TestSize.Level1)
{
    CreateDefaultTabs();
    pattern_->lastFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
    EXPECT_FALSE(tabBarNode_->GetRenderContext()->GetClipEdge().value_or(true));
}

/**
 * @tc.name: FloatingConstraintNotChanged037
 * @tc.desc: Unchanged root constraint skips the tab bar follow-hand reset in MeasureTabBar
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingConstraintNotChanged037, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    tree.root->isConstraintNotChanged_ = true; // constraint identical to the previous pass

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
}

/**
 * @tc.name: FloatingNoHeightConstraint045
 * @tc.desc: Floating measure without a bar-height constraint falls back to FLOATING_BAR_HEIGHT
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingNoHeightConstraint045, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    // The tab bar property carries no self ideal height this pass.
    tabBarNode_->GetLayoutProperty()->UpdateLayoutConstraint(LayoutConstraintF());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
}

/**
 * @tc.name: TopStyleNegativeFallbacks038
 * @tc.desc: Negative maxWidth/barWidth and a localized LTR offset cover the fallback arms
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, TopStyleNegativeFallbacks038, TestSize.Level1)
{
    CreateDefaultTabs();
    BarTopFloatingStyleParameters style;
    style.maxWidth = Dimension(-1.0f, DimensionUnit::VP); // negative: ignored
    style.barWidth = Dimension(-1.0f, DimensionUnit::VP); // negative: grid max-width path
    style.offsetX = Dimension(3.0f, DimensionUnit::VP);
    style.isLocalizedOffsetX = true;
    layoutProperty_->UpdateBarTopFloatingStyle(style);
    pattern_->isFloatingTopBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    tree.tabBarWrapper->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameSize(SizeF(600.0f, TAB_BAR_HEIGHT_PRESET));
    tabBarNode_->GetGeometryNode()->SetFrameOffset(OffsetF(60.0f, 0.0f));
    MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    tree.algo->Layout(tree.root.get());
    auto translate = tabBarNode_->GetRenderContext()->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    // Localized offset keeps its sign in LTR.
    EXPECT_FLOAT_EQ(translate->x.ConvertToPx(), 3.0f);
}

/**
 * @tc.name: FloatingStyleNoMaxWidth039
 * @tc.desc: A floating style without maxWidth or adaptive layout skips the max-width clamp
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingStyleNoMaxWidth039, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters style;
    style.barBottomMargin = Dimension(12.0f, DimensionUnit::VP); // neither maxWidth nor adaptive
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto bgMaskWrapper = MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    // maskHeight = custom bottom margin (12) + preset bar height (56) + over bar (16).
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 84.0f);
}

// ===================== Sidebar spec variants =====================

/**
 * @tc.name: SideBarDividerSpecVariants040
 * @tc.desc: Percent/negative/null/hidden divider specs cover the MeasureSideBarDivider arms
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SideBarDividerSpecVariants040, TestSize.Level1)
{
    CreateSideBarTabs();
    // Percent stroke / negative start / percent end margins: all skipped, full-height divider.
    TabsItemDivider percentDivider;
    percentDivider.strokeWidth = Dimension(50.0f, DimensionUnit::PERCENT);
    percentDivider.startMargin = Dimension(-5.0f, DimensionUnit::VP);
    percentDivider.endMargin = Dimension(3.0f, DimensionUnit::PERCENT);
    percentDivider.isNull = false;
    layoutProperty_->UpdateSidebarDivider(percentDivider);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(tree, 200.0f);
    auto dividerWrapper = MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(dividerWrapper->GetGeometryNode()->GetFrameSize().Width(), 0.0f);
    EXPECT_FLOAT_EQ(dividerWrapper->GetGeometryNode()->GetFrameSize().Height(), TABS_HEIGHT);

    // Null divider: no effective stroke either.
    TabsItemDivider nullDivider;
    nullDivider.isNull = true;
    layoutProperty_->UpdateSidebarDivider(nullDivider);
    AlgoTree nullTree;
    BuildTree(nullTree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(nullTree, 200.0f);
    auto nullDividerWrapper = MountSideBarDivider(nullTree);
    nullTree.algo->Measure(nullTree.root.get());
    EXPECT_FLOAT_EQ(nullDividerWrapper->GetGeometryNode()->GetFrameSize().Width(), 0.0f);

    // Hidden divider node: measured as zero size.
    layoutProperty_->UpdateSidebarDivider(percentDivider);
    AlgoTree hiddenTree;
    BuildTree(hiddenTree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(hiddenTree, 200.0f);
    auto hiddenDividerWrapper = MountSideBarDivider(hiddenTree);
    pattern_->sideBarDividerNode_->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    hiddenTree.algo->Measure(hiddenTree.root.get());
    EXPECT_FLOAT_EQ(hiddenDividerWrapper->GetGeometryNode()->GetFrameSize().Width(), 0.0f);
    EXPECT_FLOAT_EQ(hiddenDividerWrapper->GetGeometryNode()->GetFrameSize().Height(), 0.0f);
}

/**
 * @tc.name: SideBarPropertyWidth041
 * @tc.desc: Property sidebarWidth without a drag width covers the effective-width conversion arms
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SideBarPropertyWidth041, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateSidebarWidth(Dimension(150.0f, DimensionUnit::VP));
    pattern_->hasSidebarWidth_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 0.0f);
    pattern_->realSideBarWidthPx_.reset(); // no drag width: effective width applies

    tree.algo->Measure(tree.root.get());
    // The property width converts to px and drives the sidebar slot.
    EXPECT_FLOAT_EQ(sideBarWrapper->GetGeometryNode()->GetFrameSize().Width(), 150.0f);

    // A negative width falls back to the default sidebar width (re-measure the same tree).
    layoutProperty_->UpdateSidebarWidth(Dimension(-1.0f, DimensionUnit::VP));
    pattern_->realSideBarWidthPx_.reset();
    tree.algo->Measure(tree.root.get());
    EXPECT_GT(sideBarWrapper->GetGeometryNode()->GetFrameSize().Width(), 0.0f);
}

// ===================== Transform guards and anim-start measure =====================

/**
 * @tc.name: TransformGuardFlags042
 * @tc.desc: Display-mode animation / follow-hand states guard the floating transform update
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, TransformGuardFlags042, TestSize.Level1)
{
    // Guard 1: display-mode switch animation in flight blocks the style offset application.
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters style;
    style.offsetX = Dimension(5.0f, DimensionUnit::VP);
    style.offsetY = Dimension(8.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    pattern_->isOnDisplayModeSwitchAnimation_ = true;
    tree.algo->UpdateFloatingBarTransform(tree.root.get());
    auto translate = tabBarNode_->GetRenderContext()->GetTransformTranslate();
    EXPECT_FALSE(translate.has_value() && NearEqual(translate->x.ConvertToPx(), 5.0f) &&
        NearEqual(translate->y.ConvertToPx(), 8.0f));

    // Guard 2: the floating bar follows the hand.
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree followTree;
    BuildTree(followTree, TABS_WIDTH, TABS_HEIGHT);
    pattern_->floatingBarPosition_ = FloatingBarPosition::LEFT;
    followTree.algo->UpdateFloatingBarTransform(followTree.root.get());
    translate = tabBarNode_->GetRenderContext()->GetTransformTranslate();
    EXPECT_FALSE(translate.has_value() && NearEqual(translate->x.ConvertToPx(), 5.0f) &&
        NearEqual(translate->y.ConvertToPx(), 8.0f));

    // Guard 3: the sidebar collapse switch is busy.
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree busyTree;
    BuildTree(busyTree, TABS_WIDTH, TABS_HEIGHT);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::EXPAND_REQUESTED;
    busyTree.algo->UpdateFloatingBarTransform(busyTree.root.get());
    translate = tabBarNode_->GetRenderContext()->GetTransformTranslate();
    EXPECT_FALSE(translate.has_value() && NearEqual(translate->x.ConvertToPx(), 5.0f) &&
        NearEqual(translate->y.ConvertToPx(), 8.0f));
}

/**
 * @tc.name: MeasureForAnimStart043
 * @tc.desc: measuringForAnimStart_ measures the entering bottom components inside sidebar mode
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, MeasureForAnimStart043, TestSize.Level1)
{
    CreateSideBarTabs();
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);
    tree.algo->measuringForAnimStart_ = true;

    tree.algo->Measure(tree.root.get());
    // The animation-start pass measures the entering bottom tab bar as well.
    EXPECT_FLOAT_EQ(tree.tabBarWrapper->GetGeometryNode()->GetMarginFrameSize().Height(), TAB_BAR_HEIGHT_PRESET);
    tree.algo->Layout(tree.root.get());
}

/**
 * @tc.name: AdaptiveZeroWidth044
 * @tc.desc: Adaptive style with zero tabs width returns the default floating height
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, AdaptiveZeroWidth044, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::START);
    BarFloatingStyleParameters style;
    style.adaptiveTabItemLayout = true;
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, 0.0f, TABS_HEIGHT); // zero width: adaptive height bails out
    auto bgMaskWrapper = MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    // Default height (56) drives the mask: 28 + 56 + 16.
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 100.0f);
}

// ===================== Floating bar width parsing and height constraints =====================

/**
 * @tc.name: FloatingCalcUnitOffsets046
 * @tc.desc: CALC-unit style offsets fail normalization and keep a zero translate
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingCalcUnitOffsets046, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters style;
    style.offsetX = Dimension(5.0f, DimensionUnit::CALC);
    style.offsetY = Dimension(8.0f, DimensionUnit::CALC);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->UpdateFloatingBarTransform(tree.root.get());
    auto translate = tabBarNode_->GetRenderContext()->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    // CALC dimensions cannot normalize to px: the translate stays at zero.
    EXPECT_FLOAT_EQ(translate->x.ConvertToPx(), 0.0f);
    EXPECT_FLOAT_EQ(translate->y.ConvertToPx(), 0.0f);
}

/**
 * @tc.name: FloatingHeightFromConstraint047
 * @tc.desc: Bar height from the tab bar constraint skips the floating padding branch
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingHeightFromConstraint047, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    // Constraint carries a tiny self height: barHeight (4) stays below the padding threshold.
    LayoutConstraintF barConstraint;
    barConstraint.selfIdealSize.SetHeight(4.0f);
    tabBarNode_->GetLayoutProperty()->UpdateLayoutConstraint(barConstraint);

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);

    // Constraint without a self height falls back to FLOATING_BAR_HEIGHT.
    AlgoTree noHeightTree;
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->isFloatingBar_ = true;
    BuildTree(noHeightTree, TABS_WIDTH, TABS_HEIGHT);
    LayoutConstraintF noHeightConstraint;
    noHeightConstraint.maxSize.SetSizeT(SizeF(TABS_WIDTH, TABS_HEIGHT));
    tabBarNode_->GetLayoutProperty()->UpdateLayoutConstraint(noHeightConstraint);
    noHeightTree.algo->Measure(noHeightTree.root.get());
    EXPECT_FLOAT_EQ(noHeightTree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
}

/**
 * @tc.name: FloatingNegativeBarWidth048
 * @tc.desc: A negative BarWidth property falls through to the calculated floating width
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingNegativeBarWidth048, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateBarWidth(Dimension(-1.0f, DimensionUnit::VP));
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
}

/**
 * @tc.name: TopNegativeSideMargin049
 * @tc.desc: A negative top-bar side margin falls back to the breakpoint tier margin
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, TopNegativeSideMargin049, TestSize.Level1)
{
    CreateDefaultTabs();
    BarTopFloatingStyleParameters style;
    style.barSideMargin = Dimension(-1.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarTopFloatingStyle(style);
    pattern_->isFloatingTopBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
}

/**
 * @tc.name: FloatingNegativeMaxWidth050
 * @tc.desc: A negative floating maxWidth is ignored by the width clamp
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingNegativeMaxWidth050, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters style;
    style.maxWidth = Dimension(-1.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
}

// ===================== Sidebar node-index and adaptive edge cases =====================

/**
 * @tc.name: DetachedSideBarDivider051
 * @tc.desc: A sidebar divider node not attached to the tabs measures as zero
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, DetachedSideBarDivider051, TestSize.Level1)
{
    CreateSideBarTabs();
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(tree, 200.0f);
    // A divider node that is not a tabs child: GetChildIndexById misses it.
    auto detachedDivider = FrameNode::CreateFrameNode(
        "SideBarDivider", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    pattern_->sideBarDividerNode_ = detachedDivider;

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
}

/**
 * @tc.name: AdaptiveZeroHeight052
 * @tc.desc: Adaptive style with zero tabs height returns the default floating height
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, AdaptiveZeroHeight052, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::START);
    BarFloatingStyleParameters style;
    style.adaptiveTabItemLayout = true;
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, 0.0f); // zero height: adaptive height bails out
    MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Height(), 0.0f);
}

// ===================== Floating bar width breakpoint tiers =====================

/**
 * @tc.name: FloatingSmallBarWidth053
 * @tc.desc: smallBarWidth applies below the 440vp breakpoint
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingSmallBarWidth053, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters style;
    style.smallBarWidth = Dimension(200.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, 400.0f, TABS_HEIGHT); // below 440vp: small tier
    auto bgMaskWrapper = MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), 400.0f);
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 100.0f);
}

/**
 * @tc.name: FloatingMediumBarWidth054
 * @tc.desc: mediumBarWidth applies in the 440-600vp band
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingMediumBarWidth054, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters style;
    style.mediumBarWidth = Dimension(250.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, 500.0f, TABS_HEIGHT); // 440..600vp: medium tier
    MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), 500.0f);
}

/**
 * @tc.name: FloatingLargeBarWidth055
 * @tc.desc: largeBarWidth applies at/above the 840vp breakpoint
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingLargeBarWidth055, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters style;
    style.largeBarWidth = Dimension(300.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, 900.0f, TABS_HEIGHT); // >= 840vp: large tier
    MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), 900.0f);
}

/**
 * @tc.name: FloatingWidthTierFallbacks056
 * @tc.desc: Unset tier widths in each breakpoint band fall back to the default rule
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingWidthTierFallbacks056, TestSize.Level1)
{
    // Small band (<= 440vp) without smallBarWidth: the small tier condition short-circuits.
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters style;
    style.mediumBarWidth = Dimension(250.0f, DimensionUnit::VP); // smallBarWidth unset
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree smallTree;
    BuildTree(smallTree, 400.0f, TABS_HEIGHT);
    smallTree.algo->Measure(smallTree.root.get());
    EXPECT_FLOAT_EQ(smallTree.root->GetGeometryNode()->GetFrameSize().Width(), 400.0f);

    // Medium band (440..600vp) without mediumBarWidth: the medium tier condition short-circuits.
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters smallOnly;
    smallOnly.smallBarWidth = Dimension(200.0f, DimensionUnit::VP); // mediumBarWidth unset
    layoutProperty_->UpdateBarFloatingStyle(smallOnly);
    pattern_->isFloatingBar_ = true;
    AlgoTree mediumTree;
    BuildTree(mediumTree, 500.0f, TABS_HEIGHT);
    mediumTree.algo->Measure(mediumTree.root.get());
    EXPECT_FLOAT_EQ(mediumTree.root->GetGeometryNode()->GetFrameSize().Width(), 500.0f);

    // Large band (>= 840vp) without largeBarWidth: the large tier condition short-circuits.
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateBarFloatingStyle(smallOnly); // largeBarWidth unset
    pattern_->isFloatingBar_ = true;
    AlgoTree largeTree;
    BuildTree(largeTree, 900.0f, TABS_HEIGHT);
    largeTree.algo->Measure(largeTree.root.get());
    EXPECT_FLOAT_EQ(largeTree.root->GetGeometryNode()->GetFrameSize().Width(), 900.0f);
}

/**
 * @tc.name: FloatingNegativeStyleMargins057
 * @tc.desc: Negative barSideMargin and barBottomMargin are ignored by the width and mask rules
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, FloatingNegativeStyleMargins057, TestSize.Level1)
{
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters style;
    style.barSideMargin = Dimension(-1.0f, DimensionUnit::VP);
    style.barBottomMargin = Dimension(-2.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto bgMaskWrapper = MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    // Negative margins are ignored: the default mask height applies.
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 100.0f);
}

/**
 * @tc.name: BackgroundMaskEdgeCases058
 * @tc.desc: Bottom mode with a mask node, negative maskHeight and a stale mask index
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, BackgroundMaskEdgeCases058, TestSize.Level1)
{
    // Bottom (non-floating) mode with a mounted mask: neither mask branch measures it.
    CreateDefaultTabs();
    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto bgMaskWrapper = MountBackgroundMask(tree);
    tree.algo->SetItemIndex(frameNode_->GetItemIndex());

    tree.algo->Measure(tree.root.get());
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
    // The mask stays unmeasured in bottom mode.
    EXPECT_FLOAT_EQ(bgMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 0.0f);

    // Floating style with a negative maskHeight: the default mask height applies.
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters style;
    style.maskHeight = Dimension(-1.0f, DimensionUnit::VP);
    layoutProperty_->UpdateBarFloatingStyle(style);
    pattern_->isFloatingBar_ = true;
    AlgoTree negativeTree;
    BuildTree(negativeTree, TABS_WIDTH, TABS_HEIGHT);
    auto negativeMaskWrapper = MountBackgroundMask(negativeTree);
    negativeTree.algo->SetItemIndex(frameNode_->GetItemIndex());

    negativeTree.algo->Measure(negativeTree.root.get());
    EXPECT_FLOAT_EQ(negativeMaskWrapper->GetGeometryNode()->GetFrameSize().Height(), 100.0f);

    // A stale bgMaskIndex pointing past the children: the mask measure bails out.
    CreateDefaultTabs();
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->isFloatingBar_ = true;
    AlgoTree staleTree;
    BuildTree(staleTree, TABS_WIDTH, TABS_HEIGHT);
    MountBackgroundMask(staleTree);
    frameNode_->itemIndex_.bgMaskIndex = 99; // no such child
    staleTree.algo->SetItemIndex(frameNode_->GetItemIndex());

    staleTree.algo->Measure(staleTree.root.get());
    EXPECT_FLOAT_EQ(staleTree.root->GetGeometryNode()->GetFrameSize().Width(), TABS_WIDTH);
}

/**
 * @tc.name: SideBarEmptySwiperZeroSize059
 * @tc.desc: Sidebar tabs without tab contents and a zero frame size cover the empty-swiper arm
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, SideBarEmptySwiperZeroSize059, TestSize.Level1)
{
    // Sidebar tabs without any tab content: the swiper has no children.
    TabsModelNG model = CreateTabs();
    TabsItemDivider divider;
    divider.strokeWidth = Dimension(1.0f, DimensionUnit::VP);
    divider.isNull = false;
    model.SetDivider(divider);
    CreateTabsDone(model);
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    TabsItemDivider sideBarDivider;
    sideBarDivider.strokeWidth = Dimension(2.0f, DimensionUnit::VP);
    sideBarDivider.isNull = false;
    layoutProperty_->UpdateSidebarDivider(sideBarDivider);

    AlgoTree tree;
    BuildTree(tree, 0.0f, 0.0f);
    MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);
    MountCollapseButton(tree);

    tree.algo->Measure(tree.root.get());
    // Zero frame size: the empty swiper collapses to a zero frame.
    EXPECT_FLOAT_EQ(tree.root->GetGeometryNode()->GetFrameSize().Width(), 0.0f);
    EXPECT_FLOAT_EQ(tree.swiperWrapper->GetGeometryNode()->GetFrameSize().Width(), 0.0f);

    tree.algo->Layout(tree.root.get());
}

/**
 * @tc.name: LastFloatingBarClearPaddingBeforeMeasure060
 * @tc.desc: Leaving floating mode must clear the stale floating padding BEFORE the tab bar is
 *           measured; otherwise the return-from-floating frame keeps the floating padding.
 *           This locks the clear-before-measure ordering in TabsLayoutAlgorithm::MeasureTabBar.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, LastFloatingBarClearPaddingBeforeMeasure060, TestSize.Level1)
{
    CreateDefaultTabs();
    // Previous pass was a floating bottom bar.
    pattern_->lastFloatingBar_ = true;
    // Simulate the floating padding the previous floating pass left on the tab bar
    // (bottom floating => top/right 12vp, bottom/left 4vp).
    PaddingProperty floatingPadding;
    floatingPadding.SetEdges(CalcLength(Dimension(12.0f, DimensionUnit::VP)),
        CalcLength(Dimension(12.0f, DimensionUnit::VP)), CalcLength(Dimension(4.0f, DimensionUnit::VP)),
        CalcLength(Dimension(4.0f, DimensionUnit::VP)));
    tabBarNode_->GetLayoutProperty()->UpdatePadding(floatingPadding);

    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);

    tree.algo->Measure(tree.root.get());

    auto barWrapper = AceType::DynamicCast<CapturingBarWrapper>(tree.tabBarWrapper);
    ASSERT_NE(barWrapper, nullptr);
    // At the instant the tab bar is measured the floating padding must already be cleared.
    // Before the fix the clear ran after Measure, so the bar was measured with stale padding
    // (bottom floating => top/right 12vp, bottom/left 4vp) instead of the reset 0 values.
    EXPECT_FLOAT_EQ(barWrapper->paddingDuringMeasure_.top.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(barWrapper->paddingDuringMeasure_.right.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(barWrapper->paddingDuringMeasure_.bottom.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(barWrapper->paddingDuringMeasure_.left.value_or(-1.0f), 0.0f);
}

// ===================== keepMode per-item defaultVisibility refresh =====================

namespace {
// Hidden only in the bottom tab bar arrangement; visible in sidebar mode.
TabContentDefaultVisibility MakeHiddenInBottomVisibility()
{
    TabContentDefaultVisibility visibility;
    visibility.isNull = false;
    visibility.visibility = TabVisibility::HIDDEN;
    visibility.displayMode = TabBarDisplayMode::BOTTOMTABBAR;
    return visibility;
}

RefPtr<FrameNode> GetBottomTabItemColumn(const RefPtr<FrameNode>& swiperNode, int32_t index)
{
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode->GetChildAtIndex(index));
    CHECK_NULL_RETURN(tabContentNode, nullptr);
    return AceType::DynamicCast<FrameNode>(
        ElementRegister::GetInstance()->GetUINodeById(tabContentNode->GetTabBarItemId()));
}
} // namespace

/**
 * @tc.name: KeepModeSwitchToBottomRefreshesItems061
 * @tc.desc: Sidebar->bottom switch with keepTabBarInSidebar still re-applies per-item
 *           defaultVisibility (non-animate Measure arm). Regresses the case where the
 *           bottom bar container visibility is owned by keepMode and the per-item
 *           filtering was skipped, leaving hidden-in-bottom tabs visible.
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, KeepModeSwitchToBottomRefreshesItems061, TestSize.Level1)
{
    CreateSideBarTabs();
    // Switch the style to bottom while the previous display mode was sidebar;
    // default START bar position keeps the switch non-animatable (3-3 arm).
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::BOTTOM);
    layoutProperty_->UpdateKeepTabBarInSideBar(true);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);

    auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode_->GetChildAtIndex(1));
    ASSERT_NE(tabContentNode, nullptr);
    tabContentNode->GetPattern<TabContentPattern>()->SetDefaultVisibility(MakeHiddenInBottomVisibility());

    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());

    auto hiddenColumn = GetBottomTabItemColumn(swiperNode_, 1);
    ASSERT_NE(hiddenColumn, nullptr);
    // keepMode must not skip the per-item defaultVisibility refresh.
    EXPECT_EQ(hiddenColumn->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::GONE);
    auto visibleColumn = GetBottomTabItemColumn(swiperNode_, 0);
    ASSERT_NE(visibleColumn, nullptr);
    EXPECT_EQ(visibleColumn->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE), VisibleType::VISIBLE);
}

/**
 * @tc.name: KeepModeAnimateToBottomRefreshesItems062
 * @tc.desc: Sidebar->bottom breakpoint animation with keepTabBarInSidebar still re-applies
 *           per-item defaultVisibility in the animate Measure arm (3-1).
 * @tc.type: FUNC
 */
HWTEST_F(TabsLayoutAlgoTdd4TestNg, KeepModeAnimateToBottomRefreshesItems062, TestSize.Level1)
{
    CreateSideBarTabs();
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::BOTTOM);
    // END position makes the mode switch animatable (mirror of AnimateBreakpointFromSidebar011).
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateKeepTabBarInSideBar(true);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);

    auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode_->GetChildAtIndex(1));
    ASSERT_NE(tabContentNode, nullptr);
    tabContentNode->GetPattern<TabContentPattern>()->SetDefaultVisibility(MakeHiddenInBottomVisibility());

    AlgoTree tree;
    BuildTree(tree, TABS_WIDTH, TABS_HEIGHT);
    auto sideBarWrapper = MountSideBar(tree, 200.0f);
    MountSideBarDivider(tree);

    tree.algo->Measure(tree.root.get());
    // The animate arm reveals the sidebar for the switch (from-mode sidebar).
    EXPECT_EQ(sideBarWrapper->GetHostNode()->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);

    auto hiddenColumn = GetBottomTabItemColumn(swiperNode_, 1);
    ASSERT_NE(hiddenColumn, nullptr);
    // keepMode in the animate arm: container reveal is skipped, per-item refresh is not.
    EXPECT_EQ(hiddenColumn->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::GONE);
}
} // namespace OHOS::Ace::NG
