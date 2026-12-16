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

#include <atomic>
#include <memory>
#include <string>
#include <vector>

#include "gtest/gtest.h"

#define private public
#define protected public

#include "ui_content_errors.h"
#include "ui_content_proxy.h"
#include "ui_content_stub_impl.h"
#include "ui_report_stub.h"
#include "ui_session_json_util.h"

#include "adapter/ohos/entrance/ui_session/ui_session_manager_ohos.h"

#include "accesstoken_kit.h"
#include "ipc_skeleton.h"

using namespace testing::ext;

namespace OHOS::Ace {
namespace {
constexpr int32_t WINDOW_A_ID = 11;
constexpr int32_t WINDOW_B_ID = 22;
constexpr uint32_t UI_SA_UID = 16666;

void PrepareTrustedCaller()
{
    Security::AccessToken::AccessTokenKit::mockTokenTypeFlag_ =
        Security::AccessToken::ATokenTypeEnum::TOKEN_NATIVE;
    IPCSkeleton::mockCallingUid_ = UI_SA_UID;
}

// Forwards proxy parcels into the real stub backed by the real manager.
class WindowRouteProxyRemote final : public IRemoteObject {
public:
    int32_t SendRequest(uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option) override
    {
        return stub_->OnRemoteRequest(code, data, reply, option);
    }

    explicit WindowRouteProxyRemote(std::shared_ptr<UIContentServiceStubImpl> stub) : stub_(std::move(stub)) {}

private:
    std::shared_ptr<UIContentServiceStubImpl> stub_;
};
} // namespace

class UiSessionManagerWindowRouteTest : public testing::Test {
public:
    void SetUp() override
    {
        PrepareTrustedCaller();
        MessageParcel::SetDefaultPayloadStorage(true);
        manager_ = static_cast<UiSessionManagerOhos*>(UiSessionManager::GetInstance());
    }

    void TearDown() override
    {
        manager_->SaveInspectorTreeFunction(nullptr);
        manager_->SaveForSendCommandSyncFunction(nullptr);
        manager_->SaveForSendCommandFunction(nullptr);
        manager_->SaveForSendCommandWithResultFunction(nullptr);
        manager_->SaveSendCommandFunction(nullptr);
        manager_->SaveRelaxedCommandFunction(nullptr);
        manager_->SaveSendCommandWithResultFunction(nullptr);
        manager_->SaveRelaxedCommandWithResultFunction(nullptr);
        IPCSkeleton::mockCallingUid_ = 0;
        MessageParcel::SetDefaultPayloadStorage(false);
    }

protected:
    UiSessionManagerOhos* manager_ = nullptr;
};

/**
 * @tc.name: ManagerPassesWindowIdToInspectorSlot
 * @tc.desc: Both tree queries pass the requested windowId and preserve the default -1.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionManagerWindowRouteTest, ManagerPassesWindowIdToInspectorSlot, TestSize.Level1)
{
    auto received = std::make_shared<std::vector<int32_t>>();
    manager_->SaveInspectorTreeFunction([received](bool onlyNeedVisible, ParamConfig config, int32_t windowId) {
        EXPECT_EQ(onlyNeedVisible, received->size() >= 3);
        EXPECT_EQ(config.inputCheckInterval, 100);
        received->push_back(windowId);
    });
    ParamConfig config;
    config.inputCheckInterval = 100;
    manager_->GetInspectorTree(config, WINDOW_B_ID);
    manager_->GetInspectorTree(config, WINDOW_A_ID);
    manager_->GetInspectorTree(config);
    manager_->GetVisibleInspectorTree(config, WINDOW_B_ID);
    manager_->GetVisibleInspectorTree(config, WINDOW_A_ID);
    manager_->GetVisibleInspectorTree(config);
    EXPECT_EQ(*received, (std::vector<int32_t> { WINDOW_B_ID, WINDOW_A_ID, -1, WINDOW_B_ID, WINDOW_A_ID, -1 }));
    // Missing slots must not dispatch any additional requests.
    manager_->SaveInspectorTreeFunction(nullptr);
    manager_->GetInspectorTree(config, WINDOW_B_ID);
    manager_->GetVisibleInspectorTree(config, WINDOW_B_ID);
    EXPECT_EQ(received->size(), 6u);
}

/**
 * @tc.name: InspectorRequestsRegisterBeforeCollection
 * @tc.desc: Both tree requests register in the stub and consume the pending batch on the first report.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionManagerWindowRouteTest, InspectorRequestsRegisterBeforeCollection, TestSize.Level1)
{
    UIContentServiceStubImpl stub;
    const int32_t pid = IPCSkeleton::GetCallingRealPid();
    const int32_t otherPid = pid + 1;
    const std::string key = "getInspectorTree";
    auto savedReports = manager_->reportObjectMap_;
    auto savedPending = manager_->processMap_;
    sptr<UiReportStub> report = std::make_shared<UiReportStub>();
    sptr<UiReportStub> other = std::make_shared<UiReportStub>();
    manager_->reportObjectMap_[pid] = report;
    manager_->reportObjectMap_[otherPid] = other;
    const std::string failure = R"({"result":1,"error":"COLLECTION_FAILED",)"
                                R"("reason":"WINDOW_NOT_FOUND","windowId":22})";
    for (bool visible : { false, true }) {
        for (bool withWindow : { false, true }) {
            const std::string result = withWindow ? failure : R"({"result":0})";
            manager_->processMap_[key] = { otherPid };
            int calls = 0;
            int otherCalls = 0;
            EXPECT_TRUE(report->RegisterGetInspectorTreeCallback([&](std::string data, int32_t part, bool last) {
                EXPECT_EQ(data, result);
                EXPECT_EQ(part, 1);
                EXPECT_TRUE(last);
                ++calls;
            }));
            EXPECT_TRUE(other->RegisterGetInspectorTreeCallback([&](std::string data, int32_t, bool) {
                EXPECT_EQ(data, result);
                ++otherCalls;
            }));
            manager_->SaveInspectorTreeFunction([&](bool onlyVisible, ParamConfig, int32_t windowId) {
                EXPECT_EQ(onlyVisible, visible);
                EXPECT_EQ(windowId, withWindow ? WINDOW_B_ID : -1);
                EXPECT_EQ(manager_->processMap_[key].count(pid), 1u);
                manager_->ReportInspectorTreeValue(result);
            });
            MessageParcel data;
            MessageParcel reply;
            MessageOption option;
            data.WriteInterfaceToken(IUiContentService::GetDescriptor());
            data.EnableParcelableRead();
            if (withWindow) {
                data.WriteInt32(WINDOW_B_ID);
            }
            auto code = visible ? IUiContentService::GET_VISIBLE_TREE
                                : IUiContentService::UI_CONTENT_SERVICE_GET_TREE;
            EXPECT_EQ(stub.OnRemoteRequest(code, data, reply, option), NO_ERROR);
            int32_t value = 0;
            EXPECT_FALSE(reply.ReadInt32(value));
            EXPECT_EQ(calls, 1);
            EXPECT_EQ(otherCalls, 1);
            EXPECT_TRUE(manager_->processMap_[key].empty());
            manager_->SaveInspectorTreeFunction(nullptr);
            report->UnregisterGetInspectorTreeCallback();
            other->UnregisterGetInspectorTreeCallback();
        }
    }
    manager_->reportObjectMap_ = std::move(savedReports);
    manager_->processMap_ = std::move(savedPending);
}

/**
 * @tc.name: MissingInspectorFunctionUsesExistingBroadcast
 * @tc.desc: A missing collector completes both IPC requests once with empty JSON.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionManagerWindowRouteTest, MissingInspectorFunctionUsesExistingBroadcast, TestSize.Level1)
{
    UIContentServiceStubImpl stub;
    const int32_t pid = IPCSkeleton::GetCallingRealPid();
    const std::string key = "getInspectorTree";
    auto savedReports = manager_->reportObjectMap_;
    auto savedPending = manager_->processMap_;
    sptr<UiReportStub> report = std::make_shared<UiReportStub>();
    manager_->reportObjectMap_[pid] = report;
    manager_->processMap_[key].clear();
    manager_->SaveInspectorTreeFunction(nullptr);
    for (auto code : { IUiContentService::UI_CONTENT_SERVICE_GET_TREE, IUiContentService::GET_VISIBLE_TREE }) {
        int calls = 0;
        EXPECT_TRUE(report->RegisterGetInspectorTreeCallback([&calls](std::string data, int32_t part, bool last) {
            EXPECT_EQ(data, "{}");
            EXPECT_EQ(part, 1);
            EXPECT_TRUE(last);
            ++calls;
        }));
        MessageParcel data;
        MessageParcel reply;
        MessageOption option;
        data.WriteInterfaceToken(IUiContentService::GetDescriptor());
        data.EnableParcelableRead();
        data.WriteInt32(WINDOW_B_ID);
        EXPECT_EQ(stub.OnRemoteRequest(code, data, reply, option), NO_ERROR);
        EXPECT_EQ(calls, 1);
        EXPECT_TRUE(manager_->processMap_[key].empty());
        report->UnregisterGetInspectorTreeCallback();
    }
    manager_->reportObjectMap_ = std::move(savedReports);
    manager_->processMap_ = std::move(savedPending);
}

/**
 * @tc.name: GlobalCommandsKeepTargetWindow
 * @tc.desc: Keycode and relaxed commands forward the selected window with and without a finish callback.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionManagerWindowRouteTest, GlobalCommandsKeepTargetWindow, TestSize.Level1)
{
    const std::string key = R"({"cmd":7})";
    const std::string relaxed = R"({"cmd":"click"})";
    int keyCalls = 0;
    int relaxedCalls = 0;
    manager_->SaveSendCommandFunction([&](int32_t value, const SecurityAuthInfo&, int32_t windowId) {
        ++keyCalls;
        EXPECT_EQ(value, 7);
        EXPECT_EQ(windowId, WINDOW_A_ID);
    });
    manager_->SaveRelaxedCommandFunction([&](const std::string& command, const SecurityAuthInfo&, int32_t windowId) {
        ++relaxedCalls;
        EXPECT_EQ(command, R"({"cmd":"click"})");
        EXPECT_EQ(windowId, WINDOW_B_ID);
    });
    manager_->SendCommand(key, {}, WINDOW_A_ID);
    manager_->SendCommand(relaxed, {}, WINDOW_B_ID);
    EXPECT_EQ(keyCalls, 1);
    EXPECT_EQ(relaxedCalls, 1);

    using Callback = UiSessionManager::CommandResultCallback;
    manager_->SaveSendCommandWithResultFunction([](const std::string&, const Callback& finish,
        const SecurityAuthInfo&, int32_t windowId) {
        EXPECT_EQ(windowId, WINDOW_A_ID);
        finish("ok");
    });
    manager_->SaveRelaxedCommandWithResultFunction([](const std::string&, const Callback& finish,
        const SecurityAuthInfo&, int32_t windowId) {
        EXPECT_EQ(windowId, WINDOW_B_ID);
        finish(R"({"result":"FAILED","windowId":22})");
    });
    int32_t calls = 0;
    auto finish = [&calls](const std::string& result) {
        EXPECT_EQ(result, calls == 0 ? "ok" : R"({"result":"FAILED","windowId":22})");
        ++calls;
    };
    manager_->SendCommandWithResult(key, finish, {}, WINDOW_A_ID);
    manager_->SendCommandWithResult(relaxed, finish, {}, WINDOW_B_ID);
    EXPECT_EQ(calls, 2);
}

/**
 * @tc.name: ManagerPassesWindowIdToCommandSlots
 * @tc.desc: Both node variants receive windowId. Only the synchronous command returns a result.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionManagerWindowRouteTest, ManagerPassesWindowIdToCommandSlots, TestSize.Level1)
{
    auto syncWindowId = std::make_shared<std::atomic<int32_t>>(0);
    manager_->SaveForSendCommandSyncFunction(
        [syncWindowId](int32_t id, const std::string& command, const SecurityAuthInfo&, int32_t windowId) {
            EXPECT_EQ(id, 7);
            syncWindowId->store(windowId);
            return windowId == WINDOW_B_ID ? 12 : NO_ERROR;
        });
    EXPECT_EQ(manager_->NotifySendCommandSyncPattern(7, "cmd", SecurityAuthInfo {}, WINDOW_B_ID), 12);
    EXPECT_EQ(syncWindowId->load(), WINDOW_B_ID);
    EXPECT_EQ(manager_->NotifySendCommandSyncPattern(7, "cmd", SecurityAuthInfo {}), NO_ERROR);
    EXPECT_EQ(syncWindowId->load(), -1);

    auto asyncWindowId = std::make_shared<std::atomic<int32_t>>(0);
    manager_->SaveForSendCommandFunction(
        [asyncWindowId](int32_t id, const std::string& command, const SecurityAuthInfo&, int32_t windowId) {
            asyncWindowId->store(windowId);
        });
    manager_->NotifySendCommandPattern(7, "cmd", SecurityAuthInfo {}, WINDOW_A_ID);
    EXPECT_EQ(asyncWindowId->load(), WINDOW_A_ID);
}

/**
 * @tc.name: ProxyRoundTripRoutesWindowIdThroughStub
 * @tc.desc: The full proxy -> stub -> real manager -> slot chain carries the windowId
 *           and returns the existing handling failure for a missing window.
 *           (SendCommandSync is used because the mock IPC cannot round-trip the
 *           Parcelable inspector-tree config).
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionManagerWindowRouteTest, ProxyRoundTripRoutesWindowIdThroughStub, TestSize.Level1)
{
    manager_->SaveForSendCommandSyncFunction(
        [](int32_t id, const std::string& command, const SecurityAuthInfo&, int32_t windowId) {
            EXPECT_EQ(id, 5);
            return windowId == WINDOW_B_ID ? 12 : NO_ERROR;
        });
    auto stub = std::make_shared<UIContentServiceStubImpl>();
    auto remote = std::make_shared<WindowRouteProxyRemote>(stub);
    UIContentServiceProxy proxy { sptr<IRemoteObject>(remote) };
    const std::string command = R"({"cmd":"click"})";
    EXPECT_EQ(proxy.SendCommandSync(5, command, SecurityAuthInfo {}, WINDOW_B_ID), 12);
    EXPECT_EQ(proxy.SendCommandSync(5, command, SecurityAuthInfo {}), NO_ERROR);
}

/**
 * @tc.name: FinishCallbackSlotKeepsAcceptanceOnMinusOne
 * @tc.desc: Both routed failures and default successes reach the completion callback.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionManagerWindowRouteTest, FinishCallbackSlotKeepsAcceptanceOnMinusOne, TestSize.Level1)
{
    manager_->SaveForSendCommandWithResultFunction(
        [](int32_t, const std::string&, const UiSessionManager::CommandResultCallback& finish,
            const SecurityAuthInfo&, int32_t windowId) {
            finish(windowId == WINDOW_B_ID ? R"({"result":"FAILED","windowId":22})" : R"({"result":"SUCCESS"})");
        });
    std::vector<std::string> results;
    auto finish = [&results](const std::string& data) { results.push_back(data); };
    manager_->NotifySendCommandPatternWithResult(7, "cmd", finish, {}, WINDOW_B_ID);
    manager_->NotifySendCommandPatternWithResult(7, "cmd", finish, {}, -1);
    ASSERT_EQ(results.size(), 2u);
    EXPECT_EQ(results[0], R"({"result":"FAILED","windowId":22})");
    EXPECT_EQ(results[1], R"({"result":"SUCCESS"})");
}

HWTEST_F(UiSessionManagerWindowRouteTest, MissingSlotKeepsLegacyAcceptanceForWindowId, TestSize.Level1)
{
    UIContentServiceStubImpl stub;
    EXPECT_EQ(stub.SendCommand(7, "cmd", SecurityAuthInfo {}, WINDOW_B_ID), NO_ERROR);
    EXPECT_EQ(stub.SendCommand(7, "cmd", SecurityAuthInfo {}), NO_ERROR);
    manager_->SaveRelaxedCommandFunction(nullptr);
    EXPECT_EQ(stub.SendCommand(R"({"cmd":"click"})", SecurityAuthInfo {}, WINDOW_B_ID), NO_ERROR);
}

HWTEST_F(UiSessionManagerWindowRouteTest, CommandFailureKeepsRequestedWindow, TestSize.Level1)
{
    int32_t count = 0;
    auto finish = [&count](const std::string& payload) {
        auto json = InspectorJsonUtil::ParseJsonString(payload);
        ASSERT_TRUE(json && json->IsObject());
        EXPECT_EQ(json->GetString("result"), "FAILED");
        EXPECT_EQ(json->GetInt("windowId"), WINDOW_B_ID);
        ++count;
    };
    manager_->SaveForSendCommandWithResultFunction(nullptr);
    manager_->SaveSendCommandWithResultFunction(nullptr);
    manager_->NotifySendCommandPatternWithResult(7, "cmd", finish, {}, WINDOW_B_ID);
    manager_->SendCommandWithResult("invalid", finish, {}, WINDOW_B_ID);
    manager_->SendCommandWithResult(R"({"cmd":1})", finish, {}, WINDOW_B_ID);
    EXPECT_EQ(count, 3);
}

/**
 * @tc.name: CommandPayloadPreservesExistingWindow
 * @tc.desc: Adding a command window leaves an existing ID and non-object payloads intact.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionManagerWindowRouteTest, CommandPayloadPreservesExistingWindow, TestSize.Level1)
{
    for (const std::string payload : { R"({"windowId":11})", "[]", "plain", "" }) {
        EXPECT_EQ(manager_->AddReportWindowId(payload, WINDOW_B_ID), payload);
    }
}

} // namespace OHOS::Ace
