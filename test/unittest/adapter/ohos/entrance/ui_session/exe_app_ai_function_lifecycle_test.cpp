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

#include "gtest/gtest.h"
#include "interfaces/inner_api/ui_session/ui_report_stub.h"

namespace OHOS::Ace {
/**
 * @tc.name: ExeAppAIFunctionCallbackRejectsConcurrentRequest
 * @tc.desc: Only one AI function request may be pending, so a concurrent request is refused instead of
 *           overwriting the callback that still expects its result.
 * @tc.type: FUNC
 */
TEST(ExeAppAIFunctionTask, CallbackRejectsConcurrentRequest)
{
    sptr<UiReportStub> stub = new UiReportStub();
    int firstCalls = 0;
    ASSERT_TRUE(stub->RegisterExeAppAIFunction([&firstCalls](uint32_t, std::string) { ++firstCalls; }));
    ASSERT_FALSE(stub->RegisterExeAppAIFunction([](uint32_t, std::string) {}));

    stub->SendExeAppAIFunctionResult(0, "ok");
    EXPECT_EQ(firstCalls, 1);
    EXPECT_TRUE(stub->RegisterExeAppAIFunction([](uint32_t, std::string) {}));
}

/**
 * @tc.name: ExeAppAIFunctionResultReleasesCallbackSlot
 * @tc.desc: Delivering the result releases the pending slot and forwards result and data to the caller once.
 * @tc.type: FUNC
 */
TEST(ExeAppAIFunctionTask, ResultReleasesCallbackSlot)
{
    sptr<UiReportStub> stub = new UiReportStub();
    uint32_t deliveredResult = 99;
    std::string deliveredData = "untouched";
    int calls = 0;
    ASSERT_TRUE(stub->RegisterExeAppAIFunction([&deliveredResult, &deliveredData, &calls](
        uint32_t result, std::string data) {
        ++calls;
        deliveredResult = result;
        deliveredData = data;
    }));

    stub->SendExeAppAIFunctionResult(0, "ok");
    EXPECT_EQ(calls, 1);
    EXPECT_EQ(deliveredResult, 0u);
    EXPECT_EQ(deliveredData, "ok");

    // The finished request must not be replayed by a duplicate result.
    stub->SendExeAppAIFunctionResult(5, "stale");
    EXPECT_EQ(calls, 1);
    EXPECT_EQ(deliveredData, "ok");
}

/**
 * @tc.name: ExeAppAIFunctionUnregisterReleasesCallbackSlot
 * @tc.desc: A send failure rolls the reservation back, so the next request is accepted and the dropped
 *           callback is never invoked.
 * @tc.type: FUNC
 */
TEST(ExeAppAIFunctionTask, UnregisterReleasesCallbackSlot)
{
    sptr<UiReportStub> stub = new UiReportStub();
    int calls = 0;
    ASSERT_TRUE(stub->RegisterExeAppAIFunction([&calls](uint32_t, std::string) { ++calls; }));
    ASSERT_FALSE(stub->RegisterExeAppAIFunction([](uint32_t, std::string) {}));

    stub->UnregisterExeAppAIFunction();
    stub->SendExeAppAIFunctionResult(0, "");
    EXPECT_EQ(calls, 0);
    ASSERT_TRUE(stub->RegisterExeAppAIFunction([&calls](uint32_t, std::string) { ++calls; }));
    stub->SendExeAppAIFunctionResult(0, "");
    EXPECT_EQ(calls, 1);
}

/**
 * @tc.name: ExeAppAIFunctionTimeoutReleasesCallbackSlot
 * @tc.desc: When the app never reports, the watchdog clears the pending slot so the next request is accepted
 *           and the dropped callback is never invoked.
 * @tc.type: FUNC
 */
TEST(ExeAppAIFunctionTask, TimeoutReleasesCallbackSlot)
{
    sptr<UiReportStub> stub = new UiReportStub();
    auto handler = std::make_shared<AppExecFwk::EventHandler>();
    stub->SetEventHandler(handler);
    int calls = 0;
    auto callback = [&calls](uint32_t, std::string) { ++calls; };
    ASSERT_TRUE(stub->RegisterExeAppAIFunction(callback));

    stub->PostExeAppAIFunctionCallbackRemoveTask(1500);
    handler->AdvanceTime(1500);
    stub->SendExeAppAIFunctionResult(0, "late");
    EXPECT_EQ(calls, 0);

    ASSERT_TRUE(stub->RegisterExeAppAIFunction(callback));
    stub->SendExeAppAIFunctionResult(0, "next");
    EXPECT_EQ(calls, 1);
}

/**
 * @tc.name: ExeAppAIFunctionDeliveryCancelsTimeoutTask
 * @tc.desc: A delivered result cancels its watchdog, so the timeout must not clear the callback of the next
 *           request that registers before it would have fired.
 * @tc.type: FUNC
 */
TEST(ExeAppAIFunctionTask, DeliveryCancelsTimeoutTask)
{
    sptr<UiReportStub> stub = new UiReportStub();
    auto handler = std::make_shared<AppExecFwk::EventHandler>();
    stub->SetEventHandler(handler);
    int calls = 0;
    auto callback = [&calls](uint32_t, std::string) { ++calls; };
    ASSERT_TRUE(stub->RegisterExeAppAIFunction(callback));
    stub->PostExeAppAIFunctionCallbackRemoveTask(1500);

    stub->SendExeAppAIFunctionResult(0, "last");
    EXPECT_EQ(calls, 1);

    ASSERT_TRUE(stub->RegisterExeAppAIFunction(callback));
    handler->AdvanceTime(1500);
    stub->SendExeAppAIFunctionResult(0, "next");
    EXPECT_EQ(calls, 2);
}

/**
 * @tc.name: ExeAppAIFunctionTimeoutTaskSkippedAfterDelivery
 * @tc.desc: Posting the remove task after the result already arrived leaves no stale watchdog behind, so the
 *           next request keeps its callback.
 * @tc.type: FUNC
 */
TEST(ExeAppAIFunctionTask, TimeoutTaskSkippedAfterDelivery)
{
    sptr<UiReportStub> stub = new UiReportStub();
    auto handler = std::make_shared<AppExecFwk::EventHandler>();
    stub->SetEventHandler(handler);
    int calls = 0;
    auto callback = [&calls](uint32_t, std::string) { ++calls; };
    ASSERT_TRUE(stub->RegisterExeAppAIFunction(callback));

    stub->SendExeAppAIFunctionResult(0, "last");
    EXPECT_EQ(calls, 1);
    stub->PostExeAppAIFunctionCallbackRemoveTask(1500);

    ASSERT_TRUE(stub->RegisterExeAppAIFunction(callback));
    handler->AdvanceTime(1500);
    stub->SendExeAppAIFunctionResult(0, "next");
    EXPECT_EQ(calls, 2);
}
} // namespace OHOS::Ace
