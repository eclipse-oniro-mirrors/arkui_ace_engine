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

#include <functional>

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/pattern/ui_extension/ui_extension_component/ui_extension_pattern.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/ui_extension_proxy.h"
#include "core/interfaces/native/generated/interface/arkoala_api_generated.h"
#include "frameworks/core/interfaces/native/implementation/ui_extension_proxy_peer.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace GeneratedModifier {
const GENERATED_ArkUIUIExtensionProxyAccessor* GetUIExtensionProxyAccessor();
} // namespace GeneratedModifier

class UIExtensionProxyAccessorTest : public testing::Test {
public:
    void SetUp() override;
    void TearDown() override;
    void HandleFirstCallback(Ark_UIExtensionProxy data);
    void HandleSecondCallback(Ark_UIExtensionProxy data);
    void HandleThirdCallback(Ark_UIExtensionProxy data);

protected:
    const GENERATED_ArkUIUIExtensionProxyAccessor* accessor_ = nullptr;
    Ark_UIExtensionProxy peer_ = nullptr;
    RefPtr<UIExtensionPattern> pattern_;
    int32_t firstCalls_ = 0;
    int32_t secondCalls_ = 0;
    int32_t thirdCalls_ = 0;
    std::function<void()> onFirstCall_;
};

namespace {
UIExtensionProxyAccessorTest* g_currentTest = nullptr;

constexpr Ark_Int32 FIRST_CALLBACK_ID = 1;
constexpr Ark_Int32 SECOND_CALLBACK_ID = 2;
constexpr Ark_Int32 THIRD_CALLBACK_ID = 3;

void DestroyCallbackPeer(Ark_UIExtensionProxy peer)
{
    CHECK_NULL_VOID(peer);
    GeneratedModifier::GetUIExtensionProxyAccessor()->destroyPeer(peer);
}

void OnFirstCallback(const Ark_Int32, const Ark_UIExtensionProxy data)
{
    CHECK_NULL_VOID(g_currentTest);
    g_currentTest->HandleFirstCallback(data);
}

void OnSecondCallback(const Ark_Int32, const Ark_UIExtensionProxy data)
{
    CHECK_NULL_VOID(g_currentTest);
    g_currentTest->HandleSecondCallback(data);
}

void OnThirdCallback(const Ark_Int32, const Ark_UIExtensionProxy data)
{
    CHECK_NULL_VOID(g_currentTest);
    g_currentTest->HandleThirdCallback(data);
}

Callback_UIExtensionProxy MakeCallback(
    Ark_Int32 resourceId, void (*call)(const Ark_Int32 resourceId, const Ark_UIExtensionProxy data))
{
    Callback_UIExtensionProxy callback {};
    callback.resource.resourceId = resourceId;
    callback.call = call;
    return callback;
}

Opt_Callback_UIExtensionProxy MakeOptionalCallback(const Callback_UIExtensionProxy& callback)
{
    Opt_Callback_UIExtensionProxy optionalCallback {};
    optionalCallback.tag = INTEROP_TAG_OBJECT;
    optionalCallback.value = callback;
    return optionalCallback;
}
} // namespace

void UIExtensionProxyAccessorTest::SetUp()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp(MockPipelineContext::GetCurrentContext());
    MockContainer::Current()->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
    accessor_ = GeneratedModifier::GetUIExtensionProxyAccessor();
    ASSERT_NE(accessor_, nullptr);
    pattern_ = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern_, nullptr);
    peer_ = accessor_->construct();
    ASSERT_NE(peer_, nullptr);
    peer_->SetProxy(AceType::MakeRefPtr<UIExtensionProxy>(nullptr, pattern_));
    firstCalls_ = 0;
    secondCalls_ = 0;
    thirdCalls_ = 0;
    onFirstCall_ = nullptr;
    g_currentTest = this;
}

void UIExtensionProxyAccessorTest::TearDown()
{
    g_currentTest = nullptr;
    onFirstCall_ = nullptr;
    if (peer_ != nullptr) {
        accessor_->destroyPeer(peer_);
        peer_ = nullptr;
    }
    pattern_ = nullptr;
    MockContainer::TearDown();
    MockPipelineContext::TearDown();
}

void UIExtensionProxyAccessorTest::HandleFirstCallback(Ark_UIExtensionProxy data)
{
    firstCalls_++;
    if (onFirstCall_) {
        onFirstCall_();
    }
    DestroyCallbackPeer(data);
}

void UIExtensionProxyAccessorTest::HandleSecondCallback(Ark_UIExtensionProxy data)
{
    secondCalls_++;
    DestroyCallbackPeer(data);
}

void UIExtensionProxyAccessorTest::HandleThirdCallback(Ark_UIExtensionProxy data)
{
    thirdCalls_++;
    DestroyCallbackPeer(data);
}

/**
 * @tc.name: OffAsyncReceiverRegisterInCallback001
 * @tc.desc: unregistering another callback inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionProxyAccessorTest, OffAsyncReceiverRegisterInCallback001, TestSize.Level1)
{
    auto first = MakeCallback(FIRST_CALLBACK_ID, OnFirstCallback);
    auto second = MakeCallback(SECOND_CALLBACK_ID, OnSecondCallback);
    accessor_->onAsyncReceiverRegister(peer_, &first);
    accessor_->onAsyncReceiverRegister(peer_, &second);
    auto optionalSecond = MakeOptionalCallback(second);
    onFirstCall_ = [this, optionalSecond]() { accessor_->offAsyncReceiverRegister(peer_, &optionalSecond); };

    pattern_->FireAsyncCallbacks();
    EXPECT_EQ(firstCalls_, 1);
    EXPECT_EQ(secondCalls_, 1);

    pattern_->FireAsyncCallbacks();
    EXPECT_EQ(firstCalls_, 2);
    EXPECT_EQ(secondCalls_, 1);
}

/**
 * @tc.name: OffAsyncReceiverRegisterAllInCallback001
 * @tc.desc: unregistering all callbacks inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionProxyAccessorTest, OffAsyncReceiverRegisterAllInCallback001, TestSize.Level1)
{
    auto first = MakeCallback(FIRST_CALLBACK_ID, OnFirstCallback);
    auto second = MakeCallback(SECOND_CALLBACK_ID, OnSecondCallback);
    accessor_->onAsyncReceiverRegister(peer_, &first);
    accessor_->onAsyncReceiverRegister(peer_, &second);
    onFirstCall_ = [this]() { accessor_->offAsyncReceiverRegister(peer_, nullptr); };

    pattern_->FireAsyncCallbacks();
    EXPECT_EQ(firstCalls_, 1);
    EXPECT_EQ(secondCalls_, 1);

    pattern_->FireAsyncCallbacks();
    EXPECT_EQ(firstCalls_, 1);
    EXPECT_EQ(secondCalls_, 1);
}

/**
 * @tc.name: OnAsyncReceiverRegisterInCallback001
 * @tc.desc: a callback registered inside a callback is not invoked in the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionProxyAccessorTest, OnAsyncReceiverRegisterInCallback001, TestSize.Level1)
{
    auto first = MakeCallback(FIRST_CALLBACK_ID, OnFirstCallback);
    auto second = MakeCallback(SECOND_CALLBACK_ID, OnSecondCallback);
    auto third = MakeCallback(THIRD_CALLBACK_ID, OnThirdCallback);
    accessor_->onAsyncReceiverRegister(peer_, &first);
    accessor_->onAsyncReceiverRegister(peer_, &second);
    onFirstCall_ = [this, third]() { accessor_->onAsyncReceiverRegister(peer_, &third); };

    pattern_->FireAsyncCallbacks();
    EXPECT_EQ(firstCalls_, 1);
    EXPECT_EQ(secondCalls_, 1);
    EXPECT_EQ(thirdCalls_, 0);

    pattern_->FireAsyncCallbacks();
    EXPECT_EQ(firstCalls_, 2);
    EXPECT_EQ(secondCalls_, 2);
    EXPECT_EQ(thirdCalls_, 1);
}

/**
 * @tc.name: OffSyncReceiverRegisterInCallback001
 * @tc.desc: unregistering another callback inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionProxyAccessorTest, OffSyncReceiverRegisterInCallback001, TestSize.Level1)
{
    auto first = MakeCallback(FIRST_CALLBACK_ID, OnFirstCallback);
    auto second = MakeCallback(SECOND_CALLBACK_ID, OnSecondCallback);
    accessor_->onSyncReceiverRegister(peer_, &first);
    accessor_->onSyncReceiverRegister(peer_, &second);
    auto optionalSecond = MakeOptionalCallback(second);
    onFirstCall_ = [this, optionalSecond]() { accessor_->offSyncReceiverRegister(peer_, &optionalSecond); };

    pattern_->FireSyncCallbacks();
    EXPECT_EQ(firstCalls_, 1);
    EXPECT_EQ(secondCalls_, 1);

    pattern_->FireSyncCallbacks();
    EXPECT_EQ(firstCalls_, 2);
    EXPECT_EQ(secondCalls_, 1);
}

/**
 * @tc.name: OnSyncReceiverRegisterInCallback001
 * @tc.desc: a callback registered inside a callback is not invoked in the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionProxyAccessorTest, OnSyncReceiverRegisterInCallback001, TestSize.Level1)
{
    auto first = MakeCallback(FIRST_CALLBACK_ID, OnFirstCallback);
    auto second = MakeCallback(SECOND_CALLBACK_ID, OnSecondCallback);
    auto third = MakeCallback(THIRD_CALLBACK_ID, OnThirdCallback);
    accessor_->onSyncReceiverRegister(peer_, &first);
    accessor_->onSyncReceiverRegister(peer_, &second);
    onFirstCall_ = [this, third]() { accessor_->onSyncReceiverRegister(peer_, &third); };

    pattern_->FireSyncCallbacks();
    EXPECT_EQ(firstCalls_, 1);
    EXPECT_EQ(secondCalls_, 1);
    EXPECT_EQ(thirdCalls_, 0);

    pattern_->FireSyncCallbacks();
    EXPECT_EQ(firstCalls_, 2);
    EXPECT_EQ(secondCalls_, 2);
    EXPECT_EQ(thirdCalls_, 1);
}

/**
 * @tc.name: OnAsyncReceiverRegisterWithoutProxy001
 * @tc.desc: registering on a peer that holds no proxy does not crash
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionProxyAccessorTest, OnAsyncReceiverRegisterWithoutProxy001, TestSize.Level1)
{
    auto emptyPeer = accessor_->construct();
    ASSERT_NE(emptyPeer, nullptr);
    auto callback = MakeCallback(FIRST_CALLBACK_ID, OnFirstCallback);

    accessor_->onAsyncReceiverRegister(emptyPeer, &callback);
    EXPECT_EQ(firstCalls_, 0);
    accessor_->destroyPeer(emptyPeer);
}
} // namespace OHOS::Ace::NG
