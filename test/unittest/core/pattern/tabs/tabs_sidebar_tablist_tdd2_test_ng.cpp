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
#include "core/components_ng/base/modifier.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/swiper/swiper_pattern.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_model_ng.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_declaration.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_tab_list_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/syntax/shallow_builder.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/components_ng/render/animation_utils.h"

namespace OHOS::Ace::NG {
namespace {
constexpr char SECTION_HEADER_TAG[] = "TabsSidebarSectionHeader";
constexpr char ARROW_PROPERTY_NAME[] = "sidebar_arrow_progress";

RefPtr<Theme> GetSidebarTabListTdd2Theme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return AceType::MakeRefPtr<DialogTheme>();
}

// Per-tab content configuration for SidebarFullTree.
struct SidebarTabInfo {
    std::optional<SidebarSection> section;
    TabContentDefaultVisibility visibility;
};

// Full sidebar tab-list tree:
//   tabsNode > swiper > N x tabContentNode (TabContentPattern with optional section)
//   hostNode > columnNode > N x tabItemNode (id == tabContentNode sideBarTabBarItemId)
// The pattern is hosted by hostNode so GetHost() resolves.
struct SidebarFullTree {
    RefPtr<FrameNode> hostNode;
    RefPtr<FrameNode> columnNode;
    RefPtr<TabsSideBarTabListPattern> pattern;
    RefPtr<TabsNode> tabsNode;
    RefPtr<FrameNode> swiperNode;
    std::vector<RefPtr<FrameNode>> tabItemNodes;
    RefPtr<TabsLayoutProperty> tabsLayoutProperty;

    void Build(const std::vector<SidebarTabInfo>& tabs, bool sidebarStyle = true, bool mountItems = true)
    {
        tabsNode = AceType::MakeRefPtr<TabsNode>(
            V2::TABS_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<TabsPattern>(), false);
        tabsNode->InitializePatternAndContext();
        ElementRegister::GetInstance()->AddUINode(tabsNode);
        tabsLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
        if (sidebarStyle) {
            tabsLayoutProperty->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
        }
        swiperNode = FrameNode::GetOrCreateFrameNode(
            V2::SWIPER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<SwiperPattern>(); });
        swiperNode->MountToParent(tabsNode);
        pattern = AceType::MakeRefPtr<TabsSideBarTabListPattern>();
        hostNode = FrameNode::CreateFrameNode(
            "SideBarTabList", ElementRegister::GetInstance()->MakeUniqueId(), pattern);
        columnNode = FrameNode::CreateFrameNode(
            V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<LinearLayoutPattern>(false));
        columnNode->MountToParent(hostNode);
        pattern->SetColumnNode(columnNode);
        pattern->SetTabsNode(tabsNode);
        for (const auto& tab : tabs) {
            auto tabContentNode = TabContentNode::GetOrCreateTabContentNode(
                V2::TAB_CONTENT_ITEM_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
                []() -> RefPtr<Pattern> {
                    auto shallowBuilder = AceType::MakeRefPtr<ShallowBuilder>(nullptr);
                    return AceType::MakeRefPtr<TabContentPattern>(shallowBuilder);
                });
            auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
            if (tabContentPattern) {
                tabContentPattern->SetDefaultVisibility(tab.visibility);
                if (tab.section.has_value()) {
                    tabContentPattern->SetSidebarSection(tab.section.value());
                }
            }
            tabContentNode->MountToParent(swiperNode);
            auto tabItemNode = FrameNode::GetOrCreateFrameNode(
                "TabsSideBarTabItem", tabContentNode->GetSideBarTabBarItemId(),
                []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
            if (mountItems) {
                tabItemNode->MountToParent(columnNode);
            }
            tabItemNodes.push_back(tabItemNode);
        }
    }
};

TabContentDefaultVisibility MakeVisibility(TabVisibility visibility)
{
    TabContentDefaultVisibility vis;
    vis.isNull = false;
    vis.visibility = visibility;
    vis.displayMode = TabBarDisplayMode::SIDEBAR;
    return vis;
}

SidebarSection MakeSection(const std::string& title, std::optional<int32_t> order = std::nullopt,
    SidebarSectionTitleStyle style = SidebarSectionTitleStyle::STANDARD)
{
    SidebarSection section;
    section.title = title;
    section.order = order;
    section.titleStyle = style;
    return section;
}

// Create a section header node: [text(title), arrow] children, tag TabsSidebarSectionHeader.
RefPtr<FrameNode> MakeSectionHeaderNode(const std::string& title)
{
    auto headerNode = FrameNode::CreateFrameNode(
        SECTION_HEADER_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(false));
    auto textNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<TextPattern>());
    textNode->GetLayoutProperty<TextLayoutProperty>()->UpdateContent(title);
    textNode->MountToParent(headerNode);
    auto arrowNode = FrameNode::CreateFrameNode(
        V2::POLYLINE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    arrowNode->MountToParent(headerNode);
    return headerNode;
}
} // namespace

class TabsSidebarTabListTdd2TestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetSidebarTabListTdd2Theme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetSidebarTabListTdd2Theme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }
    static void TearDownTestSuite()
    {
        TestNG::TearDownTestSuite();
        g_isConfigChangePerform = false;
    }
};

// ===================== GetSectionHeaderTitle =====================

/**
 * @tc.name: GetSectionHeaderTitle001
 * @tc.desc: GetSectionHeaderTitle returns empty for childless header / text without
 *           content, and returns the title for a well-formed header.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, GetSectionHeaderTitle001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { std::nullopt, TabContentDefaultVisibility() } });
    ASSERT_NE(tree.pattern, nullptr);

    // 1. Header without children -> empty.
    auto emptyHeader = FrameNode::CreateFrameNode(
        SECTION_HEADER_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(false));
    EXPECT_EQ(tree.pattern->GetSectionHeaderTitle(emptyHeader), "");

    // 2. Text child without content -> empty.
    auto noContentHeader = FrameNode::CreateFrameNode(
        SECTION_HEADER_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(false));
    auto plainText = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<TextPattern>());
    plainText->MountToParent(noContentHeader);
    EXPECT_EQ(tree.pattern->GetSectionHeaderTitle(noContentHeader), "");

    // 3. Well-formed header -> title text.
    auto header = MakeSectionHeaderNode("SecA");
    EXPECT_EQ(tree.pattern->GetSectionHeaderTitle(header), "SecA");
}

// ===================== FindSectionHeaderByTitle =====================

/**
 * @tc.name: FindSectionHeaderByTitle001
 * @tc.desc: FindSectionHeaderByTitle matches by header text content; non-header
 *           children and unknown titles are not matched.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, FindSectionHeaderByTitle001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { std::nullopt, TabContentDefaultVisibility() } });
    auto headerA = MakeSectionHeaderNode("SecA");
    headerA->MountToParent(tree.columnNode);
    // A plain tab item in between must be skipped by tag check.
    tree.tabItemNodes[0]->MovePosition(1);

    auto found = tree.pattern->FindSectionHeaderByTitle("SecA");
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->GetId(), headerA->GetId());
    EXPECT_EQ(tree.pattern->FindSectionHeaderByTitle("SecB"), nullptr);
}

// ===================== HandleSectionHeaderClick =====================

/**
 * @tc.name: HandleSectionHeaderClickBlocked001
 * @tc.desc: While a section animation is running, HandleSectionHeaderClick is ignored.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, HandleSectionHeaderClickBlocked001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { MakeSection("SecA"), TabContentDefaultVisibility() } });
    tree.pattern->sectionAnimationRunning_ = true;
    tree.pattern->HandleSectionHeaderClick("SecA");
    EXPECT_TRUE(tree.pattern->sectionCollapsedState_.empty());
    EXPECT_TRUE(tree.pattern->pendingAnimationSection_.empty());
}

/**
 * @tc.name: HandleSectionHeaderClickCollapse001
 * @tc.desc: First click on an unknown section collapses it: state stored true, a
 *           pending collapse animation is recorded and the header is rebuilt.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, HandleSectionHeaderClickCollapse001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { MakeSection("SecA"), TabContentDefaultVisibility() } });
    tree.pattern->HandleSectionHeaderClick("SecA");
    EXPECT_TRUE(tree.pattern->sectionCollapsedState_["SecA"]);
    EXPECT_TRUE(tree.pattern->pendingAnimationIsCollapse_);
    EXPECT_TRUE(tree.pattern->sectionAnimationRunning_);
    auto header = tree.pattern->FindSectionHeaderByTitle("SecA");
    ASSERT_NE(header, nullptr);
    // Rebuilt header carries [text, arrow] children.
    EXPECT_GE(header->GetChildren().size(), 2u);
}

/**
 * @tc.name: HandleSectionHeaderClickExpand001
 * @tc.desc: Clicking a pre-collapsed section records an expand animation and
 *           flips the collapse state back to false.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, HandleSectionHeaderClickExpand001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { MakeSection("SecA"), TabContentDefaultVisibility() } });
    tree.pattern->sectionCollapsedState_["SecA"] = true;
    tree.pattern->HandleSectionHeaderClick("SecA");
    EXPECT_FALSE(tree.pattern->sectionCollapsedState_["SecA"]);
    EXPECT_FALSE(tree.pattern->pendingAnimationIsCollapse_);
}

// ===================== IsNodeBelowAnimatedSection =====================

/**
 * @tc.name: IsNodeBelowAnimatedSection001
 * @tc.desc: IsNodeBelowAnimatedSection is true only when nodeY is below an animated
 *           tab item's geometry offset; empty index set returns false.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, IsNodeBelowAnimatedSection001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { std::nullopt, TabContentDefaultVisibility() } });
    auto geometry = tree.tabItemNodes[0]->GetGeometryNode();
    ASSERT_NE(geometry, nullptr);
    geometry->SetMarginFrameOffset(OffsetF(0.0f, 100.0f));

    EXPECT_FALSE(tree.pattern->IsNodeBelowAnimatedSection(50.0f, { 0 }));
    EXPECT_TRUE(tree.pattern->IsNodeBelowAnimatedSection(200.0f, { 0 }));
    EXPECT_FALSE(tree.pattern->IsNodeBelowAnimatedSection(200.0f, {}));
}

// ===================== AddOrUpdateTabItemWithContent =====================

/**
 * @tc.name: AddOrUpdateTabItemWithContent001
 * @tc.desc: AddOrUpdateTabItemWithContent mounts the content node into the tab item
 *           and the tab item into the column, with zero padding applied.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, AddOrUpdateTabItemWithContent001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { std::nullopt, TabContentDefaultVisibility() } }, true, false);
    auto contentNode = FrameNode::CreateFrameNode(
        "BuilderContent", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    TabBarParam param("text", "", nullptr);
    param.SetContent(contentNode);

    tree.pattern->AddOrUpdateTabItemWithContent(param, tree.tabItemNodes[0], 100, 0);
    EXPECT_EQ(tree.tabItemNodes[0]->GetChildren().front(), contentNode);
    EXPECT_EQ(tree.tabItemNodes[0]->GetParent(), tree.columnNode);
    const auto& padding = tree.tabItemNodes[0]->GetLayoutProperty()->GetPaddingProperty();
    ASSERT_NE(padding, nullptr);
    ASSERT_TRUE(padding->left.has_value());
    EXPECT_EQ(padding->left->GetDimension().Value(), 0.0);
}

/**
 * @tc.name: AddOrUpdateTabItemWithContentReplace001
 * @tc.desc: A second call with a different tab item node for the same content id
 *           replaces the old node in the column.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, AddOrUpdateTabItemWithContentReplace001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } },
        true, false);
    auto contentNode = FrameNode::CreateFrameNode(
        "BuilderContent", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    TabBarParam param("text", "", nullptr);
    param.SetContent(contentNode);
    tree.pattern->AddOrUpdateTabItemWithContent(param, tree.tabItemNodes[0], 200, 0);
    ASSERT_EQ(tree.tabItemNodes[0]->GetParent(), tree.columnNode);

    tree.pattern->AddOrUpdateTabItemWithContent(param, tree.tabItemNodes[1], 200, 0);
    EXPECT_EQ(tree.tabItemNodes[1]->GetParent(), tree.columnNode);
    EXPECT_NE(tree.tabItemNodes[0]->GetParent(), tree.columnNode);
}

// ===================== AddOrUpdateTabItemWithBuilder =====================

/**
 * @tc.name: AddOrUpdateTabItemWithBuilder001
 * @tc.desc: AddOrUpdateTabItemWithBuilder executes the builder, cleans the old
 *           children and mounts the builder node into the tab item.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, AddOrUpdateTabItemWithBuilder001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { std::nullopt, TabContentDefaultVisibility() } }, true, false);
    auto staleChild = FrameNode::CreateFrameNode(
        "StaleChild", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    staleChild->MountToParent(tree.tabItemNodes[0]);
    auto builderNode = FrameNode::CreateFrameNode(
        "BuilderNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    TabBarParam param("text", "", [builderNode]() { ViewStackProcessor::GetInstance()->Push(builderNode); });

    tree.pattern->AddOrUpdateTabItemWithBuilder(param, tree.tabItemNodes[0], 300, 0);
    ASSERT_EQ(tree.tabItemNodes[0]->GetChildren().size(), 1u);
    EXPECT_EQ(tree.tabItemNodes[0]->GetChildren().front(), builderNode);
    EXPECT_EQ(tree.tabItemNodes[0]->GetParent(), tree.columnNode);
}

// ===================== PlayArrowAnimation =====================

/**
 * @tc.name: PlayArrowAnimation001
 * @tc.desc: PlayArrowAnimation creates the arrow progress property and drives it to
 *           the collapsed (1.0) / expanded (0.0) end value synchronously in tests.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, PlayArrowAnimation001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { MakeSection("SecA"), TabContentDefaultVisibility() } });
    auto arrowNode = MakeSectionHeaderNode("SecA")->GetChildren().back();
    auto arrowFrame = AceType::DynamicCast<FrameNode>(arrowNode);
    ASSERT_NE(arrowFrame, nullptr);

    tree.pattern->PlayArrowAnimation(arrowFrame, true);
    auto property = AceType::DynamicCast<NodeAnimatablePropertyFloat>(
        arrowFrame->GetAnimatablePropertyFloat(ARROW_PROPERTY_NAME));
    ASSERT_NE(property, nullptr);
    EXPECT_FLOAT_EQ(property->Get(), 1.0f);

    tree.pattern->PlayArrowAnimation(arrowFrame, false);
    EXPECT_FLOAT_EQ(property->Get(), 0.0f);
}

// ===================== PlaySectionExpandCollapseAnimation =====================

/**
 * @tc.name: PlaySectionExpandCollapseAnimation001
 * @tc.desc: Collapse animation fades the animated tab out, sets GONE after the
 *           synchronous finish callback, and animates below-section content up.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, PlaySectionExpandCollapseAnimation001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { MakeSection("SecA"), TabContentDefaultVisibility() },
            { MakeSection("SecA"), TabContentDefaultVisibility() } });
    auto header = MakeSectionHeaderNode("SecA");
    header->MountToParent(tree.columnNode);
    auto headerGeo = header->GetGeometryNode();
    headerGeo->SetMarginFrameOffset(OffsetF(0.0f, 10.0f));
    headerGeo->SetFrameSize(SizeF(200.0f, 56.0f));
    auto tab0Geo = tree.tabItemNodes[0]->GetGeometryNode();
    tab0Geo->SetMarginFrameOffset(OffsetF(0.0f, 100.0f));
    tab0Geo->SetFrameSize(SizeF(200.0f, 56.0f));
    auto tab1Geo = tree.tabItemNodes[1]->GetGeometryNode();
    tab1Geo->SetMarginFrameOffset(OffsetF(0.0f, 156.0f));
    tab1Geo->SetFrameSize(SizeF(200.0f, 56.0f));

    std::map<int32_t, float> oldTabOffsets = { { 0, 100.0f }, { 1, 156.0f } };
    std::map<std::string, float> oldHeaderOffsets = { { "SecA", 10.0f } };
    tree.pattern->PlaySectionExpandCollapseAnimation(
        oldTabOffsets, { 0, 1 }, "SecA", true, oldHeaderOffsets);

    // Collapsing tabs fade out and are hidden after the finish callback.
    auto render0 = tree.tabItemNodes[0]->GetRenderContext();
    ASSERT_NE(render0, nullptr);
    EXPECT_DOUBLE_EQ(render0->GetOpacity().value_or(1.0f), 0.0f);
    EXPECT_EQ(tree.tabItemNodes[0]->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE),
        VisibleType::GONE);
}

/**
 * @tc.name: PlaySectionExpandCollapseAnimationEmpty001
 * @tc.desc: With no animated tabs and no old offsets, no animation info is produced
 *           and the function returns without touching node state.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, PlaySectionExpandCollapseAnimationEmpty001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { MakeSection("SecA"), TabContentDefaultVisibility() } });
    auto render0 = tree.tabItemNodes[0]->GetRenderContext();
    ASSERT_NE(render0, nullptr);
    render0->UpdateOpacity(0.5f);
    tree.pattern->PlaySectionExpandCollapseAnimation({}, {}, "SecA", true, {});
    EXPECT_DOUBLE_EQ(render0->GetOpacity().value_or(1.0f), 0.5f);
}

// ===================== BuildSortedOrder =====================

/**
 * @tc.name: BuildSortedOrder001
 * @tc.desc: BuildSortedOrder returns the swiper order without customization; with an
 *           orderMap, configured tabs come first by priority and negative entries are
 *           ignored.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, BuildSortedOrder001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    EXPECT_EQ(tree.pattern->BuildSortedOrder(4, std::nullopt), (std::vector<int32_t> { 0, 1, 2, 3 }));

    TabViewCustomization customization;
    customization.orderMap[3] = 0;
    customization.orderMap[1] = 5;
    customization.orderMap[2] = -1; // negative value ignored
    customization.orderMap[-1] = 2; // negative key ignored
    EXPECT_EQ(tree.pattern->BuildSortedOrder(4, customization), (std::vector<int32_t> { 3, 1, 0, 2 }));
}

// ===================== IsTabVisibleWithCustomization / ComputeVisibilityMap =====================

/**
 * @tc.name: IsTabVisibleWithCustomization001
 * @tc.desc: visibilityMap overrides default visibility; entries map to hidden or
 *           visible, and unconfigured tabs fall back to defaultVisibility.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, IsTabVisibleWithCustomization001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, MakeVisibility(TabVisibility::HIDDEN) } });
    TabViewCustomization customization;
    customization.visibilityMap[0] = TabVisibility::HIDDEN;
    customization.visibilityMap[1] = TabVisibility::VISIBLE;

    EXPECT_FALSE(tree.pattern->IsTabVisibleWithCustomization(0, customization));
    EXPECT_TRUE(tree.pattern->IsTabVisibleWithCustomization(1, customization));
    EXPECT_TRUE(tree.pattern->IsTabVisibleWithCustomization(0, std::nullopt));
    EXPECT_FALSE(tree.pattern->IsTabVisibleWithCustomization(1, std::nullopt));
}

/**
 * @tc.name: ComputeVisibilityMap001
 * @tc.desc: ComputeVisibilityMap evaluates effective visibility for every tab index.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, ComputeVisibilityMap001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, MakeVisibility(TabVisibility::HIDDEN) },
            { std::nullopt, TabContentDefaultVisibility() } });
    TabViewCustomization customization;
    customization.visibilityMap[0] = TabVisibility::VISIBLE;

    auto visibilityMap = tree.pattern->ComputeVisibilityMap(2, customization);
    EXPECT_EQ(visibilityMap.size(), 2u);
    EXPECT_TRUE(visibilityMap[0]);
    EXPECT_TRUE(visibilityMap[1]);
}

// ===================== GetEffectiveSectionOrder / GetEffectiveSectionTitleStyle =====================

/**
 * @tc.name: GetEffectiveSectionOrder001
 * @tc.desc: sectionMap order overrides the original section order; an empty-title
 *           override is unsectioned (nullopt); the fallback reads the tab's section.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, GetEffectiveSectionOrder001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { MakeSection("SecA", 3), TabContentDefaultVisibility() },
            { MakeSection("SecB"), TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    TabViewCustomization customization;
    customization.sectionMap[0] = MakeSection("SecC", 7);
    customization.sectionMap[1] = MakeSection("");

    EXPECT_EQ(tree.pattern->GetEffectiveSectionOrder(0, customization), std::optional<int32_t>(7));
    EXPECT_EQ(tree.pattern->GetEffectiveSectionOrder(1, customization), std::nullopt);
    EXPECT_EQ(tree.pattern->GetEffectiveSectionOrder(0, std::nullopt), std::optional<int32_t>(3));
    EXPECT_EQ(tree.pattern->GetEffectiveSectionOrder(1, std::nullopt), std::nullopt);
    EXPECT_EQ(tree.pattern->GetEffectiveSectionOrder(2, std::nullopt), std::nullopt);
}

/**
 * @tc.name: GetEffectiveSectionTitleStyle001
 * @tc.desc: sectionMap titleStyle overrides the original; fallback reads the tab's
 *           own section; unsectioned tabs report STANDARD.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, GetEffectiveSectionTitleStyle001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { MakeSection("SecA", std::nullopt, SidebarSectionTitleStyle::EMPHASIZED),
              TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    TabViewCustomization customization;
    customization.sectionMap[0] = MakeSection("SecC", std::nullopt, SidebarSectionTitleStyle::EMPHASIZED);

    EXPECT_EQ(tree.pattern->GetEffectiveSectionTitleStyle(0, customization),
        SidebarSectionTitleStyle::EMPHASIZED);
    EXPECT_EQ(tree.pattern->GetEffectiveSectionTitleStyle(0, std::nullopt),
        SidebarSectionTitleStyle::EMPHASIZED);
    EXPECT_EQ(tree.pattern->GetEffectiveSectionTitleStyle(1, std::nullopt),
        SidebarSectionTitleStyle::STANDARD);
}

// ===================== GroupAndSortSections =====================

/**
 * @tc.name: GroupAndSortSections001
 * @tc.desc: Without sections the sorted order is kept and hasSection stays false;
 *           with sections, unsectioned tabs come first, then sections ordered by
 *           section order.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, GroupAndSortSections001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    bool hasSection = true;
    auto noSections = tree.pattern->GroupAndSortSections({ 0, 1, 2, 3 }, std::nullopt, hasSection);
    EXPECT_FALSE(hasSection);
    EXPECT_EQ(noSections, (std::vector<int32_t> { 0, 1, 2, 3 }));

    TabViewCustomization customization;
    customization.sectionMap[0] = MakeSection("SecA", 1);
    customization.sectionMap[1] = MakeSection("SecB", 0);
    customization.sectionMap[2] = MakeSection("SecA", 1);
    auto withSections = tree.pattern->GroupAndSortSections({ 0, 1, 2, 3 }, customization, hasSection);
    EXPECT_TRUE(hasSection);
    EXPECT_EQ(withSections, (std::vector<int32_t> { 3, 1, 0, 2 }));
}

// ===================== BuildTabItemNodeMap =====================

/**
 * @tc.name: BuildTabItemNodeMap001
 * @tc.desc: BuildTabItemNodeMap maps swiper index to the tab item node whose id
 *           matches sideBarTabBarItemId; section headers are skipped.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, BuildTabItemNodeMap001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    auto header = MakeSectionHeaderNode("SecA");
    header->MountToParent(tree.columnNode, 0);

    auto nodeMap = tree.pattern->BuildTabItemNodeMap(tree.swiperNode, 2);
    EXPECT_EQ(nodeMap.size(), 2u);
    EXPECT_EQ(nodeMap.at(0), tree.tabItemNodes[0]);
    EXPECT_EQ(nodeMap.at(1), tree.tabItemNodes[1]);
}

// ===================== MoveOrMountTabItem =====================

/**
 * @tc.name: MoveOrMountTabItem001
 * @tc.desc: MoveOrMountTabItem mounts an unparented node at the slot and applies
 *           visibility; an already-mounted node is moved to the target slot.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, MoveOrMountTabItem001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    auto extraNode = FrameNode::CreateFrameNode(
        "TabsSideBarTabItem", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());

    // Mount case: node gets parent + GONE visibility.
    tree.pattern->MoveOrMountTabItem(tree.columnNode, extraNode, 0, 0, false);
    EXPECT_EQ(extraNode->GetParent(), tree.columnNode);
    EXPECT_EQ(extraNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::GONE);

    // Move case: already-parented node is repositioned to the last slot.
    tree.pattern->MoveOrMountTabItem(tree.columnNode, extraNode, 2, 0, true);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(2), extraNode);
    EXPECT_EQ(extraNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE), VisibleType::VISIBLE);
}

// ===================== ComputeEffectiveVisibility =====================

/**
 * @tc.name: ComputeEffectiveVisibility001
 * @tc.desc: Outside a section the base visibility is returned; inside a section the
 *           collapse state hides the tab, an expanded section keeps base visibility.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, ComputeEffectiveVisibility001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { std::nullopt, TabContentDefaultVisibility() } });
    // Outside a section: base visibility is returned as-is.
    EXPECT_TRUE(tree.pattern->ComputeEffectiveVisibility(0, true, "", false));
    EXPECT_FALSE(tree.pattern->ComputeEffectiveVisibility(0, false, "", false));
    // Inside a non-collapsed section: base visibility is kept.
    EXPECT_TRUE(tree.pattern->ComputeEffectiveVisibility(0, true, "SecA", true));
    // Inside a collapsed section: always hidden.
    tree.pattern->sectionCollapsedState_["SecA"] = true;
    EXPECT_FALSE(tree.pattern->ComputeEffectiveVisibility(0, true, "SecA", true));
    EXPECT_FALSE(tree.pattern->ComputeEffectiveVisibility(0, false, "SecA", true));
}

// ===================== ComputeSectionsWithVisibleTab =====================

/**
 * @tc.name: ComputeSectionsWithVisibleTab001
 * @tc.desc: Only sections holding at least one base-visible tab are collected.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, ComputeSectionsWithVisibleTab001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    TabViewCustomization customization;
    customization.sectionMap[0] = MakeSection("SecA");
    customization.sectionMap[1] = MakeSection("SecB");

    auto sections = tree.pattern->ComputeSectionsWithVisibleTab({ 0, 1, 2 }, { { 0, true }, { 1, false } },
        customization);
    EXPECT_EQ(sections, (std::set<std::string> { "SecA" }));
}

// ===================== ClearResidualTransform =====================

/**
 * @tc.name: ClearResidualTransform001
 * @tc.desc: ClearResidualTransform resets a node's residual translate and opacity.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, ClearResidualTransform001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build({ { std::nullopt, TabContentDefaultVisibility() } });
    auto renderContext = tree.tabItemNodes[0]->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateTransformTranslate({ 30.0f, 40.0f, 0.0f });
    renderContext->UpdateOpacity(0.0f);

    tree.pattern->ClearResidualTransform(tree.tabItemNodes[0]);
    auto translate = renderContext->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    EXPECT_FLOAT_EQ(translate->y.Value(), 0.0f);
    EXPECT_DOUBLE_EQ(renderContext->GetOpacity().value_or(0.0f), 1.0f);
}

// ===================== ReorderWithoutSections =====================

/**
 * @tc.name: ReorderWithoutSections001
 * @tc.desc: ReorderWithoutSections removes leftover headers, applies the final order
 *           to the column children and sets per-tab visibility.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, ReorderWithoutSections001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    auto header = MakeSectionHeaderNode("SecA");
    header->MountToParent(tree.columnNode, 0);
    std::map<int32_t, RefPtr<UINode>> tabItemNodes = { { 0, tree.tabItemNodes[0] },
        { 1, tree.tabItemNodes[1] } };

    tree.pattern->ReorderWithoutSections(
        tree.columnNode, { 1, 0 }, tabItemNodes, { { 0, false }, { 1, true } });
    EXPECT_EQ(tree.columnNode->TotalChildCount(), 2);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), tree.tabItemNodes[1]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1), tree.tabItemNodes[0]);
    EXPECT_EQ(tree.tabItemNodes[1]->GetLayoutProperty()->GetVisibilityValue(VisibleType::GONE),
        VisibleType::VISIBLE);
    EXPECT_EQ(tree.tabItemNodes[0]->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE),
        VisibleType::GONE);
}

// ===================== ReorderWithSections =====================

/**
 * @tc.name: ReorderWithSections001
 * @tc.desc: ReorderWithSections inserts a header before each section group, keeps
 *           unsectioned tabs first and hides invisible tabs inside their section.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, ReorderWithSections001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    TabViewCustomization customization;
    customization.sectionMap[1] = MakeSection("SecA");
    customization.sectionMap[2] = MakeSection("SecA");
    std::map<int32_t, RefPtr<UINode>> tabItemNodes = { { 0, tree.tabItemNodes[0] },
        { 1, tree.tabItemNodes[1] }, { 2, tree.tabItemNodes[2] } };

    tree.pattern->ReorderWithSections(
        tree.columnNode, { 0, 1, 2 }, tabItemNodes, { { 0, true }, { 1, true }, { 2, false } },
        customization);
    EXPECT_EQ(tree.columnNode->TotalChildCount(), 4);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), tree.tabItemNodes[0]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1)->GetTag(), SECTION_HEADER_TAG);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(2), tree.tabItemNodes[1]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(3), tree.tabItemNodes[2]);
    EXPECT_EQ(tree.tabItemNodes[2]->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE),
        VisibleType::GONE);
}

// ===================== ApplyTabViewCustomization =====================

/**
 * @tc.name: ApplyTabViewCustomizationNoSections001
 * @tc.desc: Without sections the customization reorders tab items directly and is
 *           cached on the pattern.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, ApplyTabViewCustomizationNoSections001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    TabViewCustomization customization;
    customization.orderMap[1] = 0;

    tree.pattern->ApplyTabViewCustomization(customization);
    EXPECT_TRUE(tree.pattern->tabViewCustomization_.has_value());
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), tree.tabItemNodes[1]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1), tree.tabItemNodes[0]);
}

/**
 * @tc.name: ApplyTabViewCustomizationWithSections001
 * @tc.desc: With sectionMap configured, section headers are inserted at group
 *           boundaries.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, ApplyTabViewCustomizationWithSections001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } });
    TabViewCustomization customization;
    customization.sectionMap[1] = MakeSection("SecA");

    tree.pattern->ApplyTabViewCustomization(customization);
    EXPECT_EQ(tree.columnNode->TotalChildCount(), 3);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1)->GetTag(), SECTION_HEADER_TAG);
}

/**
 * @tc.name: ApplyTabViewCustomizationBottomStyle001
 * @tc.desc: A non-sidebar barLayoutStyle is rejected: nothing is cached or reordered.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd2TestNg, ApplyTabViewCustomizationBottomStyle001, TestSize.Level1)
{
    SidebarFullTree tree;
    tree.Build(
        { { std::nullopt, TabContentDefaultVisibility() },
            { std::nullopt, TabContentDefaultVisibility() } }, false);
    TabViewCustomization customization;
    customization.orderMap[1] = 0;

    tree.pattern->ApplyTabViewCustomization(customization);
    EXPECT_FALSE(tree.pattern->tabViewCustomization_.has_value());
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), tree.tabItemNodes[0]);
}
} // namespace OHOS::Ace::NG
