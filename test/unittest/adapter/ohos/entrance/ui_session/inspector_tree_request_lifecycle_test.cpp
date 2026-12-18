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
#include "interfaces/inner_api/ui_session/ui_content_stub_impl.h"
#define private public
#include "interfaces/inner_api/ui_session/ui_report_stub.h"
#undef private
#include "message_parcel.h"
#include "test/mock/interfaces/inner_api/ui_session/mock_ui_session_manager.h"

#include "adapter/ohos/entrance/ui_session/include/large_string_ashmem.h"

namespace OHOS::Ace {
TEST(InspectorTreeTask06, CallbackRemainsOccupiedUntilLastPart)
{
    sptr<UiReportStub> stub = new UiReportStub();
    int firstCalls = 0;
    int nextCalls = 0;
    auto nextCallback = [&nextCalls](std::string, int32_t, bool) { ++nextCalls; };
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback([&firstCalls](std::string, int32_t, bool) { ++firstCalls; }));
    ASSERT_FALSE(stub->RegisterGetInspectorTreeCallback(nextCallback));
    stub->ReportInspectorTreeValue("part", 1, false);
    EXPECT_EQ(firstCalls, 1);
    EXPECT_EQ(nextCalls, 0);
    ASSERT_FALSE(stub->RegisterGetInspectorTreeCallback(nextCallback));
    stub->ReportInspectorTreeValue("last", 2, true);
    EXPECT_EQ(firstCalls, 2);
    stub->ReportInspectorTreeValue("duplicate", 2, true);
    EXPECT_EQ(firstCalls, 2);
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(nextCallback));
    stub->ReportInspectorTreeValue("next", 1, true);
    EXPECT_EQ(nextCalls, 1);
}

TEST(InspectorTreeTask06, CompletedCallbackCanRegisterNextSerialRequest)
{
    sptr<UiReportStub> stub = new UiReportStub();
    bool registered = false;
    int nextCalls = 0;
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback([&registered, &stub, &nextCalls](std::string, int32_t, bool) {
        registered = stub->RegisterGetInspectorTreeCallback([&nextCalls](std::string, int32_t, bool) { ++nextCalls; });
    }));
    stub->ReportInspectorTreeValue("first", 1, true);
    EXPECT_TRUE(registered);
    EXPECT_FALSE(stub->RegisterGetInspectorTreeCallback([](std::string, int32_t, bool) {}));
    stub->ReportInspectorTreeValue("next", 1, true);
    EXPECT_EQ(nextCalls, 1);
}

TEST(InspectorTreeTask06, SharedMemoryRejectsOversize)
{
    sptr<LargeStringAshmem> memory = new LargeStringAshmem();
    EXPECT_FALSE(memory->WriteToAshmem("inspector-test", "", 100 * 1024 * 1024 + 1));
}

TEST(InspectorTreeTask06, SharedMemoryRejectsDeclaredOversize)
{
    MessageParcel parcel;
    parcel.EnablePayloadStorage();
    parcel.WriteInt32(100 * 1024 * 1024 + 1);
    EXPECT_EQ(LargeStringAshmem::Unmarshalling(parcel), nullptr);
}

TEST(InspectorTreeTask06, SharedMemoryRejectsDeclaredNegative)
{
    MessageParcel parcel;
    parcel.EnablePayloadStorage();
    parcel.WriteInt32(-1);
    EXPECT_EQ(LargeStringAshmem::Unmarshalling(parcel), nullptr);
}

TEST(InspectorTreeTask06, SharedMemoryRejectsDeclaredActualMismatch)
{
    sptr<LargeStringAshmem> memory = new LargeStringAshmem();
    memory->stringSize_ = 10;
    memory->ashmem_ = Ashmem::CreateAshmem("mismatch-test", 20);
    std::string content;
    EXPECT_FALSE(memory->ReadFromAshmem(content));
    EXPECT_TRUE(content.empty());
}

TEST(InspectorTreeTask06, FullAndVisibleForwardConfigToExistingManager)
{
    UIContentServiceStubImpl service;
    auto* manager = static_cast<MockUiSessionManager*>(UiSessionManager::GetInstance());
    ParamConfig config { true, true, false, true, true, true, 0.5f };
    config.withResponseRegion = true;
    config.withCustomContent = true;
    const auto matchesConfig = [&config](const ParamConfig& actual) {
        return actual.interactionInfo == config.interactionInfo &&
               actual.accessibilityInfo == config.accessibilityInfo && actual.cacheNodes == config.cacheNodes &&
               actual.withWeb == config.withWeb && actual.withUIExtension == config.withUIExtension &&
               actual.rectCulling == config.rectCulling && actual.minOpacity == config.minOpacity &&
               actual.withResponseRegion == config.withResponseRegion &&
               actual.withCustomContent == config.withCustomContent;
    };
    {
        testing::InSequence sequence;
        EXPECT_CALL(*manager, GetInspectorTree(testing::Truly(matchesConfig), -1)).Times(1);
        EXPECT_CALL(*manager, GetVisibleInspectorTree(testing::Truly(matchesConfig), -1)).Times(1);
    }
    EXPECT_EQ(service.GetInspectorTree(nullptr, config), NO_ERROR);
    EXPECT_EQ(service.GetVisibleInspectorTree(nullptr, config), NO_ERROR);
    testing::Mock::VerifyAndClearExpectations(manager);
}

TEST(InspectorTreeTask06, ExistingTimeoutClearsCallbackAndAllowsNextRequest)
{
    sptr<UiReportStub> stub = new UiReportStub();
    int calls = 0;
    auto callback = [&calls](std::string, int32_t, bool) { ++calls; };
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    stub->HandleInspectorTreeCallbackTimeout();
    EXPECT_EQ(calls, 0);
    stub->ReportInspectorTreeValue("discarded", 1, true);
    EXPECT_EQ(calls, 0);
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    stub->ReportInspectorTreeValue("current", 1, true);
    EXPECT_EQ(calls, 1);
}

TEST(InspectorTreeTask06, ExistingRegistrationAndLegacyReportEntryRemainUsable)
{
    sptr<UiReportStub> stub = new UiReportStub();
    int calls = 0;
    auto callback = [&calls](std::string, int32_t, bool) { ++calls; };
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    ASSERT_FALSE(stub->RegisterGetInspectorTreeCallback(callback));
    stub->ReportInspectorTreeValue("first", 1, true);
    EXPECT_EQ(calls, 1);
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    stub->UnregisterGetInspectorTreeCallback();
    stub->ReportInspectorTreeValue("discarded", 1, true);
    EXPECT_EQ(calls, 1);
}

TEST(InspectorTreeTask06, PostRemoveTaskSkippedAfterCallbackAlreadyCleared)
{
    sptr<UiReportStub> stub = new UiReportStub();
    auto handler = std::make_shared<AppExecFwk::EventHandler>();
    stub->SetEventHandler(handler);
    int calls = 0;
    auto callback = [&calls](std::string, int32_t, bool) { ++calls; };
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    stub->ReportInspectorTreeValue("last", 1, true);
    EXPECT_EQ(calls, 1);
    stub->PostGetInspectorTreeCallbackRemoveTask(1500);
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    handler->AdvanceTime(1500);
    stub->ReportInspectorTreeValue("next", 1, true);
    EXPECT_EQ(calls, 2);
}

TEST(InspectorTreeTask06, PostRemoveTaskStillTimesOutPendingCallback)
{
    sptr<UiReportStub> stub = new UiReportStub();
    auto handler = std::make_shared<AppExecFwk::EventHandler>();
    stub->SetEventHandler(handler);
    int calls = 0;
    auto callback = [&calls](std::string, int32_t, bool) { ++calls; };
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    stub->PostGetInspectorTreeCallbackRemoveTask(1500);
    handler->AdvanceTime(1500);
    stub->ReportInspectorTreeValue("late", 1, true);
    EXPECT_EQ(calls, 0);
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    stub->ReportInspectorTreeValue("next", 1, true);
    EXPECT_EQ(calls, 1);
}

TEST(InspectorTreeTask06, DeliveryAfterPostCancelsTimeoutTask)
{
    sptr<UiReportStub> stub = new UiReportStub();
    auto handler = std::make_shared<AppExecFwk::EventHandler>();
    stub->SetEventHandler(handler);
    int calls = 0;
    auto callback = [&calls](std::string, int32_t, bool) { ++calls; };
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    stub->PostGetInspectorTreeCallbackRemoveTask(1500);
    stub->ReportInspectorTreeValue("last", 1, true);
    EXPECT_EQ(calls, 1);
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    handler->AdvanceTime(1500);
    stub->ReportInspectorTreeValue("next", 1, true);
    EXPECT_EQ(calls, 2);
}

TEST(InspectorTreeTask06, TimeoutWithNoPendingCallbackIsIgnored)
{
    sptr<UiReportStub> stub = new UiReportStub();
    int calls = 0;
    auto callback = [&calls](std::string, int32_t, bool) { ++calls; };
    stub->HandleInspectorTreeCallbackTimeout();
    ASSERT_TRUE(stub->RegisterGetInspectorTreeCallback(callback));
    stub->ReportInspectorTreeValue("data", 1, true);
    EXPECT_EQ(calls, 1);
}
} // namespace OHOS::Ace
