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
#include <list>

#include "test/mock/frameworks/core/common/mock_container.h"

#include "core/components_ng/pattern/ui_extension/security_ui_extension_component/security_ui_extension_pattern.h"
#include "core/components_ng/pattern/ui_extension/security_ui_extension_component/security_ui_extension_proxy.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/ui_extension_pattern.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/ui_extension_proxy.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
template<typename Proxy>
using ProxyCallback = std::function<void(const RefPtr<Proxy>&)>;

struct CallbackCounters {
    int32_t first = 0;
    int32_t second = 0;
    int32_t third = 0;
};

template<typename Proxy>
ProxyCallback<Proxy> MakeCounter(CallbackCounters& counters, int32_t CallbackCounters::*field)
{
    return [&counters, field](const RefPtr<Proxy>&) { (counters.*field)++; };
}

template<typename Proxy, typename Pattern>
ProxyCallback<Proxy> MakeReentrantFirst(CallbackCounters& counters, Pattern* pattern,
    void (Pattern::*setCallbacks)(const std::list<ProxyCallback<Proxy>>&&), const std::list<ProxyCallback<Proxy>>& next)
{
    return [&counters, pattern, setCallbacks, next](const RefPtr<Proxy>&) {
        counters.first++;
        (pattern->*setCallbacks)(std::move(next));
    };
}

struct ReentrancyResult {
    CallbackCounters afterFirstRound;
    CallbackCounters afterSecondRound;
};

template<typename Proxy, typename Pattern>
ReentrancyResult RunReentrancyScenario(CallbackCounters& counters, Pattern* pattern,
    void (Pattern::*setCallbacks)(const std::list<ProxyCallback<Proxy>>&&), void (Pattern::*fireCallbacks)(),
    const std::list<ProxyCallback<Proxy>>& next)
{
    ReentrancyResult result;
    std::list<ProxyCallback<Proxy>> callbacks;
    callbacks.push_back(MakeReentrantFirst(counters, pattern, setCallbacks, next));
    callbacks.push_back(MakeCounter<Proxy>(counters, &CallbackCounters::second));
    (pattern->*setCallbacks)(std::move(callbacks));

    (pattern->*fireCallbacks)();
    result.afterFirstRound = counters;
    (pattern->*fireCallbacks)();
    result.afterSecondRound = counters;
    return result;
}
} // namespace

class UIExtensionCallbacksReentrancyTest : public testing::Test {
public:
    void SetUp() override
    {
        MockContainer::SetUp();
        pattern_ = AceType::MakeRefPtr<UIExtensionPattern>();
        securityPattern_ = AceType::MakeRefPtr<SecurityUIExtensionPattern>();
    }

    void TearDown() override
    {
        pattern_ = nullptr;
        securityPattern_ = nullptr;
        MockContainer::TearDown();
    }

protected:
    RefPtr<UIExtensionPattern> pattern_;
    RefPtr<SecurityUIExtensionPattern> securityPattern_;
};

/**
 * @tc.name: UecFireAsyncCallbacksRemoveLaterInCallback001
 * @tc.desc: removing a later callback inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, UecFireAsyncCallbacksRemoveLaterInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<UIExtensionProxy>> next;
    next.push_back(MakeCounter<UIExtensionProxy>(counters, &CallbackCounters::first));
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(pattern_), &UIExtensionPattern::SetAsyncCallbacks,
        &UIExtensionPattern::FireAsyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterSecondRound.first, 2);
    EXPECT_EQ(result.afterSecondRound.second, 1);
}

/**
 * @tc.name: UecFireAsyncCallbacksRemoveAllInCallback001
 * @tc.desc: removing all callbacks inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, UecFireAsyncCallbacksRemoveAllInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<UIExtensionProxy>> next;
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(pattern_), &UIExtensionPattern::SetAsyncCallbacks,
        &UIExtensionPattern::FireAsyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterSecondRound.first, 1);
    EXPECT_EQ(result.afterSecondRound.second, 1);
}

/**
 * @tc.name: UecFireAsyncCallbacksAddNewInCallback001
 * @tc.desc: a callback registered inside a callback is not invoked in the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, UecFireAsyncCallbacksAddNewInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<UIExtensionProxy>> next;
    next.push_back(MakeCounter<UIExtensionProxy>(counters, &CallbackCounters::first));
    next.push_back(MakeCounter<UIExtensionProxy>(counters, &CallbackCounters::second));
    next.push_back(MakeCounter<UIExtensionProxy>(counters, &CallbackCounters::third));
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(pattern_), &UIExtensionPattern::SetAsyncCallbacks,
        &UIExtensionPattern::FireAsyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterFirstRound.third, 0);
    EXPECT_EQ(result.afterSecondRound.first, 2);
    EXPECT_EQ(result.afterSecondRound.second, 2);
    EXPECT_EQ(result.afterSecondRound.third, 1);
}

/**
 * @tc.name: UecFireSyncCallbacksRemoveLaterInCallback001
 * @tc.desc: removing a later callback inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, UecFireSyncCallbacksRemoveLaterInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<UIExtensionProxy>> next;
    next.push_back(MakeCounter<UIExtensionProxy>(counters, &CallbackCounters::first));
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(pattern_), &UIExtensionPattern::SetSyncCallbacks,
        &UIExtensionPattern::FireSyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterSecondRound.first, 2);
    EXPECT_EQ(result.afterSecondRound.second, 1);
}

/**
 * @tc.name: UecFireSyncCallbacksRemoveAllInCallback001
 * @tc.desc: removing all callbacks inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, UecFireSyncCallbacksRemoveAllInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<UIExtensionProxy>> next;
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(pattern_), &UIExtensionPattern::SetSyncCallbacks,
        &UIExtensionPattern::FireSyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterSecondRound.first, 1);
    EXPECT_EQ(result.afterSecondRound.second, 1);
}

/**
 * @tc.name: UecFireSyncCallbacksAddNewInCallback001
 * @tc.desc: a callback registered inside a callback is not invoked in the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, UecFireSyncCallbacksAddNewInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<UIExtensionProxy>> next;
    next.push_back(MakeCounter<UIExtensionProxy>(counters, &CallbackCounters::first));
    next.push_back(MakeCounter<UIExtensionProxy>(counters, &CallbackCounters::second));
    next.push_back(MakeCounter<UIExtensionProxy>(counters, &CallbackCounters::third));
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(pattern_), &UIExtensionPattern::SetSyncCallbacks,
        &UIExtensionPattern::FireSyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterFirstRound.third, 0);
    EXPECT_EQ(result.afterSecondRound.first, 2);
    EXPECT_EQ(result.afterSecondRound.second, 2);
    EXPECT_EQ(result.afterSecondRound.third, 1);
}

/**
 * @tc.name: SuecFireAsyncCallbacksRemoveLaterInCallback001
 * @tc.desc: removing a later callback inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, SuecFireAsyncCallbacksRemoveLaterInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<SecurityUIExtensionProxy>> next;
    next.push_back(MakeCounter<SecurityUIExtensionProxy>(counters, &CallbackCounters::first));
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(securityPattern_),
        &SecurityUIExtensionPattern::SetAsyncCallbacks, &SecurityUIExtensionPattern::FireAsyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterSecondRound.first, 2);
    EXPECT_EQ(result.afterSecondRound.second, 1);
}

/**
 * @tc.name: SuecFireAsyncCallbacksRemoveAllInCallback001
 * @tc.desc: removing all callbacks inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, SuecFireAsyncCallbacksRemoveAllInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<SecurityUIExtensionProxy>> next;
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(securityPattern_),
        &SecurityUIExtensionPattern::SetAsyncCallbacks, &SecurityUIExtensionPattern::FireAsyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterSecondRound.first, 1);
    EXPECT_EQ(result.afterSecondRound.second, 1);
}

/**
 * @tc.name: SuecFireAsyncCallbacksAddNewInCallback001
 * @tc.desc: a callback registered inside a callback is not invoked in the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, SuecFireAsyncCallbacksAddNewInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<SecurityUIExtensionProxy>> next;
    next.push_back(MakeCounter<SecurityUIExtensionProxy>(counters, &CallbackCounters::first));
    next.push_back(MakeCounter<SecurityUIExtensionProxy>(counters, &CallbackCounters::second));
    next.push_back(MakeCounter<SecurityUIExtensionProxy>(counters, &CallbackCounters::third));
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(securityPattern_),
        &SecurityUIExtensionPattern::SetAsyncCallbacks, &SecurityUIExtensionPattern::FireAsyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterFirstRound.third, 0);
    EXPECT_EQ(result.afterSecondRound.first, 2);
    EXPECT_EQ(result.afterSecondRound.second, 2);
    EXPECT_EQ(result.afterSecondRound.third, 1);
}

/**
 * @tc.name: SuecFireSyncCallbacksRemoveLaterInCallback001
 * @tc.desc: removing a later callback inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, SuecFireSyncCallbacksRemoveLaterInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<SecurityUIExtensionProxy>> next;
    next.push_back(MakeCounter<SecurityUIExtensionProxy>(counters, &CallbackCounters::first));
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(securityPattern_),
        &SecurityUIExtensionPattern::SetSyncCallbacks, &SecurityUIExtensionPattern::FireSyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterSecondRound.first, 2);
    EXPECT_EQ(result.afterSecondRound.second, 1);
}

/**
 * @tc.name: SuecFireSyncCallbacksRemoveAllInCallback001
 * @tc.desc: removing all callbacks inside a callback does not affect the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, SuecFireSyncCallbacksRemoveAllInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<SecurityUIExtensionProxy>> next;
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(securityPattern_),
        &SecurityUIExtensionPattern::SetSyncCallbacks, &SecurityUIExtensionPattern::FireSyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterSecondRound.first, 1);
    EXPECT_EQ(result.afterSecondRound.second, 1);
}

/**
 * @tc.name: SuecFireSyncCallbacksAddNewInCallback001
 * @tc.desc: a callback registered inside a callback is not invoked in the current iteration
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionCallbacksReentrancyTest, SuecFireSyncCallbacksAddNewInCallback001, TestSize.Level1)
{
    CallbackCounters counters;
    std::list<ProxyCallback<SecurityUIExtensionProxy>> next;
    next.push_back(MakeCounter<SecurityUIExtensionProxy>(counters, &CallbackCounters::first));
    next.push_back(MakeCounter<SecurityUIExtensionProxy>(counters, &CallbackCounters::second));
    next.push_back(MakeCounter<SecurityUIExtensionProxy>(counters, &CallbackCounters::third));
    auto result = RunReentrancyScenario(counters, AceType::RawPtr(securityPattern_),
        &SecurityUIExtensionPattern::SetSyncCallbacks, &SecurityUIExtensionPattern::FireSyncCallbacks, next);

    EXPECT_EQ(result.afterFirstRound.first, 1);
    EXPECT_EQ(result.afterFirstRound.second, 1);
    EXPECT_EQ(result.afterFirstRound.third, 0);
    EXPECT_EQ(result.afterSecondRound.first, 2);
    EXPECT_EQ(result.afterSecondRound.second, 2);
    EXPECT_EQ(result.afterSecondRound.third, 1);
}
} // namespace OHOS::Ace::NG
