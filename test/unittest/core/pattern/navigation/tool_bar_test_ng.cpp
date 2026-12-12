/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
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

#include "mock_navigation_route.h"

#define protected public
#define private public
#include "core/common/agingadapation/aging_adapation_dialog_theme.h"
#include "core/common/agingadapation/aging_adapation_dialog_util.h"
#include "core/common/multi_thread_build_manager.h"
#include "core/components/button/button_theme.h"
#include "core/components/select/select_theme.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/navigation/bar_item_event_hub.h"
#include "core/components_ng/pattern/navigation/bar_item_node.h"
#include "core/components_ng/pattern/navigation/bar_item_pattern.h"
#include "core/components_ng/pattern/navigation/nav_bar_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navigation/tool_bar_layout_algorithm.h"
#include "core/components_ng/pattern/navigation/tool_bar_node.h"
#include "core/components_ng/pattern/navigation/tool_bar_pattern.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
constexpr Color FRONT_COLOR = Color(0xff0000ff);
const std::string BAR_ITEM_ETS_TAG = "BarItem";
const std::string FRAME_ITEM_ETS_TAG = "FrameItem";
const std::string EMPTY_STRING = "";
const std::string NAV_BAR_NODE_TITLE = "title";
const std::string NAV_BAR_NODE_MENU = "menu";
const std::string NAV_BAR_NODE_BACK_BUTTON = "back_button";
const std::string NAVIGATION_GROUP_NODE = "navigation_group_node";
const std::string MENU_ITEM_ICON = "menu_item_icon";
const std::string MENU_ITEM_TEXT = "menu_item";
struct TestParameters {
    RefPtr<MockPipelineContext> pipeline = nullptr;
    RefPtr<NavigationBarTheme> theme = nullptr;
    RefPtr<NavBarLayoutProperty> navBarLayoutProperty = nullptr;
    RefPtr<NavigationGroupNode> navigationGroupNode = nullptr;
    NG::BarItem menuItem;
    std::vector<NG::BarItem> menuItems;
};

// Frame size of the branch-test toolbar item so FindChildByPosition() can resolve it.
constexpr double TOOL_BAR_ITEM_WIDTH = 100.0;
constexpr double TOOL_BAR_ITEM_HEIGHT = 50.0;

// Node + pattern combination used by the toolbar branch tests below.
struct ToolBarBranchNodes {
    RefPtr<FrameNode> containerNode;
    RefPtr<NavToolbarNode> toolbarNode;
    RefPtr<NavToolbarPattern> toolbarPattern;
    RefPtr<FrameNode> toolBarItemNode;
    RefPtr<BarItemNode> barItemNode;
};
} // namespace
class ToolBarTestNg : public testing::Test {
public:
    static RefPtr<ButtonTheme> buttonTheme_;
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    static void MockPipelineContextGetTheme();
    static void SetUpToolBarBranchEnvironment(RefPtr<NavigationBarTheme>& navigationTheme);
    static void TearDownToolBarBranchEnvironment();
    static void CreateToolBarBranchNodes(ToolBarBranchNodes& nodes);
    void CreateNavBar();
    void CreateTitlebar();
    void CreateToolbar();
    void InitializationParameters(TestParameters& testParameters);
    void SetUp() override;
    void TearDown() override;
    void InitToolBarItemInfos(std::vector<NG::BarItem>& toolBarItems);
    void UpdateBarItemNodeWithItem(const RefPtr<NavToolbarNode>& toolBarNode, std::vector<NG::BarItem>& toolBarItems);
    RefPtr<NavToolbarPattern> toolBarPattern_;
    RefPtr<NavToolbarNode> toolBarNode_;
    RefPtr<NavBarPattern> navBarpattern_;
    RefPtr<NavBarNode> navBarNode_;
    RefPtr<TitleBarNode> titleBarNode_;
};

RefPtr<ButtonTheme> ToolBarTestNg::buttonTheme_ = nullptr;

void ToolBarTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();

    buttonTheme_ = AceType::MakeRefPtr<ButtonTheme>();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
        if (type == ButtonTheme::TypeId()) {
            return buttonTheme_;
        } else {
            return nullptr;
        }
    });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void ToolBarTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();

    buttonTheme_ = nullptr;
}

// Branch-test environment: pipeline + container wired together so NavigationGetTheme() (which resolves
// the pipeline through Container::Current()->GetPipelineContext()) can find the mock theme manager.
void ToolBarTestNg::SetUpToolBarBranchEnvironment(RefPtr<NavigationBarTheme>& navigationTheme)
{
    SetUpTestSuite();
    MockContainer::SetUp(MockPipelineContext::GetCurrent());
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    navigationTheme = AceType::MakeRefPtr<NavigationBarTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(
        [navigationTheme](ThemeType type) -> RefPtr<Theme> {
            if (type == ButtonTheme::TypeId()) {
                return buttonTheme_;
            }
            return navigationTheme;
        });
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(navigationTheme));
}

void ToolBarTestNg::TearDownToolBarBranchEnvironment()
{
    MockContainer::TearDown();
    TearDownTestSuite();
}

// Creates a toolbar whose container holds a hit-testable toolBarItem; the barItem is the first child of
// the toolBarItem so both FindChildByPosition() and GetFirstChild() resolve to non-null nodes.
void ToolBarTestNg::CreateToolBarBranchNodes(ToolBarBranchNodes& nodes)
{
    nodes.containerNode = FrameNode::GetOrCreateFrameNode("Container",
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    nodes.toolbarNode = NavToolbarNode::GetOrCreateToolbarNode("Toolbar",
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    nodes.toolbarNode->SetToolbarContainerNode(nodes.containerNode);
    nodes.toolbarPattern = nodes.toolbarNode->GetPattern<NavToolbarPattern>();
    nodes.toolBarItemNode = FrameNode::GetOrCreateFrameNode(V2::BAR_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ButtonPattern>(); });
    nodes.toolBarItemNode->isActive_ = true;
    auto geometryNode = nodes.toolBarItemNode->GetGeometryNode();
    geometryNode->SetFrameWidth(TOOL_BAR_ITEM_WIDTH);
    geometryNode->SetFrameHeight(TOOL_BAR_ITEM_HEIGHT);
    nodes.containerNode->children_.emplace_front(nodes.toolBarItemNode);
    nodes.barItemNode = BarItemNode::GetOrCreateBarItemNode(V2::BAR_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    nodes.toolBarItemNode->AddChild(nodes.barItemNode);
}

void ToolBarTestNg::SetUp()
{
    toolBarPattern_ = AceType::MakeRefPtr<NavToolbarPattern>();
    toolBarNode_ = AceType::MakeRefPtr<NavToolbarNode>("tag", 1);
}

void ToolBarTestNg::TearDown()
{
    toolBarPattern_ = nullptr;
    toolBarNode_ = nullptr;
}

void ToolBarTestNg::MockPipelineContextGetTheme()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
}

void ToolBarTestNg::CreateNavBar()
{
    std::string barTag = BAR_ITEM_ETS_TAG;
    auto navBarNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    navBarNode_ = NavBarNode::GetOrCreateNavBarNode(
        barTag, navBarNodeId, []() { return AceType::MakeRefPtr<OHOS::Ace::NG::NavBarPattern>(); });
    ASSERT_NE(navBarNode_, nullptr);
    navBarpattern_ = navBarNode_->GetPattern<NavBarPattern>();
    ASSERT_NE(navBarpattern_, nullptr);
}

void ToolBarTestNg::CreateTitlebar()
{
    std::string barTag = BAR_ITEM_ETS_TAG;
    int32_t titleBarNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    titleBarNode_ = TitleBarNode::GetOrCreateTitleBarNode(
        V2::TITLE_BAR_ETS_TAG, titleBarNodeId, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode_, nullptr);
}

void ToolBarTestNg::CreateToolbar()
{
    std::string barTag = BAR_ITEM_ETS_TAG;
    int32_t toolBarNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    toolBarNode_ = NavToolbarNode::GetOrCreateToolbarNode(
        V2::TOOL_BAR_ETS_TAG, toolBarNodeId, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolBarNode_, nullptr);
}

void ToolBarTestNg::InitializationParameters(TestParameters& testParameters)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    ASSERT_NE(themeManager, nullptr);
    testParameters.pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(testParameters.pipeline, nullptr);
    testParameters.pipeline->SetThemeManager(themeManager);
    testParameters.theme = AceType::MakeRefPtr<NavigationBarTheme>();
    ASSERT_NE(testParameters.theme, nullptr);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(testParameters.theme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(testParameters.theme));
    auto selectTheme = AceType::MakeRefPtr<SelectTheme>();
    ASSERT_NE(selectTheme, nullptr);
    EXPECT_CALL(*themeManager, GetTheme(SelectTheme::TypeId())).WillRepeatedly(Return(selectTheme));

    CreateNavBar();
    CreateTitlebar();
    CreateToolbar();

    testParameters.navBarLayoutProperty = navBarNode_->GetLayoutProperty<NavBarLayoutProperty>();
    ASSERT_NE(testParameters.navBarLayoutProperty, nullptr);
    navBarNode_->SetTitleBarNode(titleBarNode_);
    auto title = FrameNode::GetOrCreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(title, nullptr);
    titleBarNode_->SetTitle(title);
    navBarNode_->SetToolBarNode(toolBarNode_);
    auto menu = AceType::MakeRefPtr<FrameNode>(
        NAV_BAR_NODE_MENU, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menu, nullptr);
    navBarNode_->SetMenu(menu);
    auto backButton = AceType::MakeRefPtr<FrameNode>(
        NAV_BAR_NODE_BACK_BUTTON, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(backButton, nullptr);
    titleBarNode_->SetBackButton(backButton);
    testParameters.navigationGroupNode = AceType::MakeRefPtr<NavigationGroupNode>(NAVIGATION_GROUP_NODE,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<NavigationPattern>());
    ASSERT_NE(testParameters.navigationGroupNode, nullptr);
    auto navigationPattern = testParameters.navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    navigationPattern->SetNavigationMode(NavigationMode::AUTO);
    navBarNode_->SetParent(testParameters.navigationGroupNode);
    testParameters.menuItem.action = []() {};
    testParameters.menuItem.icon = MENU_ITEM_ICON;
    testParameters.menuItems.push_back(testParameters.menuItem);
    navBarpattern_->SetTitleBarMenuItems(testParameters.menuItems);
}

void ToolBarTestNg::InitToolBarItemInfos(std::vector<NG::BarItem>& toolBarItems)
{
    bool isEnabled = true;
    std::function<void()> menuAction = [&isEnabled]() {
        isEnabled = !isEnabled;
    };
    BarItem toolBarItemOne = {
        .text = "toolBarItemOne",
        .icon = "file://data/data/com.example.test/res/example.svg",
        .isEnabled = isEnabled,
        .action = menuAction };
    toolBarItems.push_back(toolBarItemOne);
    BarItem toolBarItemTwo = {
        .text = "toolBarItemTwo",
        .icon = "file://data/data/com.example.test/res/example.svg",
        .isEnabled = isEnabled,
        .action = menuAction };
    toolBarItems.push_back(toolBarItemTwo);
    BarItem toolBarItemThree = {
        .text = "toolBarItemThree",
        .icon = "file://data/data/com.example.test/res/example.svg",
        .isEnabled = isEnabled,
        .action = menuAction };
    toolBarItems.push_back(toolBarItemThree);
    BarItem toolBarItemFour = {
        .text = "toolBarItemFour",
        .icon = "file://data/data/com.example.test/res/example.svg",
        .isEnabled = isEnabled,
        .action = menuAction };
    toolBarItems.push_back(toolBarItemFour);
    BarItem toolBarItemFive = {
        .text = "toolBarItemFive",
        .icon = "file://data/data/com.example.test/res/example.svg",
        .isEnabled = isEnabled,
        .action = menuAction };
    toolBarItems.push_back(toolBarItemFive);
    BarItem toolBarItemSix = {
        .text = "toolBarItemSix",
        .icon = "file://data/data/com.example.test/res/example.svg",
        .isEnabled = isEnabled,
        .action = menuAction };
    toolBarItems.push_back(toolBarItemSix);
}

void ToolBarTestNg::UpdateBarItemNodeWithItem(const RefPtr<NavToolbarNode>& toolBarNode,
    std::vector<NG::BarItem>& toolBarItems)
{
    for (const auto& barItem : toolBarItems) {
        int32_t barItemNodeId = ElementRegister::GetInstance()->MakeUniqueId();
        auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
            V2::BAR_ITEM_ETS_TAG, barItemNodeId, []() { return AceType::MakeRefPtr<BarItemPattern>(); });
        if (barItem.text.has_value() && !barItem.text.value().empty()) {
            int32_t nodeId = ElementRegister::GetInstance()->MakeUniqueId();
            auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, nodeId, AceType::MakeRefPtr<TextPattern>());
            auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
            CHECK_NULL_VOID(textLayoutProperty);
            textLayoutProperty->UpdateContent(barItem.text.value());
            textLayoutProperty->UpdateFontSize(10.0_vp);
            textLayoutProperty->UpdateTextColor(Color(0xE6000000));
            textLayoutProperty->UpdateTextAlign(TextAlign::CENTER);
            barItemNode->SetTextNode(textNode);
            barItemNode->AddChild(textNode);
        }
        if (barItem.icon.has_value() && !barItem.icon.value().empty()) {
            int32_t nodeId = ElementRegister::GetInstance()->MakeUniqueId();
            ImageSourceInfo info(barItem.icon.value());
            auto iconNode = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG, nodeId, AceType::MakeRefPtr<ImagePattern>());
            auto imageLayoutProperty = iconNode->GetLayoutProperty<ImageLayoutProperty>();
            CHECK_NULL_VOID(imageLayoutProperty);
            auto theme = NavigationGetTheme();
            CHECK_NULL_VOID(theme);
            auto iconSize = theme->GetMenuIconSize();
            imageLayoutProperty->UpdateUserDefinedIdealSize(CalcSize(CalcLength(iconSize), CalcLength(iconSize)));
            iconNode->MarkModifyDone();
            barItemNode->SetIconNode(iconNode);
            barItemNode->AddChild(iconNode);
        }
        if (barItem.action) {
            auto eventHub = barItemNode->GetEventHub<BarItemEventHub>();
            CHECK_NULL_VOID(eventHub);
            eventHub->SetItemAction(barItem.action);
        }
        auto barItemPattern = barItemNode->GetPattern<BarItemPattern>();
        barItemNode->MarkModifyDone();
        toolBarNode->AddChild(barItemNode);
    }
}

/**
 * @tc.name: ToolBarPatternTest001
 * @tc.desc: Test the CreateLayoutAlgorithm and IsAtomicNode function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Test the CreateLayoutAlgorithm function.
     * @tc.expected: result is not empty.
     */
    auto result = toolBarPattern_->CreateLayoutAlgorithm();
    EXPECT_NE(result, nullptr);

    /**
     * @tc.steps: step2. Test the IsAtomicNode function.
     * @tc.expected: result is false.
     */
    auto atomicNode = toolBarPattern_->IsAtomicNode();
    EXPECT_FALSE(atomicNode);
}

/**
 * @tc.name: ToolbarNodeTest001
 * @tc.desc: Test the SetToolbarContainerNode, GetToolbarContainerNode and IsAtomicNode function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolbarNodeTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Test the SetToolbarContainerNode and GetToolbarContainerNode function.
     * @tc.expected: result is empty.
     */
    RefPtr<UINode> customNode = nullptr;
    toolBarNode_->SetToolbarContainerNode(customNode);
    auto result = toolBarNode_->GetToolbarContainerNode();
    EXPECT_EQ(result, nullptr);

    /**
     * @tc.steps: step2. Test the IsAtomicNode function.
     * @tc.expected: result is false.
     */
    auto atomicNode = toolBarNode_->IsAtomicNode();
    EXPECT_FALSE(atomicNode);
}

/**
 * @tc.name: ToolbarNodeTest002
 * @tc.desc: Test the GetOrCreateToolbarNode function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolbarNodeTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. initialization.
     */
    std::string tag = "tag";
    int32_t nodeId = 1;
    std::function<RefPtr<Pattern>(void)> patternCreator;

    /**
     * @tc.steps: step2. Test the GetOrCreateToolbarNode function.
     * @tc.expected: result is not empty.
     */
    auto result = toolBarNode_->GetOrCreateToolbarNode(tag, nodeId, patternCreator);
    EXPECT_NE(result, nullptr);
}

/**
 * @tc.name: ToolBarPatternTest002
 * @tc.desc: Test the SetToolbarOptions function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest002, TestSize.Level1)
{
    auto frameNode =
        FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<NavToolbarPattern>());
    EXPECT_NE(frameNode, nullptr);
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    NavigationToolbarOptions opt;
    navToolbarPattern->SetToolbarOptions(opt);
}

/**
 * @tc.name: ToolBarPatternTest003
 * @tc.desc: Test the SetToolbarOptions function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest003, TestSize.Level1)
{
    auto frameNode =
        FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<NavToolbarPattern>());
    EXPECT_NE(frameNode, nullptr);
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    NavigationToolbarOptions opt;
    opt.bgOptions.color = std::make_optional(FRONT_COLOR);
    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    opt.bgOptions.blurStyleOption = blurStyleOption;
    navToolbarPattern->SetToolbarOptions(opt);
}

/**
 * @tc.name: ToolBarPatternTest004
 * @tc.desc: Test the SetToolbarOptions function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest004, TestSize.Level1)
{
    auto frameNode =
        FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<NavToolbarPattern>());
    EXPECT_NE(frameNode, nullptr);
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    NavigationToolbarOptions opt;
    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    opt.bgOptions.blurStyleOption = blurStyleOption;
    navToolbarPattern->SetToolbarOptions(opt);
}

/**
 * @tc.name: ToolBarPatternTest005
 * @tc.desc: Test the SetToolbarOptions function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest005, TestSize.Level1)
{
    auto frameNode =
        FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<NavToolbarPattern>());
    EXPECT_NE(frameNode, nullptr);
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    NavigationToolbarOptions opt;
    opt.bgOptions.color = std::make_optional(FRONT_COLOR);
    navToolbarPattern->SetToolbarOptions(opt);
}

/**
 * @tc.name: ToolBarPatternTest006
 * @tc.desc: Test the SetDefaultBackgroundColorIfNeeded function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest006, TestSize.Level1)
{
    auto frameNode =
        FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<NavToolbarPattern>());
    EXPECT_NE(frameNode, nullptr);
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    navToolbarPattern->options_.bgOptions.color = std::make_optional(FRONT_COLOR);
    navToolbarPattern->SetDefaultBackgroundColorIfNeeded(frameNode);
}

/**
 * @tc.name: ToolBarPatternTest007
 * @tc.desc: Test the InitLongPressEvent function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest007, TestSize.Level1)
{
    auto frameNode =
        FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<NavToolbarPattern>());
    EXPECT_NE(frameNode, nullptr);
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);

    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    auto imageNode = FrameNode::CreateFrameNode(
        V2::IMAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ImagePattern>());
    ASSERT_NE(imageNode, nullptr);
    auto textNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);

    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
            V2::BAR_ITEM_ETS_TAG, 1000, []() { return AceType::MakeRefPtr<Pattern>(); });
    barItemNode->SetIconNode(imageNode);
    barItemNode->SetTextNode(textNode);

    navToolbarPattern->InitLongPressEvent(gestureHub);
    auto longPressRecognizer = gestureHub->GetLongPressRecognizer();
    EXPECT_NE(longPressRecognizer, nullptr);
    EXPECT_NE(longPressRecognizer->onActionEnd_, nullptr);
}

/**
 * @tc.name: ToolBarPatternTest008
 * @tc.desc: Test the HandleLongPressActionEnd function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest008, TestSize.Level1)
{
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(
        "Toolbar", 201, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    auto navToolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    auto containerNode = FrameNode::GetOrCreateFrameNode(
        "Container", 101, []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(containerNode, nullptr);
    toolbarNode->SetToolbarContainerNode(containerNode);

    auto gestureHub = toolbarNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    auto imageNode = FrameNode::CreateFrameNode(
        V2::IMAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ImagePattern>());
    ASSERT_NE(imageNode, nullptr);
    auto textNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);

    navToolbarPattern->dialogNode_ =
        FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 1, AceType::MakeRefPtr<NavToolbarPattern>());
    ASSERT_NE(navToolbarPattern->dialogNode_, nullptr);
    navToolbarPattern->HandleLongPressActionEnd();
    EXPECT_EQ(navToolbarPattern->dialogNode_, nullptr);
}

/**
 * @tc.name: ToolBarPatternTest009
 * @tc.desc: Test the SetToolbarOptions function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest009, TestSize.Level1)
{
    auto frameNode =
        FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<NavToolbarPattern>());
    EXPECT_NE(frameNode, nullptr);
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    NavigationToolbarOptions opt;
    opt.brOptions.textHideOptions = true;
    navToolbarPattern->SetToolbarOptions(opt);
}

/**
 * @tc.name: ToolBarPatternTest010
 * @tc.desc: Test the SetToolbarOptions function and check value.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest010, TestSize.Level1)
{
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    EXPECT_NE(toolbarNode, nullptr);
    auto navToolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    NavigationToolbarOptions opt;
    opt.bgOptions.color = std::make_optional(FRONT_COLOR);
    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    opt.bgOptions.blurStyleOption = blurStyleOption;
    opt.brOptions.textHideOptions = true;
    navToolbarPattern->SetToolbarOptions(opt);
    navToolbarPattern->OnModifyDone();
    EXPECT_EQ(
        navToolbarPattern->options_.bgOptions.color, FRONT_COLOR);
    EXPECT_EQ(
        navToolbarPattern->options_.bgOptions.blurStyleOption->blurStyle, BlurStyle::NO_MATERIAL);
    EXPECT_EQ(
        navToolbarPattern->options_.brOptions.textHideOptions, true);
}

/**
 * @tc.name: ToolBarPatternTest011
 * @tc.desc: Test the SetToolbarOptions function and check value.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest011, TestSize.Level1)
{
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    EXPECT_NE(toolbarNode, nullptr);
    auto navToolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    NavigationToolbarOptions opt;
    navToolbarPattern->SetToolbarOptions(opt);
    navToolbarPattern->OnModifyDone();
    EXPECT_EQ(
        navToolbarPattern->options_.brOptions.textHideOptions, false);
}
/**
 * @tc.name: ToolBarPatternTest012
 * @tc.desc: Test the SetToolbarOptions function and check value.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternTest012, TestSize.Level1)
{
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    EXPECT_NE(toolbarNode, nullptr);
    auto navToolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    NavigationToolbarOptions opt;
    opt.brOptions.textHideOptions = false;
    navToolbarPattern->SetToolbarOptions(opt);
    navToolbarPattern->OnModifyDone();
    EXPECT_EQ(
        navToolbarPattern->options_.brOptions.textHideOptions, false);
}

/**
 * @tc.name: SetBackgroundEffectTest001
 * @tc.desc: Branch: if (effectOption.policy == BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE) = true
 *           effectOption.policy == BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetBackgroundEffectTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create toolbarNode and init relative params
     */
    ToolBarTestNg::SetUpTestSuite();
    auto containerNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. create Navigation background options with effectOption.
     */
    NavigationToolbarOptions opt;
    NavigationBackgroundOptions bgOpt;
    bgOpt.color = FRONT_COLOR;
    EffectOption effectOption;
    effectOption.color = Color::RED;
    effectOption.adaptiveColor = AdaptiveColor::AVERAGE;
    effectOption.saturation = 0.5f;
    effectOption.brightness = 0.5f;
    effectOption.blurType = BlurType::BEHIND_WINDOW;
    // set policy as FOLLOWS_WINDOW_ACTIVE_STATE
    effectOption.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    effectOption.inactiveColor = Color::BLUE;
    effectOption.isValidColor = true;
    effectOption.isWindowFocused = false;
    bgOpt.effectOption = effectOption;
    opt.bgOptions = bgOpt;
    toolbarPattern->SetToolbarOptions(opt);

    /**
     * @tc.steps: step3. call onModifyDone and update relative param.
     * @tc.expected: options_ effectOptions is set correct
     */
    toolbarPattern->OnModifyDone();
    auto toolbarEffect = toolbarPattern->options_.bgOptions.effectOption;
    ASSERT_EQ(toolbarEffect.has_value(), true);
    auto effectValue = toolbarEffect.value();
    EXPECT_EQ(effectValue.color, Color::RED);
    EXPECT_EQ(effectValue.adaptiveColor, AdaptiveColor::AVERAGE);
    EXPECT_EQ(effectValue.saturation, 0.5f);
    EXPECT_EQ(effectValue.brightness, 0.5f);
    EXPECT_EQ(effectValue.blurType, BlurType::BEHIND_WINDOW);
    EXPECT_EQ(effectValue.policy, BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE);
    EXPECT_EQ(effectValue.inactiveColor, Color::BLUE);
    EXPECT_EQ(effectValue.isValidColor, true);
    EXPECT_EQ(effectValue.isWindowFocused, false);
}

/**
 * @tc.name: SetBackgroundEffectTest002
 * @tc.desc: Branch: if (effectOption.policy == BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE) = false
 *           effectOption.policy != BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetBackgroundEffectTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create toolbarNode and init relative params
     */
    ToolBarTestNg::SetUpTestSuite();
    auto containerNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. create Navigation background options with effectOption.
     */
    NavigationToolbarOptions opt;
    NavigationBackgroundOptions bgOpt;
    bgOpt.color = FRONT_COLOR;
    EffectOption effectOption;
    effectOption.color = Color::RED;
    effectOption.adaptiveColor = AdaptiveColor::AVERAGE;
    effectOption.saturation = 0.5f;
    effectOption.brightness = 0.5f;
    effectOption.blurType = BlurType::BEHIND_WINDOW;
    // set policy as ALWAYS_ACTIVE
    effectOption.policy = BlurStyleActivePolicy::ALWAYS_ACTIVE;
    effectOption.inactiveColor = Color::BLUE;
    effectOption.isValidColor = true;
    effectOption.isWindowFocused = false;
    bgOpt.effectOption = effectOption;
    opt.bgOptions = bgOpt;
    toolbarPattern->SetToolbarOptions(opt);

    /**
     * @tc.steps: step3. call onModifyDone and update relative param.
     * @tc.expected: options_ effectOptions is set correct
     */
    toolbarPattern->OnModifyDone();
    auto toolbarEffect = toolbarPattern->options_.bgOptions.effectOption;
    ASSERT_EQ(toolbarEffect.has_value(), true);
    auto effectValue = toolbarEffect.value();
    EXPECT_EQ(effectValue.color, Color::RED);
    EXPECT_EQ(effectValue.adaptiveColor, AdaptiveColor::AVERAGE);
    EXPECT_EQ(effectValue.saturation, 0.5f);
    EXPECT_EQ(effectValue.brightness, 0.5f);
    EXPECT_EQ(effectValue.blurType, BlurType::BEHIND_WINDOW);
    EXPECT_EQ(effectValue.policy, BlurStyleActivePolicy::ALWAYS_ACTIVE);
    EXPECT_EQ(effectValue.inactiveColor, Color::BLUE);
    EXPECT_EQ(effectValue.isValidColor, true);
    EXPECT_EQ(effectValue.isWindowFocused, false);
}

/**
 * @tc.name: SetBackgroundEffectTest003
 * @tc.desc: Branch: if (effectOption.policy == BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE) = false
 *           effectOption.policy != BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetBackgroundEffectTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create toolbarNode and init relative params
     */
    ToolBarTestNg::SetUpTestSuite();
    auto containerNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. create Navigation background options with effectOption.
     */
    NavigationToolbarOptions opt;
    NavigationBackgroundOptions bgOpt;
    bgOpt.color = FRONT_COLOR;
    EffectOption effectOption;
    effectOption.color = Color::RED;
    effectOption.adaptiveColor = AdaptiveColor::AVERAGE;
    effectOption.saturation = 0.5f;
    effectOption.brightness = 0.5f;
    effectOption.blurType = BlurType::BEHIND_WINDOW;
    // set policy as ALWAYS_INACTIVE
    effectOption.policy = BlurStyleActivePolicy::ALWAYS_INACTIVE;
    effectOption.inactiveColor = Color::BLUE;
    effectOption.isValidColor = true;
    effectOption.isWindowFocused = false;
    bgOpt.effectOption = effectOption;
    opt.bgOptions = bgOpt;
    toolbarPattern->SetToolbarOptions(opt);

    /**
     * @tc.steps: step3. call onModifyDone and update relative param.
     * @tc.expected: options_ effectOptions is set correct
     */
    toolbarPattern->OnModifyDone();
    auto toolbarEffect = toolbarPattern->options_.bgOptions.effectOption;
    ASSERT_EQ(toolbarEffect.has_value(), true);
    auto effectValue = toolbarEffect.value();
    EXPECT_EQ(effectValue.color, Color::RED);
    EXPECT_EQ(effectValue.adaptiveColor, AdaptiveColor::AVERAGE);
    EXPECT_EQ(effectValue.saturation, 0.5f);
    EXPECT_EQ(effectValue.brightness, 0.5f);
    EXPECT_EQ(effectValue.blurType, BlurType::BEHIND_WINDOW);
    EXPECT_EQ(effectValue.policy, BlurStyleActivePolicy::ALWAYS_INACTIVE);
    EXPECT_EQ(effectValue.inactiveColor, Color::BLUE);
    EXPECT_EQ(effectValue.isValidColor, true);
    EXPECT_EQ(effectValue.isWindowFocused, false);
}

/**
 * @tc.name: SetBackgroundEffectTest004
 * @tc.desc: Branch: if (renderContext->GetBackBlurStyle().has_value()) = true
 *           renderContext->GetBackBlurStyle().has_value() = true
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetBackgroundEffectTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create toolbarNode and init relative params
     */
    ToolBarTestNg::SetUpTestSuite();
    auto containerNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. create Navigation background options with effectOption.
     */
    NavigationToolbarOptions opt;
    NavigationBackgroundOptions bgOpt;
    bgOpt.color = FRONT_COLOR;
    EffectOption effectOption;
    effectOption.color = Color::RED;
    bgOpt.effectOption = effectOption;
    opt.bgOptions = bgOpt;
    toolbarPattern->SetToolbarOptions(opt);

    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    auto renderContext = toolbarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateBackBlurStyle(blurStyleOption);

    /**
     * @tc.steps: step3. call onModifyDone and update relative param.
     * @tc.expected: options_ effectOptions is set correct
     */
    toolbarPattern->OnModifyDone();
    auto toolbarEffect = toolbarPattern->options_.bgOptions.effectOption;
    ASSERT_EQ(toolbarEffect.has_value(), true);
    auto effectValue = toolbarEffect.value();
    EXPECT_EQ(effectValue.color, Color::RED);
    auto contextBlurStyle = renderContext->GetBackBlurStyle();
    EXPECT_EQ(contextBlurStyle.has_value(), true);
}

/**
 * @tc.name: SetBackgroundEffectTest005
 * @tc.desc: Branch: if (renderContext->GetBackBlurRadius().has_value()) = true
 *           renderContext->GetBackBlurRadius().has_value() = true
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetBackgroundEffectTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create toolbarNode and init relative params
     */
    ToolBarTestNg::SetUpTestSuite();
    auto containerNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. create Navigation background options with effectOption.
     */
    NavigationToolbarOptions opt;
    NavigationBackgroundOptions bgOpt;
    bgOpt.color = FRONT_COLOR;
    EffectOption effectOption;
    effectOption.color = Color::RED;
    bgOpt.effectOption = effectOption;
    opt.bgOptions = bgOpt;
    toolbarPattern->SetToolbarOptions(opt);

    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    auto renderContext = toolbarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateBackBlurRadius(Dimension(1.0, DimensionUnit::PERCENT));

    /**
     * @tc.steps: step3. call onModifyDone and update relative param.
     * @tc.expected: options_ effectOptions is set correct
     */
    toolbarPattern->OnModifyDone();
    auto toolbarEffect = toolbarPattern->options_.bgOptions.effectOption;
    ASSERT_EQ(toolbarEffect.has_value(), true);
    auto effectValue = toolbarEffect.value();
    EXPECT_EQ(effectValue.color, Color::RED);
    auto contextBlurRadius = renderContext->GetBackBlurRadius();
    EXPECT_EQ(contextBlurRadius.has_value(), false);
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation001
 * @tc.desc: Test HandleTitleBarAndToolBarAnimation function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, HandleTitleBarAndToolBarAnimation001, TestSize.Level1)
{
    TestParameters testParameters;
    InitializationParameters(testParameters);
    auto navBarLayoutProperty = navBarNode_->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(navBarLayoutProperty, nullptr);
    navBarLayoutProperty->UpdateHideTitleBar(false);
    navBarLayoutProperty->UpdateHideToolBar(false);
    bool needRunTitleBarAnimation = true;
    bool needRunToolBarAnimation = true;
    navBarpattern_->HandleTitleBarAndToolBarAnimation(navBarNode_, needRunTitleBarAnimation, needRunToolBarAnimation);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode_->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty();
    ASSERT_NE(titleBarLayoutProperty, nullptr);
    EXPECT_EQ(titleBarLayoutProperty->propVisibility_, VisibleType::VISIBLE);
    auto toolBarNode = AceType::DynamicCast<NavToolbarNode>(navBarNode_->GetToolBarNode());
    ASSERT_NE(toolBarNode, nullptr);
    auto toolBarLayoutProperty = toolBarNode->GetLayoutProperty();
    ASSERT_NE(toolBarLayoutProperty, nullptr);
    EXPECT_EQ(toolBarLayoutProperty->propVisibility_, VisibleType::GONE);
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation002
 * @tc.desc: Test HandleTitleBarAndToolBarAnimation function when hide bar item text.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, HandleTitleBarAndToolBarAnimation002, TestSize.Level1)
{
    TestParameters testParameters;
    InitializationParameters(testParameters);
    auto navBarLayoutProperty = navBarNode_->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(navBarLayoutProperty, nullptr);
    navBarLayoutProperty->UpdateHideTitleBar(false);
    navBarLayoutProperty->UpdateHideToolBar(false);
    bool needRunTitleBarAnimation = true;
    bool needRunToolBarAnimation = true;
    navBarpattern_->HandleTitleBarAndToolBarAnimation(navBarNode_, needRunTitleBarAnimation, needRunToolBarAnimation);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode_->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty();
    ASSERT_NE(titleBarLayoutProperty, nullptr);
    EXPECT_EQ(titleBarLayoutProperty->propVisibility_, VisibleType::VISIBLE);
    auto toolBarNode = AceType::DynamicCast<NavToolbarNode>(navBarNode_->GetToolBarNode());
    ASSERT_NE(toolBarNode, nullptr);

    auto toolbarPattern = toolBarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    NavigationToolbarOptions opt;
    opt.brOptions.textHideOptions = true;
    toolbarPattern->SetToolbarOptions(opt);
    toolbarPattern->OnModifyDone();

    auto toolBarLayoutProperty = toolBarNode->GetLayoutProperty();
    ASSERT_NE(toolBarLayoutProperty, nullptr);
    EXPECT_EQ(toolBarLayoutProperty->propVisibility_, VisibleType::GONE);
}

/**
 * @tc.name: SetIsHideItemText001
 * @tc.desc: Test the SetIsHideItemText function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetIsHideItemText001, TestSize.Level1)
{
    bool hideText = true;
    bool showText = false;
    toolBarNode_->SetIsHideItemText(hideText);
    bool result = toolBarNode_->isHideItemText_;
    EXPECT_EQ(result, hideText);
    toolBarNode_->SetIsHideItemText(showText);
    result = toolBarNode_->isHideItemText_;
    EXPECT_EQ(result, showText);
}

/**
 * @tc.name: IsHideTextTest001
 * @tc.desc: Test the IsHideText function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, IsHideTextTest001, TestSize.Level1)
{
    bool hideText = true;
    bool showText = false;
    toolBarNode_->SetIsHideItemText(hideText);
    bool result = toolBarNode_->IsHideItemText();
    EXPECT_EQ(result, hideText);
    toolBarNode_->SetIsHideItemText(showText);
    result = toolBarNode_->IsHideItemText();
    EXPECT_EQ(result, showText);
}

/**
 * @tc.name: IsHideTextTest002
 * @tc.desc: Test the IsHideText function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, IsHideTextTest002, TestSize.Level1)
{
    bool hideText = true;
    bool showText = false;
    toolBarNode_->SetIsHideItemText(showText);
    bool result = toolBarNode_->IsHideItemText();
    EXPECT_EQ(result, showText);
    toolBarNode_->SetIsHideItemText(hideText);
    result = toolBarNode_->IsHideItemText();
    EXPECT_EQ(result, hideText);
}

/**
 * @tc.name: HideOrShowTitleBarImmediately001
 * @tc.desc: Test HideOrShowTitleBarImmediately function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, HideOrShowTitleBarImmediately001, TestSize.Level1)
{
    TestParameters testParameters;
    InitializationParameters(testParameters);
    navBarpattern_->HideOrShowTitleBarImmediately(navBarNode_, true);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode_->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty();
    ASSERT_NE(titleBarLayoutProperty, nullptr);
    EXPECT_EQ(titleBarLayoutProperty->propVisibility_, VisibleType::GONE);
}

/**
 * @tc.name: HideOrShowToolBarImmediately001
 * @tc.desc: Test HideOrShowToolBarImmediately function.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, HideOrShowToolBarImmediately001, TestSize.Level1)
{
    TestParameters testParameters;
    InitializationParameters(testParameters);
    navBarpattern_->HideOrShowToolBarImmediately(navBarNode_, true);
    auto toolBarNode = AceType::DynamicCast<NavToolbarNode>(navBarNode_->GetToolBarNode());
    ASSERT_NE(toolBarNode, nullptr);
    auto toolBarLayoutProperty = toolBarNode->GetLayoutProperty();
    ASSERT_NE(toolBarLayoutProperty, nullptr);
    EXPECT_EQ(toolBarLayoutProperty->propVisibility_, VisibleType::GONE);
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventTest001
 * @tc.desc: Test the HandleLongPressEvent function with fontScale 1.75 and more than five toolbar nodes.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init relative params and set font scale to 1.75.
     */
    ToolBarTestNg::MockPipelineContextGetTheme();
    auto context = PipelineBase::GetCurrentContext();
    CHECK_NULL_VOID(context);
    context->fontScale_ = 1.75f;
    TestParameters testParameters;
    InitializationParameters(testParameters);

    /**
     * @tc.steps: step2. create toolBar and initialize children component. create more than five toolBar node.
     */
    auto containerNode = FrameNode::GetOrCreateFrameNode(
        "Container", 101, []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(containerNode, nullptr);
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(
        "Toolbar", 301, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    std::vector<NG::BarItem> toolBarItems;
    InitToolBarItemInfos(toolBarItems);
    EXPECT_EQ(toolBarItems.size(), 6);
    UpdateBarItemNodeWithItem(toolbarNode, toolBarItems);
    toolbarPattern->OnModifyDone();

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: dialog_ == nullptr
     */
    GestureEvent info;
    info.globalLocation_.deltaX_ = 0.0f;
    info.globalLocation_.deltaY_ = 0.0f;
    toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);

    /**
     * @tc.steps: step4. call HandleLongPressActionEnd.
     * @tc.expected: dialog_ == nullptr
     */
    toolbarPattern->HandleLongPressActionEnd();
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventTest002
 * @tc.desc: Test the HandleLongPressEvent function with fontScale 2.0 and more than five toolbar nodes.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init relative params and set font scale to 2.0.
     */
    ToolBarTestNg::MockPipelineContextGetTheme();
    auto context = PipelineBase::GetCurrentContext();
    CHECK_NULL_VOID(context);
    context->fontScale_ = 2.0f;
    TestParameters testParameters;
    InitializationParameters(testParameters);

    /**
     * @tc.steps: step2. create toolBar and initialize children component. create more than five toolBar node.
     */
    auto containerNode = FrameNode::GetOrCreateFrameNode(
        "Container", 101, []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(containerNode, nullptr);
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(
        "Toolbar", 301, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    std::vector<NG::BarItem> toolBarItems;
    InitToolBarItemInfos(toolBarItems);
    EXPECT_EQ(toolBarItems.size(), 6);
    UpdateBarItemNodeWithItem(toolbarNode, toolBarItems);
    toolbarPattern->OnModifyDone();

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: dialog_ == nullptr
     */
    GestureEvent info;
    info.globalLocation_.deltaX_ = 0.0f;
    info.globalLocation_.deltaY_ = 0.0f;
    toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);

    /**
     * @tc.steps: step4. call HandleLongPressActionEnd.
     * @tc.expected: dialog_ == nullptr
     */
    toolbarPattern->HandleLongPressActionEnd();
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventTest003
 * @tc.desc: Test the HandleLongPressEvent function with fontScale 3.2 and more than five toolbar nodes.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init relative params and set font scale to 3.2.
     */
    ToolBarTestNg::MockPipelineContextGetTheme();
    auto context = PipelineBase::GetCurrentContext();
    CHECK_NULL_VOID(context);
    context->fontScale_ = 3.2f;
    TestParameters testParameters;
    InitializationParameters(testParameters);

    /**
     * @tc.steps: step2. create toolBar and initialize children component. create more than five toolBar node.
     */
    auto containerNode = FrameNode::GetOrCreateFrameNode(
        "Container", 101, []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(containerNode, nullptr);
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(
        "Toolbar", 301, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    std::vector<NG::BarItem> toolBarItems;
    InitToolBarItemInfos(toolBarItems);
    EXPECT_EQ(toolBarItems.size(), 6);
    UpdateBarItemNodeWithItem(toolbarNode, toolBarItems);
    toolbarPattern->OnModifyDone();

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: dialog_ == nullptr
     */
    GestureEvent info;
    info.globalLocation_.deltaX_ = 0.0f;
    info.globalLocation_.deltaY_ = 0.0f;
    toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);

    /**
     * @tc.steps: step4. call HandleLongPressActionEnd.
     * @tc.expected: dialog_ == nullptr
     */
    toolbarPattern->HandleLongPressActionEnd();
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventTest004
 * @tc.desc: Test the HandleLongPressEvent function with fontScale 1.75 and single toolbar node.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init relative params and set font scale to 1.75.
     */
    ToolBarTestNg::MockPipelineContextGetTheme();
    auto context = PipelineBase::GetCurrentContext();
    CHECK_NULL_VOID(context);
    context->fontScale_ = 1.75f;
    TestParameters testParameters;
    InitializationParameters(testParameters);

    /**
     * @tc.steps: step2. create toolBar and initialize children component. create single toolBar node.
     */
    auto containerNode = FrameNode::GetOrCreateFrameNode(
        "Container", 101, []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(containerNode, nullptr);
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(
        "Toolbar", 301, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    std::vector<NG::BarItem> toolBarItems;
    bool isEnabled = true;
    std::function<void()> menuAction = [&isEnabled]() {
        isEnabled = !isEnabled;
    };
    BarItem toolBarItemOne = {
        .text = "toolBarItemOne",
        .icon = "file://data/data/com.example.test/res/example.svg",
        .isEnabled = isEnabled,
        .action = menuAction };
    toolBarItems.push_back(toolBarItemOne);
    EXPECT_EQ(toolBarItems.size(), 1);
    UpdateBarItemNodeWithItem(toolbarNode, toolBarItems);
    toolbarPattern->OnModifyDone();

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: dialog_ == nullptr
     */
    GestureEvent info;
    info.globalLocation_.deltaX_ = 0.0f;
    info.globalLocation_.deltaY_ = 0.0f;
    toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);

    /**
     * @tc.steps: step4. call HandleLongPressActionEnd.
     * @tc.expected: dialog_ == nullptr
     */
    toolbarPattern->HandleLongPressActionEnd();
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventTest005
 * @tc.desc: Test the HandleLongPressEvent function with fontScale 2.0 and single toolbar node.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init relative params and set font scale to 2.0.
     */
    ToolBarTestNg::MockPipelineContextGetTheme();
    auto context = PipelineBase::GetCurrentContext();
    CHECK_NULL_VOID(context);
    context->fontScale_ = 2.0f;
    TestParameters testParameters;
    InitializationParameters(testParameters);

    /**
     * @tc.steps: step2. create toolBar and initialize children component. create single toolBar node.
     */
    auto containerNode = FrameNode::GetOrCreateFrameNode(
        "Container", 101, []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(containerNode, nullptr);
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(
        "Toolbar", 301, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    std::vector<NG::BarItem> toolBarItems;
    bool isEnabled = true;
    std::function<void()> menuAction = [&isEnabled]() {
        isEnabled = !isEnabled;
    };
    BarItem toolBarItemOne = {
        .text = "toolBarItemOne",
        .icon = "file://data/data/com.example.test/res/example.svg",
        .isEnabled = isEnabled,
        .action = menuAction };
    toolBarItems.push_back(toolBarItemOne);
    EXPECT_EQ(toolBarItems.size(), 1);
    UpdateBarItemNodeWithItem(toolbarNode, toolBarItems);
    toolbarPattern->OnModifyDone();

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: dialog_ == nullptr
     */
    GestureEvent info;
    info.globalLocation_.deltaX_ = 0.0f;
    info.globalLocation_.deltaY_ = 0.0f;
    toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);

    /**
     * @tc.steps: step4. call HandleLongPressActionEnd.
     * @tc.expected: dialog_ == nullptr
     */
    toolbarPattern->HandleLongPressActionEnd();
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventTest006
 * @tc.desc: Test the HandleLongPressEvent function with fontScale 3.2 and single toolbar node.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init relative params and set font scale to 3.2.
     */
    ToolBarTestNg::MockPipelineContextGetTheme();
    auto context = PipelineBase::GetCurrentContext();
    CHECK_NULL_VOID(context);
    context->fontScale_ = 3.2f;
    TestParameters testParameters;
    InitializationParameters(testParameters);

    /**
     * @tc.steps: step2. create toolBar and initialize children component. create single toolBar node.
     */
    auto containerNode = FrameNode::GetOrCreateFrameNode(
        "Container", 101, []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(containerNode, nullptr);
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(
        "Toolbar", 301, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    std::vector<NG::BarItem> toolBarItems;
    bool isEnabled = true;
    std::function<void()> menuAction = [&isEnabled]() {
        isEnabled = !isEnabled;
    };
    BarItem toolBarItemOne = {
        .text = "toolBarItemOne",
        .icon = "file://data/data/com.example.test/res/example.svg",
        .isEnabled = isEnabled,
        .action = menuAction };
    toolBarItems.push_back(toolBarItemOne);
    EXPECT_EQ(toolBarItems.size(), 1);
    UpdateBarItemNodeWithItem(toolbarNode, toolBarItems);
    toolbarPattern->OnModifyDone();

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: dialog_ == nullptr
     */
    GestureEvent info;
    info.globalLocation_.deltaX_ = 0.0f;
    info.globalLocation_.deltaY_ = 0.0f;
    toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);

    /**
     * @tc.steps: step4. call HandleLongPressActionEnd.
     * @tc.expected: dialog_ == nullptr
     */
    toolbarPattern->HandleLongPressActionEnd();
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventTest007
 * @tc.desc: Test the HandleLongPressEvent function with toolbar options.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init relative params and set font scale to 1.75.
     */
    ToolBarTestNg::MockPipelineContextGetTheme();
    auto context = PipelineBase::GetCurrentContext();
    CHECK_NULL_VOID(context);
    context->fontScale_ = 1.75f;
    TestParameters testParameters;
    InitializationParameters(testParameters);

    /**
     * @tc.steps: step2. create toolBar and initialize children component. create more than five toolBar node.
     */
    auto containerNode = FrameNode::GetOrCreateFrameNode(
        "Container", 101, []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(containerNode, nullptr);
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(
        "Toolbar", 301, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    
    NavigationToolbarOptions opt;
    opt.bgOptions.color = std::make_optional(FRONT_COLOR);
    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    opt.bgOptions.blurStyleOption = blurStyleOption;
    opt.brOptions.textHideOptions = true;
    toolbarPattern->SetToolbarOptions(opt);
    toolbarPattern->OnModifyDone();
    EXPECT_EQ(
        toolbarPattern->options_.bgOptions.color, FRONT_COLOR);
    EXPECT_EQ(
        toolbarPattern->options_.bgOptions.blurStyleOption->blurStyle, BlurStyle::NO_MATERIAL);
    EXPECT_EQ(
        toolbarPattern->options_.brOptions.textHideOptions, true);

    std::vector<NG::BarItem> toolBarItems;
    InitToolBarItemInfos(toolBarItems);
    EXPECT_EQ(toolBarItems.size(), 6);
    UpdateBarItemNodeWithItem(toolbarNode, toolBarItems);
    toolbarPattern->OnModifyDone();

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: dialog_ == nullptr
     */
    GestureEvent info;
    info.globalLocation_.deltaX_ = 0.0f;
    info.globalLocation_.deltaY_ = 0.0f;
    toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);

    /**
     * @tc.steps: step4. call HandleLongPressActionEnd.
     * @tc.expected: dialog_ == nullptr
     */
    toolbarPattern->HandleLongPressActionEnd();
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);
}


/**
 * @tc.name: ToolBarPatternHandleLongPressEventTest008
 * @tc.desc: Test the HandleLongPressEvent function with toolbar options.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init relative params and set font scale to 1.75.
     */
    ToolBarTestNg::MockPipelineContextGetTheme();
    auto context = PipelineBase::GetCurrentContext();
    CHECK_NULL_VOID(context);
    context->fontScale_ = 3.5f;
    TestParameters testParameters;
    InitializationParameters(testParameters);

    /**
     * @tc.steps: step2. create toolBar and initialize children component. create more than five toolBar node.
     */
    auto containerNode = FrameNode::GetOrCreateFrameNode(
        "Container", 101, []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(containerNode, nullptr);
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(
        "Toolbar", 301, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    
    NavigationToolbarOptions opt;
    opt.bgOptions.color = std::make_optional(FRONT_COLOR);
    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    opt.bgOptions.blurStyleOption = blurStyleOption;
    opt.brOptions.textHideOptions = true;
    toolbarPattern->SetToolbarOptions(opt);
    toolbarPattern->OnModifyDone();
    EXPECT_EQ(
        toolbarPattern->options_.bgOptions.color, FRONT_COLOR);
    EXPECT_EQ(
        toolbarPattern->options_.bgOptions.blurStyleOption->blurStyle, BlurStyle::NO_MATERIAL);
    EXPECT_EQ(
        toolbarPattern->options_.brOptions.textHideOptions, true);

    std::vector<NG::BarItem> toolBarItems;
    InitToolBarItemInfos(toolBarItems);
    EXPECT_EQ(toolBarItems.size(), 6);
    UpdateBarItemNodeWithItem(toolbarNode, toolBarItems);
    toolbarPattern->OnModifyDone();

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: dialog_ == nullptr
     */
    GestureEvent info;
    info.globalLocation_.deltaX_ = 1.0f;
    info.globalLocation_.deltaY_ = 1.0f;
    toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);

    /**
     * @tc.steps: step4. call HandleLongPressActionEnd.
     * @tc.expected: dialog_ == nullptr
     */
    toolbarPattern->HandleLongPressActionEnd();
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);
}


/**
 * @tc.name: ToolBarPatternHandleLongPressEventTest009
 * @tc.desc: Test the HandleLongPressEvent function with toolbar options.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init relative params and set font scale to 1.75.
     */
    ToolBarTestNg::MockPipelineContextGetTheme();
    auto context = PipelineBase::GetCurrentContext();
    CHECK_NULL_VOID(context);
    context->fontScale_ = 0.75f;
    TestParameters testParameters;
    InitializationParameters(testParameters);

    /**
     * @tc.steps: step2. create toolBar and initialize children component. create more than five toolBar node.
     */
    auto containerNode = FrameNode::GetOrCreateFrameNode(
        "Container", 101, []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(containerNode, nullptr);
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(
        "Toolbar", 301, []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    
    NavigationToolbarOptions opt;
    opt.bgOptions.color = std::make_optional(FRONT_COLOR);
    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    opt.bgOptions.blurStyleOption = blurStyleOption;
    opt.brOptions.textHideOptions = true;
    toolbarPattern->SetToolbarOptions(opt);
    toolbarPattern->OnModifyDone();
    EXPECT_EQ(
        toolbarPattern->options_.bgOptions.color, FRONT_COLOR);
    EXPECT_EQ(
        toolbarPattern->options_.bgOptions.blurStyleOption->blurStyle, BlurStyle::NO_MATERIAL);
    EXPECT_EQ(
        toolbarPattern->options_.brOptions.textHideOptions, true);

    std::vector<NG::BarItem> toolBarItems;
    InitToolBarItemInfos(toolBarItems);
    EXPECT_EQ(toolBarItems.size(), 6);
    UpdateBarItemNodeWithItem(toolbarNode, toolBarItems);
    toolbarPattern->OnModifyDone();

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: dialog_ == nullptr
     */
    GestureEvent info;
    info.globalLocation_.deltaX_ = 1.0f;
    info.globalLocation_.deltaY_ = 1.0f;
    toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);

    /**
     * @tc.steps: step4. call HandleLongPressActionEnd.
     * @tc.expected: dialog_ == nullptr
     */
    toolbarPattern->HandleLongPressActionEnd();
    EXPECT_EQ(toolbarPattern->dialogNode_, nullptr);
}

/**
 * @tc.name: OnModifyDone001
 * @tc.desc: Branch: if (LessNotEqual(scale, GetDialogBigFontSizeScale())) = false
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, OnModifyDone001, TestSize.Level1)
{
    auto containerNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    auto pipelineContext = containerNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    pipelineContext->fontScale_ = AgingAdapationDialogUtil::GetDialogBigFontSizeScale() + 1.0f;
    auto accessibilityProperty = containerNode->GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);
    accessibilityProperty->SetAccessibilityLevel(AccessibilityProperty::Level::AUTO);

    toolbarPattern->OnModifyDone();
    EXPECT_EQ(accessibilityProperty->GetAccessibilityLevel(), AccessibilityProperty::Level::NO_STR);
}

/**
 * @tc.name: OnModifyDone002
 * @tc.desc: Branch: if (LessNotEqual(scale, GetDialogBigFontSizeScale())) = true
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, OnModifyDone002, TestSize.Level1)
{
    auto containerNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    auto pipelineContext = containerNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    pipelineContext->fontScale_ = AgingAdapationDialogUtil::GetDialogBigFontSizeScale() - 1.0f;
    auto accessibilityProperty = containerNode->GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);
    accessibilityProperty->SetAccessibilityLevel(AccessibilityProperty::Level::AUTO);

    toolbarPattern->OnModifyDone();
    EXPECT_NE(accessibilityProperty->GetAccessibilityLevel(), AccessibilityProperty::Level::NO_STR);
}

/**
 * @tc.name: InitDragEvent001
 * @tc.desc: Branch: if (toolBarPattern->dialogNode_ && index >= 0 && index < totalCount) = true
 *           Condition: toolBarPattern->dialogNode_ = true, index >= 0 = true, index < totalCount = true
 *           Branch: if (!toolBarPattern->moveIndex_.has_value()) = false
 *           Branch: if (toolBarPattern->moveIndex_ != index) = true
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, InitDragEvent001, TestSize.Level1)
{
    ToolBarTestNg::SetUpTestSuite();
    auto containerNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    // Make toolBarItemNode not NULL
    auto toolBarItem1Node = FrameNode::GetOrCreateFrameNode(V2::BAR_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ButtonPattern>(); });
    toolBarItem1Node->isActive_ = true;
    auto geometryNode = toolBarItem1Node->GetGeometryNode();
    geometryNode->SetFrameWidth(100);
    geometryNode->SetFrameHeight(50);
    containerNode->children_.emplace_front(toolBarItem1Node);
    // Make toolBarPattern->dialogNode_ true
    auto dialogNode = FrameNode::GetOrCreateFrameNode(V2::DIALOG_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    toolbarPattern->dialogNode_ = dialogNode;
    toolbarPattern->moveIndex_ = -1;
    auto renderContext = toolBarItem1Node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateBackgroundColor(Color::BLUE);
    buttonTheme_->clickedColor_ = Color::GREEN;

    auto gestureHub = containerNode->GetOrCreateGestureEventHub();
    toolbarPattern->InitDragEvent(gestureHub);
    ASSERT_NE(gestureHub->GetDragEventActuator(), nullptr);
    ASSERT_NE(gestureHub->GetDragEventActuator()->userCallback_, nullptr);
    auto actionUpdate = gestureHub->GetDragEventActuator()->userCallback_->GetActionUpdateEventFunc();
    ASSERT_NE(actionUpdate, nullptr);
    GestureEvent info;
    actionUpdate(info);
    EXPECT_EQ(toolbarPattern->moveIndex_, 0);
    EXPECT_EQ(renderContext->GetBackgroundColor(), Color::GREEN);
    ToolBarTestNg::TearDownTestSuite();
}

/**
 * @tc.name: InitDragEvent002
 * @tc.desc: Branch: if (toolBarPattern->dialogNode_ && index >= 0 && index < totalCount) = true
 *           Condition: toolBarPattern->dialogNode_ = true, index >= 0 = true, index < totalCount = true
 *           Branch: if (!toolBarPattern->moveIndex_.has_value()) = true
 *           Branch: if (toolBarPattern->moveIndex_ != index) = false
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, InitDragEvent002, TestSize.Level1)
{
    ToolBarTestNg::SetUpTestSuite();
    auto containerNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    // Make toolBarItemNode not NULL
    auto toolBarItem1Node = FrameNode::GetOrCreateFrameNode(V2::BAR_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ButtonPattern>(); });
    toolBarItem1Node->isActive_ = true;
    auto geometryNode = toolBarItem1Node->GetGeometryNode();
    geometryNode->SetFrameWidth(100);
    geometryNode->SetFrameHeight(50);
    containerNode->children_.emplace_front(toolBarItem1Node);
    // Make toolBarPattern->dialogNode_ true
    auto dialogNode = FrameNode::GetOrCreateFrameNode(V2::DIALOG_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    toolbarPattern->dialogNode_ = dialogNode;
    toolbarPattern->moveIndex_ = 0;
    auto renderContext = toolBarItem1Node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateBackgroundColor(Color::BLUE);
    buttonTheme_->clickedColor_ = Color::GREEN;

    auto gestureHub = containerNode->GetOrCreateGestureEventHub();
    toolbarPattern->InitDragEvent(gestureHub);
    ASSERT_NE(gestureHub->GetDragEventActuator(), nullptr);
    ASSERT_NE(gestureHub->GetDragEventActuator()->userCallback_, nullptr);
    auto actionUpdate = gestureHub->GetDragEventActuator()->userCallback_->GetActionUpdateEventFunc();
    ASSERT_NE(actionUpdate, nullptr);
    GestureEvent info;
    actionUpdate(info);
    EXPECT_EQ(toolbarPattern->moveIndex_, 0);
    EXPECT_EQ(renderContext->GetBackgroundColor(), Color::BLUE);
    ToolBarTestNg::TearDownTestSuite();
}

/**
 * @tc.name: InitDragEvent003
 * @tc.desc: Branch: if (toolBarPattern->dialogNode_ && index >= 0 && index < totalCount) = true
 *           Condition: toolBarPattern->dialogNode_ = false
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, InitDragEvent003, TestSize.Level1)
{
    ToolBarTestNg::SetUpTestSuite();
    auto containerNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    toolbarNode->SetToolbarContainerNode(containerNode);
    auto toolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toolbarPattern, nullptr);
    // Make toolBarItemNode not NULL
    auto toolBarItem1Node = FrameNode::GetOrCreateFrameNode(V2::BAR_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ButtonPattern>(); });
    toolBarItem1Node->isActive_ = true;
    auto geometryNode = toolBarItem1Node->GetGeometryNode();
    geometryNode->SetFrameWidth(100);
    geometryNode->SetFrameHeight(50);
    containerNode->children_.emplace_front(toolBarItem1Node);
    toolbarPattern->moveIndex_ = -1;

    auto gestureHub = containerNode->GetOrCreateGestureEventHub();
    toolbarPattern->InitDragEvent(gestureHub);
    ASSERT_NE(gestureHub->GetDragEventActuator(), nullptr);
    ASSERT_NE(gestureHub->GetDragEventActuator()->userCallback_, nullptr);
    auto actionUpdate = gestureHub->GetDragEventActuator()->userCallback_->GetActionUpdateEventFunc();
    ASSERT_NE(actionUpdate, nullptr);
    GestureEvent info;
    actionUpdate(info);
    EXPECT_EQ(toolbarPattern->moveIndex_, -1);
    ToolBarTestNg::TearDownTestSuite();
}

/**
 * @tc.name: SetToolbarMoreButtonOptionsTest001
 * @tc.desc: Branch: if (options_.bgOptions.blurStyleOption.has_value()) = true
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetToolbarMoreButtonOptionsTest001, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<NavToolbarPattern>());
    EXPECT_NE(frameNode, nullptr);
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    MoreButtonOptions opt;
    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    opt.bgOptions.blurStyleOption = blurStyleOption;
    navToolbarPattern->SetToolbarMoreButtonOptions(std::move(opt));
    EXPECT_EQ(
        navToolbarPattern->GetToolbarMoreButtonOptions().bgOptions.blurStyleOption->blurStyle, BlurStyle::NO_MATERIAL);
}

/**
 * @tc.name: SetToolbarMoreButtonOptionsTest002
 * @tc.desc: Branch: if (options_.bgOptions.effectOption.has_value()) = true
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetToolbarMoreButtonOptionsTest002, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<NavToolbarPattern>());
    EXPECT_NE(frameNode, nullptr);
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    EXPECT_NE(navToolbarPattern, nullptr);
    MoreButtonOptions opt;
    EffectOption effectOption;
    effectOption.adaptiveColor = AdaptiveColor::DEFAULT;
    opt.bgOptions.effectOption = effectOption;
    navToolbarPattern->SetToolbarMoreButtonOptions(std::move(opt));
    EXPECT_EQ(
        navToolbarPattern->GetToolbarMoreButtonOptions().bgOptions.effectOption->adaptiveColor, AdaptiveColor::DEFAULT);
}

/**
 * @tc.name: UpdateBackgroundStyleMultiThread
 * @tc.desc: test UpdateBackgroundStyleMultiThread.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, UpdateBackgroundStyleMultiThread, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Simulate non-UI thread environment and create a thread-safe select node.
     */
    MultiThreadBuildManager::SetIsThreadSafeNodeScope(true);
    bool isUIThread = MultiThreadBuildManager::isUIThread_;
    MultiThreadBuildManager::isUIThread_ = false;

    /**
     * @tc.steps: step2. Create frameNode.
     */
    auto frameNode = FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<NavToolbarPattern>());
    ASSERT_NE(frameNode, nullptr);
    frameNode->isThreadSafeNode_ = true;
    auto size = frameNode->afterAttachMainTreeTasks_.size();
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(navToolbarPattern, nullptr);

    /**
     * @tc.steps: step3. Call UpdateBackgroundStyle.
     * @tc.expected: afterAttachMainTreeTasks_.size()++.
     */
    navToolbarPattern->UpdateBackgroundStyle(); // call UpdateBackgroundStyleMultiThread
    EXPECT_EQ(frameNode->afterAttachMainTreeTasks_.size(), size + 1);

    /**
     * @tc.steps: step4. Restore environment.
     */
    MultiThreadBuildManager::isUIThread_ = isUIThread;
    MultiThreadBuildManager::SetIsThreadSafeNodeScope(false);
}

/**
 * @tc.name: NavToolbarOnThemeScopeUpdateHostNull001
 * @tc.desc: Test NavToolbarPattern::OnThemeScopeUpdate when host is not NavToolbarNode (early return)
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, NavToolbarOnThemeScopeUpdateHostNull001, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode("BackButton", ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavToolbarPattern>(); }());
    ASSERT_NE(frameNode, nullptr);
    auto navToolbarPattern = frameNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(navToolbarPattern, nullptr);

    auto result = navToolbarPattern->OnThemeScopeUpdate(0);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: NavToolbarOnThemeScopeUpdateNoChildren001
 * @tc.desc: Test NavToolbarPattern::OnThemeScopeUpdate when toolbar container has no children
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, NavToolbarOnThemeScopeUpdateNoChildren001, TestSize.Level1)
{
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    auto navToolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(navToolbarPattern, nullptr);

    auto container = FrameNode::CreateFrameNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    ASSERT_NE(container, nullptr);
    toolbarNode->SetToolbarContainerNode(container);

    auto result = navToolbarPattern->OnThemeScopeUpdate(0);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: NavToolbarOnThemeScopeUpdateWithChildren001
 * @tc.desc: Test NavToolbarPattern::OnThemeScopeUpdate with toolbar item children to verify paint color update
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, NavToolbarOnThemeScopeUpdateWithChildren001, TestSize.Level1)
{
    auto toolbarNode = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavToolbarPattern>(); });
    ASSERT_NE(toolbarNode, nullptr);
    auto navToolbarPattern = toolbarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(navToolbarPattern, nullptr);

    auto container = FrameNode::CreateFrameNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    ASSERT_NE(container, nullptr);
    auto buttonChild = FrameNode::CreateFrameNode(V2::TOOL_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    ASSERT_NE(buttonChild, nullptr);
    container->AddChild(buttonChild);
    toolbarNode->SetToolbarContainerNode(container);

    auto result = navToolbarPattern->OnThemeScopeUpdate(0);
    EXPECT_FALSE(result);
}

// ===================== Branch coverage tests for tool_bar_layout_algorithm.cpp =====================

/**
 * @tc.name: ToolBarPatternHandleLongPressEventBranch001
 * @tc.desc: Branch: FindChildByPosition(x, y) != nullptr in HandleLongPressEvent;
 *           Branch: DynamicCast<BarItemNode>(toolBarItem->GetFirstChild()) != nullptr in HandleLongPressEvent;
 *           Branch: if (barItemNode->IsMoreItemNode()) = true in ShowDialogWithNode;
 *           Branch: if (GreatOrEqualTargetAPIVersion(PlatformVersion::VERSION_TWELVE)) = true in ShowDialogWithNode;
 *           Branch: if (!Container::GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_NINETEEN)) = true in
 *           HandleLongPressEvent.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment with api version 12 and container api version below 19.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpToolBarBranchEnvironment(navigationTheme);
    int32_t backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps: step2. create toolbar with a hit-testable more barItem carrying a symbol icon child.
     */
    ToolBarBranchNodes nodes;
    CreateToolBarBranchNodes(nodes);
    ASSERT_NE(nodes.toolbarPattern, nullptr);
    nodes.barItemNode->SetIsMoreItemNode(true);
    auto symbolIconNode = FrameNode::GetOrCreateFrameNode(V2::SYMBOL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(symbolIconNode, nullptr);
    nodes.barItemNode->AddChild(symbolIconNode);

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: the barItem is found, moveIndex_ is recorded; dialog is not created because the mock
     *               theme manager does not provide AgingAdapationDialogTheme.
     */
    GestureEvent info;
    nodes.toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(nodes.toolbarPattern->moveIndex_, 0);
    EXPECT_EQ(nodes.toolbarPattern->dialogNode_, nullptr);

    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
    TearDownToolBarBranchEnvironment();
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventBranch002
 * @tc.desc: Branch: if (barItemNode->IsMoreItemNode()) = true and
 *           if (GreatOrEqualTargetAPIVersion(PlatformVersion::VERSION_TWELVE)) = false in ShowDialogWithNode.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventBranch002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment with api version below 12.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpToolBarBranchEnvironment(navigationTheme);
    int32_t backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));

    /**
     * @tc.steps: step2. create toolbar with a hit-testable more barItem.
     */
    ToolBarBranchNodes nodes;
    CreateToolBarBranchNodes(nodes);
    ASSERT_NE(nodes.toolbarPattern, nullptr);
    nodes.barItemNode->SetIsMoreItemNode(true);

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: the api-below-12 branch of ShowDialogWithNode is taken, no dialog is created.
     */
    GestureEvent info;
    nodes.toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(nodes.toolbarPattern->moveIndex_, 0);
    EXPECT_EQ(nodes.toolbarPattern->dialogNode_, nullptr);

    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
    TearDownToolBarBranchEnvironment();
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventBranch003
 * @tc.desc: Branch: if (textNode != nullptr) = true and if (!textValue.value().empty()) = true and
 *           if (imageNode != nullptr) = false in ShowDialogWithNode.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventBranch003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and create toolbar.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpToolBarBranchEnvironment(navigationTheme);
    ToolBarBranchNodes nodes;
    CreateToolBarBranchNodes(nodes);
    ASSERT_NE(nodes.toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. set a text node with non-empty content and no icon node on the barItem.
     */
    auto textNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateContent("toolBarItemText");
    nodes.barItemNode->SetTextNode(textNode);

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: the message comes from the text node and falls back to the default image source info.
     */
    GestureEvent info;
    nodes.toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(nodes.toolbarPattern->moveIndex_, 0);
    EXPECT_EQ(nodes.toolbarPattern->dialogNode_, nullptr);

    TearDownToolBarBranchEnvironment();
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventBranch004
 * @tc.desc: Branch: if (textNode != nullptr) = false and
 *           if (imageNode->GetTag() == V2::SYMBOL_ETS_TAG) = true in ShowDialogWithNode.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventBranch004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and create toolbar.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpToolBarBranchEnvironment(navigationTheme);
    ToolBarBranchNodes nodes;
    CreateToolBarBranchNodes(nodes);
    ASSERT_NE(nodes.toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. set a symbol icon node without text node on the barItem.
     */
    auto symbolIconNode = FrameNode::GetOrCreateFrameNode(V2::SYMBOL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(symbolIconNode, nullptr);
    nodes.barItemNode->SetIconNode(symbolIconNode);

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: the symbol branch of ShowDialogWithNode is taken, no dialog is created.
     */
    GestureEvent info;
    nodes.toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(nodes.toolbarPattern->moveIndex_, 0);
    EXPECT_EQ(nodes.toolbarPattern->dialogNode_, nullptr);

    TearDownToolBarBranchEnvironment();
}

/**
 * @tc.name: ToolBarPatternHandleLongPressEventBranch005
 * @tc.desc: Branch: if (!textValue.value().empty()) = false and
 *           if (imageNode->GetTag() == V2::SYMBOL_ETS_TAG) = false in ShowDialogWithNode.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, ToolBarPatternHandleLongPressEventBranch005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and create toolbar.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpToolBarBranchEnvironment(navigationTheme);
    ToolBarBranchNodes nodes;
    CreateToolBarBranchNodes(nodes);
    ASSERT_NE(nodes.toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. set an empty text node and an image icon node on the barItem.
     */
    auto textNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateContent("");
    nodes.barItemNode->SetTextNode(textNode);
    auto imageIconNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    ASSERT_NE(imageIconNode, nullptr);
    auto imageLayoutProperty = imageIconNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(imageLayoutProperty, nullptr);
    imageLayoutProperty->UpdateImageSourceInfo(ImageSourceInfo("toolBarItemIcon"));
    nodes.barItemNode->SetIconNode(imageIconNode);

    /**
     * @tc.steps: step3. call HandleLongPressEvent.
     * @tc.expected: the image branch of ShowDialogWithNode is taken, no dialog is created.
     */
    GestureEvent info;
    nodes.toolbarPattern->HandleLongPressEvent(info);
    EXPECT_EQ(nodes.toolbarPattern->moveIndex_, 0);
    EXPECT_EQ(nodes.toolbarPattern->dialogNode_, nullptr);

    TearDownToolBarBranchEnvironment();
}

/**
 * @tc.name: InitDragEventApiVersionNineteenBranch001
 * @tc.desc: Branch: if (!Container::GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_NINETEEN)) = false in
 *           InitDragEvent and UpdateBarItemBackgroundColor;
 *           Branch: if (toolBarPattern->moveIndex_ != index) = true in InitDragEvent.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, InitDragEventApiVersionNineteenBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment with container api version 19.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpToolBarBranchEnvironment(navigationTheme);
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_NINETEEN));
    ToolBarTestNg::buttonTheme_->clickedColor_ = Color::GREEN;

    /**
     * @tc.steps: step2. create toolbar with two hit-testable items and an open dialog.
     */
    ToolBarBranchNodes nodes;
    CreateToolBarBranchNodes(nodes);
    ASSERT_NE(nodes.toolbarPattern, nullptr);
    auto toolBarItem2Node = FrameNode::GetOrCreateFrameNode(V2::BAR_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ButtonPattern>(); });
    ASSERT_NE(toolBarItem2Node, nullptr);
    toolBarItem2Node->isActive_ = true;
    auto geometryNode2 = toolBarItem2Node->GetGeometryNode();
    geometryNode2->SetFrameWidth(TOOL_BAR_ITEM_WIDTH);
    geometryNode2->SetFrameHeight(TOOL_BAR_ITEM_HEIGHT);
    geometryNode2->SetFrameOffset(OffsetF(200.0f, 0.0f));
    nodes.containerNode->children_.emplace_back(toolBarItem2Node);
    auto barItem2Node = BarItemNode::GetOrCreateBarItemNode(V2::BAR_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    ASSERT_NE(barItem2Node, nullptr);
    toolBarItem2Node->AddChild(barItem2Node);
    auto dialogNode = FrameNode::GetOrCreateFrameNode(V2::DIALOG_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    ASSERT_NE(dialogNode, nullptr);
    nodes.toolbarPattern->dialogNode_ = dialogNode;
    nodes.toolbarPattern->moveIndex_ = 0;
    auto firstItemRenderContext = nodes.toolBarItemNode->GetRenderContext();
    ASSERT_NE(firstItemRenderContext, nullptr);
    firstItemRenderContext->UpdateBackgroundColor(Color::BLUE);

    /**
     * @tc.steps: step3. trigger the drag action update on the second item.
     */
    auto gestureHub = nodes.containerNode->GetOrCreateGestureEventHub();
    nodes.toolbarPattern->InitDragEvent(gestureHub);
    ASSERT_NE(gestureHub->GetDragEventActuator(), nullptr);
    ASSERT_NE(gestureHub->GetDragEventActuator()->userCallback_, nullptr);
    auto actionUpdate = gestureHub->GetDragEventActuator()->userCallback_->GetActionUpdateEventFunc();
    ASSERT_NE(actionUpdate, nullptr);
    GestureEvent info;
    info.globalLocation_.deltaX_ = 250.0f;
    info.globalLocation_.deltaY_ = 10.0f;
    actionUpdate(info);

    /**
     * @tc.steps: step4. check results.
     * @tc.expected: with api version 19, the clicked color is not applied; the dialog is closed by
     *               HandleLongPressActionEnd and the first item background is reset to transparent.
     */
    EXPECT_EQ(nodes.toolbarPattern->dialogNode_, nullptr);
    EXPECT_EQ(nodes.toolbarPattern->moveIndex_, 1);
    EXPECT_EQ(firstItemRenderContext->GetBackgroundColor(), Color::TRANSPARENT);
    EXPECT_NE(firstItemRenderContext->GetBackgroundColor(), ToolBarTestNg::buttonTheme_->clickedColor_);

    TearDownToolBarBranchEnvironment();
}

/**
 * @tc.name: SetBackgroundEffectBranch001
 * @tc.desc: Branch: if (effectOption.policy == BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE) = true and
 *           if (renderContext->GetBackBlurStyle().has_value()) = true in SetBackgroundEffect.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetBackgroundEffectBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and create toolbar.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpToolBarBranchEnvironment(navigationTheme);
    ToolBarBranchNodes nodes;
    CreateToolBarBranchNodes(nodes);
    ASSERT_NE(nodes.toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. set toolbar options with blur style and background effect options.
     */
    NavigationToolbarOptions opt;
    opt.bgOptions.color = FRONT_COLOR;
    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    opt.bgOptions.blurStyleOption = blurStyleOption;
    EffectOption effectOption;
    effectOption.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    effectOption.color = Color::RED;
    opt.bgOptions.effectOption = effectOption;
    nodes.toolbarPattern->SetToolbarOptions(opt);

    /**
     * @tc.steps: step3. check the render context.
     * @tc.expected: the blur style set by SetBackgroundBlurStyle is reset by SetBackgroundEffect and the
     *               background effect option is stored.
     */
    auto renderContext = nodes.toolbarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_EQ(renderContext->GetBackBlurStyle().has_value(), false);
    auto backgroundEffect = renderContext->GetBackgroundEffect();
    ASSERT_EQ(backgroundEffect.has_value(), true);
    EXPECT_EQ(backgroundEffect.value().policy, BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE);
    EXPECT_EQ(backgroundEffect.value().color, Color::RED);

    TearDownToolBarBranchEnvironment();
}

/**
 * @tc.name: SetBackgroundEffectBranch002
 * @tc.desc: Branch: if (effectOption.policy == BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE) = false and
 *           if (renderContext->GetBackBlurStyle().has_value()) = false in SetBackgroundEffect.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetBackgroundEffectBranch002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and create toolbar.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpToolBarBranchEnvironment(navigationTheme);
    ToolBarBranchNodes nodes;
    CreateToolBarBranchNodes(nodes);
    ASSERT_NE(nodes.toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. set toolbar options with background effect only (default policy is ALWAYS_ACTIVE).
     */
    NavigationToolbarOptions opt;
    opt.bgOptions.color = FRONT_COLOR;
    EffectOption effectOption;
    effectOption.policy = BlurStyleActivePolicy::ALWAYS_ACTIVE;
    effectOption.saturation = 0.5f;
    opt.bgOptions.effectOption = effectOption;
    nodes.toolbarPattern->SetToolbarOptions(opt);

    /**
     * @tc.steps: step3. check the render context.
     * @tc.expected: the background effect option is stored and no blur style is set.
     */
    auto renderContext = nodes.toolbarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_EQ(renderContext->GetBackBlurStyle().has_value(), false);
    auto backgroundEffect = renderContext->GetBackgroundEffect();
    ASSERT_EQ(backgroundEffect.has_value(), true);
    EXPECT_EQ(backgroundEffect.value().policy, BlurStyleActivePolicy::ALWAYS_ACTIVE);
    EXPECT_EQ(backgroundEffect.value().saturation, 0.5f);

    TearDownToolBarBranchEnvironment();
}

/**
 * @tc.name: SetBackgroundEffectBranch003
 * @tc.desc: Branch: if (renderContext->GetBackBlurRadius().has_value()) = true in SetBackgroundEffect.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, SetBackgroundEffectBranch003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and create toolbar.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpToolBarBranchEnvironment(navigationTheme);
    ToolBarBranchNodes nodes;
    CreateToolBarBranchNodes(nodes);
    ASSERT_NE(nodes.toolbarPattern, nullptr);

    /**
     * @tc.steps: step2. preset the back blur radius on the render context and set toolbar options.
     */
    auto renderContext = nodes.toolbarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->GetOrCreateBackground()->propBlurRadius = Dimension(1.0);
    ASSERT_EQ(renderContext->GetBackBlurRadius().has_value(), true);
    NavigationToolbarOptions opt;
    opt.bgOptions.color = FRONT_COLOR;
    EffectOption effectOption;
    effectOption.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    opt.bgOptions.effectOption = effectOption;
    nodes.toolbarPattern->SetToolbarOptions(opt);

    /**
     * @tc.steps: step3. check the render context.
     * @tc.expected: the background effect option is stored; the mock render context does not implement
     *               UpdateBackBlurRadius so the preset radius is kept.
     */
    auto backgroundEffect = renderContext->GetBackgroundEffect();
    ASSERT_EQ(backgroundEffect.has_value(), true);
    EXPECT_EQ(backgroundEffect.value().policy, BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE);
    EXPECT_EQ(renderContext->GetBackBlurRadius().has_value(), true);

    TearDownToolBarBranchEnvironment();
}

/**
 * @tc.name: NavToolbarOnColorConfigurationUpdateBranch001
 * @tc.desc: Branch: if (options_.bgOptions.color.has_value()) = true in UpdateBackgroundStyle triggered
 *           through OnColorConfigurationUpdate.
 * @tc.type: FUNC
 */
HWTEST_F(ToolBarTestNg, NavToolbarOnColorConfigurationUpdateBranch001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set up environment and create toolbar.
     */
    RefPtr<NavigationBarTheme> navigationTheme;
    SetUpToolBarBranchEnvironment(navigationTheme);
    ToolBarBranchNodes nodes;
    CreateToolBarBranchNodes(nodes);
    ASSERT_NE(nodes.toolbarPattern, nullptr);
    auto renderContext = nodes.toolbarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set toolbar options with background color.
     */
    NavigationToolbarOptions opt;
    opt.bgOptions.color = FRONT_COLOR;
    nodes.toolbarPattern->SetToolbarOptions(opt);
    EXPECT_EQ(renderContext->GetBackgroundColor(), FRONT_COLOR);

    /**
     * @tc.steps: step3. change the color option and call OnColorConfigurationUpdate.
     * @tc.expected: the new background color is applied to the render context.
     */
    nodes.toolbarPattern->options_.bgOptions.color = Color::GREEN;
    nodes.toolbarPattern->OnColorConfigurationUpdate();
    EXPECT_EQ(renderContext->GetBackgroundColor(), Color::GREEN);

    TearDownToolBarBranchEnvironment();
}
} // namespace OHOS::Ace::NG
