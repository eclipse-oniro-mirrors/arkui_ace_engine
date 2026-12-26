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

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#define private public
#define protected public

#include "interfaces/inner_api/ui_session/ui_content_stub_impl.h"
#include "interfaces/inner_api/ui_session/ui_content_proxy.h"
#include "interfaces/inner_api/ui_session/ui_report_stub.h"
#include "interfaces/inner_api/ui_session/ui_session_manager.h"
#include "test/mock/interfaces/inner_api/ui_session/mock_ui_session_manager.h"

#include "accesstoken_kit.h"
#include "ipc_skeleton.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace {
constexpr int32_t ROUTE_WINDOW_ID = 4242;
constexpr uint32_t UI_SA_UID = 16666;

void PrepareTrustedCaller()
{
    Security::AccessToken::AccessTokenKit::mockTokenTypeFlag_ =
        Security::AccessToken::ATokenTypeEnum::TOKEN_NATIVE;
    IPCSkeleton::mockCallingUid_ = UI_SA_UID;
}

// The proxy posts the callback-removal timeout task through the report stub's
// event handler before the IPC send; the handler must outlive the report stub
// because SetEventHandler only keeps a weak reference.
std::shared_ptr<UiReportStub> MakeHandlerReportStub(
    const std::shared_ptr<AppExecFwk::EventHandler>& handler)
{
    auto report = std::make_shared<UiReportStub>();
    report->SetEventHandler(handler);
    return report;
}

MockUiSessionManager& Manager()
{
    return *static_cast<MockUiSessionManager*>(UiSessionManager::GetInstance());
}

// Forwards proxy parcels into the real stub so each case exercises the full
// proxy encode -> stub decode -> stub_impl -> manager contract path.
class WindowIdProxyRemote final : public IRemoteObject {
public:
    explicit WindowIdProxyRemote(const std::shared_ptr<UIContentServiceStubImpl>& stub) : stub_(stub) {}

    int32_t SendRequest(uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option) override
    {
        if (code == IUiContentService::SEND_COMMAND) {
            EXPECT_EQ(option.GetFlags(), MessageOption::TF_ASYNC);
        }
        return stub_->OnRemoteRequest(code, data, reply, option);
    }

private:
    std::shared_ptr<UIContentServiceStubImpl> stub_;
};

ParamConfig MakeConfig()
{
    ParamConfig config;
    config.inputCheckInterval = 100;
    return config;
}

// One window-level IPC method. `expect` installs the mock-manager expectation that
// asserts the windowId arrival; `call` invokes the proxy form carrying ROUTE_WINDOW_ID.
struct WindowIdCommandCase {
    const char* name;
    std::function<void()> expect;
    std::function<int32_t(UIContentServiceProxy&)> call;
    int32_t expectedResult = NO_ERROR;
};
} // namespace

class UiSessionWindowIdIpcTest : public testing::Test {
public:
    void SetUp() override
    {
        PrepareTrustedCaller();
        MessageParcel::SetDefaultPayloadStorage(true);
        handler_ = std::make_shared<AppExecFwk::EventHandler>();
        ON_CALL(Manager(), MakeCommandResultCallback(_, _))
            .WillByDefault(Return(UiSessionManager::CommandResultCallback(
                [](const std::string&) {})));
    }

    std::shared_ptr<AppExecFwk::EventHandler> handler_;

    void TearDown() override
    {
        IPCSkeleton::mockCallingUid_ = 0;
        MessageParcel::SetDefaultPayloadStorage(false);
        Mock::VerifyAndClear(&Manager());
    }
};

/**
 * @tc.name: SendCommandWindowIdRoundTrip
 * @tc.desc: Every variant forwards windowId. Only SendCommandSync returns the command result.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionWindowIdIpcTest, SendCommandWindowIdRoundTrip, TestSize.Level1)
{
    const std::string command = R"({"cmd":"click"})";

    const std::vector<WindowIdCommandCase> cases {
        { "SendCommandNode",
            [] { EXPECT_CALL(Manager(), NotifySendCommandPattern(_, _, _, ROUTE_WINDOW_ID))
                     .Times(1); },
            [&](UIContentServiceProxy& proxy) {
                return proxy.SendCommand(5, command, SecurityAuthInfo {}, ROUTE_WINDOW_ID);
            } },
        { "SendCommandSync",
            [] { EXPECT_CALL(Manager(), NotifySendCommandSyncPattern(_, _, _, ROUTE_WINDOW_ID))
                     .WillOnce(Return(12)); },
            [&](UIContentServiceProxy& proxy) {
                return proxy.SendCommandSync(5, command, SecurityAuthInfo {}, ROUTE_WINDOW_ID);
            }, 12 },
        { "SendCommandGlobal",
            [] { EXPECT_CALL(Manager(), SendCommand(_, _, ROUTE_WINDOW_ID))
                     .Times(1); },
            [&](UIContentServiceProxy& proxy) {
                return proxy.SendCommand(command, SecurityAuthInfo {}, ROUTE_WINDOW_ID);
            }, NO_ERROR },
        { "SendCommandNodeWithFinishCallback",
            [] { EXPECT_CALL(Manager(), NotifySendCommandPatternWithResult(_, _, _, _, ROUTE_WINDOW_ID))
                     .Times(1); },
            [&](UIContentServiceProxy& proxy) {
                SendCommandFinishCallback finish = [](const std::string&) {};
                return proxy.SendCommand(5, command, finish, SecurityAuthInfo {}, ROUTE_WINDOW_ID);
            } },
        { "SendCommandGlobalWithFinishCallback",
            [] { EXPECT_CALL(Manager(), SendCommandWithResult(_, _, _, ROUTE_WINDOW_ID))
                     .Times(1); },
            [&](UIContentServiceProxy& proxy) {
                SendCommandFinishCallback finish = [](const std::string&) {};
                return proxy.SendCommand(command, finish, SecurityAuthInfo {}, ROUTE_WINDOW_ID);
            } },
    };

    for (const auto& item : cases) {
        Mock::VerifyAndClearExpectations(&Manager());
        auto stub = std::make_shared<UIContentServiceStubImpl>();
        auto remote = std::make_shared<WindowIdProxyRemote>(stub);
        UIContentServiceProxy proxy { sptr<IRemoteObject>(remote) };
        proxy.report_ = MakeHandlerReportStub(handler_);
        UIContentServiceProxy rejected { sptr<IRemoteObject>(remote) };
        rejected.report_ = MakeHandlerReportStub(handler_);
        MessageParcel::failedWrite = &ROUTE_WINDOW_ID;
        EXPECT_EQ(item.call(rejected), FAILED) << item.name;
        MessageParcel::failedWrite = nullptr;
        item.expect();
        EXPECT_EQ(item.call(proxy), item.expectedResult) << item.name;
        Mock::VerifyAndClearExpectations(&Manager());
    }
}

/**
 * @tc.name: SyncCommandForwardsNegativeWindowId
 * @tc.desc: A negative non-default windowId (-2) reaches the manager unchanged and the
 *           caller receives the existing command handling failure result.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionWindowIdIpcTest, SyncCommandForwardsNegativeWindowId, TestSize.Level1)
{
    constexpr int32_t NEGATIVE_WINDOW_ID = -2;
    auto stub = std::make_shared<UIContentServiceStubImpl>();
    auto remote = std::make_shared<WindowIdProxyRemote>(stub);
    UIContentServiceProxy proxy { sptr<IRemoteObject>(remote) };
    proxy.report_ = std::make_shared<UiReportStub>();
    EXPECT_CALL(Manager(), NotifySendCommandSyncPattern(_, _, _, NEGATIVE_WINDOW_ID))
        .WillOnce(Return(12));
    EXPECT_EQ(proxy.SendCommandSync(5, R"({"cmd":"click"})", SecurityAuthInfo {}, NEGATIVE_WINDOW_ID),
        12);
}

/**
 * @tc.name: DefaultWindowIdReachesManagerAsMinusOne
 * @tc.desc: Calls that omit windowId deliver -1 to the manager.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionWindowIdIpcTest, DefaultWindowIdReachesManagerAsMinusOne, TestSize.Level1)
{
    auto stub = std::make_shared<UIContentServiceStubImpl>();
    auto remote = std::make_shared<WindowIdProxyRemote>(stub);
    UIContentServiceProxy proxy { sptr<IRemoteObject>(remote) };
    proxy.report_ = std::make_shared<UiReportStub>();
    EXPECT_CALL(Manager(), NotifySendCommandPattern(_, _, _, -1)).Times(1);
    EXPECT_EQ(proxy.SendCommand(5, R"({"cmd":"click"})", SecurityAuthInfo {}), NO_ERROR);

    EXPECT_CALL(Manager(), NotifySendCommandSyncPattern(_, _, _, -1)).WillOnce(Return(NO_ERROR));
    EXPECT_EQ(proxy.SendCommandSync(5, R"({"cmd":"click"})", SecurityAuthInfo {}), NO_ERROR);
}

/**
 * @tc.name: UIExtensionPersistentIdWindowIdRoundTrip
 * @tc.desc: The query forwards the trailing windowId: omitted delivers -1, explicit and
 *           negative values reach the process query unchanged, and a write failure fails fast.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionWindowIdIpcTest, UIExtensionPersistentIdWindowIdRoundTrip, TestSize.Level1)
{
    auto stub = std::make_shared<UIContentServiceStubImpl>();
    auto remote = std::make_shared<WindowIdProxyRemote>(stub);
    UIContentServiceProxy proxy { sptr<IRemoteObject>(remote) };
    auto seenWindowId = std::make_shared<int32_t>(-100);
    UiSessionManager::GetInstance()->SaveUIExtensionPersistentIdQuery(
        [seenWindowId](int32_t nodeId, int32_t windowId, int32_t& id) {
            *seenWindowId = windowId;
            id = 321;
            return NO_ERROR;
        });
    int32_t id = 99;
    EXPECT_EQ(proxy.GetUIExtensionPersistentId(10, id), NO_ERROR);
    EXPECT_EQ(id, 321);
    EXPECT_EQ(*seenWindowId, -1);
    EXPECT_EQ(proxy.GetUIExtensionPersistentId(10, id, ROUTE_WINDOW_ID), NO_ERROR);
    EXPECT_EQ(id, 321);
    EXPECT_EQ(*seenWindowId, ROUTE_WINDOW_ID);
    constexpr int32_t NEGATIVE_WINDOW_ID = -2;
    EXPECT_EQ(proxy.GetUIExtensionPersistentId(10, id, NEGATIVE_WINDOW_ID), NO_ERROR);
    EXPECT_EQ(id, 321);
    EXPECT_EQ(*seenWindowId, NEGATIVE_WINDOW_ID);
    MessageParcel::failedWrite = &ROUTE_WINDOW_ID;
    EXPECT_EQ(proxy.GetUIExtensionPersistentId(10, id, ROUTE_WINDOW_ID), FAILED);
    EXPECT_EQ(id, -1);
    MessageParcel::failedWrite = nullptr;
    constexpr int32_t QUERY_NODE_ID = 10;
    MessageParcel::failedWrite = &QUERY_NODE_ID;
    EXPECT_EQ(proxy.GetUIExtensionPersistentId(QUERY_NODE_ID, id, ROUTE_WINDOW_ID), FAILED);
    EXPECT_EQ(id, -1);
    MessageParcel::failedWrite = nullptr;
    UiSessionManager::GetInstance()->SaveUIExtensionPersistentIdQuery(nullptr);
}

/**
 * @tc.name: SendCommandSyncKeepsLegacyErrorCodes
 * @tc.desc: With a routed window found, SendCommandSync still exposes the legacy
 *           error-code space verbatim (EB-4/AC-2.2).
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionWindowIdIpcTest, SendCommandSyncKeepsLegacyErrorCodes, TestSize.Level1)
{
    auto stub = std::make_shared<UIContentServiceStubImpl>();
    auto remote = std::make_shared<WindowIdProxyRemote>(stub);
    UIContentServiceProxy proxy { sptr<IRemoteObject>(remote) };
    for (int32_t legacyCode : { 10, 11, 12, 13 }) {
        Mock::VerifyAndClearExpectations(&Manager());
        EXPECT_CALL(Manager(), NotifySendCommandSyncPattern(_, _, _, ROUTE_WINDOW_ID))
            .WillOnce(Return(legacyCode));
        EXPECT_EQ(proxy.SendCommandSync(5, R"({"cmd":"click"})", SecurityAuthInfo {}, ROUTE_WINDOW_ID),
            legacyCode);
    }
}

/**
 * @tc.name: FinishCallbackReleasedOnFailure
 * @tc.desc: Both command variants deliver structured and empty failure JSON once and remove the timeout.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionWindowIdIpcTest, FinishCallbackReleasedOnFailure, TestSize.Level1)
{
    auto remote = std::make_shared<WindowIdProxyRemote>(std::make_shared<UIContentServiceStubImpl>());
    UIContentServiceProxy proxy { sptr<IRemoteObject>(remote) };
    auto report = MakeHandlerReportStub(handler_);
    proxy.report_ = report;
    const std::vector<std::string> failures {
        R"({"result":"FAILED","errorType":"EXECUTE_FAIL","errorMessage":"Window not found","windowId":4242})", "{}"
    };
    EXPECT_CALL(Manager(), MakeCommandResultCallback(_, _)).Times(4)
        .WillRepeatedly(Invoke([report](int32_t, uint64_t requestId) -> UiSessionManager::CommandResultCallback {
            return [report, requestId](const std::string& data) { report->ReportCommandResult(requestId, data); };
        }));
    UiSessionManager::CommandResultCallback notify;
    EXPECT_CALL(Manager(), NotifySendCommandPatternWithResult(_, _, _, _, ROUTE_WINDOW_ID))
        .Times(2).WillRepeatedly(SaveArg<2>(&notify));
    EXPECT_CALL(Manager(), SendCommandWithResult(_, _, _, ROUTE_WINDOW_ID))
        .Times(2).WillRepeatedly(SaveArg<1>(&notify));
    for (const auto& failure : failures) {
        for (bool node : { true, false }) {
            int count = 0;
            SendCommandFinishCallback finish = [&](const std::string& data) {
                EXPECT_EQ(data, failure);
                ++count;
            };
            notify = nullptr;
            EXPECT_EQ(node ? proxy.SendCommand(5, "{}", finish, {}, ROUTE_WINDOW_ID)
                           : proxy.SendCommand("{}", finish, {}, ROUTE_WINDOW_ID), NO_ERROR);
            ASSERT_TRUE(notify);
            EXPECT_EQ(count, 0);
            notify(failure);
            notify(failure);
            EXPECT_EQ(count, 1);
            EXPECT_EQ(report->sendCommandFinishCallback_, nullptr);
            EXPECT_TRUE(handler_->tasks_.empty());
        }
    }
}

/**
 * @tc.name: MissingResultChannelRejectsRoutedCommand
 * @tc.desc: Neither callback overload dispatches a command when the result channel is missing.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionWindowIdIpcTest, MissingResultChannelRejectsRoutedCommand, TestSize.Level1)
{
    auto remote = std::make_shared<WindowIdProxyRemote>(std::make_shared<UIContentServiceStubImpl>());
    UIContentServiceProxy proxy { sptr<IRemoteObject>(remote) };
    proxy.report_ = MakeHandlerReportStub(handler_);
    EXPECT_CALL(Manager(), MakeCommandResultCallback(_, _)).Times(2)
        .WillRepeatedly(Return(UiSessionManager::CommandResultCallback {}));
    EXPECT_CALL(Manager(), NotifySendCommandPatternWithResult(_, _, _, _, _)).Times(0);
    EXPECT_CALL(Manager(), SendCommandWithResult(_, _, _, _)).Times(0);
    SendCommandFinishCallback finish = [](const std::string&) { FAIL() << "unexpected callback"; };
    EXPECT_EQ(proxy.SendCommand(5, "{}", finish, {}, ROUTE_WINDOW_ID), REPLY_ERROR);
    EXPECT_EQ(proxy.SendCommand("{}", finish, {}, ROUTE_WINDOW_ID), REPLY_ERROR);
    EXPECT_TRUE(handler_->tasks_.empty());
    EXPECT_EQ(proxy.report_->sendCommandFinishCallback_, nullptr);
}

/**
 * @tc.name: InspectorTreeWindowIdEncodePosition
 * @tc.desc: The proxy keeps the tree callback until the final report and ignores any reply payload.
 * @tc.type: FUNC
 */
HWTEST_F(UiSessionWindowIdIpcTest, InspectorTreeWindowIdEncodePosition, TestSize.Level1)
{
    class InspectorEncodeRemote final : public IRemoteObject {
    public:
        int32_t SendRequest(uint32_t code, MessageParcel& data, MessageParcel& reply,
            MessageOption& option) override
        {
            EXPECT_EQ(data.ReadInterfaceToken(), u"ohos.ace.UIContentService");
            // The mock skips the config payload, leaving the trailing windowId next.
            int32_t windowId = 0;
            EXPECT_TRUE(data.ReadInt32(windowId));
            EXPECT_EQ(windowId, ROUTE_WINDOW_ID);
            reply.WriteInt32(FAILED);
            return NO_ERROR;
        }
    };
    auto report = MakeHandlerReportStub(handler_);
    const std::string failure = R"({"result":1,"error":"COLLECTION_FAILED",)"
                                R"("reason":"WINDOW_NOT_FOUND","windowId":4242})";
    for (bool visible : { false, true }) {
        auto remote = std::make_shared<InspectorEncodeRemote>();
        UIContentServiceProxy proxy { sptr<IRemoteObject>(remote) };
        proxy.report_ = report;
        int count = 0;
        auto callback = [&](std::string data, int32_t part, bool last) {
            EXPECT_EQ(data, failure);
            EXPECT_EQ(part, 1);
            EXPECT_TRUE(last);
            ++count;
        };
        EXPECT_EQ(visible ? proxy.GetVisibleInspectorTree(callback, MakeConfig(), 1000, ROUTE_WINDOW_ID)
                          : proxy.GetInspectorTree(callback, MakeConfig(), 1000, ROUTE_WINDOW_ID), NO_ERROR);
        EXPECT_EQ(count, 0);
        report->ReportInspectorTreeValue(failure, 1, true);
        EXPECT_EQ(count, 1);
        EXPECT_EQ(report->inspectorTreeCallback_, nullptr);
        EXPECT_TRUE(handler_->tasks_.empty());
    }
}

HWTEST_F(UiSessionWindowIdIpcTest, WindowAcceptanceAndRejection, TestSize.Level1)
{
    class Remote final : public IRemoteObject {
    public:
        int32_t SendRequest(uint32_t code, MessageParcel&, MessageParcel& reply, MessageOption& option) override
        {
            reply.WriteInt32(NO_ERROR);
            return NO_ERROR;
        }
    };
    auto remote = std::make_shared<Remote>();
    UIContentServiceProxy proxy { sptr<IRemoteObject>(remote) };
    auto callback = [](std::string, int32_t, bool) {};
    for (bool visible : { false, true }) {
        proxy.report_ = MakeHandlerReportStub(handler_);
        auto query = [&] {
            return visible ? proxy.GetVisibleInspectorTree(callback, MakeConfig(), 1000, ROUTE_WINDOW_ID)
                           : proxy.GetInspectorTree(callback, MakeConfig(), 1000, ROUTE_WINDOW_ID);
        };
        MessageParcel::failedWrite = &ROUTE_WINDOW_ID;
        EXPECT_EQ(query(), FAILED);
        MessageParcel::failedWrite = nullptr;
        EXPECT_EQ(query(), NO_ERROR);
    }
}

} // namespace OHOS::Ace
