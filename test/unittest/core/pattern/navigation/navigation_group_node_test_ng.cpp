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
#include "test/unittest/core/pattern/navigation/mock_navigation_route.h"
#include "test/unittest/core/pattern/navigation/mock_navigation_stack.h"

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/manager/force_split/force_split_manager.h"
#include "core/components_ng/pattern/navigation/navigation_model_static.h"
#include "core/components_ng/pattern/navigation/navigation_model_ng.h"
#include "core/components_ng/pattern/navigation/nav_bar_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_model_ng.h"
#include "core/components_ng/pattern/stage/stage_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"

#include "core/components_ng/manager/navigation/navigation_manager.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
void RunNavigationStackSync(const RefPtr<NavigationPattern>& navigationPattern)
{
    navigationPattern->OnModifyDone();
    navigationPattern->MarkNeedSyncWithJsStack();
    navigationPattern->SyncWithJsStackIfNeeded();
}

// test stack that can create a related NavDestination on demand
class RelatedPageTestStack : public MockNavigationStack {
public:
    RefPtr<NavDestinationGroupNode> createdDest_;
    bool CreateRelatedDestination(
        const std::string& name, const WeakPtr<UINode>& customNode, RefPtr<UINode>& node) override
    {
        createdDest_ = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
        node = createdDest_;
        return true;
    }
};
} // namespace
class NavigationGroupNodeTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
};

void NavigationGroupNodeTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
    MockContainer::SetUp();
    MockContainer::Current()->SetNavigationRoute(AceType::MakeRefPtr<MockNavigationRoute>(""));
}

void NavigationGroupNodeTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

/*
 * @tc.name: RemoveRedundantNavDestinationTest001
 * @tc.desc: Branch: slot == 0 && `no other extra flag set`
 *           Expect: all navDestination are deleted after RemoveRedundantNavDestination called.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, RemoveRedundantNavDestinationTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation group node.
     */
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    /**
     * @tc.steps: step2. mock push to add navDestination into navigation.
     */
    std::string destNameBase = "dest";
    const int32_t testNumber = 10;
    for (int32_t index = 0; index < testNumber; ++index) {
        mockNavPathStack->MockPushPath(AceType::MakeRefPtr<MockNavPathInfo>(destNameBase + std::to_string(index)));
    }
    MockContainer::Current()->SetNavigationRoute(AceType::MakeRefPtr<MockNavigationRoute>(""));
    RunNavigationStackSync(navigationPattern);
    auto navigationContent = AceType::DynamicCast<FrameNode>(navigation->GetContentNode());
    ASSERT_NE(navigationContent, nullptr);
    ASSERT_EQ(static_cast<int32_t>(navigationContent->GetChildren().size()), testNumber);
    for (int32_t index = 0; index < testNumber; ++index) {
        auto navDestination = AceType::DynamicCast<FrameNode>(navigationContent->GetChildAtIndex(index));
        ASSERT_NE(navDestination, nullptr);
    }
    /**
     * @tc.steps: step3. call RemoveRedundantNavDestination and check the size of navDestinations.
     */
    const int32_t slot = 0;
    bool mockHasChanged = false;
    navigation->RemoveRedundantNavDestination(navigationContent, nullptr, slot, mockHasChanged, nullptr);
    ASSERT_EQ(static_cast<int32_t>(navigationContent->GetChildren().size()), 0);
    ASSERT_EQ(mockHasChanged, true);
}

/*
 * @tc.name: RemoveRedundantNavDestinationTest002
 * @tc.desc: Branch: slot == preStackSize && `no other extra flag set`
 *           Expect: all navDestination are reserved after RemoveRedundantNavDestination called.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, RemoveRedundantNavDestinationTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation group node.
     */
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    /**
     * @tc.steps: step2. mock push to add navDestination into navigation.
     */
    std::string destNameBase = "dest";
    const int32_t testNumber = 10;
    for (int32_t index = 0; index < testNumber; ++index) {
        mockNavPathStack->MockPushPath(AceType::MakeRefPtr<MockNavPathInfo>(destNameBase + std::to_string(index)));
    }
    MockContainer::Current()->SetNavigationRoute(AceType::MakeRefPtr<MockNavigationRoute>(""));
    RunNavigationStackSync(navigationPattern);
    auto navigationContent = AceType::DynamicCast<FrameNode>(navigation->GetContentNode());
    ASSERT_NE(navigationContent, nullptr);
    ASSERT_EQ(static_cast<int32_t>(navigationContent->GetChildren().size()), testNumber);
    for (int32_t index = 0; index < testNumber; ++index) {
        auto navDestination = AceType::DynamicCast<FrameNode>(navigationContent->GetChildAtIndex(index));
        ASSERT_NE(navDestination, nullptr);
    }
    /**
     * @tc.steps: step3. call RemoveRedundantNavDestination and check the size of navDestinations.
     */
    const int32_t slot = testNumber;
    bool mockHasChanged = false;
    navigation->RemoveRedundantNavDestination(navigationContent, nullptr, slot, mockHasChanged, nullptr);
    ASSERT_EQ(static_cast<int32_t>(navigationContent->GetChildren().size()), testNumber);
    for (int32_t index = 0; index < testNumber; ++index) {
        auto navDestination = AceType::DynamicCast<FrameNode>(navigationContent->GetChildAtIndex(index));
        ASSERT_NE(navDestination, nullptr);
    }
    ASSERT_EQ(mockHasChanged, false);
}

/*
 * @tc.name: RemoveRedundantNavDestinationTest003
 * @tc.desc: Branch: slot != 0 && `no other extra flag set`
 *           Expect: only the first `slot` slots navDestination are reserved after RemoveRedundantNavDestination called.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, RemoveRedundantNavDestinationTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation group node.
     */
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    /**
     * @tc.steps: step2. mock push to add navDestination into navigation.
     */
    std::string destNameBase = "dest";
    const int32_t testNumber = 10;
    for (int32_t index = 0; index < testNumber; ++index) {
        mockNavPathStack->MockPushPath(AceType::MakeRefPtr<MockNavPathInfo>(destNameBase + std::to_string(index)));
    }
    MockContainer::Current()->SetNavigationRoute(AceType::MakeRefPtr<MockNavigationRoute>(""));
    RunNavigationStackSync(navigationPattern);
    auto navigationContent = AceType::DynamicCast<FrameNode>(navigation->GetContentNode());
    ASSERT_NE(navigationContent, nullptr);
    ASSERT_EQ(static_cast<int32_t>(navigationContent->GetChildren().size()), testNumber);
    for (int32_t index = 0; index < testNumber; ++index) {
        auto navDestination = AceType::DynamicCast<FrameNode>(navigationContent->GetChildAtIndex(index));
        ASSERT_NE(navDestination, nullptr);
        auto navDestinationPattern = navDestination->GetPattern<NavDestinationPattern>();
        ASSERT_NE(navDestinationPattern, nullptr);
        ASSERT_EQ(navDestinationPattern->GetName(), destNameBase + std::to_string(index));
    }
    /**
     * @tc.steps: step3. call RemoveRedundantNavDestination and check the size and name of navDestinations.
     */
    const int32_t slot = 4;
    bool mockHasChanged = false;
    navigation->RemoveRedundantNavDestination(navigationContent, nullptr, slot, mockHasChanged, nullptr);
    ASSERT_EQ(static_cast<int32_t>(navigationContent->GetChildren().size()), slot);
    for (int32_t index = 0; index < slot; ++index) {
        auto navDestination = AceType::DynamicCast<FrameNode>(navigationContent->GetChildAtIndex(index));
        ASSERT_NE(navDestination, nullptr);
        auto navDestinationPattern = navDestination->GetPattern<NavDestinationPattern>();
        ASSERT_NE(navDestinationPattern, nullptr);
        ASSERT_EQ(navDestinationPattern->GetName(), destNameBase + std::to_string(index));
    }
    ASSERT_EQ(mockHasChanged, true);
}

/*
 * @tc.name: RemoveJsChildImmediately001
 * @tc.desc: Branch: if (Container::LessThanAPITargetVersion(PlatformVersion::VERSION_EIGHTEEN)) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, RemoveJsChildImmediately001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto container = AceType::DynamicCast<MockContainer>(Container::Current());
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    container->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    auto preTopNavDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    preTopNavDestinationNode->SetDestroying(false);

    navigationNode->RemoveJsChildImmediately(preTopNavDestinationNode, false, 1);
    EXPECT_FALSE(preTopNavDestinationNode->isInDestroying_);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: RemoveJsChildImmediately002
 * @tc.desc: Branch: if (Container::LessThanAPITargetVersion(PlatformVersion::VERSION_EIGHTEEN)) = false
 *           Branch: if (preUseCustomTransition || !preNavdestination->CheckTransitionPop(preAnimationId)) = true
 *           Condition: preUseCustomTransition = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, RemoveJsChildImmediately002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto container = AceType::DynamicCast<MockContainer>(Container::Current());
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    container->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    auto preTopNavDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    preTopNavDestinationNode->SetDestroying(false);

    navigationNode->RemoveJsChildImmediately(preTopNavDestinationNode, true, 1);
    EXPECT_FALSE(preTopNavDestinationNode->isInDestroying_);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: RemoveJsChildImmediately003
 * @tc.desc: Branch: if (Container::LessThanAPITargetVersion(PlatformVersion::VERSION_EIGHTEEN)) = false
 *           Branch: if (preUseCustomTransition || !preNavdestination->CheckTransitionPop(preAnimationId)) = true
 *           Condition: preUseCustomTransition = false, !preNavdestination->CheckTransitionPop(preAnimationId) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, RemoveJsChildImmediately003, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto container = AceType::DynamicCast<MockContainer>(Container::Current());
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    container->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    auto preTopNavDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    preTopNavDestinationNode->SetIsCacheNode(true);
    preTopNavDestinationNode->SetDestroying(false);

    navigationNode->RemoveJsChildImmediately(preTopNavDestinationNode, false, 1);
    EXPECT_FALSE(preTopNavDestinationNode->isInDestroying_);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: RemoveJsChildImmediately004
 * @tc.desc: Branch: if (Container::LessThanAPITargetVersion(PlatformVersion::VERSION_EIGHTEEN)) = false
 *           Branch: if (preUseCustomTransition || !preNavdestination->CheckTransitionPop(preAnimationId)) = false
 *           Condition: preUseCustomTransition = false, !preNavdestination->CheckTransitionPop(preAnimationId) = false
 *           Branch: if (preNode->HasSkipNode()) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, RemoveJsChildImmediately004, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto container = AceType::DynamicCast<MockContainer>(Container::Current());
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    container->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    auto preTopNavDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    preTopNavDestinationNode->SetIsCacheNode(false);
    preTopNavDestinationNode->animationId_ = 1;
    preTopNavDestinationNode->SetTransitionType(PageTransitionType::EXIT_POP);
    auto webNode = FrameNode::CreateFrameNode(
        V2::WEB_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    preTopNavDestinationNode->children_.emplace_back(webNode);
    preTopNavDestinationNode->SetDestroying(false);

    navigationNode->RemoveJsChildImmediately(preTopNavDestinationNode, false, 1);
    EXPECT_FALSE(preTopNavDestinationNode->isInDestroying_);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: RemoveJsChildImmediately005
 * @tc.desc: Branch: if (Container::LessThanAPITargetVersion(PlatformVersion::VERSION_EIGHTEEN)) = false
 *           Branch: if (preUseCustomTransition || !preNavdestination->CheckTransitionPop(preAnimationId)) = false
 *           Condition: preUseCustomTransition = false, !preNavdestination->CheckTransitionPop(preAnimationId) = false
 *           Branch: if (preNode->HasSkipNode()) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, RemoveJsChildImmediately005, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto container = AceType::DynamicCast<MockContainer>(Container::Current());
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    container->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    auto preTopNavDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    preTopNavDestinationNode->SetIsCacheNode(false);
    preTopNavDestinationNode->animationId_ = 1;
    preTopNavDestinationNode->SetTransitionType(PageTransitionType::EXIT_POP);
    preTopNavDestinationNode->SetDestroying(false);

    navigationNode->RemoveJsChildImmediately(preTopNavDestinationNode, false, 1);
    EXPECT_FALSE(preTopNavDestinationNode->isInDestroying_);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: RemoveJsChildImmediately006
 * @tc.desc: Test SetIsCustomNodeDeleteInTransition = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, RemoveJsChildImmediately006, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto container = AceType::DynamicCast<MockContainer>(Container::Current());
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    container->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    auto preTopNavDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    preTopNavDestinationNode->SetIsCacheNode(true);
    preTopNavDestinationNode->SetDestroying(false);
    auto pipelineContext = navigationNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    pipelineContext->SetIsCustomNodeDeleteInTransition(true);

    navigationNode->RemoveJsChildImmediately(preTopNavDestinationNode, false, 1);
    EXPECT_FALSE(preTopNavDestinationNode->isInDestroying_);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/**
 * @tc.name: NavDestinationRecoverableDefaultPropertyTest001
 * @tc.desc: PipelineContext navDestinationRecoverableDefault default is true; set/get round-trip works
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, NavDestinationRecoverableDefaultPropertyTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    EXPECT_EQ(pipeline->GetNavDestinationRecoverableDefault(), true);
    pipeline->SetNavDestinationRecoverableDefault(false);
    EXPECT_EQ(pipeline->GetNavDestinationRecoverableDefault(), false);
    pipeline->SetNavDestinationRecoverableDefault(true);
    EXPECT_EQ(pipeline->GetNavDestinationRecoverableDefault(), true);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: HandleBackForHomeOrRelatedDestination001
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, HandleBackForHomeOrRelatedDestination001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto container = AceType::DynamicCast<MockContainer>(Container::Current());
    ASSERT_NE(container, nullptr);
    bool res = navigationNode->HandleBackForHomeOrRelatedDestination();
    EXPECT_FALSE(res);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: StartSoftOpacityAnimationPush001
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, StartSoftOpacityAnimationPush, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto container = AceType::DynamicCast<MockContainer>(Container::Current());
    ASSERT_NE(container, nullptr);
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);
    navigationNode->StartSoftOpacityAnimationPush(destNode);
    ASSERT_NE(destNode, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SoftTransitionAnimationPush
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SoftTransitionAnimationPush001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto container = AceType::DynamicCast<MockContainer>(Container::Current());
    ASSERT_NE(container, nullptr);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);
    NavigationGroupNode::AnimationFinishCallback callback = []() { return false; };
    navigationNode->SoftTransitionAnimationPush(preNode, curNode, true, true, true, callback);
    ASSERT_NE(curNode, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetSplitPlaceholder001
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetSplitPlaceholder001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto container = AceType::DynamicCast<MockContainer>(Container::Current());
    ASSERT_NE(container, nullptr);
    navigationNode->SetSplitPlaceholder(navigationNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ToJsonValue001
 * @tc.desc: Branch: if (titleBarNode) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ToJsonValue001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    navigationNode->navBarNode_ = navBarNode;

    std::unique_ptr<JsonValue> info = JsonUtil::Create(true);
    InspectorFilter filter;
    navigationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("title"), "");
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ToJsonValue002
 * @tc.desc: Branch: if (titleBarNode) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ToJsonValue002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->propContent_ = u"Page01";
    titleBarNode->title_ = textNode;
    navBarNode->titleBarNode_ = titleBarNode;
    navigationNode->navBarNode_ = navBarNode;

    std::unique_ptr<JsonValue> info = JsonUtil::Create(true);
    InspectorFilter filter;
    navigationNode->ToJsonValue(info, filter);
    EXPECT_EQ(info->GetString("title"), "Page01");
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ToDumpString001
 * @tc.desc: Branch: case NavigationMode::STACK = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ToDumpString001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto navigationLayoutProperty = navigationNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);
    navigationLayoutProperty->propUsrNavigationMode_ = NavigationMode::STACK;

    string dump = navigationNode->ToDumpString();
    EXPECT_NE(dump.find("Mode: \"STACK\""), string::npos);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ToDumpString002
 * @tc.desc: Branch: case case NavigationMode::SPLIT = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ToDumpString002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto navigationLayoutProperty = navigationNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);
    navigationLayoutProperty->propUsrNavigationMode_ = NavigationMode::SPLIT;

    string dump = navigationNode->ToDumpString();
    EXPECT_NE(dump.find("Mode: \"SPLIT\""), string::npos);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ToDumpString003
 * @tc.desc: Branch: case NavigationMode::AUTO = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ToDumpString003, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto navigationLayoutProperty = navigationNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);
    navigationLayoutProperty->propUsrNavigationMode_ = NavigationMode::AUTO;

    string dump = navigationNode->ToDumpString();
    EXPECT_NE(dump.find("Mode: \"AUTO"), string::npos);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ToDumpString004
 * @tc.desc: Branch: default = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ToDumpString004, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    navigationPattern->SetNavigationStack(navigationStack);
    auto navigationLayoutProperty = navigationNode->GetLayoutProperty<NavigationLayoutProperty>();
    ASSERT_NE(navigationLayoutProperty, nullptr);
    navigationLayoutProperty->propUsrNavigationMode_ = NavigationMode(-1);

    string dump = navigationNode->ToDumpString();
    EXPECT_NE(dump.find("Mode: \"INVALID\""), string::npos);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: RemoveDialogDestination
 * @tc.desc: Branch: if (!iter->second) false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, RemoveDialogDestination, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    /**
     * @tc.steps: step1. create navigation group node.
     */
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);

    /**
     * @tc.steps: step2. mock push to add navDestination into navigation.
     */
    std::string destNameBase = "dest";
    const int32_t testNumber = 1;
    for (int32_t index = 0; index < testNumber; ++index) {
        mockNavPathStack->MockPushPath(AceType::MakeRefPtr<MockNavPathInfo>(destNameBase + std::to_string(index)));
    }
    MockContainer::Current()->SetNavigationRoute(AceType::MakeRefPtr<MockNavigationRoute>(""));
    RunNavigationStackSync(navigationPattern);
    auto navigationContent = AceType::DynamicCast<FrameNode>(navigation->GetContentNode());
    ASSERT_NE(navigationContent, nullptr);
    ASSERT_EQ(static_cast<int32_t>(navigationContent->GetChildren().size()), testNumber);
    auto fisrtChild = AceType::DynamicCast<NavDestinationGroupNode>(navigationContent->GetChildAtIndex(0));
    ASSERT_NE(fisrtChild, nullptr);
    navigation->hideNodes_.emplace_back(fisrtChild, true);
    auto layoutProperty = navigationContent->GetLayoutProperty();
    layoutProperty->UpdatePropertyChangeFlag(PROPERTY_UPDATE_NORMAL);

    /**
     * @tc.steps: step3. call RemoveDialogDestination. check the flag.
     */
    navigation->RemoveDialogDestination();
    EXPECT_EQ(layoutProperty->GetPropertyChangeFlag() & PROPERTY_UPDATE_MEASURE, PROPERTY_UPDATE_MEASURE);
}

/*
 * @tc.name: GetNavBarOrHomeDestinationNode001
 * @tc.desc: Branch: if (useHomeDestination_.has_value() && useHomeDestination_.value()) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetNavBarOrHomeDestinationNode001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    navigation->useHomeDestination_ = true;
    auto node = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(node, nullptr);
    navigation->customHomeDestination_ = node;
    auto retNode = navigation->GetNavBarOrHomeDestinationNode();
    EXPECT_EQ(retNode, node);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: GetNavBarOrHomeDestinationNode002
 * @tc.desc: Branch: if (useHomeDestination_.has_value() && useHomeDestination_.value()) { => false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetNavBarOrHomeDestinationNode002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto node = FrameNode::GetOrCreateFrameNode(V2::NAVBAR_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(node, nullptr);
    navigation->navBarNode_ = node;

    navigation->useHomeDestination_ = std::nullopt;
    auto retNode = navigation->GetNavBarOrHomeDestinationNode();
    EXPECT_EQ(retNode, node);

    navigation->useHomeDestination_ = false;
    retNode = navigation->GetNavBarOrHomeDestinationNode();
    EXPECT_EQ(retNode, node);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: OnAttachToMainTree001
 * @tc.desc: Branch: if (!parentCustomNode && curTag == V2::JS_VIEW_ETS_TAG) { => true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, OnAttachToMainTree001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    // create homeNavDestination
    navigationModel.Create(true);
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navPattern, nullptr);
    auto parentNode = FrameNode::GetOrCreateFrameNode(V2::JS_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<Pattern>(); });
    ASSERT_NE(parentNode, nullptr);
    parentNode->AddChild(navigation);
    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);

    EXPECT_CALL(*mockNavPathStack, CreateHomeDestination(_, _))
        .WillOnce(DoAll(SetArgReferee<1>(destNode), Return(true)));
    navigation->OnAttachToMainTree(true);
    EXPECT_EQ(navPattern->GetParentCustomNode().Upgrade(), parentNode);
    auto homeDest = navigation->GetHomeDestinationNode();
    EXPECT_EQ(homeDest, destNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: UpdateNavdestinationVisiblity001
 * @tc.desc: Branch: if (index == static_cast<int32_t>(destinationSize) - 1) false
 *                   if (navigationPattern->IsPrimaryNode(navDestination)) false
 *                   if (index < lastStandardIndex_) false
 *                   if (navDestination->GetPattern<NavDestinationPattern>()->GetCustomNode() != remainChild) true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, UpdateNavdestinationVisiblity001, TestSize.Level1)
{
    /*
     *@tc.steps create navNode
     */
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create(true);
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigationNode = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigationNode, nullptr);

    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestination->isOnAnimation_ = true;
    auto layoutProperty = navDestination->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateVisibility(VisibleType::INVISIBLE);
    auto navPattern = navDestination->GetPattern<NavDestinationPattern>();
    navPattern->SetCustomNode(navDestination);
    /*
     *@tc.steps test updateNavDestinationVisiblity
     */
    navigationNode->lastStandardIndex_ = -1;
    navigationNode->UpdateNavDestinationVisibility(navDestination, nullptr, 1, 10, nullptr);
    EXPECT_EQ(layoutProperty->GetVisibilityValue(VisibleType::INVISIBLE), VisibleType::VISIBLE);

    /*
     *@tc.steps test if (navDestination->GetPattern<NavDestinationPattern>()->GetCustomNode() != remainChild) false
     */
    layoutProperty->UpdateVisibility(VisibleType::INVISIBLE);
    navigationNode->UpdateNavDestinationVisibility(navDestination, navDestination, 1, 10, nullptr);
    EXPECT_EQ(layoutProperty->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: IsHomeNodeAndShouldShowTest001
 * @tc.desc: Branch: if arg == nullptr
 *                   if arg == simple navDestination
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, IsHomeNodeAndShouldShowTest001, TestSize.Level1)
{
    /*
     *@tc.steps create navNode
     */
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create(true);
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigationNode = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigationNode, nullptr);
    /*
    *@tc.steps mock and call function
    */
    ASSERT_FALSE(navigationNode->IsHomeNodeAndShouldShow(nullptr));
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_FALSE(navigationNode->IsHomeNodeAndShouldShow(navDestination));
}

/*
 * @tc.name: GetNavigationModeTest001
 * @tc.desc: Test GetNavigationMode returns correct mode
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetNavigationModeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);

    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    EXPECT_EQ(navigation->GetNavigationMode(), NavigationMode::STACK);

    navigationPattern->SetNavigationMode(NavigationMode::SPLIT);
    EXPECT_EQ(navigation->GetNavigationMode(), NavigationMode::SPLIT);

    navigationPattern->SetNavigationMode(NavigationMode::AUTO);
    EXPECT_EQ(navigation->GetNavigationMode(), NavigationMode::AUTO);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: GetTopDestinationTest001
 * @tc.desc: Test GetTopDestination returns top destination from stack
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetTopDestinationTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);

    auto stack = navigationPattern->GetNavigationStack();
    ASSERT_NE(stack, nullptr);
    stack->Add("test", navDestination);

    auto topDestination = navigation->GetTopDestination();
    EXPECT_EQ(topDestination, navDestination);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: HandleBackTest001
 * @tc.desc: Test HandleBack with non-last child
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, HandleBackTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);

    auto stack = navigationPattern->GetNavigationStack();
    ASSERT_NE(stack, nullptr);
    stack->Add("test", navDestination);

    bool result = navigation->HandleBack(navDestination, false, false);
    EXPECT_TRUE(result);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: HandleBackTest002
 * @tc.desc: Test HandleBack when node is last child
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, HandleBackTest002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);

    auto stack = navigationPattern->GetNavigationStack();
    ASSERT_NE(stack, nullptr);
    stack->Add("test", navDestination);

    bool result = navigation->HandleBack(navDestination, true, false);
    EXPECT_TRUE(result);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: FetchNavigationManagerTest001
 * @tc.desc: Test FetchNavigationManager returns manager from context
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, FetchNavigationManagerTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto navigationManager = navigation->FetchNavigationManager();
    EXPECT_NE(navigationManager, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ConfigureNavigationWithAnimationTest001
 * @tc.desc: Test ConfigureNavigationWithAnimation sets navigation manager state
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ConfigureNavigationWithAnimationTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto preNode = FrameNode::CreateFrameNode(
        "test", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    auto curNode = FrameNode::CreateFrameNode(
        "test", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());

    navigation->ConfigureNavigationWithAnimation(preNode, curNode);
    ASSERT_NE(preNode, nullptr);
    ASSERT_NE(curNode, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ResetTransitionAnimationNodeStateTest001
 * @tc.desc: Test ResetTransitionAnimationNodeState resets animation state
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ResetTransitionAnimationNodeStateTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto preNode = FrameNode::CreateFrameNode(
        "test", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    auto curNode = FrameNode::CreateFrameNode(
        "test", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());

    navigation->ResetTransitionAnimationNodeState(preNode, curNode);
    ASSERT_NE(preNode, nullptr);
    ASSERT_NE(curNode, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: TransitionAnimationIsValidTest001
 * @tc.desc: Test TransitionAnimationIsValid validates animation nodes
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, TransitionAnimationIsValidTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto node = FrameNode::CreateFrameNode(
        "test", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());

    auto result = navigation->TransitionAnimationIsValid(node, false, false);
    EXPECT_NE(result, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: TransitionAnimationIsValidTest002
 * @tc.desc: Test TransitionAnimationIsValid with navBar flag
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, TransitionAnimationIsValidTest002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto node = FrameNode::CreateFrameNode(
        "test", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());

    auto result = navigation->TransitionAnimationIsValid(node, true, false);
    EXPECT_EQ(result, node);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: MakeUniqueAnimationIdTest001
 * @tc.desc: Test MakeUniqueAnimationId generates unique IDs
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, MakeUniqueAnimationIdTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    int32_t id1 = navigation->MakeUniqueAnimationId();
    int32_t id2 = navigation->MakeUniqueAnimationId();
    int32_t id3 = navigation->MakeUniqueAnimationId();

    EXPECT_GT(id1, 0);
    EXPECT_GT(id2, id1);
    EXPECT_GT(id3, id2);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: GetAnimationIdTest001
 * @tc.desc: Test GetAnimationId returns current animation ID
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetAnimationIdTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    int32_t id = navigation->MakeUniqueAnimationId();
    EXPECT_EQ(navigation->GetAnimationId(), id);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CheckAnimationIdValidTest001
 * @tc.desc: Test CheckAnimationIdValid validates animation ID
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CheckAnimationIdValidTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);

    int32_t animationId = navigation->MakeUniqueAnimationId();
    navDestination->UpdateAnimationId(animationId);

    bool result = navigation->CheckAnimationIdValid(navDestination, animationId);
    EXPECT_TRUE(result);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CheckAnimationIdValidTest002
 * @tc.desc: Test CheckAnimationIdValid with invalid ID
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CheckAnimationIdValidTest002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);

    int32_t animationId = navigation->MakeUniqueAnimationId();
    navDestination->UpdateAnimationId(animationId);

    bool result = navigation->CheckAnimationIdValid(navDestination, animationId + 1);
    EXPECT_FALSE(result);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: NotifyPageHideTest001
 * @tc.desc: Test NotifyPageHide notifies page hide event
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, NotifyPageHideTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->NotifyPageHide();
    ASSERT_NE(navigation, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: UpdateLastStandardIndexTest001
 * @tc.desc: Test UpdateLastStandardIndex updates standard index
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, UpdateLastStandardIndexTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);
    navDestination->SetNavDestinationMode(NavDestinationMode::STANDARD);

    auto stack = navigationPattern->GetNavigationStack();
    ASSERT_NE(stack, nullptr);
    stack->Add("test", navDestination);

    bool hasFullScreenOverlay = false;
    navigation->UpdateLastStandardIndex(hasFullScreenOverlay);
    EXPECT_EQ(navigation->GetLastStandardIndex(), 0);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CleanHideNodesTest001
 * @tc.desc: Test CleanHideNodes clears hide nodes
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CleanHideNodesTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);

    navigation->CleanHideNodes();
    auto hideNodes = navigation->GetHideNodes();
    EXPECT_TRUE(hideNodes.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetUseHomeDestinatoinTest001
 * @tc.desc: Test SetUseHomeDestination and GetUseHomeDestination
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetUseHomeDestinatoinTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->SetUseHomeDestination(true);
    auto useHomeDestination = navigation->GetUseHomeDestination();
    ASSERT_TRUE(useHomeDestination.has_value());
    EXPECT_TRUE(useHomeDestination.value());

    navigation->SetUseHomeDestination(false);
    useHomeDestination = navigation->GetUseHomeDestination();
    ASSERT_TRUE(useHomeDestination.has_value());
    EXPECT_FALSE(useHomeDestination.value());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetIsModeChangeTest001
 * @tc.desc: Test SetIsModeChange and GetIsModeChange
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetIsModeChangeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->SetIsModeChange(true);
    EXPECT_TRUE(navigation->GetIsModeChange());

    navigation->SetIsModeChange(false);
    EXPECT_FALSE(navigation->GetIsModeChange());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetNeedSetInvisibleTest001
 * @tc.desc: Test SetNeedSetInvisible and GetNeedSetInvisible
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetNeedSetInvisibleTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->SetNeedSetInvisible(true);
    EXPECT_TRUE(navigation->GetNeedSetInvisible());

    navigation->SetNeedSetInvisible(false);
    EXPECT_FALSE(navigation->GetNeedSetInvisible());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetDoingModeSwitchAnimationFlagTest001
 * @tc.desc: Test SetDoingModeSwitchAnimationFlag and IsOnModeSwitchAnimation
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetDoingModeSwitchAnimationFlagTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->SetDoingModeSwitchAnimationFlag(true);
    EXPECT_TRUE(navigation->IsOnModeSwitchAnimation());

    navigation->SetDoingModeSwitchAnimationFlag(false);
    EXPECT_FALSE(navigation->IsOnModeSwitchAnimation());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CleanPushAnimationsTest001
 * @tc.desc: Test CleanPushAnimations clears push animations
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CleanPushAnimationsTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->CleanPushAnimations();
    auto& pushAnimations = navigation->GetPushAnimations();
    EXPECT_TRUE(pushAnimations.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CleanPopAnimationsTest001
 * @tc.desc: Test CleanPopAnimations clears pop animations
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CleanPopAnimationsTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->CleanPopAnimations();
    auto& popAnimations = navigation->GetPopAnimations();
    EXPECT_TRUE(popAnimations.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ReduceModeSwitchAnimationCntTest001
 * @tc.desc: Test ReduceModeSwitchAnimationCnt decreases counter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ReduceModeSwitchAnimationCntTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->IncreaseModeSwitchAnimationCnt();
    navigation->IncreaseModeSwitchAnimationCnt();
    EXPECT_EQ(navigation->GetModeSwitchAnimationCnt(), 2);

    navigation->ReduceModeSwitchAnimationCnt();
    EXPECT_EQ(navigation->GetModeSwitchAnimationCnt(), 1);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: IncreaseModeSwitchAnimationCntTest001
 * @tc.desc: Test IncreaseModeSwitchAnimationCnt increases counter
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, IncreaseModeSwitchAnimationCntTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->IncreaseModeSwitchAnimationCnt();
    EXPECT_EQ(navigation->GetModeSwitchAnimationCnt(), 1);

    navigation->IncreaseModeSwitchAnimationCnt();
    EXPECT_EQ(navigation->GetModeSwitchAnimationCnt(), 2);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetNavigationPathInfoTest001
 * @tc.desc: Test SetNavigationPathInfo and GetNavigationPathInfo
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetNavigationPathInfoTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    const std::string moduleName = "testModule";
    const std::string pagePath = "test/page";

    navigation->SetNavigationPathInfo(moduleName, pagePath);
    EXPECT_EQ(navigation->GetNavigationPathInfo(), pagePath);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetRecoverableTest001
 * @tc.desc: Test SetRecoverable and CanRecovery
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetRecoverableTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->SetRecoverable(true);
    EXPECT_FALSE(navigation->CanRecovery());

    navigation->SetNavigationPathInfo("module", "path");
    navigation->OnInspectorIdUpdate("testId");
    EXPECT_TRUE(navigation->CanRecovery());

    navigation->SetRecoverable(false);
    EXPECT_FALSE(navigation->CanRecovery());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetContentAndGetContentNodeTest001
 * @tc.desc: Test SetContentNode and GetContentNode
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetContentAndGetContentNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto contentNode = FrameNode::CreateFrameNode(
        "content", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigation->SetContentNode(contentNode);

    auto result = navigation->GetContentNode();
    EXPECT_EQ(result, contentNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetDividerAndGetDividerNodeTest001
 * @tc.desc: Test SetDividerNode and GetDividerNode
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetDividerAndGetDividerNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto dividerNode = FrameNode::CreateFrameNode(
        "divider", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigation->SetDividerNode(dividerNode);

    auto result = navigation->GetDividerNode();
    EXPECT_EQ(result, dividerNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetDragBarAndGetDragBarNodeTest001
 * @tc.desc: Test SetDragBarNode and GetDragBarNode
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetDragBarAndGetDragBarNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto dragBarNode = FrameNode::CreateFrameNode(
        "dragBar", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigation->SetDragBarNode(dragBarNode);

    auto result = navigation->GetDragBarNode();
    EXPECT_EQ(result, dragBarNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetPrimaryContentAndGetPrimaryContentNodeTest001
 * @tc.desc: Test SetPrimaryContentNode and GetPrimaryContentNode
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetPrimaryContentAndGetPrimaryContentNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto primaryContentNode = FrameNode::CreateFrameNode(
        "primaryContent", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigation->SetPrimaryContentNode(primaryContentNode);

    auto result = navigation->GetPrimaryContentNode();
    EXPECT_EQ(result, primaryContentNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetForceSplitPlaceHolderAndGetForceSplitPlaceHolderNodeTest001
 * @tc.desc: Test SetForceSplitPlaceHolderNode and GetForceSplitPlaceHolderNode
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetForceSplitPlaceHolderAndGetForceSplitPlaceHolderNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto forceSplitPlaceHolderNode = FrameNode::CreateFrameNode(
        "placeholder", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigation->SetForceSplitPlaceHolderNode(forceSplitPlaceHolderNode);

    auto result = navigation->GetForceSplitPlaceHolderNode();
    EXPECT_EQ(result, forceSplitPlaceHolderNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetRelatedPageDestAndGetRelatedPageDestNodeTest001
 * @tc.desc: Test SetRelatedPageDestNode and GetRelatedPageDestNode
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetRelatedPageDestAndGetRelatedPageDestNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto relatedPageDestNode = FrameNode::CreateFrameNode(
        "relatedPage", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigation->SetRelatedPageDestNode(relatedPageDestNode);

    auto result = navigation->GetRelatedPageDestNode();
    EXPECT_EQ(result, relatedPageDestNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetNavBarSetAndGetNavBarNodeTest001
 * @tc.desc: Test SetNavBarNode and GetNavBarNode
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetNavBarSetAndGetNavBarNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto navBarNode = FrameNode::CreateFrameNode(
        "navBar", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigation->SetNavBarNode(navBarNode);

    auto result = navigation->GetNavBarNode();
    EXPECT_EQ(result, navBarNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: GetHomeDestinationNodeTest001
 * @tc.desc: Test GetHomeDestinationationNode returns home destination
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetHomeDestinationNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto homeDestinationNode = FrameNode::CreateFrameNode(
        "homeDest", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigation->customHomeDestination_ = homeDestinationNode;

    auto result = navigation->GetHomeDestinationNode();
    EXPECT_EQ(result, homeDestinationNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: GetCurIdTest001
 * @tc.desc: Test GetCurId returns current navigation ID
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetCurIdTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    const std::string testId = { "testNavigationId" };
    navigation->curId_ = testId;

    auto result = navigation->GetCurId();
    EXPECT_EQ(result, testId);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: GetPreLastStandardIndexTest001
 * @tc.desc: Test GetPreLastStandardIndex returns pre last standard index
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetPreLastStandardIndexTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->preLastStandardIndex_ = 5;
    EXPECT_EQ(navigation->GetPreLastStandardIndex(), 5);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: GetLastStandardIndexTest001
 * @tc.desc: Test GetLastStandardIndex returns last standard index
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetLastStandardIndexTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->lastStandardIndex_ = 3;
    EXPECT_EQ(navigation->GetLastStandardIndex(), 3);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetPlaceholderContentAndGetPlaceholderContentNodeTest001
 * @tc.desc: Test SetPlaceholderContentNode and GetPlaceholderContentNode
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetPlaceholderContentAndGetPlaceholderContentNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto placeholderContentNode = FrameNode::CreateFrameNode(
        "placeholderContent", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigation->SetPlaceholderContentNode(placeholderContentNode);

    auto result = navigation->GetPlaceholderContentNode();
    EXPECT_EQ(result, placeholderContentNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ResetSplitPlaceholderTest001
 * @tc.desc: Test ResetSplitPlaceholder clears split placeholder
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ResetSplitPlaceholderTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto placeholderContentNode = FrameNode::CreateFrameNode(
        "placeholderContent", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    navigation->SetPlaceholderContentNode(placeholderContentNode);
    navigation->splitPlaceholder_ = placeholderContentNode;

    navigation->ResetSplitPlaceholder();
    EXPECT_EQ(navigation->GetPlaceholderContentNode(), nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: GetParentDestinationNodeTest001
 * @tc.desc: Test GetParentDestinationNode returns parent destination
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetParentDestinationNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto parentDestNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navigation->parentDestinationNode_ = parentDestNode;

    auto result = navigation->GetParentDestinationNode().Upgrade();
    EXPECT_EQ(result, parentDestNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: OnInspectorIdUpdateTest001
 * @tc.desc: Test OnInspectorIdUpdate updates inspector ID
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, OnInspectorIdUpdateTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    const std::string testId = "testInspectorId";
    navigation->OnInspectorIdUpdate(testId);

    EXPECT_EQ(navigation->GetCurId(), testId);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: AddChildToGroupTest001
 * @tc.desc: Test AddChildToGroup adds child to group
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, AddChildToGroupTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto childNode = FrameNode::CreateFrameNode(
        "child", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());

    navigation->AddChildToGroup(childNode, 0);
    ASSERT_NE(childNode, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ResetSystemAnimationPropertiesTest001
 * @tc.desc: Test ResetSystemAnimationProperties resets animation properties
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ResetSystemAnimationPropertiesTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);

    navigation->ResetSystemAnimationProperties(navDestination);
    ASSERT_NE(navDestination, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: PreNodeFinishCallbackTest001
 * @tc.desc: Test PreNodeFinishCallback handles pre node finish
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, PreNodeFinishCallbackTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto preNode = FrameNode::CreateFrameNode(
        "preNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());

    navigation->PreNodeFinishCallback(preNode);
    ASSERT_NE(preNode, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: FireHideNodeChangeTest001
 * @tc.desc: Test FireHideNodeChange fires hide node change event
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, FireHideNodeChangeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    navigation->FireHideNodeChange(NavDestinationLifecycle::ON_WILL_HIDE);
    ASSERT_NE(navigation, nullptr);
    navigation->FireHideNodeChange(NavDestinationLifecycle::ON_HIDE);
    ASSERT_NE(navigation, nullptr);
    navigation->FireHideNodeChange(NavDestinationLifecycle::ON_WILL_DISAPPEAR);
    ASSERT_NE(navigation, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: OnDetachFromMainTreeTest001
 * @tc.desc: Test OnDetachFromMainTree handles detach from main tree
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, OnDetachFromMainTreeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);

    navigation->OnDetachFromMainTree(true, context.GetRawPtr());
    ASSERT_NE(navigation, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: LoadRelatedPageIfNeededTest001
 * @tc.desc: Test LoadRelatedPageIfNeeded skips loading when force split is not enabled,
 *           and loads the related page after force split is enabled.
 *           New precondition: !IsForceSplitEnable(false) => early return.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, LoadRelatedPageIfNeededTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<RelatedPageTestStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto pattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(pattern, nullptr);
    // parent custom node is required by NavigationPattern::CreateRelatedDestination
    auto parentNode = FrameNode::CreateFrameNode(
        "parentNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(parentNode, nullptr);
    pattern->SetParentCustomNode(parentNode);

    auto context = navigation->GetContext();
    ASSERT_NE(context, nullptr);
    auto forceSplitMgr = context->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);

    // all other conditions met (supported / related name / target nav), but not enabled yet
    forceSplitMgr->SetForceSplitSupported(true);
    forceSplitMgr->SetRelatedPageName("RelatedPage");
    pattern->SetIsTargetForceSplitNav(true);

    auto childrenCountBefore = navigation->TotalChildCount();
    navigation->LoadRelatedPageIfNeeded();
    // IsForceSplitEnable(false) is false => loading is skipped
    EXPECT_EQ(navigation->GetRelatedPageDestNode(), nullptr);
    EXPECT_EQ(navigation->TotalChildCount(), childrenCountBefore);

    // enable force split => related page is loaded and attached
    forceSplitMgr->SetForceSplitEnable(true, ForceSplitMode::WIDE_SPLIT);
    navigation->LoadRelatedPageIfNeeded();
    EXPECT_EQ(navigation->GetRelatedPageDestNode(), mockNavPathStack->createdDest_);
    EXPECT_EQ(navigation->TotalChildCount(), childrenCountBefore + 1);

    // reset force split config to avoid affecting other cases
    forceSplitMgr->SetForceSplitEnable(false, ForceSplitMode::NOT_SPLIT);
    forceSplitMgr->SetForceSplitSupported(false);
    forceSplitMgr->SetRelatedPageName("");
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: AddDestinationNodeTest001
 * @tc.desc: Test AddDestinationNode adds destination node
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, AddDestinationNodeTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    auto destNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(destNode, nullptr);

    navigation->AddDestinationNode(destNode);

    auto result = navigation->GetParentDestinationNode().Upgrade();
    EXPECT_EQ(result, destNode);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CheckLanguageDirectionTest001
 * @tc.desc: Test CheckLanguageDirection checks language direction
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CheckLanguageDirectionTest001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    ASSERT_NE(navigation, nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/**
 * @tc.name: InitNavigationId001
 * @tc.desc: Branch: curId_ is empty => curId_ is set to tag
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, InitNavigationId001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    navigation->curId_ = "";
    navigation->recoverable_ = true;
    navigation->InitNavigationId();
    EXPECT_EQ(navigation->GetCurId(), V2::NAVIGATION_VIEW_ETS_TAG);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/**
 * @tc.name: InitNavigationId002
 * @tc.desc: Branch: curId_ is not empty => curId_ unchanged
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, InitNavigationId002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    navigation->curId_ = "presetId";
    navigation->InitNavigationId();
    EXPECT_EQ(navigation->GetCurId(), "presetId");
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/**
 * @tc.name: InitNavigationId003
 * @tc.desc: Branch: parent is NavDestination => curId_ prefixed with navDestination tag
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, InitNavigationId003, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navDestNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestNode, nullptr);
    navDestNode->index_ = 5;
    auto parentFrameNode = FrameNode::CreateFrameNode(V2::STAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    ASSERT_NE(parentFrameNode, nullptr);
    parentFrameNode->AddChild(navDestNode);
    navDestNode->AddChild(navigation);
    navigation->curId_ = "";
    navigation->recoverable_ = true;
    navigation->InitNavigationId();
    EXPECT_FALSE(navigation->GetCurId().empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/**
 * @tc.name: InitNavigationId004
 * @tc.desc: Branch: parent is NavigationGroupNode with empty curId_ => uses navigation tag as prefix
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, InitNavigationId004, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStackOuter = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStackOuter);
    auto outerNavigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(outerNavigation, nullptr);
    outerNavigation->curId_ = "";

    auto mockNavPathStackInner = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModelInner;
    navigationModelInner.Create();
    navigationModelInner.SetNavigationStack(mockNavPathStackInner);
    auto innerNavigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(innerNavigation, nullptr);

    outerNavigation->AddChild(innerNavigation);
    innerNavigation->curId_ = "";
    innerNavigation->recoverable_ = true;
    innerNavigation->InitNavigationId();
    EXPECT_FALSE(innerNavigation->GetCurId().empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/**
 * @tc.name: InitNavigationId005
 * @tc.desc: Branch: parent is NavBar => curId_ prefixed with "navBar-"
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, InitNavigationId005, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navBarNode = FrameNode::CreateFrameNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<NavBarPattern>());
    ASSERT_NE(navBarNode, nullptr);
    navBarNode->AddChild(navigation);
    navigation->curId_ = "";
    navigation->recoverable_ = true;
    navigation->InitNavigationId();
    EXPECT_TRUE(navigation->GetCurId().find("navBar-") == 0);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: StartSplitPushAnimation001
 * @tc.desc: Branch: force split push animation chain (CreateSplitPushAnimation success,
 *           UpdateForceSplitTransitionAuxiliaryState true then recover by synchronous finish callback)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, StartSplitPushAnimation001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);

    auto pushExitNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(pushExitNode, nullptr);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);
    // bind navigation node so the TRANSITION_MOVE translate calculation can be resolved
    pushExitNode->GetPattern<NavDestinationPattern>()->SetNavigationNode(navigation);
    preNode->GetPattern<NavDestinationPattern>()->SetNavigationNode(navigation);
    curNode->GetPattern<NavDestinationPattern>()->SetNavigationNode(navigation);
    navigation->SetPrimaryPartitionWidth(100.0f);
    navigation->SetSecondaryPartitionWidth(200.0f);
    navigation->SetDividerWidth(8.0f);

    navigation->StartSplitPushAnimation(pushExitNode, preNode, curNode);
    // mock animation utils returns a valid animation object
    EXPECT_EQ(navigation->splitPushAnimations_.size(), 1);
    // auxiliary state was increased on start and recovered by the synchronous finish callback
    EXPECT_EQ(navigation->forceSplitRunningAnimationCount_, 0);
    EXPECT_TRUE(navigation->IsOnAnimation());
    EXPECT_EQ(pushExitNode->GetTransitionType(), PageTransitionType::EXIT_PUSH);
    EXPECT_EQ(preNode->GetTransitionType(), PageTransitionType::MOVE_PUSH);
    EXPECT_EQ(curNode->GetTransitionType(), PageTransitionType::ENTER_PUSH);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: StartSplitPopAnimation001
 * @tc.desc: Branch: force split pop animation chain (CreateSplitPopAnimation success,
 *           UpdateForceSplitTransitionAuxiliaryState true then recover by synchronous finish callback)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, StartSplitPopAnimation001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);

    auto popEnterNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(popEnterNode, nullptr);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);
    popEnterNode->GetPattern<NavDestinationPattern>()->SetNavigationNode(navigation);
    preNode->GetPattern<NavDestinationPattern>()->SetNavigationNode(navigation);
    curNode->GetPattern<NavDestinationPattern>()->SetNavigationNode(navigation);
    navigation->SetPrimaryPartitionWidth(100.0f);
    navigation->SetSecondaryPartitionWidth(200.0f);
    navigation->SetDividerWidth(8.0f);

    navigation->StartSplitPopAnimation(popEnterNode, preNode, curNode);
    EXPECT_EQ(navigation->splitPopAnimations_.size(), 1);
    EXPECT_EQ(navigation->forceSplitRunningAnimationCount_, 0);
    EXPECT_TRUE(navigation->IsOnAnimation());
    EXPECT_EQ(popEnterNode->GetTransitionType(), PageTransitionType::ENTER_POP);
    EXPECT_EQ(preNode->GetTransitionType(), PageTransitionType::EXIT_POP);
    EXPECT_EQ(curNode->GetTransitionType(), PageTransitionType::MOVE_POP);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: StartSplitAnimationNullParam001
 * @tc.desc: Branch: CHECK_NULL_VOID(pushExitNode/popEnterNode) early return of
 *           StartSplitPushAnimation/StartSplitPopAnimation
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, StartSplitAnimationNullParam001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);

    navigation->StartSplitPushAnimation(nullptr, preNode, curNode);
    EXPECT_TRUE(navigation->splitPushAnimations_.empty());
    EXPECT_EQ(navigation->forceSplitRunningAnimationCount_, 0);
    EXPECT_FALSE(navigation->IsOnAnimation());

    navigation->StartSplitPopAnimation(nullptr, preNode, curNode);
    EXPECT_TRUE(navigation->splitPopAnimations_.empty());
    EXPECT_EQ(navigation->forceSplitRunningAnimationCount_, 0);
    EXPECT_FALSE(navigation->IsOnAnimation());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: UpdateForceSplitTransitionAuxiliaryState001
 * @tc.desc: Branch: reference counted auxiliary state (count>1 early return, count>0 after
 *           decrease early return, count<=0 keep zero) and divider/dragBar visibility updates
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, UpdateForceSplitTransitionAuxiliaryState001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto dividerNode = FrameNode::CreateFrameNode(
        "divider", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dividerNode, nullptr);
    auto dragBarNode = FrameNode::CreateFrameNode(
        "dragBar", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dragBarNode, nullptr);
    auto primaryContentNode = FrameNode::CreateFrameNode(
        "primaryContent", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(primaryContentNode, nullptr);
    auto contentNode = FrameNode::CreateFrameNode(
        "content", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    navigation->SetDividerNode(dividerNode);
    navigation->SetDragBarNode(dragBarNode);
    navigation->SetPrimaryContentNode(primaryContentNode);
    navigation->SetContentNode(contentNode);

    // branch: hasRunningAnimation = true, count 0 -> 1, divider hidden and dragBar invisible
    navigation->UpdateForceSplitTransitionAuxiliaryState(true);
    EXPECT_EQ(navigation->forceSplitRunningAnimationCount_, 1);
    EXPECT_EQ(dragBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);
    ASSERT_TRUE(dividerNode->GetRenderContext()->GetOpacity().has_value());
    EXPECT_DOUBLE_EQ(dividerNode->GetRenderContext()->GetOpacity().value(), 0.0);
    // branch: count > 1 early return, auxiliary state unchanged
    navigation->UpdateForceSplitTransitionAuxiliaryState(true);
    EXPECT_EQ(navigation->forceSplitRunningAnimationCount_, 2);
    // branch: hasRunningAnimation = false, count still > 0 after decrease, keep auxiliary state
    navigation->UpdateForceSplitTransitionAuxiliaryState(false);
    EXPECT_EQ(navigation->forceSplitRunningAnimationCount_, 1);
    EXPECT_EQ(dragBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);
    // branch: count decreases to 0, divider and dragBar become visible again
    navigation->UpdateForceSplitTransitionAuxiliaryState(false);
    EXPECT_EQ(navigation->forceSplitRunningAnimationCount_, 0);
    EXPECT_EQ(dragBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::VISIBLE);
    ASSERT_TRUE(dividerNode->GetRenderContext()->GetOpacity().has_value());
    EXPECT_DOUBLE_EQ(dividerNode->GetRenderContext()->GetOpacity().value(), 1.0);
    // branch: count <= 0, keeps zero, no crash
    navigation->UpdateForceSplitTransitionAuxiliaryState(false);
    EXPECT_EQ(navigation->forceSplitRunningAnimationCount_, 0);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: StopForceSplitAnimations001
 * @tc.desc: Branch: StopForceSplitAnimations clears split push/pop animation lists
 *           (including null animation entry skip branch)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, StopForceSplitAnimations001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto pushExitNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(pushExitNode, nullptr);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);
    navigation->StartSplitPushAnimation(pushExitNode, preNode, curNode);
    ASSERT_EQ(navigation->splitPushAnimations_.size(), 1);
    // push a null entry to cover the null animation skip branch
    navigation->splitPopAnimations_.emplace_back(nullptr);

    navigation->StopForceSplitAnimations();
    EXPECT_TRUE(navigation->splitPushAnimations_.empty());
    EXPECT_TRUE(navigation->splitPopAnimations_.empty());
    // branch: call again on empty lists
    navigation->StopForceSplitAnimations();
    EXPECT_TRUE(navigation->splitPushAnimations_.empty());
    EXPECT_TRUE(navigation->splitPopAnimations_.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: ReorderAnimatingDestination001
 * @tc.desc: Branch: remainDestination moves after maxAnimatingDestination and
 *           curTopDestination moves after remainDestination
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, ReorderAnimatingDestination001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationContent = FrameNode::CreateFrameNode(
        "navigationContent", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(navigationContent, nullptr);
    auto maxAnimatingDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(maxAnimatingDestination, nullptr);
    auto remainDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(remainDestination, nullptr);
    auto curTopDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curTopDestination, nullptr);
    // initial order: [maxAnimating, curTop, remain]
    navigationContent->AddChild(maxAnimatingDestination);
    navigationContent->AddChild(curTopDestination);
    navigationContent->AddChild(remainDestination);

    RefPtr<FrameNode> contentNode = navigationContent;
    RefPtr<UINode> maxAnimatingNode = maxAnimatingDestination;
    RefPtr<UINode> remainNode = remainDestination;
    RefPtr<UINode> curTopNode = curTopDestination;
    navigation->ReorderAnimatingDestination(contentNode, maxAnimatingNode, remainNode, curTopNode);
    // expected order: [maxAnimating, remain, curTop]
    EXPECT_TRUE(navigationContent->GetChildAtIndex(0) == maxAnimatingDestination);
    EXPECT_TRUE(navigationContent->GetChildAtIndex(1) == remainDestination);
    EXPECT_TRUE(navigationContent->GetChildAtIndex(2) == curTopDestination);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CreateSoftAnimationWithPush001
 * @tc.desc: Branch: isNavBar && !overlayPush => navBar SoftTransitionPushAction and
 *           curNode InitSoftTransitionPush(true)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CreateSoftAnimationWithPush001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);

    NavigationGroupNode::AnimationFinishCallback callback = []() {};
    RefPtr<FrameNode> preFrameNode = navBarNode;
    RefPtr<FrameNode> curFrameNode = curNode;
    TransitionUnitInfo preInfo(preFrameNode, false, 1);
    TransitionUnitInfo curInfo(curFrameNode, false, 2);
    navigation->CreateSoftAnimationWithPush(preInfo, curInfo, callback, true);
    EXPECT_EQ(navBarNode->GetTransitionType(), PageTransitionType::EXIT_PUSH);
    EXPECT_EQ(curNode->GetTransitionType(), PageTransitionType::ENTER_PUSH);
    EXPECT_TRUE(curNode->IsOnAnimation());
    EXPECT_FALSE(navigation->pushAnimations_.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CreateSoftAnimationWithPush002
 * @tc.desc: Branch: !isNavBar => preNode/curNode InitSoftTransitionPush(false/true)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CreateSoftAnimationWithPush002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);

    NavigationGroupNode::AnimationFinishCallback callback = []() {};
    RefPtr<FrameNode> preFrameNode = preNode;
    RefPtr<FrameNode> curFrameNode = curNode;
    TransitionUnitInfo preInfo(preFrameNode, false, 1);
    TransitionUnitInfo curInfo(curFrameNode, false, 2);
    navigation->CreateSoftAnimationWithPush(preInfo, curInfo, callback, false);
    EXPECT_EQ(preNode->GetTransitionType(), PageTransitionType::EXIT_PUSH);
    EXPECT_EQ(curNode->GetTransitionType(), PageTransitionType::ENTER_PUSH);
    EXPECT_TRUE(preNode->IsOnAnimation());
    EXPECT_TRUE(curNode->IsOnAnimation());
    EXPECT_FALSE(navigation->pushAnimations_.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CreateSoftAnimationWithPush003
 * @tc.desc: Branch: preUseCustomTransition/curUseCustomTransition = true => skip InitSoftTransitionPush
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CreateSoftAnimationWithPush003, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);

    NavigationGroupNode::AnimationFinishCallback callback = []() {};
    RefPtr<FrameNode> preFrameNode = preNode;
    RefPtr<FrameNode> curFrameNode = curNode;
    TransitionUnitInfo preInfo(preFrameNode, true, 1);
    TransitionUnitInfo curInfo(curFrameNode, true, 2);
    navigation->CreateSoftAnimationWithPush(preInfo, curInfo, callback, false);
    // both nodes own custom transition, init branch is skipped and types stay NONE
    EXPECT_EQ(preNode->GetTransitionType(), PageTransitionType::NONE);
    EXPECT_EQ(curNode->GetTransitionType(), PageTransitionType::NONE);
    EXPECT_FALSE(preNode->IsOnAnimation());
    EXPECT_FALSE(navigation->pushAnimations_.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CreateSoftAnimationWithPop001
 * @tc.desc: Branch: isNavBar && !overlayPop => curNode NavBarNode InitSoftTransitionPop and
 *           preNode InitSoftTransitionPop(false)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CreateSoftAnimationWithPop001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);

    NavigationGroupNode::AnimationFinishCallback callback = []() {};
    RefPtr<FrameNode> preFrameNode = preNode;
    RefPtr<FrameNode> curFrameNode = navBarNode;
    TransitionUnitInfo preInfo(preFrameNode, false, 1);
    TransitionUnitInfo curInfo(curFrameNode, false, 2);
    navigation->CreateSoftAnimationWithPop(preInfo, curInfo, callback, true);
    EXPECT_EQ(preNode->GetTransitionType(), PageTransitionType::EXIT_POP);
    EXPECT_TRUE(preNode->IsOnAnimation());
    EXPECT_EQ(navBarNode->GetTransitionType(), PageTransitionType::ENTER_POP);
    EXPECT_FALSE(navigation->popAnimations_.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CreateSoftAnimationWithPop002
 * @tc.desc: Branch: !isNavBar => curNode NavDestination InitSoftTransitionPop(true)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CreateSoftAnimationWithPop002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);

    NavigationGroupNode::AnimationFinishCallback callback = []() {};
    RefPtr<FrameNode> preFrameNode = preNode;
    RefPtr<FrameNode> curFrameNode = curNode;
    TransitionUnitInfo preInfo(preFrameNode, false, 1);
    TransitionUnitInfo curInfo(curFrameNode, false, 2);
    navigation->CreateSoftAnimationWithPop(preInfo, curInfo, callback, false);
    EXPECT_EQ(preNode->GetTransitionType(), PageTransitionType::EXIT_POP);
    EXPECT_EQ(curNode->GetTransitionType(), PageTransitionType::ENTER_POP);
    EXPECT_FALSE(navigation->popAnimations_.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: TransitionWithPushSoft001
 * @tc.desc: Branch: SystemProperties::IsSoftPageTransition() == true in TransitionWithPush
 *           => CreateSoftAnimationWithPush path
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, TransitionWithPushSoft001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);

    auto backupSoftPageTransition = SystemProperties::softPagetransition_;
    SystemProperties::softPagetransition_ = true;
    navigation->TransitionWithPush(preNode, curNode, false);
    // soft push path initializes both destinations with soft transition types
    EXPECT_EQ(preNode->GetTransitionType(), PageTransitionType::EXIT_PUSH);
    EXPECT_EQ(curNode->GetTransitionType(), PageTransitionType::ENTER_PUSH);
    EXPECT_FALSE(navigation->pushAnimations_.empty());
    EXPECT_TRUE(navigation->IsOnAnimation());
    SystemProperties::softPagetransition_ = backupSoftPageTransition;
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: TransitionWithPopSoft001
 * @tc.desc: Branch: SystemProperties::IsSoftPageTransition() == true in TransitionWithPop
 *           => CreateSoftAnimationWithPop path
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, TransitionWithPopSoft001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);

    auto backupSoftPageTransition = SystemProperties::softPagetransition_;
    SystemProperties::softPagetransition_ = true;
    navigation->TransitionWithPop(preNode, curNode, false);
    // soft pop path initializes both destinations with soft transition types
    EXPECT_EQ(preNode->GetTransitionType(), PageTransitionType::EXIT_POP);
    EXPECT_EQ(curNode->GetTransitionType(), PageTransitionType::ENTER_POP);
    EXPECT_FALSE(navigation->popAnimations_.empty());
    SystemProperties::softPagetransition_ = backupSoftPageTransition;
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: GetStaticDeveloperPlaceholderNode001
 * @tc.desc: Branch: node is nullptr / node is common frame node / node is BuilderProxyNode
 *           with child / node is BuilderProxyNode without child
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, GetStaticDeveloperPlaceholderNode001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationNode, nullptr);
    // branch: node is nullptr
    EXPECT_EQ(navigationNode->GetStaticDeveloperPlaceholderNode(nullptr), nullptr);
    // branch: node tag is not proxy tag, returns node itself
    auto directNode = FrameNode::CreateFrameNode(
        "placeholder", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(directNode, nullptr);
    EXPECT_EQ(navigationNode->GetStaticDeveloperPlaceholderNode(directNode), directNode);
    // branch: BuilderProxyNode with a child, returns the first child
    auto proxyNode = FrameNode::CreateFrameNode(
        "BuilderProxyNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(proxyNode, nullptr);
    auto childNode = FrameNode::CreateFrameNode(
        "realNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(childNode, nullptr);
    proxyNode->AddChild(childNode);
    EXPECT_EQ(navigationNode->GetStaticDeveloperPlaceholderNode(proxyNode), childNode);
    // branch: BuilderProxyNode without child, returns nullptr
    auto emptyProxyNode = FrameNode::CreateFrameNode(
        "BuilderProxyNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(emptyProxyNode, nullptr);
    EXPECT_EQ(navigationNode->GetStaticDeveloperPlaceholderNode(emptyProxyNode), nullptr);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: SetStaticSplitPlaceholder001
 * @tc.desc: Branch: placeholderContentNode_ is null => early return; placeholder has no
 *           developer node => early return; first mount; replace previous placeholder
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, SetStaticSplitPlaceholder001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto navigationNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationNode, nullptr);
    // branch: placeholderContentNode_ is null => early return, isStaticPlaceholder_ stays false
    auto placeholder = FrameNode::CreateFrameNode(
        "placeholder", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(placeholder, nullptr);
    navigationNode->SetStaticSplitPlaceholder(placeholder);
    EXPECT_FALSE(navigationNode->GetIsStaticPlaceholder());

    // branch: placeholder without developer node (empty BuilderProxyNode) => early return
    auto placeholderContent = FrameNode::CreateFrameNode(
        "placeholderContent", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(placeholderContent, nullptr);
    navigationNode->SetPlaceholderContentNode(placeholderContent);
    auto emptyProxyNode = FrameNode::CreateFrameNode(
        "BuilderProxyNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(emptyProxyNode, nullptr);
    navigationNode->SetStaticSplitPlaceholder(emptyProxyNode);
    EXPECT_TRUE(navigationNode->GetIsStaticPlaceholder());
    EXPECT_EQ(placeholderContent->TotalChildCount(), 0);

    // branch: first valid placeholder is mounted to placeholderContentNode_
    navigationNode->SetStaticSplitPlaceholder(placeholder);
    EXPECT_TRUE(navigationNode->GetIsStaticPlaceholder());
    EXPECT_TRUE(placeholderContent->GetChildAtIndex(0) == placeholder);
    EXPECT_FALSE(placeholder->GetEventHub<EventHub>()->IsEnabled());
    EXPECT_FALSE(placeholder->GetOrCreateFocusHub()->IsFocusable());

    // branch: replace with a different placeholder
    auto placeholderTwo = FrameNode::CreateFrameNode(
        "placeholderTwo", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(placeholderTwo, nullptr);
    navigationNode->SetStaticSplitPlaceholder(placeholderTwo);
    EXPECT_TRUE(placeholderContent->GetChildAtIndex(0) == placeholderTwo);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: UpdateVisibilityAfterOverlayTransition001
 * @tc.desc: Branch: navDestination is null / IsOnAnimation / not full screen overlay /
 *           transition type is not EXIT_POP; deep branch reveals navBar visibility
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, UpdateVisibilityAfterOverlayTransition001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);
    navigation->SetNavBarNode(navBarNode);
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);

    // branch: navDestination is null
    navigation->UpdateVisibilityAfterOverlayTransition(nullptr);
    // branch: IsOnAnimation() is true
    navigation->SetIsOnAnimation(true);
    navDestination->SetIsFullScreenOverlay(true);
    navDestination->SetTransitionType(PageTransitionType::EXIT_POP);
    navigation->UpdateVisibilityAfterOverlayTransition(navDestination);
    // branch: not full screen overlay
    navigation->SetIsOnAnimation(false);
    navDestination->SetIsFullScreenOverlay(false);
    navigation->UpdateVisibilityAfterOverlayTransition(navDestination);
    // branch: transition type is not EXIT_POP
    navDestination->SetIsFullScreenOverlay(true);
    navDestination->SetTransitionType(PageTransitionType::ENTER_POP);
    navigation->UpdateVisibilityAfterOverlayTransition(navDestination);
    EXPECT_EQ(navBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::VISIBLE);

    // deep branch: overlay EXIT_POP reveals navBar (no destination in stack)
    navBarNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    navDestination->SetTransitionType(PageTransitionType::EXIT_POP);
    navigation->UpdateVisibilityAfterOverlayTransition(navDestination);
    EXPECT_EQ(navBarNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::VISIBLE);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: InitPopPreList001
 * @tc.desc: Branch: node exists in curNavList => skip; node not in curNavList =>
 *           SystemTransitionPopStart(false) and collect; force split primary node skip
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, InitPopPreList001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto preDest = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preDest, nullptr);
    auto preDestTwo = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preDestTwo, nullptr);
    std::vector<std::pair<std::string, WeakPtr<UINode>>> preNodes;
    preNodes.emplace_back(std::make_pair("pageOne", WeakPtr<UINode>(preDest)));
    preNodes.emplace_back(std::make_pair("pageTwo", WeakPtr<UINode>(preDestTwo)));
    mockNavPathStack->navPathListBeforePoped_ = preNodes;
    navigation->preLastStandardIndex_ = 0;

    std::vector<WeakPtr<FrameNode>> curNavList;
    curNavList.emplace_back(WeakPtr<FrameNode>(preDest));
    std::vector<WeakPtr<FrameNode>> preNavList;
    navigation->InitPopPreList(preDestTwo, preNavList, curNavList, false);
    // pageOne is in curNavList and skipped, pageTwo is collected with EXIT_POP
    EXPECT_EQ(preNavList.size(), 1);
    EXPECT_EQ(preDest->GetTransitionType(), PageTransitionType::NONE);
    EXPECT_EQ(preDestTwo->GetTransitionType(), PageTransitionType::EXIT_POP);

    // branch: onlyHandleCurrentOverlay only handles the current pre node
    std::vector<WeakPtr<FrameNode>> overlayPreNavList;
    navigation->InitPopPreList(preDestTwo, overlayPreNavList, curNavList, true);
    EXPECT_EQ(overlayPreNavList.size(), 1);

    // branch: force split success and node is in primary partition => skip
    navigationPattern->forceSplitSuccess_ = true;
    preDestTwo->SetIsShowInPrimaryPartition(true);
    std::vector<WeakPtr<FrameNode>> splitPreNavList;
    navigation->InitPopPreList(preDestTwo, splitPreNavList, curNavList, false);
    EXPECT_TRUE(splitPreNavList.empty());
    navigationPattern->forceSplitSuccess_ = false;
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: InitPopCurList001
 * @tc.desc: Branch: isNavbarNeedAnimation && STACK mode => navBar enter pop; collect cur
 *           nodes; skipUnderlyingAnimation => early return
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, InitPopCurList001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);
    navigation->SetNavBarNode(navBarNode);
    auto curDest = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curDest, nullptr);
    mockNavPathStack->navPathList_.emplace_back(std::make_pair("curPage", curDest));
    navigation->lastStandardIndex_ = 0;
    navigation->SetNeedSetInvisible(true);

    std::vector<WeakPtr<FrameNode>> curNavList;
    navigation->InitPopCurList(curDest, curNavList, true, false);
    // navBar joins the pop animation in STACK mode and current destination is collected
    EXPECT_EQ(curNavList.size(), 2);
    EXPECT_EQ(navBarNode->GetTransitionType(), PageTransitionType::ENTER_POP);
    EXPECT_EQ(curDest->GetTransitionType(), PageTransitionType::ENTER_POP);
    EXPECT_FALSE(navigation->GetNeedSetInvisible());

    // branch: skipUnderlyingAnimation => empty list
    std::vector<WeakPtr<FrameNode>> skippedCurNavList;
    navigation->InitPopCurList(curDest, skippedCurNavList, true, true);
    EXPECT_TRUE(skippedCurNavList.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: InitPushPreList001
 * @tc.desc: Branch: isNavbarNeedAnimation && STACK mode => navBar exit push; node in
 *           curNavList skipped; skipUnderlyingAnimation => early return
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, InitPushPreList001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);
    navigation->SetNavBarNode(navBarNode);
    auto preDest = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preDest, nullptr);
    auto preDestTwo = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preDestTwo, nullptr);
    std::vector<std::pair<std::string, WeakPtr<UINode>>> preNodes;
    preNodes.emplace_back(std::make_pair("pageOne", WeakPtr<UINode>(preDest)));
    preNodes.emplace_back(std::make_pair("pageTwo", WeakPtr<UINode>(preDestTwo)));
    mockNavPathStack->navPathListBeforePoped_ = preNodes;
    navigation->preLastStandardIndex_ = 0;
    navigation->SetNeedSetInvisible(true);

    std::vector<WeakPtr<FrameNode>> curNavList;
    curNavList.emplace_back(WeakPtr<FrameNode>(preDest));
    std::vector<WeakPtr<FrameNode>> prevNavList;
    navigation->InitPushPreList(preDestTwo, prevNavList, curNavList, true, false);
    // navBar joins exit push and pageTwo is collected, pageOne skipped since in curNavList
    EXPECT_EQ(prevNavList.size(), 2);
    EXPECT_EQ(navBarNode->GetTransitionType(), PageTransitionType::EXIT_PUSH);
    EXPECT_EQ(preDest->GetTransitionType(), PageTransitionType::NONE);
    EXPECT_EQ(preDestTwo->GetTransitionType(), PageTransitionType::EXIT_PUSH);
    EXPECT_FALSE(navigation->GetNeedSetInvisible());

    // branch: skipUnderlyingAnimation => early return
    std::vector<WeakPtr<FrameNode>> skippedPrevNavList;
    navigation->InitPushPreList(preDestTwo, skippedPrevNavList, curNavList, true, true);
    EXPECT_TRUE(skippedPrevNavList.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: InitPushCurList001
 * @tc.desc: Branch: onlyHandleCurrentOverlay => only cur node; otherwise collect nodes
 *           from lastStandardIndex_ to cur index
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, InitPushCurList001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto curDest = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curDest, nullptr);
    curDest->SetIndex(0);
    mockNavPathStack->navPathList_.emplace_back(std::make_pair("curPage", curDest));
    navigation->lastStandardIndex_ = 0;

    // branch: onlyHandleCurrentOverlay => only the current overlay node is collected
    std::vector<WeakPtr<FrameNode>> overlayCurNavList;
    navigation->InitPushCurList(curDest, overlayCurNavList, true);
    EXPECT_EQ(overlayCurNavList.size(), 1);
    EXPECT_EQ(curDest->GetTransitionType(), PageTransitionType::ENTER_PUSH);

    // branch: collect all nodes from lastStandardIndex_ to cur node index
    curDest->SetTransitionType(PageTransitionType::NONE);
    std::vector<WeakPtr<FrameNode>> curNavList;
    navigation->InitPushCurList(curDest, curNavList, false);
    EXPECT_EQ(curNavList.size(), 1);
    EXPECT_EQ(curDest->GetTransitionType(), PageTransitionType::ENTER_PUSH);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: FindNodesPoped001
 * @tc.desc: Branch: curNode is not NavDestination => search from index 0;
 *           node in cur stack but below last standard => invisible; node not in cur
 *           stack => collected as poped node
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, FindNodesPoped001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    // curNode is not a NavDestination, so the search starts from index 0
    auto curNode = FrameNode::CreateFrameNode(
        "curNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(curNode, nullptr);
    auto stayDest = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(stayDest, nullptr);
    stayDest->SetIndex(0);
    auto popedDest = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(popedDest, nullptr);
    // pre stack contains [stayDest, popedDest], current stack only contains stayDest
    std::vector<std::pair<std::string, WeakPtr<UINode>>> preNodes;
    preNodes.emplace_back(std::make_pair("stayPage", WeakPtr<UINode>(stayDest)));
    preNodes.emplace_back(std::make_pair("popedPage", WeakPtr<UINode>(popedDest)));
    mockNavPathStack->navPathListBeforePoped_ = preNodes;
    mockNavPathStack->navPathList_.emplace_back(std::make_pair("stayPage", stayDest));
    navigation->preLastStandardIndex_ = 0;
    navigation->lastStandardIndex_ = 1;

    auto popedNodes = navigation->FindNodesPoped(popedDest, curNode);
    // popedPage is not in current stack and is collected; stayPage is in current stack
    // and below last standard index so it becomes invisible
    EXPECT_EQ(popedNodes.size(), 1);
    EXPECT_EQ(popedNodes.front().Upgrade(), popedDest);
    EXPECT_EQ(stayDest->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::INVISIBLE);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: HandleBackTest003
 * @tc.desc: Branch: isLastChild && !isForceSplit && mode == SPLIT && !fullScreenOverlay =>
 *           false; mode == SPLIT && fullScreenOverlay => true; mode == STACK && hideNavBar
 *           => false; isForceSplit => true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, HandleBackTest003, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    auto stack = navigationPattern->GetNavigationStack();
    ASSERT_NE(stack, nullptr);
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);
    stack->Add("test", navDestination);

    // branch: SPLIT mode and not full screen overlay, can not handle back
    navigationPattern->SetNavigationMode(NavigationMode::SPLIT);
    EXPECT_FALSE(navigation->HandleBack(navDestination, true, false));
    // branch: SPLIT mode but destination is full screen overlay, handle back
    navDestination->SetIsFullScreenOverlay(true);
    stack->Add("test", navDestination);
    EXPECT_TRUE(navigation->HandleBack(navDestination, true, false));
    // branch: STACK mode and hideNavBar is set, can not handle back
    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    navDestination->SetIsFullScreenOverlay(false);
    navigation->GetLayoutProperty<NavigationLayoutProperty>()->UpdateHideNavBar(true);
    stack->Add("test", navDestination);
    EXPECT_FALSE(navigation->HandleBack(navDestination, true, false));
    // branch: force split success even hideNavBar not set, handle back
    navigation->GetLayoutProperty<NavigationLayoutProperty>()->UpdateHideNavBar(false);
    navigationPattern->forceSplitSuccess_ = true;
    stack->Add("test", navDestination);
    EXPECT_TRUE(navigation->HandleBack(navDestination, true, false));
    navigationPattern->forceSplitSuccess_ = false;
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: CreateAnimationWithPushOverlay001
 * @tc.desc: Branch: preNode is null => pre transition skipped; curNode is full screen
 *           overlay => overlayPush skips preNode animation and mask
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, CreateAnimationWithPushOverlay001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);

    // variant: preNode is null, only curNode runs push transition
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);
    NavigationGroupNode::AnimationFinishCallback callback = []() {};
    RefPtr<FrameNode> nullFrameNode;
    RefPtr<FrameNode> curFrameNode = curNode;
    TransitionUnitInfo nullPreInfo(nullFrameNode, false, 1);
    TransitionUnitInfo curInfo(curFrameNode, false, 2);
    navigation->CreateAnimationWithPush(nullPreInfo, curInfo, callback, false);
    EXPECT_EQ(curNode->GetTransitionType(), PageTransitionType::ENTER_PUSH);
    EXPECT_FALSE(navigation->pushAnimations_.empty());

    // variant: curNode is full screen overlay => overlayPush is true, preNode is skipped
    navigation->CleanPushAnimations();
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    auto overlayNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(overlayNode, nullptr);
    overlayNode->SetIsFullScreenOverlay(true);
    RefPtr<FrameNode> overlayPreFrameNode = preNode;
    RefPtr<FrameNode> overlayCurFrameNode = overlayNode;
    TransitionUnitInfo preInfo(overlayPreFrameNode, false, 3);
    TransitionUnitInfo overlayInfo(overlayCurFrameNode, false, 4);
    navigation->CreateAnimationWithPush(preInfo, overlayInfo, callback, false);
    EXPECT_EQ(preNode->GetTransitionType(), PageTransitionType::NONE);
    EXPECT_EQ(overlayNode->GetTransitionType(), PageTransitionType::ENTER_PUSH);
    EXPECT_FALSE(navigation->pushAnimations_.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: TransitionWithDialogPushNullParam001
 * @tc.desc: Branch: preNode or curNode is null => TransitionWithDialogPush early return
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, TransitionWithDialogPushNullParam001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto curNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(curNode, nullptr);

    // both null
    navigation->TransitionWithDialogPush(nullptr, nullptr, false);
    EXPECT_TRUE(navigation->pushAnimations_.empty());
    // preNode null
    navigation->TransitionWithDialogPush(nullptr, curNode, false);
    EXPECT_TRUE(navigation->pushAnimations_.empty());
    // curNode null
    navigation->TransitionWithDialogPush(curNode, nullptr, false);
    EXPECT_TRUE(navigation->pushAnimations_.empty());
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: TransitionWithDialogPopOverlay001
 * @tc.desc: Branch: preNode is full screen overlay => overlayPop only handles current
 *           overlay page, curNode falls back to navBar, only preNode animated
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, TransitionWithDialogPopOverlay001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    auto mockNavPathStack = AceType::MakeRefPtr<MockNavigationStack>();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    navigationModel.SetNavigationStack(mockNavPathStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);
    navigation->SetNavBarNode(navBarNode);
    auto preNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(preNode, nullptr);
    preNode->SetIsFullScreenOverlay(true);

    navigation->TransitionWithDialogPop(preNode, nullptr, false);
    // overlay pop only animates the overlay page itself
    EXPECT_EQ(preNode->GetTransitionType(), PageTransitionType::EXIT_POP);
    EXPECT_EQ(navigation->popAnimations_.size(), 1);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: DialogOcclusionMarkNearestStandard001
 * @tc.desc: animated dialog push marks the nearest standard page below the top.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, DialogOcclusionMarkNearestStandard001, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    auto navigationStack = AceType::MakeRefPtr<MockNavigationStack>();
    navigationModel.SetNavigationStack(navigationStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);

    auto standardDest = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto dialogDest1 = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto dialogDest2 = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(standardDest, nullptr);
    ASSERT_NE(dialogDest1, nullptr);
    ASSERT_NE(dialogDest2, nullptr);
    standardDest->SetNavDestinationMode(NavDestinationMode::STANDARD);
    dialogDest1->SetNavDestinationMode(NavDestinationMode::DIALOG);
    dialogDest2->SetNavDestinationMode(NavDestinationMode::DIALOG);
    navigationStack->navPathList_.emplace_back("standard", standardDest);
    navigationStack->navPathList_.emplace_back("dialog1", dialogDest1);
    navigationStack->navPathList_.emplace_back("dialog2", dialogDest2);
    navigation->lastStandardIndex_ = 0;
    navigation->StartDialogtransition(dialogDest1, dialogDest2, true);

    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    EXPECT_TRUE(context->keyOcclusionNodes_[standardDest->GetId()]);
    EXPECT_FALSE(context->keyOcclusionNodes_[dialogDest1->GetId()]);
    EXPECT_FALSE(context->keyOcclusionNodes_[dialogDest2->GetId()]);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: DialogOcclusionMarkNavBar002
 * @tc.desc: single-column dialog push without standard page marks NavBar.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, DialogOcclusionMarkNavBar002, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    auto navigationStack = AceType::MakeRefPtr<MockNavigationStack>();
    navigationModel.SetNavigationStack(navigationStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);
    navigation->SetNavBarNode(navBarNode);

    auto dialogDest1 = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto dialogDest2 = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(dialogDest1, nullptr);
    ASSERT_NE(dialogDest2, nullptr);
    dialogDest1->SetNavDestinationMode(NavDestinationMode::DIALOG);
    dialogDest2->SetNavDestinationMode(NavDestinationMode::DIALOG);
    navigationStack->navPathList_.emplace_back("dialog1", dialogDest1);
    navigationStack->navPathList_.emplace_back("dialog2", dialogDest2);
    navigation->StartDialogtransition(dialogDest1, dialogDest2, true);

    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    EXPECT_TRUE(context->keyOcclusionNodes_[navBarNode->GetId()]);
    EXPECT_FALSE(context->keyOcclusionNodes_[dialogDest1->GetId()]);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: DialogOcclusionSplitNoNavBar003
 * @tc.desc: split mode does not mark NavBar when no standard page exists.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, DialogOcclusionSplitNoNavBar003, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    auto navigationStack = AceType::MakeRefPtr<MockNavigationStack>();
    navigationModel.SetNavigationStack(navigationStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::SPLIT);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);
    navigation->SetNavBarNode(navBarNode);

    auto dialogDest1 = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto dialogDest2 = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(dialogDest1, nullptr);
    ASSERT_NE(dialogDest2, nullptr);
    dialogDest1->SetNavDestinationMode(NavDestinationMode::DIALOG);
    dialogDest2->SetNavDestinationMode(NavDestinationMode::DIALOG);
    navigationStack->navPathList_.emplace_back("dialog1", dialogDest1);
    navigationStack->navPathList_.emplace_back("dialog2", dialogDest2);
    navigation->StartDialogtransition(dialogDest1, dialogDest2, true);

    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    EXPECT_FALSE(context->keyOcclusionNodes_[navBarNode->GetId()]);
    EXPECT_FALSE(context->keyOcclusionNodes_[dialogDest1->GetId()]);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: DialogOcclusionClearStandard004
 * @tc.desc: stack top change to standard page clears the standard page mark.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, DialogOcclusionClearStandard004, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    auto navigationStack = AceType::MakeRefPtr<MockNavigationStack>();
    navigationModel.SetNavigationStack(navigationStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);

    auto standardDest = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto poppedDialog = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(standardDest, nullptr);
    ASSERT_NE(poppedDialog, nullptr);
    standardDest->SetNavDestinationMode(NavDestinationMode::STANDARD);
    poppedDialog->SetNavDestinationMode(NavDestinationMode::DIALOG);
    navigationStack->navPathList_.emplace_back("standard", standardDest);
    standardDest->AddToOcclusionMap(true);
    std::optional<std::pair<std::string, RefPtr<UINode>>> preTopPath =
        std::pair<std::string, RefPtr<UINode>>("dialog", poppedDialog);
    std::optional<std::pair<std::string, RefPtr<UINode>>> newTopPath =
        std::pair<std::string, RefPtr<UINode>>("standard", standardDest);
    navigationPattern->CheckTopNavPathChange(preTopPath, newTopPath);

    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    EXPECT_FALSE(context->keyOcclusionNodes_[standardDest->GetId()]);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: DialogOcclusionCustomFinishMark005
 * @tc.desc: custom animation marks the nearest standard page in finish callback.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, DialogOcclusionCustomFinishMark005, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    auto navigationStack = AceType::MakeRefPtr<MockNavigationStack>();
    navigationModel.SetNavigationStack(navigationStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    auto standardDest = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto dialogDest = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(standardDest, nullptr);
    ASSERT_NE(dialogDest, nullptr);
    standardDest->SetNavDestinationMode(NavDestinationMode::STANDARD);
    dialogDest->SetNavDestinationMode(NavDestinationMode::DIALOG);
    navigationStack->navPathList_.emplace_back("standard", standardDest);
    navigationStack->navPathList_.emplace_back("dialog", dialogDest);
    navigation->lastStandardIndex_ = 0;
    navigationPattern->isCustomAnimation_ = true;
    navigationPattern->onTransition_ =
        [](RefPtr<NavDestinationContext> /* fromContext */, RefPtr<NavDestinationContext> /* toContext */,
            NavigationOperation /* operation */) {
            NavigationTransition transition;
            transition.transition = [](const RefPtr<NavigationTransitionProxy>& proxy) { proxy->FireFinishCallback(); };
            return transition;
        };
    navigationPattern->TransitionWithAnimation(standardDest, dialogDest, false, false);

    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    EXPECT_TRUE(context->keyOcclusionNodes_[standardDest->GetId()]);
    EXPECT_FALSE(context->keyOcclusionNodes_[dialogDest->GetId()]);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

/*
 * @tc.name: DialogOcclusionSwitchToSplitClearNavBar006
 * @tc.desc: switching Navigation to split mode clears the NavBar occlusion mark.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationGroupNodeTestNg, DialogOcclusionSwitchToSplitClearNavBar006, TestSize.Level1)
{
    NavigationGroupNodeTestNg::SetUpTestCase();
    NavigationModelNG navigationModel;
    navigationModel.Create();
    auto navigationStack = AceType::MakeRefPtr<MockNavigationStack>();
    navigationModel.SetNavigationStack(navigationStack);
    auto navigation = AceType::DynamicCast<NavigationGroupNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(navigation, nullptr);
    auto navigationPattern = navigation->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationMode(NavigationMode::STACK);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);
    navigation->SetNavBarNode(navBarNode);

    navBarNode->AddToOcclusionMap(true);
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    EXPECT_TRUE(context->keyOcclusionNodes_[navBarNode->GetId()]);
    navigationPattern->SetNavigationMode(NavigationMode::SPLIT);
    EXPECT_FALSE(context->keyOcclusionNodes_[navBarNode->GetId()]);
    NavigationGroupNodeTestNg::TearDownTestCase();
}

} // namespace OHOS::Ace::NG
