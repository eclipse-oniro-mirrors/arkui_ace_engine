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
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/swiper/swiper_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_tab_list_pattern.h"
#include "core/components_ng/syntax/shallow_builder.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline/base/element_register.h"

namespace OHOS::Ace::NG {
namespace {
constexpr char SIDEBAR_TAB_ITEM_TAG[] = "TabsSideBarTabItem";
constexpr char SIDEBAR_SECTION_HEADER_TAG[] = "TabsSidebarSectionHeader";
constexpr char SIDEBAR_HEADER_DIVIDER_TAG[] = "TabsSideBarHeaderTabListDivider";

RefPtr<Theme> GetTabContentSidebarTheme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return AceType::MakeRefPtr<DialogTheme>();
}

SidebarSection MakeSection(const std::string& title, std::optional<int32_t> order = std::nullopt)
{
    SidebarSection section;
    section.title = title;
    section.order = order;
    return section;
}

TabContentDefaultVisibility MakeVisibility(TabVisibility visibility,
    TabBarDisplayMode displayMode = TabBarDisplayMode::SIDEBAR)
{
    TabContentDefaultVisibility value;
    value.isNull = false;
    value.visibility = visibility;
    value.displayMode = displayMode;
    return value;
}

VisibleType ReadVisibility(const RefPtr<UINode>& node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    auto property = frameNode ? frameNode->GetLayoutProperty() : nullptr;
    return property ? property->GetVisibilityValue(VisibleType::VISIBLE) : VisibleType::VISIBLE;
}

bool HasChildWithTag(const RefPtr<FrameNode>& node, const std::string& tag)
{
    if (!node) {
        return false;
    }
    for (const auto& child : node->GetChildren()) {
        if (child && child->GetTag() == tag) {
            return true;
        }
    }
    return false;
}

struct SideBarTabSetup {
    std::string text = "tab";
    std::optional<SidebarSection> section;
};

// Sidebar tabs tree:
//   tabsNode(SIDEBAR) > swiper > N x TabContentNode
//   tabsNode > sideBarNode > tabListNode > columnNode > N x tabItemNode
// tabItemNode ids match the TabContentNode sideBarTabBarItemId so that
// ElementRegister::GetUINodeById resolves them, exactly like the real sidebar.
struct SideBarContentTree {
    RefPtr<TabsNode> tabsNode;
    RefPtr<TabsPattern> tabsPattern;
    RefPtr<FrameNode> swiperNode;
    RefPtr<FrameNode> sideBarNode;
    RefPtr<TabsSideBarPattern> sideBarPattern;
    RefPtr<FrameNode> tabListNode;
    RefPtr<TabsSideBarTabListPattern> tabListPattern;
    RefPtr<FrameNode> columnNode;
    std::vector<RefPtr<TabContentNode>> tabContentNodes;
    std::vector<RefPtr<FrameNode>> tabItemNodes;

    void Build(const std::vector<SideBarTabSetup>& tabs, bool withSideBar = true, bool withTabItems = true)
    {
        tabsNode = AceType::MakeRefPtr<TabsNode>(V2::TABS_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsPattern>(), false);
        tabsNode->InitializePatternAndContext();
        ElementRegister::GetInstance()->AddUINode(tabsNode);
        tabsPattern = tabsNode->GetPattern<TabsPattern>();
        tabsNode->GetLayoutProperty<TabsLayoutProperty>()->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
        swiperNode = FrameNode::GetOrCreateFrameNode(V2::SWIPER_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<SwiperPattern>(); });
        swiperNode->MountToParent(tabsNode);
        for (const auto& tab : tabs) {
            auto tabContentNode = TabContentNode::GetOrCreateTabContentNode(V2::TAB_CONTENT_ITEM_ETS_TAG,
                ElementRegister::GetInstance()->MakeUniqueId(), []() -> RefPtr<Pattern> {
                    auto shallowBuilder = AceType::MakeRefPtr<ShallowBuilder>(nullptr);
                    return AceType::MakeRefPtr<TabContentPattern>(shallowBuilder);
                });
            auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
            tabContentPattern->tabBarParam_.SetText(tab.text);
            if (tab.section.has_value()) {
                tabContentPattern->SetSidebarSection(tab.section.value());
            }
            tabContentNode->MountToParent(swiperNode);
            tabContentNodes.push_back(tabContentNode);
        }
        if (!withSideBar) {
            return;
        }
        sideBarNode = FrameNode::CreateFrameNode(V2::TABS_SIDE_BAR_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsSideBarPattern>());
        sideBarNode->MountToParent(tabsNode);
        tabsPattern->sideBarNode_ = sideBarNode;
        sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
        tabListPattern = AceType::MakeRefPtr<TabsSideBarTabListPattern>();
        tabListNode = FrameNode::CreateFrameNode(V2::TABS_SIDE_BAR_TAB_LIST_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), tabListPattern);
        tabListNode->MountToParent(sideBarNode);
        sideBarPattern->tabListNode_ = tabListNode;
        columnNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
        columnNode->MountToParent(tabListNode);
        tabListPattern->SetColumnNode(columnNode);
        tabListPattern->SetTabsNode(tabsNode);
        if (!withTabItems) {
            return;
        }
        for (const auto& tabContentNode : tabContentNodes) {
            auto tabItemNode = FrameNode::GetOrCreateFrameNode(SIDEBAR_TAB_ITEM_TAG,
                tabContentNode->GetSideBarTabBarItemId(),
                []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
            tabItemNode->MountToParent(columnNode);
            tabItemNodes.push_back(tabItemNode);
        }
    }

    RefPtr<TabContentPattern> ContentPattern(int32_t index) const
    {
        return tabContentNodes[index]->GetPattern<TabContentPattern>();
    }
};
} // namespace

class TabContentSidebarTddTestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetTabContentSidebarTheme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetTabContentSidebarTheme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }
    static void TearDownTestSuite()
    {
        TestNG::TearDownTestSuite();
        g_isConfigChangePerform = false;
    }
};

// ===================== OnModifyDone: bottom/top tab bar branch =====================

/**
 * @tc.name: OnModifyDoneBottomBarHidesTabBarItem001
 * @tc.desc: In BOTTOMTABBAR display mode OnModifyDone routes to HandleBottomTopTabBar and
 *           hides the tab bar item column, caching the applied visibility.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, OnModifyDoneBottomBarHidesTabBarItem001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(swiperNode_, nullptr);
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode_->GetChildAtIndex(0));
    ASSERT_NE(tabContentNode, nullptr);
    auto pattern = tabContentNode->GetPattern<TabContentPattern>();
    ASSERT_NE(pattern, nullptr);
    auto columnNode = AceType::DynamicCast<FrameNode>(
        ElementRegister::GetInstance()->GetUINodeById(tabContentNode->GetTabBarItemId()));
    ASSERT_NE(columnNode, nullptr);
    ASSERT_EQ(pattern_->GetActiveBarDisplayMode(), TabBarDisplayMode::BOTTOMTABBAR);
    auto visibility = MakeVisibility(TabVisibility::HIDDEN, TabBarDisplayMode::BOTTOMTABBAR);
    pattern->SetDefaultVisibility(visibility);

    pattern->OnModifyDone();

    EXPECT_EQ(pattern->lastAppliedVisibility_, visibility);
    EXPECT_EQ(ReadVisibility(columnNode), VisibleType::GONE);
}

/**
 * @tc.name: OnModifyDoneTopBarHidesTabBarItem001
 * @tc.desc: TOP_TABBAR display mode takes the same branch as the bottom bar, so the tab
 *           bar item column follows the requested visibility.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, OnModifyDoneTopBarHidesTabBarItem001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(swiperNode_, nullptr);
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode_->GetChildAtIndex(0));
    ASSERT_NE(tabContentNode, nullptr);
    auto pattern = tabContentNode->GetPattern<TabContentPattern>();
    ASSERT_NE(pattern, nullptr);
    auto columnNode = AceType::DynamicCast<FrameNode>(
        ElementRegister::GetInstance()->GetUINodeById(tabContentNode->GetTabBarItemId()));
    ASSERT_NE(columnNode, nullptr);
    pattern_->currentBarDisplayMode_ = TabBarDisplayMode::TOP_TABBAR;
    ASSERT_EQ(pattern_->GetActiveBarDisplayMode(), TabBarDisplayMode::TOP_TABBAR);
    auto visibility = MakeVisibility(TabVisibility::HIDDEN, TabBarDisplayMode::TOP_TABBAR);
    pattern->SetDefaultVisibility(visibility);

    pattern->OnModifyDone();

    EXPECT_EQ(pattern->lastAppliedVisibility_, visibility);
    EXPECT_EQ(ReadVisibility(columnNode), VisibleType::GONE);
}

// ===================== OnModifyDone: sidebar branch =====================

/**
 * @tc.name: OnModifyDoneSideBarWithoutTabItemId001
 * @tc.desc: In sidebar mode, a TabContent whose sidebar tab item was never created stops
 *           the update: no customization refresh and no column change.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, OnModifyDoneSideBarWithoutTabItemId001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup(), SideBarTabSetup() }, true, false);
    ASSERT_NE(tree.tabContentNodes[0], nullptr);
    ASSERT_FALSE(tree.tabContentNodes[0]->HasSideBarTabBarItemId());
    TabViewCustomization incoming;
    incoming.visibilityMap[0] = TabVisibility::HIDDEN;
    tree.tabsPattern->tabViewCustomization_ = incoming;
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    pattern->SetDefaultVisibility(MakeVisibility(TabVisibility::HIDDEN));

    pattern->OnModifyDone();

    EXPECT_FALSE(pattern->lastAppliedVisibility_.isNull);
    EXPECT_EQ(pattern->lastAppliedVisibility_.visibility, TabVisibility::HIDDEN);
    // RefreshSideBarTabView would have synced the incoming customization.
    EXPECT_FALSE(tree.tabsPattern->appliedTabViewCustomization_.has_value());
    EXPECT_EQ(tree.columnNode->TotalChildCount(), 0);
}

/**
 * @tc.name: OnModifyDoneSideBarHidesTabItem001
 * @tc.desc: Without sections and without customization, a visibility change falls through
 *           to UpdateSideBarTabItem and hides the sidebar tab item.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, OnModifyDoneSideBarHidesTabItem001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup(), SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    ASSERT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);

    pattern->SetDefaultVisibility(MakeVisibility(TabVisibility::HIDDEN));
    pattern->OnModifyDone();

    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::GONE);
    EXPECT_FALSE(tree.tabsPattern->appliedTabViewCustomization_.has_value());
}

/**
 * @tc.name: OnModifyDoneSideBarShowsTabItem001
 * @tc.desc: Restoring the default visibility to VISIBLE re-shows a previously hidden
 *           sidebar tab item through the same fall-through path.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, OnModifyDoneSideBarShowsTabItem001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    pattern->SetDefaultVisibility(MakeVisibility(TabVisibility::HIDDEN));
    pattern->OnModifyDone();
    ASSERT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::GONE);

    pattern->SetDefaultVisibility(MakeVisibility(TabVisibility::VISIBLE));
    pattern->OnModifyDone();

    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);
}

/**
 * @tc.name: OnModifyDoneSideBarCustomizationOverride001
 * @tc.desc: When the applied customization overrides this tab's visibility, the direct
 *           update is skipped and the tab item keeps its current visibility.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, OnModifyDoneSideBarCustomizationOverride001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    TabViewCustomization applied;
    applied.visibilityMap[0] = TabVisibility::VISIBLE;
    tree.tabsPattern->appliedTabViewCustomization_ = applied;
    TabViewCustomization incoming;
    incoming.visibilityMap[1] = TabVisibility::HIDDEN;
    tree.tabsPattern->tabViewCustomization_ = incoming;
    ASSERT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);

    pattern->SetDefaultVisibility(MakeVisibility(TabVisibility::HIDDEN));
    pattern->OnModifyDone();

    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);
    EXPECT_EQ(tree.tabsPattern->appliedTabViewCustomization_->visibilityMap.count(1), 0u);
}

/**
 * @tc.name: OnModifyDoneSideBarSectionChangedRebuilds001
 * @tc.desc: A section change triggers the full sidebar rebuild, which groups the tabs and
 *           inserts a section header into the tab item column.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, OnModifyDoneSideBarSectionChangedRebuilds001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup(), SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    ASSERT_FALSE(HasChildWithTag(tree.columnNode, SIDEBAR_SECTION_HEADER_TAG));

    pattern->SetSidebarSection(MakeSection("SecA"));
    pattern->OnModifyDone();

    ASSERT_TRUE(pattern->lastAppliedSidebarSection_.has_value());
    EXPECT_EQ(pattern->lastAppliedSidebarSection_.value().title, "SecA");
    EXPECT_TRUE(HasChildWithTag(tree.columnNode, SIDEBAR_SECTION_HEADER_TAG));
    // Header-tablist divider (index 0), unsectioned tab, section header, sectioned tab.
    ASSERT_EQ(tree.columnNode->TotalChildCount(), 4);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0)->GetTag(), SIDEBAR_HEADER_DIVIDER_TAG);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1), tree.tabItemNodes[1]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(2)->GetTag(), SIDEBAR_SECTION_HEADER_TAG);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(3), tree.tabItemNodes[0]);
    EXPECT_EQ(ReadVisibility(tree.columnNode->GetChildAtIndex(0)), VisibleType::GONE);
    EXPECT_EQ(ReadVisibility(tree.columnNode->GetChildAtIndex(2)), VisibleType::VISIBLE);
}

/**
 * @tc.name: OnModifyDoneNoChangeSkips001
 * @tc.desc: When neither visibility nor section changed, OnModifyDone returns before
 *           touching the sidebar and before caching anything.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, OnModifyDoneNoChangeSkips001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    TabViewCustomization incoming;
    incoming.visibilityMap[0] = TabVisibility::HIDDEN;
    tree.tabsPattern->tabViewCustomization_ = incoming;

    pattern->OnModifyDone();

    EXPECT_TRUE(pattern->lastAppliedVisibility_.isNull);
    EXPECT_FALSE(tree.tabsPattern->appliedTabViewCustomization_.has_value());
    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);
}

// ===================== HandleSideBarCustomization =====================

/**
 * @tc.name: HandleSideBarCustomizationBothOverridden001
 * @tc.desc: When the customization overrides both changed properties the call reports
 *           "handled" and does not trigger a sidebar refresh.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, HandleSideBarCustomizationBothOverridden001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    TabViewCustomization applied;
    applied.visibilityMap[0] = TabVisibility::VISIBLE;
    applied.sectionMap[0] = MakeSection("SecA");
    tree.tabsPattern->appliedTabViewCustomization_ = applied;
    TabViewCustomization incoming;
    incoming.visibilityMap[1] = TabVisibility::HIDDEN;
    tree.tabsPattern->tabViewCustomization_ = incoming;

    auto handled = pattern->HandleSideBarCustomization(
        tree.tabsPattern, tree.tabContentNodes[0], tree.tabsNode, true, true);

    EXPECT_TRUE(handled);
    ASSERT_TRUE(tree.tabsPattern->appliedTabViewCustomization_.has_value());
    EXPECT_EQ(tree.tabsPattern->appliedTabViewCustomization_->visibilityMap.count(1), 0u);
    EXPECT_FALSE(HasChildWithTag(tree.columnNode, SIDEBAR_SECTION_HEADER_TAG));
}

/**
 * @tc.name: HandleSideBarCustomizationSectionOverriddenVisibilityNot001
 * @tc.desc: With only the section overridden, the remaining visibility change is treated
 *           as a sectioned tab and forces a sidebar refresh.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, HandleSideBarCustomizationSectionOverriddenVisibilityNot001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    TabViewCustomization applied;
    applied.sectionMap[0] = MakeSection("SecA");
    tree.tabsPattern->appliedTabViewCustomization_ = applied;
    TabViewCustomization incoming;
    incoming.visibilityMap[1] = TabVisibility::HIDDEN;
    tree.tabsPattern->tabViewCustomization_ = incoming;

    auto handled = pattern->HandleSideBarCustomization(
        tree.tabsPattern, tree.tabContentNodes[0], tree.tabsNode, true, true);

    EXPECT_TRUE(handled);
    // RefreshSideBarTabView synced the incoming customization into the applied one.
    ASSERT_TRUE(tree.tabsPattern->appliedTabViewCustomization_.has_value());
    EXPECT_EQ(tree.tabsPattern->appliedTabViewCustomization_->visibilityMap.count(1), 1u);
}

/**
 * @tc.name: HandleSideBarCustomizationExplicitlyUnsectioned001
 * @tc.desc: A sectionMap entry with an empty title marks the tab as explicitly
 *           unsectioned, so a plain visibility change is not handled here.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, HandleSideBarCustomizationExplicitlyUnsectioned001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    TabViewCustomization applied;
    applied.sectionMap[0] = MakeSection("");
    tree.tabsPattern->appliedTabViewCustomization_ = applied;

    auto handled = pattern->HandleSideBarCustomization(
        tree.tabsPattern, tree.tabContentNodes[0], tree.tabsNode, true, false);

    EXPECT_FALSE(handled);
    EXPECT_FALSE(HasChildWithTag(tree.columnNode, SIDEBAR_SECTION_HEADER_TAG));
}

/**
 * @tc.name: HandleSideBarCustomizationOriginalSection001
 * @tc.desc: Without customization, a tab that declares its own sidebar section still
 *           forces the rebuild path so an emptied section header can be hidden.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, HandleSideBarCustomizationOriginalSection001, TestSize.Level1)
{
    SideBarTabSetup sectionedTab;
    sectionedTab.section = MakeSection("SecA");
    SideBarContentTree tree;
    tree.Build({ sectionedTab, SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    ASSERT_FALSE(tree.tabsPattern->appliedTabViewCustomization_.has_value());

    auto handled = pattern->HandleSideBarCustomization(
        tree.tabsPattern, tree.tabContentNodes[0], tree.tabsNode, true, false);

    EXPECT_TRUE(handled);
    EXPECT_TRUE(HasChildWithTag(tree.columnNode, SIDEBAR_SECTION_HEADER_TAG));
}

/**
 * @tc.name: HandleSideBarCustomizationNoSection001
 * @tc.desc: A visibility-only change on an unsectioned tab is not handled here, leaving
 *           the caller to update the tab item directly.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, HandleSideBarCustomizationNoSection001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);

    auto handled = pattern->HandleSideBarCustomization(
        tree.tabsPattern, tree.tabContentNodes[0], tree.tabsNode, true, false);

    EXPECT_FALSE(handled);
    EXPECT_EQ(tree.columnNode->TotalChildCount(), 1);
    EXPECT_FALSE(HasChildWithTag(tree.columnNode, SIDEBAR_SECTION_HEADER_TAG));
}

/**
 * @tc.name: HandleSideBarCustomizationSectionChanged001
 * @tc.desc: A non-overridden section change always rebuilds the sidebar and reports
 *           handled, even when the visibility did not change.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, HandleSideBarCustomizationSectionChanged001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup(), SideBarTabSetup() });
    auto pattern = tree.ContentPattern(1);
    ASSERT_NE(pattern, nullptr);
    pattern->SetSidebarSection(MakeSection("SecB"));

    auto handled = pattern->HandleSideBarCustomization(
        tree.tabsPattern, tree.tabContentNodes[1], tree.tabsNode, false, true);

    EXPECT_TRUE(handled);
    EXPECT_TRUE(HasChildWithTag(tree.columnNode, SIDEBAR_SECTION_HEADER_TAG));
}

// ===================== UpdateSideBarTabItem =====================

/**
 * @tc.name: UpdateSideBarTabItemShouldHide001
 * @tc.desc: shouldHide short-circuits the search-filter lookup and hides the tab item.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, UpdateSideBarTabItemShouldHide001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    ASSERT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);

    pattern->UpdateSideBarTabItem(tree.tabsPattern, tree.tabContentNodes[0], tree.tabsNode, true);

    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::GONE);
}

/**
 * @tc.name: UpdateSideBarTabItemVisible001
 * @tc.desc: With no active search filter a visible default visibility restores the tab
 *           item, clearing a previous GONE state.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, UpdateSideBarTabItemVisible001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    tree.tabItemNodes[0]->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);

    pattern->UpdateSideBarTabItem(tree.tabsPattern, tree.tabContentNodes[0], tree.tabsNode, false);

    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);
}

/**
 * @tc.name: UpdateSideBarTabItemHiddenBySearchFilter001
 * @tc.desc: A visible default visibility is still hidden when the active search filter
 *           does not match the tab text.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, UpdateSideBarTabItemHiddenBySearchFilter001, TestSize.Level1)
{
    SideBarContentTree tree;
    tree.Build({ SideBarTabSetup() });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    tree.tabListPattern->activeSearchText_ = u"zzz";
    ASSERT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);

    pattern->UpdateSideBarTabItem(tree.tabsPattern, tree.tabContentNodes[0], tree.tabsNode, false);

    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::GONE);
}

/**
 * @tc.name: UpdateSideBarTabItemSearchFilterMatch001
 * @tc.desc: When the search filter matches the tab text the item stays visible.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, UpdateSideBarTabItemSearchFilterMatch001, TestSize.Level1)
{
    SideBarTabSetup tab;
    tab.text = "abcdef";
    SideBarContentTree tree;
    tree.Build({ tab });
    auto pattern = tree.ContentPattern(0);
    ASSERT_NE(pattern, nullptr);
    tree.tabListPattern->activeSearchText_ = u"abc";
    tree.tabItemNodes[0]->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);

    pattern->UpdateSideBarTabItem(tree.tabsPattern, tree.tabContentNodes[0], tree.tabsNode, false);

    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);
}

/**
 * @tc.name: UpdateSideBarTabItemUsesSwiperIndex001
 * @tc.desc: The search filter is consulted with the tab's swiper index, so only the
 *           matching tab of the two is hidden.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentSidebarTddTestNg, UpdateSideBarTabItemUsesSwiperIndex001, TestSize.Level1)
{
    SideBarTabSetup firstTab;
    firstTab.text = "alpha";
    SideBarTabSetup secondTab;
    secondTab.text = "beta";
    SideBarContentTree tree;
    tree.Build({ firstTab, secondTab });
    tree.tabListPattern->activeSearchText_ = u"alph";

    tree.ContentPattern(0)->UpdateSideBarTabItem(
        tree.tabsPattern, tree.tabContentNodes[0], tree.tabsNode, false);
    tree.ContentPattern(1)->UpdateSideBarTabItem(
        tree.tabsPattern, tree.tabContentNodes[1], tree.tabsNode, false);

    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);
    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[1]), VisibleType::GONE);
}
} // namespace OHOS::Ace::NG
