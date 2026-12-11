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

#include <optional>

#include "gtest/gtest.h"
#include "mock_navigation_route.h"
#include "mock_navigation_stack.h"

#define protected public
#define private public
#include "core/components/button/button_theme.h"
#include "core/components_ng/manager/force_split/force_split_manager.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/navigation/nav_bar_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_model_ng.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_title_util.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navigation/tool_bar_node.h"
#include "core/components_ng/pattern/navigation/tool_bar_pattern.h"
#include "core/components_ng/pattern/overlay/overlay_container_pattern.h"
#include "core/components_ng/pattern/scroll/scroll_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/components_ng/pattern/text/text_layout_property.h"

#include "core/components_ng/manager/navigation/navigation_manager.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
constexpr char BUNDLE_NAME[] = "com.example.app";
constexpr char MODULE_NAME[] = "entry";
const CalcDimension DEFAULT_PADDING = 24.0_vp;
}

class NavigationModelTestTwoNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void MockPipelineContextGetTheme();
};

void NavigationModelTestTwoNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
}

void NavigationModelTestTwoNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void NavigationModelTestTwoNg::MockPipelineContextGetTheme()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
}

/**
 * @tc.name: Create001
 * @tc.desc: Branch: if (!useHomeDest.has_value()) { => true
 *                   if (!useHomeDest.value() && !CreateNavBarNodeIfNeeded(navigationGroupNode)) { => false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, Create001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create(true);
    navigationModel.SetNavigationStack();

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navNode->GetNavBarNode());
    EXPECT_EQ(navBarNode, nullptr);
    auto useHomeDest = navNode->GetUseHomeDestination();
    ASSERT_TRUE(useHomeDest.has_value());
    EXPECT_TRUE(useHomeDest.value());
}

/**
 * @tc.name: Create002
 * @tc.desc: Branch: if (!useHomeDest.has_value()) { => true
 *                   if (!useHomeDest.value() && !CreateNavBarNodeIfNeeded(navigationGroupNode)) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, Create002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create(false);
    navigationModel.SetNavigationStack();

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navNode->GetNavBarNode());
    EXPECT_NE(navBarNode, nullptr);
    auto useHomeDest = navNode->GetUseHomeDestination();
    ASSERT_TRUE(useHomeDest.has_value());
    EXPECT_FALSE(useHomeDest.value());
}

/**
 * @tc.name: CreateBackButtonNode001
 * @tc.desc: Test CreateBackButtonNode function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, CreateBackButtonNode001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    RefPtr<FrameNode> backButtonNode;
    bool result = NavigationModelNG::CreateBackButtonNode(backButtonNode);
    EXPECT_TRUE(result);
    ASSERT_NE(backButtonNode, nullptr);

    auto buttonPattern = backButtonNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    EXPECT_EQ(buttonPattern->buttonType_, ComponentButtonType::NAVIGATION);

    auto focusHub = backButtonNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    EXPECT_EQ(focusHub->GetFocusDependence(), FocusDependence::SELF);
}

/**
 * @tc.name: UpdateBackButtonProperty001
 * @tc.desc: Test UpdateBackButtonProperty function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, UpdateBackButtonProperty001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    auto buttonPattern = AceType::MakeRefPtr<ButtonPattern>();
    auto backButtonNode = FrameNode::CreateFrameNode(
        V2::BACK_BUTTON_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), buttonPattern);

    bool result = NavigationModelNG::UpdateBackButtonProperty(backButtonNode);
    EXPECT_TRUE(result);

    auto buttonLayoutProperty = backButtonNode->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(buttonLayoutProperty, nullptr);
    EXPECT_EQ(buttonLayoutProperty->GetType().value_or(ButtonType::ICON), ButtonType::NORMAL);
}

/**
 * @tc.name: SetSubtitle001
 * @tc.desc: Test SetSubtitle function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetSubtitle001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);

    std::string subtitle = "test subtitle";
    navigationModel.SetSubtitle(subtitle);

    auto subTitle = AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle());
    ASSERT_NE(subTitle, nullptr);
    auto textLayoutProperty = subTitle->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    EXPECT_EQ(textLayoutProperty->GetContent(), UtfUtils::Str8DebugToStr16(subtitle));
}

/**
 * @tc.name: SetSubtitle002
 * @tc.desc: Test SetSubtitle with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetSubtitle002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);

    std::string subtitle = "test subtitle";
    NavigationModelNG::SetSubtitle(&(*frameNode), subtitle);

    auto subTitle = AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle());
    ASSERT_NE(subTitle, nullptr);
    auto textLayoutProperty = subTitle->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    EXPECT_EQ(textLayoutProperty->GetContent(), UtfUtils::Str8DebugToStr16(subtitle));
}

/**
 * @tc.name: SetEnableModeChangeAnimation001
 * @tc.desc: Test SetEnableModeChangeAnimation function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetEnableModeChangeAnimation001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationLayoutProperty = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);

    bool isEnable = true;
    navigationModel.SetEnableModeChangeAnimation(isEnable);

    EXPECT_EQ(navigationLayoutProperty->GetEnableModeChangeAnimation().value_or(false), isEnable);
}

/**
 * @tc.name: SetEnableModeChangeAnimation002
 * @tc.desc: Test SetEnableModeChangeAnimation with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetEnableModeChangeAnimation002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationLayoutProperty = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);

    bool isEnable = false;
    NavigationModelNG::SetEnableModeChangeAnimation(&(*frameNode), isEnable);

    EXPECT_EQ(navigationLayoutProperty->GetEnableModeChangeAnimation().value_or(true), isEnable);
}

/**
 * @tc.name: SetSplitPlaceholder001
 * @tc.desc: Test SetSplitPlaceholder with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetSplitPlaceholder001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);

    auto ph1 = FrameNode::CreateFrameNode(
        "splitPlaceholder", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigationModel.SetSplitPlaceholder(&(*frameNode), &(*ph1));

    auto phContentNode = navigationGroupNode->GetPlaceholderContentNode();
    EXPECT_NE(phContentNode, nullptr);
    EXPECT_EQ(navigationGroupNode->splitPlaceholder_, ph1);

    auto ph2 = FrameNode::CreateFrameNode(
        "splitPlaceholder", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigationModel.SetSplitPlaceholder(&(*frameNode), &(*ph2));

    EXPECT_EQ(navigationGroupNode->GetPlaceholderContentNode(), phContentNode);
    EXPECT_EQ(navigationGroupNode->splitPlaceholder_, ph2);
}

/**
 * @tc.name: ResetSplitPlaceholder001
 * @tc.desc: Test ResetSplitPlaceholder function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, ResetSplitPlaceholder001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);

    auto splitPlaceholder = FrameNode::CreateFrameNode(
        "splitPlaceholder", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigationModel.SetSplitPlaceholder(splitPlaceholder);
    EXPECT_EQ(navigationGroupNode->splitPlaceholder_, splitPlaceholder);

    navigationModel.ResetSplitPlaceholder();
    EXPECT_EQ(navigationGroupNode->splitPlaceholder_, nullptr);
}

/**
 * @tc.name: ResetSplitPlaceholder002
 * @tc.desc: Test ResetSplitPlaceholder with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, ResetSplitPlaceholder002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);

    auto splitPlaceholder = FrameNode::CreateFrameNode(
        "splitPlaceholder", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigationModel.SetSplitPlaceholder(splitPlaceholder);
    EXPECT_EQ(navigationGroupNode->splitPlaceholder_, splitPlaceholder);

    NavigationModelNG::ResetSplitPlaceholder(&(*frameNode));
    EXPECT_EQ(navigationGroupNode->splitPlaceholder_, nullptr);
}

/**
 * @tc.name: SetHideTitleBar001
 * @tc.desc: Test SetHideTitleBar function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetHideTitleBar001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarLayoutProperty = navBarNode->GetLayoutProperty<NavBarLayoutProperty>();
    ASSERT_NE(navBarLayoutProperty, nullptr);

    bool hideTitleBar = true;
    bool animated = false;
    navigationModel.SetHideTitleBar(hideTitleBar, animated);

    EXPECT_EQ(navBarLayoutProperty->GetHideTitleBar().value_or(false), hideTitleBar);
    EXPECT_EQ(navBarLayoutProperty->GetIsAnimatedTitleBar().value_or(true), animated);
}

/**
 * @tc.name: SetHideTitleBar002
 * @tc.desc: Test SetHideTitleBar with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetHideTitleBar002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarLayoutProperty = navBarNode->GetLayoutProperty<NavBarLayoutProperty>();
    ASSERT_NE(navBarLayoutProperty, nullptr);

    bool hideTitleBar = false;
    bool animated = true;
    NavigationModelNG::SetHideTitleBar(&(*frameNode), hideTitleBar, animated);

    EXPECT_EQ(navBarLayoutProperty->GetHideTitleBar().value_or(true), hideTitleBar);
    EXPECT_EQ(navBarLayoutProperty->GetIsAnimatedTitleBar().value_or(false), animated);
}

/**
 * @tc.name: SetEnableToolBarAdaptation001
 * @tc.desc: Test SetEnableToolBarAdaptation function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetEnableToolBarAdaptation001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationLayoutProperty = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);

    bool enable = true;
    navigationModel.SetEnableToolBarAdaptation(enable);

    EXPECT_EQ(navigationLayoutProperty->GetEnableToolBarAdaptation().value_or(false), enable);
}

/**
 * @tc.name: SetEnableToolBarAdaptation002
 * @tc.desc: Test SetEnableToolBarAdaptation with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetEnableToolBarAdaptation002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationLayoutProperty = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);

    bool enable = false;
    NavigationModelNG::SetEnableToolBarAdaptation(&(*frameNode), enable);

    EXPECT_EQ(navigationLayoutProperty->GetEnableToolBarAdaptation().value_or(true), enable);
}

/**
 * @tc.name: SetMenuItemSymbol001
 * @tc.desc: Test SetMenuItemSymbol function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetMenuItemSymbol001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarPattern = navBarNode->GetPattern<NavBarPattern>();
    ASSERT_NE(navBarPattern, nullptr);

    std::vector<NG::BarItem> menuItems;
    BarItem barItem01;
    barItem01.activeIcon = "ActiveAdd";
    barItem01.icon = "Add";
    barItem01.status = NG::NavToolbarItemStatus::ACTIVE;
    menuItems.push_back(barItem01);
    navBarPattern->SetTitleBarMenuItems(menuItems);
    int32_t addSymbol = 0;
    auto symbolFunc = [&addSymbol](WeakPtr<NG::FrameNode> symbol) {
        addSymbol++;
    };

    NavigationModelNG::SetMenuItemSymbol(&(*navigationGroupNode), std::move(symbolFunc), 0);
    std::vector<NG::BarItem> titleBarMenuItems = navBarPattern->GetTitleBarMenuItems();
    ASSERT_EQ(titleBarMenuItems.size(), 1);
    ASSERT_NE(titleBarMenuItems.at(0).iconSymbol, std::nullopt);
    titleBarMenuItems.at(0).iconSymbol.value()(nullptr);
    EXPECT_EQ(addSymbol, 1);
}

/**
 * @tc.name: SetMenuItemSymbol002
 * @tc.desc: Test SetMenuItemSymbol function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetMenuItemSymbol002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarPattern = navBarNode->GetPattern<NavBarPattern>();
    ASSERT_NE(navBarPattern, nullptr);

    std::vector<NG::BarItem> menuItems;
    BarItem barItem01;
    barItem01.activeIcon = "ActiveAdd";
    barItem01.icon = "Add";
    barItem01.status = NG::NavToolbarItemStatus::ACTIVE;
    menuItems.push_back(barItem01);
    navBarPattern->SetTitleBarMenuItems(menuItems);
    int32_t addSymbol = 0;
    auto symbolFunc = [&addSymbol](WeakPtr<NG::FrameNode> symbol) {
        addSymbol++;
    };

    NavigationModelNG::SetMenuItemSymbol(&(*navigationGroupNode), std::move(symbolFunc), 1);
    std::vector<NG::BarItem> titleBarMenuItems = navBarPattern->GetTitleBarMenuItems();
    ASSERT_EQ(titleBarMenuItems.size(), 1);
    EXPECT_EQ(titleBarMenuItems.at(0).iconSymbol, std::nullopt);
    EXPECT_EQ(addSymbol, 0);
}

/**
 * @tc.name: SetMenuItemAction001
 * @tc.desc: Test SetMenuItemAction function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetMenuItemAction001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarPattern = navBarNode->GetPattern<NavBarPattern>();
    ASSERT_NE(navBarPattern, nullptr);

    std::vector<NG::BarItem> menuItems;
    BarItem barItem01;
    barItem01.activeIcon = "ActiveAdd";
    barItem01.icon = "Add";
    barItem01.status = NG::NavToolbarItemStatus::ACTIVE;
    menuItems.push_back(barItem01);
    navBarPattern->SetTitleBarMenuItems(menuItems);
    int32_t callCount = 0;
    auto actionFunc = [&callCount]() {
        callCount++;
    };

    NavigationModelNG::SetMenuItemAction(&(*navigationGroupNode), std::move(actionFunc), 0);
    std::vector<NG::BarItem> titleBarMenuItems = navBarPattern->GetTitleBarMenuItems();
    ASSERT_EQ(titleBarMenuItems.size(), 1);
    ASSERT_FALSE(!titleBarMenuItems.at(0).action);
    titleBarMenuItems.at(0).action();
    EXPECT_EQ(callCount, 1);
}

/**
 * @tc.name: SetMenuItemAction002
 * @tc.desc: Test SetMenuItemAction function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetMenuItemAction002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarPattern = navBarNode->GetPattern<NavBarPattern>();
    ASSERT_NE(navBarPattern, nullptr);

    std::vector<NG::BarItem> menuItems;
    BarItem barItem01;
    barItem01.activeIcon = "ActiveAdd";
    barItem01.icon = "Add";
    barItem01.status = NG::NavToolbarItemStatus::ACTIVE;
    menuItems.push_back(barItem01);
    navBarPattern->SetTitleBarMenuItems(menuItems);
    int32_t callCount = 0;
    auto actionFunc = [&callCount]() {
        callCount++;
    };

    NavigationModelNG::SetMenuItemAction(&(*navigationGroupNode), std::move(actionFunc), 1);
    std::vector<NG::BarItem> titleBarMenuItems = navBarPattern->GetTitleBarMenuItems();
    ASSERT_EQ(titleBarMenuItems.size(), 1);
    EXPECT_TRUE(!titleBarMenuItems.at(0).action);
    EXPECT_EQ(callCount, 0);
}

/**
 * @tc.name: SetHideBackButton001
 * @tc.desc: Test SetHideBackButton function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetHideBackButton001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarLayoutProperty = navBarNode->GetLayoutProperty<NavBarLayoutProperty>();
    ASSERT_NE(navBarLayoutProperty, nullptr);

    bool hideBackButton = true;
    navigationModel.SetHideBackButton(hideBackButton);

    EXPECT_EQ(navBarLayoutProperty->GetHideBackButton().value_or(false), hideBackButton);
}

/**
 * @tc.name: SetHideBackButton002
 * @tc.desc: Test SetHideBackButton with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetHideBackButton002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarLayoutProperty = navBarNode->GetLayoutProperty<NavBarLayoutProperty>();
    ASSERT_NE(navBarLayoutProperty, nullptr);

    bool hideBackButton = false;
    NavigationModelNG::SetHideBackButton(&(*frameNode), hideBackButton);

    EXPECT_EQ(navBarLayoutProperty->GetHideBackButton().value_or(true), hideBackButton);
}

/**
 * @tc.name: SetHideToolBar001
 * @tc.desc: Test SetHideToolBar function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetHideToolBar001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarLayoutProperty = navBarNode->GetLayoutProperty<NavBarLayoutProperty>();
    ASSERT_NE(navBarLayoutProperty, nullptr);

    bool hideToolBar = true;
    bool animated = false;
    navigationModel.SetHideToolBar(hideToolBar, animated);

    EXPECT_EQ(navBarLayoutProperty->GetHideToolBar().value_or(false), hideToolBar);
    EXPECT_EQ(navBarLayoutProperty->GetIsAnimatedToolBar().value_or(true), animated);
}

/**
 * @tc.name: SetHideToolBar002
 * @tc.desc: Test SetHideToolBar with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetHideToolBar002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarLayoutProperty = navBarNode->GetLayoutProperty<NavBarLayoutProperty>();
    ASSERT_NE(navBarLayoutProperty, nullptr);

    bool hideToolBar = false;
    bool animated = true;
    NavigationModelNG::SetHideToolBar(&(*frameNode), hideToolBar, animated);

    EXPECT_EQ(navBarLayoutProperty->GetHideToolBar().value_or(true), hideToolBar);
    EXPECT_EQ(navBarLayoutProperty->GetIsAnimatedToolBar().value_or(false), animated);
}

/**
 * @tc.name: SetCustomToolBar001
 * @tc.desc: Test SetCustomToolBar function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetCustomToolBar001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto toolbarNode = navBarNode->GetToolBarNode();
    ASSERT_NE(toolbarNode, nullptr);

    auto customNode = FrameNode::CreateFrameNode(
        "customToolBar", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigationModel.SetCustomToolBar(customNode);
    auto childrenNode = toolbarNode->GetChildren();
    ASSERT_FALSE(childrenNode.empty());
    EXPECT_EQ(childrenNode.front(), customNode);
}

/**
 * @tc.name: SetHideItemText001
 * @tc.desc: Test SetHideItemText function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetHideItemText001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto toolBarNode = AceType::DynamicCast<NavToolbarNode>(navBarNode->GetToolBarNode());
    ASSERT_NE(toolBarNode, nullptr);

    bool isHideItemText = true;
    navigationModel.SetHideItemText(isHideItemText);
    EXPECT_EQ(toolBarNode->IsHideItemText(), isHideItemText);
}

/**
 * @tc.name: SetToolbarMorebuttonOptions001
 * @tc.desc: Test SetToolbarMorebuttonOptions function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetToolbarMorebuttonOptions001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto toolBarNode = AceType::DynamicCast<NavToolbarNode>(navBarNode->GetToolBarNode());
    ASSERT_NE(toolBarNode, nullptr);
    auto toobarPattern = toolBarNode->GetPattern<NavToolbarPattern>();
    ASSERT_NE(toobarPattern, nullptr);

    MoreButtonOptions opt;
    opt.bgOptions.color = Color::RED;
    navigationModel.SetToolbarMorebuttonOptions(std::move(opt));
    auto curOpt = toobarPattern->GetToolbarMoreButtonOptions();
    ASSERT_TRUE(curOpt.bgOptions.color.has_value());
    EXPECT_EQ(curOpt.bgOptions.color.value(), Color::RED);
}

/**
 * @tc.name: SetCustomMenu001
 * @tc.desc: Test SetCustomMenu function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetCustomMenu001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);

    auto customNode1 = FrameNode::CreateFrameNode(
        "customMenu", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigationModel.SetCustomMenu(customNode1);
    EXPECT_EQ(navBarNode->GetMenuNodeOperation().value_or(ChildNodeOperation::NONE), ChildNodeOperation::ADD);

    navigationModel.SetCustomMenu(customNode1);
    EXPECT_EQ(navBarNode->GetMenuNodeOperation().value_or(ChildNodeOperation::ADD), ChildNodeOperation::NONE);

    auto customNode2 = FrameNode::CreateFrameNode(
        "customMenu", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigationModel.SetCustomMenu(customNode2);
    EXPECT_EQ(navBarNode->GetMenuNodeOperation().value_or(ChildNodeOperation::NONE), ChildNodeOperation::REPLACE);
}

/**
 * @tc.name: SetNavBarPosition001
 * @tc.desc: Test SetNavBarPosition function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetNavBarPosition001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationLayoutProperty = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);

    NavBarPosition mode = NavBarPosition::START;
    navigationModel.SetNavBarPosition(mode);

    EXPECT_EQ(navigationLayoutProperty->GetNavBarPosition().value_or(NavBarPosition::START), mode);
}

/**
 * @tc.name: SetNavBarPosition002
 * @tc.desc: Test SetNavBarPosition with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetNavBarPosition002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationLayoutProperty = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);

    NavBarPosition mode = NavBarPosition::END;
    NavigationModelNG::SetNavBarPosition(&(*frameNode), mode);

    EXPECT_EQ(navigationLayoutProperty->GetNavBarPosition().value_or(NavBarPosition::START), mode);
}

/**
 * @tc.name: SetNavigationMode001
 * @tc.desc: Test SetNavigationMode function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetNavigationMode001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    auto navigationLayoutProperty = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);

    NavigationMode mode = NavigationMode::SPLIT;
    navigationModel.SetNavigationMode(mode);

    EXPECT_EQ(navigationLayoutProperty->GetNavigationMode().value_or(NavigationMode::AUTO), mode);
}

/**
 * @tc.name: SetIsCustomAnimation001
 * @tc.desc: Test SetIsCustomAnimation function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetIsCustomAnimation001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto pattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(pattern, nullptr);

    bool isCustom = true;
    navigationModel.SetIsCustomAnimation(isCustom);

    EXPECT_EQ(pattern->isCustomAnimation_, isCustom);
}

/**
 * @tc.name: SetIsCustomAnimation002
 * @tc.desc: Test SetIsCustomAnimation with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetIsCustomAnimation002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto pattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(pattern, nullptr);

    bool isCustom = false;
    NavigationModelNG::SetIsCustomAnimation(&(*frameNode), isCustom);

    EXPECT_EQ(pattern->isCustomAnimation_, isCustom);
}

/**
 * @tc.name: SetRecoverable001
 * @tc.desc: Test SetRecoverable function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetRecoverable001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);

    bool recoverable = true;
    navigationModel.SetRecoverable(recoverable, std::nullopt);

    EXPECT_EQ(navigationGroupNode->recoverable_, recoverable);
}

/**
 * @tc.name: SetRecoverable002
 * @tc.desc: Test SetRecoverable with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetRecoverable002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);

    bool recoverable = false;
    NavigationModelNG::SetRecoverable(&(*frameNode), recoverable);

    EXPECT_EQ(navigationGroupNode->recoverable_, recoverable);
}

/**
 * @tc.name: SetEnableDragBar001
 * @tc.desc: Test SetEnableDragBar function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetEnableDragBar001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto pattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(pattern, nullptr);

    auto backupType = SystemProperties::GetDeviceType();
    SystemProperties::SetDeviceType(DeviceType::TWO_IN_ONE);
    navigationModel.SetEnableDragBar(true);
    EXPECT_FALSE(pattern->GetEnableDragBar());

    SystemProperties::SetDeviceType(DeviceType::PHONE);
    navigationModel.SetEnableDragBar(true);
    EXPECT_TRUE(pattern->GetEnableDragBar());

    SystemProperties::SetDeviceType(backupType);
}

/**
 * @tc.name: SetEnableDragBar002
 * @tc.desc: Test SetEnableDragBar with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetEnableDragBar002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto pattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(pattern, nullptr);

    auto backupType = SystemProperties::GetDeviceType();
    SystemProperties::SetDeviceType(DeviceType::TWO_IN_ONE);
    NavigationModelNG::SetEnableDragBar(&(*frameNode), true);
    EXPECT_FALSE(pattern->GetEnableDragBar());

    SystemProperties::SetDeviceType(DeviceType::PHONE);
    NavigationModelNG::SetEnableDragBar(&(*frameNode), true);
    EXPECT_TRUE(pattern->GetEnableDragBar());

    SystemProperties::SetDeviceType(backupType);
}

/**
 * @tc.name: CreateForceSplitPlaceHolderIfNeeded001
 * @tc.desc: Test CreateForceSplitPlaceHolderIfNeeded function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, CreateForceSplitPlaceHolderIfNeeded001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(AceType::WeakClaim(frameNode).Upgrade());
    ASSERT_NE(navigationGroupNode, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);

    auto forceSplitMgr = context->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);
    auto navMgr = context->GetNavigationManager();
    ASSERT_NE(navMgr, nullptr);

    auto backupSupported = forceSplitMgr->isForceSplitSupported_;
    auto backupIsRouter = forceSplitMgr->isRouter_;
    auto backupPlaceholderDisabled = navMgr->IsPlaceholderDisabled();
    auto backupRelatedPageName = forceSplitMgr->GetRelatedPageName();

    forceSplitMgr->isForceSplitSupported_ = false;
    navigationGroupNode->RemoveChild(navigationGroupNode->forceSplitPlaceHolderNode_);
    navigationGroupNode->forceSplitPlaceHolderNode_ = nullptr;
    EXPECT_TRUE(navigationModel.CreateForceSplitPlaceHolderIfNeeded(navigationGroupNode));
    EXPECT_EQ(navigationGroupNode->forceSplitPlaceHolderNode_, nullptr);

    forceSplitMgr->isForceSplitSupported_ = true;
    forceSplitMgr->isRouter_ = false;

    navMgr->SetPlaceholderDisabled(true);
    navigationGroupNode->forceSplitPlaceHolderNode_ = nullptr;
    EXPECT_TRUE(navigationModel.CreateForceSplitPlaceHolderIfNeeded(navigationGroupNode));
    EXPECT_EQ(navigationGroupNode->forceSplitPlaceHolderNode_, nullptr);

    navMgr->SetPlaceholderDisabled(false);
    forceSplitMgr->SetRelatedPageName("relatedPage");
    navigationGroupNode->forceSplitPlaceHolderNode_ = nullptr;
    EXPECT_TRUE(navigationModel.CreateForceSplitPlaceHolderIfNeeded(navigationGroupNode));
    EXPECT_EQ(navigationGroupNode->forceSplitPlaceHolderNode_, nullptr);

    forceSplitMgr->isForceSplitSupported_ = backupSupported;
    forceSplitMgr->isRouter_ = backupIsRouter;
    navMgr->SetPlaceholderDisabled(backupPlaceholderDisabled);
    forceSplitMgr->SetRelatedPageName(backupRelatedPageName);
}

/**
 * @tc.name: CreateForceSplitPlaceHolderIfNeeded002
 * @tc.desc: Test CreateForceSplitPlaceHolderIfNeeded function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, CreateForceSplitPlaceHolderIfNeeded002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(AceType::WeakClaim(frameNode).Upgrade());
    ASSERT_NE(navigationGroupNode, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);

    auto forceSplitMgr = context->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);
    auto navMgr = context->GetNavigationManager();
    ASSERT_NE(navMgr, nullptr);

    auto backupSupported = forceSplitMgr->isForceSplitSupported_;
    auto backupIsRouter = forceSplitMgr->isRouter_;
    auto backupPlaceholderDisabled = navMgr->IsPlaceholderDisabled();
    auto backupRelatedPageName = forceSplitMgr->GetRelatedPageName();

    forceSplitMgr->isForceSplitSupported_ = true;
    forceSplitMgr->isRouter_ = false;
    forceSplitMgr->SetRelatedPageName("");
    navMgr->SetPlaceholderDisabled(false);

    auto splitPlaceholder = FrameNode::CreateFrameNode(
        "splitPlaceholder", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigationGroupNode->forceSplitPlaceHolderNode_ = splitPlaceholder;

    EXPECT_TRUE(navigationModel.CreateForceSplitPlaceHolderIfNeeded(navigationGroupNode));
    EXPECT_EQ(navigationGroupNode->forceSplitPlaceHolderNode_, splitPlaceholder);

    forceSplitMgr->isForceSplitSupported_ = backupSupported;
    forceSplitMgr->isRouter_ = backupIsRouter;
    navMgr->SetPlaceholderDisabled(backupPlaceholderDisabled);
    forceSplitMgr->SetRelatedPageName(backupRelatedPageName);
}

/**
 * @tc.name: CreateForceSplitPlaceHolderIfNeeded003
 * @tc.desc: Test CreateForceSplitPlaceHolderIfNeeded function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, CreateForceSplitPlaceHolderIfNeeded003, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(AceType::WeakClaim(frameNode).Upgrade());
    ASSERT_NE(navigationGroupNode, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);

    auto forceSplitMgr = context->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);
    auto navMgr = context->GetNavigationManager();
    ASSERT_NE(navMgr, nullptr);

    auto backupSupported = forceSplitMgr->isForceSplitSupported_;
    auto backupIsRouter = forceSplitMgr->isRouter_;
    auto backupPlaceholderDisabled = navMgr->IsPlaceholderDisabled();
    auto backupRelatedPageName = forceSplitMgr->GetRelatedPageName();

    forceSplitMgr->isForceSplitSupported_ = true;
    forceSplitMgr->isRouter_ = false;
    forceSplitMgr->SetRelatedPageName("");
    navMgr->SetPlaceholderDisabled(false);

    navigationGroupNode->forceSplitPlaceHolderNode_ = nullptr;
    EXPECT_TRUE(navigationModel.CreateForceSplitPlaceHolderIfNeeded(navigationGroupNode));
    EXPECT_NE(navigationGroupNode->forceSplitPlaceHolderNode_, nullptr);

    forceSplitMgr->isForceSplitSupported_ = backupSupported;
    forceSplitMgr->isRouter_ = backupIsRouter;
    navMgr->SetPlaceholderDisabled(backupPlaceholderDisabled);
    forceSplitMgr->SetRelatedPageName(backupRelatedPageName);
}

/**
 * @tc.name: UpdateDividerColor001
 * @tc.desc: Test UpdateDividerColor function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, UpdateDividerColor001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto property = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(property, nullptr);
    Color color = Color::RED;
    RefPtr<ResourceObject> res = nullptr;
    navigationModel.UpdateDividerColor(color, res);
    EXPECT_EQ(property->GetDividerColorValue(Color::GREEN), color);
}

/**
 * @tc.name: UpdateDividerStartMargin001
 * @tc.desc: Test UpdateDividerStartMargin function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, UpdateDividerStartMargin001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto property = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(property, nullptr);
    CalcDimension start = 10.0_vp;
    RefPtr<ResourceObject> res = nullptr;
    navigationModel.UpdateDividerStartMargin(start, res);
    EXPECT_EQ(property->GetDividerStartMarginValue(CalcDimension()), start);
}

/**
 * @tc.name: UpdateDividerEndMargin001
 * @tc.desc: Test UpdateDividerEndMargin function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, UpdateDividerEndMargin001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto property = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(property, nullptr);
    CalcDimension end = 10.0_vp;
    RefPtr<ResourceObject> res = nullptr;
    navigationModel.UpdateDividerEndMargin(end, res);
    EXPECT_EQ(property->GetDividerEndMarginValue(CalcDimension()), end);
}

/**
 * @tc.name: UpdateDividerVisibility001
 * @tc.desc: Test UpdateDividerVisibility function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, UpdateDividerVisibility001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto dividerNode = AceType::DynamicCast<FrameNode>(navigationGroupNode->GetDividerNode());
    ASSERT_NE(dividerNode, nullptr);
    auto property = dividerNode->GetLayoutProperty();
    ASSERT_NE(property, nullptr);

    bool isShow = true;
    navigationModel.UpdateDividerVisibility(isShow);
    EXPECT_EQ(property->GetVisibilityValue(VisibleType::INVISIBLE), VisibleType::VISIBLE);
}

/**
 * @tc.name: UpdateDividerVisibility002
 * @tc.desc: Test UpdateDividerVisibility with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, UpdateDividerVisibility002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto dividerNode = AceType::DynamicCast<FrameNode>(navigationGroupNode->GetDividerNode());
    ASSERT_NE(dividerNode, nullptr);
    auto property = dividerNode->GetLayoutProperty();
    ASSERT_NE(property, nullptr);

    bool isShow = false;
    NavigationModelNG::UpdateDividerVisibility(&(*frameNode), isShow);
    EXPECT_EQ(property->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);
}

/**
 * @tc.name: UpdateDefineColor001
 * @tc.desc: Test UpdateDefineColor function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, UpdateDefineColor001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto property = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(property, nullptr);

    navigationModel.UpdateDefineColor(false);
    EXPECT_FALSE(property->GetDefinedDividerColorValue(true));
}

/**
 * @tc.name: ResetDividerStyle001
 * @tc.desc: Test ResetDividerStyle function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, ResetDividerStyle001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto property = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(property, nullptr);

    property->UpdateDefinedDividerColor(true);
    NavigationModelNG::ResetDividerStyle(&(*frameNode));
    EXPECT_FALSE(property->GetDefinedDividerColorValue(true));
}

/**
 * @tc.name: UseHomeDestination001
 * @tc.desc: Test UseHomeDestination function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, UseHomeDestination001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create(true);
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);

    navigationGroupNode->useHomeDestination_ = std::nullopt;
    EXPECT_FALSE(navigationModel.UseHomeDestination());

    navigationGroupNode->useHomeDestination_ = false;
    EXPECT_FALSE(navigationModel.UseHomeDestination());

    navigationGroupNode->useHomeDestination_ = true;
    EXPECT_TRUE(navigationModel.UseHomeDestination());
}

/**
 * @tc.name: SetEnableVisibilityLifecycleWithContentCover001
 * @tc.desc: Test SetEnableVisibilityLifecycleWithContentCover function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetEnableVisibilityLifecycleWithContentCover001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto pattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(pattern, nullptr);

    bool isEnable = true;
    navigationModel.SetEnableVisibilityLifecycleWithContentCover(isEnable);

    EXPECT_EQ(pattern->GetEnableVisibilityLifecycleWithContentCover(), isEnable);
}

/**
 * @tc.name: SetEnableVisibilityLifecycleWithContentCover002
 * @tc.desc: Test SetEnableVisibilityLifecycleWithContentCover with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetEnableVisibilityLifecycleWithContentCover002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto pattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(pattern, nullptr);

    bool isEnable = false;
    NavigationModelNG::SetEnableVisibilityLifecycleWithContentCover(&(*frameNode), isEnable);
    EXPECT_EQ(pattern->GetEnableVisibilityLifecycleWithContentCover(), isEnable);
}

/**
 * @tc.name: SetBackButtonTitleResource001
 * @tc.desc: Test SetBackButtonTitleResource function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetBackButtonTitleResource001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);

    NavigationModelNG::SetTitleMode(&(*frameNode), NavigationTitleMode::MINI);
    std::string text = "Back";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(BUNDLE_NAME, MODULE_NAME, 0);
    NavigationModelNG::SetBackButtonTitleResource(&(*frameNode), text, resObj);

    auto backButtonNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetBackButton());
    ASSERT_NE(backButtonNode, nullptr);
    auto accessibilityProperty = backButtonNode->GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);
    EXPECT_EQ(accessibilityProperty->GetAccessibilityText(), text);
}

/**
 * @tc.name: SetIsCustomTitleBarSize001
 * @tc.desc: Test SetIsCustomTitleBarSize function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetIsCustomTitleBarSize001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    ASSERT_NE(titleBarLayoutProperty, nullptr);

    bool isCustom = true;
    NavigationModelNG::SetIsCustomTitleBarSize(&(*frameNode), isCustom);

    EXPECT_TRUE(titleBarLayoutProperty->GetIsCustomTitleBarSizeValue(false));
}

/**
 * @tc.name: CreateFrameNode001
 * @tc.desc: Test CreateFrameNode function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, CreateFrameNode001, TestSize.Level1)
{
    MockPipelineContextGetTheme();

    int32_t nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto frameNode = NavigationModelNG::CreateFrameNode(nodeId);
    ASSERT_NE(frameNode, nullptr);

    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto contentNode = navigationGroupNode->GetContentNode();
    ASSERT_NE(contentNode, nullptr);
}

/**
 * @tc.name: SetTitlebarOptions001
 * @tc.desc: Test SetTitlebarOptions with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetTitlebarOptions001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);

    NavigationTitlebarOptions opt;
    opt.bgOptions.color = std::make_optional(Color(0xff0000ff));
    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    opt.bgOptions.blurStyleOption = blurStyleOption;
    opt.brOptions.barStyle = std::make_optional(BarStyle::STACK);
    opt.brOptions.paddingStart = std::make_optional(DEFAULT_PADDING);
    opt.brOptions.paddingEnd = std::make_optional(DEFAULT_PADDING);

    NavigationModelNG::SetTitlebarOptions(&(*frameNode), std::move(opt));

    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    EXPECT_NE(titleBarPattern, nullptr);

    auto options = titleBarPattern->GetTitleBarOptions();
    EXPECT_TRUE(options.bgOptions.color.has_value());
    EXPECT_EQ(options.bgOptions.color.value(), Color(0xff0000ff));

    EXPECT_TRUE(options.bgOptions.blurStyleOption.has_value());
    EXPECT_EQ(options.bgOptions.blurStyleOption->blurStyle, BlurStyle::NO_MATERIAL);

    EXPECT_TRUE(options.brOptions.barStyle.has_value());
    EXPECT_EQ(options.brOptions.barStyle.value(), BarStyle::STACK);

    EXPECT_TRUE(options.brOptions.paddingStart.has_value());
    EXPECT_EQ(options.brOptions.paddingStart.value(), DEFAULT_PADDING);
    
    EXPECT_TRUE(options.brOptions.paddingEnd.has_value());
    EXPECT_EQ(options.brOptions.paddingEnd.value(), DEFAULT_PADDING);
}

/**
 * @tc.name: SetUsrNavigationMode001
 * @tc.desc: Test SetUsrNavigationMode function
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetUsrNavigationMode001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationLayoutProperty = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);

    NavigationMode mode = NavigationMode::STACK;
    navigationModel.SetUsrNavigationMode(mode);

    EXPECT_EQ(navigationLayoutProperty->GetUsrNavigationMode().value_or(NavigationMode::AUTO), mode);
}

/**
 * @tc.name: SetUsrNavigationMode002
 * @tc.desc: Test SetUsrNavigationMode with FrameNode parameter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetUsrNavigationMode002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    navigationModel.SetTitle("navigationModel", false);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationLayoutProperty = navigationGroupNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);

    NavigationMode mode = NavigationMode::SPLIT;
    NavigationModelNG::SetUsrNavigationMode(&(*frameNode), mode);

    EXPECT_EQ(navigationLayoutProperty->GetUsrNavigationMode().value_or(NavigationMode::AUTO), mode);
}

/**
 * @tc.name: SetBackButtonMaterialColor001
 * @tc.desc: Branch: if (SystemProperties::ConfigChangePerform() && resObj) { => true / false
 *                   (instance overload, navigation_model_ng.cpp L1225)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetBackButtonMaterialColor001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(BUNDLE_NAME, MODULE_NAME, 0);
    RefPtr<ResourceObject> nullResObj;

    // ConfigChangePerform=false && resObj => RemoveResObj branch
    navigationModel.SetBackButtonMaterialColor(Color::RED, resObj);
    EXPECT_EQ(titleBarPattern->GetBackButtonMaterialColor().value_or(Color::BLACK), Color::RED);
    EXPECT_EQ(titleBarPattern->resourceMgr_, nullptr);

    bool backupConfig = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    // ConfigChangePerform=true && resObj => AddResObj branch
    navigationModel.SetBackButtonMaterialColor(Color::RED, resObj);
    auto resMgr = titleBarPattern->resourceMgr_;
    ASSERT_NE(resMgr, nullptr);
    EXPECT_EQ(resMgr->resMap_.size(), 1UL);

    // ConfigChangePerform=true && resObj=nullptr => RemoveResObj branch, color still stored
    navigationModel.SetBackButtonMaterialColor(Color(), nullResObj);
    EXPECT_EQ(resMgr->resMap_.size(), 0UL);
    EXPECT_TRUE(titleBarPattern->GetBackButtonMaterialColor().has_value());

    // nullopt color clears stored material color
    navigationModel.SetBackButtonMaterialColor(std::nullopt, nullResObj);
    EXPECT_FALSE(titleBarPattern->GetBackButtonMaterialColor().has_value());
    g_isConfigChangePerform = backupConfig;
}

/**
 * @tc.name: SetBackButtonMaterialColor002
 * @tc.desc: Branch: if (SystemProperties::ConfigChangePerform() && resObj) { => true / false
 *                   CHECK_NULL_VOID(frameNode) => hit / not hit (FrameNode overload, L2347)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetBackButtonMaterialColor002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(BUNDLE_NAME, MODULE_NAME, 0);
    RefPtr<ResourceObject> nullResObj;

    // null frameNode => CHECK_NULL_VOID branch
    NavigationModelNG::SetBackButtonMaterialColor(nullptr, Color::RED, resObj);
    EXPECT_FALSE(titleBarPattern->GetBackButtonMaterialColor().has_value());

    // ConfigChangePerform=true && resObj => AddResObj branch
    bool backupConfig = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    NavigationModelNG::SetBackButtonMaterialColor(&(*frameNode), Color::RED, resObj);
    EXPECT_EQ(titleBarPattern->GetBackButtonMaterialColor().value_or(Color::BLACK), Color::RED);
    auto resMgr = titleBarPattern->resourceMgr_;
    ASSERT_NE(resMgr, nullptr);
    EXPECT_EQ(resMgr->resMap_.size(), 1UL);

    // ConfigChangePerform=true && resObj=nullptr => RemoveResObj branch
    NavigationModelNG::SetBackButtonMaterialColor(&(*frameNode), Color::RED, nullResObj);
    EXPECT_EQ(resMgr->resMap_.size(), 0UL);
    EXPECT_EQ(titleBarPattern->GetBackButtonMaterialColor().value_or(Color::BLACK), Color::RED);
    g_isConfigChangePerform = backupConfig;
}

/**
 * @tc.name: SetOnTitleModeChange001
 * @tc.desc: Branch: CHECK_NULL_VOID branches with eventInfo non-null / null
 *                   (instance overload, navigation_model_ng.cpp L1494)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetOnTitleModeChange001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto eventHub = navigationGroupNode->GetEventHub<NavigationEventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_EQ(eventHub->onTitleModeChangeEvent_, nullptr);

    std::function<void(NG::NavigationTitleMode)> onTitleModeChange = [](NG::NavigationTitleMode mode) {};
    std::function<void(const BaseEventInfo*)> eventInfo = [](const BaseEventInfo* info) {};
    navigationModel.SetOnTitleModeChange(std::move(onTitleModeChange), std::move(eventInfo));
    EXPECT_NE(eventHub->onTitleModeChangeEvent_, nullptr);

    std::function<void(NG::NavigationTitleMode)> nullTitleModeChange;
    std::function<void(const BaseEventInfo*)> nullEventInfo;
    navigationModel.SetOnTitleModeChange(std::move(nullTitleModeChange), std::move(nullEventInfo));
    EXPECT_EQ(eventHub->onTitleModeChangeEvent_, nullptr);
}

/**
 * @tc.name: SetOnTitleModeChange002
 * @tc.desc: Branch: CHECK_NULL_VOID(navigationGroupNode) hit with null frameNode / not hit
 *                   with eventInfo non-null / null (FrameNode overload, navigation_model_ng.cpp L1921)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetOnTitleModeChange002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto eventHub = navigationGroupNode->GetEventHub<NavigationEventHub>();
    ASSERT_NE(eventHub, nullptr);

    std::function<void(const BaseEventInfo*)> eventInfo = [](const BaseEventInfo* info) {};
    NavigationModelNG::SetOnTitleModeChange(&(*frameNode), nullptr, std::move(eventInfo));
    EXPECT_NE(eventHub->onTitleModeChangeEvent_, nullptr);

    std::function<void(const BaseEventInfo*)> nullEventInfo;
    NavigationModelNG::SetOnTitleModeChange(&(*frameNode), nullptr, std::move(nullEventInfo));
    EXPECT_EQ(eventHub->onTitleModeChangeEvent_, nullptr);

    // null frameNode => DynamicCast fails => CHECK_NULL_VOID branch
    NavigationModelNG::SetOnTitleModeChange(nullptr, nullptr, nullptr);
}

/**
 * @tc.name: SetOnNavigationModeChange001
 * @tc.desc: Branch: CHECK_NULL_VOID branches with modeChange non-null / null
 *                   (instance overload, navigation_model_ng.cpp L1785)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetOnNavigationModeChange001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto eventHub = navigationGroupNode->GetEventHub<NavigationEventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_EQ(eventHub->onNavigationModeChangeEvent_, nullptr);

    std::function<void(NavigationMode)> modeChange = [](NavigationMode mode) {};
    navigationModel.SetOnNavigationModeChange(std::move(modeChange));
    EXPECT_NE(eventHub->onNavigationModeChangeEvent_, nullptr);

    std::function<void(NavigationMode)> nullModeChange;
    navigationModel.SetOnNavigationModeChange(std::move(nullModeChange));
    EXPECT_EQ(eventHub->onNavigationModeChangeEvent_, nullptr);
}

/**
 * @tc.name: SetOnNavigationModeChange002
 * @tc.desc: Branch: CHECK_NULL_VOID(navigationEventHub) not hit with modeChange non-null / null
 *                   (FrameNode overload, navigation_model_ng.cpp L1932)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetOnNavigationModeChange002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto eventHub = navigationGroupNode->GetEventHub<NavigationEventHub>();
    ASSERT_NE(eventHub, nullptr);

    std::function<void(NavigationMode)> modeChange = [](NavigationMode mode) {};
    NavigationModelNG::SetOnNavigationModeChange(&(*frameNode), std::move(modeChange));
    EXPECT_NE(eventHub->onNavigationModeChangeEvent_, nullptr);

    std::function<void(NavigationMode)> nullModeChange;
    NavigationModelNG::SetOnNavigationModeChange(&(*frameNode), std::move(nullModeChange));
    EXPECT_EQ(eventHub->onNavigationModeChangeEvent_, nullptr);
}

/**
 * @tc.name: SetNavDestination001
 * @tc.desc: Branch: CHECK_NULL_VOID(pattern) not hit with builder non-null / null
 *                   (navigation_model_ng.cpp L1887)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetNavDestination001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto pattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->builder_, nullptr);

    std::function<void(std::string)> builder = [](std::string name) {};
    navigationModel.SetNavDestination(std::move(builder));
    EXPECT_NE(pattern->builder_, nullptr);

    std::function<void(std::string)> nullBuilder;
    navigationModel.SetNavDestination(std::move(nullBuilder));
    EXPECT_EQ(pattern->builder_, nullptr);
}

/**
 * @tc.name: SetCustomTransition001
 * @tc.desc: Branch: CHECK_NULL_VOID(pattern) not hit with transition non-null / null
 *                   (navigation_model_ng.cpp L2652)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetCustomTransition001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto pattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->onTransition_, nullptr);

    auto transition = [](RefPtr<NG::NavDestinationContext> from, RefPtr<NG::NavDestinationContext> to,
        NG::NavigationOperation operation) -> NG::NavigationTransition { return {}; };
    navigationModel.SetCustomTransition(std::move(transition));
    EXPECT_NE(pattern->onTransition_, nullptr);

    NavigationTransitionEvent nullTransition;
    navigationModel.SetCustomTransition(std::move(nullTransition));
    EXPECT_EQ(pattern->onTransition_, nullptr);
}

/**
 * @tc.name: SetOnCoordScrollActions001
 * @tc.desc: Branch: CHECK_NULL_VOID branches of SetOnCoordScrollStartAction /
 *                   SetOnCoordScrollUpdateAction / SetOnCoordScrollEndAction
 *                   with non-null frameNode / null frameNode (navigation_model_ng.cpp L3247/L3260/L3274)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetOnCoordScrollActions001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarPattern = navBarNode->GetPattern<NavBarPattern>();
    ASSERT_NE(navBarPattern, nullptr);
    auto navBarEventHub = navBarPattern->GetEventHub<NavBarEventHub>();
    ASSERT_NE(navBarEventHub, nullptr);
    EXPECT_FALSE(navBarEventHub->HasOnCoordScrollStartAction());

    int32_t startCount = 0;
    int32_t updateCount = 0;
    int32_t endCount = 0;
    NavigationModelNG::SetOnCoordScrollStartAction(&(*frameNode), [&startCount]() { startCount++; });
    NavigationModelNG::SetOnCoordScrollUpdateAction(&(*frameNode),
        [&updateCount](float offset, float currentOffset) { updateCount++; });
    NavigationModelNG::SetOnCoordScrollEndAction(&(*frameNode), [&endCount]() { endCount++; });
    EXPECT_TRUE(navBarEventHub->HasOnCoordScrollStartAction());

    navBarEventHub->FireOnCoordScrollStartAction();
    navBarEventHub->FireOnCoordScrollUpdateAction(1.0f, 2.0f);
    navBarEventHub->FireOnCoordScrollEndAction();
    EXPECT_EQ(startCount, 1);
    EXPECT_EQ(updateCount, 1);
    EXPECT_EQ(endCount, 1);

    // null frameNode => DynamicCast fails => CHECK_NULL_VOID branch
    NavigationModelNG::SetOnCoordScrollStartAction(nullptr, nullptr);
    EXPECT_EQ(startCount, 1);
}

/**
 * @tc.name: CreateFrameNode002
 * @tc.desc: Branch: if (!navigationGroupNode->GetNavBarNode()) { => false
 *                   if (!navigationGroupNode->GetContentNode()) { => false
 *                   if (!navigationGroupNode->GetDividerNode()) { => false
 *                   if (!navigationLayoutProperty->HasNavigationMode()) { => false
 *                   if (overlayNode) { => true (navigation_model_ng.cpp L2851, second call with same nodeId)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, CreateFrameNode002, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    int32_t nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto firstNode = NavigationModelNG::CreateFrameNode(nodeId);
    ASSERT_NE(firstNode, nullptr);
    auto firstGroupNode = AceType::DynamicCast<NavigationGroupNode>(firstNode);
    ASSERT_NE(firstGroupNode, nullptr);
    EXPECT_EQ(firstGroupNode->GetId(), nodeId);
    auto firstNavBarNode = AceType::DynamicCast<NavBarNode>(firstGroupNode->GetNavBarNode());
    ASSERT_NE(firstNavBarNode, nullptr);
    ASSERT_NE(firstGroupNode->GetContentNode(), nullptr);
    ASSERT_NE(firstGroupNode->GetDividerNode(), nullptr);
    // create the overlay node so the "overlayNode exists" branch is taken on the second call
    auto overlayNode = firstGroupNode->GetOrCreateOverlayNode();
    ASSERT_NE(overlayNode, nullptr);
    auto childCount = firstNode->GetChildren().size();

    // second call with the same nodeId: all child nodes already exist and are reused
    auto secondNode = NavigationModelNG::CreateFrameNode(nodeId);
    ASSERT_NE(secondNode, nullptr);
    EXPECT_EQ(secondNode->GetId(), nodeId);
    EXPECT_EQ(AceType::RawPtr(secondNode), AceType::RawPtr(firstNode));
    EXPECT_EQ(secondNode->GetChildren().size(), childCount);
    auto secondGroupNode = AceType::DynamicCast<NavigationGroupNode>(secondNode);
    ASSERT_NE(secondGroupNode, nullptr);
    EXPECT_EQ(AceType::RawPtr(secondGroupNode->GetNavBarNode()), AceType::RawPtr(firstGroupNode->GetNavBarNode()));
    EXPECT_EQ(AceType::RawPtr(secondGroupNode->GetContentNode()), AceType::RawPtr(firstGroupNode->GetContentNode()));
    EXPECT_EQ(AceType::RawPtr(secondGroupNode->GetDividerNode()), AceType::RawPtr(firstGroupNode->GetDividerNode()));
    EXPECT_EQ(AceType::RawPtr(secondGroupNode->GetOverlayNode()), AceType::RawPtr(overlayNode));
}

/**
 * @tc.name: GetDividerNodeColor001
 * @tc.desc: Branch: if (forceSplitMgr->IsForceSplitEnable(false)) { => true / false
 *                   if (context->GetColorMode() == ColorMode::LIGHT && splitColor.first.has_value()) { => true / false
 *                   if (context->GetColorMode() == ColorMode::DARK && splitColor.second.has_value()) { => true / false
 *                   (navigation_model_ng.cpp L413)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, GetDividerNodeColor001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(AceType::WeakClaim(frameNode).Upgrade());
    ASSERT_NE(navigationGroupNode, nullptr);
    auto dividerNode = AceType::DynamicCast<FrameNode>(navigationGroupNode->GetDividerNode());
    ASSERT_NE(dividerNode, nullptr);
    auto context = navigationGroupNode->GetContext();
    ASSERT_NE(context, nullptr);
    auto forceSplitMgr = context->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);

    bool backupEnable = forceSplitMgr->isForceSplitEnable_;
    bool backupRouter = forceSplitMgr->isRouter_;
    bool backupDisableInternal = forceSplitMgr->disableNavForceSplitInternal_;
    auto backupSplitColor = forceSplitMgr->GetSplitDividerColor();
    ColorMode backupColorMode = MockContainer::Current()->GetColorMode();

    // force split disabled => theme color
    forceSplitMgr->isForceSplitEnable_ = false;
    forceSplitMgr->isRouter_ = false;
    forceSplitMgr->disableNavForceSplitInternal_ = false;
    forceSplitMgr->SetSplitDividerColor(Color::RED, Color::BLUE);
    MockContainer::Current()->SetColorMode(ColorMode::LIGHT);
    auto themeColor = NavigationModelNG::GetDividerNodeColor(navigationGroupNode, dividerNode);
    EXPECT_FALSE(themeColor == Color::RED);

    // force split enabled + LIGHT mode + light split color => light split color
    forceSplitMgr->isForceSplitEnable_ = true;
    EXPECT_EQ(NavigationModelNG::GetDividerNodeColor(navigationGroupNode, dividerNode), Color::RED);

    // force split enabled + DARK mode + dark split color => dark split color
    MockContainer::Current()->SetColorMode(ColorMode::DARK);
    EXPECT_EQ(NavigationModelNG::GetDividerNodeColor(navigationGroupNode, dividerNode), Color::BLUE);

    // force split enabled + LIGHT mode + no split color => falls back to theme color
    forceSplitMgr->SetSplitDividerColor(std::nullopt, std::nullopt);
    MockContainer::Current()->SetColorMode(ColorMode::LIGHT);
    EXPECT_EQ(NavigationModelNG::GetDividerNodeColor(navigationGroupNode, dividerNode), themeColor);

    forceSplitMgr->isForceSplitEnable_ = backupEnable;
    forceSplitMgr->isRouter_ = backupRouter;
    forceSplitMgr->disableNavForceSplitInternal_ = backupDisableInternal;
    forceSplitMgr->SetSplitDividerColor(backupSplitColor.first, backupSplitColor.second);
    MockContainer::Current()->SetColorMode(backupColorMode);
}

/**
 * @tc.name: UpdateOldBarItemsDeep001
 * @tc.desc: Branch: if (!oldBarItem) { break; => true (child is not a BarItemNode)
 *                   newBarItem.text not set => ResetText + RemoveChild(textNode)
 *                   newBarItem.icon not set => ResetIconSrc + RemoveChild(iconNode)
 *                   (UpdateOldBarItems via SetToolBarItems(FrameNode*), navigation_model_ng.cpp L131/L1948)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, UpdateOldBarItemsDeep001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto preToolBarNode = navBarNode->GetPreToolBarNode();
    ASSERT_NE(preToolBarNode, nullptr);
    EXPECT_TRUE(preToolBarNode->GetChildren().empty());

    // child 0: plain FrameNode (not a BarItemNode) => DynamicCast fails in UpdateOldBarItems
    auto plainChild = FrameNode::CreateFrameNode(
        "plain", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(plainChild, nullptr);
    preToolBarNode->children_.emplace_back(plainChild);

    // child 1: BarItemNode holding text/icon nodes that are real children
    auto oldBarItem = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<Pattern>(); });
    ASSERT_NE(oldBarItem, nullptr);
    oldBarItem->UpdateText("oldText");
    auto textNode = FrameNode::CreateFrameNode(
        "text", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    auto iconNode = FrameNode::CreateFrameNode(
        "image", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    oldBarItem->SetTextNode(textNode);
    oldBarItem->SetIconNode(iconNode);
    oldBarItem->AddChild(textNode);
    oldBarItem->AddChild(iconNode);
    preToolBarNode->children_.emplace_back(oldBarItem);
    EXPECT_TRUE(oldBarItem->HasText());
    EXPECT_EQ(oldBarItem->GetChildren().size(), 2UL);

    // new items have neither text nor icon => ResetText/ResetIconSrc branches
    std::vector<NG::BarItem> toolBarItems;
    NG::BarItem newItem;
    toolBarItems.push_back(newItem);
    toolBarItems.push_back(newItem);
    NavigationModelNG::SetToolBarItems(&(*frameNode), std::move(toolBarItems));

    // DynamicCast failure: the plain child is kept, container child count unchanged (2 items in, 2 out)
    EXPECT_EQ(preToolBarNode->GetChildren().size(), 2UL);
    // ResetText cleared the text property and removed the text/icon child nodes
    EXPECT_FALSE(oldBarItem->HasText());
    EXPECT_TRUE(oldBarItem->GetChildren().empty());
}

/**
 * @tc.name: SetTitleHeightResObj001
 * @tc.desc: Branch: if (resObj) { => true / false (instance overload, navigation_model_ng.cpp L702)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetTitleHeightResObj001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    ASSERT_NE(titleBarLayoutProperty, nullptr);

    // resObj=nullptr => RemoveResObj branch, height still applied
    RefPtr<ResourceObject> nullResObj;
    navigationModel.SetTitleHeight(Dimension(56.0_vp), nullResObj);
    EXPECT_TRUE(titleBarLayoutProperty->HasTitleHeight());
    EXPECT_EQ(titleBarPattern->resourceMgr_, nullptr);

    // resObj non-null => AddResObj branch
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(BUNDLE_NAME, MODULE_NAME, 0);
    navigationModel.SetTitleHeight(Dimension(56.0_vp), resObj);
    auto resMgr = titleBarPattern->resourceMgr_;
    ASSERT_NE(resMgr, nullptr);
    EXPECT_EQ(resMgr->resMap_.size(), 1UL);

    // resObj=nullptr again => RemoveResObj removes the registered object
    navigationModel.SetTitleHeight(Dimension(56.0_vp), nullResObj);
    EXPECT_EQ(resMgr->resMap_.size(), 0UL);
}

/**
 * @tc.name: SetTitleHeightFrameNode001
 * @tc.desc: Branch: if (!isValid) { => true / false
 *                   if (!navBarLayoutProperty->HasHideBackButton() ||
 *                       navBarLayoutProperty->GetHideBackButtonValue() != true) { => true / false
 *                   (FrameNode overload, navigation_model_ng.cpp L3219)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetTitleHeightFrameNode001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    ASSERT_NE(titleBarLayoutProperty, nullptr);
    auto navBarLayoutProperty = navBarNode->GetLayoutProperty<NavBarLayoutProperty>();
    ASSERT_NE(navBarLayoutProperty, nullptr);

    // isValid=false => ResetTitleHeight
    titleBarLayoutProperty->UpdateTitleHeight(Dimension(50.0_vp));
    NavigationModelNG::SetTitleHeight(&(*frameNode), Dimension(56.0_vp), false);
    EXPECT_FALSE(titleBarLayoutProperty->HasTitleHeight());

    // isValid=true, hideBackButton unset => reset-title-property branch
    NavigationModelNG::SetTitleHeight(&(*frameNode), Dimension(56.0_vp), true);
    EXPECT_TRUE(titleBarLayoutProperty->HasTitleHeight());
    EXPECT_EQ(titleBarLayoutProperty->GetTitleHeight().value_or(Dimension()), Dimension(56.0_vp));
    EXPECT_TRUE(navBarLayoutProperty->GetHideBackButtonValue(false));
    EXPECT_EQ(navBarLayoutProperty->GetTitleModeValue(NavigationTitleMode::FREE), NavigationTitleMode::MINI);

    // isValid=true, hideBackButton already true => skip reset-title-property branch
    NavigationModelNG::SetTitleHeight(&(*frameNode), Dimension(60.0_vp), true);
    EXPECT_EQ(titleBarLayoutProperty->GetTitleHeight().value_or(Dimension()), Dimension(60.0_vp));
}

/**
 * @tc.name: SetMenuItemsFrameNode001
 * @tc.desc: Branch: if (navBarNode->GetPrevMenuIsCustom().value_or(false)) { => true / false
 *                   if (navBarNode->GetMenu()) { => true / false
 *                   CHECK_NULL_VOID(navigationGroupNode) hit with null frameNode
 *                   (FrameNode overload, navigation_model_ng.cpp L3120)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetMenuItemsFrameNode001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto navBarPattern = navBarNode->GetPattern<NavBarPattern>();
    ASSERT_NE(navBarPattern, nullptr);

    NG::BarItem menuItem;
    menuItem.icon = "menu_icon";

    // no previous custom menu and no menu node => ADD
    std::vector<NG::BarItem> menuItems1;
    menuItems1.push_back(menuItem);
    NavigationModelNG::SetMenuItems(&(*frameNode), std::move(menuItems1));
    EXPECT_EQ(navBarNode->GetMenuNodeOperation().value_or(ChildNodeOperation::NONE), ChildNodeOperation::ADD);
    EXPECT_EQ(navBarPattern->GetTitleBarMenuItems().size(), 1UL);
    EXPECT_FALSE(navBarNode->GetPrevMenuIsCustomValue(false));

    // menu node exists => REPLACE
    auto menuNode = FrameNode::CreateFrameNode(
        "menu", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuNode, nullptr);
    navBarNode->SetMenu(menuNode);
    std::vector<NG::BarItem> menuItems2;
    menuItems2.push_back(menuItem);
    NavigationModelNG::SetMenuItems(&(*frameNode), std::move(menuItems2));
    EXPECT_EQ(navBarNode->GetMenuNodeOperation().value_or(ChildNodeOperation::NONE), ChildNodeOperation::REPLACE);

    // previous menu is custom => REPLACE
    navBarNode->UpdatePrevMenuIsCustom(true);
    std::vector<NG::BarItem> menuItems3;
    menuItems3.push_back(menuItem);
    NavigationModelNG::SetMenuItems(&(*frameNode), std::move(menuItems3));
    EXPECT_EQ(navBarNode->GetMenuNodeOperation().value_or(ChildNodeOperation::NONE), ChildNodeOperation::REPLACE);
    EXPECT_FALSE(navBarNode->GetPrevMenuIsCustomValue(false));

    // null frameNode => DynamicCast fails => early return, menu items unchanged
    std::vector<NG::BarItem> menuItems4;
    menuItems4.push_back(menuItem);
    menuItems4.push_back(menuItem);
    NavigationModelNG::SetMenuItems(nullptr, std::move(menuItems4));
    EXPECT_EQ(navBarPattern->GetTitleBarMenuItems().size(), 1UL);
}

/**
 * @tc.name: SetCustomTitleFrameNode001
 * @tc.desc: Branch: CHECK_NULL_VOID(customTitle) hit with null customNode
 *                   if (currentTitle && customTitle->GetId() == currentTitle->GetId()) { => true / false
 *                   (FrameNode overload, navigation_model_ng.cpp L3177)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetCustomTitleFrameNode001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    EXPECT_EQ(titleBarNode->GetTitle(), nullptr);

    // null customNode => DynamicCast fails => early return
    RefPtr<AceType> nullCustomNode;
    NavigationModelNG::SetCustomTitle(&(*frameNode), nullCustomNode);
    EXPECT_EQ(titleBarNode->GetTitle(), nullptr);

    // valid customNode => title replaced by custom node
    auto customTitle = FrameNode::CreateFrameNode(
        "customTitle", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(customTitle, nullptr);
    NavigationModelNG::SetCustomTitle(&(*frameNode), customTitle);
    EXPECT_EQ(titleBarNode->GetTitle(), customTitle);
    EXPECT_TRUE(navBarNode->GetPrevTitleIsCustomValue(false));
    auto childCount = titleBarNode->GetChildren().size();
    EXPECT_EQ(childCount, 1UL);

    // same custom node id => "do nothing" branch
    NavigationModelNG::SetCustomTitle(&(*frameNode), customTitle);
    EXPECT_EQ(titleBarNode->GetTitle(), customTitle);
    EXPECT_EQ(titleBarNode->GetChildren().size(), childCount);

    // different custom node id => replace
    auto customTitle2 = FrameNode::CreateFrameNode(
        "customTitle", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(customTitle2, nullptr);
    NavigationModelNG::SetCustomTitle(&(*frameNode), customTitle2);
    EXPECT_EQ(titleBarNode->GetTitle(), customTitle2);
    EXPECT_EQ(titleBarNode->GetChildren().size(), childCount);

    // null frameNode => DynamicCast fails => early return
    NavigationModelNG::SetCustomTitle(nullptr, customTitle2);
    EXPECT_EQ(titleBarNode->GetTitle(), customTitle2);
}

/**
 * @tc.name: SetSplitPlaceholderFrameNode001
 * @tc.desc: Branch: CHECK_NULL_VOID(splitPlaceholder) hit / CHECK_NULL_VOID(frameNode) hit
 *                   (FrameNode overload, navigation_model_ng.cpp L2438)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetSplitPlaceholderFrameNode001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    EXPECT_EQ(navigationGroupNode->GetPlaceholderContentNode(), nullptr);

    // null splitPlaceholder => early return, placeholder content node is not created
    NavigationModelNG::SetSplitPlaceholder(&(*frameNode), nullptr);
    EXPECT_EQ(navigationGroupNode->GetPlaceholderContentNode(), nullptr);

    // null frameNode (splitPlaceholder non-null) => early return
    auto splitPlaceholder = FrameNode::CreateFrameNode(
        "splitPlaceholder", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(splitPlaceholder, nullptr);
    NavigationModelNG::SetSplitPlaceholder(nullptr, AceType::RawPtr(splitPlaceholder));
    EXPECT_EQ(navigationGroupNode->GetPlaceholderContentNode(), nullptr);
    EXPECT_EQ(navigationGroupNode->splitPlaceholder_, nullptr);
}

/**
 * @tc.name: UpdateBackButtonIconText001
 * @tc.desc: Branch: if (backButtonTextResObj) { => true / false
 *                   (navigation_model_ng.cpp L1142)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, UpdateBackButtonIconText001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    // null resObj => RemoveResObj branch (nothing registered, resourceMgr_ stays null)
    RefPtr<ResourceObject> nullResObj;
    navigationModel.UpdateBackButtonIconText(true, titleBarNode, nullResObj);
    EXPECT_EQ(titleBarPattern->resourceMgr_, nullptr);

    // non-null resObj => AddResObj branch
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(BUNDLE_NAME, MODULE_NAME, 0);
    navigationModel.UpdateBackButtonIconText(true, titleBarNode, resObj);
    auto resMgr = titleBarPattern->resourceMgr_;
    ASSERT_NE(resMgr, nullptr);
    EXPECT_EQ(resMgr->resMap_.size(), 1UL);

    // null resObj again => RemoveResObj removes the registered object
    navigationModel.UpdateBackButtonIconText(true, titleBarNode, nullResObj);
    EXPECT_EQ(resMgr->resMap_.size(), 0UL);
}

/**
 * @tc.name: SetBackButtonIconTextRes001
 * @tc.desc: Branch: if (resObj) { => true / false (navigation_model_ng.cpp L1177)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationModelTestTwoNg, SetBackButtonIconTextRes001, TestSize.Level1)
{
    MockPipelineContextGetTheme();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navigationGroupNode = AceType::DynamicCast<NavigationGroupNode>(frameNode);
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = AceType::DynamicCast<NavBarNode>(navigationGroupNode->GetNavBarNode());
    ASSERT_NE(navBarNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navBarNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto backButton = FrameNode::CreateFrameNode(
        "button", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    ASSERT_NE(backButton, nullptr);
    titleBarNode->SetBackButton(backButton);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    ImageOption imageOption;
    imageOption.noPixMap = false;
    imageOption.isValidImage = true;
    RefPtr<PixelMap> pixMap = nullptr;
    std::vector<std::string> nameList = { BUNDLE_NAME, MODULE_NAME };

    // resObj=nullptr => RemoveResObj branch
    RefPtr<ResourceObject> nullResObj;
    navigationModel.SetBackButtonIconTextRes(nullptr, "back_icon", imageOption, pixMap, nameList, true, nullResObj);
    EXPECT_EQ(titleBarPattern->resourceMgr_, nullptr);

    // resObj non-null => AddResObj branch
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(BUNDLE_NAME, MODULE_NAME, 0);
    navigationModel.SetBackButtonIconTextRes(nullptr, "back_icon", imageOption, pixMap, nameList, true, resObj);
    auto resMgr = titleBarPattern->resourceMgr_;
    ASSERT_NE(resMgr, nullptr);
    EXPECT_EQ(resMgr->resMap_.size(), 1UL);

    // resObj=nullptr again => RemoveResObj removes the registered object
    navigationModel.SetBackButtonIconTextRes(nullptr, "back_icon", imageOption, pixMap, nameList, true, nullResObj);
    EXPECT_EQ(resMgr->resMap_.size(), 0UL);
}
} // namespace OHOS::Ace::NG