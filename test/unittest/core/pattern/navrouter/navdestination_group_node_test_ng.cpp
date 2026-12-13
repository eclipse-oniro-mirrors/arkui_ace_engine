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

#include "gtest/gtest.h"
#include "interfaces/native/ui_info_collection.h"
#include "core/components_ng/manager/content_change_manager/content_change_manager.h"
#include "test/unittest/core/pattern/navigation/mock_navigation_stack.h"
#include "test/unittest/core/pattern/navigation/mock_navigation_route.h"

#define protected public
#define private public
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_model_ng.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_model_ng.h"
#include "core/components_ng/pattern/navigation/navigation_title_util.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "core/components_ng/pattern/text/text_layout_property.h"

#include "core/components_ng/manager/navigation/navigation_manager.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
constexpr int32_t INVALID_ANIMATION_ID = -1;
constexpr int32_t TRANSITION_COMBINATIONS = 6;
const std::string TITLE_BAR_NODE_MENU = "menu";

RefPtr<NavigationGroupNode> CreateNavigationNode(const RefPtr<MockNavigationStack>& stack)
{
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(stack);
    return AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
}

void SetNavigationToNavDestination(
    const RefPtr<NavDestinationGroupNode>& navDestination, const RefPtr<NavigationGroupNode>& navigation)
{
    CHECK_NULL_VOID(navDestination);
    auto navDestinationPattern = navDestination->GetPattern<NavDestinationPattern>();
    CHECK_NULL_VOID(navDestinationPattern);
    navDestinationPattern->SetNavigationNode(navigation);
}

constexpr float BRANCH_TEST_FRAME_WIDTH = 300.0f;
constexpr float BRANCH_TEST_FRAME_HEIGHT = 400.0f;
constexpr int32_t BRANCH_TEST_ANIMATION_ID = 10;

RefPtr<NavDestinationGroupNode> CreateNavDestinationForBranchTest()
{
    return NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
}

RefPtr<NavigationGroupNode> CreateNavigationForBranchTest()
{
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    if (navigationPattern) {
        navigationPattern->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());
    }
    return navigationNode;
}

void BindNavigationForBranchTest(const RefPtr<NavDestinationGroupNode>& destNode,
    const RefPtr<NavigationGroupNode>& navigationNode)
{
    ASSERT_NE(destNode, nullptr);
    ASSERT_NE(navigationNode, nullptr);
    auto navDestinationPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    navDestinationPattern->navigationNode_ = AceType::WeakClaim(Referenced::RawPtr(navigationNode));
}

// Creates the content node and title bar (with a text title child) and binds both to the destination
// node; returns the title bar node for later property tweaks.
RefPtr<TitleBarNode> SetupNavDestinationContentAndTitleBar(const RefPtr<NavDestinationGroupNode>& destNode)
{
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    destNode->AddChild(contentNode);
    destNode->SetContentNode(contentNode);
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto titleNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    titleBarNode->title_ = titleNode;
    destNode->AddChild(titleBarNode);
    destNode->SetTitleBarNode(titleBarNode);
    return titleBarNode;
}
}

class NavDestinationGroupNodeTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
};

void NavDestinationGroupNodeTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
    MockContainer::SetUp();
    MockContainer::Current()->SetNavigationRoute(AceType::MakeRefPtr<MockNavigationRoute>(""));
}

void NavDestinationGroupNodeTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

/**
 * @tc.name: SetIndex001
 * @tc.desc: Branch: if (destType_ == NavDestinationType::PROXY && updatePrimary) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SetIndex001, TestSize.Level1)
{
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 1, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);
    auto primaryNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 2, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(primaryNode, nullptr);
    destNode->primaryNode_ = WeakPtr(primaryNode);
    destNode->destType_ = NavDestinationType::PROXY;

    destNode->SetIndex(1, true);
    EXPECT_EQ(destNode->index_, 1);
    EXPECT_EQ(primaryNode->index_, 1);
}

/**
 * @tc.name: SetIndex002
 * @tc.desc: Branch: if (destType_ == NavDestinationType::PROXY && updatePrimary) { => false
 *                   } else if (proxyNode_) { => false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SetIndex002, TestSize.Level1)
{
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 1, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);
    destNode->proxyNode_ = nullptr;
    destNode->destType_ = NavDestinationType::DETAIL;

    destNode->SetIndex(2, true);
    EXPECT_EQ(destNode->index_, 2);
}

/**
 * @tc.name: SetIndex003
 * @tc.desc: Branch: if (destType_ == NavDestinationType::PROXY && updatePrimary) { => false
 *                   } else if (proxyNode_) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SetIndex003, TestSize.Level1)
{
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 1, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);
    auto proxyNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 2, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(proxyNode, nullptr);
    destNode->proxyNode_ = proxyNode;
    destNode->destType_ = NavDestinationType::DETAIL;

    destNode->SetIndex(1, true);
    EXPECT_EQ(destNode->index_, 1);
    EXPECT_EQ(proxyNode->index_, 1);
}

/**
 * @tc.name: SetCanReused001
 * @tc.desc: Branch: if (destType_ == NavDestinationType::PROXY) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SetCanReused001, TestSize.Level1)
{
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 1, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);
    ASSERT_TRUE(destNode->canReused_);
    auto primaryNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 2, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(primaryNode, nullptr);
    ASSERT_TRUE(primaryNode->canReused_);
    destNode->primaryNode_ = WeakPtr(primaryNode);
    destNode->destType_ = NavDestinationType::PROXY;

    destNode->SetCanReused(false);
    EXPECT_FALSE(destNode->canReused_);
    EXPECT_FALSE(primaryNode->canReused_);
}

/**
 * @tc.name: SetCanReused002
 * @tc.desc: Branch: if (destType_ == NavDestinationType::PROXY) { => false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SetCanReused002, TestSize.Level1)
{
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 1, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);
    ASSERT_TRUE(destNode->canReused_);
    auto primaryNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 2, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(primaryNode, nullptr);
    ASSERT_TRUE(primaryNode->canReused_);
    destNode->primaryNode_ = WeakPtr(primaryNode);
    destNode->destType_ = NavDestinationType::DETAIL;

    destNode->SetCanReused(false);
    EXPECT_FALSE(destNode->canReused_);
    EXPECT_TRUE(primaryNode->canReused_);
}

/**
 * @tc.name: GetCanReused001
 * @tc.desc: Branch: if (destType_ == NavDestinationType::PROXY) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, GetCanReused001, TestSize.Level1)
{
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 1, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);
    destNode->canReused_ = true;
    auto primaryNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 2, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(primaryNode, nullptr);
    primaryNode->canReused_ = false;
    destNode->primaryNode_ = WeakPtr(primaryNode);
    destNode->destType_ = NavDestinationType::PROXY;
    EXPECT_FALSE(destNode->GetCanReused());
}

/**
 * @tc.name: GetCanReused002
 * @tc.desc: Branch: if (destType_ == NavDestinationType::PROXY) { => false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, GetCanReused002, TestSize.Level1)
{
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 1, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);
    destNode->canReused_ = true;
    auto primaryNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 2, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(primaryNode, nullptr);
    primaryNode->canReused_ = false;
    destNode->primaryNode_ = WeakPtr(primaryNode);
    destNode->destType_ = NavDestinationType::DETAIL;
    EXPECT_TRUE(destNode->GetCanReused());
}

/**
 * @tc.name: GetNavDestinationMode001
 * @tc.desc: Branch: if (destType_ == NavDestinationType::PROXY) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, GetNavDestinationMode001, TestSize.Level1)
{
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 1, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);
    destNode->mode_ = NavDestinationMode::STANDARD;
    auto primaryNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 2, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(primaryNode, nullptr);
    primaryNode->mode_ = NavDestinationMode::DIALOG;
    destNode->primaryNode_ = WeakPtr(primaryNode);
    destNode->destType_ = NavDestinationType::PROXY;
    EXPECT_EQ(destNode->GetNavDestinationMode(), NavDestinationMode::DIALOG);
}

/**
 * @tc.name: GetNavDestinationMode002
 * @tc.desc: Branch: if (destType_ == NavDestinationType::PROXY) { => false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, GetNavDestinationMode002, TestSize.Level1)
{
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 1, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);
    destNode->mode_ = NavDestinationMode::STANDARD;
    auto primaryNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 2, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(primaryNode, nullptr);
    primaryNode->mode_ = NavDestinationMode::DIALOG;
    destNode->primaryNode_ = WeakPtr(primaryNode);
    destNode->destType_ = NavDestinationType::DETAIL;
    EXPECT_EQ(destNode->GetNavDestinationMode(), NavDestinationMode::STANDARD);
}

/**
 * @tc.name: SetSystemTransitionTest001
 * @tc.desc: Branch: if navDestinationTransitionDelegate_ == nullptr
 *           Expect: reset navDestinationTransitionDelegate_ to nullptr
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SetSystemTransitionTest001, TestSize.Level1)
{
    NavDestinationModelNG navdestinationModel;
    navdestinationModel.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navDestination = AceType::DynamicCast<NavDestinationGroupNode>(Referenced::Claim<FrameNode>(frameNode));
    ASSERT_NE(navDestination, nullptr);
    ASSERT_EQ(navDestination->navDestinationTransitionDelegate_, nullptr);
    NavDestinationTransitionDelegate mockDelegate = [](NavigationOperation operation, bool isEnter) {
        return std::nullopt;
    };
    navdestinationModel.SetCustomTransition(std::move(mockDelegate));
    ASSERT_NE(navDestination->navDestinationTransitionDelegate_, nullptr);
    navdestinationModel.SetSystemTransitionType(NavigationSystemTransitionType::DEFAULT);
    ASSERT_EQ(navDestination->navDestinationTransitionDelegate_, nullptr);
}

/**
 * @tc.name: CreateEmpty
 * @tc.desc: cover CreateEmpty
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, CreateEmpty001, TestSize.Level1)
{
    NavDestinationModelNG navdestinationModel;
    navdestinationModel.CreateEmpty();
    navdestinationModel.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    navdestinationModel.SetHideTitleBar(frameNode, false, false);
    navdestinationModel.SetHideBackButton(frameNode, false);
    navdestinationModel.SetBackgroundColor(Color::RED, false, nullptr);
    navdestinationModel.SetBackgroundColor(Color::RED, true, nullptr);
    navdestinationModel.SetBackgroundColor(frameNode, Color::RED, false, nullptr);
    navdestinationModel.SetBackgroundColor(frameNode, Color::RED, true, nullptr);
    NavigationTitleInfo param;
    param.hasSubTitle = true;
    param.hasMainTitle = true;
    navdestinationModel.ParseCommonTitle(frameNode, param);

    param.hasSubTitle = false;
    navdestinationModel.ParseCommonTitle(frameNode, param);

    param.hasMainTitle = false;
    navdestinationModel.ParseCommonTitle(frameNode, param);
    EXPECT_TRUE(!param.hasSubTitle && !param.hasMainTitle);
}

/**
 * @tc.name: ParseCommonTitle001
 * @tc.desc: Test NavDestinationGroupNodeTestNg and make the logic as follows:
 *               GetPrevTitleIsCustomValue return false
 *               hasMainTitle is false
 *               !hasSubTitle is false
 *               subTitle is false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, ParseCommonTitle001, TestSize.Level1)
{
    NavDestinationModelNG navDestinationModel;
    navDestinationModel.Create();
    auto* stack = ViewStackProcessor::GetInstance();
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto titleBarNode = AceType::MakeRefPtr<TitleBarNode>("TitleBarNode", 66, AceType::MakeRefPtr<TitleBarPattern>());
    navDestinationNode->titleBarNode_ = titleBarNode;
    // Make GetPrevTitleIsCustomValue return false
    navDestinationNode->propPrevTitleIsCustom_ = false;
    stack->Push(navDestinationNode);

    // Make sure hasMainTitle is false and !hasSubTitle is false
    NavigationTitleInfo param;
    param.hasSubTitle = true;
    param.hasMainTitle = false;
    EXPECT_FALSE(!param.hasSubTitle);
    EXPECT_FALSE(param.hasMainTitle);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navDestinationNodeTest = AceType::DynamicCast<NavDestinationGroupNode>(frameNode);
    ASSERT_NE(navDestinationNodeTest, nullptr);
    auto titleBarNodeTest = AceType::DynamicCast<TitleBarNode>(navDestinationNodeTest->GetTitleBarNode());
    ASSERT_NE(titleBarNodeTest, nullptr);
    // Make sure GetPrevTitleIsCustomValue return false
    EXPECT_FALSE(navDestinationNodeTest->GetPrevTitleIsCustomValue(false));
    ASSERT_EQ(AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle()), nullptr);
    navDestinationModel.ParseCommonTitle(frameNode, param);
    ASSERT_NE(AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle()), nullptr);
}

/**
 * @tc.name: ParseCommonTitle002
 * @tc.desc: Test NavDestinationGroupNodeTestNg and make the logic as follows:
 *               GetPrevTitleIsCustomValue return true
 *               HasTitleHeight return false
 *               hasMainTitle is true
 *               mainTitle is false
 *               !hasSubTitle is false
 *               subTitle is true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, ParseCommonTitle002, TestSize.Level1)
{
    NavDestinationModelNG navDestinationModel;
    navDestinationModel.Create();
    auto* stack = ViewStackProcessor::GetInstance();
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto titleBarNode = AceType::MakeRefPtr<TitleBarNode>("TitleBarNode", 66, AceType::MakeRefPtr<TitleBarPattern>());
    auto subTitle = FrameNode::CreateFrameNode("SubTitle", 36, AceType::MakeRefPtr<TextPattern>());
    titleBarNode->subtitle_ = subTitle;
    navDestinationNode->titleBarNode_ = titleBarNode;
    // Make GetPrevTitleIsCustomValue return true
    navDestinationNode->propPrevTitleIsCustom_ = true;
    stack->Push(navDestinationNode);

    // Make sure hasMainTitle is true and !hasSubTitle is false
    NavigationTitleInfo param;
    param.hasSubTitle = true;
    param.hasMainTitle = true;
    EXPECT_FALSE(!param.hasSubTitle);
    EXPECT_TRUE(param.hasMainTitle);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navDestinationNodeTest = AceType::DynamicCast<NavDestinationGroupNode>(frameNode);
    ASSERT_NE(navDestinationNodeTest, nullptr);
    auto titleBarNodeTest = AceType::DynamicCast<TitleBarNode>(navDestinationNodeTest->GetTitleBarNode());
    ASSERT_NE(titleBarNodeTest, nullptr);
    // Make sure GetPrevTitleIsCustomValue return true
    EXPECT_TRUE(navDestinationNodeTest->GetPrevTitleIsCustomValue(false));
    // Make sure HasTitleHeight return false
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    EXPECT_FALSE(titleBarLayoutProperty->HasTitleHeight());
    // Make sure mainTitle is false
    EXPECT_EQ(AceType::DynamicCast<FrameNode>(titleBarNode->GetTitle()), nullptr);
    // subTitle is true
    auto subTitleTest = AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle());
    navDestinationModel.ParseCommonTitle(frameNode, param);
    EXPECT_NE(AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle()), nullptr);
}

/**
 * @tc.name: ParseCommonTitle003
 * @tc.desc: Test NavDestinationGroupNodeTestNg and make the logic as follows:
 *               GetPrevTitleIsCustomValue return true
 *               HasTitleHeight return true
 *               hasMainTitle is true
 *               mainTitle is true
 *               !hasSubTitle is true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, ParseCommonTitle003, TestSize.Level1)
{
    NavDestinationModelNG navDestinationModel;
    navDestinationModel.Create();
    auto* stack = ViewStackProcessor::GetInstance();
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto titleBarNode = AceType::MakeRefPtr<TitleBarNode>("TitleBarNode", 66, AceType::MakeRefPtr<TitleBarPattern>());
    auto title = FrameNode::CreateFrameNode("SubTitle", 36, AceType::MakeRefPtr<TextPattern>());
    titleBarNode->title_ = title;
    // Make HasTitleHeight return true
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    titleBarLayoutProperty->propTitleHeight_ = NG::DOUBLE_LINE_TITLEBAR_HEIGHT;
    navDestinationNode->titleBarNode_ = titleBarNode;
    // Make GetPrevTitleIsCustomValue return true
    navDestinationNode->propPrevTitleIsCustom_ = true;
    stack->Push(navDestinationNode);

    // Make sure hasMainTitle is true and !hasSubTitle is true
    NavigationTitleInfo param;
    param.hasSubTitle = false;
    param.hasMainTitle = true;
    EXPECT_TRUE(!param.hasSubTitle);
    EXPECT_TRUE(param.hasMainTitle);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navDestinationNodeTest = AceType::DynamicCast<NavDestinationGroupNode>(frameNode);
    ASSERT_NE(navDestinationNodeTest, nullptr);
    auto titleBarNodeTest = AceType::DynamicCast<TitleBarNode>(navDestinationNodeTest->GetTitleBarNode());
    ASSERT_NE(titleBarNodeTest, nullptr);
    // Make sure GetPrevTitleIsCustomValue return true
    EXPECT_TRUE(navDestinationNodeTest->GetPrevTitleIsCustomValue(false));
    // Make sure HasTitleHeight return true
    auto titleBarLayoutPropertyTest = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    EXPECT_TRUE(titleBarLayoutPropertyTest->HasTitleHeight());
    // Make sure mainTitle is true
    navDestinationModel.ParseCommonTitle(frameNode, param);
    EXPECT_NE(AceType::DynamicCast<FrameNode>(titleBarNode->GetTitle()), nullptr);
}

/**
 * @tc.name: SetMenuItems001
 * @tc.desc: Test SetMenuItems function.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SetMenuItems001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. initialize parameters.
     */
    NavDestinationModelNG navDestinationModel;
    navDestinationModel.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navDestinationGroupNode = AceType::DynamicCast<NavDestinationGroupNode>(frameNode);
    ASSERT_NE(navDestinationGroupNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navDestinationGroupNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    ASSERT_NE(titleBarLayoutProperty, nullptr);

    NG::BarItem bar;
    std::vector<NG::BarItem> barItems;
    barItems.push_back(bar);

    /**
     * @tc.steps: step2. Call SetMenuItems when UpdatePrevMenuIsCustom is true.
     */
    navDestinationGroupNode->UpdatePrevMenuIsCustom(true);
    navDestinationModel.SetMenuItems(frameNode, std::move(barItems));
    EXPECT_FALSE(navDestinationGroupNode->GetPrevMenuIsCustomValue(false));
    EXPECT_EQ(navDestinationGroupNode->GetMenuNodeOperationValue(), ChildNodeOperation::REPLACE);

    /**
     * @tc.steps: step3. Call SetMenuItems when UpdatePrevMenuIsCustom is false.
     * and navDestinationGroupNode has no menu
     */
    navDestinationGroupNode->UpdatePrevMenuIsCustom(false);
    navDestinationModel.SetMenuItems(frameNode, std::move(barItems));
    EXPECT_FALSE(navDestinationGroupNode->GetPrevMenuIsCustomValue(false));
    EXPECT_EQ(navDestinationGroupNode->GetMenuNodeOperationValue(), ChildNodeOperation::ADD);

    /**
     * @tc.steps: step4. Call SetMenuItems when UpdatePrevMenuIsCustom is false
     * and navDestinationGroupNode has menu
     */
    navDestinationGroupNode->UpdatePrevMenuIsCustom(false);
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto menuNode = AceType::MakeRefPtr<FrameNode>(TITLE_BAR_NODE_MENU, nodeId, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuNode, nullptr);
    navDestinationGroupNode->SetMenu(menuNode);
    navDestinationModel.SetMenuItems(frameNode, std::move(barItems));
    EXPECT_FALSE(navDestinationGroupNode->GetPrevMenuIsCustomValue(false));
    EXPECT_EQ(navDestinationGroupNode->GetMenuNodeOperationValue(), ChildNodeOperation::REPLACE);
}

/**
 * @tc.name: SetCustomTitle001
 * @tc.desc: Test NavDestinationGroupNodeTestNg and make the logic as follows:
 *               GetPrevTitleIsCustomValue return false
 *               currentTitle is false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SetCustomTitle001, TestSize.Level1)
{
    NavDestinationModelNG navDestinationModel;
    navDestinationModel.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navDestinationNode = AceType::DynamicCast<NavDestinationGroupNode>(frameNode);
    ASSERT_NE(navDestinationNode, nullptr);
    // Make GetPrevTitleIsCustomValue return false
    navDestinationNode->propPrevTitleIsCustom_ = false;

    auto customNode = FrameNode::CreateFrameNode("Title", 99, AceType::MakeRefPtr<CustomNodePattern>());
    EXPECT_NE(customNode, nullptr);
    auto titleBarNode = AceType::DynamicCast<TitleBarNode>(navDestinationNode->GetTitleBarNode());
    ASSERT_NE(titleBarNode, nullptr);
    // Make sure GetPrevTitleIsCustomValue return false
    EXPECT_FALSE(navDestinationNode->GetPrevTitleIsCustomValue(false));
    // Make sure currentTitle is false
    EXPECT_EQ(titleBarNode->GetTitle(), nullptr);
    navDestinationModel.SetCustomTitle(frameNode, customNode);
}

/**
 * @tc.name: SetCustomTitle002
 * @tc.desc: Test NavDestinationGroupNodeTestNg and make the logic as follows:
 *               GetPrevTitleIsCustomValue return true
 *               currentTitle is true
 *               GetId is not GetId
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SetCustomTitle002, TestSize.Level1)
{
    NavDestinationModelNG navDestinationModel;
    navDestinationModel.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navDestinationNode = AceType::DynamicCast<NavDestinationGroupNode>(frameNode);
    ASSERT_NE(navDestinationNode, nullptr);
    // Make GetPrevTitleIsCustomValue return true
    navDestinationNode->propPrevTitleIsCustom_ = true;
    // Make currentTitle true
    auto titleBarNode = AceType::MakeRefPtr<TitleBarNode>("TitleBarNode", 66, AceType::MakeRefPtr<TitleBarPattern>());
    auto title = FrameNode::CreateFrameNode("Title", 36, AceType::MakeRefPtr<TextPattern>());
    titleBarNode->title_ = title;
    navDestinationNode->titleBarNode_ = titleBarNode;

    auto customNode = FrameNode::CreateFrameNode("Title", 99, AceType::MakeRefPtr<CustomNodePattern>());
    EXPECT_NE(customNode, nullptr);
    auto titleBarNodeTest = AceType::DynamicCast<TitleBarNode>(navDestinationNode->GetTitleBarNode());
    ASSERT_NE(titleBarNodeTest, nullptr);
    // Make sure GetPrevTitleIsCustomValue return true
    EXPECT_TRUE(navDestinationNode->GetPrevTitleIsCustomValue(false));
    // Make sure currentTitle is true
    auto currentTitle = titleBarNodeTest->GetTitle();
    EXPECT_NE(currentTitle, nullptr);
    // Make sure GetId is not GetId
    EXPECT_NE(currentTitle->GetId(), customNode->GetId());
    navDestinationModel.SetCustomTitle(frameNode, customNode);
}

/**
 * @tc.name: SetCustomTitle003
 * @tc.desc: Test NavDestinationGroupNodeTestNg and make the logic as follows:
 *               GetPrevTitleIsCustomValue return true
 *               currentTitle is true
 *               GetId is GetId
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SetCustomTitle003, TestSize.Level1)
{
    NavDestinationModelNG navDestinationModel;
    navDestinationModel.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    auto navDestinationNode = AceType::DynamicCast<NavDestinationGroupNode>(frameNode);
    ASSERT_NE(navDestinationNode, nullptr);
    // Make GetPrevTitleIsCustomValue return true
    navDestinationNode->propPrevTitleIsCustom_ = true;
    // Make currentTitle true
    auto titleBarNode = AceType::MakeRefPtr<TitleBarNode>("TitleBarNode", 66, AceType::MakeRefPtr<TitleBarPattern>());
    auto title = FrameNode::CreateFrameNode("Title", 36, AceType::MakeRefPtr<TextPattern>());
    titleBarNode->title_ = title;
    navDestinationNode->titleBarNode_ = titleBarNode;

    auto titleBarNodeTest = AceType::DynamicCast<TitleBarNode>(navDestinationNode->GetTitleBarNode());
    ASSERT_NE(titleBarNodeTest, nullptr);
    // Make sure GetPrevTitleIsCustomValue return true
    EXPECT_TRUE(navDestinationNode->GetPrevTitleIsCustomValue(false));
    // Make sure currentTitle is true
    auto currentTitle = titleBarNodeTest->GetTitle();
    EXPECT_NE(currentTitle, nullptr);
    // Make sure GetId is GetId
    EXPECT_EQ(currentTitle->GetId(), title->GetId());
    navDestinationModel.SetCustomTitle(frameNode, title);
}

/**
 * @tc.name: DoTransitionTest001
 * @tc.desc: Branch: if navDestinationTransitionDelegate_ == nullptr && systemTransitionType is one of
 *                   FADE, EXPLODE, SLIDE_RIGHT, SLIDE_BOTTOM
 *           Expect: do system-transition and return animationId
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoTransitionTest001, TestSize.Level1)
{
    NavDestinationModelNG navdestinationModel;
    navdestinationModel.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navDestination = AceType::DynamicCast<NavDestinationGroupNode>(Referenced::Claim<FrameNode>(frameNode));
    ASSERT_NE(navDestination, nullptr);
    auto navigationNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_EQ(navigationNode->animationId_, 0);
    SetNavigationToNavDestination(navDestination, navigationNode);
    ASSERT_EQ(navDestination->navDestinationTransitionDelegate_, nullptr);
    navdestinationModel.SetSystemTransitionType(NavigationSystemTransitionType::FADE);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::PUSH, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::PUSH, false), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::POP, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::POP, false), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::REPLACE, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::REPLACE, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navigationNode->animationId_, TRANSITION_COMBINATIONS * 1);
    navdestinationModel.SetSystemTransitionType(NavigationSystemTransitionType::EXPLODE);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::PUSH, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::PUSH, false), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::POP, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::POP, false), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::REPLACE, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::REPLACE, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navigationNode->animationId_, TRANSITION_COMBINATIONS * 2);
    navdestinationModel.SetSystemTransitionType(NavigationSystemTransitionType::SLIDE_BOTTOM);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::PUSH, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::PUSH, false), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::POP, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::POP, false), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::REPLACE, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::REPLACE, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navigationNode->animationId_, TRANSITION_COMBINATIONS * 3);
    navdestinationModel.SetSystemTransitionType(NavigationSystemTransitionType::SLIDE_RIGHT);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::PUSH, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::PUSH, false), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::POP, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::POP, false), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::REPLACE, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::REPLACE, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navigationNode->animationId_, TRANSITION_COMBINATIONS * 4);
}

/**
 * @tc.name: DoTransitionTest002
 * @tc.desc: Branch: if navDestinationTransitionDelegate_ == nullptr && systemTransitionType is NOT one of
 *                   FADE, EXPLODE, SLIDE_RIGHT, SLIDE_BOTTOM
 *           Expect: do default animation and return INVALID_ANIMATION_ID
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoTransitionTest002, TestSize.Level1)
{
    NavDestinationModelNG navdestinationModel;
    navdestinationModel.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navDestination = AceType::DynamicCast<NavDestinationGroupNode>(Referenced::Claim<FrameNode>(frameNode));
    ASSERT_NE(navDestination, nullptr);
    auto navigationNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_EQ(navigationNode->animationId_, 0);
    SetNavigationToNavDestination(navDestination, navigationNode);
    ASSERT_EQ(navDestination->navDestinationTransitionDelegate_, nullptr);
    navdestinationModel.SetSystemTransitionType(NavigationSystemTransitionType::NONE);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::PUSH, true), INVALID_ANIMATION_ID);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::PUSH, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::POP, true), INVALID_ANIMATION_ID);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::POP, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::REPLACE, true), INVALID_ANIMATION_ID);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::REPLACE, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navigationNode->animationId_, 0);
}

/**
 * @tc.name: DoTransitionTest003
 * @tc.desc: Branch: if navDestinationTransitionDelegate_ != nullptr && navDestinationTransitionDelegate return array
 *           Expect: do custom transition accordingly and return animationId
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoTransitionTest003, TestSize.Level1)
{
    NavDestinationModelNG navdestinationModel;
    navdestinationModel.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navDestination = AceType::DynamicCast<NavDestinationGroupNode>(Referenced::Claim<FrameNode>(frameNode));
    ASSERT_NE(navDestination, nullptr);
    auto navigationNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_EQ(navigationNode->animationId_, 0);
    SetNavigationToNavDestination(navDestination, navigationNode);
    ASSERT_EQ(navDestination->navDestinationTransitionDelegate_, nullptr);
    NavDestinationTransitionDelegate mockDelegate = [](NavigationOperation operation, bool isEnter) {
        return std::vector<NavDestinationTransition>();
    };
    navdestinationModel.SetCustomTransition(std::move(mockDelegate));
    ASSERT_NE(navDestination->navDestinationTransitionDelegate_, nullptr);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::PUSH, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::PUSH, false), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::POP, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::POP, false), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::REPLACE, true), INVALID_ANIMATION_ID);
    ASSERT_NE(navDestination->DoTransition(NavigationOperation::REPLACE, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navigationNode->animationId_, TRANSITION_COMBINATIONS);
}

/**
 * @tc.name: DoTransitionTest004
 * @tc.desc: Branch: if navDestinationTransitionDelegate_ != nullptr && navDestinationTransitionDelegate return nullopt
 *           Expect: do system-default transition accordingly and return INVALID_ANIMATION_ID
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoTransitionTest004, TestSize.Level1)
{
    NavDestinationModelNG navdestinationModel;
    navdestinationModel.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navDestination = AceType::DynamicCast<NavDestinationGroupNode>(Referenced::Claim<FrameNode>(frameNode));
    ASSERT_NE(navDestination, nullptr);
    auto navigationNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_EQ(navigationNode->animationId_, 0);
    SetNavigationToNavDestination(navDestination, navigationNode);
    ASSERT_EQ(navDestination->navDestinationTransitionDelegate_, nullptr);
    NavDestinationTransitionDelegate mockDelegate = [](NavigationOperation operation, bool isEnter) {
        return std::nullopt;
    };
    navdestinationModel.SetCustomTransition(std::move(mockDelegate));
    ASSERT_NE(navDestination->navDestinationTransitionDelegate_, nullptr);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::PUSH, true), INVALID_ANIMATION_ID);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::PUSH, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::POP, true), INVALID_ANIMATION_ID);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::POP, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::REPLACE, true), INVALID_ANIMATION_ID);
    ASSERT_EQ(navDestination->DoTransition(NavigationOperation::REPLACE, false), INVALID_ANIMATION_ID);
    ASSERT_EQ(navigationNode->animationId_, 0);
}

/**
 * @tc.name: DoSystemFadeTransition001
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = false
 *           Condition: !inCurrentStack_ = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemFadeTransition001, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = true;
    auto eventHub = navDestinationNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);

    navDestinationNode->DoSystemFadeTransition(true);
    EXPECT_TRUE(eventHub->enabled_);
}

/**
 * @tc.name: DoSystemFadeTransition002
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = false
 *           Condition: !inCurrentStack_ = true, eventHub = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemFadeTransition002, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = false;
    navDestinationNode->eventHub_ = nullptr;
    auto navDestinationPattern = navDestinationNode->GetPattern<NavDestinationPattern>();
    navDestinationNode->pattern_ = nullptr;

    navDestinationNode->DoSystemFadeTransition(true);
    EXPECT_EQ(navDestinationNode->GetEventHub<EventHub>(), nullptr);
    navDestinationNode->pattern_ = navDestinationPattern;
}

/**
 * @tc.name: DoSystemFadeTransition003
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = true
 *           Condition: !inCurrentStack_ = true, eventHub = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemFadeTransition003, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = false;
    auto eventHub = navDestinationNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);

    navDestinationNode->DoSystemFadeTransition(true);
    EXPECT_FALSE(eventHub->enabled_);
}

/**
 * @tc.name: DoSystemSlideTransition001
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = false
 *           Condition: !inCurrentStack_ = false
 *           Branch: if ((operation == NavigationOperation::POP) ^ isEnter) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemSlideTransition001, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = true;
    auto eventHub = navDestinationNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->SetActualForegroundColor(Color::RED);

    navDestinationNode->DoSystemSlideTransition(NavigationOperation::POP, true);
    EXPECT_TRUE(eventHub->enabled_);
    EXPECT_EQ(navDestinationRenderContext->actualForegroundColor_, Color::TRANSPARENT);
}

/**
 * @tc.name: DoSystemSlideTransition002
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = false
 *           Condition: !inCurrentStack_ = true, eventHub = false
 *           Branch: if ((operation == NavigationOperation::POP) ^ isEnter) = true
 *           Branch: if (!isEnter) = false
 *           Branch: if (!isEnter) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemSlideTransition002, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = false;
    navDestinationNode->eventHub_ = nullptr;
    auto navDestinationPattern = navDestinationNode->GetPattern<NavDestinationPattern>();
    navDestinationNode->pattern_ = nullptr;
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->translateXY_ = AceType::MakeRefPtr<AnimatablePropertyOffsetF>(OffsetF(100.0f, 60.0f));

    navDestinationNode->DoSystemSlideTransition(NavigationOperation::PUSH, true);
    EXPECT_EQ(navDestinationNode->GetEventHub<EventHub>(), nullptr);
    EXPECT_EQ(navDestinationRenderContext->GetTranslateXYProperty().GetX(), 0.0f);
    EXPECT_EQ(navDestinationRenderContext->GetTranslateXYProperty().GetY(), 0.0f);
    navDestinationNode->pattern_ = navDestinationPattern;
}

/**
 * @tc.name: DoSystemSlideTransition003
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = true
 *           Condition: !inCurrentStack_ = true, eventHub = true
 *           Branch: if ((operation == NavigationOperation::POP) ^ isEnter) = true
 *           Branch: if (!isEnter) = true
 *           Branch: if (!isEnter) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemSlideTransition003, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = false;
    auto eventHub = navDestinationNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->translateXY_ = AceType::MakeRefPtr<AnimatablePropertyOffsetF>(OffsetF(100.0f, 60.0f));
    navDestinationNode->systemTransitionType_ = NavigationSystemTransitionType::SLIDE_RIGHT;
    navDestinationNode->GetRenderContext()->UpdatePaintRect(RectF{0.0f, 0.0f, 200.0f, 100.0f});

    navDestinationNode->DoSystemSlideTransition(NavigationOperation::POP, false);
    EXPECT_FALSE(eventHub->enabled_);
    EXPECT_EQ(navDestinationRenderContext->GetTranslateXYProperty().GetX(), 0.0f);
    EXPECT_EQ(navDestinationRenderContext->GetTranslateXYProperty().GetY(), 0.0f);
}

/**
 * @tc.name: DoSystemEnterExplodeTransition001
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = false
 *           Condition: !inCurrentStack_ = false
 *           Branch: if (operation == NavigationOperation::POP) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemEnterExplodeTransition001, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = true;
    auto eventHub = navDestinationNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->SetActualForegroundColor(Color::RED);

    navDestinationNode->DoSystemEnterExplodeTransition(NavigationOperation::PUSH);
    EXPECT_TRUE(eventHub->enabled_);
    EXPECT_EQ(navDestinationRenderContext->actualForegroundColor_, Color::RED);
}

/**
 * @tc.name: DoSystemEnterExplodeTransition002
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = false
 *           Condition: !inCurrentStack_ = true, eventHub = false
 *           Branch: if (operation == NavigationOperation::POP) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemEnterExplodeTransition002, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = false;
    navDestinationNode->eventHub_ = nullptr;
    auto navDestinationPattern = navDestinationNode->GetPattern<NavDestinationPattern>();
    navDestinationNode->pattern_ = nullptr;
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->SetActualForegroundColor(Color::RED);

    navDestinationNode->DoSystemEnterExplodeTransition(NavigationOperation::PUSH);
    EXPECT_EQ(navDestinationNode->GetEventHub<EventHub>(), nullptr);
    EXPECT_EQ(navDestinationRenderContext->actualForegroundColor_, Color::RED);
    navDestinationNode->pattern_ = navDestinationPattern;
}

/**
 * @tc.name: DoSystemEnterExplodeTransition003
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = true
 *           Condition: !inCurrentStack_ = true, eventHub = true
 *           Branch: if (operation == NavigationOperation::POP) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemEnterExplodeTransition003, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = false;
    auto eventHub = navDestinationNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->SetActualForegroundColor(Color::RED);

    navDestinationNode->DoSystemEnterExplodeTransition(NavigationOperation::POP);
    EXPECT_FALSE(eventHub->enabled_);
    EXPECT_EQ(navDestinationRenderContext->actualForegroundColor_, Color::TRANSPARENT);
}

/**
 * @tc.name: DoSystemExitExplodeTransition001
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = false
 *           Condition: !inCurrentStack_ = false
 *           Branch: if (operation == NavigationOperation::POP) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemExitExplodeTransition001, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = true;
    auto eventHub = navDestinationNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->SetActualForegroundColor(Color::RED);

    navDestinationNode->DoSystemExitExplodeTransition(NavigationOperation::PUSH);
    EXPECT_TRUE(eventHub->enabled_);
    EXPECT_EQ(navDestinationRenderContext->actualForegroundColor_, Color::TRANSPARENT);
}

/**
 * @tc.name: DoSystemExitExplodeTransition002
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = false
 *           Condition: !inCurrentStack_ = true, eventHub = false
 *           Branch: if (operation == NavigationOperation::POP) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemExitExplodeTransition002, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = false;
    navDestinationNode->eventHub_ = nullptr;
    auto navDestinationPattern = navDestinationNode->GetPattern<NavDestinationPattern>();
    navDestinationNode->pattern_ = nullptr;
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->SetActualForegroundColor(Color::RED);

    navDestinationNode->DoSystemExitExplodeTransition(NavigationOperation::POP);
    EXPECT_EQ(navDestinationNode->GetEventHub<EventHub>(), nullptr);
    EXPECT_EQ(navDestinationRenderContext->actualForegroundColor_, Color::RED);
    navDestinationNode->pattern_ = navDestinationPattern;
}

/**
 * @tc.name: DoSystemExitExplodeTransition003
 * @tc.desc: Branch: if (!inCurrentStack_ && eventHub) = true
 *           Condition: !inCurrentStack_ = true, eventHub = true
 *           Branch: if (operation == NavigationOperation::POP) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoSystemExitExplodeTransition003, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = false;
    auto eventHub = navDestinationNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->SetActualForegroundColor(Color::RED);

    navDestinationNode->DoSystemExitExplodeTransition(NavigationOperation::PUSH);
    EXPECT_FALSE(eventHub->enabled_);
    EXPECT_EQ(navDestinationRenderContext->actualForegroundColor_, Color::TRANSPARENT);
}

/**
 * @tc.name: StartCustomTransitionAnimation001
 * @tc.desc: Branch: if (!hasResetProperties && isEnter) = false
 *           Condition: !hasResetProperties = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, StartCustomTransitionAnimation001, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = true;
    NavDestinationTransition navDestinationTransition;
    navDestinationTransition.event = []() { };
    navDestinationTransition.onTransitionEnd = []() { };
    navDestinationTransition.duration = 100.0f;
    navDestinationTransition.delay = 100.0f;
    navDestinationTransition.curve = Curves::EASE_IN_OUT;
    bool hasResetProperties = true;

    navDestinationNode->StartCustomTransitionAnimation(navDestinationTransition, false, hasResetProperties, 100);
    EXPECT_TRUE(hasResetProperties);
}

/**
 * @tc.name: StartCustomTransitionAnimation002
 * @tc.desc: Branch: if (!hasResetProperties && isEnter) = false
 *           Condition: !hasResetProperties = true, isEnter = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, StartCustomTransitionAnimation002, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = true;
    NavDestinationTransition navDestinationTransition;
    navDestinationTransition.event = []() { };
    navDestinationTransition.onTransitionEnd = []() { };
    navDestinationTransition.duration = 100.0f;
    navDestinationTransition.delay = 100.0f;
    navDestinationTransition.curve = Curves::EASE_IN_OUT;
    bool hasResetProperties = false;

    navDestinationNode->StartCustomTransitionAnimation(navDestinationTransition, false, hasResetProperties, 100);
    EXPECT_FALSE(hasResetProperties);
}

/**
 * @tc.name: StartCustomTransitionAnimation003
 * @tc.desc: Branch: if (!hasResetProperties && isEnter) = true
 *           Condition: !hasResetProperties = true, isEnter = true
 *           Branch: if (navigation) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, StartCustomTransitionAnimation003, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->inCurrentStack_ = true;
    NavDestinationTransition navDestinationTransition;
    navDestinationTransition.event = []() { };
    navDestinationTransition.onTransitionEnd = []() { };
    navDestinationTransition.duration = 100.0f;
    navDestinationTransition.delay = 100.0f;
    navDestinationTransition.curve = Curves::EASE_IN_OUT;
    bool hasResetProperties = false;

    navDestinationNode->StartCustomTransitionAnimation(navDestinationTransition, true, hasResetProperties, 100);
    EXPECT_TRUE(hasResetProperties);
    auto navDestinationPattern = navDestinationNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    EXPECT_EQ(navDestinationPattern->GetNavigationNode(), nullptr);
}

/**
 * @tc.name: StartCustomTransitionAnimation004
 * @tc.desc: Branch: if (!hasResetProperties && isEnter) = true
 *           Condition: !hasResetProperties = true, isEnter = true
 *           Branch: if (navigation) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, StartCustomTransitionAnimation004, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto navDestinationPattern = navDestinationNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    navDestinationPattern->navigationNode_ = AceType::WeakClaim(Referenced::RawPtr(navigationNode));
    navDestinationNode->inCurrentStack_ = true;
    NavDestinationTransition navDestinationTransition;
    navDestinationTransition.event = []() { };
    navDestinationTransition.onTransitionEnd = []() { };
    navDestinationTransition.duration = 100.0f;
    navDestinationTransition.delay = 100.0f;
    navDestinationTransition.curve = Curves::EASE_IN_OUT;
    bool hasResetProperties = false;
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->translateXY_ = AceType::MakeRefPtr<AnimatablePropertyOffsetF>(OffsetF(100.0f, 60.0f));

    navDestinationNode->StartCustomTransitionAnimation(navDestinationTransition, true, hasResetProperties, 100);
    EXPECT_TRUE(hasResetProperties);
    EXPECT_EQ(navDestinationRenderContext->GetTranslateXYProperty().GetX(), 0.0f);
    EXPECT_EQ(navDestinationRenderContext->GetTranslateXYProperty().GetY(), 0.0f);
}

/**
 * @tc.name: BuildTransitionFinishCallback001
 * @tc.desc: Branch: if (!hasResetProperties && isEnter) = false
 *           Condition: !hasResetProperties = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, BuildTransitionFinishCallback001, TestSize.Level1)
{
#ifdef ACE_HOST_PRODUCT
    GTEST_SKIP() << "host: transition callback env difference";
#endif
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->SetIsOnAnimation(true);
    navDestinationNode->SetInCurrentStack(true);
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->UpdateTranslateInXY(OffsetF(100.0f, 60.0f));
    navDestinationNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);

    auto finish = navDestinationNode->BuildTransitionFinishCallback(false, false, nullptr);
    finish();
    EXPECT_EQ(navDestinationRenderContext->GetTranslateXYProperty().GetX(), 100.0f);
    EXPECT_EQ(navDestinationRenderContext->GetTranslateXYProperty().GetY(), 60.0f);
    EXPECT_FALSE(navDestinationNode->isOnAnimation_);
}

/**
 * @tc.name: BuildTransitionFinishCallback002
 * @tc.desc: Branch: if (extraOption) = true
 *           Branch: if (animationId != navDestination->GetAnimationId()) = false
 *           Branch: if (isSystemTransition) = true
 *           Branch: if (!navDestination->SetInCurrentStack()) = false
 *           Branch: if (navDestination->HasStandardBefore()) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, BuildTransitionFinishCallback002, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto navDestinationPattern = navDestinationNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    navDestinationPattern->navigationNode_ = AceType::WeakClaim(Referenced::RawPtr(navigationNode));
    navDestinationNode->index_ = 0;
    navigationNode->lastStandardIndex_ = 1;
    navDestinationNode->SetIsOnAnimation(true);
    navDestinationNode->SetInCurrentStack(true);
    auto navDestinationRenderContext = AceType::DynamicCast<MockRenderContext>(navDestinationNode->GetRenderContext());
    ASSERT_NE(navDestinationRenderContext, nullptr);
    navDestinationRenderContext->translateXY_ = AceType::MakeRefPtr<AnimatablePropertyOffsetF>(OffsetF(100.0f, 60.0f));
    navDestinationNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);

    bool extraOptionCalled = false;
    auto extraOption = [&extraOptionCalled] () {
        extraOptionCalled = true;
    };
    auto finish = navDestinationNode->BuildTransitionFinishCallback(false, true, extraOption);
    finish();
    EXPECT_TRUE(extraOptionCalled);
    EXPECT_EQ(navDestinationRenderContext->GetTranslateXYProperty().GetX(), 0.0f);
    EXPECT_EQ(navDestinationRenderContext->GetTranslateXYProperty().GetY(), 0.0f);
    EXPECT_EQ(navDestinationNode->GetLayoutProperty()->GetVisibility(), VisibleType::INVISIBLE);
    EXPECT_FALSE(navDestinationNode->isOnAnimation_);
}

/**
 * @tc.name: BuildTransitionFinishCallback003
 * @tc.desc: Branch: if (animationId != navDestination->GetAnimationId()) = false
 *           Branch: if (!navDestination->SetInCurrentStack()) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, BuildTransitionFinishCallback003, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto navDestinationPattern = navDestinationNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    navDestinationPattern->navigationNode_ = AceType::WeakClaim(Referenced::RawPtr(navigationNode));
    navDestinationNode->index_ = 0;
    navigationNode->lastStandardIndex_ = 1;
    navDestinationNode->SetInCurrentStack(false);
    navDestinationNode->SetIsOnAnimation(true);

    auto finish = navDestinationNode->BuildTransitionFinishCallback(false, true, [] () {});
    finish();
    EXPECT_TRUE(navDestinationNode->isOnAnimation_);
}

/**
 * @tc.name: ToJsonValue001
 * @tc.desc: Branch: if (filter.IsFastFilter()) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, ToJsonValue001, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });

    std::unique_ptr<JsonValue> info = JsonUtil::Create(true);
    InspectorFilter filter;
    filter.filterFixed = 1;
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("mode"), "");
}

/**
 * @tc.name: ToJsonValue002
 * @tc.desc: Branch: if (filter.IsFastFilter()) = false
 *           Branch: if (titleBarNode) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, ToJsonValue002, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    navDestinationNode->titleBarNode_ = titleBarNode;
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->propContent_ = u"MainPage";
    titleBarNode->title_ = textNode;

    std::unique_ptr<JsonValue> info = JsonUtil::Create(true);
    InspectorFilter filter;
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("title"), "MainPage");
}

/**
 * @tc.name: ToJsonValue003
 * @tc.desc: Branch: if (filter.IsFastFilter()) = false
 *           Branch: if (titleBarNode) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, ToJsonValue003, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });

    std::unique_ptr<JsonValue> info = JsonUtil::Create(true);
    InspectorFilter filter;
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("title"), "");
}

/**
 * @tc.name: TransitionTypeToString001
 * @tc.desc: Branch: case NavigationSystemTransitionType::NONE = true
 *           Branch: case NavigationSystemTransitionType::TITLE = true
 *           Branch: case NavigationSystemTransitionType::CONTENT = true
 *           Branch: case NavigationSystemTransitionType::FADE = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, TransitionTypeToString001, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->systemTransitionType_ = NavigationSystemTransitionType::NONE;

    std::unique_ptr<JsonValue> info = JsonUtil::Create(true);
    InspectorFilter filter;
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("systemTransition"), "NavigationSystemTransitionType.NONE");

    navDestinationNode->systemTransitionType_ = NavigationSystemTransitionType::TITLE;

    info = JsonUtil::Create(true);
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("systemTransition"), "NavigationSystemTransitionType.TITLE");

    navDestinationNode->systemTransitionType_ = NavigationSystemTransitionType::CONTENT;

    info = JsonUtil::Create(true);
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("systemTransition"), "NavigationSystemTransitionType.CONTENT");

    navDestinationNode->systemTransitionType_ = NavigationSystemTransitionType::FADE;

    info = JsonUtil::Create(true);
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("systemTransition"), "NavigationSystemTransitionType.FADE");
}

/**
 * @tc.name: TransitionTypeToString002
 * @tc.desc: Branch: case NavigationSystemTransitionType::EXPLODE = true
 *           Branch: case NavigationSystemTransitionType::SLIDE_RIGHT = true
 *           Branch: case NavigationSystemTransitionType::SLIDE_BOTTOM = true
 *           Branch: default = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, TransitionTypeToString002, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->systemTransitionType_ = NavigationSystemTransitionType::EXPLODE;

    std::unique_ptr<JsonValue> info = JsonUtil::Create(true);
    InspectorFilter filter;
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("systemTransition"), "NavigationSystemTransitionType.EXPLODE");

    navDestinationNode->systemTransitionType_ = NavigationSystemTransitionType::SLIDE_RIGHT;

    info = JsonUtil::Create(true);
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("systemTransition"), "NavigationSystemTransitionType.SLIDE_RIGHT");

    navDestinationNode->systemTransitionType_ = NavigationSystemTransitionType::SLIDE_BOTTOM;

    info = JsonUtil::Create(true);
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("systemTransition"), "NavigationSystemTransitionType.SLIDE_BOTTOM");

    navDestinationNode->systemTransitionType_ = NavigationSystemTransitionType(-1);

    info = JsonUtil::Create(true);
    navDestinationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("systemTransition"), "NavigationSystemTransitionType.DEFAULT");
}

/**
 * @tc.name: CheckTransitionPop001
 * @tc.desc: Branch: if (IsCacheNode()) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, CheckTransitionPop001, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->isCacheNode_ = true;

    bool ret = navDestinationNode->CheckTransitionPop(1);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: CheckTransitionPop002
 * @tc.desc: Branch: if (IsCacheNode()) = false
 *           Branch: if (animationId_ != animationId) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, CheckTransitionPop002, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->isCacheNode_ = false;
    navDestinationNode->animationId_ = 0;

    bool ret = navDestinationNode->CheckTransitionPop(1);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: CheckTransitionPop003
 * @tc.desc: Branch: if (IsCacheNode()) = false
 *           Branch: if (animationId_ != animationId) = false
 *           Branch: if (GetTransitionType() != PageTransitionType::EXIT_POP) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, CheckTransitionPop003, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->isCacheNode_ = false;
    navDestinationNode->animationId_ = 1;
    navDestinationNode->transitionType_ = PageTransitionType::ENTER;

    bool ret = navDestinationNode->CheckTransitionPop(1);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: CheckTransitionPop004
 * @tc.desc: Branch: if (IsCacheNode()) = false
 *           Branch: if (animationId_ != animationId) = false
 *           Branch: if (GetTransitionType() != PageTransitionType::EXIT_POP) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, CheckTransitionPop004, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->isCacheNode_ = false;
    navDestinationNode->animationId_ = 1;
    navDestinationNode->transitionType_ = PageTransitionType::EXIT_POP;

    bool ret = navDestinationNode->CheckTransitionPop(1);
    EXPECT_TRUE(ret);
}

/**
 * @tc.name: DoCustomTransition001
 * @tc.desc: Branch: if (!delegate) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoCustomTransition001, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->navDestinationTransitionDelegate_ = nullptr;

    int32_t ret = navDestinationNode->DoCustomTransition(NavigationOperation::PUSH, false);
    EXPECT_EQ(ret, -1);
}

/**
 * @tc.name: DoCustomTransition002
 * @tc.desc: Branch: if (!delegate) = false
 *           Branch: if (!inCurrentStack_ && eventHub) = false
 *           Condition: !inCurrentStack_ = false
 *           Branch: if (!allTransitions.has_value()) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoCustomTransition002, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->navDestinationTransitionDelegate_ = [](NavigationOperation operation, bool isEnter) {
        return std::nullopt;
    };
    navDestinationNode->inCurrentStack_ = true;
    auto navDestinationEventHub = navDestinationNode->GetEventHub<EventHub>();
    ASSERT_NE(navDestinationEventHub, nullptr);
    navDestinationEventHub->SetEnabledInternal(true);

    int32_t ret = navDestinationNode->DoCustomTransition(NavigationOperation::PUSH, false);
    EXPECT_EQ(ret, -1);
    EXPECT_TRUE(navDestinationEventHub->enabled_);
}

/**
 * @tc.name: DoCustomTransition003
 * @tc.desc: Branch: if (!delegate) = false
 *           Branch: if (!inCurrentStack_ && eventHub) = false
 *           Condition: !inCurrentStack_ = true, eventHub = false
 *           Branch: if (!allTransitions.has_value()) = false
 *           Branch: if (transition.duration + transition.delay > longestAnimationDuration) = true
 *           Branch: if (longestAnimationDuration != INT32_MIN) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoCustomTransition003, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestinationNode->navDestinationTransitionDelegate_ = [](NavigationOperation operation, bool isEnter) {
        std::vector<NavDestinationTransition> allTransitions;
        NavDestinationTransition transition;
        transition.event = []() { };
        transition.onTransitionEnd = []() { };
        transition.duration = 100.0f;
        transition.delay = 100.0f;
        transition.curve = Curves::EASE_IN_OUT;
        allTransitions.emplace_back(transition);
        return allTransitions;
    };
    navDestinationNode->inCurrentStack_ = false;
    navDestinationNode->eventHub_ = nullptr;
    auto navDestinationPattern = navDestinationNode->GetPattern<NavDestinationPattern>();
    navDestinationNode->pattern_ = nullptr;

    int32_t ret = navDestinationNode->DoCustomTransition(NavigationOperation::PUSH, false);
    EXPECT_EQ(ret, -1);
    navDestinationNode->pattern_ = navDestinationPattern;
}

/**
 * @tc.name: DoCustomTransition004
 * @tc.desc: Branch: if (!delegate) = false
 *           Branch: if (!inCurrentStack_ && eventHub) = true
 *           Condition: !inCurrentStack_ = true, eventHub = true
 *           Branch: if (!allTransitions.has_value()) = false
 *           Branch: if (transition.duration + transition.delay > longestAnimationDuration) = false
 *           Branch: if (longestAnimationDuration != INT32_MIN) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, DoCustomTransition004, TestSize.Level1)
{
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto navDestinationPattern = navDestinationNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    navDestinationPattern->navigationNode_ = AceType::WeakClaim(Referenced::RawPtr(navigationNode));
    navDestinationNode->navDestinationTransitionDelegate_ = [](NavigationOperation operation, bool isEnter) {
        std::vector<NavDestinationTransition> allTransitions;
        NavDestinationTransition transition;
        transition.event = []() { };
        transition.onTransitionEnd = []() { };
        transition.duration = INT32_MIN;
        transition.delay = 0.0f;
        transition.curve = Curves::EASE_IN_OUT;
        allTransitions.emplace_back(transition);
        return allTransitions;
    };
    navDestinationNode->inCurrentStack_ = false;
    auto navDestinationEventHub = navDestinationNode->GetEventHub<EventHub>();
    ASSERT_NE(navDestinationEventHub, nullptr);
    navDestinationNode->animationId_ = 0;

    int32_t ret = navDestinationNode->DoCustomTransition(NavigationOperation::PUSH, false);
    EXPECT_EQ(ret, 1);
}

/**
 * @tc.name: TitleAnimationElapsedTimeTest001
 * @tc.desc: Branch 1: if has set elapsedTime from modifier
 *           Expect 1: navDestination got correct elapsed time value
 *           Branch 2: if has NOT set elapsedTime from modifier
 *           Expect 2: navDestination got default elapsed time value, which is 0
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, TitleAnimationElapsedTimeTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navDestination and set elpased time.
     */
    const int32_t elapsedTime = 150;
    NavDestinationModelNG model;
    model.Create();
    auto navDestination = AceType::DynamicCast<NavDestinationGroupNode>(
        ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(navDestination, nullptr);
    ASSERT_NE(navDestination->GetTitleAnimationElapsedTime(), elapsedTime);
    ASSERT_EQ(navDestination->GetTitleAnimationElapsedTime(), 0);
    /**
     * @tc.steps: step2. check the value of elpased time.
     */
    model.SetTitleAnimationElapsedTime(navDestination, elapsedTime);
    ASSERT_EQ(navDestination->GetTitleAnimationElapsedTime(), elapsedTime);
}

/**
 * @tc.name: TitleAnimationElapsedTimeTest002
 * @tc.desc: Branch 1: if (elapsed time < 0 && transitionType_ != TransitionType::TITLE)
 *           Expect 1: run SetTitleAnimationElapsedTime will NOT minus elapsed time delay
 *           Branch 2: if (elapsed time > 450 && transitionType_ != TransitionType::TITLE)
 *           Expect 2: run SetTitleAnimationElapsedTime will NOT minus elapsed time delay
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, TitleAnimationElapsedTimeTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navDestination and mock necessary properties.
     */
    AnimationOption option;
    const int32_t invalidElapsedTimeA = -150;
    const int32_t invalidElapsedTimeB = 1150;
    NavDestinationModelNG model;
    model.Create();
    auto navDestination = AceType::DynamicCast<NavDestinationGroupNode>(
        ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(navDestination, nullptr);
    model.SetTitleAnimationElapsedTime(navDestination, invalidElapsedTimeA);
    ASSERT_EQ(navDestination->GetTitleAnimationElapsedTime(), invalidElapsedTimeA);
    ASSERT_EQ(option.GetDelay(), 0);
    ASSERT_EQ(navDestination->GetSystemTransitionType(), NavigationSystemTransitionType::DEFAULT);
    /**
     * @tc.steps: step2. check the value of elpased time.
     */
    ASSERT_FALSE(NavigationTitleUtil::SetTitleAnimationElapsedTime(option, AceType::Claim(navDestination)));
    ASSERT_EQ(option.GetDelay(), 0);
    navDestination->titleAnimationElapsedTime_ = invalidElapsedTimeB;
    ASSERT_FALSE(NavigationTitleUtil::SetTitleAnimationElapsedTime(option, AceType::Claim(navDestination)));
    ASSERT_EQ(option.GetDelay(), 0);
}

/**
 * @tc.name: TitleAnimationElapsedTimeTest003
 * @tc.desc: Branch 1: if (elapsed time < 0 && transitionType_ == TransitionType::TITLE)
 *           Expect 1: run SetTitleAnimationElapsedTime will NOT minus elapsed time delay
 *           Branch 2: if (elapsed time > 450 && transitionType_ == TransitionType::TITLE)
 *           Expect 2: run SetTitleAnimationElapsedTime will NOT minus elapsed time delay
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, TitleAnimationElapsedTimeTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navDestination and mock necessary properties.
     */
    AnimationOption option;
    const int32_t invalidElapsedTimeA = -150;
    const int32_t invalidElapsedTimeB = 1150;
    NavDestinationModelNG model;
    model.Create();
    auto navDestination = AceType::DynamicCast<NavDestinationGroupNode>(
        ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(navDestination, nullptr);
    model.SetTitleAnimationElapsedTime(navDestination, invalidElapsedTimeA);
    ASSERT_EQ(navDestination->GetTitleAnimationElapsedTime(), invalidElapsedTimeA);
    ASSERT_EQ(option.GetDelay(), 0);
    navDestination->systemTransitionType_ = NavigationSystemTransitionType::TITLE;
    ASSERT_EQ(navDestination->GetSystemTransitionType(), NavigationSystemTransitionType::TITLE);
    /**
     * @tc.steps: step2. check the value of elpased time.
     */
    ASSERT_FALSE(NavigationTitleUtil::SetTitleAnimationElapsedTime(option, AceType::Claim(navDestination)));
    ASSERT_EQ(option.GetDelay(), 0);
    navDestination->titleAnimationElapsedTime_ = invalidElapsedTimeB;
    ASSERT_FALSE(NavigationTitleUtil::SetTitleAnimationElapsedTime(option, AceType::Claim(navDestination)));
    ASSERT_EQ(option.GetDelay(), 0);
}

/**
 * @tc.name: TitleAnimationElapsedTimeTest004
 * @tc.desc: Branch 1: if (elapsed time > 0 && elapsed time < 450 && transitionType_ != TransitionType::TITLE)
 *           Expect 1: run SetTitleAnimationElapsedTime will NOT minus elapsed time delay
 *           Branch 2: if (elapsed time > 0 && elapsed time < 450 && transitionType_ == TransitionType::TITLE)
 *           Expect 2: run SetTitleAnimationElapsedTime will minus elapsed time delay SUCCESSFULLY
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, TitleAnimationElapsedTimeTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navDestination and mock necessary properties.
     */
    AnimationOption option;
    const int32_t elapsedTime = 150;
    NavDestinationModelNG model;
    model.Create();
    auto navDestination = AceType::DynamicCast<NavDestinationGroupNode>(
        ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(navDestination, nullptr);
    model.SetTitleAnimationElapsedTime(navDestination, elapsedTime);
    ASSERT_EQ(navDestination->GetTitleAnimationElapsedTime(), elapsedTime);
    ASSERT_EQ(option.GetDelay(), 0);
    ASSERT_EQ(navDestination->GetSystemTransitionType(), NavigationSystemTransitionType::DEFAULT);
    /**
     * @tc.steps: step2. call SetTitleAnimationElapsedTime several times and check option delay value.
     */
    ASSERT_FALSE(NavigationTitleUtil::SetTitleAnimationElapsedTime(option, AceType::Claim(navDestination)));
    ASSERT_EQ(option.GetDelay(), 0);
    navDestination->systemTransitionType_ = NavigationSystemTransitionType::TITLE;
    ASSERT_TRUE(NavigationTitleUtil::SetTitleAnimationElapsedTime(option, AceType::Claim(navDestination)));
    ASSERT_NE(option.GetDelay(), 0);
    ASSERT_EQ(option.GetDelay(), -1 * elapsedTime);
    /**
     * @tc.steps: step3. call SetTitleAnimationElapsedTime again and check option delay value.
     */
    navDestination->isTitleConsumedElapsedTime_ = true;
    ASSERT_FALSE(NavigationTitleUtil::SetTitleAnimationElapsedTime(option, AceType::Claim(navDestination)));
    ASSERT_EQ(option.GetDelay(), -1 * elapsedTime);
}

/**
 * @tc.name: test MeasureContentChild
 * @tc.desc: branch if (contentLayoutProperty->IsIgnoreOptsValid()) false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, MeasureContentChild, TestSize.Level1)
{
    /**
     * @tc.steps: create navDestination node
     */
    auto navNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto navDestinationContentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG, 1,
            []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(navDestinationContentNode, nullptr);
    navNode->AddChild(navDestinationContentNode);
    navNode->SetContentNode(navDestinationContentNode);
    auto pattern = navNode->GetPattern<NavDestinationPattern>();
    auto algorithm = pattern->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto layoutWrapper = navNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto contentWrapper = navDestinationContentNode->CreateLayoutWrapper();
    layoutWrapper->AppendChild(contentWrapper);
    auto layoutProperty = navNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    
    auto temp = LayoutConstraintF();
    temp.selfIdealSize = OptionalSizeF(200.0f, 200.0f);
    layoutProperty->layoutConstraint_ = temp;
    layoutProperty->contentConstraint_ = temp;
    layoutWrapper->layoutProperty_ = layoutProperty;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    
    IgnoreLayoutSafeAreaOpts opts = {.type = NG::LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = NG::LAYOUT_SAFE_AREA_EDGE_ALL};
    navDestinationContentNode->GetLayoutProperty()->UpdateIgnoreLayoutSafeAreaOpts(opts);
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_EQ(temp.selfIdealSize.Height(), 200.0f);
}

/**
 * @tc.name: IsNeedHandleElapsedTimeTest001
 * @tc.desc: Branch 1: if (isTitleConsumedElapsedTime_ == true)
 *           Expect 1: IsNeedHandleElapsedTime() return false
 *           Branch 2: if (isTitleConsumedElapsedTime_ == false && systemTransitionType_ != TITLE)
 *           Expect 2: IsNeedHandleElapsedTime() return false
 *           Branch 3: if (isTitleConsumedElapsedTime_ == false && systemTransitionType_ == TITLE &&
 *                         titleAnimationElapsedTime_ < 0)
 *           Expect 3: IsNeedHandleElapsedTime() return false
 *           Branch 4: if (isTitleConsumedElapsedTime_ == false && systemTransitionType_ == TITLE &&
 *                         titleAnimationElapsedTime_ > 450)
 *           Expect 4: IsNeedHandleElapsedTime() return false
 *           Branch 5: if (isTitleConsumedElapsedTime_ == false && systemTransitionType_ == TITLE &&
 *                         titleAnimationElapsedTime_ < 450 && titleAnimationElapsedTime_ > 0)
 *           Expect 5: IsNeedHandleElapsedTime() return true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, IsNeedHandleElapsedTimeTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navDestination and mock necessary properties.
     */
    NavDestinationModelNG model;
    model.Create();
    auto navDestination = AceType::DynamicCast<NavDestinationGroupNode>(
        ViewStackProcessor::GetInstance()->GetMainFrameNode());
    navDestination->isTitleConsumedElapsedTime_ = true;
    ASSERT_FALSE(navDestination->IsNeedHandleElapsedTime());
    navDestination->isTitleConsumedElapsedTime_ = false;
    navDestination->systemTransitionType_ = NavigationSystemTransitionType::DEFAULT;
    ASSERT_FALSE(navDestination->IsNeedHandleElapsedTime());
    /**
     * @tc.steps: step2. mock elapsed time and do assert again.
     */
    navDestination->systemTransitionType_ = NavigationSystemTransitionType::TITLE;
    navDestination->titleAnimationElapsedTime_ = -1;
    ASSERT_FALSE(navDestination->IsNeedHandleElapsedTime());
    navDestination->titleAnimationElapsedTime_ = 1000;
    ASSERT_FALSE(navDestination->IsNeedHandleElapsedTime());
    navDestination->titleAnimationElapsedTime_ = 150;
    ASSERT_TRUE(navDestination->IsNeedHandleElapsedTime());
}

/**
 * @tc.name: IsNodeInvisible001
 * @tc.desc: Branch: destType_ == HOME && IsForceSplitSuccess() == true
 *           Expect: return false (visible)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, IsNodeInvisible001, TestSize.Level1)
{
    auto stack = AceType::MakeRefPtr<MockNavigationStack>();
    auto navigation = CreateNavigationNode(stack);
    ASSERT_NE(navigation, nullptr);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);

    SetNavigationToNavDestination(navDestination, navigation);
    navDestination->destType_ = NavDestinationType::HOME;
    navDestination->index_ = 0;

    auto navPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navPattern, nullptr);
    navPattern->forceSplitSuccess_ = true;

    bool result = navDestination->IsNodeInvisible(navigation);
    ASSERT_FALSE(result);
}
/**
 * @tc.name: EmptyCustomTransitionCompletesPageChange
 * @tc.desc: An empty custom array completes after render without leaving the page cycle active.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, EmptyCustomTransitionCompletesPageChange, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    auto oldFlush = pipeline->UseFlushUITasks();
    pipeline->SetUseFlushUITasks(true);
    auto manager = pipeline->GetContentChangeManager();
    manager->StopContentChangeReport();
    manager->InvalidateCapiContentChangeSubscriptions();
    // No subscription, END-only, and START+END must have identical component behavior.
    for (int32_t mode : { -1, 0, 1 }) {
        auto navigation = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
        ASSERT_NE(navigation, nullptr);
        auto destination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() {
                return AceType::MakeRefPtr<NavDestinationPattern>();
            });
        SetNavigationToNavDestination(destination, navigation);
        destination->MountToParent(navigation);
        navigation->AttachToMainTree();
        destination->inCurrentStack_ = true;
        destination->SetIsOnAnimation(true);
        destination->SetNavDestinationTransitionDelegate([](NavigationOperation, bool) {
            return std::vector<NavDestinationTransition> {};
        });
        std::vector<uint32_t> events;
        uint64_t id = 0;
        if (mode >= 0) {
            id = manager->RegisterCapiContentChangeEvent(mode == 1, OH_ARKUI_NATIVEMODULE_EVENT_CATEGORY_PAGE,
                0, &events, [](uint32_t type, uint64_t, const char*, uint32_t, void* data) {
                    static_cast<std::vector<uint32_t>*>(data)->push_back(type);
                }, nullptr);
        }
        auto pattern = navigation->GetPattern<NavigationPattern>();
        int32_t businessStarts = 0;
        destination->SetOnStartTransitionAnimationCallback([&businessStarts]() { ++businessStarts; });
        pattern->ContentChangeOnTransitionStart(destination);
        EXPECT_NE(destination->DoTransition(NavigationOperation::PUSH, true), INVALID_ANIMATION_ID);
        EXPECT_EQ(events.size(), mode == 1 ? 1U : 0U);
        pipeline->taskScheduler_->FlushAfterRenderTask();
        pipeline->taskScheduler_->FlushAfterRenderTask();
        auto expected = mode == 1 ? std::vector<uint32_t> { 0U, 1U } :
            (mode == 0 ? std::vector<uint32_t> { 1U } : std::vector<uint32_t> {});
        EXPECT_EQ(events, expected);
        EXPECT_EQ(businessStarts, 0);
        EXPECT_EQ(pattern->runningTransitionCount_, 0);
        EXPECT_TRUE(destination->IsOnAnimation());
        EXPECT_EQ(destination->GetParent(), navigation);
        EXPECT_TRUE(destination->IsVisible());
        // An empty exit must not acquire the node-removal behavior of a business animation finish.
        destination->SetInCurrentStack(false);
        EXPECT_NE(destination->DoTransition(NavigationOperation::POP, false), INVALID_ANIMATION_ID);
        pipeline->taskScheduler_->FlushAfterRenderTask();
        EXPECT_EQ(destination->GetParent(), navigation);
        EXPECT_TRUE(destination->IsOnAnimation());
        EXPECT_EQ(businessStarts, 0);
        EXPECT_EQ(events, expected);
        if (id) {
            EXPECT_TRUE(manager->UnregisterCapiContentChangeEvent(id));
        }
    }
    pipeline->SetUseFlushUITasks(oldFlush);
}

/**
 * @tc.name: EqualCustomTransitionsCompleteOnce
 * @tc.desc: Equal-duration custom animations run both callbacks and complete the page cycle only once.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, EqualCustomTransitionsCompleteOnce, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    auto oldFlush = pipeline->UseFlushUITasks();
    pipeline->SetUseFlushUITasks(true);
    auto manager = pipeline->GetContentChangeManager();
    manager->StopContentChangeReport();
    manager->InvalidateCapiContentChangeSubscriptions();
    for (int32_t mode : { -1, 0, 1 }) {
        auto navigation = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
        ASSERT_NE(navigation, nullptr);
        auto destination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() {
                return AceType::MakeRefPtr<NavDestinationPattern>();
            });
        SetNavigationToNavDestination(destination, navigation);
        destination->MountToParent(navigation);
        navigation->AttachToMainTree();
        destination->inCurrentStack_ = true;
        int32_t callbacks = 0;
        std::vector<bool> animationStates;
        destination->SetNavDestinationTransitionDelegate(
            [&callbacks, &animationStates, weak = WeakPtr(destination)](NavigationOperation, bool) {
            NavDestinationTransition transition;
            transition.duration = 0;
            transition.delay = 0;
            transition.curve = Curves::LINEAR;
            transition.event = []() {};
            transition.onTransitionEnd = [&callbacks, &animationStates, weak]() {
                ++callbacks;
                auto node = weak.Upgrade();
                ASSERT_NE(node, nullptr);
                animationStates.push_back(node->IsOnAnimation());
            };
            return std::vector<NavDestinationTransition> { transition, transition };
        });
        std::vector<uint32_t> events;
        uint64_t id = 0;
        if (mode >= 0) {
            id = manager->RegisterCapiContentChangeEvent(mode == 1,
                OH_ARKUI_NATIVEMODULE_EVENT_CATEGORY_PAGE, 0, &events,
                [](uint32_t type, uint64_t, const char*, uint32_t, void* data) {
                    static_cast<std::vector<uint32_t>*>(data)->push_back(type);
                }, nullptr);
        }
        auto pattern = navigation->GetPattern<NavigationPattern>();
        destination->SetOnStartTransitionAnimationCallback([weak = WeakPtr(pattern)]() {
            auto navigationPattern = weak.Upgrade();
            if (navigationPattern) {
                navigationPattern->OnStartOneTransitionAnimation();
            }
        });
        pattern->ContentChangeOnTransitionStart(destination);
        EXPECT_NE(destination->DoTransition(NavigationOperation::PUSH, true), INVALID_ANIMATION_ID);
        EXPECT_EQ(callbacks, 2);
        EXPECT_EQ(animationStates, (std::vector<bool> { true, false }));
        pipeline->taskScheduler_->FlushAfterRenderTask();
        pipeline->taskScheduler_->FlushAfterRenderTask();
        auto expected = mode == 1 ? std::vector<uint32_t> { 0U, 1U } :
            (mode == 0 ? std::vector<uint32_t> { 1U } : std::vector<uint32_t> {});
        EXPECT_EQ(events, expected);
        EXPECT_EQ(pattern->runningTransitionCount_, 0);
        if (id) {
            EXPECT_TRUE(manager->UnregisterCapiContentChangeEvent(id));
        }
    }
    pipeline->SetUseFlushUITasks(oldFlush);
}


HWTEST_F(NavDestinationGroupNodeTestNg, BisectB1, TestSize.Level1)
{
    auto navigationWithoutPattern = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(navigationWithoutPattern, nullptr);
    EXPECT_EQ(navigationWithoutPattern->GetPattern<NavigationPattern>(), nullptr);
}

// ===================== Branch coverage tests for navdestination_group_node =====================

/**
 * @tc.name: SplitTransitionPushStart001
 * @tc.desc: Branch: if (type == ForceSplitTransitionType::TRANSITION_IN) { => true
 *                   GetSplitPushTransitionType: case TRANSITION_IN => ENTER_PUSH
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushStart001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    destNode->SetIsOnAnimation(false);

    destNode->SplitTransitionPushStart(ForceSplitTransitionType::TRANSITION_IN);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::ENTER_PUSH);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), BRANCH_TEST_FRAME_WIDTH);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
}

/**
 * @tc.name: SplitTransitionPushStart002
 * @tc.desc: Branch: if (type == ForceSplitTransitionType::TRANSITION_OUT) { => true
 *                   GetSplitPushTransitionType: case TRANSITION_OUT => EXIT_PUSH
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushStart002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);

    destNode->SplitTransitionPushStart(ForceSplitTransitionType::TRANSITION_OUT);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::EXIT_PUSH);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_FALSE(eventHub->enabled_);
}

/**
 * @tc.name: SplitTransitionPushStart003
 * @tc.desc: Branch: if (type == ForceSplitTransitionType::TRANSITION_MOVE) { => true
 *                   GetSplitPushTransitionType: case TRANSITION_MOVE => MOVE_PUSH
 *                   AceApplicationInfo::IsRightToLeft() => false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushStart003, TestSize.Level1)
{
    auto backupRtl = AceApplicationInfo::GetInstance().isRightToLeft_;
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto navigationNode = CreateNavigationForBranchTest();
    BindNavigationForBranchTest(destNode, navigationNode);
    navigationNode->SetPrimaryPartitionWidth(200.0f);
    navigationNode->SetSecondaryPartitionWidth(150.0f);
    navigationNode->SetDividerWidth(10.0f);

    destNode->SplitTransitionPushStart(ForceSplitTransitionType::TRANSITION_MOVE);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::MOVE_PUSH);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 210.0f);
    AceApplicationInfo::GetInstance().isRightToLeft_ = backupRtl;
}

/**
 * @tc.name: SplitTransitionPushStart004
 * @tc.desc: Branch: if (type == ForceSplitTransitionType::TRANSITION_MOVE) { => true
 *                   AceApplicationInfo::IsRightToLeft() => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushStart004, TestSize.Level1)
{
    auto backupRtl = AceApplicationInfo::GetInstance().isRightToLeft_;
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto navigationNode = CreateNavigationForBranchTest();
    BindNavigationForBranchTest(destNode, navigationNode);
    navigationNode->SetPrimaryPartitionWidth(200.0f);
    navigationNode->SetSecondaryPartitionWidth(150.0f);
    navigationNode->SetDividerWidth(10.0f);

    destNode->SplitTransitionPushStart(ForceSplitTransitionType::TRANSITION_MOVE);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::MOVE_PUSH);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), -160.0f);
    AceApplicationInfo::GetInstance().isRightToLeft_ = backupRtl;
}

/**
 * @tc.name: SplitTransitionPushStart005
 * @tc.desc: Branch: GetSplitPushTransitionType: default => PageTransitionType::NONE
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushStart005, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));

    destNode->SplitTransitionPushStart(static_cast<ForceSplitTransitionType>(99));
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::NONE);
    EXPECT_TRUE(destNode->IsOnAnimation());
}

/**
 * @tc.name: SplitTransitionPushEnd001
 * @tc.desc: Branch: if (type == ForceSplitTransitionType::TRANSITION_OUT) { => true
 *                   else if (type == TRANSITION_IN || type == TRANSITION_MOVE) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushEnd001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));

    destNode->SplitTransitionPushEnd(ForceSplitTransitionType::TRANSITION_OUT);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), -BRANCH_TEST_FRAME_WIDTH);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
    destNode->SplitTransitionPushEnd(ForceSplitTransitionType::TRANSITION_IN);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
    destNode->SplitTransitionPushEnd(ForceSplitTransitionType::TRANSITION_MOVE);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
}

/**
 * @tc.name: SplitTransitionPushEnd002
 * @tc.desc: Branch: if (type == ForceSplitTransitionType::TRANSITION_OUT) { => true
 *                   AceApplicationInfo::IsRightToLeft() => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushEnd002, TestSize.Level1)
{
    auto backupRtl = AceApplicationInfo::GetInstance().isRightToLeft_;
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));

    destNode->SplitTransitionPushEnd(ForceSplitTransitionType::TRANSITION_OUT);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), BRANCH_TEST_FRAME_WIDTH);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
    AceApplicationInfo::GetInstance().isRightToLeft_ = backupRtl;
}

/**
 * @tc.name: SplitTransitionPushFinish001
 * @tc.desc: Branch: if (animationId != animationId_) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushFinish001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);

    destNode->SplitTransitionPushFinish(BRANCH_TEST_ANIMATION_ID + 1);
    EXPECT_TRUE(destNode->IsOnAnimation());
}

/**
 * @tc.name: SplitTransitionPushFinish002
 * @tc.desc: Branch: if (animationId != animationId_) { => false
 *                   if (GetTransitionType() != PageTransitionType::EXIT_PUSH) { => true (ENTER_PUSH)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushFinish002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    destNode->SplitTransitionPushStart(ForceSplitTransitionType::TRANSITION_IN);
    EXPECT_TRUE(destNode->IsOnAnimation());

    destNode->SplitTransitionPushFinish(BRANCH_TEST_ANIMATION_ID);
    EXPECT_FALSE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
}

/**
 * @tc.name: SplitTransitionPushFinish003
 * @tc.desc: Branch: if (GetTransitionType() != PageTransitionType::EXIT_PUSH) { => true
 *                   Expect: early return, eventHub not re-enabled
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushFinish003, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetInCurrentStack(true);
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(false);
    // ENTER_PUSH is not EXIT_PUSH, finish should return before re-enabling the eventHub.
    destNode->SetTransitionType(PageTransitionType::ENTER_PUSH);
    destNode->SetIsOnAnimation(true);

    destNode->SplitTransitionPushFinish(BRANCH_TEST_ANIMATION_ID);
    EXPECT_FALSE(destNode->IsOnAnimation());
    EXPECT_FALSE(eventHub->enabled_);
}

/**
 * @tc.name: SplitTransitionPushFinish004
 * @tc.desc: Branch: if (!IsNodeInCurrentNavigationStack(Claim(this))) { => false
 *                   IsNodeInCurrentNavigationStack: navigationNode null => inCurrentStack_
 *                   if (!ShouldKeepNodeVisibleAfterSplitTransitionFinish(Claim(this))) { => false
 *                   Expect: eventHub re-enabled and node keeps visible
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushFinish004, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetInCurrentStack(true);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    destNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    // no navigation node bound: both helpers fall back to inCurrentStack_ / !HasStandardBefore()
    destNode->SplitTransitionPushStart(ForceSplitTransitionType::TRANSITION_OUT);
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_FALSE(eventHub->enabled_);

    destNode->SplitTransitionPushFinish(BRANCH_TEST_ANIMATION_ID);
    EXPECT_TRUE(eventHub->enabled_);
    EXPECT_EQ(destNode->GetLayoutProperty()->GetVisibility(), VisibleType::VISIBLE);
}

/**
 * @tc.name: SplitTransitionPushFinish005
 * @tc.desc: Branch: if (!IsNodeInCurrentNavigationStack(Claim(this))) { => true
 *                   Expect: content cleaned and node removed from parent
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushFinish005, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetInCurrentStack(false);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto parentNode = FrameNode::CreateFrameNode("parent",
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(parentNode, nullptr);
    parentNode->AddChild(destNode);
    ASSERT_NE(destNode->GetParent(), nullptr);
    destNode->SplitTransitionPushStart(ForceSplitTransitionType::TRANSITION_OUT);

    destNode->SplitTransitionPushFinish(BRANCH_TEST_ANIMATION_ID);
    EXPECT_EQ(destNode->GetParent(), nullptr);
}

/**
 * @tc.name: SplitTransitionPushFinish006
 * @tc.desc: Branch: if (!ShouldKeepNodeVisibleAfterSplitTransitionFinish(Claim(this))) { => true
 *                   ShouldKeepNodeVisibleAfterSplitTransitionFinish: pattern null => !HasStandardBefore()
 *                   HasStandardBefore: index_ < lastStandardIndex_ => true
 *                   Expect: node set to INVISIBLE
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPushFinish006, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetInCurrentStack(true);
    destNode->SetIndex(0);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    destNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    // navigation node without NavigationPattern: IsNodeInCurrentNavigationStack uses inCurrentStack_,
    // ShouldKeepNodeVisibleAfterSplitTransitionFinish falls back to !HasStandardBefore().
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(navigationNode, nullptr);
    navigationNode->lastStandardIndex_ = 2;
    BindNavigationForBranchTest(destNode, navigationNode);
    destNode->SplitTransitionPushStart(ForceSplitTransitionType::TRANSITION_OUT);

    destNode->SplitTransitionPushFinish(BRANCH_TEST_ANIMATION_ID);
    EXPECT_EQ(destNode->GetLayoutProperty()->GetVisibility(), VisibleType::INVISIBLE);
    EXPECT_FALSE(destNode->IsOnAnimation());
}

/**
 * @tc.name: SplitTransitionPopStart001
 * @tc.desc: Branch: if (type == ForceSplitTransitionType::TRANSITION_IN) { => true
 *                   GetSplitPopTransitionType: case TRANSITION_IN => ENTER_POP
 *                   Expect: node visible again and eventHub enabled
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopStart001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    destNode->GetLayoutProperty()->UpdateVisibility(VisibleType::INVISIBLE);
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(false);

    destNode->SplitTransitionPopStart(ForceSplitTransitionType::TRANSITION_IN);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::ENTER_POP);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetLayoutProperty()->GetVisibility(), VisibleType::VISIBLE);
    EXPECT_TRUE(eventHub->enabled_);
}

/**
 * @tc.name: SplitTransitionPopStart002
 * @tc.desc: Branch: else if (type == ForceSplitTransitionType::TRANSITION_OUT) { => true
 *                   GetSplitPopTransitionType: case TRANSITION_OUT => EXIT_POP
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopStart002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);

    destNode->SplitTransitionPopStart(ForceSplitTransitionType::TRANSITION_OUT);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::EXIT_POP);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_FALSE(eventHub->enabled_);
}

/**
 * @tc.name: SplitTransitionPopStart003
 * @tc.desc: Branch: else if (type == ForceSplitTransitionType::TRANSITION_MOVE) { => true
 *                   GetSplitPopTransitionType: case TRANSITION_MOVE => MOVE_POP
 *                   AceApplicationInfo::IsRightToLeft() => false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopStart003, TestSize.Level1)
{
    auto backupRtl = AceApplicationInfo::GetInstance().isRightToLeft_;
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto navigationNode = CreateNavigationForBranchTest();
    BindNavigationForBranchTest(destNode, navigationNode);
    navigationNode->SetPrimaryPartitionWidth(200.0f);
    navigationNode->SetSecondaryPartitionWidth(150.0f);
    navigationNode->SetDividerWidth(10.0f);

    destNode->SplitTransitionPopStart(ForceSplitTransitionType::TRANSITION_MOVE);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::MOVE_POP);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), -210.0f);
    AceApplicationInfo::GetInstance().isRightToLeft_ = backupRtl;
}

/**
 * @tc.name: SplitTransitionPopStart004
 * @tc.desc: Branch: else if (type == ForceSplitTransitionType::TRANSITION_MOVE) { => true
 *                   AceApplicationInfo::IsRightToLeft() => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopStart004, TestSize.Level1)
{
    auto backupRtl = AceApplicationInfo::GetInstance().isRightToLeft_;
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto navigationNode = CreateNavigationForBranchTest();
    BindNavigationForBranchTest(destNode, navigationNode);
    navigationNode->SetPrimaryPartitionWidth(200.0f);
    navigationNode->SetSecondaryPartitionWidth(150.0f);
    navigationNode->SetDividerWidth(10.0f);

    destNode->SplitTransitionPopStart(ForceSplitTransitionType::TRANSITION_MOVE);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::MOVE_POP);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 160.0f);
    AceApplicationInfo::GetInstance().isRightToLeft_ = backupRtl;
}

/**
 * @tc.name: SplitTransitionPopStart005
 * @tc.desc: Branch: GetSplitPopTransitionType: default => PageTransitionType::NONE
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopStart005, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));

    destNode->SplitTransitionPopStart(static_cast<ForceSplitTransitionType>(99));
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::NONE);
    EXPECT_TRUE(destNode->IsOnAnimation());
}

/**
 * @tc.name: SplitTransitionPopEnd001
 * @tc.desc: Branch: if (type == ForceSplitTransitionType::TRANSITION_OUT) { => true
 *                   else if (type == TRANSITION_IN || type == TRANSITION_MOVE) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopEnd001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));

    destNode->SplitTransitionPopEnd(ForceSplitTransitionType::TRANSITION_OUT);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), BRANCH_TEST_FRAME_WIDTH);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
    destNode->SplitTransitionPopEnd(ForceSplitTransitionType::TRANSITION_IN);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
    destNode->SplitTransitionPopEnd(ForceSplitTransitionType::TRANSITION_MOVE);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
}

/**
 * @tc.name: SplitTransitionPopEnd002
 * @tc.desc: Branch: if (type == ForceSplitTransitionType::TRANSITION_OUT) { => true
 *                   AceApplicationInfo::IsRightToLeft() => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopEnd002, TestSize.Level1)
{
    auto backupRtl = AceApplicationInfo::GetInstance().isRightToLeft_;
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));

    destNode->SplitTransitionPopEnd(ForceSplitTransitionType::TRANSITION_OUT);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), -BRANCH_TEST_FRAME_WIDTH);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
    AceApplicationInfo::GetInstance().isRightToLeft_ = backupRtl;
}

/**
 * @tc.name: SplitTransitionPopFinish001
 * @tc.desc: Branch: if (animationId != animationId_) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopFinish001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);

    destNode->SplitTransitionPopFinish(BRANCH_TEST_ANIMATION_ID + 1);
    EXPECT_TRUE(destNode->IsOnAnimation());
}

/**
 * @tc.name: SplitTransitionPopFinish002
 * @tc.desc: Branch: if (animationId != animationId_) { => false
 *                   if (GetTransitionType() != PageTransitionType::EXIT_POP) { => false
 *                   if (!IsNodeInCurrentNavigationStack(Claim(this))) { => false
 *                   if (!ShouldKeepNodeVisibleAfterSplitTransitionFinish(Claim(this))) { => false
 *                   Expect: eventHub re-enabled and node keeps visible
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopFinish002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetInCurrentStack(true);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    destNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    destNode->SplitTransitionPopStart(ForceSplitTransitionType::TRANSITION_OUT);
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_FALSE(eventHub->enabled_);

    destNode->SplitTransitionPopFinish(BRANCH_TEST_ANIMATION_ID);
    EXPECT_TRUE(eventHub->enabled_);
    EXPECT_FALSE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetLayoutProperty()->GetVisibility(), VisibleType::VISIBLE);
}

/**
 * @tc.name: SplitTransitionPopFinish003
 * @tc.desc: Branch: if (!IsNodeInCurrentNavigationStack(Claim(this))) { => true
 *                   Expect: content cleaned and node removed from parent
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopFinish003, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetInCurrentStack(false);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto parentNode = FrameNode::CreateFrameNode("parent",
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(parentNode, nullptr);
    parentNode->AddChild(destNode);
    ASSERT_NE(destNode->GetParent(), nullptr);
    destNode->SplitTransitionPopStart(ForceSplitTransitionType::TRANSITION_OUT);

    destNode->SplitTransitionPopFinish(BRANCH_TEST_ANIMATION_ID);
    EXPECT_EQ(destNode->GetParent(), nullptr);
}

/**
 * @tc.name: SplitTransitionPopFinish004
 * @tc.desc: Branch: if (!ShouldKeepNodeVisibleAfterSplitTransitionFinish(Claim(this))) { => true
 *                   HasStandardBefore: index_ < lastStandardIndex_ => true
 *                   Expect: node set to INVISIBLE
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopFinish004, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetInCurrentStack(true);
    destNode->SetIndex(0);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    destNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(navigationNode, nullptr);
    navigationNode->lastStandardIndex_ = 2;
    BindNavigationForBranchTest(destNode, navigationNode);
    destNode->SplitTransitionPopStart(ForceSplitTransitionType::TRANSITION_OUT);

    destNode->SplitTransitionPopFinish(BRANCH_TEST_ANIMATION_ID);
    EXPECT_EQ(destNode->GetLayoutProperty()->GetVisibility(), VisibleType::INVISIBLE);
    EXPECT_FALSE(destNode->IsOnAnimation());
}

/**
 * @tc.name: SplitTransitionPopFinish005
 * @tc.desc: Branch: if (GetTransitionType() != PageTransitionType::EXIT_POP) { => true
 *                   Expect: early return, eventHub stays disabled
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SplitTransitionPopFinish005, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetInCurrentStack(true);
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(false);
    // ENTER_POP is not EXIT_POP, finish should return before re-enabling the eventHub.
    destNode->SetTransitionType(PageTransitionType::ENTER_POP);
    destNode->SetIsOnAnimation(true);

    destNode->SplitTransitionPopFinish(BRANCH_TEST_ANIMATION_ID);
    EXPECT_FALSE(destNode->IsOnAnimation());
    EXPECT_FALSE(eventHub->enabled_);
}

/**
 * @tc.name: SystemTransitionPushEnd001
 * @tc.desc: Branch: if (transitionIn) { => true
 *                   if (needContentAnimation) { => true
 *                   if (titleBarNode && needTitleAnimation) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPushEnd001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    destNode->SetTitleBarNode(titleBarNode);

    destNode->SystemTransitionPushEnd(true);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
    EXPECT_EQ(titleBarNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
}

/**
 * @tc.name: SystemTransitionPushEnd002
 * @tc.desc: Branch: if (transitionIn) { => false
 *                   if (needContentAnimation) { => true
 *                   if (titleBarNode && needTitleAnimation) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPushEnd002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    destNode->SetTitleBarNode(titleBarNode);

    destNode->SystemTransitionPushEnd(false);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
    EXPECT_EQ(titleBarNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 6.0f);
}

/**
 * @tc.name: SystemTransitionPushEnd003
 * @tc.desc: Branch: if (transitionIn) { => false
 *                   GetLanguageDirection() => isRTL
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPushEnd003, TestSize.Level1)
{
    auto backupRtl = AceApplicationInfo::GetInstance().isRightToLeft_;
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    destNode->SetTitleBarNode(titleBarNode);

    destNode->SystemTransitionPushEnd(false);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 60.0f);
    EXPECT_EQ(titleBarNode->GetRenderContext()->GetTranslateXYProperty().GetX(), -6.0f);
    AceApplicationInfo::GetInstance().isRightToLeft_ = backupRtl;
}

/**
 * @tc.name: SystemTransitionPopEnd001
 * @tc.desc: Branch: if (transitionIn) { => true
 *                   if (needContentAnimation) { => true
 *                   if (titleBarNode && needTitleAnimation) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPopEnd001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    destNode->SetTitleBarNode(titleBarNode);

    destNode->SystemTransitionPopEnd(true);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
    EXPECT_EQ(titleBarNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
}

/**
 * @tc.name: SystemTransitionPopEnd002
 * @tc.desc: Branch: if (transitionIn) { => false
 *                   if (needContentAnimation) { => true
 *                   if (titleBarNode && needTitleAnimation) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPopEnd002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    destNode->SetTitleBarNode(titleBarNode);

    destNode->SystemTransitionPopEnd(false);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
    EXPECT_EQ(titleBarNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
}

/**
 * @tc.name: SystemTransitionPopEnd003
 * @tc.desc: Branch: if (transitionIn) { => false
 *                   GetLanguageDirection() => isRTL
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPopEnd003, TestSize.Level1)
{
    auto backupRtl = AceApplicationInfo::GetInstance().isRightToLeft_;
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    destNode->SetTitleBarNode(titleBarNode);

    destNode->SystemTransitionPopEnd(false);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), -150.0f);
    EXPECT_EQ(titleBarNode->GetRenderContext()->GetTranslateXYProperty().GetX(), -150.0f);
    AceApplicationInfo::GetInstance().isRightToLeft_ = backupRtl;
}

/**
 * @tc.name: SystemTransitionPushFinish001
 * @tc.desc: Branch: if (animationId != animationId_) { => false
 *                   if (transitionIn) { => true
 *                   if (GetTransitionType() != PageTransitionType::ENTER_PUSH) { => false
 *                   Expect: clip removed and isOnAnimation reset
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPushFinish001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);
    destNode->SetTransitionType(PageTransitionType::ENTER_PUSH);

    destNode->SystemTransitionPushFinish(true, BRANCH_TEST_ANIMATION_ID);
    EXPECT_FALSE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
}

/**
 * @tc.name: SystemTransitionPushFinish002
 * @tc.desc: Branch: if (animationId != animationId_) { => false
 *                   if (transitionIn) { => true
 *                   if (GetTransitionType() != PageTransitionType::ENTER_PUSH) { => true
 *                   Expect: early return with another transition
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPushFinish002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);
    destNode->SetTransitionType(PageTransitionType::ENTER_POP);
    auto renderContext = destNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    destNode->SystemTransitionPushFinish(true, BRANCH_TEST_ANIMATION_ID);
    EXPECT_FALSE(destNode->IsOnAnimation());
    EXPECT_EQ(renderContext->GetTranslateXYProperty().GetX(), 0.0f);
}

/**
 * @tc.name: SystemTransitionPushFinish003
 * @tc.desc: Branch: if (animationId != animationId_) { => false
 *                   if (transitionIn) { => false
 *                   if (IsNeedContentTransition()) { => true
 *                   Branch: if (GetTransitionType() == EXIT_PUSH && isInvisible) { => false (no navigation)
 *                   Expect: foreground color reset to transparent
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPushFinish003, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);
    destNode->SetTransitionType(PageTransitionType::EXIT_PUSH);
    destNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    auto mockRenderContext = AceType::DynamicCast<MockRenderContext>(destNode->GetRenderContext());
    ASSERT_NE(mockRenderContext, nullptr);
    mockRenderContext->SetActualForegroundColor(Color::RED);

    destNode->SystemTransitionPushFinish(false, BRANCH_TEST_ANIMATION_ID);
    EXPECT_FALSE(destNode->IsOnAnimation());
    EXPECT_EQ(mockRenderContext->actualForegroundColor_, Color::TRANSPARENT);
    EXPECT_EQ(destNode->GetLayoutProperty()->GetVisibility(), VisibleType::VISIBLE);
}

/**
 * @tc.name: SystemTransitionPushFinish004
 * @tc.desc: Branch: if (GetTransitionType() == PageTransitionType::EXIT_PUSH && isInvisible) { => true
 *                   IsNodeInvisible: index_ < lastStandardIndex_ => true
 *                   Expect: node set to INVISIBLE
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPushFinish004, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);
    destNode->SetTransitionType(PageTransitionType::EXIT_PUSH);
    destNode->SetIndex(0);
    destNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    auto navigationNode = CreateNavigationForBranchTest();
    BindNavigationForBranchTest(destNode, navigationNode);
    navigationNode->lastStandardIndex_ = 2;

    destNode->SystemTransitionPushFinish(false, BRANCH_TEST_ANIMATION_ID);
    EXPECT_EQ(destNode->GetLayoutProperty()->GetVisibility(), VisibleType::INVISIBLE);
    EXPECT_FALSE(destNode->IsOnAnimation());
}

/**
 * @tc.name: SystemTransitionPushFinish005
 * @tc.desc: Branch: if (titleBarNode && IsNeedTitleTransition()) { => true
 *                   Expect: titleBar translate reset
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPushFinish005, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);
    destNode->SetTransitionType(PageTransitionType::EXIT_PUSH);
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    destNode->SetTitleBarNode(titleBarNode);
    auto navigationNode = CreateNavigationForBranchTest();
    BindNavigationForBranchTest(destNode, navigationNode);
    navigationNode->lastStandardIndex_ = 0;

    destNode->SystemTransitionPushFinish(false, BRANCH_TEST_ANIMATION_ID);
    EXPECT_FALSE(destNode->IsOnAnimation());
    EXPECT_EQ(titleBarNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
    EXPECT_EQ(titleBarNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
}

/**
 * @tc.name: SystemTransitionPopFinish001
 * @tc.desc: Branch: if (animationId_ != animationId) { => true
 *           Expect: return false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPopFinish001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);

    EXPECT_FALSE(destNode->SystemTransitionPopFinish(BRANCH_TEST_ANIMATION_ID + 1));
    EXPECT_TRUE(destNode->IsOnAnimation());
}

/**
 * @tc.name: SystemTransitionPopFinish002
 * @tc.desc: Branch: if (animationId_ != animationId) { => false
 *                   if (GetTransitionType() != PageTransitionType::EXIT_POP) { => false
 *                   if (isNeedCleanContent) { => true
 *                   if (IsNeedContentTransition()) { => true
 *                   Expect: return true and eventHub re-enabled
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPopFinish002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);
    destNode->SetTransitionType(PageTransitionType::EXIT_POP);
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(false);
    auto mockRenderContext = AceType::DynamicCast<MockRenderContext>(destNode->GetRenderContext());
    ASSERT_NE(mockRenderContext, nullptr);
    mockRenderContext->SetActualForegroundColor(Color::RED);

    EXPECT_TRUE(destNode->SystemTransitionPopFinish(BRANCH_TEST_ANIMATION_ID, false));
    EXPECT_FALSE(destNode->IsOnAnimation());
    EXPECT_TRUE(eventHub->enabled_);
    EXPECT_EQ(mockRenderContext->GetTranslateXYProperty().GetX(), 0.0f);
}

/**
 * @tc.name: SystemTransitionPopFinish003
 * @tc.desc: Branch: if (GetTransitionType() != PageTransitionType::EXIT_POP) { => true
 *                   Expect: return false with another transition
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPopFinish003, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);
    destNode->SetTransitionType(PageTransitionType::ENTER_POP);

    EXPECT_FALSE(destNode->SystemTransitionPopFinish(BRANCH_TEST_ANIMATION_ID));
    EXPECT_FALSE(destNode->IsOnAnimation());
}

/**
 * @tc.name: SystemTransitionPopFinish004
 * @tc.desc: Branch: if (preTitleNode && IsNeedTitleTransition()) { => true
 *                   if (preBackIcon) { => true
 *                   Expect: titleBar and back button restored
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, SystemTransitionPopFinish004, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->UpdateAnimationId(BRANCH_TEST_ANIMATION_ID);
    destNode->SetIsOnAnimation(true);
    destNode->SetTransitionType(PageTransitionType::EXIT_POP);
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto backButton = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(backButton, nullptr);
    titleBarNode->SetBackButton(backButton);
    destNode->SetTitleBarNode(titleBarNode);
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(false);

    EXPECT_TRUE(destNode->SystemTransitionPopFinish(BRANCH_TEST_ANIMATION_ID));
    EXPECT_TRUE(eventHub->enabled_);
    EXPECT_FALSE(destNode->IsOnAnimation());
    EXPECT_EQ(titleBarNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
    EXPECT_EQ(backButton->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
}

/**
 * @tc.name: InitSoftTransitionPush001
 * @tc.desc: Branch: if (transitionIn) { => true
 *                   if (needContentAnimation) { => true
 *                   SystemProperties::IsSoftPageTransition() => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, InitSoftTransitionPush001, TestSize.Level1)
{
    auto backupSoftPageTransition = SystemProperties::softPagetransition_;
    SystemProperties::softPagetransition_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    destNode->SetIsOnAnimation(false);

    destNode->InitSoftTransitionPush(true);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::ENTER_PUSH);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 150.0f);

    destNode->InitSoftTransitionPush(false);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::EXIT_PUSH);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
    SystemProperties::softPagetransition_ = backupSoftPageTransition;
}

/**
 * @tc.name: InitSoftTransitionPush002
 * @tc.desc: Branch: if (NeedRemoveInPush()) { => true
 *                   Expect: eventHub disabled
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, InitSoftTransitionPush002, TestSize.Level1)
{
    auto backupSoftPageTransition = SystemProperties::softPagetransition_;
    SystemProperties::softPagetransition_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    destNode->SetNeedRemoveInPush(true);
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);

    destNode->InitSoftTransitionPush(false);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::EXIT_PUSH);
    EXPECT_FALSE(eventHub->enabled_);
    SystemProperties::softPagetransition_ = backupSoftPageTransition;
}

/**
 * @tc.name: InitSoftTransitionPop001
 * @tc.desc: Branch: if (isTransitionIn) { => true
 *                   if (needContentAnimation) { => true
 *                   Branch: if (isTransitionIn) { => false
 *                   GetEventHub<EventHub>()->SetEnabledInternal(false)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, InitSoftTransitionPop001, TestSize.Level1)
{
    auto backupSoftPageTransition = SystemProperties::softPagetransition_;
    SystemProperties::softPagetransition_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto eventHub = destNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabledInternal(true);

    destNode->InitSoftTransitionPop(true);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::ENTER_POP);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), -75.0f);

    destNode->InitSoftTransitionPop(false);
    EXPECT_EQ(destNode->GetTransitionType(), PageTransitionType::EXIT_POP);
    EXPECT_TRUE(destNode->IsOnAnimation());
    EXPECT_FALSE(eventHub->enabled_);
    SystemProperties::softPagetransition_ = backupSoftPageTransition;
}

/**
 * @tc.name: StartSoftTransitionPush001
 * @tc.desc: Branch: if (transitionIn) { => true
 *                   if (needContentAnimation) { => true
 *                   Branch: if (transitionIn) { => false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, StartSoftTransitionPush001, TestSize.Level1)
{
    auto backupSoftPageTransition = SystemProperties::softPagetransition_;
    SystemProperties::softPagetransition_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));

    destNode->StartSoftTransitionPush(true);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
    destNode->StartSoftTransitionPush(false);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), -75.0f);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
    SystemProperties::softPagetransition_ = backupSoftPageTransition;
}

/**
 * @tc.name: StartSoftTransitionPop001
 * @tc.desc: Branch: if (transitionIn) { => true
 *                   if (needContentAnimation) { => true
 *                   Branch: if (transitionIn) { => false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, StartSoftTransitionPop001, TestSize.Level1)
{
    auto backupSoftPageTransition = SystemProperties::softPagetransition_;
    SystemProperties::softPagetransition_ = true;
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));

    destNode->StartSoftTransitionPop(true);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 0.0f);
    destNode->StartSoftTransitionPop(false);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetX(), 150.0f);
    EXPECT_EQ(destNode->GetRenderContext()->GetTranslateXYProperty().GetY(), 0.0f);
    SystemProperties::softPagetransition_ = backupSoftPageTransition;
}

/**
 * @tc.name: InitDialogTransition001
 * @tc.desc: Branch: if (systemTransitionType_ == NONE || systemTransitionType_ == TITLE) { => true
 *                   Expect: early return without touching content translate
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, InitDialogTransition001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->SetContentNode(contentNode);

    destNode->SetSystemTransitionType(NavigationSystemTransitionType::NONE);
    destNode->InitDialogTransition(false);
    EXPECT_FALSE(contentNode->GetRenderContext()->GetTransformTranslate().has_value());
    destNode->SetSystemTransitionType(NavigationSystemTransitionType::TITLE);
    destNode->InitDialogTransition(true);
    EXPECT_FALSE(contentNode->GetRenderContext()->GetTransformTranslate().has_value());
}

/**
 * @tc.name: InitDialogTransition002
 * @tc.desc: Branch: if (isZeroY) { => true
 *                   Expect: content translate reset to (0, 0, 0)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, InitDialogTransition002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->SetContentNode(contentNode);
    destNode->SetSystemTransitionType(NavigationSystemTransitionType::CONTENT);

    destNode->InitDialogTransition(true);
    auto translate = contentNode->GetRenderContext()->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    EXPECT_EQ(translate.value(), TranslateOptions(0.0f, 0.0f, 0.0f));
}

/**
 * @tc.name: InitDialogTransition003
 * @tc.desc: Branch: if (isZeroY) { => false
 *                   CalcContentTranslateForDialog: default angle => y = frame height
 *                   CalcContentTranslateForDialog: ROTATION_90 => x = frame width
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, InitDialogTransition003, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->SetContentNode(contentNode);
    destNode->SetSystemTransitionType(NavigationSystemTransitionType::CONTENT);

    destNode->InitDialogTransition(false);
    auto translate = contentNode->GetRenderContext()->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    EXPECT_EQ(translate.value(), TranslateOptions(0.0f, BRANCH_TEST_FRAME_HEIGHT, 0.0f));

    destNode->SetPageRotateAngle(ROTATION_90);
    destNode->InitDialogTransition(false);
    translate = contentNode->GetRenderContext()->GetTransformTranslate();
    ASSERT_TRUE(translate.has_value());
    EXPECT_EQ(translate.value(), TranslateOptions(BRANCH_TEST_FRAME_WIDTH, 0.0f, 0.0f));
}

/**
 * @tc.name: ToDumpStringTypeCases001
 * @tc.desc: Branch: case NavDestinationType::PROXY => true
 *                   case NavDestinationType::RELATED => true
 *                   case NavDestinationType::HOME => true
 *                   default => true (INVALID)
 *                   Mode DIALOG / IsOnShow FALSE branches
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, ToDumpStringTypeCases001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto navDestinationPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    navDestinationPattern->SetName("dumpPage");
    navDestinationPattern->navDestinationId_ = 1;
    navDestinationPattern->SetIsOnShow(true);
    destNode->SetIndex(3);
    destNode->SetNavDestinationMode(NavDestinationMode::DIALOG);

    destNode->SetNavDestinationType(NavDestinationType::PROXY);
    std::string dumpString = destNode->ToDumpString();
    EXPECT_NE(dumpString.find("navDestinationType: \"PROXY\""), std::string::npos);
    EXPECT_NE(dumpString.find("Mode: \"DIALOG\""), std::string::npos);
    EXPECT_NE(dumpString.find("IsOnShow: \"TRUE\""), std::string::npos);
    EXPECT_NE(dumpString.find("Name: \"dumpPage\""), std::string::npos);

    destNode->SetNavDestinationType(NavDestinationType::RELATED);
    dumpString = destNode->ToDumpString();
    EXPECT_NE(dumpString.find("navDestinationType: \"RELATED\""), std::string::npos);

    destNode->SetNavDestinationType(NavDestinationType::HOME);
    dumpString = destNode->ToDumpString();
    EXPECT_NE(dumpString.find("navDestinationType: \"HOME\""), std::string::npos);

    destNode->SetNavDestinationType(static_cast<NavDestinationType>(99));
    dumpString = destNode->ToDumpString();
    EXPECT_NE(dumpString.find("navDestinationType: \"INVALID\""), std::string::npos);

    navDestinationPattern->SetIsOnShow(false);
    dumpString = destNode->ToDumpString();
    EXPECT_NE(dumpString.find("IsOnShow: \"FALSE\""), std::string::npos);
    EXPECT_NE(dumpString.find("Count: "), std::string::npos);
    EXPECT_NE(dumpString.find("Depth: "), std::string::npos);
}

/**
 * @tc.name: CollectTextNodeAsRenderGroup001
 * @tc.desc: Branch: while (!childrenLoopQueue.empty() && remainTextNodeNeedRenderGroup > 0)
 *                   for 55 text nodes only the first 50 are collected
 *                   if (remainTextNodeNeedRenderGroup <= 0) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, CollectTextNodeAsRenderGroup001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->SetContentNode(contentNode);
    std::vector<RefPtr<FrameNode>> textNodes;
    for (int32_t i = 0; i < 55; ++i) {
        auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
        ASSERT_NE(textNode, nullptr);
        contentNode->AddChild(textNode);
        textNodes.emplace_back(textNode);
    }

    destNode->CollectTextNodeAsRenderGroup(false);
    // only the first MAX_RENDER_GROUP_TEXT_NODE_COUNT(50) text nodes are marked
    EXPECT_EQ(destNode->textNodeList_.size(), 50);
    auto firstPattern = textNodes[0]->GetPattern<TextPattern>();
    ASSERT_NE(firstPattern, nullptr);
    EXPECT_TRUE(firstPattern->afterLayoutCallback_.has_value());
    auto lastPattern = textNodes[54]->GetPattern<TextPattern>();
    ASSERT_NE(lastPattern, nullptr);
    EXPECT_FALSE(lastPattern->afterLayoutCallback_.has_value());
}

/**
 * @tc.name: CollectTextNodeAsRenderGroup002
 * @tc.desc: Branch: if (!frameNode || (frameNode->GetTag() != V2::TEXT_ETS_TAG)) { => true (non text node)
 *                   if (layoutProperty->GetTextOverflowValue(...) == TextOverflow::MARQUEE) { => true
 *                   Expect: marquee text and non-text node are skipped
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, CollectTextNodeAsRenderGroup002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->SetContentNode(contentNode);
    auto marqueeTextNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(marqueeTextNode, nullptr);
    auto marqueeLayoutProperty = marqueeTextNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(marqueeLayoutProperty, nullptr);
    marqueeLayoutProperty->UpdateTextOverflow(TextOverflow::MARQUEE);
    contentNode->AddChild(marqueeTextNode);
    auto nonTextNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(nonTextNode, nullptr);
    contentNode->AddChild(nonTextNode);

    destNode->CollectTextNodeAsRenderGroup(false);
    EXPECT_TRUE(destNode->textNodeList_.empty());
    auto marqueePattern = marqueeTextNode->GetPattern<TextPattern>();
    ASSERT_NE(marqueePattern, nullptr);
    EXPECT_FALSE(marqueePattern->afterLayoutCallback_.has_value());
}

/**
 * @tc.name: CollectTextNodeAsRenderGroup003
 * @tc.desc: Branch: if (!renderContext || renderContext->GetRenderGroupValue(false)) { => true
 *                   Expect: node already in render group is skipped
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, CollectTextNodeAsRenderGroup003, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->SetContentNode(contentNode);
    auto groupedTextNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(groupedTextNode, nullptr);
    contentNode->AddChild(groupedTextNode);
    groupedTextNode->GetRenderContext()->UpdateRenderGroup(true);
    ASSERT_TRUE(groupedTextNode->GetRenderContext()->GetRenderGroupValue(false));

    destNode->CollectTextNodeAsRenderGroup(true);
    EXPECT_TRUE(destNode->textNodeList_.empty());
    auto groupedPattern = groupedTextNode->GetPattern<TextPattern>();
    ASSERT_NE(groupedPattern, nullptr);
    EXPECT_FALSE(groupedPattern->afterLayoutCallback_.has_value());
}

/**
 * @tc.name: CollectTextNodeAsRenderGroup004
 * @tc.desc: Branch: ReleaseTextNodeList loop for collected nodes
 *                   Expect: release clears list and unregisters callbacks
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, CollectTextNodeAsRenderGroup004, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->SetContentNode(contentNode);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);
    contentNode->AddChild(textNode);
    destNode->CollectTextNodeAsRenderGroup(false);
    auto textPattern = textNode->GetPattern<TextPattern>();
    ASSERT_NE(textPattern, nullptr);
    EXPECT_EQ(destNode->textNodeList_.size(), 1);
    EXPECT_TRUE(textPattern->afterLayoutCallback_.has_value());

    destNode->ReleaseTextNodeList();
    EXPECT_TRUE(destNode->textNodeList_.empty());
    EXPECT_FALSE(textPattern->afterLayoutCallback_.has_value());
}

/**
 * @tc.name: UpdateTextNodeListAsRenderGroup001
 * @tc.desc: Branch: if (isPopPage) { => true
 *                   Expect: pop page collects text render group synchronously
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, UpdateTextNodeListAsRenderGroup001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->SetContentNode(contentNode);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);
    contentNode->AddChild(textNode);

    destNode->UpdateTextNodeListAsRenderGroup(true, nullptr);
    EXPECT_EQ(destNode->textNodeList_.size(), 1);
}

/**
 * @tc.name: NavDestinationLayoutToolbarManager001
 * @tc.desc: Branch: Layout: if (navigationNode) { => true
 *                   if (navigationPattern && navDestinationPattern) { => true
 *                   if (toolbarManager && toolbarManager->GetIsMoveUp() && barStyle == BarStyle::STACK) { => true
 *                   Expect: decorBarHeight from toolbarManager title height
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, NavDestinationLayoutToolbarManager001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->AddChild(contentNode);
    destNode->SetContentNode(contentNode);
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    destNode->AddChild(titleBarNode);
    destNode->SetTitleBarNode(titleBarNode);
    auto navDestinationPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    navDestinationPattern->SetTitleBarStyle(BarStyle::STACK);
    auto navigationNode = CreateNavigationForBranchTest();
    BindNavigationForBranchTest(destNode, navigationNode);
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto toolbarManager = AceType::MakeRefPtr<ToolbarManager>();
    ASSERT_NE(toolbarManager, nullptr);
    toolbarManager->SetIsMoveUp(true);
    toolbarManager->SetTitleHeight(Dimension(50.0f, DimensionUnit::PX));
    navigationPattern->toolbarManager_ = toolbarManager;

    auto algorithm = navDestinationPattern->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto layoutWrapper = destNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto layoutProperty = destNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF constraint;
    constraint.selfIdealSize = OptionalSizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT);
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->contentConstraint_ = constraint;
    layoutWrapper->layoutProperty_ = layoutProperty;

    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    // CalculateTitlebarOffset returns 0 in mock env, so offsetY equals decorBarHeight.
    EXPECT_FLOAT_EQ(navDestinationPattern->GetTitleBarOffsetY(), 50.0f);
}

/**
 * @tc.name: NavDestinationMeasureTitleHeight001
 * @tc.desc: Branch: MeasureTitleBar: if (titleBarLayoutProperty->HasTitleHeight()) { => true
 *                   Expect: titleBar height from propTitleHeight_
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, NavDestinationMeasureTitleHeight001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->AddChild(contentNode);
    destNode->SetContentNode(contentNode);
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto titleNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(titleNode, nullptr);
    titleBarNode->title_ = titleNode;
    destNode->AddChild(titleBarNode);
    destNode->SetTitleBarNode(titleBarNode);
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    ASSERT_NE(titleBarLayoutProperty, nullptr);
    titleBarLayoutProperty->propTitleHeight_ = Dimension(64.0f, DimensionUnit::PX);
    auto navDestinationPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);

    auto algorithm = navDestinationPattern->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto layoutWrapper = destNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto layoutProperty = destNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF constraint;
    constraint.selfIdealSize = OptionalSizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT);
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->contentConstraint_ = constraint;
    layoutWrapper->layoutProperty_ = layoutProperty;

    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_FLOAT_EQ(navDestinationPattern->GetTitleBarHeight(), 64.0f);
}

/**
 * @tc.name: NavDestinationMeasureContainerModalTitleHeight001
 * @tc.desc: Branch: GetContainerModalTitleHeightIfNeeded: NeedAvoidContainerModal() => true
 *                   IsFullPageNavigation() => true
 *                   NearEqual(navigationSize.Height(), navDestSize.Height()) => true
 *                   height > 0 => true
 *                   MeasureTitleBar: if (containerModalTitleHeight.has_value() && !isCustomTitleBarSize) { => true
 *                   Expect: titleBar uses container modal title height
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, NavDestinationMeasureContainerModalTitleHeight001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto titleBarNode = SetupNavDestinationContentAndTitleBar(destNode);
    ASSERT_NE(titleBarNode, nullptr);
    auto navDestinationPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    auto navigationNode = CreateNavigationForBranchTest();
    BindNavigationForBranchTest(destNode, navigationNode);
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->isFullPageNavigation_ = true;
    navigationPattern->SetNavigationSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto avoidInfoManager = pipeline->GetAvoidInfoManager();
    ASSERT_NE(avoidInfoManager, nullptr);
    ContainerModalAvoidInfo avoidInfo;
    avoidInfo.needAvoid = true;
    avoidInfo.titleHeight = 36;
    avoidInfoManager->SetAvoidInfo(avoidInfo);

    auto algorithm = navDestinationPattern->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto layoutWrapper = destNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto layoutProperty = destNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF constraint;
    constraint.selfIdealSize = OptionalSizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT);
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->contentConstraint_ = constraint;
    layoutWrapper->layoutProperty_ = layoutProperty;

    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_FLOAT_EQ(navDestinationPattern->GetTitleBarHeight(), 36.0f);
    EXPECT_TRUE(titleBarNode->UseContainerModalTitleHeight());
    EXPECT_TRUE(titleBarNode->NeedAvoidContainerModal());
    // restore avoid info to avoid affecting other cases
    avoidInfoManager->SetAvoidInfo(ContainerModalAvoidInfo {});
}

/**
 * @tc.name: NavDestinationMeasureContainerModalTitleHeight002
 * @tc.desc: Branch: GetContainerModalTitleHeightIfNeeded: IsFullPageNavigation() => false
 *                   Expect: titleBar falls back to title height property
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, NavDestinationMeasureContainerModalTitleHeight002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto titleBarNode = SetupNavDestinationContentAndTitleBar(destNode);
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    ASSERT_NE(titleBarLayoutProperty, nullptr);
    titleBarLayoutProperty->propTitleHeight_ = Dimension(48.0f, DimensionUnit::PX);
    auto navDestinationPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    auto navigationNode = CreateNavigationForBranchTest();
    BindNavigationForBranchTest(destNode, navigationNode);
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    // isFullPageNavigation_ stays false: GetContainerModalTitleHeightIfNeeded returns nullopt.
    navigationPattern->SetNavigationSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto avoidInfoManager = pipeline->GetAvoidInfoManager();
    ASSERT_NE(avoidInfoManager, nullptr);
    ContainerModalAvoidInfo avoidInfo;
    avoidInfo.needAvoid = true;
    avoidInfo.titleHeight = 36;
    avoidInfoManager->SetAvoidInfo(avoidInfo);

    auto algorithm = navDestinationPattern->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto layoutWrapper = destNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto layoutProperty = destNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF constraint;
    constraint.selfIdealSize = OptionalSizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT);
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->contentConstraint_ = constraint;
    layoutWrapper->layoutProperty_ = layoutProperty;

    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_FLOAT_EQ(navDestinationPattern->GetTitleBarHeight(), 48.0f);
    EXPECT_FALSE(titleBarNode->UseContainerModalTitleHeight());
    EXPECT_FALSE(titleBarNode->NeedAvoidContainerModal());
    // restore avoid info to avoid affecting other cases
    avoidInfoManager->SetAvoidInfo(ContainerModalAvoidInfo {});
}

/**
 * @tc.name: NavDestinationLayoutContentIgnoreOpts001
 * @tc.desc: Branch: LayoutContent: if (layoutProperty && layoutProperty->IsIgnoreOptsValid()) { => true
 *                   barStyle STANDARD => offsetY reset to 0
 *                   Expect: content offset keeps avoid keyboard offset only
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, NavDestinationLayoutContentIgnoreOpts001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->AddChild(contentNode);
    destNode->SetContentNode(contentNode);
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto titleNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(titleNode, nullptr);
    titleBarNode->title_ = titleNode;
    destNode->AddChild(titleBarNode);
    destNode->SetTitleBarNode(titleBarNode);
    auto navDestinationPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    navDestinationPattern->SetAvoidKeyboardOffset(30.0f);
    IgnoreLayoutSafeAreaOpts opts = { .type = NG::LAYOUT_SAFE_AREA_TYPE_KEYBOARD,
        .edges = NG::LAYOUT_SAFE_AREA_EDGE_TOP };
    contentNode->GetLayoutProperty()->UpdateIgnoreLayoutSafeAreaOpts(opts);

    auto algorithm = navDestinationPattern->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto layoutWrapper = destNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto layoutProperty = destNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF constraint;
    constraint.selfIdealSize = OptionalSizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT);
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->contentConstraint_ = constraint;
    layoutWrapper->layoutProperty_ = layoutProperty;

    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    auto contentWrapper = layoutWrapper->GetOrCreateChildByIndex(0, false);
    ASSERT_NE(contentWrapper, nullptr);
    EXPECT_FLOAT_EQ(contentWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
    EXPECT_FLOAT_EQ(contentWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(),
        30.0f + static_cast<float>(SINGLE_LINE_TITLEBAR_HEIGHT.ConvertToPx()));
}

/**
 * @tc.name: NavDestinationLayoutContentIgnoreOpts002
 * @tc.desc: Branch: LayoutContent: barStyle == BarStyle::SAFE_AREA_PADDING && !NearZero(titleBarOffsetY)
 *                   => offsetY kept from safe expand
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, NavDestinationLayoutContentIgnoreOpts002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(contentNode, nullptr);
    destNode->AddChild(contentNode);
    destNode->SetContentNode(contentNode);
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto titleNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(titleNode, nullptr);
    titleBarNode->title_ = titleNode;
    destNode->AddChild(titleBarNode);
    destNode->SetTitleBarNode(titleBarNode);
    auto navDestinationPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    navDestinationPattern->SetTitleBarStyle(BarStyle::SAFE_AREA_PADDING);
    navDestinationPattern->SetTitleBarOffsetY(10.0f);
    navDestinationPattern->SetAvoidKeyboardOffset(30.0f);
    IgnoreLayoutSafeAreaOpts opts = { .type = NG::LAYOUT_SAFE_AREA_TYPE_KEYBOARD,
        .edges = NG::LAYOUT_SAFE_AREA_EDGE_TOP };
    contentNode->GetLayoutProperty()->UpdateIgnoreLayoutSafeAreaOpts(opts);

    auto algorithm = navDestinationPattern->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto layoutWrapper = destNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto layoutProperty = destNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF constraint;
    constraint.selfIdealSize = OptionalSizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT);
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->contentConstraint_ = constraint;
    layoutWrapper->layoutProperty_ = layoutProperty;

    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    auto contentWrapper = layoutWrapper->GetOrCreateChildByIndex(0, false);
    ASSERT_NE(contentWrapper, nullptr);
    EXPECT_FLOAT_EQ(contentWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
    EXPECT_FLOAT_EQ(contentWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), 30.0f);
}

/**
 * @tc.name: ReCalcNavDestinationSize001
 * @tc.desc: Branch: if (NearZero(size.Height())) { => true
 *                   Expect: height filled with pipeline root height
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, ReCalcNavDestinationSize001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto layoutWrapper = destNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    NavDestinationLayoutAlgorithm algorithm;
    SizeF size(100.0f, 0.0f);
    algorithm.ReCalcNavDestinationSize(AceType::RawPtr(layoutWrapper), size);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    EXPECT_FLOAT_EQ(size.Height(), static_cast<float>(pipeline->GetRootHeight()));
    EXPECT_FLOAT_EQ(layoutWrapper->GetGeometryNode()->GetFrameSize().Height(),
        static_cast<float>(pipeline->GetRootHeight()));
}

/**
 * @tc.name: ReCalcNavDestinationSize002
 * @tc.desc: Branch: if (NearZero(size.Height())) { => false
 *                   Expect: padding added to size
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, ReCalcNavDestinationSize002, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto layoutWrapper = destNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    PaddingProperty padding;
    padding.left = CalcLength(5.0f, DimensionUnit::PX);
    padding.right = CalcLength(6.0f, DimensionUnit::PX);
    padding.top = CalcLength(7.0f, DimensionUnit::PX);
    padding.bottom = CalcLength(8.0f, DimensionUnit::PX);
    layoutWrapper->GetLayoutProperty()->UpdatePadding(padding);
    NavDestinationLayoutAlgorithm algorithm;
    SizeF size(100.0f, 50.0f);
    algorithm.ReCalcNavDestinationSize(AceType::RawPtr(layoutWrapper), size);
    EXPECT_FLOAT_EQ(size.Width(), 111.0f);
    EXPECT_FLOAT_EQ(size.Height(), 65.0f);
    EXPECT_FLOAT_EQ(layoutWrapper->GetGeometryNode()->GetFrameSize().Width(), 111.0f);
    EXPECT_FLOAT_EQ(layoutWrapper->GetGeometryNode()->GetFrameSize().Height(), 65.0f);
}

/**
 * @tc.name: NavDestinationIsDestSizeMatchNavigation001
 * @tc.desc: Branch: IsDestSizeMatchNavigation: rotateAngle has value and != ROTATION_0 => true
 *                   rotateAngle empty + navigationSize equals destSize => true
 *                   rotateAngle empty + navigationSize differs => false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationGroupNodeTestNg, NavDestinationIsDestSizeMatchNavigation001, TestSize.Level1)
{
    auto destNode = CreateNavDestinationForBranchTest();
    ASSERT_NE(destNode, nullptr);
    auto navDestinationPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    auto navigationNode = CreateNavigationForBranchTest();
    BindNavigationForBranchTest(destNode, navigationNode);
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));
    destNode->GetGeometryNode()->SetFrameSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT));

    auto algorithm = navDestinationPattern->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto layoutWrapper = destNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto layoutProperty = destNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF constraint;
    constraint.selfIdealSize = OptionalSizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT);
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->contentConstraint_ = constraint;
    layoutWrapper->layoutProperty_ = layoutProperty;

    // rotation angle path: matched without navigation size comparison
    destNode->SetPageRotateAngle(ROTATION_90);
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_TRUE(destNode->IsSizeMatchNavigation());

    // equal size path
    destNode->SetPageRotateAngle(ROTATION_0);
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_TRUE(destNode->IsSizeMatchNavigation());

    // different size path
    navigationPattern->SetNavigationSize(SizeF(BRANCH_TEST_FRAME_WIDTH, BRANCH_TEST_FRAME_HEIGHT + 10.0f));
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_FALSE(destNode->IsSizeMatchNavigation());
}

} // namespace OHOS::Ace::NG
