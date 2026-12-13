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

#define private public

#include <string>

#include "base/log/log_wrapper.h"

#include "gtest/gtest.h"

namespace OHOS::Ace {
namespace {

using namespace testing::ext;

class CallbackLoggerTest : public testing::Test {};

/**
 * @tc.name: ConstCharConstructorFormatsMessage
 * @tc.desc: Verify the literal fast path formats the crash message.
 * @tc.type: FUNC
 */
HWTEST_F(CallbackLoggerTest, ConstCharConstructorFormatsMessage, TestSize.Level1)
{
    CallbackLogger logger("TestCallback", 1);
    EXPECT_STREQ(logger.msgBuf_, "[TestCallback] crash occured on callback: 0x1");
}

/**
 * @tc.name: StringConstructorKeepsCompatibleMessage
 * @tc.desc: Verify the ABI-compatible std::string overload keeps the message format.
 * @tc.type: FUNC
 */
HWTEST_F(CallbackLoggerTest, StringConstructorKeepsCompatibleMessage, TestSize.Level1)
{
    const std::string functionName = "TestCallback";
    CallbackLogger logger(functionName, 2);
    EXPECT_STREQ(logger.msgBuf_, "[TestCallback] crash occured on callback: 0x2");
}

/**
 * @tc.name: NullFunctionNameDoesNotCrash
 * @tc.desc: Verify a null C-string name is handled without dereferencing it.
 * @tc.type: FUNC
 */
HWTEST_F(CallbackLoggerTest, NullFunctionNameDoesNotCrash, TestSize.Level1)
{
    CallbackLogger logger(static_cast<const char*>(nullptr), 3);
    EXPECT_STREQ(logger.msgBuf_, "[] crash occured on callback: 0x3");
}

/**
 * @tc.name: ZeroAddressOmitsHexPrefix
 * @tc.desc: Verify that address 0 is rendered without the 0x prefix.
 * @tc.type: FUNC
 */
HWTEST_F(CallbackLoggerTest, ZeroAddressOmitsHexPrefix, TestSize.Level1)
{
    CallbackLogger logger("ZeroCallback", 0);
    EXPECT_STREQ(logger.msgBuf_, "[ZeroCallback] crash occured on callback: 0");
}

/**
 * @tc.name: MessageIsCachedByAddress
 * @tc.desc: Verify repeated calls with the same address return the cached message.
 * @tc.type: FUNC
 */
HWTEST_F(CallbackLoggerTest, MessageIsCachedByAddress, TestSize.Level1)
{
    constexpr uintptr_t addr = 0x1000;
    CallbackLogger first("CachedCallback", addr);
    std::string firstMsg = first.msgBuf_;
    CallbackLogger second("CachedCallback", addr);
    EXPECT_EQ(firstMsg, second.msgBuf_);
}

} // namespace
} // namespace OHOS::Ace
