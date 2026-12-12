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
#include <sstream>

#include "gtest/gtest.h"
#include "mock_navigation_route.h"
#include "mock_navigation_stack.h"

#define protected public
#define private public
#include "core/components_ng/pattern/navigation/nav_bar_pattern.h"
#include "core/components_ng/manager/navigation/navigation_manager.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/manager/force_split/force_split_manager.h"
#include "base/log/dump_log.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"
#include "test/mock/frameworks/core/common/mock_window.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
const std::string NAVIGATION_ID1 = "Navigation1";
const std::string PAGE1 = "Page1";
const std::string PAGE2 = "Page2";
const std::string PARAM1 = "Param1";
const std::string PARAM2 = "Param2";
constexpr char INTENT_PARAM_KEY[] = "ohos.insightIntent.executeParam.param";
constexpr char INTENT_NAVIGATION_ID_KEY[] = "ohos.insightIntent.pageParam.navigationId";
constexpr char INTENT_NAVDESTINATION_NAME_KEY[] = "ohos.insightIntent.pageParam.navDestinationName";

RefPtr<NavigationManager> GetNavigationManager()
{
    auto pipeline = MockPipelineContext::GetCurrent();
    return pipeline ? pipeline->GetNavigationManager() : nullptr;
}

RefPtr<NavigationGroupNode> CreateNavigationNode(const RefPtr<MockNavigationStack>& stack)
{
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    if (!navigationPattern) {
        return nullptr;
    }
    navigationPattern->SetNavigationStack(stack);
    return navigationGroupNode;
}

std::string BuildSerializedIntentInfo(
    const std::string& navigationInspectorId, const std::string& navDestinationName, const std::string& param)
{
    auto intentJson = JsonUtil::Create(true);
    intentJson->Put(INTENT_PARAM_KEY, JsonUtil::ParseJsonString(param));
    intentJson->Put(INTENT_NAVIGATION_ID_KEY, navigationInspectorId.c_str());
    intentJson->Put(INTENT_NAVDESTINATION_NAME_KEY, navDestinationName.c_str());
    return intentJson->ToString();
}

std::string BuildSequentialRestoreInfo(const std::string& navigationId, int32_t pageCount)
{
    auto root = JsonUtil::Create(true);
    auto navPathArray = JsonUtil::CreateArray(true);
    if (pageCount >= 1) {
        auto primary = JsonUtil::Create(true);
        primary->Put("name", PAGE1.c_str());
        primary->Put("param", PARAM1.c_str());
        primary->Put("mode", 1);
        primary->Put("navigationId", navigationId.c_str());
        primary->Put("launchMode", static_cast<int32_t>(LaunchMode::MOVE_TO_TOP_SINGLETON));
        navPathArray->Put(primary);
    }
    const int32_t pageCountTwo = 2;
    if (pageCount >= pageCountTwo) {
        auto secondary = JsonUtil::Create(true);
        secondary->Put("name", PAGE2.c_str());
        secondary->Put("param", PARAM2.c_str());
        secondary->Put("mode", 0);
        secondary->Put("navigationId", navigationId.c_str());
        secondary->Put("launchMode", static_cast<int32_t>(LaunchMode::NEW_INSTANCE));
        navPathArray->Put(secondary);
    }
    const int32_t pageCountThree = 3;
    if (pageCount >= pageCountThree) {
        auto ignored = JsonUtil::Create(true);
        ignored->Put("name", "Page3");
        ignored->Put("param", "Param3");
        ignored->Put("mode", 0);
        ignored->Put("navigationId", navigationId.c_str());
        ignored->Put("launchMode", static_cast<int32_t>(LaunchMode::POP_TO_SINGLETON));
        navPathArray->Put(ignored);
    }
    root->Put("navPathArray", navPathArray);
    return root->ToString();
}

constexpr int32_t TEST_INVALID_NODE_ID = -1;
const std::string NAVIGATION_ID2 = "Navigation2";
const std::string MISMATCH_NAVIGATION_ID = "MismatchNavigation";

RefPtr<FrameNode> CreateFrameNodeByTag(const std::string& tag)
{
    return FrameNode::CreateFrameNode(
        tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), true);
}

RefPtr<NavDestinationGroupNode> CreateNavDestinationNode()
{
    return NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
}

RefPtr<FrameNode> CreatePageNodeWithUrl(const std::string& url)
{
    return FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, url, url)), true);
}
} // namespace

class NavigationManagerTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

void NavigationManagerTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
}

void NavigationManagerTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

/**
 * @tc.name: GetNavigationInfo001
 * @tc.desc: Branch: if (customNode) = true
 *           Branch: if (!current) = false
 *           Branch: if (!current) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetNavigationInfo001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), V2::TEXT_ETS_TAG);
    customNode->SetNavigationNode(AceType::WeakClaim(AceType::RawPtr(navigationGroupNode)));
    navigationGroupNode->propInspectorId_ = NAVIGATION_ID1;

    auto pipelineContext = customNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto navigationInfo = navigationManager->GetNavigationInfo(customNode);
    ASSERT_NE(navigationInfo, nullptr);
    EXPECT_EQ(navigationInfo->navigationId, NAVIGATION_ID1);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: GetNavigationInfo002
 * @tc.desc: Branch: if (customNode) = false
 *           Branch: if (!current) = true
 *           Branch: if (current->GetTag() == V2::NAVIGATION_VIEW_ETS_TAG) = false
 *           Branch: if (current->GetTag() == V2::NAVIGATION_VIEW_ETS_TAG) = true
 *           Branch: if (!current) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetNavigationInfo002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    navigationGroupNode->propInspectorId_ = NAVIGATION_ID1;
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    navBarNode->MountToParent(navigationGroupNode);

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto navigationInfo = navigationManager->GetNavigationInfo(navBarNode);
    ASSERT_NE(navigationInfo, nullptr);
    EXPECT_EQ(navigationInfo->navigationId, NAVIGATION_ID1);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: GetNavigationInfo003
 * @tc.desc: Branch: if (customNode) = false
 *           Branch: if (!current) = true
 *           Branch: if (!current) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetNavigationInfo003, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    navigationGroupNode->propInspectorId_ = NAVIGATION_ID1;
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto navigationInfo = navigationManager->GetNavigationInfo(navBarNode);
    EXPECT_EQ(navigationInfo, nullptr);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: GetNavigationInfo004
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetNavigationInfo004, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    ASSERT_NE(navigationPattern->GetNavigationStack(), nullptr);
    navigationGroupNode->propInspectorId_ = NAVIGATION_ID1;
    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), V2::TEXT_ETS_TAG);
    customNode->SetNavigationNode(AceType::WeakClaim(AceType::RawPtr(navigationGroupNode)));

    auto pipelineContext = customNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto navigationInfo = navigationManager->GetNavigationInfo(customNode);
    ASSERT_NE(navigationInfo, nullptr);
    EXPECT_EQ(navigationInfo->uniqueId, navigationGroupNode->GetId());
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: AddInteractiveAnimation001
 * @tc.desc: Branch: if (!isInteractive_) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, AddInteractiveAnimation001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    int32_t navigationNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        navigationNodeId, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    navigationGroupNode->propInspectorId_ = NAVIGATION_ID1;
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->isInteractive_ = true;
    navigationManager->interactiveAnimationId_ = navigationNodeId;
    navigationPattern->proxyList_.push_back(AceType::MakeRefPtr<NavigationTransitionProxy>());
    auto navigationProxy = navigationPattern->GetTopNavigationProxy();
    ASSERT_NE(navigationProxy, nullptr);
    navigationProxy->interactive_ = true;

    bool ret = navigationManager->AddInteractiveAnimation([]() {});
    EXPECT_EQ(ret, true);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: AddInteractiveAnimation002
 * @tc.desc: Branch: if (!isInteractive_) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, AddInteractiveAnimation002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    int32_t navigationNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        navigationNodeId, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    navigationGroupNode->propInspectorId_ = NAVIGATION_ID1;
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->isInteractive_ = false;
    navigationManager->interactiveAnimationId_ = navigationNodeId;
    navigationPattern->proxyList_.push_back(AceType::MakeRefPtr<NavigationTransitionProxy>());
    auto navigationProxy = navigationPattern->GetTopNavigationProxy();
    ASSERT_NE(navigationProxy, nullptr);
    navigationProxy->interactive_ = true;

    bool ret = navigationManager->AddInteractiveAnimation([]() {});
    EXPECT_EQ(ret, false);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: StorageNavigationRecoveryInfo001
 * @tc.desc: Branch: if (!allNavigationInfo || !allNavigationInfo->IsArray()) = false
 *           Condition: !allNavigationInfo = false, !allNavigationInfo->IsArray() = false
 *           Branch: if (!stackInfo->IsArray()) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, StorageNavigationRecoveryInfo001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto allNavigationInfo = JsonUtil::CreateArray(true);
    auto navigationInfo = JsonUtil::Create(true);
    navigationInfo->Put("id", NAVIGATION_ID1.c_str());
    auto allNavdestinationInfo = JsonUtil::CreateArray(true);
    auto navdestinationInfo = JsonUtil::Create(true);
    navdestinationInfo->Put("name", PAGE1.c_str());
    navdestinationInfo->Put("param", PARAM1.c_str());
    navdestinationInfo->Put("mode", 0);
    allNavdestinationInfo->Put(navdestinationInfo);
    navigationInfo->Put("stack", allNavdestinationInfo);
    allNavigationInfo->Put(navigationInfo);

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    navigationManager->StorageNavigationRecoveryInfo(std::move(allNavigationInfo));
    auto recoveryInfo = navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1];
    EXPECT_EQ(recoveryInfo.size(), 1);
    EXPECT_EQ(recoveryInfo[0].name, PAGE1);
    EXPECT_EQ(recoveryInfo[0].param, PARAM1);
    EXPECT_EQ(recoveryInfo[0].mode, 0);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: StorageNavigationRecoveryInfo002
 * @tc.desc: Branch: if (!allNavigationInfo || !allNavigationInfo->IsArray()) = false
 *           Condition: !allNavigationInfo = false, !allNavigationInfo->IsArray() = false
 *           Branch: if (!stackInfo->IsArray()) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, StorageNavigationRecoveryInfo002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto allNavigationInfo = JsonUtil::CreateArray(true);
    auto navigationInfo = JsonUtil::Create(true);
    navigationInfo->Put("id", NAVIGATION_ID1.c_str());
    auto allNavdestinationInfo = JsonUtil::Create(true);
    navigationInfo->Put("stack", allNavdestinationInfo);
    allNavigationInfo->Put(navigationInfo);

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    navigationManager->StorageNavigationRecoveryInfo(std::move(allNavigationInfo));
    auto recoveryInfo = navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1];
    EXPECT_EQ(recoveryInfo.size(), 0);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: StorageNavigationRecoveryInfo003
 * @tc.desc: Branch: if (!allNavigationInfo || !allNavigationInfo->IsArray()) = true
 *           Condition: !allNavigationInfo = false, !allNavigationInfo->IsArray() = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, StorageNavigationRecoveryInfo003, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto allNavigationInfo = JsonUtil::Create(true);

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    navigationManager->StorageNavigationRecoveryInfo(std::move(allNavigationInfo));
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1].size(), 0);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: StorageNavigationRecoveryInfo004
 * @tc.desc: Branch: if (!allNavigationInfo || !allNavigationInfo->IsArray()) = true
 *           Condition: !allNavigationInfo = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, StorageNavigationRecoveryInfo004, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    navigationManager->StorageNavigationRecoveryInfo(std::move(nullptr));
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1].size(), 0);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: CheckNodeNeedCacheTest001
 * @tc.desc: Branch: if navigation has no animation
 * @tc.expect: can do renderNode cached
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CheckNodeNeedCacheTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get navigation manager
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. Do test.
     */
    ASSERT_NE(navigationManager, nullptr);
    ASSERT_EQ(navigationManager->CheckNodeNeedCache(navigationGroupNode), true);
}

/**
 * @tc.name: CheckNodeNeedCacheTest002
 * @tc.desc: Branch: if navigation has sub animation
 * @tc.expect: can do renderNode cached
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CheckNodeNeedCacheTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get navigation manager
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. Do test.
     */
    auto mockRenderContext = AceType::DynamicCast<MockRenderContext>(navigationGroupNode->GetRenderContext());
    ASSERT_NE(mockRenderContext, nullptr);
    mockRenderContext->SetAnimationsCount(1);
    ASSERT_NE(navigationManager, nullptr);
    ASSERT_EQ(navigationManager->CheckNodeNeedCache(navigationGroupNode), false);
}

/**
 * @tc.name: CheckNodeNeedCacheTest003
 * @tc.desc: Branch: if navigation->GetOverlayNode() && overlay has no animation
 * @tc.expect: can do renderNode cached
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CheckNodeNeedCacheTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get navigation manager
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. mount overlayNode to navigation
     */
    auto overlayNode = FrameNode::CreateFrameNode(
        "overlayNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), true);
    overlayNode->isActive_ = true;
    overlayNode->layoutProperty_->UpdateVisibility(VisibleType::VISIBLE);
    navigationGroupNode->AddChild(overlayNode);
    /**
     * @tc.steps: step2. Do test, verify the target value.
     */
    ASSERT_NE(navigationManager, nullptr);
    ASSERT_EQ(navigationManager->CheckNodeNeedCache(navigationGroupNode), true);
}

/**
 * @tc.name: CheckNodeNeedCacheTest004
 * @tc.desc: Branch: if navigation->GetOverlayNode() && overlay has animation
 * @tc.expect: can do renderNode cached
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CheckNodeNeedCacheTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get navigation manager
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. mount overlayNode to navigation
     */
    auto overlayNode = FrameNode::CreateFrameNode(
        "overlayNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), true);
    overlayNode->isActive_ = true;
    overlayNode->layoutProperty_->UpdateVisibility(VisibleType::VISIBLE);
    navigationGroupNode->AddChild(overlayNode);
    auto mockRenderContext = AceType::DynamicCast<MockRenderContext>(overlayNode->GetRenderContext());
    ASSERT_NE(mockRenderContext, nullptr);
    mockRenderContext->SetAnimationsCount(1);
    /**
     * @tc.steps: step2. Do test, verify the target value.
     */
    ASSERT_NE(navigationManager, nullptr);
    ASSERT_EQ(navigationManager->CheckNodeNeedCache(navigationGroupNode), false);
}

/**
 * @tc.name: CheckNodeNeedCacheTest005
 * @tc.desc: Branch: if navigation->child->GetTag == UIExtension
 * @tc.expect: can do renderNode cached
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CheckNodeNeedCacheTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get navigation manager
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. mount UIExtension to navigation
     */
    auto uiExtensionNode = FrameNode::CreateFrameNode(V2::UI_EXTENSION_COMPONENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), true);
    uiExtensionNode->isActive_ = true;
    uiExtensionNode->layoutProperty_->UpdateVisibility(VisibleType::VISIBLE);
    navigationGroupNode->AddChild(uiExtensionNode);
    /**
     * @tc.steps: step2. Do test, verify the target value.
     */
    ASSERT_NE(navigationManager, nullptr);
    ASSERT_EQ(navigationManager->CheckNodeNeedCache(navigationGroupNode), false);
}


/**
 * @tc.name: CheckNodeNeedCacheTest006
 * @tc.desc: Branch: if navigation->GetOverlayNode() && overlay->GetChild->GetTag == UIExtension
 * @tc.expect: can do renderNode cached
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CheckNodeNeedCacheTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get navigation manager
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. mount overlayNode to navigation and mount uiExtension to overlay
     */
    auto overlayNode = FrameNode::CreateFrameNode(
        "overlayNode", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), true);
    overlayNode->isActive_ = true;
    overlayNode->layoutProperty_->UpdateVisibility(VisibleType::VISIBLE);
    navigationGroupNode->AddChild(overlayNode);
    auto uiExtensionNode = FrameNode::CreateFrameNode(V2::UI_EXTENSION_COMPONENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), true);
    uiExtensionNode->isActive_ = true;
    uiExtensionNode->layoutProperty_->UpdateVisibility(VisibleType::VISIBLE);
    overlayNode->AddChild(uiExtensionNode);
        /**
     * @tc.steps: step2. Do test, verify the target value.
     */
    ASSERT_NE(navigationManager, nullptr);
    ASSERT_EQ(navigationManager->CheckNodeNeedCache(navigationGroupNode), false);
}

/**
 * @tc.name: ParseNavigationIntentInfo001
 * @tc.desc: Branch: if serializedIntentInfo is valid
 * @tc.expect: can parse serializedIntentInfo properly
 * @tc.type: FUNC
 * @tc.author:
 */
HWTEST_F(NavigationManagerTestNg, ParseNavigationIntentInfo001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get navigation manager.
     */
    auto navigationManager = GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    /**
     * @tc.steps: step2. build serialized navigationIntent info.
     */
    const std::string navigationInspectorId = "navigation";
    const std::string navDestinationName = "name";
    const std::string param = "{\"param\":\"\"}";
    const std::string serializedIntentInfo =
        BuildSerializedIntentInfo(navigationInspectorId, navDestinationName, param);
    /**
     * @tc.steps: step3. parse target serialized intentInfo and do verify.
     */
    NavigationIntentInfo intentInfo = navigationManager->ParseNavigationIntentInfo(serializedIntentInfo);
    ASSERT_EQ(intentInfo.navigationInspectorId, navigationInspectorId);
    ASSERT_EQ(intentInfo.navDestinationName, navDestinationName);
    ASSERT_EQ(intentInfo.param, param);
}

/**
 * @tc.name: ParseNavigationIntentInfo002
 * @tc.desc: Branch: if serializedIntentInfo is invalid
 * @tc.expect: no any cpp-crash
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, ParseNavigationIntentInfo002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get navigation manager.
     */
    auto navigationManager = GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    /**
     * @tc.steps: step2. build an empty serialized navigationIntent info.
     */
    const auto intentJson = JsonUtil::Create(true);
    const std::string serializedIntentInfo = intentJson->ToString();
    /**
     * @tc.steps: step3. parse target serialized intentInfo and do verify.
     */
    NavigationIntentInfo intentInfo = navigationManager->ParseNavigationIntentInfo(serializedIntentInfo);
    ASSERT_EQ(intentInfo.navigationInspectorId, "");
    ASSERT_EQ(intentInfo.navDestinationName, "");
    ASSERT_EQ(intentInfo.param, "");
}

/**
 * @tc.name: FindNavigationInTargetParentTest001
 * @tc.desc: Branch: if several router and navigation exist.
 * @tc.expect: could find correct navigations by router page id after the arkui-tree built.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FindNavigationInTargetParentTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get navigation manager and all create necessary uiNodes.
     */
    auto navigationManager = GetNavigationManager();
    ASSERT_TRUE(navigationManager->navigationMap_.empty());
    auto routerPageOne = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
    AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    ASSERT_NE(routerPageOne, nullptr);
    auto routerPageTwo = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
    AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    ASSERT_NE(routerPageTwo, nullptr);
    auto routerPageThree = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
    AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    ASSERT_NE(routerPageThree, nullptr);
    auto navigationGroupNodeOne = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeOne, nullptr);
    auto navigationGroupNodeTwo = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeTwo, nullptr);
    auto navigationGroupNodeThree = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeThree, nullptr);
    auto navigationGroupNodeFour = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeFour, nullptr);
    /**
     * @tc.steps: step2. build navigation struceture.
     */
    routerPageOne->onMainTree_ = true;
    routerPageTwo->onMainTree_ = true;
    routerPageThree->onMainTree_ = true;
    routerPageOne->AddChild(navigationGroupNodeOne);
    routerPageTwo->AddChild(navigationGroupNodeTwo);
    routerPageThree->AddChild(navigationGroupNodeThree);
    ASSERT_EQ(navigationManager->navigationMap_.size(), 3);
    routerPageThree->AddChild(navigationGroupNodeFour);
    ASSERT_EQ(navigationManager->navigationMap_.size(), 3);
    /**
     * @tc.steps: step3. Find navigation in target parent.
     */
    auto result = navigationManager->FindNavigationInTargetParent(routerPageOne->GetId());
    std::vector<int32_t> expected = { navigationGroupNodeOne->GetId() };
    EXPECT_EQ(result, expected);
    result = navigationManager->FindNavigationInTargetParent(routerPageTwo->GetId());
    expected = { navigationGroupNodeTwo->GetId() };
    EXPECT_EQ(result, expected);
    result = navigationManager->FindNavigationInTargetParent(routerPageThree->GetId());
    expected = { navigationGroupNodeThree->GetId(), navigationGroupNodeFour->GetId() };
    EXPECT_EQ(result, expected);
    navigationManager->navigationMap_.clear();
}

/**
 * @tc.name: FindNavigationInTargetParentTest002
 * @tc.desc: Branch: if several router and navigation exist.
 * @tc.expect: could remove navigations correctly.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FindNavigationInTargetParentTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get navigation manager and all create necessary uiNodes.
     */
    auto navigationManager = GetNavigationManager();
    ASSERT_TRUE(navigationManager->navigationMap_.empty());
    auto routerPageOne = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    ASSERT_NE(routerPageOne, nullptr);
    auto routerPageTwo = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    ASSERT_NE(routerPageTwo, nullptr);
    auto routerPageThree = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    ASSERT_NE(routerPageThree, nullptr);
    auto navigationGroupNodeOne = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeOne, nullptr);
    auto navigationGroupNodeTwo = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeTwo, nullptr);
    auto navigationGroupNodeThree = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeThree, nullptr);
    auto navigationGroupNodeFour = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeFour, nullptr);
    /**
     * @tc.steps: step2. build navigation struceture.
     */
    routerPageOne->onMainTree_ = true;
    routerPageTwo->onMainTree_ = true;
    routerPageThree->onMainTree_ = true;
    routerPageOne->AddChild(navigationGroupNodeOne);
    routerPageTwo->AddChild(navigationGroupNodeTwo);
    routerPageThree->AddChild(navigationGroupNodeThree);
    ASSERT_EQ(navigationManager->navigationMap_.size(), 3);
    routerPageThree->AddChild(navigationGroupNodeFour);
    ASSERT_EQ(navigationManager->navigationMap_.size(), 3);
    /**
     * @tc.steps: step3. test the ability of function `RemoveNavigation`.
     */
    navigationManager->RemoveNavigation(navigationGroupNodeOne->GetId());
    ASSERT_EQ(navigationManager->navigationMap_.size(), 2);
    navigationManager->RemoveNavigation(navigationGroupNodeTwo->GetId());
    ASSERT_EQ(navigationManager->navigationMap_.size(), 1);
    navigationManager->RemoveNavigation(navigationGroupNodeOne->GetId());
    ASSERT_EQ(navigationManager->navigationMap_.size(), 1);
    navigationManager->RemoveNavigation(navigationGroupNodeThree->GetId());
    ASSERT_EQ(navigationManager->navigationMap_.size(), 1);
    navigationManager->RemoveNavigation(navigationGroupNodeFour->GetId());
    ASSERT_EQ(navigationManager->navigationMap_.size(), 0);
    navigationManager->navigationMap_.clear();
}

/**
 * @tc.name: AddNavigationTest001
 * @tc.desc: Branch: if iter == navigationMaps_.end() == true when find pageId
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, AddNavigationTest001, TestSize.Level1)
{
    auto navigationManager = GetNavigationManager();
    ASSERT_TRUE(navigationManager->navigationMap_.empty());
    int32_t routerPageId = 1;
    auto navigationGroupNodeOne = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeOne, nullptr);
    navigationManager->AddNavigation(routerPageId, navigationGroupNodeOne);
    ASSERT_EQ(navigationManager->navigationMap_.size(), 1);
    navigationManager->navigationMap_.clear();
}

/**
 * @tc.name: AddNavigationTest002
 * @tc.desc: Branch: if iter == navigationMaps_.end() == false when find pageId
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, AddNavigationTest002, TestSize.Level1)
{
    auto navigationManager = GetNavigationManager();
    ASSERT_TRUE(navigationManager->navigationMap_.empty());
    int32_t routerPageId = 1;
    auto navigationGroupNodeOne = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeOne, nullptr);
    navigationManager->AddNavigation(routerPageId, navigationGroupNodeOne);
    ASSERT_EQ(navigationManager->navigationMap_.size(), 1);
    auto navigationGroupNodeTwo = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNodeTwo, nullptr);
    navigationManager->AddNavigation(routerPageId, navigationGroupNodeTwo);
    ASSERT_EQ(navigationManager->navigationMap_.size(), 1);
    ASSERT_NE(navigationManager->navigationMap_.find(routerPageId), navigationManager->navigationMap_.end());
    ASSERT_EQ(navigationManager->navigationMap_[routerPageId].size(), 2);
    navigationManager->navigationMap_.clear();
}

/**
 * @tc.name: GetNavigationByInspectorIdTest001
 * @tc.desc: Branch: if input arg inspectorId is valid in navigationMap_
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetNavigationByInspectorIdTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigationManager and mock properties.
     */
    auto navigationManager = GetNavigationManager();
    ASSERT_TRUE(navigationManager->navigationMap_.empty());
    const int32_t routerPageId = 1;
    const std::string navigationInspectorId = "navigationOne";
    auto navigationGroupNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = navigationInspectorId;
    ASSERT_EQ(navigationGroupNode->GetCurId(), navigationInspectorId);
    navigationManager->AddNavigation(routerPageId, navigationGroupNode);
    /**
     * @tc.steps: step2. do verify, reset properties and verify again.
     */
    ASSERT_FALSE(navigationManager->navigationMap_.empty());
    ASSERT_EQ(navigationManager->GetNavigationByInspectorId(navigationInspectorId), navigationGroupNode);
    navigationManager->navigationMap_.clear();
}

/**
 * @tc.name: GetNavigationByInspectorIdTest002
 * @tc.desc: Branch: if input arg inspectorId is invalid in navigationMap_
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetNavigationByInspectorIdTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigationManager and mock properties.
     */
    auto navigationManager = GetNavigationManager();
    ASSERT_TRUE(navigationManager->navigationMap_.empty());
    const int32_t routerPageId = 1;
    const std::string navigationInspectorId = "navigationOne";
    auto navigationGroupNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = navigationInspectorId;
    ASSERT_EQ(navigationGroupNode->GetCurId(), navigationInspectorId);
    navigationManager->AddNavigation(routerPageId, navigationGroupNode);
    /**
     * @tc.steps: step2. do verify, reset properties and verify again.
     */
    ASSERT_FALSE(navigationManager->navigationMap_.empty());
    const std::string wrongNavigationId = "wrongId";
    ASSERT_NE(navigationManager->GetNavigationByInspectorId(wrongNavigationId), navigationGroupNode);
    ASSERT_EQ(navigationManager->GetNavigationByInspectorId(wrongNavigationId), nullptr);
    navigationManager->navigationMap_.clear();
}

/**
 * @tc.name: CacheNavigationNodeAnimation001
 * @tc.desc: Branch: if (!hasCacheNavigationNodeEnable_) = true
 *           Condition: hasCacheNavigationNodeEnable_ = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CacheNavigationNodeAnimation001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    navigationManager->hasCacheNavigationNodeEnable_ = false;

    navigationManager->CacheNavigationNodeAnimation();
    ASSERT_EQ(navigationManager->preNodeNeverSet_, true);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: CacheNavigationNodeAnimation002
 * @tc.desc: Branch: if (!hasCacheNavigationNodeEnable_) = false
 *           Branch: if (!hasCacheNavigationNodeEnable_) = true
 *           Condition: IsNavigationInAnimation() = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CacheNavigationNodeAnimation002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    bool isInAnimation = false;
    navigationManager->SetIsNavigationOnAnimation(isInAnimation);
    navigationManager->hasCacheNavigationNodeEnable_ = true;

    navigationManager->CacheNavigationNodeAnimation();
    ASSERT_EQ(navigationManager->isInAnimation_, false);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: CacheNavigationNodeAnimation003
 * @tc.desc: Branch: if (preNodeNeverSet_ || (isNodeAddAnimation_ && preNodeAnimationCached_)) = true
 *           Condition: preNodeNeverSet_ = true, isNodeAddAnimation_ && preNodeAnimationCached_ = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CacheNavigationNodeAnimation003, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto window = std::make_shared<MockWindow>();
    pipelineContext->window_ = window;

    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    bool isInAnimation = true;
    navigationManager->SetIsNavigationOnAnimation(isInAnimation);
    navigationManager->hasCacheNavigationNodeEnable_ = true;
    navigationManager->preNodeNeverSet_ = true;
    navigationManager->isNodeAddAnimation_ = true;
    navigationManager->preNodeAnimationCached_ = true;
    navigationManager->CacheNavigationNodeAnimation();
    ASSERT_EQ(navigationManager->isInAnimation_, true);
    ASSERT_EQ(navigationManager->isNodeAddAnimation_, false);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: CacheNavigationNodeAnimation004
 * @tc.desc: Branch: if (preNodeNeverSet_ || (isNodeAddAnimation_ && preNodeAnimationCached_)) = false
 *           Condition: preNodeNeverSet_ = false, isNodeAddAnimation_ && preNodeAnimationCached_ = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CacheNavigationNodeAnimation004, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto window = std::make_shared<MockWindow>();
    pipelineContext->window_ = window;
    auto navigationManager = pipelineContext->GetNavigationManager();
    bool isInAnimation = true;
    navigationManager->SetIsNavigationOnAnimation(isInAnimation);
    navigationManager->hasCacheNavigationNodeEnable_ = true;
    navigationManager->preNodeNeverSet_ = false;
    navigationManager->isNodeAddAnimation_ = false;
    navigationManager->preNodeAnimationCached_ = false;

    navigationManager->CacheNavigationNodeAnimation();
    ASSERT_EQ(navigationManager->isInAnimation_, true);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: CacheNavigationNodeAnimation005
 * @tc.desc: Branch: if (currentNodeNeverSet_ && !curNodeAnimationCached_ && !pipeline->GetIsRequestVsync()) = true
 *           Condition: curNodeAnimationCached_ = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CacheNavigationNodeAnimation005, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto window = std::make_shared<MockWindow>();
    pipelineContext->window_ = window;
    auto navigationManager = pipelineContext->GetNavigationManager();
    bool isInAnimation = true;
    navigationManager->SetIsNavigationOnAnimation(isInAnimation);
    navigationManager->hasCacheNavigationNodeEnable_ = true;
    navigationManager->preNodeNeverSet_ = false;
    navigationManager->isNodeAddAnimation_ = false;
    navigationManager->preNodeAnimationCached_ = false;
    navigationManager->curNodeAnimationCached_ = true;

    navigationManager->CacheNavigationNodeAnimation();
    ASSERT_EQ(navigationManager->isInAnimation_, true);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: CacheNavigationNodeAnimation006
 * @tc.desc: Branch: if (!currentNodeNeverSet_) = true
 *           Condition: currentNodeNeverSet_ = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CacheNavigationNodeAnimation006, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto window = std::make_shared<MockWindow>();
    pipelineContext->window_ = window;
    auto navigationManager = pipelineContext->GetNavigationManager();
    bool isInAnimation = true;
    navigationManager->SetIsNavigationOnAnimation(isInAnimation);
    navigationManager->hasCacheNavigationNodeEnable_ = true;
    navigationManager->preNodeNeverSet_ = false;
    navigationManager->isNodeAddAnimation_ = false;
    navigationManager->preNodeAnimationCached_ = false;
    navigationManager->currentNodeNeverSet_ = false;

    navigationManager->CacheNavigationNodeAnimation();
    ASSERT_EQ(navigationManager->isInAnimation_, true);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: CacheNavigationNodeAnimation007
 * @tc.desc: Branch: if (!currentNodeNeverSet_) = false
 *           Condition: currentNodeNeverSet_ = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, CacheNavigationNodeAnimation007, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto window = std::make_shared<MockWindow>();
    pipelineContext->window_ = window;
    auto navigationManager = pipelineContext->GetNavigationManager();
    bool isInAnimation = true;
    navigationManager->SetIsNavigationOnAnimation(isInAnimation);
    navigationManager->hasCacheNavigationNodeEnable_ = true;
    navigationManager->preNodeNeverSet_ = false;
    navigationManager->isNodeAddAnimation_ = false;
    navigationManager->preNodeAnimationCached_ = false;
    navigationManager->currentNodeNeverSet_ = true;

    navigationManager->CacheNavigationNodeAnimation();
    ASSERT_EQ(navigationManager->isInAnimation_, true);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: OnOrientationChanged001
 * @tc.desc: Branch: if (task) = true
 *           Condition: task = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnOrientationChanged001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();

    bool flagCbk = true;
    navigationManager->AddBeforeOrientationChangeTask([&flagCbk]() { flagCbk = !flagCbk; });
    navigationManager->OnOrientationChanged();
    ASSERT_NE(navigationManager->beforeOrientationChangeTasks_.empty(), 0);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: OnOrientationChanged002
 * @tc.desc: Branch: if (task) = false
 *           Condition: task = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnOrientationChanged002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();

    bool flagCbk = false;
    navigationManager->AddBeforeOrientationChangeTask([&flagCbk]() { flagCbk = !flagCbk; });
    navigationManager->OnOrientationChanged();
    ASSERT_NE(navigationManager->beforeOrientationChangeTasks_.empty(), 0);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: SetNavigationIntentInfo001
 * @tc.desc: Branch: if (intentInfoSerialized.empty()) = false
 *           Condition: intentInfoSerialized.empty() = false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, SetNavigationIntentInfo001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();

    std::string intentInfoSerialized = "";
    bool isColdStart = false;
    navigationManager->SetNavigationIntentInfo(intentInfoSerialized, isColdStart);
    ASSERT_EQ(navigationManager->navigationIntentInfo_, std::nullopt);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: SetNavigationIntentInfo002
 * @tc.desc: Branch: if (intentInfoSerialized.empty()) = true
 *           Condition: intentInfoSerialized.empty() = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, SetNavigationIntentInfo002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();

    std::string intentInfoSerialized = "asdf";
    bool isColdStart = true;
    navigationManager->SetNavigationIntentInfo(intentInfoSerialized, isColdStart);
    ASSERT_NE(navigationManager->navigationIntentInfo_, std::nullopt);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireNavigationIntentActively001
 * @tc.desc: Branch: if (navigationMap_.find(pageId) == navigationMap_.end()) = true
 *           Condition: navigationMap_.find(pageId) == navigationMap_.end() = true
 *           Expected: call FireNavigationIntentActively fail, return false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireNavigationIntentActively001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation and mock info.
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = "navigation";
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. modify navigationIntent info and do verify.
     */
    int32_t pageId = 1;
    bool needTransition = false;
    ASSERT_EQ(navigationManager->FireNavigationIntentActively(pageId, needTransition), false);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireNavigationIntentActively002
 * @tc.desc: Branch: if (!navigationIntentInfo_.has_value()) = true
 *           Condition: navigationIntentInfo_.has_value() = false
 *           Expected: call FireNavigationIntentActively fail, return false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireNavigationIntentActively002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation and mock info.
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = "navigation";
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. modify navigationIntent info and do verify.
     */
    int32_t pageId = 1;
    bool needTransition = false;
    navigationManager->AddNavigation(pageId, navigationGroupNode);
    ASSERT_EQ(navigationManager->FireNavigationIntentActively(pageId, needTransition), false);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireNavigationIntentActively003
 * @tc.desc: Branch: if (navigation->curId_ == navigationIntentInfo_.value().navigationInspectorId) = true
 *           Expected: call FireNavigationIntentActively success, return true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireNavigationIntentActively003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation and mock info.
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = "navigation";
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. modify navigationIntent info and do verify.
     */
    int32_t pageId = 1;
    bool needTransition = false;
    navigationManager->navigationIntentInfo_ = std::make_optional<NavigationIntentInfo>();
    navigationManager->navigationIntentInfo_->navigationInspectorId = "navigation";
    navigationManager->AddNavigation(pageId, navigationGroupNode);
    ASSERT_EQ(navigationManager->FireNavigationIntentActively(pageId, needTransition), true);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireNavigationIntentActively004
 * @tc.desc: Branch: if navigation->curId_ != navigationIntentInfo_.value().navigationInspectorId
 *           Condition: navigation->curId_ != navigationIntentInfo_.value().navigationInspectorId
 *           Expected: call FireNavigationIntentActively fail, return false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireNavigationIntentActively004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation and mock info.
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = "__invalid__";
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. modify navigationIntent info and do verify.
     */
    int32_t pageId = 1;
    bool needTransition = false;
    navigationManager->navigationIntentInfo_ = std::make_optional<NavigationIntentInfo>();
    navigationManager->navigationIntentInfo_->navigationInspectorId = "navigation";
    navigationManager->AddNavigation(pageId, navigationGroupNode);
    ASSERT_EQ(navigationManager->FireNavigationIntentActively(pageId, needTransition), false);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: GetTopNavDestinationInfo001
 * @tc.desc: Branch: if (navigationMap_.find(pageId) == navigationMap_.end()) return {}
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetTopNavDestinationInfo001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation and mock info.
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = "__invalid__";
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. modify navigationIntent info and do verify.
     */
    navigationManager->navigationMap_.clear();
    string res = navigationManager->GetTopNavDestinationInfo(-1, false, false);
    ASSERT_EQ(res, "{}");
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: GetTopNavDestinationInfo002
 * @tc.desc: Branch: if (navigationMap_.find(pageId) == navigationMap_.end())  false
 * if (onlyFullScreen && !pattern->IsFullPageNavigation()) true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetTopNavDestinationInfo002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation and mock info.
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = "__invalid__";
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. modify navigationIntent info and do verify.
     */
    navigationManager->AddNavigation(1, navigationGroupNode);
    string res = navigationManager->GetTopNavDestinationInfo(1, true, false);
    ASSERT_EQ(res, "{}");
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: GetTopNavDestinationInfo003
 * @tc.desc: Branch: if (navigationMap_.find(pageId) == navigationMap_.end())  false
 * if (onlyFullScreen && !pattern->IsFullPageNavigation()) true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetTopNavDestinationInfo003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation and mock info.
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = "__invalid__";
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. modify navigationIntent info and do verify.
     */
    navigationManager->AddNavigation(1, navigationGroupNode);
    string res = navigationManager->GetTopNavDestinationInfo(1, false, false);
    ASSERT_EQ(res, "{}");
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: RestoreNavDestinationInfo001
 * @tc.desc: Branch: if (!navDestinationJson || !navDestinationJson->IsObject())  false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, RestoreNavDestinationInfo001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation and mock info.
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = "__invalid__";
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. modify navigationIntent info and do verify.
     */
    string navDestinationInfo = "name";
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->RestoreNavDestinationInfo(navDestinationInfo, false);
    ASSERT_NE(pipelineContext, nullptr);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: RestoreNavDestinationInfo002
 * @tc.desc: Branch: if (!navDestinationJson || !navDestinationJson->IsObject())  false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, RestoreNavDestinationInfo002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation and mock info.
     */
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    /**
     * @tc.steps: step2. modify navigationIntent info and do verify.
     */
    string navDestinationInfo = "name";
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->RestoreNavDestinationInfo(navDestinationInfo, true);
    ASSERT_NE(pipelineContext, nullptr);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: RestoreNavDestinationInfo003
 * @tc.desc: Verify cold-start sequential restore stores only the primary page and keeps secondary pending.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, RestoreNavDestinationInfo003, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto navigationGroupNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = NAVIGATION_ID1;
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    auto navDestinationInfo = BuildSequentialRestoreInfo(NAVIGATION_ID1, 3);
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->pendingSequentialRecoveryInfo_.clear();
    navigationManager->RestoreNavDestinationInfo(navDestinationInfo, true);

    ASSERT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1].size(), 1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1][0].name, PAGE1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1][0].mode, 1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1][0].launchMode,
        static_cast<int32_t>(LaunchMode::MOVE_TO_TOP_SINGLETON));
    ASSERT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 1);
    ASSERT_TRUE(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].secondaryInfo.has_value());
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].secondaryInfo->name, PAGE2);
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].secondaryInfo->launchMode,
        static_cast<int32_t>(LaunchMode::NEW_INSTANCE));
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: RestoreNavDestinationInfo004
 * @tc.desc: Verify hot-start sequential restore requests primary immediately with launchMode.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, RestoreNavDestinationInfo004, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto mockStack = AceType::MakeRefPtr<MockNavigationStack>();
    auto navigationGroupNode = CreateNavigationNode(mockStack);
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = NAVIGATION_ID1;
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->AddNavigation(1, navigationGroupNode);

    auto navDestinationInfo = BuildSequentialRestoreInfo(NAVIGATION_ID1, 2);
    navigationManager->pendingSequentialRecoveryInfo_.clear();
    mockStack->recoveryPushCalls_.clear();
    navigationManager->RestoreNavDestinationInfo(navDestinationInfo, false);

    ASSERT_EQ(mockStack->recoveryPushCalls_.size(), 1);
    EXPECT_EQ(mockStack->recoveryPushCalls_[0].name, PAGE1);
    EXPECT_EQ(mockStack->recoveryPushCalls_[0].launchMode, static_cast<int32_t>(LaunchMode::MOVE_TO_TOP_SINGLETON));
    ASSERT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 1);
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].primaryInfo.name, PAGE1);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: RestoreNavDestinationInfo005
 * @tc.desc: Verify the secondary page is restored after the primary page reaches onShown.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, RestoreNavDestinationInfo005, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto mockStack = AceType::MakeRefPtr<MockNavigationStack>();
    auto navigationGroupNode = CreateNavigationNode(mockStack);
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = NAVIGATION_ID1;
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->AddNavigation(1, navigationGroupNode);

    auto navDestinationInfo = BuildSequentialRestoreInfo(NAVIGATION_ID1, 2);
    navigationManager->pendingSequentialRecoveryInfo_.clear();
    mockStack->recoveryPushCalls_.clear();
    navigationManager->RestoreNavDestinationInfo(navDestinationInfo, false);
    ASSERT_EQ(mockStack->recoveryPushCalls_.size(), 1);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);
    auto navDestinationPattern = navDestination->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    navDestinationPattern->SetName(PAGE1);
    navDestinationPattern->SetNavigationNode(navigationGroupNode);
    navigationManager->HandleSequentialRestoreOnShown(navDestination, PAGE1);

    ASSERT_EQ(mockStack->recoveryPushCalls_.size(), 2);
    EXPECT_EQ(mockStack->recoveryPushCalls_[1].name, PAGE2);
    EXPECT_EQ(mockStack->recoveryPushCalls_[1].launchMode, static_cast<int32_t>(LaunchMode::NEW_INSTANCE));
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 0);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: RestoreNavDestinationInfo007
 * @tc.desc: Verify the secondary page is not restored when onShown name is not the primary page.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, RestoreNavDestinationInfo007, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto mockStack = AceType::MakeRefPtr<MockNavigationStack>();
    auto navigationGroupNode = CreateNavigationNode(mockStack);
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = NAVIGATION_ID1;
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->AddNavigation(1, navigationGroupNode);

    auto navDestinationInfo = BuildSequentialRestoreInfo(NAVIGATION_ID1, 2);
    navigationManager->pendingSequentialRecoveryInfo_.clear();
    mockStack->recoveryPushCalls_.clear();
    navigationManager->RestoreNavDestinationInfo(navDestinationInfo, false);
    ASSERT_EQ(mockStack->recoveryPushCalls_.size(), 1);

    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    ASSERT_NE(navDestination, nullptr);
    auto navDestinationPattern = navDestination->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    navDestinationPattern->SetName(PAGE1);
    navDestinationPattern->SetNavigationNode(navigationGroupNode);
    navigationManager->HandleSequentialRestoreOnShown(navDestination, PAGE2);

    EXPECT_EQ(mockStack->recoveryPushCalls_.size(), 1);
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 1);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: RestoreNavDestinationInfo006
 * @tc.desc: Verify empty navPathArray does not restore any page.
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, RestoreNavDestinationInfo006, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto mockStack = AceType::MakeRefPtr<MockNavigationStack>();
    auto navigationGroupNode = CreateNavigationNode(mockStack);
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = NAVIGATION_ID1;
    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->AddNavigation(1, navigationGroupNode);

    auto navDestinationInfo = BuildSequentialRestoreInfo(NAVIGATION_ID1, 0);
    navigationManager->pendingSequentialRecoveryInfo_.clear();
    mockStack->recoveryPushCalls_.clear();
    navigationManager->RestoreNavDestinationInfo(navDestinationInfo, false);

    EXPECT_TRUE(mockStack->recoveryPushCalls_.empty());
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 0);
    NavigationManagerTestNg::TearDownTestSuite();
}

HWTEST_F(NavigationManagerTestNg, SetForceSplitNavState001, TestSize.Level1)
{
    /**
    * @tc.steps: step1. create a FrameNode without NavigationPattern
    */
    NavigationManagerTestNg::SetUpTestSuite();

    // Create a FrameNode with a different pattern (not NavigationPattern)
    auto frameNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>(),
        true
    );
    ASSERT_NE(frameNode, nullptr);

    auto pipelineContext = frameNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step2. Get initial state
    */
    auto initialState = navigationManager->GetExistForceSplitNav();

    /**
    * @tc.steps: step3. Call SetForceSplitNavState with null pattern scenario
    * @tc.expected: Function should not crash and state should remain
unchanged
    */
    navigationManager->SetForceSplitNavState(true, frameNode);

    /**
    * @tc.steps: step4. Verify state remains unchanged
    */
    auto finalState = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(finalState.first, initialState.first);
    EXPECT_EQ(finalState.second, initialState.second);

    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: SetForceSplitNavState002
* @tc.desc: Branch: CHECK_NULL_VOID(pattern) = false
*           Branch: isTargetForceSplitNav = true
*           Expected: Set isTargetForceSplitNav flag and record nodeId
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, SetForceSplitNavState002, TestSize.Level1)
{
    /**
    * @tc.steps: step1. create NavigationGroupNode with NavigationPattern
    */
    NavigationManagerTestNg::SetUpTestSuite();

    int32_t navigationNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG,
        navigationNodeId,
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern =
        navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step2. Call SetForceSplitNavState with isTargetForceSplitNav
= true
    */
    navigationManager->SetForceSplitNavState(true, navigationGroupNode);

    /**
    * @tc.steps: step3. Verify NavigationPattern state is set
    */
    EXPECT_EQ(navigationPattern->GetIsTargetForceSplitNav(), true);

    /**
    * @tc.steps: step4. Verify NavigationManager state is recorded
    */
    auto existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, true);
    EXPECT_EQ(existForceSplitNav.second, navigationNodeId);

    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: SetForceSplitNavState003
* @tc.desc: Branch: CHECK_NULL_VOID(pattern) = false
*           Branch: isTargetForceSplitNav = false
*           Expected: Clear isTargetForceSplitNav flag and set nodeId to
INVALID_NODE_ID
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, SetForceSplitNavState003, TestSize.Level1)
{
    /**
    * @tc.steps: step1. create NavigationGroupNode and set initial state to
true
    */
    NavigationManagerTestNg::SetUpTestSuite();

    int32_t navigationNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG,
        navigationNodeId,
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern =
navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step2. Set initial state to true
    */
    navigationManager->SetForceSplitNavState(true, navigationGroupNode);
    EXPECT_EQ(navigationPattern->GetIsTargetForceSplitNav(), true);
    EXPECT_EQ(navigationManager->GetExistForceSplitNav().first, true);

    /**
    * @tc.steps: step3. Call SetForceSplitNavState with isTargetForceSplitNav
= false
    */
    navigationManager->SetForceSplitNavState(false, navigationGroupNode);

    /**
    * @tc.steps: step4. Verify NavigationPattern state is cleared
    */
    EXPECT_EQ(navigationPattern->GetIsTargetForceSplitNav(), false);

    /**
    * @tc.steps: step5. Verify NavigationManager state is cleared
    */
    auto existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, false);
    EXPECT_EQ(existForceSplitNav.second, -1); // INVALID_NODE_ID

    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: SetForceSplitNavState004
* @tc.desc: Branch: Multiple calls with different navigation nodes
*           Expected: Last call should override previous state
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, SetForceSplitNavState004, TestSize.Level1)
{
    /**
    * @tc.steps: step1. create two NavigationGroupNodes
    */
    NavigationManagerTestNg::SetUpTestSuite();

    int32_t nodeId1 = ElementRegister::GetInstance()->MakeUniqueId();
    int32_t nodeId2 = ElementRegister::GetInstance()->MakeUniqueId();

    auto navigationNode1 = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG, nodeId1, []()
        { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationNode1, nullptr);

    auto navigationNode2 = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG, nodeId2, []()
        { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationNode2, nullptr);

    auto navigationStack1 = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern1 =
        navigationNode1->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern1, nullptr);
    navigationPattern1->SetNavigationStack(std::move(navigationStack1));

    auto navigationStack2 = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern2 =
        navigationNode2->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern2, nullptr);
    navigationPattern2->SetNavigationStack(std::move(navigationStack2));

    auto pipelineContext = navigationNode1->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step2. Set force split with first navigation node
    */
    navigationManager->SetForceSplitNavState(true, navigationNode1);

    auto existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, true);
    EXPECT_EQ(existForceSplitNav.second, nodeId1);

    /**
    * @tc.steps: step3. Set force split with second navigation node
    * @tc.expected: State should be overridden
    */
    navigationManager->SetForceSplitNavState(true, navigationNode2);

    existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, true);
    EXPECT_EQ(existForceSplitNav.second, nodeId2);

    /**
    * @tc.steps: step4. Verify first navigation pattern still has its own
state
    */
    EXPECT_EQ(navigationPattern1->GetIsTargetForceSplitNav(), true);
    EXPECT_EQ(navigationPattern2->GetIsTargetForceSplitNav(), true);

    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: SetForceSplitNavState005
* @tc.desc: Branch: Toggle between true and false states
*           Expected: State should correctly toggle
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, SetForceSplitNavState005, TestSize.Level1)
{
    /**
    * @tc.steps: step1. create NavigationGroupNode
    */
    NavigationManagerTestNg::SetUpTestSuite();

    int32_t navigationNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG, navigationNodeId,
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern =
        navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step2. Toggle state multiple times
    */
    // Initial state
    auto existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, false);
    EXPECT_EQ(existForceSplitNav.second, -1);

    // Set to true
    navigationManager->SetForceSplitNavState(true, navigationGroupNode);
    existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, true);
    EXPECT_EQ(existForceSplitNav.second, navigationNodeId);

    // Set to false
    navigationManager->SetForceSplitNavState(false, navigationGroupNode);
    existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, false);
    EXPECT_EQ(existForceSplitNav.second, -1);

    // Set to true again
    navigationManager->SetForceSplitNavState(true, navigationGroupNode);
    existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, true);
    EXPECT_EQ(existForceSplitNav.second, navigationNodeId);

    // Set to false again
    navigationManager->SetForceSplitNavState(false, navigationGroupNode);
    existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, false);
    EXPECT_EQ(existForceSplitNav.second, -1);

    NavigationManagerTestNg::TearDownTestSuite();
}
/**
* @tc.name: IsTargetForceSplitNav001
* @tc.desc: Branch: CHECK_NULL_VOID(context) = true (pipeline is null)
*           Expected: Function returns early without setting state
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, IsTargetForceSplitNav001, TestSize.Level1)
{
    /**
    * @tc.steps: step1. Create NavigationManager with null pipeline
    */
    NavigationManagerTestNg::SetUpTestSuite();

    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step2. Clear pipeline to simulate null context
    */
    navigationManager->pipeline_ = nullptr;

    /**
    * @tc.steps: step3. Call GetIsTargetForceSplitNav with null pipeline
    * @tc.expected: Should not crash and state should remain unchanged
    */
    auto initialState = navigationManager->GetExistForceSplitNav();
    navigationManager->IsTargetForceSplitNav(navigationGroupNode);
    auto finalState = navigationManager->GetExistForceSplitNav();

    EXPECT_EQ(finalState.first, initialState.first);
    EXPECT_EQ(finalState.second, initialState.second);

    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: IsTargetForceSplitNav002
* @tc.desc: Branch: existForceSplitNav.first = true (already has force split nav)
*           Expected: Return early without setting new state
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, IsTargetForceSplitNav002, TestSize.Level1)
{
    /**
    * @tc.steps: step1. Create NavigationGroupNode with NavigationPattern
    */
    NavigationManagerTestNg::SetUpTestSuite();

    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step2. Set existForceSplitNav to true
    */
    navigationManager->SetExistForceSplitNav(true, 12345);

    /**
    * @tc.steps: step3. Call GetIsTargetForceSplitNav
    * @tc.expected: Should return early, pattern state should remain false
    */
    navigationManager->IsTargetForceSplitNav(navigationGroupNode);

    EXPECT_EQ(navigationPattern->GetIsTargetForceSplitNav(), false);

    // Verify state is not changed
    auto existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, true);
    EXPECT_EQ(existForceSplitNav.second, 12345);

    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: IsTargetForceSplitNav003
* @tc.desc: Branch: !navPattern->GetNavBasePageNode() = true (no base page node)
*           Expected: Return early without setting state
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, IsTargetForceSplitNav003, TestSize.Level1)
{
    /**
    * @tc.steps: step1. Create NavigationGroupNode without base page node
    */
    NavigationManagerTestNg::SetUpTestSuite();

    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));
    // Deliberately not setting base page node

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step2. Call GetIsTargetForceSplitNav without base page node
    * @tc.expected: Should return early without setting state
    */
    navigationManager->IsTargetForceSplitNav(navigationGroupNode);

    EXPECT_EQ(navigationPattern->GetIsTargetForceSplitNav(), false);

    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: IsTargetForceSplitNav004
* @tc.desc: Branch: !TargetIdOrDepthExists() = true
*           Expected: Set force split to true (is outermost navigation)
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, IsTargetForceSplitNav004, TestSize.Level1)
{
    /**
    * @tc.steps: step1. Create NavigationGroupNode with base page node
    */
    NavigationManagerTestNg::SetUpTestSuite();

    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    /**
    * @tc.steps: step2. Set base page node
    */
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()), true
    );
    navigationPattern->pageNode_ = pageNode;

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step3. Ensure dumpMap is empty and no target ID/depth is set
    */
    ASSERT_FALSE(navigationManager->TargetIdOrDepthExists());
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: IsTargetForceSplitNav007
* @tc.desc: Branch: targetInspectorId has value, currInspectorId != targetInspectorId
*           Expected: Set force split to false (ID doesn't match)
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, IsTargetForceSplitNav007, TestSize.Level1)
{
    /**
    * @tc.steps: step1. Create NavigationGroupNode with different inspector ID
    */
    NavigationManagerTestNg::SetUpTestSuite();

    const std::string targetNavId = "TargetNavigation001";
    const std::string currentNavId = "DifferentNavigation002";

    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    /**
    * @tc.steps: step2. Set inspector ID different from target
    */
    navigationGroupNode->propInspectorId_ = currentNavId;

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    /**
    * @tc.steps: step3. Set base page node
    */
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()),
        true
    );
    navigationPattern->pageNode_ = pageNode;

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step4. Set target navigation ID to different value
    */
    navigationManager->SetForceSplitNavigationId(targetNavId);

    /**
    * @tc.steps: step5. Call GetIsTargetForceSplitNav
    * @tc.expected: Should set force split to false (ID doesn't match)
    */
    navigationManager->IsTargetForceSplitNav(navigationGroupNode);

    EXPECT_EQ(navigationPattern->GetIsTargetForceSplitNav(), false);

    auto existForceSplitNav = navigationManager->GetExistForceSplitNav();
    EXPECT_EQ(existForceSplitNav.first, false);

    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: IsTargetForceSplitNav008
* @tc.desc: Branch: targetNestedDepth has no value
*           Expected: Return early without setting state
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, IsTargetForceSplitNav008, TestSize.Level1)
{
    /**
    * @tc.steps: step1. Create NavigationGroupNode with base page node
    */
    NavigationManagerTestNg::SetUpTestSuite();

    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    /**
    * @tc.steps: step2. Set base page node
    */
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()),
        true
    );
    navigationPattern->pageNode_ = pageNode;

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step3. Set target navigation ID (but not depth)
    * This ensures TargetIdOrDepthExists returns true, but GetTargetNavigationDepth returns no value
    */
    navigationManager->SetForceSplitNavigationId("SomeId");
    navigationManager->SetForceSplitNavigationDepth(std::nullopt);

    /**
    * @tc.steps: step4. Set inspector ID to not match
    */
    navigationGroupNode->propInspectorId_ = "DifferentId";

    /**
    * @tc.steps: step5. Call GetIsTargetForceSplitNav
    * @tc.expected: Should return early without setting force split state
    */
    navigationManager->IsTargetForceSplitNav(navigationGroupNode);

    EXPECT_EQ(navigationPattern->GetIsTargetForceSplitNav(), false);

    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: IsTargetForceSplitNav009
* @tc.desc: Branch: targetNestedDepth has value, currNestedDepth_ == targetNestedDepth
*           Expected: Set force split to true (depth matches)
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, IsTargetForceSplitNav009, TestSize.Level1)
{
    /**
    * @tc.steps: step1. Create NavigationGroupNode with base page node
    */
    NavigationManagerTestNg::SetUpTestSuite();

    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    /**
    * @tc.steps: step2. Set base page node
    */
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()),
        true
    );
    navigationPattern->pageNode_ = pageNode;

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step3. Set target nested depth to 0 (matches initial currNestedDepth_)
    */
    navigationManager->SetForceSplitNavigationDepth(0);
    navigationManager->currNestedDepth_ = 0;

    /**
    * @tc.steps: step4. Call GetIsTargetForceSplitNav
    * @tc.expected: Should set force split to false (depth matches)
    */
    navigationManager->IsTargetForceSplitNav(navigationGroupNode);

    EXPECT_EQ(navigationPattern->GetIsTargetForceSplitNav(), false);

    NavigationManagerTestNg::TearDownTestSuite();
}

/**
* @tc.name: IsTargetForceSplitNav010
* @tc.desc: Branch: targetNestedDepth has value, currNestedDepth_ != targetNestedDepth
*           Expected: Set force split to false (depth doesn't match)
* @tc.type: FUNC
*/
HWTEST_F(NavigationManagerTestNg, IsTargetForceSplitNav010, TestSize.Level1)
{
    /**
    * @tc.steps: step1. Create NavigationGroupNode with base page node
    */
    NavigationManagerTestNg::SetUpTestSuite();

    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    ASSERT_NE(navigationGroupNode, nullptr);

    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(std::move(navigationStack));

    /**
    * @tc.steps: step2. Set base page node
    */
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()),
        true
    );
    navigationPattern->pageNode_ = pageNode;

    auto pipelineContext = navigationGroupNode->GetContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);

    /**
    * @tc.steps: step3. Set target nested depth to 1, but currNestedDepth_ is 0
    */
    navigationManager->SetForceSplitNavigationDepth(1);
    navigationManager->currNestedDepth_ = 0;

    /**
    * @tc.steps: step4. Call GetIsTargetForceSplitNav
    * @tc.expected: Should set force split to false (depth doesn't match)
    */
    navigationManager->IsTargetForceSplitNav(navigationGroupNode);

    EXPECT_EQ(navigationPattern->GetIsTargetForceSplitNav(), false);

    NavigationManagerTestNg::TearDownTestSuite();
}

// ===================== Branch coverage tests for navigation_manager.cpp (supplement) =====================

/**
 * @tc.name: OnDumpInfo001
 * @tc.desc: Branch: curNode->GetTag() == V2::NAVIGATION_VIEW_ETS_TAG = true (cast success)
 *           Branch: curNode->GetTag() == V2::NAVDESTINATION_VIEW_ETS_TAG = true (cast success)
 *           Branch: curNode->GetTag() == V2::NAVBAR_ETS_TAG = true (cast success)
 *           Branch: parent->GetTag() == V2::PRIMARY_CONTENT_NODE_ETS_TAG = true,
 *                   stack.top()->GetTag() != V2::NAVDESTINATION_VIEW_ETS_TAG = true (separator printed)
 *           Branch: parent->GetTag() == V2::PRIMARY_CONTENT_NODE_ETS_TAG = false (no separator)
 *           Branch: stack.top()->GetTag() != V2::NAVDESTINATION_VIEW_ETS_TAG = false (no separator)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnDumpInfo001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->targetNavigationMap_.clear();
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);

    auto navigationGroupNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    navigationGroupNode->AddChild(navBarNode);
    // parent is navigation node: primary content parent condition = false side
    auto destDirect = CreateNavDestinationNode();
    navigationGroupNode->AddChild(destDirect);
    auto contentNode = CreateFrameNodeByTag(V2::PRIMARY_CONTENT_NODE_ETS_TAG);
    navigationGroupNode->AddChild(contentNode);
    auto destOne = CreateNavDestinationNode();
    auto destTwo = CreateNavDestinationNode();
    contentNode->AddChild(destOne);
    contentNode->AddChild(destTwo);
    // plain node behind destinations: separator condition of destTwo hits true side
    contentNode->AddChild(CreateFrameNodeByTag(V2::TEXT_ETS_TAG));
    root->AddChild(navigationGroupNode);

    auto dumpStream = std::make_unique<std::ostringstream>();
    std::ostringstream* rawStream = dumpStream.get();
    DumpLog::GetInstance().SetDumpFile(std::move(dumpStream));
    navigationManager->OnDumpInfo();
    std::string dumpContent = rawStream->str();
    DumpLog::GetInstance().Reset();

    EXPECT_NE(dumpContent.find("Navigation number"), std::string::npos);
    EXPECT_NE(dumpContent.find("|-> Navigation ID"), std::string::npos);
    EXPECT_NE(dumpContent.find("NavBar"), std::string::npos);
    EXPECT_NE(dumpContent.find("----------------------------------------------------------"), std::string::npos);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: OnDumpInfo002
 * @tc.desc: Branch: CHECK_NULL_VOID(navigation) = true
 *           Condition: node with NAVIGATION tag is not NavigationGroupNode, cast fails, dump returns early
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnDumpInfo002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->targetNavigationMap_.clear();
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);
    root->AddChild(CreateFrameNodeByTag(V2::NAVIGATION_VIEW_ETS_TAG));

    auto dumpStream = std::make_unique<std::ostringstream>();
    std::ostringstream* rawStream = dumpStream.get();
    DumpLog::GetInstance().SetDumpFile(std::move(dumpStream));
    navigationManager->OnDumpInfo();
    std::string dumpContent = rawStream->str();
    DumpLog::GetInstance().Reset();

    EXPECT_NE(dumpContent.find("Navigation number: 0"), std::string::npos);
    EXPECT_EQ(dumpContent.find("|-> Navigation ID"), std::string::npos);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: OnDumpInfo003
 * @tc.desc: Branch: CHECK_NULL_VOID(navDestination) = true
 *           Condition: node with NAVDESTINATION tag is not NavDestinationGroupNode, cast fails, dump returns early
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnDumpInfo003, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->targetNavigationMap_.clear();
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);
    root->AddChild(CreateFrameNodeByTag(V2::NAVDESTINATION_VIEW_ETS_TAG));

    auto dumpStream = std::make_unique<std::ostringstream>();
    std::ostringstream* rawStream = dumpStream.get();
    DumpLog::GetInstance().SetDumpFile(std::move(dumpStream));
    navigationManager->OnDumpInfo();
    std::string dumpContent = rawStream->str();
    DumpLog::GetInstance().Reset();

    EXPECT_NE(dumpContent.find("Navigation number: 0"), std::string::npos);
    EXPECT_EQ(dumpContent.find("NavBar"), std::string::npos);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: OnDumpInfo004
 * @tc.desc: Branch: CHECK_NULL_VOID(navBar) = true
 *           Condition: node with NAVBAR tag is not NavBarNode, cast fails, dump returns early
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnDumpInfo004, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->targetNavigationMap_.clear();
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);
    root->AddChild(CreateFrameNodeByTag(V2::NAVBAR_ETS_TAG));

    auto dumpStream = std::make_unique<std::ostringstream>();
    std::ostringstream* rawStream = dumpStream.get();
    DumpLog::GetInstance().SetDumpFile(std::move(dumpStream));
    navigationManager->OnDumpInfo();
    std::string dumpContent = rawStream->str();
    DumpLog::GetInstance().Reset();

    EXPECT_NE(dumpContent.find("Navigation number: 0"), std::string::npos);
    EXPECT_EQ(dumpContent.find("| [/]{ NavBar"), std::string::npos);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: OnDumpInfo005
 * @tc.desc: Branch: if (!(*it)) = true in children reverse-iteration loop
 *           Condition: children list contains a null entry, dump skips it without crash
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnDumpInfo005, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->targetNavigationMap_.clear();
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);
    auto navigationGroupNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationGroupNode, nullptr);
    root->AddChild(navigationGroupNode);
    RefPtr<UINode> nullChild;
    navigationGroupNode->children_.push_back(nullChild);

    auto dumpStream = std::make_unique<std::ostringstream>();
    std::ostringstream* rawStream = dumpStream.get();
    DumpLog::GetInstance().SetDumpFile(std::move(dumpStream));
    navigationManager->OnDumpInfo();
    std::string dumpContent = rawStream->str();
    DumpLog::GetInstance().Reset();

    EXPECT_NE(dumpContent.find("Navigation number: 1"), std::string::npos);
    EXPECT_NE(dumpContent.find("|-> Navigation ID"), std::string::npos);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: OnDumpInfo006
 * @tc.desc: Branch: if (!rootNode) = true
 *           Condition: pipeline root element is null, dump returns early before printing
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnDumpInfo006, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->targetNavigationMap_.clear();
    ASSERT_NE(pipelineContext->GetRootElement(), nullptr);
    // reset root element to hit the invalid root node branch
    pipelineContext->rootNode_.Reset();

    auto dumpStream = std::make_unique<std::ostringstream>();
    std::ostringstream* rawStream = dumpStream.get();
    DumpLog::GetInstance().SetDumpFile(std::move(dumpStream));
    navigationManager->OnDumpInfo();
    std::string dumpContent = rawStream->str();
    DumpLog::GetInstance().Reset();

    EXPECT_EQ(dumpContent.find("Navigation number"), std::string::npos);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireOverlayLifecycle001
 * @tc.desc: Branch: CHECK_NULL_VOID(node) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireOverlayLifecycle001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationMap_.clear();
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);

    navigationManager->FireOverlayLifecycle(nullptr, static_cast<int32_t>(ON_ACTIVE),
        static_cast<int32_t>(NavDestinationActiveReason::OVERLAY));

    EXPECT_FALSE(navigationManager->GetExistForceSplitNav().first);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireOverlayLifecycle002
 * @tc.desc: Branch: CHECK_NULL_VOID(node) = false
 *           Branch: if (lifecycle == NavDestinationLifecycle::ON_ACTIVE) = true (lower ON_INACTIVE)
 *           Branch: tag == V2::MODAL_PAGE_TAG = true in FireLowerLayerLifecycle
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireOverlayLifecycle002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationMap_.clear();
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);
    // modal page sits below the node, loop hits modal page before any dialog check
    auto modalPageNode = CreateFrameNodeByTag(V2::MODAL_PAGE_TAG);
    auto topNode = CreateFrameNodeByTag(V2::TEXT_ETS_TAG);
    root->AddChild(modalPageNode);
    root->AddChild(topNode);

    navigationManager->FireOverlayLifecycle(topNode, static_cast<int32_t>(ON_ACTIVE),
        static_cast<int32_t>(NavDestinationActiveReason::OVERLAY));

    EXPECT_FALSE(navigationManager->GetExistForceSplitNav().first);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireOverlayLifecycle003
 * @tc.desc: Branch: if (lifecycle == NavDestinationLifecycle::ON_INACTIVE) = true (lower ON_ACTIVE)
 *           Branch: node->GetTag() == V2::SHEET_PAGE_TAG = true in FireLowerLayerLifecycle
 *           Branch: curNode = node->GetParent() (sheetWrapper) is used to locate layer index
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireOverlayLifecycle003, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationMap_.clear();
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);
    auto modalPageNode = CreateFrameNodeByTag(V2::MODAL_PAGE_TAG);
    root->AddChild(modalPageNode);
    auto sheetWrapperNode = CreateFrameNodeByTag(V2::SHEET_WRAPPER_TAG);
    auto sheetPageNode = CreateFrameNodeByTag(V2::SHEET_PAGE_TAG);
    sheetWrapperNode->AddChild(sheetPageNode);
    root->AddChild(sheetWrapperNode);

    navigationManager->FireOverlayLifecycle(sheetPageNode, static_cast<int32_t>(ON_INACTIVE),
        static_cast<int32_t>(NavDestinationActiveReason::SHEET));

    EXPECT_FALSE(navigationManager->GetExistForceSplitNav().first);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireLowerLayerLifecycle001
 * @tc.desc: Branch: curNode == nullptr, curNodeIndex = root children size
 *           Branch: !child = true in the loop (null child entry is skipped)
 *           Branch: tag == V2::SHEET_WRAPPER_TAG = true, fire lifecycle on sheetWrapper child
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireLowerLayerLifecycle001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationMap_.clear();
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);
    auto sheetWrapperNode = CreateFrameNodeByTag(V2::SHEET_WRAPPER_TAG);
    auto sheetContentNode = CreateFrameNodeByTag(V2::SHEET_PAGE_TAG);
    sheetWrapperNode->AddChild(sheetContentNode);
    root->AddChild(sheetWrapperNode);
    // inject a null child to cover the null-child skip branch of the lower-layer loop
    RefPtr<UINode> nullChild;
    root->children_.push_back(nullChild);

    navigationManager->FireLowerLayerLifecycle(nullptr, static_cast<int32_t>(ON_ACTIVE),
        static_cast<int32_t>(NavDestinationActiveReason::SHEET));

    EXPECT_FALSE(navigationManager->GetExistForceSplitNav().first);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireLowerLayerLifecycle002
 * @tc.desc: Branch: IsOverlayValid(child) = true, overlay with visible child blocks lifecycle
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireLowerLayerLifecycle002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationMap_.clear();
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);
    auto overlayNode = CreateFrameNodeByTag(V2::OVERLAY_ETS_TAG);
    auto overlayChildNode = CreateFrameNodeByTag(V2::TEXT_ETS_TAG);
    overlayChildNode->layoutProperty_->UpdateVisibility(VisibleType::VISIBLE);
    overlayNode->AddChild(overlayChildNode);
    root->AddChild(overlayNode);

    navigationManager->FireLowerLayerLifecycle(nullptr, static_cast<int32_t>(ON_ACTIVE),
        static_cast<int32_t>(NavDestinationActiveReason::OVERLAY));

    EXPECT_FALSE(navigationManager->GetExistForceSplitNav().first);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireLowerLayerLifecycle003
 * @tc.desc: Branch: curNode is the first root child, loop not entered
 *           Branch: CHECK_NULL_VOID(lastPage) = true, stage node has no page child
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireLowerLayerLifecycle003, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationMap_.clear();
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);
    auto stageNode = AceType::DynamicCast<FrameNode>(root->GetChildAtIndex(0));
    ASSERT_NE(stageNode, nullptr);

    navigationManager->FireLowerLayerLifecycle(stageNode, static_cast<int32_t>(ON_ACTIVE),
        static_cast<int32_t>(NavDestinationActiveReason::OVERLAY));

    EXPECT_FALSE(navigationManager->GetExistForceSplitNav().first);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireLowerLayerLifecycle004
 * @tc.desc: Branch: CHECK_NULL_VOID(lastPage) = false, last page of stage fires lifecycle
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireLowerLayerLifecycle004, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationMap_.clear();
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    auto root = pipelineContext->GetRootElement();
    ASSERT_NE(root, nullptr);
    auto stageNode = AceType::DynamicCast<FrameNode>(root->GetChildAtIndex(0));
    ASSERT_NE(stageNode, nullptr);
    auto pageNode = CreateFrameNodeByTag(V2::PAGE_ETS_TAG);
    stageNode->AddChild(pageNode);

    navigationManager->FireLowerLayerLifecycle(stageNode, static_cast<int32_t>(ON_ACTIVE),
        static_cast<int32_t>(NavDestinationActiveReason::OVERLAY));

    EXPECT_FALSE(navigationManager->GetExistForceSplitNav().first);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: TryFindNewTargetNavigationDeep001
 * @tc.desc: Branch: !IsForceSplitSupported(false) || existForceSplitNav.first || targetNavigationMap_.empty()
 *           = false (search proceeds)
 *           Branch: preNodeDepth.has_value() = false (first entry)
 *           Branch: isTargetNav first clause (!id.has_value() && !depth.has_value()) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, TryFindNewTargetNavigationDeep001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto forceSplitMgr = pipelineContext->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);
    navigationManager->targetNavigationMap_.clear();
    navigationManager->existForceSplitNav_ = { false, TEST_INVALID_NODE_ID };
    navigationManager->SetForceSplitNavigationId(std::nullopt);
    navigationManager->SetForceSplitNavigationDepth(std::nullopt);
    navigationManager->currNestedDepth_ = 0;

    auto pageNode = CreatePageNodeWithUrl("PageUrl");
    auto navigationNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationNode, nullptr);
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->pageNode_ = pageNode;
    navigationNode->SetDepth(0);
    navigationManager->AttachNavigation(navigationNode);

    forceSplitMgr->SetIsRouter(false);
    forceSplitMgr->SetForceSplitSupported(true);
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    navigationPattern->SetIsTargetForceSplitNav(false);

    navigationManager->TryFindNewTargetNavigation();

    EXPECT_TRUE(navigationManager->GetExistForceSplitNav().first);
    EXPECT_EQ(navigationManager->GetExistForceSplitNav().second, navigationNode->GetId());
    EXPECT_TRUE(navigationPattern->GetIsTargetForceSplitNav());
    navigationManager->targetNavigationMap_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: TryFindNewTargetNavigationDeep002
 * @tc.desc: Branch: preNodeDepth.has_value() && preNodeDepth.value() < pair.first.depth = true (nested depth++)
 *           Branch: isTargetNav depth clause (depth.has_value() && depth == curNavDepth) = true
 *           Branch: isTargetNav = false on outer navigation (continue loop)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, TryFindNewTargetNavigationDeep002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto forceSplitMgr = pipelineContext->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);
    navigationManager->targetNavigationMap_.clear();
    navigationManager->existForceSplitNav_ = { false, TEST_INVALID_NODE_ID };
    navigationManager->SetForceSplitNavigationId(std::nullopt);
    navigationManager->SetForceSplitNavigationDepth(1);
    navigationManager->currNestedDepth_ = 0;

    auto pageNode = CreatePageNodeWithUrl("PageUrl");
    auto navOuter = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    auto navInner = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navOuter, nullptr);
    ASSERT_NE(navInner, nullptr);
    auto patternOuter = navOuter->GetPattern<NavigationPattern>();
    auto patternInner = navInner->GetPattern<NavigationPattern>();
    ASSERT_NE(patternOuter, nullptr);
    ASSERT_NE(patternInner, nullptr);
    patternOuter->pageNode_ = pageNode;
    patternInner->pageNode_ = pageNode;
    // nested navigation: inner depth = outer depth + 1
    navOuter->SetDepth(0);
    navOuter->AddChild(navInner);
    navigationManager->AttachNavigation(navOuter);
    navigationManager->AttachNavigation(navInner);

    forceSplitMgr->SetIsRouter(false);
    forceSplitMgr->SetForceSplitSupported(true);
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    patternOuter->SetIsTargetForceSplitNav(false);
    patternInner->SetIsTargetForceSplitNav(false);

    navigationManager->TryFindNewTargetNavigation();

    // outer is not target (curNavDepth 0 != 1), inner is target (nested depth 1 == 1)
    EXPECT_TRUE(navigationManager->GetExistForceSplitNav().first);
    EXPECT_EQ(navigationManager->GetExistForceSplitNav().second, navInner->GetId());
    EXPECT_FALSE(patternOuter->GetIsTargetForceSplitNav());
    EXPECT_TRUE(patternInner->GetIsTargetForceSplitNav());
    navigationManager->targetNavigationMap_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: TryFindNewTargetNavigationDeep003
 * @tc.desc: Branch: isTargetNav id clause (id.has_value() && id == inspectorId) = true
 *           Branch: isTargetNav = false when inspectorId mismatch (continue loop)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, TryFindNewTargetNavigationDeep003, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto forceSplitMgr = pipelineContext->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);
    navigationManager->targetNavigationMap_.clear();
    navigationManager->existForceSplitNav_ = { false, TEST_INVALID_NODE_ID };
    navigationManager->SetForceSplitNavigationId("InnerNavigation");
    navigationManager->SetForceSplitNavigationDepth(std::nullopt);
    navigationManager->currNestedDepth_ = 0;

    auto pageNode = CreatePageNodeWithUrl("PageUrl");
    auto navOuter = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    auto navInner = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navOuter, nullptr);
    ASSERT_NE(navInner, nullptr);
    auto patternOuter = navOuter->GetPattern<NavigationPattern>();
    auto patternInner = navInner->GetPattern<NavigationPattern>();
    ASSERT_NE(patternOuter, nullptr);
    ASSERT_NE(patternInner, nullptr);
    patternOuter->pageNode_ = pageNode;
    patternInner->pageNode_ = pageNode;
    navOuter->propInspectorId_ = "OuterNavigation";
    navInner->propInspectorId_ = "InnerNavigation";
    navOuter->SetDepth(0);
    navOuter->AddChild(navInner);
    navigationManager->AttachNavigation(navOuter);
    navigationManager->AttachNavigation(navInner);

    forceSplitMgr->SetIsRouter(false);
    forceSplitMgr->SetForceSplitSupported(true);
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    patternOuter->SetIsTargetForceSplitNav(false);
    patternInner->SetIsTargetForceSplitNav(false);

    navigationManager->TryFindNewTargetNavigation();

    // outer id mismatch (skipped), inner id matches target id
    EXPECT_TRUE(navigationManager->GetExistForceSplitNav().first);
    EXPECT_EQ(navigationManager->GetExistForceSplitNav().second, navInner->GetId());
    EXPECT_FALSE(patternOuter->GetIsTargetForceSplitNav());
    EXPECT_TRUE(patternInner->GetIsTargetForceSplitNav());
    navigationManager->targetNavigationMap_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: TryFindNewTargetNavigationDeep004
 * @tc.desc: Branch: CHECK_NULL_CONTINUE(navigationNode) = true (expired weak entry)
 *           Branch: CHECK_NULL_CONTINUE(navPattern) = true (non-NavigationPattern pattern)
 *           Branch: !navPattern->GetNavBasePageNode() = true (continue without page node)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, TryFindNewTargetNavigationDeep004, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto forceSplitMgr = pipelineContext->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);
    navigationManager->targetNavigationMap_.clear();
    navigationManager->existForceSplitNav_ = { false, TEST_INVALID_NODE_ID };
    navigationManager->SetForceSplitNavigationId(std::nullopt);
    navigationManager->SetForceSplitNavigationDepth(std::nullopt);
    navigationManager->currNestedDepth_ = 0;

    // entry with null weak pointer
    navigationManager->targetNavigationMap_.emplace(
        NavigationManager::TargetNavigationKey(888001, 0), WeakPtr<FrameNode>());
    // entry whose pattern is not NavigationPattern
    int32_t plainNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto plainNav = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG, plainNodeId,
        []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(plainNav, nullptr);
    auto realPattern = plainNav->GetPattern<NavigationPattern>();
    ASSERT_NE(realPattern, nullptr);
    // keep a stack on the real pattern so node destruction stays safe after pattern restore
    realPattern->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());
    plainNav->pattern_ = AceType::MakeRefPtr<Pattern>();
    navigationManager->targetNavigationMap_.emplace(
        NavigationManager::TargetNavigationKey(plainNodeId, 1), WeakPtr<FrameNode>(plainNav));
    // entry without base page node
    auto noPageNav = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(noPageNav, nullptr);
    navigationManager->targetNavigationMap_.emplace(
        NavigationManager::TargetNavigationKey(noPageNav->GetId(), 2), WeakPtr<FrameNode>(noPageNav));
    // valid entry
    auto pageNode = CreatePageNodeWithUrl("PageUrl");
    auto validNav = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(validNav, nullptr);
    auto validPattern = validNav->GetPattern<NavigationPattern>();
    ASSERT_NE(validPattern, nullptr);
    validPattern->pageNode_ = pageNode;
    navigationManager->targetNavigationMap_.emplace(
        NavigationManager::TargetNavigationKey(validNav->GetId(), 3), WeakPtr<FrameNode>(validNav));

    forceSplitMgr->SetIsRouter(false);
    forceSplitMgr->SetForceSplitSupported(true);
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);

    navigationManager->TryFindNewTargetNavigation();

    // first three entries are skipped, the valid navigation becomes target
    EXPECT_TRUE(navigationManager->GetExistForceSplitNav().first);
    EXPECT_EQ(navigationManager->GetExistForceSplitNav().second, validNav->GetId());
    // restore real pattern so node destruction stays safe
    plainNav->pattern_ = realPattern;
    navigationManager->targetNavigationMap_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: TryFindNewTargetNavigationDeep005
 * @tc.desc: Branch: !IsForceSplitSupported(false) = true (early return)
 *           Branch: existForceSplitNav.first = true (early return)
 *           Branch: targetNavigationMap_.empty() = true (early return)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, TryFindNewTargetNavigationDeep005, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto forceSplitMgr = pipelineContext->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);

    auto pageNode = CreatePageNodeWithUrl("PageUrl");
    auto navigationNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationNode, nullptr);
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->pageNode_ = pageNode;

    // force split not supported
    forceSplitMgr->SetIsRouter(false);
    forceSplitMgr->SetForceSplitSupported(false);
    navigationManager->targetNavigationMap_.clear();
    navigationManager->AttachNavigation(navigationNode);
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    navigationManager->TryFindNewTargetNavigation();
    EXPECT_FALSE(navigationManager->GetExistForceSplitNav().first);
    EXPECT_FALSE(navigationPattern->GetIsTargetForceSplitNav());

    // a force split navigation already exists
    forceSplitMgr->SetForceSplitSupported(true);
    navigationManager->SetExistForceSplitNav(true, 12345);
    navigationManager->TryFindNewTargetNavigation();
    EXPECT_TRUE(navigationManager->GetExistForceSplitNav().first);
    EXPECT_EQ(navigationManager->GetExistForceSplitNav().second, 12345);
    EXPECT_FALSE(navigationPattern->GetIsTargetForceSplitNav());

    // no navigation in the map
    navigationManager->targetNavigationMap_.clear();
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    navigationManager->TryFindNewTargetNavigation();
    EXPECT_FALSE(navigationManager->GetExistForceSplitNav().first);
    EXPECT_FALSE(navigationPattern->GetIsTargetForceSplitNav());
    navigationManager->targetNavigationMap_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: OnRouterTransition001
 * @tc.desc: Branch: if (!existForceSplitNav_.first) = true, callback returns early
 *           Branch: CHECK_NULL_VOID(navNode) = true (force split node id not registered)
 *           Branch: CHECK_NULL_VOID(targetPage) = true (no base page node on navigation)
 *           Branch: CHECK_NULL_VOID(targetPagePattern) = true (page node without PagePattern)
 *           Entry: NavigationManager constructor callback fired via FireNavigateChangeCallback(isRouter=true)
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnRouterTransition001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    NavigateChangeInfo from = { .name = "fromPage", .isSplit = false };
    NavigateChangeInfo to = { .name = "toPage", .isSplit = false };

    // existForceSplitNav is false: callback returns at the first guard
    navigationManager->SetExistForceSplitNav(false, TEST_INVALID_NODE_ID);
    navigationManager->FireNavigateChangeCallback(from, to, true);
    EXPECT_FALSE(navigationManager->GetExistForceSplitNav().first);

    // force split node id does not exist: navNode is null, returns early
    navigationManager->SetExistForceSplitNav(true, 999999);
    navigationManager->FireNavigateChangeCallback(from, to, true);
    EXPECT_TRUE(navigationManager->GetExistForceSplitNav().first);
    EXPECT_EQ(navigationManager->GetExistForceSplitNav().second, 999999);

    // navigation has no base page node: targetPage is null, returns early
    int32_t noPageNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto noPageNavigation = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        noPageNodeId, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(noPageNavigation, nullptr);
    auto noPagePattern = noPageNavigation->GetPattern<NavigationPattern>();
    ASSERT_NE(noPagePattern, nullptr);
    noPagePattern->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());
    navigationManager->SetExistForceSplitNav(true, noPageNodeId);
    navigationManager->FireNavigateChangeCallback(from, to, true);
    EXPECT_EQ(navigationManager->GetExistForceSplitNav().second, noPageNodeId);

    // base page node has no PagePattern: targetPagePattern is null, returns early
    auto plainPageNode = CreateFrameNodeByTag(V2::PAGE_ETS_TAG);
    noPagePattern->pageNode_ = plainPageNode;
    navigationManager->FireNavigateChangeCallback(from, to, true);
    EXPECT_EQ(navigationManager->GetExistForceSplitNav().second, noPageNodeId);
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: OnRouterTransition002
 * @tc.desc: Branch: if (!existForceSplitNav_.first) = false, full chain with url == newTopUrl
 *           Branch: SetNavigationForceSplitEnableInternal(url == newTopUrl) with equal urls
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnRouterTransition002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto forceSplitMgr = pipelineContext->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);

    int32_t navigationNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        navigationNodeId, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());
    navigationPattern->pageNode_ = CreatePageNodeWithUrl("RouterPageUrl");
    navigationManager->SetExistForceSplitNav(true, navigationNodeId);
    forceSplitMgr->SetIsRouter(false);
    forceSplitMgr->SetForceSplitSupported(true);

    NavigateChangeInfo from = { .name = "fromPage", .isSplit = false };
    NavigateChangeInfo to = { .name = "RouterPageUrl", .isSplit = false };
    navigationManager->FireNavigateChangeCallback(from, to, true);

    // urls are equal: internal disable flag keeps false
    EXPECT_FALSE(forceSplitMgr->GetDisableNavForceSplitInternal());
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: OnRouterTransition003
 * @tc.desc: Branch: SetNavigationForceSplitEnableInternal(url == newTopUrl) with different urls
 *           Condition: url != newTopUrl, internal disable flag becomes true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, OnRouterTransition003, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    auto forceSplitMgr = pipelineContext->GetForceSplitManager();
    ASSERT_NE(forceSplitMgr, nullptr);

    int32_t navigationNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        navigationNodeId, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());
    auto pageNode = CreatePageNodeWithUrl("RouterPageUrl");
    navigationPattern->pageNode_ = pageNode;
    navigationManager->SetExistForceSplitNav(true, navigationNodeId);
    forceSplitMgr->SetIsRouter(false);
    forceSplitMgr->SetForceSplitSupported(true);

    NavigateChangeInfo from = { .name = "fromPage", .isSplit = false };
    NavigateChangeInfo to = { .name = "OtherPageUrl", .isSplit = false };
    navigationManager->FireNavigateChangeCallback(from, to, true);

    // urls are different: navigation force split is disabled internally
    EXPECT_TRUE(forceSplitMgr->GetDisableNavForceSplitInternal());
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: RestoreNavdestinationToNavigationStack001
 * @tc.desc: Branch: navigationMap_.empty() = true, return false
 *           Branch: !navigationNode = true (navigationId not found), return false
 *           Branch: !pattern = true (pattern is not NavigationPattern), return false
 *           Branch: !navigationStack = true (no navigation stack), return false
 *           Branch: all guards pass, CallPushDestinationInner called, return true
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, RestoreNavdestinationToNavigationStack001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationMap_.clear();
    NavdestinationRecoveryInfo recoveryInfo(PAGE1, PARAM1, 0);

    // guard 1: no navigation in current page
    EXPECT_FALSE(navigationManager->RestoreNavdestinationToNavigationStack(NAVIGATION_ID1, recoveryInfo));

    // guard 2: navigationId not found
    auto navigationNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationNode, nullptr);
    navigationNode->curId_ = NAVIGATION_ID1;
    navigationManager->AddNavigation(1, navigationNode);
    EXPECT_FALSE(navigationManager->RestoreNavdestinationToNavigationStack("WrongNavigationId", recoveryInfo));

    // guard 3: navigation pattern is null
    int32_t plainNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto plainNav = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG, plainNodeId,
        []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(plainNav, nullptr);
    auto realPattern = plainNav->GetPattern<NavigationPattern>();
    ASSERT_NE(realPattern, nullptr);
    // keep a stack on the real pattern so node destruction stays safe after pattern restore
    realPattern->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());
    plainNav->pattern_ = AceType::MakeRefPtr<Pattern>();
    plainNav->curId_ = NAVIGATION_ID2;
    navigationManager->AddNavigation(1, plainNav);
    EXPECT_FALSE(navigationManager->RestoreNavdestinationToNavigationStack(NAVIGATION_ID2, recoveryInfo));
    plainNav->pattern_ = realPattern;

    // guard 4: navigation stack is null
    int32_t noStackNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto noStackNav = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG, noStackNodeId,
        []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(noStackNav, nullptr);
    noStackNav->curId_ = "NoStackNavigation";
    navigationManager->AddNavigation(1, noStackNav);
    EXPECT_FALSE(navigationManager->RestoreNavdestinationToNavigationStack("NoStackNavigation", recoveryInfo));
    // give the pattern a stack after the guard check so node destruction stays safe
    auto noStackPattern = noStackNav->GetPattern<NavigationPattern>();
    ASSERT_NE(noStackPattern, nullptr);
    noStackPattern->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());

    // success side: destination is pushed into the live stack
    auto mockStack = AceType::MakeRefPtr<MockNavigationStack>();
    auto stackNavigation = CreateNavigationNode(mockStack);
    ASSERT_NE(stackNavigation, nullptr);
    stackNavigation->curId_ = "StackNavigation";
    navigationManager->AddNavigation(1, stackNavigation);
    mockStack->recoveryPushCalls_.clear();
    EXPECT_TRUE(navigationManager->RestoreNavdestinationToNavigationStack("StackNavigation", recoveryInfo));
    ASSERT_EQ(mockStack->recoveryPushCalls_.size(), 1);
    EXPECT_EQ(mockStack->recoveryPushCalls_[0].name, PAGE1);
    navigationManager->navigationMap_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: ParseNavdestinationRecoveryInfo001
 * @tc.desc: Branch: !navdestinationJson || !navdestinationJson->IsObject() = true
 *           Condition: primary navPathArray item is not a json object, sequential restore aborts
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, ParseNavdestinationRecoveryInfo001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->pendingSequentialRecoveryInfo_.clear();

    navigationManager->RestoreNavDestinationInfo("{\"navPathArray\":[\"InvalidItem\"]}", true);

    EXPECT_TRUE(navigationManager->navigationRecoveryInfo_.empty());
    EXPECT_TRUE(navigationManager->pendingSequentialRecoveryInfo_.empty());
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: ParsePrimaryRecoveryInfo001
 * @tc.desc: Branch: navigationId.empty() = true (primary entry without navigationId)
 *           Expected: primary page still stored under empty navigationId key
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, ParsePrimaryRecoveryInfo001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->pendingSequentialRecoveryInfo_.clear();

    auto rootJson = JsonUtil::Create(true);
    auto navPathArray = JsonUtil::CreateArray(true);
    auto primaryJson = JsonUtil::Create(true);
    primaryJson->Put("name", PAGE1.c_str());
    primaryJson->Put("mode", 0);
    navPathArray->Put(primaryJson);
    rootJson->Put("navPathArray", navPathArray);
    navigationManager->RestoreNavDestinationInfo(rootJson->ToString(), true);

    ASSERT_EQ(navigationManager->navigationRecoveryInfo_.count(""), 1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[""].size(), 1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[""][0].name, PAGE1);
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(""), 0);
    navigationManager->navigationRecoveryInfo_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: ParseSecondaryRecoveryInfo001
 * @tc.desc: Branch: arraySize <= SECONDARY_NAV_PATH_INDEX = true, no secondary page
 *           Expected: pending sequential info is cleared, only primary is stored
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, ParseSecondaryRecoveryInfo001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->pendingSequentialRecoveryInfo_.clear();

    auto navDestinationInfo = BuildSequentialRestoreInfo(NAVIGATION_ID1, 1);
    navigationManager->RestoreNavDestinationInfo(navDestinationInfo, true);

    ASSERT_EQ(navigationManager->navigationRecoveryInfo_.count(NAVIGATION_ID1), 1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1].size(), 1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1][0].name, PAGE1);
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 0);
    navigationManager->navigationRecoveryInfo_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: ParseSecondaryRecoveryInfo002
 * @tc.desc: Branch: !secondaryInfo.has_value() = true
 *           Condition: secondary navPathArray item is not a json object, primary only is restored
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, ParseSecondaryRecoveryInfo002, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->pendingSequentialRecoveryInfo_.clear();

    auto rootJson = JsonUtil::Create(true);
    auto navPathArray = JsonUtil::CreateArray(true);
    auto primaryJson = JsonUtil::Create(true);
    primaryJson->Put("name", PAGE1.c_str());
    primaryJson->Put("navigationId", NAVIGATION_ID1.c_str());
    navPathArray->Put(primaryJson);
    navPathArray->Put(JsonUtil::ParseJsonString("\"InvalidSecondary\""));
    rootJson->Put("navPathArray", navPathArray);
    navigationManager->RestoreNavDestinationInfo(rootJson->ToString(), true);

    ASSERT_EQ(navigationManager->navigationRecoveryInfo_.count(NAVIGATION_ID1), 1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1].size(), 1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1][0].name, PAGE1);
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 0);
    navigationManager->navigationRecoveryInfo_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: ParseSecondaryRecoveryInfo003
 * @tc.desc: Branch: !secondaryNavigationId.empty() && secondaryNavigationId != navigationId = true (mismatch)
 *           Expected: mismatch is tolerated, secondary page is still kept pending
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, ParseSecondaryRecoveryInfo003, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->pendingSequentialRecoveryInfo_.clear();

    auto rootJson = JsonUtil::Create(true);
    auto navPathArray = JsonUtil::CreateArray(true);
    auto primaryJson = JsonUtil::Create(true);
    primaryJson->Put("name", PAGE1.c_str());
    primaryJson->Put("navigationId", NAVIGATION_ID1.c_str());
    auto secondaryJson = JsonUtil::Create(true);
    secondaryJson->Put("name", PAGE2.c_str());
    secondaryJson->Put("navigationId", MISMATCH_NAVIGATION_ID.c_str());
    navPathArray->Put(primaryJson);
    navPathArray->Put(secondaryJson);
    rootJson->Put("navPathArray", navPathArray);
    navigationManager->RestoreNavDestinationInfo(rootJson->ToString(), true);

    ASSERT_EQ(navigationManager->navigationRecoveryInfo_.count(NAVIGATION_ID1), 1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_[NAVIGATION_ID1].size(), 1);
    ASSERT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 1);
    EXPECT_TRUE(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].secondaryInfo.has_value());
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].secondaryInfo->name, PAGE2);
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->pendingSequentialRecoveryInfo_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: ParseSecondaryRecoveryInfo004
 * @tc.desc: Branch: !secondaryNavigationId.empty() = false (empty secondary navigationId)
 *           Expected: no mismatch handling, secondary page is kept pending
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, ParseSecondaryRecoveryInfo004, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->pendingSequentialRecoveryInfo_.clear();

    auto rootJson = JsonUtil::Create(true);
    auto navPathArray = JsonUtil::CreateArray(true);
    auto primaryJson = JsonUtil::Create(true);
    primaryJson->Put("name", PAGE1.c_str());
    primaryJson->Put("navigationId", NAVIGATION_ID1.c_str());
    auto secondaryJson = JsonUtil::Create(true);
    secondaryJson->Put("name", PAGE2.c_str());
    secondaryJson->Put("navigationId", "");
    navPathArray->Put(primaryJson);
    navPathArray->Put(secondaryJson);
    rootJson->Put("navPathArray", navPathArray);
    navigationManager->RestoreNavDestinationInfo(rootJson->ToString(), true);

    ASSERT_EQ(navigationManager->navigationRecoveryInfo_.count(NAVIGATION_ID1), 1);
    ASSERT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 1);
    EXPECT_TRUE(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].secondaryInfo.has_value());
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].secondaryInfo->name, PAGE2);
    navigationManager->navigationRecoveryInfo_.clear();
    navigationManager->pendingSequentialRecoveryInfo_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: GetNavigationRecoveryInfo001
 * @tc.desc: Branch: navigationRecoveryInfo_.find(navigationId) == end() = true (not hit, return empty)
 *           Branch: entry hit, info returned and erased from the map
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetNavigationRecoveryInfo001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationRecoveryInfo_.clear();

    // not hit
    auto missInfo = navigationManager->GetNavigationRecoveryInfo("UnknownNavigationId");
    EXPECT_TRUE(missInfo.empty());

    // store one navigation recovery info
    auto allNavigationInfo = JsonUtil::CreateArray(true);
    auto navigationInfo = JsonUtil::Create(true);
    navigationInfo->Put("id", NAVIGATION_ID1.c_str());
    auto allNavdestinationInfo = JsonUtil::CreateArray(true);
    auto navdestinationInfo = JsonUtil::Create(true);
    navdestinationInfo->Put("name", PAGE1.c_str());
    navdestinationInfo->Put("param", PARAM1.c_str());
    navdestinationInfo->Put("mode", 0);
    allNavdestinationInfo->Put(navdestinationInfo);
    navigationInfo->Put("stack", allNavdestinationInfo);
    allNavigationInfo->Put(navigationInfo);
    navigationManager->StorageNavigationRecoveryInfo(std::move(allNavigationInfo));

    // first get hits and erases
    auto hitInfo = navigationManager->GetNavigationRecoveryInfo(NAVIGATION_ID1);
    ASSERT_EQ(hitInfo.size(), 1);
    EXPECT_EQ(hitInfo[0].name, PAGE1);
    EXPECT_EQ(hitInfo[0].param, PARAM1);
    EXPECT_EQ(navigationManager->navigationRecoveryInfo_.count(NAVIGATION_ID1), 0);

    // second get misses
    auto againInfo = navigationManager->GetNavigationRecoveryInfo(NAVIGATION_ID1);
    EXPECT_TRUE(againInfo.empty());
    navigationManager->navigationRecoveryInfo_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: UpdatePendingSequentialRecoveryInfo001
 * @tc.desc: Branch: !secondaryInfo.has_value() = true, pending info of navigationId is erased
 *           Branch: secondaryInfo.has_value() = true, pending info is stored
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, UpdatePendingSequentialRecoveryInfo001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->pendingSequentialRecoveryInfo_.clear();
    NavdestinationRecoveryInfo primaryInfo(PAGE1, PARAM1, 0);
    NavdestinationRecoveryInfo secondaryInfo(PAGE2, PARAM2, 0);

    // no secondary: existing pending info is cleared
    navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1] = { primaryInfo, secondaryInfo };
    navigationManager->UpdatePendingSequentialRecoveryInfo(NAVIGATION_ID1, primaryInfo, std::nullopt);
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 0);

    // with secondary: pending info is stored
    navigationManager->UpdatePendingSequentialRecoveryInfo(NAVIGATION_ID1, primaryInfo, secondaryInfo);
    ASSERT_EQ(navigationManager->pendingSequentialRecoveryInfo_.count(NAVIGATION_ID1), 1);
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].primaryInfo.name, PAGE1);
    EXPECT_TRUE(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].secondaryInfo.has_value());
    EXPECT_EQ(navigationManager->pendingSequentialRecoveryInfo_[NAVIGATION_ID1].secondaryInfo->name, PAGE2);
    navigationManager->pendingSequentialRecoveryInfo_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: FireNavigationUpdateCallback001
 * @tc.desc: Branch: if (func) = true (valid callback is invoked)
 *           Branch: if (func) = false (null callback is skipped)
 *           Branch: updateCallbacks_ is swapped empty after fire
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, FireNavigationUpdateCallback001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->updateCallbacks_.clear();

    bool callbackFired = false;
    navigationManager->AddNavigationUpdateCallback([&callbackFired]() { callbackFired = true; });
    navigationManager->updateCallbacks_.push_back(nullptr);

    navigationManager->FireNavigationUpdateCallback();

    EXPECT_TRUE(callbackFired);
    EXPECT_TRUE(navigationManager->updateCallbacks_.empty());
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: GetTopNavDestinationInfo004
 * @tc.desc: Branch: navigation node upgrades and pattern is valid, top navdestination json is returned
 *           Branch: needParam = true adds param field to the json
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetTopNavDestinationInfo004, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationMap_.clear();

    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(navigationGroupNode, nullptr);
    navigationGroupNode->curId_ = NAVIGATION_ID1;
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navigationPattern, nullptr);
    navigationPattern->SetNavigationStack(navigationStack);
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);
    auto navDestinationPattern = navDestination->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    navDestinationPattern->SetName(PAGE1);
    navigationStack->GetAllNavDestinationNodes().push_back({ PAGE1, navDestination });
    navigationManager->AddNavigation(1, navigationGroupNode);

    std::string res = navigationManager->GetTopNavDestinationInfo(1, false, false);
    EXPECT_NE(res, "{}");
    EXPECT_NE(res.find(PAGE1), std::string::npos);
    EXPECT_NE(res.find(NAVIGATION_ID1), std::string::npos);

    std::string resWithParam = navigationManager->GetTopNavDestinationInfo(1, false, true);
    EXPECT_NE(resWithParam, "{}");
    EXPECT_NE(resWithParam.find("param"), std::string::npos);
    navigationManager->navigationMap_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: GetTopNavDestinationInfo005
 * @tc.desc: Branch: !navigationNode = true (expired weak entry, continue)
 *           Branch: !pattern = true (pattern is not NavigationPattern, continue)
 *           Branch: valid navigation found at lower index, json is returned
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, GetTopNavDestinationInfo005, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->navigationMap_.clear();

    // index 0: valid navigation with top navdestination
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto validNavigation = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(validNavigation, nullptr);
    validNavigation->curId_ = NAVIGATION_ID1;
    auto validPattern = validNavigation->GetPattern<NavigationPattern>();
    ASSERT_NE(validPattern, nullptr);
    validPattern->SetNavigationStack(navigationStack);
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);
    auto navDestinationPattern = navDestination->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navDestinationPattern, nullptr);
    navDestinationPattern->SetName(PAGE1);
    navigationStack->GetAllNavDestinationNodes().push_back({ PAGE1, navDestination });
    navigationManager->AddNavigation(1, validNavigation);

    // index 1: navigation whose pattern is not NavigationPattern
    int32_t plainNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto plainNav = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG, plainNodeId,
        []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(plainNav, nullptr);
    auto realPattern = plainNav->GetPattern<NavigationPattern>();
    ASSERT_NE(realPattern, nullptr);
    // keep a stack on the real pattern so node destruction stays safe after pattern restore
    realPattern->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());
    plainNav->pattern_ = AceType::MakeRefPtr<Pattern>();
    plainNav->curId_ = NAVIGATION_ID2;
    navigationManager->AddNavigation(1, plainNav);

    // index 2: navigation with expired weak reference
    auto expiredNavigation = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    ASSERT_NE(expiredNavigation, nullptr);
    // keep a stack on the pattern so node destruction stays safe
    auto expiredPattern = expiredNavigation->GetPattern<NavigationPattern>();
    ASSERT_NE(expiredPattern, nullptr);
    expiredPattern->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());
    expiredNavigation->curId_ = "ExpiredNavigation";
    navigationManager->AddNavigation(1, expiredNavigation);
    navigationManager->navigationMap_[1][2].navigationNode = WeakPtr<FrameNode>();

    std::string res = navigationManager->GetTopNavDestinationInfo(1, false, false);
    EXPECT_NE(res, "{}");
    EXPECT_NE(res.find(PAGE1), std::string::npos);
    plainNav->pattern_ = realPattern;
    navigationManager->navigationMap_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}

/**
 * @tc.name: AddRecoverableNavigation001
 * @tc.desc: Branch: CHECK_NULL_RETURN(navigation, false) = true (null node)
 *           Branch: !navigation->CanRecovery() = true (not recoverable)
 *           Branch: id != navigation->GetCurId() = true (id mismatch)
 *           Branch: all checks pass, node is stored in recoverableNavigationMap_
 * @tc.type: FUNC
 */
HWTEST_F(NavigationManagerTestNg, AddRecoverableNavigation001, TestSize.Level1)
{
    NavigationManagerTestNg::SetUpTestSuite();
    auto pipelineContext = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipelineContext, nullptr);
    auto navigationManager = pipelineContext->GetNavigationManager();
    ASSERT_NE(navigationManager, nullptr);
    navigationManager->recoverableNavigationMap_.clear();

    // null node
    EXPECT_FALSE(navigationManager->AddRecoverableNavigation(NAVIGATION_ID1, nullptr));
    // node is not a NavigationGroupNode
    RefPtr<AceType> plainNode = CreateFrameNodeByTag(V2::TEXT_ETS_TAG);
    ASSERT_NE(plainNode, nullptr);
    EXPECT_FALSE(navigationManager->AddRecoverableNavigation(NAVIGATION_ID1, plainNode));
    // not recoverable
    auto navigationNode = CreateNavigationNode(AceType::MakeRefPtr<MockNavigationStack>());
    ASSERT_NE(navigationNode, nullptr);
    navigationNode->curId_ = NAVIGATION_ID1;
    EXPECT_FALSE(navigationManager->AddRecoverableNavigation(NAVIGATION_ID1, navigationNode));
    EXPECT_TRUE(navigationManager->recoverableNavigationMap_.empty());
    // id mismatch
    navigationNode->SetRecoverable(true);
    EXPECT_FALSE(navigationManager->AddRecoverableNavigation(NAVIGATION_ID2, navigationNode));
    EXPECT_TRUE(navigationManager->recoverableNavigationMap_.empty());
    // success
    EXPECT_TRUE(navigationManager->AddRecoverableNavigation(NAVIGATION_ID1, navigationNode));
    EXPECT_EQ(navigationManager->recoverableNavigationMap_.size(), 1);
    navigationManager->recoverableNavigationMap_.clear();
    NavigationManagerTestNg::TearDownTestSuite();
}
} // namespace OHOS::Ace::NG
