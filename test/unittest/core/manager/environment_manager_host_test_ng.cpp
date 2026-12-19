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

#include <any>
#include <functional>
#include <memory>
#include <optional>
#include <string>

#include "gtest/gtest.h"

#include "core/components/common/layout/constants.h"
#include "core/pipeline/base/element_register.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/custom/custom_node.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/syntax/with_env_node.h"
#include "core/pipeline_ng/environment_manager.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string CUSTOM_ENV_TEST_KEY = "arkui.host.custom.env";
const std::string CUSTOM_ENV_TEST_VALUE = "dark";
const std::string CUSTOM_ENV_TEST_VALUE_INNER = "light";
const std::string CUSTOM_ENV_TEST_VALUE_UPDATED = "blue";
const std::string ENV_KEY_UNKNOWN_TEST = "arkui.host.unknown.env";
constexpr char SYSTEM_ENV_DISPATCHER_FULL_KEY[] = "arkui.host.dispatcher.full";
constexpr char SYSTEM_ENV_DISPATCHER_NO_CALLBACK_KEY[] = "arkui.host.dispatcher.no_callback";
constexpr char SYSTEM_ENV_DISPATCHER_UNREGISTERED_KEY[] = "arkui.host.dispatcher.unregistered";
constexpr size_t REGISTRY_CHURN_COUNT = 256;

int32_t g_systemEnvDispatchCount = 0;
std::string g_lastSystemEnvDispatchKey;
int32_t g_valueChangedCount = 0;
std::string g_lastValueChangedKey;

void TestSystemEnvDispatchCallback(const SystemEnvDispatchContext& context)
{
    ++g_systemEnvDispatchCount;
    g_lastSystemEnvDispatchKey = std::string(context.key);
}

void TestValueChangedCallback(const RefPtr<UINode>& node, EnvironmentPropertyKind kind, const std::string& key)
{
    ++g_valueChangedCount;
    g_lastValueChangedKey = key;
}

void ExpectAnyString(const std::any& value, const std::string& expected)
{
    auto stringValue = std::any_cast<std::string>(&value);
    ASSERT_NE(stringValue, nullptr);
    EXPECT_EQ(*stringValue, expected);
}

void ExpectReaderValues(const RefPtr<EnvironmentManager>& envManager, const RefPtr<CustomNode>& reader,
    TextDirection direction, const std::string& customValue)
{
    SystemEnvValue systemResult;
    ASSERT_TRUE(envManager->FindSystemEnvValueByKey(reader, ENV_KEY_DIRECTION, systemResult));
    ASSERT_TRUE(systemResult.GetDirection().has_value());
    EXPECT_EQ(systemResult.GetDirection().value(), direction);
    std::any customResult;
    ASSERT_TRUE(envManager->FindCustomEnvValueByKey(reader, CUSTOM_ENV_TEST_KEY, customResult));
    ExpectAnyString(customResult, customValue);
}

void ExpectReaderUnregistered(
    const RefPtr<EnvironmentManager>& envManager, const RefPtr<CustomNode>& reader, const RefPtr<WithEnvNode>& owner)
{
    EXPECT_EQ(envManager->systemExplicitReaders_.count(reader->GetId()), 0U);
    EXPECT_EQ(envManager->customExplicitReaders_.count(reader->GetId()), 0U);
    EXPECT_EQ(envManager->systemExplicitScopes_.count(owner->GetId()), 0U);
    EXPECT_EQ(envManager->customExplicitScopes_.count(owner->GetId()), 0U);
}
} // namespace

class EnvironmentManagerHostTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockContainer::SetUp();
        MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
        MockContainer::Current()->SetUseNewPipeline();
        MockPipelineContext::SetUp();
    }

    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }

    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @tc.name: EnvironmentManagerHostCustomEnv001
 * @tc.desc: SetCustomEnvValue dispatches added and updated values, RemoveCustomEnvValue dispatches empty value.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostCustomEnv001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);
    withEnvNode->SetCustomEnvProperty(CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE));

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "customEnv");
    ASSERT_NE(customNode, nullptr);
    withEnvNode->AddChild(customNode);

    std::any queryResult;
    ASSERT_TRUE(envManager->FindCustomEnvValueByKey(customNode, CUSTOM_ENV_TEST_KEY, queryResult));
    ExpectAnyString(queryResult, CUSTOM_ENV_TEST_VALUE);

    auto callbackCount = std::make_shared<int32_t>(0);
    auto receivedValue = std::make_shared<std::optional<std::any>>(std::any(CUSTOM_ENV_TEST_VALUE));
    customNode->SetOnCustomEnvUpdateFunc(
        [callbackCount, receivedValue](const std::string& key, const std::optional<std::any>& value) {
            ++(*callbackCount);
            EXPECT_EQ(key, CUSTOM_ENV_TEST_KEY);
            *receivedValue = value;
        });

    EXPECT_TRUE(envManager->SetCustomEnvValue(
        withEnvNode, CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE_UPDATED)));
    EXPECT_EQ(*callbackCount, 1);
    ASSERT_TRUE(receivedValue->has_value());
    ExpectAnyString(receivedValue->value(), CUSTOM_ENV_TEST_VALUE_UPDATED);

    EXPECT_TRUE(envManager->RemoveCustomEnvValue(withEnvNode, CUSTOM_ENV_TEST_KEY));
    EXPECT_EQ(*callbackCount, 2);
    EXPECT_FALSE(receivedValue->has_value());
    EXPECT_FALSE(envManager->FindCustomEnvValueByKey(customNode, CUSTOM_ENV_TEST_KEY, queryResult));
    EXPECT_FALSE(withEnvNode->HasCustomEnvProperty(CUSTOM_ENV_TEST_KEY));
    customNode->SetOnCustomEnvUpdateFunc(
        std::function<void(const std::string&, const std::optional<std::any>&)>());
}

/**
 * @tc.name: EnvironmentManagerHostCustomEnvScope002
 * @tc.desc: Inner WithEnv scope shields outer updates; rebind happens on add and remove.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostCustomEnvScope002, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto outerWithEnv = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(outerWithEnv, nullptr);
    outerWithEnv->SetCustomEnvProperty(CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE));

    auto innerWithEnv = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(innerWithEnv, nullptr);
    outerWithEnv->AddChild(innerWithEnv);

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "customEnv");
    ASSERT_NE(customNode, nullptr);
    innerWithEnv->AddChild(customNode);

    std::any queryResult;
    ASSERT_TRUE(envManager->FindCustomEnvValueByKey(customNode, CUSTOM_ENV_TEST_KEY, queryResult));
    ExpectAnyString(queryResult, CUSTOM_ENV_TEST_VALUE);

    auto callbackCount = std::make_shared<int32_t>(0);
    auto receivedValue = std::make_shared<std::optional<std::any>>(std::any(CUSTOM_ENV_TEST_VALUE));
    customNode->SetOnCustomEnvUpdateFunc(
        [callbackCount, receivedValue](const std::string&, const std::optional<std::any>& value) {
            ++(*callbackCount);
            *receivedValue = value;
        });

    EXPECT_TRUE(envManager->SetCustomEnvValue(
        innerWithEnv, CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE_INNER)));
    EXPECT_EQ(*callbackCount, 1);
    ASSERT_TRUE(receivedValue->has_value());
    ExpectAnyString(receivedValue->value(), CUSTOM_ENV_TEST_VALUE_INNER);

    *callbackCount = 0;
    receivedValue->reset();
    EXPECT_TRUE(envManager->SetCustomEnvValue(
        outerWithEnv, CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE_UPDATED)));
    EXPECT_EQ(*callbackCount, 0);
    EXPECT_FALSE(receivedValue->has_value());

    EXPECT_TRUE(envManager->RemoveCustomEnvValue(innerWithEnv, CUSTOM_ENV_TEST_KEY));
    EXPECT_EQ(*callbackCount, 1);
    EXPECT_FALSE(receivedValue->has_value());

    ASSERT_TRUE(envManager->FindCustomEnvValueByKey(customNode, CUSTOM_ENV_TEST_KEY, queryResult));
    ExpectAnyString(queryResult, CUSTOM_ENV_TEST_VALUE_UPDATED);
    customNode->SetOnCustomEnvUpdateFunc(
        std::function<void(const std::string&, const std::optional<std::any>&)>());
}

/**
 * @tc.name: EnvironmentManagerHostSystemEnv003
 * @tc.desc: SetSystemEnvValue/RemoveSystemEnvValue dispatch direction and font scale values.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostSystemEnv003, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);
    ASSERT_TRUE(
        withEnvNode->SetSystemEnvProperty(ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "systemEnv");
    ASSERT_NE(customNode, nullptr);
    withEnvNode->AddChild(customNode);

    SystemEnvValue queryResult;
    ASSERT_TRUE(envManager->FindSystemEnvValueByKey(customNode, ENV_KEY_DIRECTION, queryResult));
    ASSERT_TRUE(queryResult.GetDirection().has_value());
    EXPECT_EQ(queryResult.GetDirection().value(), TextDirection::LTR);

    auto callbackCount = std::make_shared<int32_t>(0);
    auto receivedValue = std::make_shared<std::optional<SystemEnvValue>>();
    customNode->SetOnSystemEnvUpdateFunc(
        [callbackCount, receivedValue](const std::string& key, const std::optional<SystemEnvValue>& value) {
            ++(*callbackCount);
            EXPECT_EQ(key, ENV_KEY_DIRECTION);
            *receivedValue = value;
        });

    EXPECT_TRUE(envManager->SetSystemEnvValue(
        withEnvNode, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    EXPECT_EQ(*callbackCount, 1);
    ASSERT_TRUE(receivedValue->has_value());
    ASSERT_TRUE((*receivedValue)->GetDirection().has_value());
    EXPECT_EQ((*receivedValue)->GetDirection().value(), TextDirection::RTL);

    EXPECT_TRUE(envManager->SetSystemEnvValue(withEnvNode, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(2.0)));
    EXPECT_TRUE(envManager->FindSystemEnvValueByKey(customNode, ENV_KEY_FONT_SCALE, queryResult));
    ASSERT_TRUE(queryResult.GetDouble().has_value());
    EXPECT_DOUBLE_EQ(queryResult.GetDouble().value(), 2.0);

    EXPECT_TRUE(envManager->RemoveSystemEnvValue(withEnvNode, ENV_KEY_DIRECTION));
    EXPECT_EQ(*callbackCount, 2);
    EXPECT_FALSE(receivedValue->has_value());
    EXPECT_FALSE(envManager->FindSystemEnvValueByKey(customNode, ENV_KEY_DIRECTION, queryResult));
    EXPECT_FALSE(withEnvNode->HasSystemEnvProperty(ENV_KEY_DIRECTION));
    customNode->SetOnSystemEnvUpdateFunc(
        std::function<void(const std::string&, const std::optional<SystemEnvValue>&)>());
}

/**
 * @tc.name: EnvironmentManagerHostSystemEnvScope004
 * @tc.desc: Inner WithEnv scope defines its own system value and blocks outer update notify.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostSystemEnvScope004, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto outerWithEnv = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(outerWithEnv, nullptr);
    ASSERT_TRUE(
        outerWithEnv->SetSystemEnvProperty(ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));

    auto innerWithEnv = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(innerWithEnv, nullptr);
    ASSERT_TRUE(
        innerWithEnv->SetSystemEnvProperty(ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    outerWithEnv->AddChild(innerWithEnv);

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "systemEnv");
    ASSERT_NE(customNode, nullptr);
    innerWithEnv->AddChild(customNode);

    SystemEnvValue queryResult;
    ASSERT_TRUE(envManager->FindSystemEnvValueByKey(customNode, ENV_KEY_DIRECTION, queryResult));
    ASSERT_TRUE(queryResult.GetDirection().has_value());
    EXPECT_EQ(queryResult.GetDirection().value(), TextDirection::RTL);

    auto callbackCount = std::make_shared<int32_t>(0);
    customNode->SetOnSystemEnvUpdateFunc(
        [callbackCount](const std::string&, const std::optional<SystemEnvValue>&) {
            ++(*callbackCount);
        });

    EXPECT_TRUE(envManager->SetSystemEnvValue(
        outerWithEnv, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::AUTO)));
    EXPECT_EQ(*callbackCount, 0);
    customNode->SetOnSystemEnvUpdateFunc(
        std::function<void(const std::string&, const std::optional<SystemEnvValue>&)>());
}

/**
 * @tc.name: EnvironmentManagerHostDispatcher001
 * @tc.desc: RegisterSystemEnvHandler stores notify mode and dispatches through the registered callback.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostDispatcher001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    EXPECT_EQ(envManager->GetSystemEnvImplicitNotifyMode(ENV_KEY_DIRECTION), SystemEnvImplicitNotifyMode::FULL);
    EXPECT_EQ(envManager->GetSystemEnvImplicitNotifyMode(SYSTEM_ENV_DISPATCHER_UNREGISTERED_KEY),
        SystemEnvImplicitNotifyMode::NONE);

    g_systemEnvDispatchCount = 0;
    g_lastSystemEnvDispatchKey.clear();
    envManager->RegisterSystemEnvHandler(
        { SYSTEM_ENV_DISPATCHER_FULL_KEY, SystemEnvImplicitNotifyMode::FULL, &TestSystemEnvDispatchCallback });
    EXPECT_EQ(envManager->GetSystemEnvImplicitNotifyMode(SYSTEM_ENV_DISPATCHER_FULL_KEY),
        SystemEnvImplicitNotifyMode::FULL);

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "dispatcher");
    ASSERT_NE(customNode, nullptr);
    SystemEnvDispatchContext dispatchContext { *envManager, customNode, nullptr, SYSTEM_ENV_DISPATCHER_FULL_KEY };
    envManager->DispatchImplicitSystemEnvChanged(dispatchContext);
    EXPECT_EQ(g_systemEnvDispatchCount, 1);
    EXPECT_EQ(g_lastSystemEnvDispatchKey, SYSTEM_ENV_DISPATCHER_FULL_KEY);
}

/**
 * @tc.name: EnvironmentManagerHostDispatcher002
 * @tc.desc: RegisterSystemEnvHandler ignores empty keys and skips dispatch when callback is null.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostDispatcher002, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    g_systemEnvDispatchCount = 0;
    g_lastSystemEnvDispatchKey.clear();

    envManager->RegisterSystemEnvHandler({ "", SystemEnvImplicitNotifyMode::FULL, &TestSystemEnvDispatchCallback });
    EXPECT_EQ(envManager->GetSystemEnvImplicitNotifyMode(""), SystemEnvImplicitNotifyMode::NONE);

    envManager->RegisterSystemEnvHandler(
        { SYSTEM_ENV_DISPATCHER_NO_CALLBACK_KEY, SystemEnvImplicitNotifyMode::FULL, nullptr });
    EXPECT_EQ(envManager->GetSystemEnvImplicitNotifyMode(SYSTEM_ENV_DISPATCHER_NO_CALLBACK_KEY),
        SystemEnvImplicitNotifyMode::FULL);

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "dispatcher");
    ASSERT_NE(customNode, nullptr);
    SystemEnvDispatchContext noCallbackContext {
        *envManager, customNode, nullptr, SYSTEM_ENV_DISPATCHER_NO_CALLBACK_KEY
    };
    envManager->DispatchImplicitSystemEnvChanged(noCallbackContext);
    EXPECT_EQ(g_systemEnvDispatchCount, 0);
    EXPECT_TRUE(g_lastSystemEnvDispatchKey.empty());
}

/**
 * @tc.name: EnvironmentManagerHostImplicitNotify001
 * @tc.desc: SetSystemEnvValue triggers implicit FULL dispatch and PRECISE mode skips dispatch.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostImplicitNotify001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    g_systemEnvDispatchCount = 0;
    g_lastSystemEnvDispatchKey.clear();
    envManager->RegisterSystemEnvHandler(
        { ENV_KEY_FONT_SCALE, SystemEnvImplicitNotifyMode::FULL, &TestSystemEnvDispatchCallback });

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);
    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "systemEnv");
    ASSERT_NE(customNode, nullptr);
    withEnvNode->AddChild(customNode);

    EXPECT_TRUE(envManager->SetSystemEnvValue(withEnvNode, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(1.0)));
    EXPECT_EQ(g_systemEnvDispatchCount, 1);
    EXPECT_EQ(g_lastSystemEnvDispatchKey, ENV_KEY_FONT_SCALE);

    g_systemEnvDispatchCount = 0;
    envManager->RegisterSystemEnvHandler(
        { ENV_KEY_FONT_SCALE, SystemEnvImplicitNotifyMode::PRECISE, &TestSystemEnvDispatchCallback });
    EXPECT_TRUE(envManager->SetSystemEnvValue(withEnvNode, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(2.0)));
    EXPECT_EQ(g_systemEnvDispatchCount, 0);

    g_systemEnvDispatchCount = 0;
    envManager->RegisterSystemEnvHandler(
        { ENV_KEY_FONT_SCALE, SystemEnvImplicitNotifyMode::FULL, &TestSystemEnvDispatchCallback });
    EXPECT_TRUE(envManager->RemoveSystemEnvValue(withEnvNode, ENV_KEY_FONT_SCALE));
    EXPECT_EQ(g_systemEnvDispatchCount, 1);
}

/**
 * @tc.name: EnvironmentManagerHostResolveAndUnregister001
 * @tc.desc: ResolveSystemEnvValueForImplicitReader resolves scope values; UnregisterExplicitReader removes reader.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostResolveAndUnregister001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);
    ASSERT_TRUE(
        withEnvNode->SetSystemEnvProperty(ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "systemEnv");
    ASSERT_NE(customNode, nullptr);
    withEnvNode->AddChild(customNode);

    SystemEnvValue outValue;
    ASSERT_TRUE(envManager->ResolveSystemEnvValueForImplicitReader(customNode, ENV_KEY_DIRECTION, outValue));
    ASSERT_TRUE(outValue.GetDirection().has_value());
    EXPECT_EQ(outValue.GetDirection().value(), TextDirection::LTR);

    SystemEnvValue missingValue;
    EXPECT_FALSE(envManager->ResolveSystemEnvValueForImplicitReader(customNode, ENV_KEY_FONT_SCALE, missingValue));

    envManager->UnregisterExplicitReader(AceType::RawPtr(customNode));

    SystemEnvValue systemResult;
    EXPECT_FALSE(envManager->FindSystemEnvValueByKey(nullptr, ENV_KEY_DIRECTION, systemResult));
    EXPECT_FALSE(envManager->SetSystemEnvValue(nullptr, ENV_KEY_DIRECTION, SystemEnvValue::FromDouble(1.0)));
    EXPECT_FALSE(envManager->RemoveSystemEnvValue(nullptr, ENV_KEY_DIRECTION));
    EXPECT_FALSE(envManager->SetCustomEnvValue(nullptr, CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE)));
    EXPECT_FALSE(envManager->RemoveCustomEnvValue(nullptr, CUSTOM_ENV_TEST_KEY));
}

/**
 * @tc.name: EnvironmentManagerHostValueChangedCallback001
 * @tc.desc: RegisterValueChangedCallback fires system env legacy callback during implicit dispatch.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostValueChangedCallback001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "customEnv");
    ASSERT_NE(customNode, nullptr);
    withEnvNode->AddChild(customNode);

    g_valueChangedCount = 0;
    g_lastValueChangedKey.clear();
    EnvironmentManager::RegisterValueChangedCallback(
        EnvironmentPropertyKind::SYSTEM, ENV_KEY_FONT_SCALE, &TestValueChangedCallback);

    EXPECT_TRUE(envManager->SetSystemEnvValue(withEnvNode, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(2.0)));
    EXPECT_EQ(g_valueChangedCount, 1);
    EXPECT_EQ(g_lastValueChangedKey, ENV_KEY_FONT_SCALE);

    EnvironmentManager::RegisterValueChangedCallback(EnvironmentPropertyKind::SYSTEM, ENV_KEY_FONT_SCALE, nullptr);
}

/**
 * @tc.name: EnvironmentManagerHostDirectionDispatch001
 * @tc.desc: SetSystemEnvValue on direction key dispatches to FrameNode and CustomNode children.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostDirectionDispatch001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);

    auto frameNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(frameNode, nullptr);
    withEnvNode->AddChild(frameNode);

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "systemEnv");
    ASSERT_NE(customNode, nullptr);
    withEnvNode->AddChild(customNode);

    auto withEnvNodeInner = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNodeInner, nullptr);
    withEnvNode->AddChild(withEnvNodeInner);

    EXPECT_TRUE(envManager->SetSystemEnvValue(
        withEnvNode, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    EXPECT_TRUE(envManager->SetSystemEnvValue(
        withEnvNode, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(2.0)));
}

/**
 * @tc.name: EnvironmentManagerHostReaderReparent001
 * @tc.desc: Detach clears reader bindings without notifying the view. Reattach resolves the new scope.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostReaderReparent001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto ownerA = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    auto ownerB = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(ownerA, nullptr);
    ASSERT_NE(ownerB, nullptr);
    ASSERT_TRUE(ownerA->SetSystemEnvProperty(ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));
    ASSERT_TRUE(ownerB->SetSystemEnvProperty(ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    ownerA->SetCustomEnvProperty(CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE));
    ownerB->SetCustomEnvProperty(CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE_UPDATED));

    auto reader = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "withEnv");
    ASSERT_NE(reader, nullptr);
    auto attachCount = std::make_shared<int32_t>(0);
    auto detachCount = std::make_shared<int32_t>(0);
    WeakPtr<CustomNode> weakReader = reader;
    reader->SetOnEnvTreeStateChangeFunc([weakReader, attachCount, detachCount](bool isAttached) {
        auto reader = weakReader.Upgrade();
        ASSERT_NE(reader, nullptr);
        if (!isAttached) {
            ++(*detachCount);
            return;
        }
        ++(*attachCount);
    });

    ownerA->AddChild(reader);
    ownerA->AttachToMainTree(true, AceType::RawPtr(context));
    ownerB->AttachToMainTree(true, AceType::RawPtr(context));
    ASSERT_EQ(*attachCount, 1);
    ExpectReaderValues(envManager, reader, TextDirection::LTR, CUSTOM_ENV_TEST_VALUE);

    ownerA->RemoveChild(reader, true);
    EXPECT_EQ(*detachCount, 0);
    ExpectReaderUnregistered(envManager, reader, ownerA);

    ownerB->AddChild(reader);
    ASSERT_EQ(*attachCount, 2);
    ExpectReaderValues(envManager, reader, TextDirection::RTL, CUSTOM_ENV_TEST_VALUE_UPDATED);

    ownerB->RemoveChild(reader, true);
    EXPECT_EQ(*detachCount, 0);
    ExpectReaderUnregistered(envManager, reader, ownerB);
    reader->SetOnEnvTreeStateChangeFunc(std::function<void(bool)>());
}

/**
 * @tc.name: EnvironmentManagerHostGuardArms001
 * @tc.desc: Guard paths: invalid system key, missing key removals and find misses.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostGuardArms001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);

    // non whitelisted system key is rejected by SetSystemEnvProperty
    EXPECT_FALSE(envManager->SetSystemEnvValue(
        withEnvNode, "arkui.host.invalid.key", SystemEnvValue::FromDouble(1.0)));

    // remove on scope without the property returns true early
    EXPECT_TRUE(envManager->RemoveSystemEnvValue(withEnvNode, ENV_KEY_DIRECTION));
    EXPECT_TRUE(envManager->RemoveCustomEnvValue(withEnvNode, CUSTOM_ENV_TEST_KEY));

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "guardEnv");
    ASSERT_NE(customNode, nullptr);
    withEnvNode->AddChild(customNode);

    // find misses without any property in the scope chain
    SystemEnvValue systemResult;
    EXPECT_FALSE(envManager->FindSystemEnvValueByKey(customNode, ENV_KEY_FONT_SCALE, systemResult));
    std::any customResult;
    EXPECT_FALSE(envManager->FindCustomEnvValueByKey(customNode, CUSTOM_ENV_TEST_KEY, customResult));

    // unregistered reader unregister is a no-op
    envManager->UnregisterExplicitReader(AceType::RawPtr(customNode));
}

/**
 * @tc.name: EnvironmentManagerHostNoneModeHandler001
 * @tc.desc: NONE implicit notify mode stops implicit dispatch for direction key.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostNoneModeHandler001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);

    g_valueChangedCount = 0;
    envManager->RegisterSystemEnvHandler({ ENV_KEY_DIRECTION, SystemEnvImplicitNotifyMode::NONE, nullptr });
    EXPECT_TRUE(envManager->SetSystemEnvValue(
        withEnvNode, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    // NONE mode with no legacy callback: implicit dispatch returns without firing
    EXPECT_EQ(g_valueChangedCount, 0);

    // restore ctor default so later suites keep FULL semantics
    envManager->RegisterSystemEnvHandler({ ENV_KEY_DIRECTION, SystemEnvImplicitNotifyMode::FULL, nullptr });
}

/**
 * @tc.name: EnvironmentManagerHostAddRebindDispatch001
 * @tc.desc: Adding a system env value rebinds registered readers and fires their update.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostAddRebindDispatch001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);

    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "addRebind");
    ASSERT_NE(customNode, nullptr);
    withEnvNode->AddChild(customNode);

    auto updateCount = std::make_shared<int32_t>(0);
    customNode->SetOnSystemEnvUpdateFunc(
        [updateCount](const std::string& key, const std::optional<SystemEnvValue>& value) {
            ++(*updateCount);
        });

    // reader registers while the key is absent: no owner scope yet
    SystemEnvValue systemResult;
    EXPECT_FALSE(envManager->FindSystemEnvValueByKey(customNode, ENV_KEY_FONT_SCALE, systemResult));
    // second find on same node+key: record exists and owner unchanged
    EXPECT_FALSE(envManager->FindSystemEnvValueByKey(customNode, ENV_KEY_FONT_SCALE, systemResult));

    // adding the value triggers rebind-under-scope and explicit dispatch
    EXPECT_TRUE(envManager->SetSystemEnvValue(withEnvNode, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(1.5)));
    EXPECT_EQ(*updateCount, 1);

    // removing the value notifies the still-owned reader
    EXPECT_TRUE(envManager->RemoveSystemEnvValue(withEnvNode, ENV_KEY_FONT_SCALE));
    EXPECT_EQ(*updateCount, 2);

    customNode->SetOnSystemEnvUpdateFunc(std::function<void(const std::string&, const std::optional<SystemEnvValue>&)>());
}

/**
 * @tc.name: EnvironmentManagerHostExpiredReaders001
 * @tc.desc: Repeated reads with no value changes drop expired entries but keep live detached readers.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostExpiredReaders001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto manager = AceType::MakeRefPtr<EnvironmentManager>();
    auto owner = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(owner, nullptr);
    ASSERT_TRUE(owner->SetSystemEnvProperty(ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));
    owner->SetCustomEnvProperty(CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE));
    owner->AttachToMainTree(true, AceType::RawPtr(context));
    auto live = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "live");
    ASSERT_NE(live, nullptr);
    owner->AddChild(live);
    ExpectReaderValues(manager, live, TextDirection::LTR, CUSTOM_ENV_TEST_VALUE);
    owner->RemoveChild(live, true);

    for (size_t i = 0; i < REGISTRY_CHURN_COUNT; ++i) {
        auto reader = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "temporary");
        ASSERT_NE(reader, nullptr);
        owner->AddChild(reader);
        ExpectReaderValues(manager, reader, TextDirection::LTR, CUSTOM_ENV_TEST_VALUE);
        owner->RemoveChild(reader, true);
    }

    auto checkRegistry = [&owner, &live](const auto& readers, const auto& scopes, const std::string& key) {
        EXPECT_LT(readers.size(), REGISTRY_CHURN_COUNT);
        EXPECT_EQ(readers.count(live->GetId()), 1U);
        auto scope = scopes.find(owner->GetId());
        ASSERT_NE(scope, scopes.end());
        auto ids = scope->second.readerIdsByKey.find(key);
        ASSERT_NE(ids, scope->second.readerIdsByKey.end());
        EXPECT_EQ(ids->second.size(), readers.size());
        EXPECT_EQ(ids->second.count(live->GetId()), 1U);
    };
    checkRegistry(manager->systemExplicitReaders_, manager->systemExplicitScopes_, ENV_KEY_DIRECTION);
    checkRegistry(manager->customExplicitReaders_, manager->customExplicitScopes_, CUSTOM_ENV_TEST_KEY);
}

/**
 * @tc.name: EnvironmentManagerHostExpiredScopes001
 * @tc.desc: Reusing the same reader with short-lived owners also bounds the reverse index.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostExpiredScopes001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<EnvironmentManager>();
    auto reader = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "reader");
    ASSERT_NE(reader, nullptr);
    for (size_t i = 0; i < REGISTRY_CHURN_COUNT; ++i) {
        auto owner = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
        ASSERT_NE(owner, nullptr);
        ASSERT_TRUE(owner->SetSystemEnvProperty(ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));
        owner->SetCustomEnvProperty(CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE));
        owner->AddChild(reader);
        ExpectReaderValues(manager, reader, TextDirection::LTR, CUSTOM_ENV_TEST_VALUE);
        owner->RemoveChild(reader, true);
    }
    EXPECT_EQ(manager->systemExplicitReaders_.size(), 1U);
    EXPECT_EQ(manager->customExplicitReaders_.size(), 1U);
    EXPECT_LT(manager->systemExplicitScopes_.size(), REGISTRY_CHURN_COUNT);
    EXPECT_LT(manager->customExplicitScopes_.size(), REGISTRY_CHURN_COUNT);
}

/**
 * @tc.name: EnvironmentManagerHostStaleReaderCleanup001
 * @tc.desc: Dead readers are pruned from registries; same id weak mismatch unregister is a no-op.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostStaleReaderCleanup001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);

    const int32_t sharedId = ElementRegister::GetInstance()->MakeUniqueId();
    {
        // unmounted reader: only the local ref keeps it alive
        auto reader = CustomNode::CreateCustomNode(sharedId, "staleReader");
        ASSERT_NE(reader, nullptr);
        SystemEnvValue systemResult;
        EXPECT_FALSE(envManager->FindSystemEnvValueByKey(reader, ENV_KEY_FONT_SCALE, systemResult));
    }
    // a fresh node reusing the id makes the registry record weak-mismatched
    auto successor = CustomNode::CreateCustomNode(sharedId, "successorReader");
    ASSERT_NE(successor, nullptr);
    SystemEnvValue systemResult;
    EXPECT_FALSE(envManager->FindSystemEnvValueByKey(successor, ENV_KEY_FONT_SCALE, systemResult));

    // dispatch over the scope prunes the stale record path via owner mismatch
    EXPECT_TRUE(envManager->SetSystemEnvValue(withEnvNode, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(2.0)));
    envManager->UnregisterExplicitReader(AceType::RawPtr(successor));
}

/**
 * @tc.name: EnvironmentManagerHostExplicitRebindFlow001
 * @tc.desc: Explicit readers follow owner scope moves on remove/update and are unregistered from both registries.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostExplicitRebindFlow001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto ownerA = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    auto ownerB = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(ownerA, nullptr);
    ASSERT_NE(ownerB, nullptr);
    ASSERT_TRUE(ownerA->SetSystemEnvProperty(ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(1.0)));
    ASSERT_TRUE(ownerB->SetSystemEnvProperty(ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(2.0)));
    ownerB->SetCustomEnvProperty(CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE));

    auto reader = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "rebindReader");
    auto customReader = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "customRebind");
    ASSERT_NE(reader, nullptr);
    ASSERT_NE(customReader, nullptr);
    ownerA->AddChild(reader);
    ownerB->AddChild(customReader);

    auto sysCount = std::make_shared<int32_t>(0);
    reader->SetOnSystemEnvUpdateFunc(
        [sysCount](const std::string& key, const std::optional<SystemEnvValue>& value) { ++(*sysCount); });
    auto customCount = std::make_shared<int32_t>(0);
    customReader->SetOnCustomEnvUpdateFunc(
        [customCount](const std::string& key, const std::optional<std::any>& value) { ++(*customCount); });

    // register while each owner scope already owns the key
    envManager->RegisterExplicitSystemEnvReader(reader, ENV_KEY_FONT_SCALE);
    envManager->RegisterExplicitCustomEnvReader(customReader, CUSTOM_ENV_TEST_KEY);

    // update on the owning scope dispatches to the owned reader
    EXPECT_TRUE(envManager->SetSystemEnvValue(ownerA, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(1.5)));
    EXPECT_EQ(*sysCount, 1);

    // move the reader to ownerB without re-registering: removal on A rebinds it to B
    ownerA->RemoveChild(reader, true);
    ownerB->AddChild(reader);
    EXPECT_TRUE(envManager->RemoveSystemEnvValue(ownerA, ENV_KEY_FONT_SCALE));
    EXPECT_EQ(*sysCount, 2);

    // update on the new owner dispatches normally
    EXPECT_TRUE(envManager->SetSystemEnvValue(ownerB, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(2.5)));
    EXPECT_EQ(*sysCount, 3);

    // custom remove dispatches without a value payload
    EXPECT_TRUE(envManager->RemoveCustomEnvValue(ownerB, CUSTOM_ENV_TEST_KEY));
    EXPECT_EQ(*customCount, 1);

    // unregister both readers: explicit dispatch stops afterwards
    envManager->UnregisterExplicitReader(AceType::RawPtr(reader));
    envManager->UnregisterExplicitReader(AceType::RawPtr(customReader));
    EXPECT_TRUE(envManager->SetSystemEnvValue(ownerB, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(3.0)));
    EXPECT_EQ(*sysCount, 3);
}

/**
 * @tc.name: EnvironmentManagerHostImplicitTree004
 * @tc.desc: Full implicit dispatch walks a mixed subtree: frame children mark env dirty,
 *           custom node children mark update needed, and the dfs visits grandchildren.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostImplicitTree004, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto owner = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(owner, nullptr);
    ASSERT_TRUE(owner->SetSystemEnvProperty(ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));

    auto frameChild = FrameNode::CreateFrameNode("implicitFrame", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(frameChild, nullptr);
    auto frameGrandChild = FrameNode::CreateFrameNode("implicitGrand", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(frameGrandChild, nullptr);
    frameChild->AddChild(frameGrandChild);
    owner->AddChild(frameChild);

    auto customChild = CustomNode::CreateCustomNode(
        ElementRegister::GetInstance()->MakeUniqueId(), "implicitCustom");
    ASSERT_NE(customChild, nullptr);
    owner->AddChild(customChild);

    // first set dispatches ADD through the full implicit subtree walk
    frameChild->GetLayoutProperty()->envReaderCache_.Reset();
    frameGrandChild->GetLayoutProperty()->envReaderCache_.Reset();
    EXPECT_TRUE(envManager->SetSystemEnvValue(owner, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    // frame child marks the env dirty on its layout property
    EXPECT_TRUE(frameChild->GetLayoutProperty()->envReaderCache_.direction.second);
    // update dispatch keeps visiting every node of the subtree
    frameChild->GetLayoutProperty()->envReaderCache_.Reset();
    frameGrandChild->GetLayoutProperty()->envReaderCache_.Reset();
    EXPECT_TRUE(envManager->SetSystemEnvValue(owner, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::INHERIT)));
    EXPECT_TRUE(frameChild->GetLayoutProperty()->envReaderCache_.direction.second);
    EXPECT_TRUE(frameGrandChild->GetLayoutProperty()->envReaderCache_.direction.second);

    // font scale dispatch marks the layout property dirty on the same subtree
    frameChild->GetLayoutProperty()->envReaderCache_.Reset();
    ASSERT_TRUE(owner->SetSystemEnvProperty(ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(1.0)));
    EXPECT_TRUE(envManager->SetSystemEnvValue(owner, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(2.0)));
    EXPECT_TRUE(frameChild->GetLayoutProperty()->envReaderCache_.fontScale.second);

    // unknown system keys are rejected by the whitelist and never dispatch
    EXPECT_FALSE(owner->SetSystemEnvProperty(ENV_KEY_UNKNOWN_TEST, SystemEnvValue::FromDouble(1.0)));
    EXPECT_FALSE(envManager->SetSystemEnvValue(owner, ENV_KEY_UNKNOWN_TEST, SystemEnvValue::FromDouble(2.0)));

    // inner scope without the key does not cut the dfs walk
    auto innerPlain = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(innerPlain, nullptr);
    innerPlain->SetCustomEnvProperty(CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE));
    auto deepFrame = FrameNode::CreateFrameNode("deepFrame", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(deepFrame, nullptr);
    innerPlain->AddChild(deepFrame);
    owner->AddChild(innerPlain);
    deepFrame->GetLayoutProperty()->envReaderCache_.Reset();
    EXPECT_TRUE(envManager->SetSystemEnvValue(owner, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));
    EXPECT_TRUE(deepFrame->GetLayoutProperty()->envReaderCache_.direction.second);
}

/**
 * @tc.name: EnvironmentManagerHostExplicitRebindVariants005
 * @tc.desc: Explicit rebind rejects unregistered readers and foreign keys, and rebinds a
 *           registered cross-scope reader to dispatch system and custom values.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostExplicitRebindVariants005, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto ownerA = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    auto ownerB = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(ownerA, nullptr);
    ASSERT_NE(ownerB, nullptr);

    // an unregistered reader under the scope: rebind finds no registry entry
    auto stranger = CustomNode::CreateCustomNode(
        ElementRegister::GetInstance()->MakeUniqueId(), "stranger");
    ASSERT_NE(stranger, nullptr);
    ownerA->AddChild(stranger);
    auto sysCount = std::make_shared<int32_t>(0);
    stranger->SetOnSystemEnvUpdateFunc(
        [sysCount](const std::string& key, const std::optional<SystemEnvValue>& value) { ++(*sysCount); });

    // first value add on ownerB rebinds no one: stranger is not registered
    ASSERT_TRUE(ownerB->SetSystemEnvProperty(ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(1.0)));
    EXPECT_TRUE(envManager->SetSystemEnvValue(ownerB, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(1.5)));
    EXPECT_EQ(*sysCount, 0);

    // registered reader under a scope which never owned font scale: rebind rejects
    auto reader = CustomNode::CreateCustomNode(
        ElementRegister::GetInstance()->MakeUniqueId(), "foreignKeyReader");
    ASSERT_NE(reader, nullptr);
    ownerA->AddChild(reader);
    reader->SetOnSystemEnvUpdateFunc(
        [sysCount](const std::string& key, const std::optional<SystemEnvValue>& value) { ++(*sysCount); });
    envManager->RegisterExplicitSystemEnvReader(reader, ENV_KEY_FONT_SCALE);
    // value add on ownerA for a foreign key: rebind finds no owning scope, no dispatch
    EXPECT_TRUE(envManager->SetSystemEnvValue(ownerA, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    EXPECT_EQ(*sysCount, 0);

    // move the registered reader to the owning scope and add the value: rebind dispatches
    ownerA->RemoveChild(reader, true);
    ownerB->AddChild(reader);
    // remove the existing value first so the next set is an ADD and triggers the rebind walk
    EXPECT_TRUE(envManager->RemoveSystemEnvValue(ownerB, ENV_KEY_FONT_SCALE));
    EXPECT_TRUE(envManager->SetSystemEnvValue(ownerB, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(2.0)));
    EXPECT_EQ(*sysCount, 1);

    // custom kind rebind dispatch on the custom registry
    auto customReader = CustomNode::CreateCustomNode(
        ElementRegister::GetInstance()->MakeUniqueId(), "customRebind2");
    ASSERT_NE(customReader, nullptr);
    ownerA->AddChild(customReader);
    auto customCount = std::make_shared<int32_t>(0);
    customReader->SetOnCustomEnvUpdateFunc(
        [customCount](const std::string& key, const std::optional<std::any>& value) { ++(*customCount); });
    envManager->RegisterExplicitCustomEnvReader(customReader, CUSTOM_ENV_TEST_KEY);
    ownerA->RemoveChild(customReader, true);
    ownerB->AddChild(customReader);
    EXPECT_TRUE(envManager->SetCustomEnvValue(ownerB, CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE_UPDATED)));
    EXPECT_EQ(*customCount, 1);

    // unregister both readers
    envManager->UnregisterExplicitReader(AceType::RawPtr(reader));
    envManager->UnregisterExplicitReader(AceType::RawPtr(customReader));
    envManager->UnregisterExplicitReader(AceType::RawPtr(stranger));
}

/**
 * @tc.name: EnvironmentManagerHostInnerScopeCover001
 * @tc.desc: ADD notifies stop at inner WithEnvNode scopes that own the key; system implicit DFS shares the rule.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostInnerScopeCover001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto outer = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    auto inner = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(outer, nullptr);
    ASSERT_NE(inner, nullptr);
    outer->AddChild(inner);

    auto reader = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "innerCoverReader");
    ASSERT_NE(reader, nullptr);
    inner->AddChild(reader);

    auto frameChild = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(frameChild, nullptr);
    outer->AddChild(frameChild);

    // ADD on outer with a key not owned by inner: the walk goes through inner down to the
    // unregistered reader node (not-registered arm), then dispatches implicitly to the frame child
    EXPECT_TRUE(envManager->SetCustomEnvValue(outer, CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE)));

    // ADD on outer with a key owned by inner: the walk stops at the inner scope
    const std::string innerOnlyKey = "arkui.host.custom.inner";
    inner->SetCustomEnvProperty(innerOnlyKey, std::any(CUSTOM_ENV_TEST_VALUE_INNER));
    EXPECT_TRUE(envManager->SetCustomEnvValue(outer, innerOnlyKey, std::any(CUSTOM_ENV_TEST_VALUE_UPDATED)));

    // system implicit walk: inner covers direction so nothing below it is visited
    ASSERT_TRUE(inner->SetSystemEnvProperty(ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    EXPECT_TRUE(envManager->SetSystemEnvValue(outer, ENV_KEY_FONT_SCALE, SystemEnvValue::FromDouble(2.0)));
    EXPECT_TRUE(envManager->SetSystemEnvValue(outer, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));
}

/**
 * @tc.name: EnvironmentManagerHostPreciseAndGuardArms001
 * @tc.desc: Invalid kind/null callback registrations, FULL handler without dispatcher, PRECISE mode short-circuit.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostPreciseAndGuardArms001, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    // invalid kind and null callback registrations are dropped
    EnvironmentManager::RegisterValueChangedCallback(
        static_cast<EnvironmentPropertyKind>(42), CUSTOM_ENV_TEST_KEY, &TestValueChangedCallback);
    EnvironmentManager::RegisterValueChangedCallback(EnvironmentPropertyKind::SYSTEM, CUSTOM_ENV_TEST_KEY, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);
    auto frameChild = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(frameChild, nullptr);
    withEnvNode->AddChild(frameChild);

    // FULL mode with a null implicit dispatcher: value-changed callbacks still fire
    envManager->RegisterSystemEnvHandler({ ENV_KEY_DIRECTION, SystemEnvImplicitNotifyMode::FULL, nullptr });
    g_valueChangedCount = 0;
    EnvironmentManager::RegisterValueChangedCallback(
        EnvironmentPropertyKind::SYSTEM, ENV_KEY_DIRECTION, &TestValueChangedCallback);
    EXPECT_TRUE(envManager->SetSystemEnvValue(
        withEnvNode, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    EXPECT_EQ(g_valueChangedCount, 1);
    EnvironmentManager::RegisterValueChangedCallback(EnvironmentPropertyKind::SYSTEM, ENV_KEY_DIRECTION, nullptr);

    // PRECISE mode stops implicit notify entirely
    envManager->RegisterSystemEnvHandler({ ENV_KEY_DIRECTION, SystemEnvImplicitNotifyMode::PRECISE, nullptr });
    g_valueChangedCount = 0;
    EXPECT_TRUE(envManager->SetSystemEnvValue(
        withEnvNode, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));
    EXPECT_EQ(g_valueChangedCount, 0);

    // restore FULL semantics for later suites
    envManager->RegisterSystemEnvHandler({ ENV_KEY_DIRECTION, SystemEnvImplicitNotifyMode::FULL, nullptr });
}
/**
 * @tc.name: EnvironmentManagerHostEdgeRegistrationAndResolve021
 * @tc.desc: Invalid kinds, null callbacks, empty handler keys and handlers without
 *           dispatchers are rejected, custom values without callbacks notify nothing
 *           and plain node scopes resolve no values.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostEdgeRegistrationAndResolve021, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    // invalid kind and null callback are rejected during registration
    EnvironmentManager::RegisterValueChangedCallback(static_cast<EnvironmentPropertyKind>(7),
        "edgeKey", [](const RefPtr<UINode>&, EnvironmentPropertyKind, const std::string&) {});
    EnvironmentManager::RegisterValueChangedCallback(
        EnvironmentPropertyKind::SYSTEM, "edgeKey", nullptr);

    // empty handler key is rejected and a handler without dispatch returns early
    envManager->RegisterSystemEnvHandler(SystemEnvHandler { .key = std::string_view() });
    envManager->RegisterSystemEnvHandler(SystemEnvHandler {
        .key = "edgeHandlerKey",
        .implicitNotifyMode = SystemEnvImplicitNotifyMode::FULL,
        .dispatchImplicit = nullptr });
    EXPECT_EQ(envManager->GetSystemEnvImplicitNotifyMode("edgeHandlerKey"),
        SystemEnvImplicitNotifyMode::FULL);
    EXPECT_EQ(envManager->GetSystemEnvImplicitNotifyMode("unregisteredHandlerKey"),
        SystemEnvImplicitNotifyMode::NONE);
    SystemEnvDispatchContext dispatchContext { *envManager, nullptr, nullptr, "edgeHandlerKey" };
    envManager->DispatchImplicitSystemEnvChanged(dispatchContext);

    // custom value on a key without a registered callback notifies nothing
    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(
        ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);
    EXPECT_TRUE(envManager->SetCustomEnvValue(withEnvNode, "unregisteredKey", std::string("value")));

    // plain nodes are not env scopes: removal and resolution fail
    auto plainNode = FrameNode::CreateFrameNode(
        "plain", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(plainNode, nullptr);
    EXPECT_FALSE(envManager->RemoveSystemEnvValue(plainNode, ENV_KEY_DIRECTION));
    EXPECT_FALSE(envManager->RemoveCustomEnvValue(plainNode, "anyKey"));
    SystemEnvValue systemOut;
    EXPECT_FALSE(envManager->FindSystemEnvValueByKey(plainNode, ENV_KEY_DIRECTION, systemOut));
    std::any customOut;
    EXPECT_FALSE(envManager->FindCustomEnvValueByKey(plainNode, "anyKey", customOut));
    EXPECT_FALSE(envManager->ResolveSystemEnvValueForImplicitReader(plainNode, ENV_KEY_DIRECTION, systemOut));
}

/**
 * @tc.name: EnvironmentManagerHostEdgeNotify022
 * @tc.desc: Dispatching with an unregistered key hits the null handler arm and a nested
 *           inner scope that owns the key prunes the subtree notification walk.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostEdgeNotify022, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    // dispatch with a completely unregistered key: the handler lookup stays empty
    SystemEnvDispatchContext unknownContext { *envManager, nullptr, nullptr, "noSuchHandlerKey" };
    envManager->DispatchImplicitSystemEnvChanged(unknownContext);

    // an outer scope value notifies the subtree but a nested inner scope that also owns
    // the key prunes the walk before visiting the inner children
    auto outerScope = WithEnvNode::GetOrCreateWithEnvNode(
        ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(outerScope, nullptr);
    auto innerScope = WithEnvNode::GetOrCreateWithEnvNode(
        ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(innerScope, nullptr);
    outerScope->AddChild(innerScope);
    ASSERT_TRUE(envManager->SetCustomEnvValue(outerScope, "prunedKey", std::string("outer")));
    ASSERT_TRUE(envManager->SetCustomEnvValue(innerScope, "prunedKey", std::string("inner")));
    std::any resolved;
    ASSERT_TRUE(envManager->FindCustomEnvValueByKey(innerScope, "prunedKey", resolved));

    // remove the inner value and re-resolve to fall back to the outer scope
    ASSERT_TRUE(envManager->RemoveCustomEnvValue(innerScope, "prunedKey"));
    ASSERT_TRUE(envManager->FindCustomEnvValueByKey(innerScope, "prunedKey", resolved));
    auto text = std::any_cast<std::string>(&resolved);
    ASSERT_NE(text, nullptr);
    EXPECT_EQ(*text, "outer");
}

/**
 * @tc.name: EnvironmentManagerHostSystemExplicitDispatch023
 * @tc.desc: A system update function on an attached custom node registers a system
 *           explicit reader and value changes dispatch through the system arm.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostSystemExplicitDispatch023, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto withEnvNode = WithEnvNode::GetOrCreateWithEnvNode(
        ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnvNode, nullptr);
    ASSERT_TRUE(withEnvNode->SetSystemEnvProperty(
        ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));

    auto callbackCount = std::make_shared<int32_t>(0);
    auto customNode = CustomNode::CreateCustomNode(
        ElementRegister::GetInstance()->MakeUniqueId(), "systemExplicit");
    ASSERT_NE(customNode, nullptr);
    withEnvNode->AddChild(customNode);
    SystemEnvValue resolveResult;
    ASSERT_TRUE(envManager->FindSystemEnvValueByKey(customNode, ENV_KEY_DIRECTION, resolveResult));
    customNode->SetOnSystemEnvUpdateFunc(
        [callbackCount](const std::string& key, const std::optional<SystemEnvValue>& value) {
            ++(*callbackCount);
            EXPECT_EQ(key, ENV_KEY_DIRECTION);
        });

    g_valueChangedCount = 0;
    EnvironmentManager::RegisterValueChangedCallback(
        EnvironmentPropertyKind::SYSTEM, ENV_KEY_DIRECTION, &TestValueChangedCallback);
    EXPECT_TRUE(envManager->SetSystemEnvValue(
        withEnvNode, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    EXPECT_EQ(*callbackCount, 1);
    EXPECT_GE(g_valueChangedCount, 1);

    EXPECT_TRUE(envManager->RemoveSystemEnvValue(withEnvNode, ENV_KEY_DIRECTION));
    EnvironmentManager::RegisterValueChangedCallback(
        EnvironmentPropertyKind::SYSTEM, ENV_KEY_DIRECTION, nullptr);
    envManager->UnregisterExplicitReader(AceType::RawPtr(customNode));
}

/**
 * @tc.name: EnvironmentManagerHostKeyIsolation024
 * @tc.desc: A reader registered for one key of a scope receives that key's updates and
 *           removals only; other keys of the same scope do not dispatch to it.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostKeyIsolation024, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto owner = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(owner, nullptr);
    const std::string firstKey = "arkui.host.custom.first";
    const std::string secondKey = "arkui.host.custom.second";
    ASSERT_TRUE(envManager->SetCustomEnvValue(owner, firstKey, std::any(CUSTOM_ENV_TEST_VALUE)));
    ASSERT_TRUE(envManager->SetCustomEnvValue(owner, secondKey, std::any(CUSTOM_ENV_TEST_VALUE_INNER)));

    auto reader = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "isolatedReader");
    ASSERT_NE(reader, nullptr);
    owner->AddChild(reader);
    auto callbackCount = std::make_shared<int32_t>(0);
    auto receivedValue = std::make_shared<std::optional<std::any>>();
    reader->SetOnCustomEnvUpdateFunc(
        [callbackCount, receivedValue](const std::string& key, const std::optional<std::any>& value) {
            ++(*callbackCount);
            *receivedValue = value;
        });

    std::any queryResult;
    ASSERT_TRUE(envManager->FindCustomEnvValueByKey(reader, firstKey, queryResult));
    ExpectAnyString(queryResult, CUSTOM_ENV_TEST_VALUE);

    EXPECT_TRUE(envManager->SetCustomEnvValue(owner, firstKey, std::any(CUSTOM_ENV_TEST_VALUE_UPDATED)));
    EXPECT_EQ(*callbackCount, 1);
    ASSERT_TRUE(receivedValue->has_value());
    ExpectAnyString(receivedValue->value(), CUSTOM_ENV_TEST_VALUE_UPDATED);

    EXPECT_TRUE(envManager->SetCustomEnvValue(owner, secondKey, std::any(CUSTOM_ENV_TEST_VALUE_UPDATED)));
    EXPECT_EQ(*callbackCount, 1);

    EXPECT_TRUE(envManager->RemoveCustomEnvValue(owner, firstKey));
    EXPECT_EQ(*callbackCount, 2);
    EXPECT_FALSE(receivedValue->has_value());

    reader->SetOnCustomEnvUpdateFunc(std::function<void(const std::string&, const std::optional<std::any>&)>());
}

/**
 * @tc.name: EnvironmentManagerHostInnerScopeUncover025
 * @tc.desc: A covering inner scope shields its readers from outer updates; removing the
 *           inner value notifies the reader empty and migrates it back to the outer scope.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostInnerScopeUncover025, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto outer = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    auto inner = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(outer, nullptr);
    ASSERT_NE(inner, nullptr);
    outer->AddChild(inner);
    ASSERT_TRUE(envManager->SetSystemEnvValue(
        outer, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));

    auto reader = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "uncoverReader");
    ASSERT_NE(reader, nullptr);
    inner->AddChild(reader);
    auto callbackCount = std::make_shared<int32_t>(0);
    auto receivedValue = std::make_shared<std::optional<SystemEnvValue>>();
    reader->SetOnSystemEnvUpdateFunc(
        [callbackCount, receivedValue](const std::string& key, const std::optional<SystemEnvValue>& value) {
            ++(*callbackCount);
            *receivedValue = value;
        });

    ASSERT_TRUE(envManager->SetSystemEnvValue(
        inner, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    SystemEnvValue queryResult;
    ASSERT_TRUE(envManager->FindSystemEnvValueByKey(reader, ENV_KEY_DIRECTION, queryResult));
    ASSERT_TRUE(queryResult.GetDirection().has_value());
    EXPECT_EQ(queryResult.GetDirection().value(), TextDirection::RTL);

    EXPECT_TRUE(envManager->SetSystemEnvValue(
        outer, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::LTR)));
    EXPECT_EQ(*callbackCount, 0);

    EXPECT_TRUE(envManager->RemoveSystemEnvValue(inner, ENV_KEY_DIRECTION));
    EXPECT_EQ(*callbackCount, 1);
    EXPECT_FALSE(receivedValue->has_value());

    ASSERT_TRUE(envManager->FindSystemEnvValueByKey(reader, ENV_KEY_DIRECTION, queryResult));
    ASSERT_TRUE(queryResult.GetDirection().has_value());
    EXPECT_EQ(queryResult.GetDirection().value(), TextDirection::LTR);
    EXPECT_TRUE(envManager->SetSystemEnvValue(
        outer, ENV_KEY_DIRECTION, SystemEnvValue::FromDirection(TextDirection::RTL)));
    EXPECT_EQ(*callbackCount, 2);
    ASSERT_TRUE(receivedValue->has_value());

    reader->SetOnSystemEnvUpdateFunc(std::function<void(const std::string&, const std::optional<SystemEnvValue>&)>());
}

/**
 * @tc.name: EnvironmentManagerHostUnregisterUnreadReader026
 * @tc.desc: UnregisterExplicitReader on a node that never read any env value leaves no
 *           record and keeps the scope usable.
 * @tc.type: FUNC
 */
HWTEST_F(EnvironmentManagerHostTestNg, EnvironmentManagerHostUnregisterUnreadReader026, TestSize.Level1)
{
    auto context = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto envManager = context->GetEnvironmentManager();
    ASSERT_NE(envManager, nullptr);

    auto owner = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(owner, nullptr);

    auto stranger = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "unreadReader");
    ASSERT_NE(stranger, nullptr);
    owner->AddChild(stranger);

    envManager->UnregisterExplicitReader(AceType::RawPtr(stranger));

    EXPECT_TRUE(envManager->SetCustomEnvValue(owner, CUSTOM_ENV_TEST_KEY, std::any(CUSTOM_ENV_TEST_VALUE)));
    EXPECT_TRUE(envManager->RemoveCustomEnvValue(owner, CUSTOM_ENV_TEST_KEY));
}

} // namespace OHOS::Ace::NG
