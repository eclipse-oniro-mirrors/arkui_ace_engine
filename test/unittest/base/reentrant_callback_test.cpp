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

#include <type_traits>

#include "gtest/gtest.h"

#include "base/utils/reentrant_callback.h"

using namespace testing::ext;

namespace OHOS::Ace {
namespace {
class ReentrantCallbackTest : public testing::Test {};

HWTEST_F(ReentrantCallbackTest, AcceptsFunctionAlias, TestSize.Level1)
{
    using Callback = std::function<int(int)>;
    using Slot = ReentrantCallback<Callback>;
    static_assert(std::is_same_v<Slot::Function, Callback>);
    static_assert(!std::is_copy_constructible_v<Slot> && !std::is_move_constructible_v<Slot>);
    static_assert(!std::is_copy_assignable_v<Slot> && !std::is_move_assignable_v<Slot>);

    Slot slot;
    EXPECT_EQ(slot, nullptr);
    Callback callback = [&slot](int value) {
        slot = [](int nested) { return nested + 1; };
        return slot(value);
    };
    slot = std::move(callback);
    ASSERT_NE(nullptr, slot);
    EXPECT_EQ(slot(1), 2);
    slot = nullptr;
    EXPECT_EQ(nullptr, slot);
}

HWTEST_F(ReentrantCallbackTest, CompareWithNullptr, TestSize.Level1)
{
    auto expectState = [](const ReentrantCallback<void()>& callback, bool empty) {
        static_assert(noexcept(callback == nullptr) && noexcept(nullptr == callback));
        static_assert(noexcept(callback != nullptr) && noexcept(nullptr != callback));
        EXPECT_EQ(callback == nullptr, empty);
        EXPECT_EQ(nullptr == callback, empty);
        EXPECT_EQ(callback != nullptr, !empty);
        EXPECT_EQ(nullptr != callback, !empty);
    };

    ReentrantCallback<void()> slot;
    expectState(slot, true);
    slot = [] {};
    expectState(slot, false);
    slot = nullptr;
    expectState(slot, true);
}

HWTEST_F(ReentrantCallbackTest, ReplacementIsVisibleToNestedDispatch, TestSize.Level1)
{
    ReentrantCallback<int()> slot;
    std::weak_ptr<int> oldLifetime;
    slot = [&slot, &oldLifetime, token = std::make_shared<int>(3)] {
        oldLifetime = token;
        slot = [] { return 7; };
        EXPECT_FALSE(oldLifetime.expired());
        return slot() + *token;
    };

    EXPECT_EQ(slot(), 10);
    EXPECT_TRUE(oldLifetime.expired());
    EXPECT_EQ(slot(), 7);
}

HWTEST_F(ReentrantCallbackTest, EmptyRegistrationTakesEffectImmediately, TestSize.Level1)
{
    ReentrantCallback<void()> slot;
    EXPECT_FALSE(slot);
    std::weak_ptr<int> lifetime;
    slot = [&slot, &lifetime, token = std::make_shared<int>(5)] {
        lifetime = token;
        slot = std::function<void()> {};
        EXPECT_FALSE(slot);
        EXPECT_FALSE(lifetime.expired());
    };
    slot();
    EXPECT_TRUE(lifetime.expired());
    EXPECT_FALSE(slot);
}

HWTEST_F(ReentrantCallbackTest, StatefulTargetAndForwardedArguments, TestSize.Level1)
{
    ReentrantCallback<int(std::unique_ptr<int>, int&)> slot;
    slot = [count = 0](std::unique_ptr<int> value, int& total) mutable {
        total += *value;
        return ++count;
    };
    int total = 0;
    EXPECT_EQ(slot(std::make_unique<int>(2), total), 1);
    EXPECT_EQ(slot(std::make_unique<int>(3), total), 2);
    EXPECT_EQ(total, 5);
    slot = nullptr;
    EXPECT_FALSE(slot);
}
} // namespace
} // namespace OHOS::Ace
