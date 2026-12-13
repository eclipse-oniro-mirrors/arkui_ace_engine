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
#include "core/components_ng/pattern/tabs/tabs_side_bar_tab_list_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/syntax/shallow_builder.h"
#include "core/components_v2/inspector/inspector_constants.h"

namespace OHOS::Ace::NG {
namespace {
using SectionInfo = TabsSideBarTabListPattern::SectionInfo;
using SectionVector = std::vector<TabsSideBarTabListPattern::SectionInfo>;

constexpr float TDD4_EPSILON = 0.001f;
constexpr double TDD4_UNSET = -1.0;
constexpr char TDD4_TAB_ITEM_TAG[] = "TabsSideBarTabItem";
constexpr char TDD4_SECTION_HEADER_TAG[] = "TabsSidebarSectionHeader";
constexpr char TDD4_SECTION_DIVIDER_TAG[] = "TabsSidebarSectionDivider";
constexpr float TDD4_TAB_ITEM_HEIGHT = 56.0f;
constexpr float TDD4_HEADER_HEIGHT = 56.0f;
// Mirror of the anonymous-namespace constants in tabs_side_bar_tab_list_pattern.cpp.
const Dimension TDD4_DIVIDER_WIDTH = 30.0_vp;
const Dimension TDD4_DIVIDER_HEIGHT = 1.0_vp;
const Dimension TDD4_DIVIDER_TOP_MARGIN = 16.0_vp;
const Dimension TDD4_DIVIDER_BOTTOM_MARGIN = 24.0_vp;

RefPtr<Theme> GetTdd4Theme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return AceType::MakeRefPtr<DialogTheme>();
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

TabContentDefaultVisibility MakeVisibility(TabVisibility visibility)
{
    TabContentDefaultVisibility vis;
    vis.isNull = false;
    vis.visibility = visibility;
    vis.displayMode = TabBarDisplayMode::SIDEBAR;
    return vis;
}

SectionInfo MakeSectionInfo(const std::string& title, const std::vector<int32_t>& tabIndices,
    std::optional<int32_t> order = std::nullopt, int32_t firstVisibleTabIndex = -1)
{
    SectionInfo info;
    info.title = title;
    info.order = order;
    info.tabIndices = tabIndices;
    info.firstVisibleTabIndex = firstVisibleTabIndex;
    return info;
}

void SetNodeGeometry(const RefPtr<FrameNode>& node, float offsetY, float height)
{
    auto geometry = node->GetGeometryNode();
    geometry->SetMarginFrameOffset(OffsetF(0.0f, offsetY));
    geometry->SetFrameSize(SizeF(200.0f, height));
}

bool HasTranslate(const RefPtr<FrameNode>& node)
{
    auto renderContext = node ? node->GetRenderContext() : nullptr;
    if (!renderContext) {
        return false;
    }
    return renderContext->GetTransformTranslate().has_value();
}

double ReadTranslateY(const RefPtr<FrameNode>& node)
{
    auto renderContext = node ? node->GetRenderContext() : nullptr;
    if (!renderContext) {
        return TDD4_UNSET;
    }
    auto translate = renderContext->GetTransformTranslate();
    return translate.has_value() ? translate.value().y.Value() : TDD4_UNSET;
}

double ReadIdealWidth(const RefPtr<FrameNode>& node)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return TDD4_UNSET;
    }
    const auto& constraint = prop->GetCalcLayoutConstraint();
    if (!constraint || !constraint->selfIdealSize.has_value()) {
        return TDD4_UNSET;
    }
    auto width = constraint->selfIdealSize->Width();
    return width.has_value() ? width.value().GetDimension().Value() : TDD4_UNSET;
}

double ReadIdealHeight(const RefPtr<FrameNode>& node)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return TDD4_UNSET;
    }
    const auto& constraint = prop->GetCalcLayoutConstraint();
    if (!constraint || !constraint->selfIdealSize.has_value()) {
        return TDD4_UNSET;
    }
    auto height = constraint->selfIdealSize->Height();
    return height.has_value() ? height.value().GetDimension().Value() : TDD4_UNSET;
}

double ReadMarginEdge(const RefPtr<FrameNode>& node, bool top)
{
    auto prop = node ? node->GetLayoutProperty() : nullptr;
    if (!prop) {
        return TDD4_UNSET;
    }
    const auto& margin = prop->GetMarginProperty();
    if (!margin) {
        return TDD4_UNSET;
    }
    const auto& value = top ? margin->top : margin->bottom;
    return value.has_value() ? value.value().GetDimension().Value() : TDD4_UNSET;
}

VisibleType ReadVisibility(const RefPtr<UINode>& node, VisibleType fallback = VisibleType::VISIBLE)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    auto prop = frameNode ? frameNode->GetLayoutProperty() : nullptr;
    return prop ? prop->GetVisibilityValue(fallback) : fallback;
}

// Section header node: [text(title), arrow] children, tag TabsSidebarSectionHeader.
RefPtr<FrameNode> MakeSectionHeaderNode(const std::string& title)
{
    auto headerNode = FrameNode::CreateFrameNode(TDD4_SECTION_HEADER_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textNode->GetLayoutProperty<TextLayoutProperty>()->UpdateContent(title);
    textNode->MountToParent(headerNode);
    auto arrowNode = FrameNode::CreateFrameNode(V2::POLYLINE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    arrowNode->MountToParent(headerNode);
    return headerNode;
}

RefPtr<FrameNode> MakePlainNode(const std::string& tag)
{
    return FrameNode::CreateFrameNode(tag, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
}

struct Tdd4TabConfig {
    std::optional<SidebarSection> section;
    bool hidden = false;
    bool makeRow = true;
    bool makeIcon = true;
    bool makeText = true;
    bool iconIsSymbol = false;
    std::string text = "tab";
    std::string icon = "icon.png";
};

// Sidebar tree used by the section-layout tests:
//   tabsNode > swiper > N x TabContentNode
//   hostNode > columnNode > N x tabItemNode (> rowNode > icon/text)
//   hostNode > footerNode (optional sibling used by the expand/collapse animation)
struct SidebarSectionTree {
    RefPtr<FrameNode> hostNode;
    RefPtr<FrameNode> columnNode;
    RefPtr<FrameNode> footerNode;
    RefPtr<TabsSideBarTabListPattern> pattern;
    RefPtr<TabsNode> tabsNode;
    RefPtr<FrameNode> swiperNode;
    std::vector<RefPtr<TabContentNode>> tabContentNodes;
    std::vector<RefPtr<FrameNode>> tabItemNodes;
    std::vector<RefPtr<FrameNode>> rowNodes;
    std::vector<RefPtr<FrameNode>> iconNodes;
    std::vector<RefPtr<FrameNode>> textNodes;

    void Build(const std::vector<Tdd4TabConfig>& configs, bool withFooter = false)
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
        if (withFooter) {
            footerNode = MakePlainNode("SideBarFooter");
            footerNode->MountToParent(hostNode);
        }
    }

    void AddTab(const Tdd4TabConfig& config)
    {
        auto tabContentNode = TabContentNode::GetOrCreateTabContentNode(V2::TAB_CONTENT_ITEM_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() -> RefPtr<Pattern> {
                auto shallowBuilder = AceType::MakeRefPtr<ShallowBuilder>(nullptr);
                return AceType::MakeRefPtr<TabContentPattern>(shallowBuilder);
            });
        auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
        tabContentPattern->tabBarParam_.SetText(config.text);
        tabContentPattern->tabBarParam_.SetIcon(config.icon);
        if (config.section.has_value()) {
            tabContentPattern->SetSidebarSection(config.section.value());
        }
        if (config.hidden) {
            tabContentPattern->SetDefaultVisibility(MakeVisibility(TabVisibility::HIDDEN));
        }
        tabContentNode->MountToParent(swiperNode);

        auto tabItemNode = FrameNode::GetOrCreateFrameNode(TDD4_TAB_ITEM_TAG,
            tabContentNode->GetSideBarTabBarItemId(),
            []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
        tabItemNode->MountToParent(columnNode);
        RefPtr<FrameNode> rowNode;
        RefPtr<FrameNode> iconNode;
        RefPtr<FrameNode> textNode;
        if (config.makeRow) {
            rowNode = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG,
                ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(true));
            rowNode->MountToParent(tabItemNode);
            if (config.makeIcon) {
                auto iconTag = config.iconIsSymbol ? V2::SYMBOL_ETS_TAG : V2::IMAGE_ETS_TAG;
                RefPtr<Pattern> iconPattern = config.iconIsSymbol
                                                  ? RefPtr<Pattern>(AceType::MakeRefPtr<TextPattern>())
                                                  : RefPtr<Pattern>(AceType::MakeRefPtr<ImagePattern>());
                iconNode = FrameNode::CreateFrameNode(
                    iconTag, ElementRegister::GetInstance()->MakeUniqueId(), iconPattern);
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

    std::map<int32_t, RefPtr<UINode>> ItemMap() const
    {
        std::map<int32_t, RefPtr<UINode>> items;
        for (size_t i = 0; i < tabItemNodes.size(); ++i) {
            items[static_cast<int32_t>(i)] = tabItemNodes[i];
        }
        return items;
    }

    // Lay out tab items top-down below an optional header block, as a real sidebar would.
    void LayoutItems(float firstY)
    {
        float offsetY = firstY;
        for (const auto& tabItemNode : tabItemNodes) {
            SetNodeGeometry(tabItemNode, offsetY, TDD4_TAB_ITEM_HEIGHT);
            offsetY += TDD4_TAB_ITEM_HEIGHT;
        }
    }
};

void FlushAllAfterLayoutTasks(UITaskScheduler& taskScheduler)
{
    constexpr int32_t MAX_FLUSH_ROUND = 8;
    int32_t round = 0;
    while (!taskScheduler.afterLayoutTasks_.empty() && round++ < MAX_FLUSH_ROUND) {
        taskScheduler.FlushAfterLayoutTask();
    }
}
} // namespace

class TabsSidebarTabListTdd4TestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetTdd4Theme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetTdd4Theme(type);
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
        auto& taskScheduler = MockPipelineContext::GetCurrent()->taskScheduler_;
        if (taskScheduler) {
            taskScheduler->afterLayoutTasks_.clear();
        }
    }
};

// ===================== SortSections =====================

/**
 * @tc.name: SortSectionsByOrder001
 * @tc.desc: Sections that declare an order are sorted ascending, and sections sharing
 *           the same order fall back to their first visible tab index.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, SortSectionsByOrder001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    SectionVector sections = { MakeSectionInfo("SecC", { 2 }, 5), MakeSectionInfo("SecA", { 0 }, 1),
        MakeSectionInfo("SecB", { 1 }, 1, 1) };

    tree.pattern->SortSections(sections);

    ASSERT_EQ(sections.size(), 3u);
    EXPECT_EQ(sections[0].title, "SecA");
    EXPECT_EQ(sections[1].title, "SecB");
    EXPECT_EQ(sections[2].title, "SecC");
}

/**
 * @tc.name: SortSectionsOrderedBeforeUnordered001
 * @tc.desc: A section with an explicit order always precedes a section without one, no
 *           matter which of the two is compared first.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, SortSectionsOrderedBeforeUnordered001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    SectionVector orderedFirst = { MakeSectionInfo("SecA", { 0 }, 9), MakeSectionInfo("SecNoOrder", { 1 }) };
    SectionVector unorderedFirst = { MakeSectionInfo("SecNoOrder", { 1 }), MakeSectionInfo("SecA", { 0 }, 9) };

    tree.pattern->SortSections(orderedFirst);
    tree.pattern->SortSections(unorderedFirst);

    EXPECT_EQ(orderedFirst[0].title, "SecA");
    EXPECT_EQ(orderedFirst[1].title, "SecNoOrder");
    EXPECT_EQ(unorderedFirst[0].title, "SecA");
    EXPECT_EQ(unorderedFirst[1].title, "SecNoOrder");
}

/**
 * @tc.name: SortSectionsWithoutOrder001
 * @tc.desc: Sections without an order keep the first-visible-tab-index ordering.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, SortSectionsWithoutOrder001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    SectionVector sections = { MakeSectionInfo("SecLate", { 3 }, std::nullopt, 3),
        MakeSectionInfo("SecEarly", { 0 }, std::nullopt, 0) };

    tree.pattern->SortSections(sections);

    EXPECT_EQ(sections[0].title, "SecEarly");
    EXPECT_EQ(sections[1].title, "SecLate");
}

// ===================== GroupAndSortSections (inter-section sort) =====================

/**
 * @tc.name: GroupAndSortSectionsOrderAscending001
 * @tc.desc: Sections are emitted by ascending section order, and unsectioned tabs stay
 *           in front of every section group.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, GroupAndSortSectionsOrderAscending001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig(), Tdd4TabConfig(), Tdd4TabConfig() });
    TabViewCustomization customization;
    customization.sectionMap[1] = MakeSection("SecLate", 5);
    customization.sectionMap[2] = MakeSection("SecEarly", 1);
    bool hasSection = false;

    auto result = tree.pattern->GroupAndSortSections({ 0, 1, 2, 3 }, customization, hasSection);

    EXPECT_TRUE(hasSection);
    EXPECT_EQ(result, (std::vector<int32_t> { 0, 3, 2, 1 }));
}

/**
 * @tc.name: GroupAndSortSectionsSameOrderTieBreak001
 * @tc.desc: Two sections sharing the same order are ordered by the sorted position of
 *           their first tab.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, GroupAndSortSectionsSameOrderTieBreak001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig(), Tdd4TabConfig() });
    TabViewCustomization customization;
    customization.sectionMap[1] = MakeSection("SecA", 2);
    customization.sectionMap[2] = MakeSection("SecB", 2);
    bool hasSection = false;

    auto result = tree.pattern->GroupAndSortSections({ 2, 1, 0 }, customization, hasSection);

    EXPECT_TRUE(hasSection);
    // SecB is seen first in sortedOrder, so with equal order values it stays first.
    EXPECT_EQ(result, (std::vector<int32_t> { 0, 2, 1 }));
}

/**
 * @tc.name: GroupAndSortSectionsOrderedBeforeUnordered001
 * @tc.desc: A section with an order precedes a section without one in both comparison
 *           directions of the sort predicate.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, GroupAndSortSectionsOrderedBeforeUnordered001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig(), Tdd4TabConfig() });
    TabViewCustomization orderedLast;
    orderedLast.sectionMap[1] = MakeSection("SecNoOrder");
    orderedLast.sectionMap[2] = MakeSection("SecOrdered", 9);
    TabViewCustomization orderedFirst;
    orderedFirst.sectionMap[1] = MakeSection("SecOrdered", 9);
    orderedFirst.sectionMap[2] = MakeSection("SecNoOrder");
    bool hasSection = false;

    auto resultA = tree.pattern->GroupAndSortSections({ 0, 1, 2 }, orderedLast, hasSection);
    auto resultB = tree.pattern->GroupAndSortSections({ 0, 1, 2 }, orderedFirst, hasSection);

    EXPECT_EQ(resultA, (std::vector<int32_t> { 0, 2, 1 }));
    EXPECT_EQ(resultB, (std::vector<int32_t> { 0, 1, 2 }));
}

/**
 * @tc.name: GroupAndSortSectionsNoOrderTieBreak001
 * @tc.desc: When no section declares an order, groups are ordered by the sorted
 *           position of their first tab.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, GroupAndSortSectionsNoOrderTieBreak001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig(), Tdd4TabConfig() });
    TabViewCustomization customization;
    customization.sectionMap[1] = MakeSection("SecA");
    customization.sectionMap[2] = MakeSection("SecB");
    bool hasSection = false;

    auto result = tree.pattern->GroupAndSortSections({ 2, 1, 0 }, customization, hasSection);

    EXPECT_TRUE(hasSection);
    EXPECT_EQ(result, (std::vector<int32_t> { 0, 2, 1 }));
}

// ===================== CaptureOldOffsetsForAnimation =====================

/**
 * @tc.name: CaptureOldOffsetsForAnimationTabsAndHeaders001
 * @tc.desc: Tab item offsets are captured by matching the swiper item id and header
 *           offsets by the header title text.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CaptureOldOffsetsForAnimationTabsAndHeaders001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    auto header = MakeSectionHeaderNode("SecA");
    header->MountToParent(tree.columnNode, 1);
    SetNodeGeometry(tree.tabItemNodes[0], 10.0f, TDD4_TAB_ITEM_HEIGHT);
    SetNodeGeometry(header, 66.0f, TDD4_HEADER_HEIGHT);
    SetNodeGeometry(tree.tabItemNodes[1], 122.0f, TDD4_TAB_ITEM_HEIGHT);
    std::map<int32_t, float> oldTabOffsets;
    std::map<std::string, float> oldHeaderOffsets;

    tree.pattern->CaptureOldOffsetsForAnimation(tree.columnNode, oldTabOffsets, oldHeaderOffsets);

    ASSERT_EQ(oldTabOffsets.size(), 2u);
    EXPECT_NEAR(oldTabOffsets[0], 10.0f, TDD4_EPSILON);
    EXPECT_NEAR(oldTabOffsets[1], 122.0f, TDD4_EPSILON);
    ASSERT_EQ(oldHeaderOffsets.size(), 1u);
    EXPECT_NEAR(oldHeaderOffsets["SecA"], 66.0f, TDD4_EPSILON);
}

/**
 * @tc.name: CaptureOldOffsetsForAnimationSkipsUnknownChildren001
 * @tc.desc: Children that are neither a known tab item nor a titled section header are
 *           ignored, so the captured maps stay empty.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CaptureOldOffsetsForAnimationSkipsUnknownChildren001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    tree.columnNode->RemoveChild(tree.tabItemNodes[0]);
    auto stranger = MakePlainNode("SomeOtherNode");
    stranger->MountToParent(tree.columnNode);
    SetNodeGeometry(stranger, 30.0f, TDD4_TAB_ITEM_HEIGHT);
    // A header whose first child carries no text property yields no title.
    auto headerWithoutTitle = FrameNode::CreateFrameNode(TDD4_SECTION_HEADER_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    auto nonTextChild = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ImagePattern>());
    nonTextChild->MountToParent(headerWithoutTitle);
    headerWithoutTitle->MountToParent(tree.columnNode);
    SetNodeGeometry(headerWithoutTitle, 90.0f, TDD4_HEADER_HEIGHT);
    std::map<int32_t, float> oldTabOffsets;
    std::map<std::string, float> oldHeaderOffsets;

    tree.pattern->CaptureOldOffsetsForAnimation(tree.columnNode, oldTabOffsets, oldHeaderOffsets);

    EXPECT_TRUE(oldTabOffsets.empty());
    EXPECT_TRUE(oldHeaderOffsets.empty());
}

// ===================== ScheduleSectionAnimation =====================

/**
 * @tc.name: ScheduleSectionAnimationRunsAfterLayout001
 * @tc.desc: Scheduling clears the pending section and runs the collapse animation after
 *           the layout pass, fading the section tabs out.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, ScheduleSectionAnimationRunsAfterLayout001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    auto header = MakeSectionHeaderNode("SecA");
    header->MountToParent(tree.columnNode, 0);
    SetNodeGeometry(header, 0.0f, TDD4_HEADER_HEIGHT);
    tree.LayoutItems(TDD4_HEADER_HEIGHT);
    tree.pattern->pendingAnimationSection_ = "SecA";
    tree.pattern->pendingAnimationIsCollapse_ = true;
    std::map<int32_t, float> oldTabOffsets = { { 0, TDD4_HEADER_HEIGHT }, { 1, 112.0f } };
    std::map<std::string, float> oldHeaderOffsets = { { "SecA", 0.0f } };
    auto& taskScheduler = MockPipelineContext::GetCurrent()->taskScheduler_;
    ASSERT_NE(taskScheduler, nullptr);
    TabViewCustomization customization;
    customization.sectionMap[0] = MakeSection("SecA");
    customization.sectionMap[1] = MakeSection("SecA");

    tree.pattern->ScheduleSectionAnimation({ 0, 1 }, customization, oldTabOffsets, oldHeaderOffsets);

    EXPECT_TRUE(tree.pattern->pendingAnimationSection_.empty());
    ASSERT_FALSE(taskScheduler->afterLayoutTasks_.empty());
    FlushAllAfterLayoutTasks(*taskScheduler);
    auto renderContext = tree.tabItemNodes[0]->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_NEAR(renderContext->GetOpacity().value_or(1.0f), 0.0f, TDD4_EPSILON);
}

/**
 * @tc.name: ScheduleSectionAnimationNoMatchingTab001
 * @tc.desc: When no tab belongs to the pending section the animation set stays empty and
 *           no node is transformed.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, ScheduleSectionAnimationNoMatchingTab001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    tree.LayoutItems(0.0f);
    tree.pattern->pendingAnimationSection_ = "UnknownSection";
    tree.pattern->pendingAnimationIsCollapse_ = true;
    std::map<int32_t, float> oldTabOffsets = { { 0, 0.0f } };
    std::map<std::string, float> oldHeaderOffsets;
    auto& taskScheduler = MockPipelineContext::GetCurrent()->taskScheduler_;
    ASSERT_NE(taskScheduler, nullptr);

    tree.pattern->ScheduleSectionAnimation({ 0 }, std::nullopt, oldTabOffsets, oldHeaderOffsets);
    FlushAllAfterLayoutTasks(*taskScheduler);

    EXPECT_TRUE(tree.pattern->pendingAnimationSection_.empty());
    EXPECT_FALSE(HasTranslate(tree.tabItemNodes[0]));
}

// ===================== ReorderWithSections =====================

/**
 * @tc.name: ReorderWithSectionsCollapsedDivider001
 * @tc.desc: In the narrow layout a divider is inserted before the first visible tab of a
 *           section when visible content already precedes it.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, ReorderWithSectionsCollapsedDivider001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig(), Tdd4TabConfig() });
    tree.pattern->isCollapsedLayout_ = true;
    TabViewCustomization customization;
    customization.sectionMap[1] = MakeSection("SecA");
    customization.sectionMap[2] = MakeSection("SecA");

    tree.pattern->ReorderWithSections(tree.columnNode, { 0, 1, 2 }, tree.ItemMap(),
        { { 0, true }, { 1, true }, { 2, true } }, customization);

    ASSERT_EQ(tree.columnNode->TotalChildCount(), 5);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), tree.tabItemNodes[0]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1)->GetTag(), TDD4_SECTION_HEADER_TAG);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(2)->GetTag(), TDD4_SECTION_DIVIDER_TAG);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(3), tree.tabItemNodes[1]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(4), tree.tabItemNodes[2]);
    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[1]), VisibleType::VISIBLE);
}

/**
 * @tc.name: ReorderWithSectionsFirstBlockNoDivider001
 * @tc.desc: The first visible block never gets a leading divider, so a section starting
 *           the column only contributes its header.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, ReorderWithSectionsFirstBlockNoDivider001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    tree.pattern->isCollapsedLayout_ = true;
    TabViewCustomization customization;
    customization.sectionMap[0] = MakeSection("SecA");
    customization.sectionMap[1] = MakeSection("SecA");

    tree.pattern->ReorderWithSections(tree.columnNode, { 0, 1 }, tree.ItemMap(),
        { { 0, true }, { 1, true } }, customization);

    ASSERT_EQ(tree.columnNode->TotalChildCount(), 3);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0)->GetTag(), TDD4_SECTION_HEADER_TAG);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1), tree.tabItemNodes[0]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(2), tree.tabItemNodes[1]);
    EXPECT_EQ(ReadVisibility(tree.columnNode->GetChildAtIndex(0)), VisibleType::GONE);
}

/**
 * @tc.name: ReorderWithSectionsInvisibleSectionNoHeader001
 * @tc.desc: A section whose tabs are all invisible contributes no header node, only the
 *           hidden tab items.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, ReorderWithSectionsInvisibleSectionNoHeader001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    TabViewCustomization customization;
    customization.sectionMap[0] = MakeSection("SecA");
    customization.sectionMap[1] = MakeSection("SecA");

    tree.pattern->ReorderWithSections(tree.columnNode, { 0, 1 }, tree.ItemMap(),
        { { 0, false }, { 1, false } }, customization);

    EXPECT_EQ(tree.columnNode->TotalChildCount(), 2);
    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::GONE);
    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[1]), VisibleType::GONE);
}

/**
 * @tc.name: ReorderWithSectionsPendingCollapseKeepsVisible001
 * @tc.desc: While a collapse animation is pending the section tabs stay VISIBLE, the old
 *           offsets are captured and the pending section is consumed.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, ReorderWithSectionsPendingCollapseKeepsVisible001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    tree.LayoutItems(0.0f);
    tree.pattern->sectionCollapsedState_["SecA"] = true;
    tree.pattern->pendingAnimationSection_ = "SecA";
    tree.pattern->pendingAnimationIsCollapse_ = true;
    TabViewCustomization customization;
    customization.sectionMap[0] = MakeSection("SecA");
    customization.sectionMap[1] = MakeSection("SecA");
    auto& taskScheduler = MockPipelineContext::GetCurrent()->taskScheduler_;
    ASSERT_NE(taskScheduler, nullptr);

    tree.pattern->ReorderWithSections(tree.columnNode, { 0, 1 }, tree.ItemMap(),
        { { 0, true }, { 1, true } }, customization);

    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);
    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[1]), VisibleType::VISIBLE);
    EXPECT_TRUE(tree.pattern->pendingAnimationSection_.empty());
    EXPECT_FALSE(taskScheduler->afterLayoutTasks_.empty());
}

// ===================== PlaySectionExpandCollapseAnimation =====================

/**
 * @tc.name: PlaySectionAnimCollapsePushedTab001
 * @tc.desc: On collapse, a still-visible tab below the animated section is shifted up by
 *           the total height of the collapsing tabs.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, PlaySectionAnimCollapsePushedTab001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig(), Tdd4TabConfig() });
    auto header = MakeSectionHeaderNode("SecA");
    header->MountToParent(tree.columnNode, 0);
    SetNodeGeometry(header, 0.0f, TDD4_HEADER_HEIGHT);
    tree.LayoutItems(TDD4_HEADER_HEIGHT);
    std::map<int32_t, float> oldTabOffsets = { { 2, 168.0f } };
    std::map<std::string, float> oldHeaderOffsets = { { "SecA", 0.0f } };

    tree.pattern->PlaySectionExpandCollapseAnimation(oldTabOffsets, { 0, 1 }, "SecA", true, oldHeaderOffsets);

    // collapsePushDistance = 56 + 56 = 112, pushed tab moves up by that distance.
    EXPECT_NEAR(ReadTranslateY(tree.tabItemNodes[2]), -112.0f, TDD4_EPSILON);
    // The triggered section's own header stays in place.
    EXPECT_FALSE(HasTranslate(header));
}

/**
 * @tc.name: PlaySectionAnimCollapseTabAboveSkipped001
 * @tc.desc: On collapse a tab positioned above the animated section is not below it, so
 *           it receives no transform at all.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, PlaySectionAnimCollapseTabAboveSkipped001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    tree.LayoutItems(0.0f);
    std::map<int32_t, float> oldTabOffsets = { { 0, 0.0f } };
    std::map<std::string, float> oldHeaderOffsets;

    tree.pattern->PlaySectionExpandCollapseAnimation(oldTabOffsets, { 1 }, "SecA", true, oldHeaderOffsets);

    EXPECT_FALSE(HasTranslate(tree.tabItemNodes[0]));
    EXPECT_TRUE(HasTranslate(tree.tabItemNodes[1]));
}

/**
 * @tc.name: PlaySectionAnimExpandPushedTab001
 * @tc.desc: On expand a pushed tab whose old offset differs from the new one is
 *           animated back to its settled position, while an unmoved tab is skipped.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, PlaySectionAnimExpandPushedTab001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig(), Tdd4TabConfig() });
    tree.LayoutItems(0.0f);
    // tab1 moved from 200 to 56 (delta 144), tab2 did not move (delta 0).
    std::map<int32_t, float> oldTabOffsets = { { 1, 200.0f }, { 2, 112.0f } };
    std::map<std::string, float> oldHeaderOffsets;

    tree.pattern->PlaySectionExpandCollapseAnimation(oldTabOffsets, { 0 }, "SecA", false, oldHeaderOffsets);

    ASSERT_TRUE(HasTranslate(tree.tabItemNodes[1]));
    EXPECT_NEAR(ReadTranslateY(tree.tabItemNodes[1]), 0.0, TDD4_EPSILON);
    EXPECT_FALSE(HasTranslate(tree.tabItemNodes[2]));
}

/**
 * @tc.name: PlaySectionAnimCollapseHeaderBelow001
 * @tc.desc: On collapse a header below the animated section moves up by the push
 *           distance while the triggered header is skipped.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, PlaySectionAnimCollapseHeaderBelow001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    auto headerA = MakeSectionHeaderNode("SecA");
    auto headerB = MakeSectionHeaderNode("SecB");
    headerA->MountToParent(tree.columnNode, 0);
    headerB->MountToParent(tree.columnNode);
    SetNodeGeometry(headerA, 0.0f, TDD4_HEADER_HEIGHT);
    tree.LayoutItems(TDD4_HEADER_HEIGHT);
    SetNodeGeometry(headerB, 300.0f, TDD4_HEADER_HEIGHT);
    std::map<int32_t, float> oldTabOffsets;
    std::map<std::string, float> oldHeaderOffsets = { { "SecA", 0.0f }, { "SecB", 300.0f } };

    tree.pattern->PlaySectionExpandCollapseAnimation(oldTabOffsets, { 0 }, "SecA", true, oldHeaderOffsets);

    // collapsePushDistance = height of tab0 = 56.
    EXPECT_NEAR(ReadTranslateY(headerB), -56.0f, TDD4_EPSILON);
    EXPECT_FALSE(HasTranslate(headerA));
}

/**
 * @tc.name: PlaySectionAnimExpandHeaderMoved001
 * @tc.desc: On expand a header whose offset changed is animated back to zero, while a
 *           header that did not move is left untouched.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, PlaySectionAnimExpandHeaderMoved001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    auto headerA = MakeSectionHeaderNode("SecA");
    auto headerB = MakeSectionHeaderNode("SecB");
    headerA->MountToParent(tree.columnNode, 0);
    headerB->MountToParent(tree.columnNode);
    SetNodeGeometry(headerA, 44.0f, TDD4_HEADER_HEIGHT);
    SetNodeGeometry(headerB, 200.0f, TDD4_HEADER_HEIGHT);
    tree.LayoutItems(100.0f);
    std::map<int32_t, float> oldTabOffsets;
    std::map<std::string, float> oldHeaderOffsets = { { "SecA", 100.0f }, { "SecB", 200.0f } };

    tree.pattern->PlaySectionExpandCollapseAnimation(oldTabOffsets, { 0 }, "SecA", false, oldHeaderOffsets);

    ASSERT_TRUE(HasTranslate(headerA));
    EXPECT_NEAR(ReadTranslateY(headerA), 0.0, TDD4_EPSILON);
    EXPECT_FALSE(HasTranslate(headerB));
}

/**
 * @tc.name: PlaySectionAnimFooterCollapse001
 * @tc.desc: On collapse the footer sibling of the column moves up by the push distance.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, PlaySectionAnimFooterCollapse001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() }, true);
    ASSERT_NE(tree.footerNode, nullptr);
    tree.LayoutItems(0.0f);
    SetNodeGeometry(tree.footerNode, 112.0f, 40.0f);
    std::map<int32_t, float> oldTabOffsets;
    std::map<std::string, float> oldHeaderOffsets;

    tree.pattern->PlaySectionExpandCollapseAnimation(oldTabOffsets, { 0 }, "SecA", true, oldHeaderOffsets);

    EXPECT_NEAR(ReadTranslateY(tree.footerNode), -56.0f, TDD4_EPSILON);
}

/**
 * @tc.name: PlaySectionAnimFooterExpand001
 * @tc.desc: On expand the footer starts at its old (higher) position and settles to the
 *           new one, so it is transformed by the animation.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, PlaySectionAnimFooterExpand001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() }, true);
    ASSERT_NE(tree.footerNode, nullptr);
    tree.LayoutItems(0.0f);
    SetNodeGeometry(tree.footerNode, 112.0f, 40.0f);
    std::map<int32_t, float> oldTabOffsets;
    std::map<std::string, float> oldHeaderOffsets;

    tree.pattern->PlaySectionExpandCollapseAnimation(oldTabOffsets, { 0, 1 }, "SecA", false, oldHeaderOffsets);

    ASSERT_TRUE(HasTranslate(tree.footerNode));
    EXPECT_NEAR(ReadTranslateY(tree.footerNode), 0.0, TDD4_EPSILON);
}

/**
 * @tc.name: PlaySectionAnimFooterExpandNoDistance001
 * @tc.desc: On expand, when the animated tabs have no height the expand distance is zero
 *           and the footer is skipped.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, PlaySectionAnimFooterExpandNoDistance001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() }, true);
    ASSERT_NE(tree.footerNode, nullptr);
    SetNodeGeometry(tree.footerNode, 100.0f, 40.0f);
    std::map<int32_t, float> oldTabOffsets;
    std::map<std::string, float> oldHeaderOffsets;

    tree.pattern->PlaySectionExpandCollapseAnimation(oldTabOffsets, {}, "SecA", false, oldHeaderOffsets);

    EXPECT_FALSE(HasTranslate(tree.footerNode));
}

// ===================== ApplySectionLayout =====================

/**
 * @tc.name: ApplySectionLayoutUnsectionedVisibilityAndTransform001
 * @tc.desc: Unsectioned tabs are re-mounted in order, their visibility follows
 *           IsTabVisible and residual transform/opacity from earlier animations is
 *           cleared.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, ApplySectionLayoutUnsectionedVisibilityAndTransform001, TestSize.Level1)
{
    Tdd4TabConfig hiddenTab;
    hiddenTab.hidden = true;
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), hiddenTab });
    auto renderContext = tree.tabItemNodes[0]->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateTransformTranslate(TranslateOptions(0.0f, 50.0f, 0.0f));
    renderContext->UpdateOpacity(0.25f);
    tree.tabItemNodes[0]->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);

    tree.pattern->ApplySectionLayout({}, { 0, 1 });

    ASSERT_EQ(tree.columnNode->TotalChildCount(), 2);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), tree.tabItemNodes[0]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1), tree.tabItemNodes[1]);
    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[0]), VisibleType::VISIBLE);
    EXPECT_EQ(ReadVisibility(tree.tabItemNodes[1]), VisibleType::GONE);
    EXPECT_NEAR(ReadTranslateY(tree.tabItemNodes[0]), 0.0, TDD4_EPSILON);
    EXPECT_NEAR(renderContext->GetOpacity().value_or(0.0f), 1.0f, TDD4_EPSILON);
}

/**
 * @tc.name: ApplySectionLayoutCollapsedWithUnsectioned001
 * @tc.desc: In the narrow layout the section header is hidden and a divider is inserted
 *           before it because unsectioned tabs precede the section.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, ApplySectionLayoutCollapsedWithUnsectioned001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    tree.pattern->isCollapsedLayout_ = true;
    SectionVector sections = { MakeSectionInfo("SecA", { 1 }) };

    tree.pattern->ApplySectionLayout(sections, { 0 });

    ASSERT_EQ(tree.columnNode->TotalChildCount(), 4);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), tree.tabItemNodes[0]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1)->GetTag(), TDD4_SECTION_DIVIDER_TAG);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(2)->GetTag(), TDD4_SECTION_HEADER_TAG);
    EXPECT_EQ(ReadVisibility(tree.columnNode->GetChildAtIndex(2)), VisibleType::GONE);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(3), tree.tabItemNodes[1]);
}

/**
 * @tc.name: ApplySectionLayoutCollapsedSkipsFirstDivider001
 * @tc.desc: With no unsectioned tabs, the first section in the narrow layout skips its
 *           divider so the column does not start with a separator line.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, ApplySectionLayoutCollapsedSkipsFirstDivider001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    tree.pattern->isCollapsedLayout_ = true;
    SectionVector sections = { MakeSectionInfo("SecA", { 0 }) };

    tree.pattern->ApplySectionLayout(sections, {});

    ASSERT_EQ(tree.columnNode->TotalChildCount(), 2);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0)->GetTag(), TDD4_SECTION_HEADER_TAG);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1), tree.tabItemNodes[0]);
    EXPECT_EQ(ReadVisibility(tree.columnNode->GetChildAtIndex(0)), VisibleType::GONE);
}

/**
 * @tc.name: ApplySectionLayoutExpandedHeaderVisible001
 * @tc.desc: In the expanded layout the section header stays visible and no divider is
 *           created.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, ApplySectionLayoutExpandedHeaderVisible001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    tree.pattern->isCollapsedLayout_ = false;
    SectionVector sections = { MakeSectionInfo("SecA", { 0, 1 }) };

    tree.pattern->ApplySectionLayout(sections, {});

    ASSERT_EQ(tree.columnNode->TotalChildCount(), 3);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0)->GetTag(), TDD4_SECTION_HEADER_TAG);
    EXPECT_EQ(ReadVisibility(tree.columnNode->GetChildAtIndex(0)), VisibleType::VISIBLE);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1), tree.tabItemNodes[0]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(2), tree.tabItemNodes[1]);
}

// ===================== UpdateSectionHeadersForLayoutMode =====================

/**
 * @tc.name: UpdateSectionHeadersForLayoutModeCollapseInsertsDivider001
 * @tc.desc: Switching to the narrow layout hides the section header and inserts a
 *           divider above the section that still has visible tabs.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, UpdateSectionHeadersForLayoutModeCollapseInsertsDivider001,
    TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    auto header = MakeSectionHeaderNode("SecA");
    header->MountToParent(tree.columnNode, 1);

    tree.pattern->UpdateSectionHeadersForLayoutMode(true);

    ASSERT_EQ(tree.columnNode->TotalChildCount(), 4);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), tree.tabItemNodes[0]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1)->GetTag(), TDD4_SECTION_DIVIDER_TAG);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(2), header);
    EXPECT_EQ(ReadVisibility(header), VisibleType::GONE);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(3), tree.tabItemNodes[1]);
}

/**
 * @tc.name: UpdateSectionHeadersForLayoutModeExpandRemovesDivider001
 * @tc.desc: Switching back to the expanded layout removes every divider and restores the
 *           header visibility.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, UpdateSectionHeadersForLayoutModeExpandRemovesDivider001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });
    auto header = MakeSectionHeaderNode("SecA");
    header->MountToParent(tree.columnNode, 1);
    tree.pattern->UpdateSectionHeadersForLayoutMode(true);
    ASSERT_EQ(tree.columnNode->TotalChildCount(), 4);

    tree.pattern->UpdateSectionHeadersForLayoutMode(false);

    ASSERT_EQ(tree.columnNode->TotalChildCount(), 3);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), tree.tabItemNodes[0]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1), header);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(2), tree.tabItemNodes[1]);
    EXPECT_EQ(ReadVisibility(header), VisibleType::VISIBLE);
}

/**
 * @tc.name: UpdateSectionHeadersForLayoutModeNoHeader001
 * @tc.desc: Without any section header the narrow layout adds no divider and leaves the
 *           column children untouched.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, UpdateSectionHeadersForLayoutModeNoHeader001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig(), Tdd4TabConfig() });

    tree.pattern->UpdateSectionHeadersForLayoutMode(true);

    EXPECT_EQ(tree.columnNode->TotalChildCount(), 2);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), tree.tabItemNodes[0]);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(1), tree.tabItemNodes[1]);
}

/**
 * @tc.name: UpdateSectionHeadersForLayoutModeHiddenSectionNoDivider001
 * @tc.desc: A section whose tabs are all GONE gets no divider in the narrow layout, only
 *           its header is hidden.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, UpdateSectionHeadersForLayoutModeHiddenSectionNoDivider001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    auto header = MakeSectionHeaderNode("SecA");
    header->MountToParent(tree.columnNode, 0);
    tree.tabItemNodes[0]->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);

    tree.pattern->UpdateSectionHeadersForLayoutMode(true);

    EXPECT_EQ(tree.columnNode->TotalChildCount(), 2);
    EXPECT_EQ(tree.columnNode->GetChildAtIndex(0), header);
    EXPECT_EQ(ReadVisibility(header), VisibleType::GONE);
}

// ===================== CreateSectionDivider =====================

/**
 * @tc.name: CreateSectionDividerProperties001
 * @tc.desc: The narrow-layout divider is a 30vp x 1vp node with 16vp/24vp vertical
 *           margins and a background color.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CreateSectionDividerProperties001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });

    auto dividerNode = tree.pattern->CreateSectionDivider();

    ASSERT_NE(dividerNode, nullptr);
    EXPECT_EQ(dividerNode->GetTag(), TDD4_SECTION_DIVIDER_TAG);
    EXPECT_NEAR(ReadIdealWidth(dividerNode), TDD4_DIVIDER_WIDTH.Value(), TDD4_EPSILON);
    EXPECT_NEAR(ReadIdealHeight(dividerNode), TDD4_DIVIDER_HEIGHT.Value(), TDD4_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(dividerNode, true), TDD4_DIVIDER_TOP_MARGIN.Value(), TDD4_EPSILON);
    EXPECT_NEAR(ReadMarginEdge(dividerNode, false), TDD4_DIVIDER_BOTTOM_MARGIN.Value(), TDD4_EPSILON);
    auto renderContext = dividerNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->GetBackgroundColor().has_value());
}

// ===================== CreateOrUpdateTabItemTextAndIcon =====================

/**
 * @tc.name: CreateOrUpdateTabItemReplaceIconWithSymbol001
 * @tc.desc: When the param asks for a symbol but the row holds an Image, the icon child
 *           is replaced by a Symbol node in place.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CreateOrUpdateTabItemReplaceIconWithSymbol001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    auto tabContentPattern = tree.tabContentNodes[0]->GetPattern<TabContentPattern>();
    ASSERT_NE(tabContentPattern, nullptr);
    tabContentPattern->tabBarParam_.SetIcon("");
    TabBarSymbol symbol;
    tabContentPattern->tabBarParam_.SetSymbol(symbol);
    RefPtr<FrameNode> iconNode;
    RefPtr<FrameNode> textNode;

    tree.pattern->CreateOrUpdateTabItemTextAndIcon(tabContentPattern->tabBarParam_,
        tree.tabItemNodes[0], tabContentPattern, 0, iconNode, textNode);

    ASSERT_EQ(tree.rowNodes[0]->TotalChildCount(), 2);
    EXPECT_EQ(tree.rowNodes[0]->GetChildAtIndex(0)->GetTag(), V2::SYMBOL_ETS_TAG);
    EXPECT_EQ(iconNode, tree.rowNodes[0]->GetChildAtIndex(0));
    EXPECT_EQ(textNode, tree.textNodes[0]);
}

/**
 * @tc.name: CreateOrUpdateTabItemReplaceSymbolWithIcon001
 * @tc.desc: When the param asks for an image but the row holds a Symbol, the icon child
 *           is replaced by an Image node.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CreateOrUpdateTabItemReplaceSymbolWithIcon001, TestSize.Level1)
{
    Tdd4TabConfig symbolConfig;
    symbolConfig.iconIsSymbol = true;
    SidebarSectionTree tree;
    tree.Build({ symbolConfig });
    auto tabContentPattern = tree.tabContentNodes[0]->GetPattern<TabContentPattern>();
    ASSERT_NE(tabContentPattern, nullptr);
    ASSERT_EQ(tree.rowNodes[0]->GetChildAtIndex(0)->GetTag(), V2::SYMBOL_ETS_TAG);
    RefPtr<FrameNode> iconNode;
    RefPtr<FrameNode> textNode;

    tree.pattern->CreateOrUpdateTabItemTextAndIcon(tabContentPattern->tabBarParam_,
        tree.tabItemNodes[0], tabContentPattern, 0, iconNode, textNode);

    ASSERT_EQ(tree.rowNodes[0]->TotalChildCount(), 2);
    EXPECT_EQ(tree.rowNodes[0]->GetChildAtIndex(0)->GetTag(), V2::IMAGE_ETS_TAG);
    EXPECT_EQ(iconNode, tree.rowNodes[0]->GetChildAtIndex(0));
    EXPECT_EQ(textNode, tree.textNodes[0]);
}

/**
 * @tc.name: CreateOrUpdateTabItemRemoveIcon001
 * @tc.desc: A text-only param removes the existing icon child from the row.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CreateOrUpdateTabItemRemoveIcon001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    auto tabContentPattern = tree.tabContentNodes[0]->GetPattern<TabContentPattern>();
    ASSERT_NE(tabContentPattern, nullptr);
    tabContentPattern->tabBarParam_.SetIcon("");
    RefPtr<FrameNode> iconNode;
    RefPtr<FrameNode> textNode;

    tree.pattern->CreateOrUpdateTabItemTextAndIcon(tabContentPattern->tabBarParam_,
        tree.tabItemNodes[0], tabContentPattern, 0, iconNode, textNode);

    ASSERT_EQ(tree.rowNodes[0]->TotalChildCount(), 1);
    EXPECT_EQ(tree.rowNodes[0]->GetChildAtIndex(0), tree.textNodes[0]);
    EXPECT_EQ(iconNode, nullptr);
    EXPECT_EQ(textNode, tree.textNodes[0]);
}

/**
 * @tc.name: CreateOrUpdateTabItemRemoveText001
 * @tc.desc: An icon-only param removes the existing text child from the row.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CreateOrUpdateTabItemRemoveText001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    auto tabContentPattern = tree.tabContentNodes[0]->GetPattern<TabContentPattern>();
    ASSERT_NE(tabContentPattern, nullptr);
    tabContentPattern->tabBarParam_.SetText("");
    RefPtr<FrameNode> iconNode;
    RefPtr<FrameNode> textNode;

    tree.pattern->CreateOrUpdateTabItemTextAndIcon(tabContentPattern->tabBarParam_,
        tree.tabItemNodes[0], tabContentPattern, 0, iconNode, textNode);

    ASSERT_EQ(tree.rowNodes[0]->TotalChildCount(), 1);
    EXPECT_EQ(tree.rowNodes[0]->GetChildAtIndex(0), tree.iconNodes[0]);
    EXPECT_EQ(iconNode, tree.iconNodes[0]);
    EXPECT_EQ(textNode, nullptr);
}

/**
 * @tc.name: CreateOrUpdateTabItemAddMissingIcon001
 * @tc.desc: When the row only holds a text child, a new icon is created and mounted in
 *           front of it so the row reads [icon, text].
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CreateOrUpdateTabItemAddMissingIcon001, TestSize.Level1)
{
    Tdd4TabConfig textOnly;
    textOnly.makeIcon = false;
    SidebarSectionTree tree;
    tree.Build({ textOnly });
    auto tabContentPattern = tree.tabContentNodes[0]->GetPattern<TabContentPattern>();
    ASSERT_NE(tabContentPattern, nullptr);
    ASSERT_EQ(tree.rowNodes[0]->TotalChildCount(), 1);
    RefPtr<FrameNode> iconNode;
    RefPtr<FrameNode> textNode;

    tree.pattern->CreateOrUpdateTabItemTextAndIcon(tabContentPattern->tabBarParam_,
        tree.tabItemNodes[0], tabContentPattern, 0, iconNode, textNode);

    ASSERT_EQ(tree.rowNodes[0]->TotalChildCount(), 2);
    EXPECT_EQ(tree.rowNodes[0]->GetChildAtIndex(0)->GetTag(), V2::IMAGE_ETS_TAG);
    EXPECT_EQ(tree.rowNodes[0]->GetChildAtIndex(1), tree.textNodes[0]);
    EXPECT_EQ(iconNode, tree.rowNodes[0]->GetChildAtIndex(0));
    EXPECT_EQ(textNode, tree.textNodes[0]);
}

/**
 * @tc.name: CreateOrUpdateTabItemAddMissingText001
 * @tc.desc: When the row only holds an icon child, a new text node is appended after it.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CreateOrUpdateTabItemAddMissingText001, TestSize.Level1)
{
    Tdd4TabConfig iconOnly;
    iconOnly.makeText = false;
    SidebarSectionTree tree;
    tree.Build({ iconOnly });
    auto tabContentPattern = tree.tabContentNodes[0]->GetPattern<TabContentPattern>();
    ASSERT_NE(tabContentPattern, nullptr);
    ASSERT_EQ(tree.rowNodes[0]->TotalChildCount(), 1);
    RefPtr<FrameNode> iconNode;
    RefPtr<FrameNode> textNode;

    tree.pattern->CreateOrUpdateTabItemTextAndIcon(tabContentPattern->tabBarParam_,
        tree.tabItemNodes[0], tabContentPattern, 0, iconNode, textNode);

    ASSERT_EQ(tree.rowNodes[0]->TotalChildCount(), 2);
    EXPECT_EQ(tree.rowNodes[0]->GetChildAtIndex(0), tree.iconNodes[0]);
    EXPECT_EQ(tree.rowNodes[0]->GetChildAtIndex(1)->GetTag(), V2::TEXT_ETS_TAG);
    EXPECT_EQ(iconNode, tree.iconNodes[0]);
    EXPECT_EQ(textNode, tree.rowNodes[0]->GetChildAtIndex(1));
}

/**
 * @tc.name: CreateOrUpdateTabItemCustomStyleNode001
 * @tc.desc: A SUBTABBATSTYLE item with a custom style node replaces the last row child
 *           with that node and keeps using it as the text slot.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CreateOrUpdateTabItemCustomStyleNode001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    auto tabContentPattern = tree.tabContentNodes[0]->GetPattern<TabContentPattern>();
    ASSERT_NE(tabContentPattern, nullptr);
    tabContentPattern->SetTabBarStyle(TabBarStyle::SUBTABBATSTYLE);
    auto customNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    tabContentPattern->SetCustomStyleNode(customNode);
    RefPtr<FrameNode> iconNode;
    RefPtr<FrameNode> textNode;

    tree.pattern->CreateOrUpdateTabItemTextAndIcon(tabContentPattern->tabBarParam_,
        tree.tabItemNodes[0], tabContentPattern, 0, iconNode, textNode);

    ASSERT_EQ(tree.rowNodes[0]->TotalChildCount(), 2);
    EXPECT_EQ(tree.rowNodes[0]->GetChildAtIndex(1), customNode);
    EXPECT_EQ(textNode, customNode);
    EXPECT_EQ(iconNode, tree.iconNodes[0]);
}

/**
 * @tc.name: CreateOrUpdateTabItemMargins001
 * @tc.desc: After reconciling the children, the icon and text get the sidebar edge
 *           margins and the text takes the remaining row width.
 * @tc.type: FUNC
 */
HWTEST_F(TabsSidebarTabListTdd4TestNg, CreateOrUpdateTabItemMargins001, TestSize.Level1)
{
    SidebarSectionTree tree;
    tree.Build({ Tdd4TabConfig() });
    auto tabContentPattern = tree.tabContentNodes[0]->GetPattern<TabContentPattern>();
    ASSERT_NE(tabContentPattern, nullptr);
    RefPtr<FrameNode> iconNode;
    RefPtr<FrameNode> textNode;

    tree.pattern->CreateOrUpdateTabItemTextAndIcon(tabContentPattern->tabBarParam_,
        tree.tabItemNodes[0], tabContentPattern, 0, iconNode, textNode);

    const auto& iconMargin = tree.iconNodes[0]->GetLayoutProperty()->GetMarginProperty();
    ASSERT_NE(iconMargin, nullptr);
    ASSERT_TRUE(iconMargin->left.has_value());
    EXPECT_NEAR(iconMargin->left.value().GetDimension().Value(), 8.0, TDD4_EPSILON);
    auto textProp = tree.textNodes[0]->GetLayoutProperty();
    ASSERT_NE(textProp, nullptr);
    EXPECT_NEAR(textProp->magicItemProperty_.GetLayoutWeight().value_or(-1.0f), 1.0f, TDD4_EPSILON);
}
} // namespace OHOS::Ace::NG
