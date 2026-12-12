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
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_property.h"
#include "core/components_ng/pattern/swiper/swiper_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_tab_list_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/syntax/shallow_builder.h"
#include "core/components_v2/inspector/inspector_constants.h"

namespace OHOS::Ace::NG {
namespace {
using TabItemType = TabsSideBarTabListPattern::TabItemType;
using TabItemLayoutSwitchInfo = TabsSideBarTabListPattern::TabItemLayoutSwitchInfo;
using TabItemAnimItem = TabsSideBarTabListPattern::TabItemAnimItem;

constexpr float TDD3_EPSILON = 0.001f;
constexpr double TDD3_UNSET = -1.0;
constexpr char TDD3_TAB_ITEM_TAG[] = "TabsSideBarTabItem";
// Mirror of the anonymous-namespace constants in tabs_side_bar_tab_list_pattern.cpp.
const Dimension TDD3_ICON_TEXT_SPACE = 4.0_vp;
const Dimension TDD3_TAB_SPACING = 16.0_vp;
const Dimension TDD3_TAB_ITEM_SIZE = 56.0_vp;
const Dimension TDD3_TEXT_MAX_WIDTH = 48.0_vp;
const Dimension TDD3_TEXT_INNER_PADDING = 4.0_vp;
const Dimension TDD3_TEXT_FONT_SIZE = 10.0_fp;
const Dimension TDD3_ITEM_MARGIN = 8.0_vp;

RefPtr<Theme> GetTdd3Theme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return AceType::MakeRefPtr<DialogTheme>();
}

RefPtr<TabTheme> CreateTabTheme()
{
    auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
    return TabTheme::Builder().Build(themeConstants);
}

// --- Property readers (return TDD3_UNSET when the property is absent) ---

double ReadIdealWidth(const RefPtr<FrameNode>& node)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return TDD3_UNSET;
    }
    const auto& constraint = prop->GetCalcLayoutConstraint();
    if (!constraint || !constraint->selfIdealSize.has_value()) {
        return TDD3_UNSET;
    }
    auto width = constraint->selfIdealSize->Width();
    return width.has_value() ? width.value().GetDimension().Value() : TDD3_UNSET;
}

double ReadIdealHeight(const RefPtr<FrameNode>& node)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return TDD3_UNSET;
    }
    const auto& constraint = prop->GetCalcLayoutConstraint();
    if (!constraint || !constraint->selfIdealSize.has_value()) {
        return TDD3_UNSET;
    }
    auto height = constraint->selfIdealSize->Height();
    return height.has_value() ? height.value().GetDimension().Value() : TDD3_UNSET;
}

DimensionUnit ReadIdealWidthUnit(const RefPtr<FrameNode>& node)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return DimensionUnit::NONE;
    }
    const auto& constraint = prop->GetCalcLayoutConstraint();
    if (!constraint || !constraint->selfIdealSize.has_value()) {
        return DimensionUnit::NONE;
    }
    auto width = constraint->selfIdealSize->Width();
    return width.has_value() ? width.value().GetDimension().Unit() : DimensionUnit::NONE;
}

double ReadMaxWidth(const RefPtr<FrameNode>& node)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return TDD3_UNSET;
    }
    const auto& constraint = prop->GetCalcLayoutConstraint();
    if (!constraint || !constraint->maxSize.has_value()) {
        return TDD3_UNSET;
    }
    auto width = constraint->maxSize->Width();
    return width.has_value() ? width.value().GetDimension().Value() : TDD3_UNSET;
}

double ReadMinHeight(const RefPtr<FrameNode>& node)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return TDD3_UNSET;
    }
    const auto& constraint = prop->GetCalcLayoutConstraint();
    if (!constraint || !constraint->minSize.has_value()) {
        return TDD3_UNSET;
    }
    auto height = constraint->minSize->Height();
    return height.has_value() ? height.value().GetDimension().Value() : TDD3_UNSET;
}

constexpr int32_t EDGE_LEFT = 0;
constexpr int32_t EDGE_RIGHT = 1;
constexpr int32_t EDGE_TOP = 2;
constexpr int32_t EDGE_BOTTOM = 3;

double ReadMarginEdge(const RefPtr<FrameNode>& node, int32_t edge)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return TDD3_UNSET;
    }
    const auto& margin = prop->GetMarginProperty();
    if (!margin) {
        return TDD3_UNSET;
    }
    std::optional<CalcLength> value;
    if (edge == EDGE_LEFT) {
        value = margin->left;
    } else if (edge == EDGE_RIGHT) {
        value = margin->right;
    } else if (edge == EDGE_TOP) {
        value = margin->top;
    } else {
        value = margin->bottom;
    }
    return value.has_value() ? value.value().GetDimension().Value() : TDD3_UNSET;
}

double ReadTranslateY(const RefPtr<FrameNode>& node)
{
    auto renderContext = node ? node->GetRenderContext() : nullptr;
    if (!renderContext) {
        return TDD3_UNSET;
    }
    auto translate = renderContext->GetTransformTranslate();
    return translate.has_value() ? translate.value().y.Value() : TDD3_UNSET;
}

float ReadScaleX(const RefPtr<FrameNode>& node)
{
    auto renderContext = node ? node->GetRenderContext() : nullptr;
    if (!renderContext) {
        return -1.0f;
    }
    auto scale = renderContext->GetTransformScale();
    return scale.has_value() ? scale.value().x : -1.0f;
}

double ReadFontSize(const RefPtr<FrameNode>& node)
{
    auto prop = node ? node->GetLayoutProperty<TextLayoutProperty>() : nullptr;
    if (!prop) {
        return TDD3_UNSET;
    }
    auto fontSize = prop->GetFontSize();
    return fontSize.has_value() ? fontSize.value().Value() : TDD3_UNSET;
}

float ReadLayoutWeight(const RefPtr<FrameNode>& node)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return -1.0f;
    }
    return prop->magicItemProperty_.GetLayoutWeight().value_or(-1.0f);
}

LayoutCalPolicy ReadHeightLayoutPolicy(const RefPtr<FrameNode>& node)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return LayoutCalPolicy::NO_MATCH;
    }
    auto policy = prop->GetLayoutPolicyProperty();
    return policy.has_value() ? policy.value().heightLayoutPolicy_.value_or(LayoutCalPolicy::NO_MATCH)
                              : LayoutCalPolicy::NO_MATCH;
}

// Per-tab description used to build the sidebar tab-list tree.
struct Tdd3TabConfig {
    std::string text = "tab";
    std::string icon = "icon.png";
    bool useSymbol = false;
    bool useBuilder = false;
    TabBarStyle style = TabBarStyle::NOSTYLE;
    bool makeRow = true;
    bool makeIcon = true;
    bool makeText = true;
    std::string rowTag = V2::ROW_ETS_TAG;
};

// Sidebar tab-list tree:
//   tabsNode > swiper > N x TabContentNode
//   hostNode > columnNode > N x tabItemNode > rowNode > (iconNode, textNode)
struct SidebarItemTree {
    RefPtr<FrameNode> hostNode;
    RefPtr<FrameNode> columnNode;
    RefPtr<FrameNode> sideBarNode;
    RefPtr<TabsSideBarTabListPattern> pattern;
    RefPtr<TabsNode> tabsNode;
    RefPtr<FrameNode> swiperNode;
    std::vector<RefPtr<TabContentNode>> tabContentNodes;
    std::vector<RefPtr<FrameNode>> tabItemNodes;
    std::vector<RefPtr<FrameNode>> rowNodes;
    std::vector<RefPtr<FrameNode>> iconNodes;
    std::vector<RefPtr<FrameNode>> textNodes;

    void Build(const std::vector<Tdd3TabConfig>& configs)
    {
        tabsNode = AceType::MakeRefPtr<TabsNode>(V2::TABS_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsPattern>(), false);
        tabsNode->InitializePatternAndContext();
        ElementRegister::GetInstance()->AddUINode(tabsNode);
        tabsNode->GetLayoutProperty<TabsLayoutProperty>()->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
        swiperNode = FrameNode::GetOrCreateFrameNode(V2::SWIPER_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<SwiperPattern>(); });
        swiperNode->MountToParent(tabsNode);
        pattern = AceType::MakeRefPtr<TabsSideBarTabListPattern>();
        hostNode = FrameNode::CreateFrameNode("SideBarTabList",
            ElementRegister::GetInstance()->MakeUniqueId(), pattern);
        columnNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
        columnNode->MountToParent(hostNode);
        pattern->SetColumnNode(columnNode);
        pattern->SetTabsNode(tabsNode);
        for (const auto& config : configs) {
            AddTab(config);
        }
    }

    void AddTab(const Tdd3TabConfig& config)
    {
        auto tabContentNode = TabContentNode::GetOrCreateTabContentNode(V2::TAB_CONTENT_ITEM_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() -> RefPtr<Pattern> {
                auto shallowBuilder = AceType::MakeRefPtr<ShallowBuilder>(nullptr);
                return AceType::MakeRefPtr<TabContentPattern>(shallowBuilder);
            });
        auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
        tabContentPattern->tabBarParam_.SetText(config.text);
        tabContentPattern->tabBarParam_.SetIcon(config.icon);
        if (config.useSymbol) {
            TabBarSymbol symbol;
            tabContentPattern->tabBarParam_.SetSymbol(symbol);
        }
        if (config.useBuilder) {
            tabContentPattern->tabBarParam_.SetBuilder([]() {});
        }
        tabContentPattern->SetTabBarStyle(config.style);
        tabContentNode->MountToParent(swiperNode);

        auto tabItemNode = FrameNode::GetOrCreateFrameNode(TDD3_TAB_ITEM_TAG,
            tabContentNode->GetSideBarTabBarItemId(),
            []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
        tabItemNode->MountToParent(columnNode);
        RefPtr<FrameNode> rowNode;
        RefPtr<FrameNode> iconNode;
        RefPtr<FrameNode> textNode;
        if (config.makeRow) {
            rowNode = FrameNode::CreateFrameNode(config.rowTag,
                ElementRegister::GetInstance()->MakeUniqueId(),
                AceType::MakeRefPtr<LinearLayoutPattern>(true));
            // Mirror CreateOrUpdateTabItemTextAndIcon: a Row container lays out horizontally.
            auto rowProp = rowNode->GetLayoutProperty<LinearLayoutProperty>();
            if (rowProp) {
                rowProp->UpdateFlexDirection(FlexDirection::ROW);
                rowProp->SetIsVertical(false);
            }
            rowNode->MountToParent(tabItemNode);
            if (config.makeIcon) {
                iconNode = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG,
                    ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ImagePattern>());
                iconNode->MountToParent(rowNode);
            }
            if (config.makeText) {
                textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
                    ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
                textNode->MountToParent(rowNode);
            }
        }
        tabContentNodes.push_back(tabContentNode);
        tabItemNodes.push_back(tabItemNode);
        rowNodes.push_back(rowNode);
        iconNodes.push_back(iconNode);
        textNodes.push_back(textNode);
    }

    // Wire a TabsSideBarPattern so ResolveCollapsedLayoutMode / ApplyCurrentLayoutModeToTabItem resolve.
    void AttachSideBar(bool collapsedMode, bool resizable = true)
    {
        sideBarNode = FrameNode::CreateFrameNode(V2::TABS_SIDE_BAR_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsSideBarPattern>());
        sideBarNode->MountToParent(tabsNode);
        auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
        tabsPattern->sideBarNode_ = sideBarNode;
        auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
        sideBarPattern->isCollapsedLayoutMode_ = collapsedMode;
        tabsNode->GetLayoutProperty<TabsLayoutProperty>()->UpdateSidebarResizable(resizable);
    }

    RefPtr<LinearLayoutProperty> RowProperty(int32_t index)
    {
        return rowNodes[index] ? rowNodes[index]->GetLayoutProperty<LinearLayoutProperty>() : nullptr;
    }
};

TabItemLayoutSwitchInfo MakeSwitchInfo(const SidebarItemTree& tree, int32_t index, TabItemType type)
{
    TabItemLayoutSwitchInfo info;
    info.tabItemNode = tree.tabItemNodes[index];
    info.rowNode = tree.rowNodes[index];
    info.iconNode = tree.iconNodes[index];
    info.textNode = tree.textNodes[index];
    info.type = type;
    return info;
}

// Drain the after-layout task queue: the spring finish callback re-schedules a task,
// so a single flush is not enough to reach the settled state.
void FlushAllAfterLayoutTasks(UITaskScheduler& taskScheduler)
{
    constexpr int32_t MAX_FLUSH_ROUND = 8;
    int32_t round = 0;
    while (!taskScheduler.afterLayoutTasks_.empty() && round++ < MAX_FLUSH_ROUND) {
        taskScheduler.FlushAfterLayoutTask();
    }
}
} // namespace

class TabsSidebarTabListTdd3TestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetTdd3Theme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetTdd3Theme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }
    static void TearDownTestSuite()
    {
        TestNG::TearDownTestSuite();
        g_isConfigChangePerform = false;
    }

    void SetUp() override
    {
        TabsTestNg::SetUp();
        // Drop tasks left over by a previous case so the animation assertions stay local.
        auto& taskScheduler = MockPipelineContext::GetCurrent()->taskScheduler_;
        if (taskScheduler) {
            taskScheduler->afterLayoutTasks_.clear();
        }
    }
};

// ===================== ApplyRowNodeLayoutProperties =====================

/**
 * @tc.name: ApplyRowNodeLayoutPropertiesCollapsedIconText001
 * @tc.desc: In collapsed layout an ICON_AND_TEXT row becomes a centered COLUMN with a
 *           4vp icon-text gap and a fixed 56vp ideal width.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyRowNodeLayoutPropertiesCollapsedIconText001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto rowNode = tree.rowNodes[0];
    ASSERT_NE(rowNode, nullptr);

    tree.pattern->ApplyRowNodeLayoutProperties(rowNode, true, TabItemType::ICON_AND_TEXT);

    auto rowProp = rowNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::ROW), FlexDirection::COLUMN);
    EXPECT_TRUE(rowProp->IsVertical());
    EXPECT_EQ(rowProp->GetMainAxisAlign().value_or(FlexAlign::FLEX_START), FlexAlign::CENTER);
    EXPECT_EQ(rowProp->GetCrossAxisAlign().value_or(FlexAlign::FLEX_START), FlexAlign::CENTER);
    ASSERT_TRUE(rowProp->GetSpace().has_value());
    EXPECT_NEAR(rowProp->GetSpace().value().Value(), TDD3_ICON_TEXT_SPACE.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadIdealWidth(rowNode), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
    EXPECT_EQ(ReadIdealWidthUnit(rowNode), DimensionUnit::VP);
}

/**
 * @tc.name: ApplyRowNodeLayoutPropertiesExpandedIconText001
 * @tc.desc: In expanded layout an ICON_AND_TEXT row is a start-aligned ROW filling the
 *           full tab item width with no extra space.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyRowNodeLayoutPropertiesExpandedIconText001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto rowNode = tree.rowNodes[0];
    ASSERT_NE(rowNode, nullptr);
    tree.pattern->ApplyRowNodeLayoutProperties(rowNode, true, TabItemType::ICON_AND_TEXT);

    tree.pattern->ApplyRowNodeLayoutProperties(rowNode, false, TabItemType::ICON_AND_TEXT);

    auto rowProp = rowNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_FALSE(rowProp->IsVertical());
    EXPECT_EQ(rowProp->GetMainAxisAlign().value_or(FlexAlign::CENTER), FlexAlign::FLEX_START);
    EXPECT_EQ(rowProp->GetCrossAxisAlign().value_or(FlexAlign::FLEX_START), FlexAlign::CENTER);
    ASSERT_TRUE(rowProp->GetSpace().has_value());
    EXPECT_NEAR(rowProp->GetSpace().value().Value(), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadIdealWidth(rowNode), 1.0, TDD3_EPSILON);
    EXPECT_EQ(ReadIdealWidthUnit(rowNode), DimensionUnit::PERCENT);
}

/**
 * @tc.name: ApplyRowNodeLayoutPropertiesCollapsedTextOnly001
 * @tc.desc: TEXT_ONLY and ICON_ONLY rows keep their ROW direction in collapsed layout
 *           and get a zero space, but still receive the centered narrow properties.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyRowNodeLayoutPropertiesCollapsedTextOnly001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig(), Tdd3TabConfig() });
    auto textOnlyRow = tree.rowNodes[0];
    auto iconOnlyRow = tree.rowNodes[1];
    ASSERT_NE(textOnlyRow, nullptr);
    ASSERT_NE(iconOnlyRow, nullptr);

    tree.pattern->ApplyRowNodeLayoutProperties(textOnlyRow, true, TabItemType::TEXT_ONLY);
    tree.pattern->ApplyRowNodeLayoutProperties(iconOnlyRow, true, TabItemType::ICON_ONLY);

    auto textProp = textOnlyRow->GetLayoutProperty<LinearLayoutProperty>();
    auto iconProp = iconOnlyRow->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(textProp, nullptr);
    ASSERT_NE(iconProp, nullptr);
    EXPECT_EQ(textProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_EQ(iconProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_NEAR(textProp->GetSpace().value_or(Dimension(1.0_vp)).Value(), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(iconProp->GetSpace().value_or(Dimension(1.0_vp)).Value(), 0.0, TDD3_EPSILON);
    EXPECT_EQ(textProp->GetMainAxisAlign().value_or(FlexAlign::FLEX_START), FlexAlign::CENTER);
    EXPECT_NEAR(ReadIdealWidth(textOnlyRow), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
}

// ===================== ApplyTabItemNodeLayoutProperties =====================

/**
 * @tc.name: ApplyTabItemNodeLayoutPropertiesCollapsed001
 * @tc.desc: Collapsed layout pins the tab item to a 56vp x 56vp square with the theme
 *           item height as minimum and the FIX_AT_IDEAL_SIZE height policy.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyTabItemNodeLayoutPropertiesCollapsed001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    ASSERT_NE(tabTheme, nullptr);
    auto tabItemNode = tree.tabItemNodes[0];
    ASSERT_NE(tabItemNode, nullptr);

    tree.pattern->ApplyTabItemNodeLayoutProperties(tabItemNode, true, tabTheme);

    EXPECT_NEAR(ReadIdealWidth(tabItemNode), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadIdealHeight(tabItemNode), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
    EXPECT_EQ(ReadIdealWidthUnit(tabItemNode), DimensionUnit::VP);
    EXPECT_NEAR(ReadMinHeight(tabItemNode), tabTheme->GetSideBarListItemHeight().Value(), TDD3_EPSILON);
    EXPECT_EQ(ReadHeightLayoutPolicy(tabItemNode), LayoutCalPolicy::FIX_AT_IDEAL_SIZE);
}

/**
 * @tc.name: ApplyTabItemNodeLayoutPropertiesExpanded001
 * @tc.desc: Expanded layout lets the tab item wrap its content at 100% width while
 *           keeping the theme item height as minimum height; the nullopt ideal height
 *           leaves the previously written 56vp value in place.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyTabItemNodeLayoutPropertiesExpanded001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    ASSERT_NE(tabTheme, nullptr);
    auto tabItemNode = tree.tabItemNodes[0];
    tree.pattern->ApplyTabItemNodeLayoutProperties(tabItemNode, true, tabTheme);

    tree.pattern->ApplyTabItemNodeLayoutProperties(tabItemNode, false, tabTheme);

    EXPECT_NEAR(ReadIdealWidth(tabItemNode), 1.0, TDD3_EPSILON);
    EXPECT_EQ(ReadIdealWidthUnit(tabItemNode), DimensionUnit::PERCENT);
    // The expanded CalcSize carries a nullopt height and UpdateSizeWithCheck skips empty
    // components, so the collapsed 56vp ideal height survives until an explicit clear.
    EXPECT_NEAR(ReadIdealHeight(tabItemNode), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMinHeight(tabItemNode), tabTheme->GetSideBarListItemHeight().Value(), TDD3_EPSILON);
    EXPECT_EQ(ReadHeightLayoutPolicy(tabItemNode), LayoutCalPolicy::WRAP_CONTENT);
}

// ===================== ApplyIconNodeLayoutProperties =====================

/**
 * @tc.name: ApplyIconNodeLayoutPropertiesCollapsed001
 * @tc.desc: In collapsed layout the icon has no left/right margin because the row
 *           centers it; in expanded layout both edges use the 8vp item margin.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyIconNodeLayoutPropertiesCollapsed001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto iconNode = tree.iconNodes[0];
    ASSERT_NE(iconNode, nullptr);

    tree.pattern->ApplyIconNodeLayoutProperties(iconNode, true, TabItemType::ICON_AND_TEXT);
    EXPECT_NEAR(ReadMarginEdge(iconNode, EDGE_LEFT), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(iconNode, EDGE_RIGHT), 0.0, TDD3_EPSILON);

    tree.pattern->ApplyIconNodeLayoutProperties(iconNode, false, TabItemType::ICON_AND_TEXT);
    EXPECT_NEAR(ReadMarginEdge(iconNode, EDGE_LEFT), TDD3_ITEM_MARGIN.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(iconNode, EDGE_RIGHT), TDD3_ITEM_MARGIN.Value(), TDD3_EPSILON);
}

/**
 * @tc.name: ApplyIconNodeLayoutPropertiesTypeIndependent001
 * @tc.desc: The icon margin only depends on the layout mode, so ICON_ONLY items get the
 *           same narrow-mode zero margins as ICON_AND_TEXT items.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyIconNodeLayoutPropertiesTypeIndependent001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto iconNode = tree.iconNodes[0];
    ASSERT_NE(iconNode, nullptr);

    tree.pattern->ApplyIconNodeLayoutProperties(iconNode, false, TabItemType::ICON_ONLY);
    EXPECT_NEAR(ReadMarginEdge(iconNode, EDGE_LEFT), TDD3_ITEM_MARGIN.Value(), TDD3_EPSILON);

    tree.pattern->ApplyIconNodeLayoutProperties(iconNode, true, TabItemType::ICON_ONLY);
    EXPECT_NEAR(ReadMarginEdge(iconNode, EDGE_LEFT), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(iconNode, EDGE_RIGHT), 0.0, TDD3_EPSILON);
}

// ===================== ApplyTextNodeLayoutProperties =====================

/**
 * @tc.name: ApplyTextNodeLayoutPropertiesCollapsedIconText001
 * @tc.desc: Collapsed ICON_AND_TEXT text uses the 10fp caption font, centered single
 *           line with ellipsis, a 48vp max width and 4vp inner padding.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyTextNodeLayoutPropertiesCollapsedIconText001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    auto textNode = tree.textNodes[0];
    ASSERT_NE(textNode, nullptr);

    tree.pattern->ApplyTextNodeLayoutProperties(textNode, true, tabTheme, TabItemType::ICON_AND_TEXT);

    auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textProp, nullptr);
    EXPECT_NEAR(ReadFontSize(textNode), TDD3_TEXT_FONT_SIZE.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadLayoutWeight(textNode), 0.0f, TDD3_EPSILON);
    EXPECT_EQ(textProp->GetTextAlign().value_or(TextAlign::START), TextAlign::CENTER);
    EXPECT_EQ(textProp->GetMaxLines().value_or(0), 1u);
    EXPECT_EQ(textProp->GetTextOverflow().value_or(TextOverflow::CLIP), TextOverflow::ELLIPSIS);
    EXPECT_NEAR(ReadMaxWidth(textNode), TDD3_TEXT_MAX_WIDTH.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(textNode, EDGE_LEFT), TDD3_TEXT_INNER_PADDING.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(textNode, EDGE_TOP), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(textNode, EDGE_BOTTOM), 0.0, TDD3_EPSILON);
}

/**
 * @tc.name: ApplyTextNodeLayoutPropertiesCollapsedTextOnly001
 * @tc.desc: Collapsed TEXT_ONLY items keep the user font size (no caption override) but
 *           still get the centered narrow-mode text properties.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyTextNodeLayoutPropertiesCollapsedTextOnly001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    auto textNode = tree.textNodes[0];
    ASSERT_NE(textNode, nullptr);
    auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textProp, nullptr);
    textProp->UpdateFontSize(20.0_fp);

    tree.pattern->ApplyTextNodeLayoutProperties(textNode, true, tabTheme, TabItemType::TEXT_ONLY);

    EXPECT_NEAR(ReadFontSize(textNode), 20.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadLayoutWeight(textNode), 0.0f, TDD3_EPSILON);
    EXPECT_EQ(textProp->GetTextAlign().value_or(TextAlign::START), TextAlign::CENTER);
    EXPECT_NEAR(ReadMaxWidth(textNode), TDD3_TEXT_MAX_WIDTH.Value(), TDD3_EPSILON);
}

/**
 * @tc.name: ApplyTextNodeLayoutPropertiesExpanded001
 * @tc.desc: Expanded layout restores the theme font size, layout weight 1, start
 *           alignment, clears the narrow max width and uses 8vp horizontal margins.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyTextNodeLayoutPropertiesExpanded001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    ASSERT_NE(tabTheme, nullptr);
    auto textNode = tree.textNodes[0];
    tree.pattern->ApplyTextNodeLayoutProperties(textNode, true, tabTheme, TabItemType::ICON_AND_TEXT);
    ASSERT_NEAR(ReadMaxWidth(textNode), TDD3_TEXT_MAX_WIDTH.Value(), TDD3_EPSILON);

    tree.pattern->ApplyTextNodeLayoutProperties(textNode, false, tabTheme, TabItemType::ICON_AND_TEXT);

    auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textProp, nullptr);
    EXPECT_NEAR(ReadFontSize(textNode), tabTheme->GetSideBarTextFontSize().Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadLayoutWeight(textNode), 1.0f, TDD3_EPSILON);
    EXPECT_EQ(textProp->GetTextAlign().value_or(TextAlign::CENTER), TextAlign::START);
    EXPECT_NEAR(ReadMaxWidth(textNode), TDD3_UNSET, TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(textNode, EDGE_LEFT), TDD3_ITEM_MARGIN.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(textNode, EDGE_RIGHT), TDD3_ITEM_MARGIN.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(textNode, EDGE_TOP), tabTheme->GetSideBarPaddingLevel4().Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(textNode, EDGE_BOTTOM), tabTheme->GetSideBarPaddingLevel4().Value(), TDD3_EPSILON);
}

/**
 * @tc.name: ApplyTextNodeLayoutPropertiesNonTextNode001
 * @tc.desc: A node without a TextLayoutProperty skips the font branch but still gets
 *           the narrow-mode margins from the generic layout property.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyTextNodeLayoutPropertiesNonTextNode001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    auto iconNode = tree.iconNodes[0];
    ASSERT_NE(iconNode, nullptr);
    ASSERT_EQ(iconNode->GetLayoutProperty<TextLayoutProperty>(), nullptr);

    tree.pattern->ApplyTextNodeLayoutProperties(iconNode, true, tabTheme, TabItemType::ICON_AND_TEXT);

    EXPECT_NEAR(ReadMarginEdge(iconNode, EDGE_LEFT), TDD3_TEXT_INNER_PADDING.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(iconNode, EDGE_RIGHT), TDD3_TEXT_INNER_PADDING.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(iconNode, EDGE_TOP), 0.0, TDD3_EPSILON);
}

// ===================== ApplyTabItemLayoutProperties =====================

/**
 * @tc.name: ApplyTabItemLayoutPropertiesDispatch001
 * @tc.desc: The dispatcher forwards to all four sub-functions: row direction, tab item
 *           size, icon margin and text alignment are all updated in one call.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyTabItemLayoutPropertiesDispatch001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    ASSERT_NE(tabTheme, nullptr);

    tree.pattern->ApplyTabItemLayoutProperties(tree.rowNodes[0], tree.iconNodes[0], tree.textNodes[0],
        tree.tabItemNodes[0], true, tabTheme, TabItemType::ICON_AND_TEXT);

    auto rowProp = tree.rowNodes[0]->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::ROW), FlexDirection::COLUMN);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(tree.iconNodes[0], EDGE_LEFT), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadFontSize(tree.textNodes[0]), TDD3_TEXT_FONT_SIZE.Value(), TDD3_EPSILON);
}

/**
 * @tc.name: ApplyTabItemLayoutPropertiesWithoutIconText001
 * @tc.desc: A null icon/text pair is skipped, while the row and the tab item container
 *           still receive the expanded layout properties.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyTabItemLayoutPropertiesWithoutIconText001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    ASSERT_NE(tabTheme, nullptr);
    tree.pattern->ApplyTabItemNodeLayoutProperties(tree.tabItemNodes[0], true, tabTheme);

    tree.pattern->ApplyTabItemLayoutProperties(tree.rowNodes[0], nullptr, nullptr,
        tree.tabItemNodes[0], false, tabTheme, TabItemType::ICON_AND_TEXT);

    auto rowProp = tree.rowNodes[0]->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), 1.0, TDD3_EPSILON);
    EXPECT_EQ(ReadIdealWidthUnit(tree.tabItemNodes[0]), DimensionUnit::PERCENT);
    EXPECT_EQ(ReadHeightLayoutPolicy(tree.tabItemNodes[0]), LayoutCalPolicy::WRAP_CONTENT);
}

// ===================== UpdateTabItemColumnContainer =====================

/**
 * @tc.name: UpdateTabItemColumnContainerCollapsed001
 * @tc.desc: Collapsed layout gives the column a 16vp item spacing, centered cross axis
 *           and clears the padding.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, UpdateTabItemColumnContainerCollapsed001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto columnProp = tree.columnNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(columnProp, nullptr);

    tree.pattern->UpdateTabItemColumnContainer(tree.columnNode, true);

    ASSERT_TRUE(columnProp->GetSpace().has_value());
    EXPECT_NEAR(columnProp->GetSpace().value().Value(), TDD3_TAB_SPACING.Value(), TDD3_EPSILON);
    EXPECT_EQ(columnProp->GetCrossAxisAlign().value_or(FlexAlign::FLEX_START), FlexAlign::CENTER);
    const auto& padding = columnProp->GetPaddingProperty();
    ASSERT_NE(padding, nullptr);
    EXPECT_FALSE(padding->left.has_value());
    EXPECT_FALSE(padding->top.has_value());
}

/**
 * @tc.name: UpdateTabItemColumnContainerExpanded001
 * @tc.desc: Expanded layout resets the column spacing to zero and aligns items to the
 *           start of the cross axis.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, UpdateTabItemColumnContainerExpanded001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto columnProp = tree.columnNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(columnProp, nullptr);
    tree.pattern->UpdateTabItemColumnContainer(tree.columnNode, true);

    tree.pattern->UpdateTabItemColumnContainer(tree.columnNode, false);

    ASSERT_TRUE(columnProp->GetSpace().has_value());
    EXPECT_NEAR(columnProp->GetSpace().value().Value(), 0.0, TDD3_EPSILON);
    EXPECT_EQ(columnProp->GetCrossAxisAlign().value_or(FlexAlign::CENTER), FlexAlign::FLEX_START);
}

// ===================== CollectTabItemSwitchInfo =====================

/**
 * @tc.name: CollectTabItemSwitchInfoIconAndText001
 * @tc.desc: An icon+text item whose row direction differs from the target is collected
 *           with both child nodes resolved by tag.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CollectTabItemSwitchInfoIconAndText001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    ASSERT_NE(tree.swiperNode, nullptr);

    auto info = tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 0, FlexDirection::COLUMN);

    ASSERT_TRUE(info.has_value());
    EXPECT_EQ(info.value().type, TabItemType::ICON_AND_TEXT);
    EXPECT_EQ(info.value().tabItemNode, tree.tabItemNodes[0]);
    EXPECT_EQ(info.value().rowNode, tree.rowNodes[0]);
    EXPECT_EQ(info.value().iconNode, tree.iconNodes[0]);
    EXPECT_EQ(info.value().textNode, tree.textNodes[0]);
}

/**
 * @tc.name: CollectTabItemSwitchInfoSameDirection001
 * @tc.desc: An icon+text item already laid out in the target direction needs no switch
 *           and is skipped.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CollectTabItemSwitchInfoSameDirection001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    rowProp->UpdateFlexDirection(FlexDirection::COLUMN);

    auto info = tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 0, FlexDirection::COLUMN);

    EXPECT_FALSE(info.has_value());
}

/**
 * @tc.name: CollectTabItemSwitchInfoSkippedStyles001
 * @tc.desc: SUBTABBATSTYLE items, custom content items and builder items manage their
 *           own layout, so none of them is collected.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CollectTabItemSwitchInfoSkippedStyles001, TestSize.Level1)
{
    Tdd3TabConfig subTabConfig;
    subTabConfig.style = TabBarStyle::SUBTABBATSTYLE;
    Tdd3TabConfig builderConfig;
    builderConfig.useBuilder = true;
    Tdd3TabConfig contentConfig;
    SidebarItemTree tree;
    tree.Build({ subTabConfig, builderConfig, contentConfig });
    auto contentNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    tree.tabContentNodes[2]->GetPattern<TabContentPattern>()->tabBarParam_.SetContent(contentNode);

    EXPECT_FALSE(tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 0, FlexDirection::COLUMN).has_value());
    EXPECT_FALSE(tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 1, FlexDirection::COLUMN).has_value());
    EXPECT_FALSE(tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 2, FlexDirection::COLUMN).has_value());
}

/**
 * @tc.name: CollectTabItemSwitchInfoTextOnly001
 * @tc.desc: A text-only item is always collected (it still needs narrow properties)
 *           even when its row direction already matches the target.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CollectTabItemSwitchInfoTextOnly001, TestSize.Level1)
{
    Tdd3TabConfig textOnly;
    textOnly.icon = "";
    SidebarItemTree tree;
    tree.Build({ textOnly });
    tree.rowNodes[0]->RemoveChild(tree.iconNodes[0]);

    auto info = tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 0, FlexDirection::ROW);

    ASSERT_TRUE(info.has_value());
    EXPECT_EQ(info.value().type, TabItemType::TEXT_ONLY);
    EXPECT_EQ(info.value().iconNode, nullptr);
    EXPECT_EQ(info.value().textNode, tree.textNodes[0]);
}

/**
 * @tc.name: CollectTabItemSwitchInfoIconOnly001
 * @tc.desc: An icon-only item is collected as ICON_ONLY, and a symbol counts as an icon
 *           so symbol items are collected too.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CollectTabItemSwitchInfoIconOnly001, TestSize.Level1)
{
    Tdd3TabConfig iconOnly;
    iconOnly.text = "";
    Tdd3TabConfig symbolOnly;
    symbolOnly.text = "";
    symbolOnly.icon = "";
    symbolOnly.useSymbol = true;
    SidebarItemTree tree;
    tree.Build({ iconOnly, symbolOnly });
    tree.rowNodes[0]->RemoveChild(tree.textNodes[0]);

    auto info = tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 0, FlexDirection::ROW);
    ASSERT_TRUE(info.has_value());
    EXPECT_EQ(info.value().type, TabItemType::ICON_ONLY);
    EXPECT_EQ(info.value().iconNode, tree.iconNodes[0]);

    auto symbolInfo = tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 1, FlexDirection::ROW);
    ASSERT_TRUE(symbolInfo.has_value());
    EXPECT_EQ(symbolInfo.value().type, TabItemType::ICON_ONLY);
}

/**
 * @tc.name: CollectTabItemSwitchInfoNoIconNoText001
 * @tc.desc: A tab bar param without icon, symbol and text yields no item type, so the
 *           item is skipped.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CollectTabItemSwitchInfoNoIconNoText001, TestSize.Level1)
{
    Tdd3TabConfig emptyConfig;
    emptyConfig.text = "";
    emptyConfig.icon = "";
    SidebarItemTree tree;
    tree.Build({ emptyConfig });

    auto info = tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 0, FlexDirection::COLUMN);

    EXPECT_FALSE(info.has_value());
}

/**
 * @tc.name: CollectTabItemSwitchInfoNonRowChild001
 * @tc.desc: A tab item whose first child is not a Row (or has no child at all) is
 *           skipped because the layout switch only applies to Row containers.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CollectTabItemSwitchInfoNonRowChild001, TestSize.Level1)
{
    Tdd3TabConfig columnConfig;
    columnConfig.rowTag = V2::COLUMN_ETS_TAG;
    Tdd3TabConfig emptyItemConfig;
    emptyItemConfig.makeRow = false;
    SidebarItemTree tree;
    tree.Build({ columnConfig, emptyItemConfig });

    EXPECT_FALSE(tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 0, FlexDirection::COLUMN).has_value());
    EXPECT_FALSE(tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 1, FlexDirection::COLUMN).has_value());
}

/**
 * @tc.name: CollectTabItemSwitchInfoMissingChildNode001
 * @tc.desc: An icon+text item whose row misses the text child cannot be animated and is
 *           skipped; the same holds when only the icon is missing for icon-only items.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CollectTabItemSwitchInfoMissingChildNode001, TestSize.Level1)
{
    Tdd3TabConfig iconAndText;
    Tdd3TabConfig iconOnly;
    iconOnly.text = "";
    SidebarItemTree tree;
    tree.Build({ iconAndText, iconOnly });
    tree.rowNodes[0]->RemoveChild(tree.textNodes[0]);
    tree.rowNodes[1]->RemoveChild(tree.iconNodes[1]);

    EXPECT_FALSE(tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 0, FlexDirection::COLUMN).has_value());
    EXPECT_FALSE(tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 1, FlexDirection::COLUMN).has_value());
}

/**
 * @tc.name: CollectTabItemSwitchInfoNoTabItemNode001
 * @tc.desc: When the swiper index has no matching tab item node in the column, nothing
 *           is collected.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CollectTabItemSwitchInfoNoTabItemNode001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    tree.columnNode->RemoveChild(tree.tabItemNodes[0]);

    auto info = tree.pattern->CollectTabItemSwitchInfo(tree.swiperNode, 0, FlexDirection::COLUMN);

    EXPECT_FALSE(info.has_value());
}

// ===================== UpdateTabItemLayoutMode =====================

/**
 * @tc.name: UpdateTabItemLayoutModeCollapsedSwitch001
 * @tc.desc: Switching to the collapsed layout caches the mode, updates the column
 *           container, applies the narrow row layout and starts the spring animation.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, UpdateTabItemLayoutModeCollapsedSwitch001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    ASSERT_FALSE(tree.pattern->isCollapsedLayout_);
    ASSERT_FALSE(tree.pattern->tabItemLayoutSwitchAnimationRunning_);

    tree.pattern->UpdateTabItemLayoutMode(true);

    EXPECT_TRUE(tree.pattern->isCollapsedLayout_);
    EXPECT_TRUE(tree.pattern->tabItemLayoutSwitchAnimationRunning_);
    auto columnProp = tree.columnNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(columnProp, nullptr);
    EXPECT_NEAR(columnProp->GetSpace().value_or(Dimension(0.0_vp)).Value(),
        TDD3_TAB_SPACING.Value(), TDD3_EPSILON);
    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::ROW), FlexDirection::COLUMN);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
}

/**
 * @tc.name: UpdateTabItemLayoutModeNoSwitchItems001
 * @tc.desc: When every tab manages its own layout, no switch item is collected, so the
 *           column container keeps its original spacing and no animation is started.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, UpdateTabItemLayoutModeNoSwitchItems001, TestSize.Level1)
{
    Tdd3TabConfig subTabConfig;
    subTabConfig.style = TabBarStyle::SUBTABBATSTYLE;
    SidebarItemTree tree;
    tree.Build({ subTabConfig });
    auto columnProp = tree.columnNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(columnProp, nullptr);

    tree.pattern->UpdateTabItemLayoutMode(true);

    EXPECT_TRUE(tree.pattern->isCollapsedLayout_);
    EXPECT_FALSE(tree.pattern->tabItemLayoutSwitchAnimationRunning_);
    EXPECT_FALSE(columnProp->GetSpace().has_value());
}

/**
 * @tc.name: UpdateTabItemLayoutModeWithoutTabContent001
 * @tc.desc: A swiper without tab content returns early, but the requested layout mode
 *           is still cached for the section layout rebuild.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, UpdateTabItemLayoutModeWithoutTabContent001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({});
    auto columnProp = tree.columnNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(columnProp, nullptr);

    tree.pattern->UpdateTabItemLayoutMode(true);

    EXPECT_TRUE(tree.pattern->isCollapsedLayout_);
    EXPECT_FALSE(columnProp->GetSpace().has_value());
    EXPECT_FALSE(tree.pattern->tabItemLayoutSwitchAnimationRunning_);
}

/**
 * @tc.name: UpdateTabItemLayoutModeBackToExpanded001
 * @tc.desc: Switching back to the expanded layout restores the row direction, clears
 *           the column spacing and clears the cached collapsed flag.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, UpdateTabItemLayoutModeBackToExpanded001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    tree.pattern->UpdateTabItemLayoutMode(true);
    ASSERT_TRUE(tree.pattern->isCollapsedLayout_);
    tree.pattern->tabItemLayoutSwitchAnimationRunning_ = false;

    tree.pattern->UpdateTabItemLayoutMode(false);

    EXPECT_FALSE(tree.pattern->isCollapsedLayout_);
    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    auto columnProp = tree.columnNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(columnProp, nullptr);
    EXPECT_NEAR(columnProp->GetSpace().value_or(Dimension(1.0_vp)).Value(), 0.0, TDD3_EPSILON);
}

// ===================== PlayTabItemLayoutSwitchAnimation =====================

/**
 * @tc.name: PlayTabItemLayoutSwitchAnimationEmpty001
 * @tc.desc: An empty item list returns immediately without touching the layout or the
 *           animation state.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, PlayTabItemLayoutSwitchAnimationEmpty001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);

    tree.pattern->PlayTabItemLayoutSwitchAnimation({}, true, tabTheme);

    EXPECT_FALSE(tree.pattern->tabItemLayoutSwitchAnimationRunning_);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), TDD3_UNSET, TDD3_EPSILON);
}

/**
 * @tc.name: PlayTabItemLayoutSwitchAnimationTextOnly001
 * @tc.desc: TEXT_ONLY items get the narrow layout properties but no spring animation,
 *           so the running flag stays false and the row keeps its direction.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, PlayTabItemLayoutSwitchAnimationTextOnly001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    std::vector<TabItemLayoutSwitchInfo> items = { MakeSwitchInfo(tree, 0, TabItemType::TEXT_ONLY) };

    tree.pattern->PlayTabItemLayoutSwitchAnimation(std::move(items), true, tabTheme);

    EXPECT_FALSE(tree.pattern->tabItemLayoutSwitchAnimationRunning_);
    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    auto textProp = tree.textNodes[0]->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textProp, nullptr);
    EXPECT_EQ(textProp->GetTextAlign().value_or(TextAlign::START), TextAlign::CENTER);
    EXPECT_NEAR(ReadLayoutWeight(tree.textNodes[0]), 0.0f, TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(tree.textNodes[0], EDGE_LEFT), TDD3_TEXT_INNER_PADDING.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(tree.iconNodes[0], EDGE_LEFT), 0.0, TDD3_EPSILON);
}

/**
 * @tc.name: PlayTabItemLayoutSwitchAnimationIconText001
 * @tc.desc: An ICON_AND_TEXT item marks the switch animation as running, applies the
 *           collapsed layout and schedules the spring as an after-layout task.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, PlayTabItemLayoutSwitchAnimationIconText001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto tabTheme = CreateTabTheme();
    std::vector<TabItemLayoutSwitchInfo> items = { MakeSwitchInfo(tree, 0, TabItemType::ICON_AND_TEXT) };
    auto& taskScheduler = MockPipelineContext::GetCurrent()->taskScheduler_;
    ASSERT_NE(taskScheduler, nullptr);

    tree.pattern->PlayTabItemLayoutSwitchAnimation(std::move(items), true, tabTheme);

    EXPECT_TRUE(tree.pattern->tabItemLayoutSwitchAnimationRunning_);
    EXPECT_FALSE(taskScheduler->afterLayoutTasks_.empty());
    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::ROW), FlexDirection::COLUMN);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
}

// ===================== CaptureOldAnimPositions =====================

/**
 * @tc.name: CaptureOldAnimPositionsOffsets001
 * @tc.desc: The captured animation items keep the icon/text references and record the
 *           margin frame offsets as the animation start positions.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CaptureOldAnimPositionsOffsets001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    tree.iconNodes[0]->GetGeometryNode()->SetMarginFrameOffset(OffsetF(4.0f, 20.0f));
    tree.textNodes[0]->GetGeometryNode()->SetMarginFrameOffset(OffsetF(30.0f, 22.0f));
    std::vector<TabItemLayoutSwitchInfo> items = { MakeSwitchInfo(tree, 0, TabItemType::ICON_AND_TEXT) };

    auto animItems = tree.pattern->CaptureOldAnimPositions(items);

    ASSERT_EQ(animItems.size(), 1u);
    EXPECT_EQ(animItems[0].iconNode, tree.iconNodes[0]);
    EXPECT_EQ(animItems[0].textNode, tree.textNodes[0]);
    EXPECT_NEAR(animItems[0].oldIconOffset.GetX(), 4.0f, TDD3_EPSILON);
    EXPECT_NEAR(animItems[0].oldIconOffset.GetY(), 20.0f, TDD3_EPSILON);
    EXPECT_NEAR(animItems[0].oldTextOffset.GetX(), 30.0f, TDD3_EPSILON);
    EXPECT_NEAR(animItems[0].oldTextOffset.GetY(), 22.0f, TDD3_EPSILON);
}

/**
 * @tc.name: CaptureOldAnimPositionsNullNodes001
 * @tc.desc: Items without icon/text nodes still produce one entry with default offsets,
 *           and residual transforms on existing nodes are cleared before capturing.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, CaptureOldAnimPositionsNullNodes001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto renderContext = tree.iconNodes[0]->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateTransformTranslate(TranslateOptions(12.0f, 34.0f, 0.0f));
    std::vector<TabItemLayoutSwitchInfo> emptyNodes;
    emptyNodes.push_back(MakeSwitchInfo(tree, 0, TabItemType::ICON_AND_TEXT));
    emptyNodes[0].iconNode = nullptr;
    emptyNodes[0].textNode = nullptr;

    auto animItems = tree.pattern->CaptureOldAnimPositions(emptyNodes);
    ASSERT_EQ(animItems.size(), 1u);
    EXPECT_EQ(animItems[0].iconNode, nullptr);
    EXPECT_NEAR(animItems[0].oldIconOffset.GetX(), 0.0f, TDD3_EPSILON);
    EXPECT_NEAR(animItems[0].oldTextOffset.GetY(), 0.0f, TDD3_EPSILON);

    auto captured = tree.pattern->CaptureOldAnimPositions({ MakeSwitchInfo(tree, 0, TabItemType::ICON_AND_TEXT) });
    ASSERT_EQ(captured.size(), 1u);
    auto translate = renderContext->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    EXPECT_NEAR(translate.value().x.Value(), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(translate.value().y.Value(), 0.0, TDD3_EPSILON);
}

// ===================== LaunchTabItemSpringAnimation =====================

/**
 * @tc.name: LaunchTabItemSpringAnimationSettlesTransform001
 * @tc.desc: The after-layout task applies the spring and settles the icon/text
 *           transforms back to zero, clearing the running flag on finish.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, LaunchTabItemSpringAnimationSettlesTransform001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    ASSERT_NE(tree.iconNodes[0]->GetRenderContext(), nullptr);
    ASSERT_NE(tree.textNodes[0]->GetRenderContext(), nullptr);
    tree.iconNodes[0]->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 40.0f));
    tree.textNodes[0]->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 44.0f));
    TabItemAnimItem animItem;
    animItem.iconNode = tree.iconNodes[0];
    animItem.textNode = tree.textNodes[0];
    animItem.oldIconOffset = OffsetF(0.0f, 0.0f);
    animItem.oldTextOffset = OffsetF(0.0f, 0.0f);
    tree.pattern->tabItemLayoutSwitchAnimationRunning_ = true;
    auto& taskScheduler = MockPipelineContext::GetCurrent()->taskScheduler_;
    ASSERT_NE(taskScheduler, nullptr);

    tree.pattern->LaunchTabItemSpringAnimation({ animItem }, 1.6f);
    ASSERT_FALSE(taskScheduler->afterLayoutTasks_.empty());
    FlushAllAfterLayoutTasks(*taskScheduler);

    EXPECT_FALSE(tree.pattern->tabItemLayoutSwitchAnimationRunning_);
    EXPECT_NEAR(ReadTranslateY(tree.iconNodes[0]), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadTranslateY(tree.textNodes[0]), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadScaleX(tree.textNodes[0]), 1.0f, TDD3_EPSILON);
}

/**
 * @tc.name: LaunchTabItemSpringAnimationEmptyItems001
 * @tc.desc: With no animation items the task still runs and the pattern reference is
 *           released through the finish callback without touching any node.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, LaunchTabItemSpringAnimationEmptyItems001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    auto iconRender = tree.iconNodes[0]->GetRenderContext();
    ASSERT_NE(iconRender, nullptr);
    tree.pattern->tabItemLayoutSwitchAnimationRunning_ = true;
    auto& taskScheduler = MockPipelineContext::GetCurrent()->taskScheduler_;
    ASSERT_NE(taskScheduler, nullptr);

    tree.pattern->LaunchTabItemSpringAnimation({}, 0.625f);
    FlushAllAfterLayoutTasks(*taskScheduler);

    EXPECT_FALSE(tree.pattern->tabItemLayoutSwitchAnimationRunning_);
    EXPECT_FALSE(iconRender->GetTransformTranslate().has_value());
    EXPECT_NEAR(ReadTranslateY(tree.iconNodes[0]), TDD3_UNSET, TDD3_EPSILON);
}

// ===================== ApplyCurrentLayoutModeToTabItem =====================

/**
 * @tc.name: ApplyCurrentLayoutModeToTabItemNotResizable001
 * @tc.desc: Without sidebarResizable the tab item keeps its creation-default expanded
 *           layout even when the sidebar reports a collapsed mode.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyCurrentLayoutModeToTabItemNotResizable001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    tree.AttachSideBar(true, false);
    tree.tabsNode->GetPattern<TabsPattern>()->SetRealSideBarWidthPx(40.0f);

    tree.pattern->ApplyCurrentLayoutModeToTabItem(tree.tabItemNodes[0], tree.rowNodes[0],
        tree.iconNodes[0], tree.textNodes[0], true, true);

    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), TDD3_UNSET, TDD3_EPSILON);
}

/**
 * @tc.name: ApplyCurrentLayoutModeToTabItemCollapsedWidth001
 * @tc.desc: A sidebar width at or below the 96vp breakpoint applies the narrow layout
 *           to a freshly created icon+text tab item.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyCurrentLayoutModeToTabItemCollapsedWidth001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    tree.AttachSideBar(false, true);
    tree.tabsNode->GetPattern<TabsPattern>()->SetRealSideBarWidthPx(10.0f);

    tree.pattern->ApplyCurrentLayoutModeToTabItem(tree.tabItemNodes[0], tree.rowNodes[0],
        tree.iconNodes[0], tree.textNodes[0], true, true);

    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::ROW), FlexDirection::COLUMN);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadFontSize(tree.textNodes[0]), TDD3_TEXT_FONT_SIZE.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(tree.iconNodes[0], EDGE_LEFT), 0.0, TDD3_EPSILON);
}

/**
 * @tc.name: ApplyCurrentLayoutModeToTabItemExpandedWidth001
 * @tc.desc: A sidebar width above the breakpoint is already the creation default, so
 *           the tab item layout stays untouched.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyCurrentLayoutModeToTabItemExpandedWidth001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    tree.AttachSideBar(false, true);
    tree.tabsNode->GetPattern<TabsPattern>()->SetRealSideBarWidthPx(100000.0f);

    tree.pattern->ApplyCurrentLayoutModeToTabItem(tree.tabItemNodes[0], tree.rowNodes[0],
        tree.iconNodes[0], tree.textNodes[0], true, true);

    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), TDD3_UNSET, TDD3_EPSILON);
}

/**
 * @tc.name: ApplyCurrentLayoutModeToTabItemCachedCollapsed001
 * @tc.desc: Before the sidebar is laid out (width 0) the cached collapsed state decides;
 *           a TEXT_ONLY item gets the narrow container properties while its font size
 *           stays untouched.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyCurrentLayoutModeToTabItemCachedCollapsed001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    tree.AttachSideBar(true, true);

    tree.pattern->ApplyCurrentLayoutModeToTabItem(tree.tabItemNodes[0], tree.rowNodes[0],
        tree.iconNodes[0], tree.textNodes[0], false, true);

    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_NEAR(rowProp->GetSpace().value_or(Dimension(1.0_vp)).Value(), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
    EXPECT_NEAR(ReadFontSize(tree.textNodes[0]), TDD3_UNSET, TDD3_EPSILON);
    EXPECT_NEAR(ReadLayoutWeight(tree.textNodes[0]), 0.0f, TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(tree.textNodes[0], EDGE_LEFT), TDD3_TEXT_INNER_PADDING.Value(), TDD3_EPSILON);
}

/**
 * @tc.name: ApplyCurrentLayoutModeToTabItemNoIconNoText001
 * @tc.desc: A collapsed sidebar with an item that has neither icon nor text has no
 *           item type, so no layout property is applied.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyCurrentLayoutModeToTabItemNoIconNoText001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    tree.AttachSideBar(false, true);
    tree.tabsNode->GetPattern<TabsPattern>()->SetRealSideBarWidthPx(10.0f);

    tree.pattern->ApplyCurrentLayoutModeToTabItem(tree.tabItemNodes[0], tree.rowNodes[0],
        tree.iconNodes[0], tree.textNodes[0], false, false);

    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), TDD3_UNSET, TDD3_EPSILON);
}

/**
 * @tc.name: ApplyCurrentLayoutModeToTabItemIconOnly001
 * @tc.desc: An icon-only item in a collapsed sidebar receives the narrow container
 *           properties while its row keeps the ROW direction.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ApplyCurrentLayoutModeToTabItemIconOnly001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    tree.AttachSideBar(false, true);
    tree.tabsNode->GetPattern<TabsPattern>()->SetRealSideBarWidthPx(10.0f);

    tree.pattern->ApplyCurrentLayoutModeToTabItem(tree.tabItemNodes[0], tree.rowNodes[0],
        tree.iconNodes[0], nullptr, true, false);

    auto rowProp = tree.RowProperty(0);
    ASSERT_NE(rowProp, nullptr);
    EXPECT_EQ(rowProp->GetFlexDirection().value_or(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_NEAR(rowProp->GetSpace().value_or(Dimension(1.0_vp)).Value(), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(tree.iconNodes[0], EDGE_LEFT), 0.0, TDD3_EPSILON);
    EXPECT_NEAR(ReadIdealWidth(tree.tabItemNodes[0]), TDD3_TAB_ITEM_SIZE.Value(), TDD3_EPSILON);
}

// ===================== ResolveCollapsedLayoutMode =====================

/**
 * @tc.name: ResolveCollapsedLayoutModeFromSideBar001
 * @tc.desc: ResolveCollapsedLayoutMode reads the live sidebar state instead of the
 *           cached flag, and falls back to the cached flag without a sidebar.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd3TestNg, ResolveCollapsedLayoutModeFromSideBar001, TestSize.Level1)
{
    SidebarItemTree tree;
    tree.Build({ Tdd3TabConfig() });
    tree.pattern->isCollapsedLayout_ = false;
    EXPECT_FALSE(tree.pattern->ResolveCollapsedLayoutMode());

    tree.AttachSideBar(true, true);

    EXPECT_TRUE(tree.pattern->ResolveCollapsedLayoutMode());
    tree.pattern->isCollapsedLayout_ = true;
    tree.sideBarNode->GetPattern<TabsSideBarPattern>()->isCollapsedLayoutMode_ = false;
    EXPECT_FALSE(tree.pattern->ResolveCollapsedLayoutMode());
}
} // namespace OHOS::Ace::NG
