/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "accessor_test_base.h"

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/common/mock_theme_style.h"

#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/navigation/navigation_manager.h"
#include "core/components_ng/pattern/navigation/navigation_declaration.h"
#include "core/interfaces/native/implementation/nav_path_stack_peer_impl.h"
#include "core/interfaces/native/utility/converter.h"
#include "core/interfaces/native/utility/reverse_converter.h"

namespace OHOS::Ace::NG {

using namespace testing;
using namespace testing::ext;
using namespace Converter;

class NavPathStackRecoveryTest : public AccessorTestBase<GENERATED_ArkUINavPathStackAccessor,
    &GENERATED_ArkUIAccessors::getNavPathStackAccessor, NavPathStackPeer> {
public:
    Ark_NodeHandle node_ = nullptr;

    Ark_NodeHandle CreateNode()
    {
        // createNode in the generated basic node API is not implemented, create the
        // Navigation node through the modifier construct, same as ModifierTestBase
        if (!modifier_ || !modifier_->construct) {
            return nullptr;
        }
        return static_cast<Ark_NodeHandle>(modifier_->construct(ElementRegister::GetInstance()->MakeUniqueId(), 0));
    }

    void DisposeNode(Ark_NodeHandle &node)
    {
        if (basicAPI_) {
            basicAPI_->disposeNode(node);
        }
        node = nullptr;
    }

    static void SetUpTestCase()
    {
        AccessorTestBase::SetUpTestCase();

        AccessorTestBase::SetupTheme<NavigationBarTheme>();
        themeConstants_->LoadTheme(0);
        auto taskExecutor = AceType::MakeRefPtr<MockTaskExecutor>(true);
        MockPipelineContext::GetCurrent()->SetTaskExecutor(taskExecutor);
    }

    static void TearDownTestCase()
    {
        // reset the task executor before the base teardown, which destroys the mock pipeline
        MockPipelineContext::GetCurrent()->SetTaskExecutor(nullptr);
        AccessorTestBase::TearDownTestCase();
    }

    virtual void SetUp(void)
    {
        AccessorTestBase::SetUp();

        // create the NavigationNode
        ASSERT_NE(modifier_, nullptr);
        ASSERT_NE(modifier_->construct, nullptr);
        node_ = CreateNode();
        ASSERT_NE(node_, nullptr);
        // link peer to the node
        ASSERT_NE(modifier_->setNavigationOptions1, nullptr);
        Opt_NavPathStack arkValue { .tag = INTEROP_TAG_OBJECT, .value = peer_ };
        modifier_->setNavigationOptions1(nullptr, node_, &arkValue, nullptr);
    }

    virtual void TearDown(void)
    {
        // unlink peer from node
        ASSERT_NE(modifier_, nullptr);
        ASSERT_NE(modifier_->setNavigationOptions1, nullptr);
        Opt_NavPathStack arkValue { .tag = INTEROP_TAG_UNDEFINED, .value = nullptr };
        modifier_->setNavigationOptions1(nullptr, node_, &arkValue, nullptr);
        // destroy node
        DisposeNode(node_);
    }

    inline static const GENERATED_ArkUIBasicNodeAPI *basicAPI_
        = reinterpret_cast<const GENERATED_ArkUIBasicNodeAPI *>(
            GENERATED_GetArkAnyAPI(GENERATED_Ark_APIVariantKind::GENERATED_BASIC,
            GENERATED_ARKUI_BASIC_NODE_API_VERSION)
        );
    inline static const GENERATED_ArkUIFullNodeAPI *fullAPI_
        = reinterpret_cast<const GENERATED_ArkUIFullNodeAPI *>(
            GENERATED_GetArkAnyAPI(GENERATED_Ark_APIVariantKind::GENERATED_FULL, GENERATED_ARKUI_FULL_API_VERSION)
        );
    inline static const GENERATED_ArkUINodeModifiers *nodeModifiers_
        = fullAPI_ ? fullAPI_->getNodeModifiers() : nullptr;

    inline static const GENERATED_ArkUINavigationModifier *modifier_
        = nodeModifiers_ && nodeModifiers_->getNavigationModifier
            ? (*(nodeModifiers_->getNavigationModifier))() : nullptr;
};

/**
 * @tc.name: setPathArrayByRecoveryTest
 * @tc.desc: Check the functionality of interop NavigationStack::SetPathArray
 * @tc.type: FUNC
 */
HWTEST_F(NavPathStackRecoveryTest, setPathArrayByRecoveryTest, TestSize.Level1)
{
    auto stack = peer_->GetNavPathStack();
    ASSERT_NE(stack, nullptr);

    std::vector<NavdestinationRecoveryInfo> navdestinationsInfo;
    NavdestinationRecoveryInfo infoA("PageA", R"({"key":"value"})", static_cast<int32_t>(NavDestinationMode::STANDARD));
    infoA.state = "stateA";
    infoA.componentInfo = "componentInfoA";
    infoA.fileName = "@bundle:entry/ets/pages/PageA";
    infoA.moduleName = "entry";
    navdestinationsInfo.emplace_back(infoA);
    NavdestinationRecoveryInfo infoB("PageB", "", static_cast<int32_t>(NavDestinationMode::DIALOG));
    infoB.state = "stateB";
    navdestinationsInfo.emplace_back(infoB);

    stack->SetPathArray(navdestinationsInfo);

    auto pathNames = stack->GetAllPathName();
    ASSERT_EQ(static_cast<int32_t>(pathNames.size()), 2);
    EXPECT_EQ(pathNames[0], "PageA");
    EXPECT_EQ(pathNames[1], "PageB");

    EXPECT_TRUE(stack->IsFromRecovery(0));
    EXPECT_TRUE(stack->IsFromRecovery(1));
    EXPECT_EQ(stack->GetRecoveredDestinationMode(0), static_cast<int32_t>(NavDestinationMode::STANDARD));
    EXPECT_EQ(stack->GetRecoveredDestinationMode(1), static_cast<int32_t>(NavDestinationMode::DIALOG));
    EXPECT_EQ(stack->GetAutoCleanedState(0), "stateA");
    EXPECT_EQ(stack->GetAutoCleanedState(1), "stateB");
    EXPECT_EQ(stack->GetSerializedParamForRecovery(0), R"({"key":"value"})");
    EXPECT_EQ(stack->GetSerializedParamForRecovery(1), "");

    // component info is delivered only once
    EXPECT_EQ(stack->GetComponentInfo(0), "componentInfoA");
    EXPECT_EQ(stack->GetComponentInfo(0), "");
}

/**
 * @tc.name: createNodeFromRecoveryTest
 * @tc.desc: Check the functionality of interop NavigationStack::CreateNodeFromRecovery
 * @tc.type: FUNC
 */
HWTEST_F(NavPathStackRecoveryTest, createNodeFromRecoveryTest, TestSize.Level1)
{
    auto stack = peer_->GetNavPathStack();
    ASSERT_NE(stack, nullptr);

    std::vector<NavdestinationRecoveryInfo> navdestinationsInfo;
    navdestinationsInfo.emplace_back(NavdestinationRecoveryInfo(
        "PageA", "", static_cast<int32_t>(NavDestinationMode::STANDARD)));
    stack->SetPathArray(navdestinationsInfo);
    ASSERT_EQ(static_cast<int32_t>(stack->GetAllPathName().size()), 1);

    // no builder/route registered in this environment, an empty destination node is created
    RefPtr<UINode> node = nullptr;
    auto result = stack->CreateNodeFromRecovery(0, WeakPtr<UINode>(), node);
    EXPECT_TRUE(result);
    EXPECT_NE(node, nullptr);

    RefPtr<UINode> invalidNode = nullptr;
    auto invalidResult = stack->CreateNodeFromRecovery(100, WeakPtr<UINode>(), invalidNode);
    EXPECT_FALSE(invalidResult);
    EXPECT_EQ(invalidNode, nullptr);
}

/**
 * @tc.name: recoveryNavigationStackTest
 * @tc.desc: Check the functionality of interop NavigationStack::RecoveryNavigationStack
 * @tc.type: FUNC
 */
HWTEST_F(NavPathStackRecoveryTest, recoveryNavigationStackTest, TestSize.Level1)
{
    auto stack = peer_->GetNavPathStack();
    ASSERT_NE(stack, nullptr);

    std::vector<NavdestinationRecoveryInfo> navdestinationsInfo;
    navdestinationsInfo.emplace_back(NavdestinationRecoveryInfo(
        "PageA", "", static_cast<int32_t>(NavDestinationMode::STANDARD)));
    navdestinationsInfo.emplace_back(NavdestinationRecoveryInfo(
        "PageB", "", static_cast<int32_t>(NavDestinationMode::STANDARD)));
    stack->SetPathArray(navdestinationsInfo);
    ASSERT_EQ(static_cast<int32_t>(stack->GetAllPathName().size()), 2);

    // no destination is built in this environment, entries keep recovery flags for lazy build
    stack->RecoveryNavigationStack();

    auto pathNames = stack->GetAllPathName();
    ASSERT_EQ(static_cast<int32_t>(pathNames.size()), 2);
    EXPECT_EQ(pathNames[0], "PageA");
    EXPECT_EQ(pathNames[1], "PageB");
    EXPECT_TRUE(stack->IsFromRecovery(0));
    EXPECT_TRUE(stack->IsFromRecovery(1));
}
} // namespace OHOS::Ace::NG
