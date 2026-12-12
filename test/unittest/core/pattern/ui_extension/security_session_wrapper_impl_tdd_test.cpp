/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include <limits>

#include "gtest/gtest.h"

#include "base/memory/ace_type.h"

#define private public
#define protected public
#include "session/host/include/extension_session.h"
#include "session/host/include/session.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "accessibility_event_info.h"
#include "string_wrapper.h"
#include "transaction/rs_transaction.h"
#include "wm/data_handler_interface.h"

#include "adapter/ohos/entrance/ace_container.h"
#include "adapter/ohos/entrance/mmi_event_convertor.h"
#include "adapter/ohos/osal/want_wrap_ohos.h"
#include "base/error/error_code.h"
#include "core/common/container.h"
#include "core/components_ng/pattern/ui_extension/security_ui_extension_component/security_session_wrapper_impl.h"
#include "core/components_ng/pattern/ui_extension/security_ui_extension_component/security_ui_extension_pattern.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_config.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_hub.h"
#include "test/unittest/core/pattern/ui_extension/mock/mock_data_handler.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr char OCCUPIED_AREA_CHANGE_KEY_TDD[] = "ability.want.params.IsNotifyOccupiedAreaChange";

// Records the arguments of the session rect update triggered by the session wrapper.
struct TddSecurityRectRecord {
    bool called = false;
    Rosen::WSRect rect;
    Rosen::SizeChangeReason reason = Rosen::SizeChangeReason::UNDEFINED;
    std::string updateReason;
    std::map<Rosen::AvoidAreaType, Rosen::AvoidArea> avoidAreas;

    void Reset()
    {
        called = false;
        rect = {};
        reason = Rosen::SizeChangeReason::UNDEFINED;
        updateReason.clear();
        avoidAreas.clear();
    }
};
TddSecurityRectRecord g_tddSecurityRectRecord;

class TddSecurityRectSession : public Rosen::ExtensionSession {
public:
    explicit TddSecurityRectSession(const Rosen::SessionInfo& info) : ExtensionSession(info) {}

    Rosen::WSError UpdateRectWithLayoutInfo(const Rosen::WSRect& rect, Rosen::SizeChangeReason reason,
        const std::string& updateReason, const std::shared_ptr<Rosen::RSTransaction>& rsTransaction,
        const std::map<Rosen::AvoidAreaType, Rosen::AvoidArea>& avoidAreas, bool registerCallback) override
    {
        g_tddSecurityRectRecord.called = true;
        g_tddSecurityRectRecord.rect = rect;
        g_tddSecurityRectRecord.reason = reason;
        g_tddSecurityRectRecord.updateReason = updateReason;
        g_tddSecurityRectRecord.avoidAreas = avoidAreas;
        return Rosen::WSError::WS_OK;
    }
};

// The session wrapper only holds a weak reference to its host pattern, so the test has to keep
// the node (and with it the pattern) alive for the whole case.
struct TddSecurityHost {
    RefPtr<FrameNode> node;
    RefPtr<SecurityUIExtensionPattern> pattern;
    RefPtr<SecuritySessionWrapperImpl> wrapper;
};

TddSecurityHost MakeSecurityHost(
    bool isTransferringCaller = false, SessionType sessionType = SessionType::SECURITY_UI_EXTENSION_ABILITY)
{
    TddSecurityHost host;
    host.node = FrameNode::GetOrCreateFrameNode(V2::UI_EXTENSION_COMPONENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<SecurityUIExtensionPattern>(); });
    host.pattern = host.node->GetPattern<SecurityUIExtensionPattern>();
    host.wrapper = AceType::MakeRefPtr<SecuritySessionWrapperImpl>(
        AceType::WeakClaim(AceType::RawPtr(host.pattern)), host.pattern->instanceId_, isTransferringCaller,
        sessionType);
    host.wrapper->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    return host;
}

void AttachSecuritySession(const TddSecurityHost& host, int32_t persistentId = 0)
{
    Rosen::SessionInfo sessionInfo;
    host.wrapper->session_ = new Rosen::ExtensionSession(sessionInfo);
    // The host pattern has no session wrapper attached, so its session id is always 0.
    host.wrapper->session_->persistentId_ = persistentId;
}

// The mock session of this test target hands out a MockDataHandler, a test may read back the
// consumer callback and inject results through it.
std::shared_ptr<Rosen::MockDataHandler> GetMockDataHandler(const TddSecurityHost& host)
{
    auto dataHandler = host.wrapper->session_->GetExtensionDataHandler();
    return std::static_pointer_cast<Rosen::MockDataHandler>(dataHandler);
}

struct SecurityErrorRecorder {
    int32_t code = 0;
    int32_t count = 0;
    std::string name;
    std::string message;

    void Listen(const RefPtr<SecurityUIExtensionPattern>& pattern)
    {
        pattern->SetOnErrorCallback([this](int32_t errorCode, const std::string& errorName,
                                    const std::string& errorMessage) {
            code = errorCode;
            name = errorName;
            message = errorMessage;
            count++;
        });
    }
};
} // namespace

class SecuritySessionWrapperImplTddTest : public testing::Test {
public:
    void SetUp() override
    {
        // The mock session hands out one shared data handler, every test starts with its default results.
        Rosen::SessionInfo sessionInfo;
        auto session = sptr<Rosen::ExtensionSession>::MakeSptr(sessionInfo);
        auto dataHandler = std::static_pointer_cast<Rosen::MockDataHandler>(session->GetExtensionDataHandler());
        ASSERT_NE(dataHandler, nullptr);
        dataHandler->sendResult = Rosen::DataHandlerErr::OK;
        dataHandler->registerResult = Rosen::DataHandlerErr::OK;
        dataHandler->consumerCallback = nullptr;
    }

    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
        MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
        MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    }

    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
};

/**
 * @tc.name: SecuritySessionWrapperImplTddCreateSession001
 * @tc.desc: CreateSession reports FORBID_CASCADE for a session type other than the security UIExtension.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddCreateSession001, TestSize.Level1)
{
    auto host = MakeSecurityHost(false, SessionType::UI_EXTENSION_ABILITY);
    SecurityErrorRecorder error;
    error.Listen(host.pattern);
    AAFwk::Want want;
    SessionConfig config;

    host.wrapper->CreateSession(want, config);

    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_FORBID_CASCADE);
    EXPECT_EQ(error.name, "extension_pulling_up_fail");
    EXPECT_EQ(host.wrapper->session_, nullptr);
    EXPECT_EQ(host.wrapper->lifecycleListener_, nullptr);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddCreateSession002
 * @tc.desc: CreateSession returns early without a host pattern or without a container.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddCreateSession002, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AAFwk::Want want;
    SessionConfig config;

    host.wrapper->hostPattern_ = nullptr;
    host.wrapper->CreateSession(want, config);
    EXPECT_EQ(host.wrapper->session_, nullptr);
    EXPECT_EQ(host.wrapper->customWant_, nullptr);

    // Mock container -2 does not exist.
    host.wrapper->hostPattern_ = host.pattern;
    host.wrapper->instanceId_ = -2;
    host.wrapper->CreateSession(want, config);
    EXPECT_EQ(host.wrapper->session_, nullptr);
    EXPECT_EQ(host.wrapper->customWant_, nullptr);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddCreateSession003
 * @tc.desc: CreateSession succeeds, honors the occupied area flag of the want and registers the lifecycle
 *           listener and the error callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddCreateSession003, TestSize.Level1)
{
    auto host = MakeSecurityHost(true);
    AAFwk::Want want;
    want.SetParam(OCCUPIED_AREA_CHANGE_KEY_TDD, false);
    SessionConfig config;

    host.wrapper->CreateSession(want, config);

    ASSERT_NE(host.wrapper->session_, nullptr);
    EXPECT_TRUE(host.wrapper->IsSessionValid());
    EXPECT_EQ(host.wrapper->GetSessionId(), host.wrapper->session_->GetPersistentId());
    EXPECT_NE(host.wrapper->lifecycleListener_, nullptr);
    EXPECT_NE(host.wrapper->foregroundCallback_, nullptr);
    EXPECT_NE(host.wrapper->backgroundCallback_, nullptr);
    EXPECT_NE(host.wrapper->destructionCallback_, nullptr);
    EXPECT_FALSE(host.wrapper->isNotifyOccupiedAreaChange_);
    ASSERT_NE(host.wrapper->customWant_, nullptr);
    EXPECT_EQ(host.wrapper->GetWant(), host.wrapper->customWant_);
    EXPECT_EQ(host.wrapper->platformId_, host.pattern->GetUiExtensionId());
    EXPECT_EQ(host.wrapper->GetPatternInstanceId(), host.pattern->instanceId_);
    const auto& sessionInfo = host.wrapper->session_->GetSessionInfo();
    EXPECT_EQ(sessionInfo.brandColorStr_, host.pattern->GetBrandColorStr());
    EXPECT_EQ(sessionInfo.uiExtensionUsage_, static_cast<uint32_t>(config.uiExtensionUsage));
    EXPECT_EQ(sessionInfo.isAsyncModalBinding_, config.isAsyncModalBinding);

    // Without the want parameter the occupied area changes are notified.
    AttachSecuritySession(host);
    AAFwk::Want wantWithDefault;
    host.wrapper->CreateSession(wantWithDefault, config);
    ASSERT_NE(host.wrapper->session_, nullptr);
    EXPECT_TRUE(host.wrapper->isNotifyOccupiedAreaChange_);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddLifecycleListener001
 * @tc.desc: The lifecycle listener forwards the provider events to the session wrapper.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddLifecycleListener001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AAFwk::Want want;
    SessionConfig config;
    host.wrapper->CreateSession(want, config);
    ASSERT_NE(host.wrapper->session_, nullptr);
    ASSERT_NE(host.wrapper->lifecycleListener_, nullptr);
    // The pattern id and the session id match, so every forwarded event is accepted.
    host.wrapper->session_->persistentId_ = 0;
    auto listener = host.wrapper->lifecycleListener_;
    auto eventHub = AceType::MakeRefPtr<UIExtensionHub>();
    host.node->eventHub_ = eventHub;
    SecurityErrorRecorder error;
    error.Listen(host.pattern);
    int32_t terminatedCode = -1;
    eventHub->SetOnTerminatedCallback([&terminatedCode](int32_t code, const RefPtr<WantWrap>& wantWrap) {
        terminatedCode = code;
    });

    listener->OnActivation();
    listener->OnForeground();
    listener->OnBackground();
    listener->OnConnect();
    EXPECT_EQ(error.count, 0);

    // A normal disconnect reports onTerminated with code 0, the provider died reports an error.
    listener->OnDisconnect();
    EXPECT_EQ(terminatedCode, 0);
    EXPECT_EQ(error.count, 0);
    listener->OnExtensionDied();
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_EXITED_ABNORMALLY);
    EXPECT_EQ(error.name, "extension_exit_abnormally");

    // The state is DESTRUCTION now, onTerminated is not reported again.
    listener->OnDisconnect();
    EXPECT_EQ(terminatedCode, 0);

    listener->OnExtensionTimeout(ERROR_CODE_UIEXTENSION_TRANSPARENT);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_TRANSPARENT);
    EXPECT_EQ(error.name, "extension_node_transparent");
    listener->OnExtensionDetachToDisplay();
    listener->OnAccessibilityEvent(Accessibility::AccessibilityEventInfo(), 1);
    EXPECT_EQ(error.count, 2);

    // The listener outlives its session wrapper, the weak reference upgrade fails.
    host.wrapper = nullptr;
    listener->OnConnect();
    listener->OnDisconnect();
    listener->OnExtensionDied();
    listener->OnExtensionTimeout(ERROR_CODE_UIEXTENSION_TRANSPARENT);
    listener->OnExtensionDetachToDisplay();
    listener->OnAccessibilityEvent(Accessibility::AccessibilityEventInfo(), 1);
    EXPECT_EQ(error.count, 2);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddLifecycleListener002
 * @tc.desc: Lifecycle events are dropped when the session id differs from the host pattern session id.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddLifecycleListener002, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AAFwk::Want want;
    SessionConfig config;
    host.wrapper->CreateSession(want, config);
    ASSERT_NE(host.wrapper->lifecycleListener_, nullptr);
    auto listener = host.wrapper->lifecycleListener_;
    auto eventHub = AceType::MakeRefPtr<UIExtensionHub>();
    host.node->eventHub_ = eventHub;
    SecurityErrorRecorder error;
    error.Listen(host.pattern);
    int32_t terminatedCode = -1;
    eventHub->SetOnTerminatedCallback([&terminatedCode](int32_t code, const RefPtr<WantWrap>& wantWrap) {
        terminatedCode = code;
    });

    // The created session has a real persistent id, the host pattern still reports 0.
    ASSERT_NE(host.wrapper->GetSessionId(), host.pattern->GetSessionId());
    listener->OnDisconnect();
    listener->OnExtensionDied();
    listener->OnExtensionTimeout(ERROR_CODE_UIEXTENSION_LIFECYCLE_TIMEOUT);
    listener->OnExtensionDetachToDisplay();
    EXPECT_EQ(terminatedCode, -1);
    EXPECT_EQ(error.count, 0);
    // OnConnect only logs a mismatch.
    EXPECT_NO_FATAL_FAILURE(listener->OnConnect());
}

/**
 * @tc.name: SecuritySessionWrapperImplTddCallbacks001
 * @tc.desc: The foreground, background and destruction callbacks report the matching failure codes.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddCallbacks001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host);
    host.wrapper->InitAllCallback();
    ASSERT_NE(host.wrapper->foregroundCallback_, nullptr);
    ASSERT_NE(host.wrapper->backgroundCallback_, nullptr);
    ASSERT_NE(host.wrapper->destructionCallback_, nullptr);
    SecurityErrorRecorder error;
    error.Listen(host.pattern);

    host.wrapper->foregroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING, 0);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_FOREGROUND_FAILED);
    EXPECT_EQ(error.name, "start_ability_fail");
    host.wrapper->backgroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_BACKGROUND_FAILED);
    EXPECT_EQ(error.name, "background_fail");
    host.wrapper->destructionCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_DESTRUCTION_FAILED);
    EXPECT_EQ(error.name, "terminate_fail");
    EXPECT_EQ(error.count, 3);

    // WS_OK reports no error.
    host.wrapper->foregroundCallback_(OHOS::Rosen::WSError::WS_OK, 0);
    host.wrapper->backgroundCallback_(OHOS::Rosen::WSError::WS_OK);
    host.wrapper->destructionCallback_(OHOS::Rosen::WSError::WS_OK);
    EXPECT_EQ(error.count, 3);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddCallbacks002
 * @tc.desc: Session callbacks stop when the host pattern is gone or reports another session id.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddCallbacks002, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host, 1);
    ASSERT_NE(host.wrapper->GetSessionId(), host.pattern->GetSessionId());
    host.wrapper->InitAllCallback();
    auto sessionCallbacks = host.wrapper->session_->GetExtensionSessionEventCallback();
    ASSERT_NE(sessionCallbacks, nullptr);
    SecurityErrorRecorder error;
    error.Listen(host.pattern);
    AAFwk::Want want;
    AAFwk::WantParams params;

    // The session id differs from the host pattern session id.
    EXPECT_NO_FATAL_FAILURE(host.wrapper->foregroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING, 0));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->backgroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->destructionCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING));
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->transferAbilityResultFunc_(0, want));
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->transferExtensionDataFunc_(params));
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyRemoteReadyFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifySyncOnFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyAsyncOnFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyBindModalFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyExtensionEventFunc_(0));
    EXPECT_EQ(error.count, 0);

    // The host pattern is gone.
    host.wrapper->hostPattern_ = nullptr;
    host.wrapper->InitAllCallback();
    sessionCallbacks = host.wrapper->session_->GetExtensionSessionEventCallback();
    ASSERT_NE(sessionCallbacks, nullptr);
    EXPECT_NO_FATAL_FAILURE(host.wrapper->foregroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING, 0));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->backgroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->destructionCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING));
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->transferAbilityResultFunc_(0, want));
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->transferExtensionDataFunc_(params));
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyRemoteReadyFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifySyncOnFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyAsyncOnFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyBindModalFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyExtensionEventFunc_(0));
    EXPECT_EQ(error.count, 0);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddCallbacks003
 * @tc.desc: Session callbacks deliver the provider data to the host pattern.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddCallbacks003, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host);
    host.wrapper->InitAllCallback();
    auto sessionCallbacks = host.wrapper->session_->GetExtensionSessionEventCallback();
    ASSERT_NE(sessionCallbacks, nullptr);
    auto eventHub = AceType::MakeRefPtr<UIExtensionHub>();
    host.node->eventHub_ = eventHub;
    int32_t terminatedCode = -1;
    int32_t terminatedKey = -1;
    eventHub->SetOnTerminatedCallback([&terminatedCode, &terminatedKey](
        int32_t code, const RefPtr<WantWrap>& wantWrap) {
        terminatedCode = code;
        auto wantWrapOhos = AceType::DynamicCast<WantWrapOhos>(wantWrap);
        terminatedKey = wantWrapOhos ? wantWrapOhos->GetWant().GetIntParam("tdd.key", -1) : -2;
    });
    int32_t receiveCount = 0;
    std::string receiveValue;
    eventHub->SetOnReceiveCallback([&receiveCount, &receiveValue](const AAFwk::WantParams& wantParams) {
        receiveCount++;
        AAFwk::Want want;
        want.SetParams(wantParams);
        receiveValue = want.GetStringParam("tdd.key");
    });
    int32_t remoteReadyCount = 0;
    eventHub->SetOnRemoteReadyCallback(
        [&remoteReadyCount](const RefPtr<SecurityUIExtensionProxy>& proxy) { remoteReadyCount++; });
    int32_t syncCount = 0;
    int32_t asyncCount = 0;
    host.pattern->SetSyncCallbacks(std::list<std::function<void(const RefPtr<SecurityUIExtensionProxy>&)>> {
        [&syncCount](const RefPtr<SecurityUIExtensionProxy>& proxy) { syncCount++; } });
    host.pattern->SetAsyncCallbacks(std::list<std::function<void(const RefPtr<SecurityUIExtensionProxy>&)>> {
        [&asyncCount](const RefPtr<SecurityUIExtensionProxy>& proxy) { asyncCount++; } });

    AAFwk::Want want;
    want.SetParam("tdd.key", 12);
    AAFwk::WantParams params;
    params.SetParam("tdd.key", AAFwk::String::Box("tdd.value"));
    sessionCallbacks->transferAbilityResultFunc_(77, want);
    EXPECT_EQ(terminatedCode, 77);
    EXPECT_EQ(terminatedKey, 12);
    sessionCallbacks->transferExtensionDataFunc_(params);
    EXPECT_EQ(receiveCount, 1);
    EXPECT_EQ(receiveValue, "tdd.value");
    sessionCallbacks->notifyRemoteReadyFunc_();
    EXPECT_EQ(remoteReadyCount, 1);
    sessionCallbacks->notifySyncOnFunc_();
    EXPECT_EQ(syncCount, 1);
    sessionCallbacks->notifyAsyncOnFunc_();
    EXPECT_EQ(asyncCount, 1);
    // The security UIExtension has no bind modal handling, an unknown event id is ignored.
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyBindModalFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyExtensionEventFunc_(100));
}

/**
 * @tc.name: SecuritySessionWrapperImplTddCallbacks004
 * @tc.desc: notifyGetAvoidAreaByTypeFunc_ resolves the container by the instance id captured at init time.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddCallbacks004, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host);
    Rosen::AvoidArea avoidArea;
    avoidArea.topRect_ = { 0, 120, 720, 60 };

    host.wrapper->InitAllCallback();
    auto sessionCallbacks = host.wrapper->session_->GetExtensionSessionEventCallback();
    ASSERT_NE(sessionCallbacks, nullptr);
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyGetAvoidAreaByTypeFunc_(Rosen::AvoidAreaType::TYPE_SYSTEM, 12));

    // Mock container -2 does not exist, a default avoid area is returned.
    host.wrapper->instanceId_ = -2;
    host.wrapper->InitAllCallback();
    auto retAvoidArea = sessionCallbacks->notifyGetAvoidAreaByTypeFunc_(Rosen::AvoidAreaType::TYPE_SYSTEM, 12);
    EXPECT_EQ(retAvoidArea.topRect_.posX_, Rosen::AvoidArea().topRect_.posX_);
    EXPECT_EQ(retAvoidArea.topRect_.height_, Rosen::AvoidArea().topRect_.height_);

    // Without a task executor the callbacks are still installed, invoking them is up to the provider.
    host.wrapper->taskExecutor_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->InitAllCallback());
}

/**
 * @tc.name: SecuritySessionWrapperImplTddWant001
 * @tc.desc: UpdateWantPtr merges the extension config of the container into the want.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddWant001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    auto wantPtr = std::make_shared<AAFwk::Want>();
    wantPtr->SetParam("tdd.key", std::string("tdd.value"));

    host.wrapper->UpdateWantPtr(wantPtr);

    ASSERT_NE(wantPtr, nullptr);
    EXPECT_TRUE(wantPtr->HasParameter("ohos.system.window.uiextension.params"));
    EXPECT_EQ(wantPtr->GetStringParam("tdd.key"), "tdd.value");

    // A null want is ignored, a missing container leaves the want untouched.
    std::shared_ptr<AAFwk::Want> nullWant;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateWantPtr(nullWant));
    host.wrapper->instanceId_ = -2;
    host.wrapper->UpdateWantPtr(wantPtr);
    EXPECT_EQ(wantPtr->GetStringParam("tdd.key"), "tdd.value");
}

/**
 * @tc.name: SecuritySessionWrapperImplTddParent001
 * @tc.desc: Parent updates return early without a session, container, pipeline or host pattern.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddParent001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AAFwk::Want want;
    SessionConfig config;

    // The container of the mock has no pipeline context.
    host.wrapper->CreateSession(want, config);
    ASSERT_NE(host.wrapper->session_, nullptr);
    EXPECT_EQ(host.wrapper->GetCallerPersistentId(), 0);
    EXPECT_EQ(host.wrapper->GetWindowSceneId(), 0);
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateExtensionParent(100, 200));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyExtensionParentChanged());
    host.wrapper->instanceId_ = 3;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyExtensionParentChanged());
    EXPECT_EQ(host.wrapper->windowSceneId_, std::numeric_limits<uint32_t>::max());
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateWindowSceneId());

    // Missing prerequisites.
    host.wrapper->instanceId_ = -2;
    EXPECT_EQ(host.wrapper->GetCallerPersistentId(), 0);
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateExtensionParent(1, 2));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyExtensionParentChanged());
    host.wrapper->UpdateWindowSceneId();
    host.wrapper->instanceId_ = 1;
    host.wrapper->hostPattern_ = nullptr;
    EXPECT_EQ(host.wrapper->GetCallerPersistentId(), 0);
    EXPECT_EQ(host.wrapper->GetWindowSceneId(), 0);
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateExtensionParent(1, 2));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyExtensionParentChanged());
    host.wrapper->hostPattern_ = host.pattern;
    auto session = host.wrapper->session_;
    host.wrapper->session_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateExtensionParent(1, 2));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyExtensionParentChanged());
    host.wrapper->UpdateWindowSceneId();
    EXPECT_EQ(host.wrapper->GetCallerPersistentId(), 0);
    host.wrapper->session_ = session;
}

/**
 * @tc.name: SecuritySessionWrapperImplTddInstanceId001
 * @tc.desc: UpdateInstanceId tracks the pattern instance id and notifies the provider about the new parent.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddInstanceId001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host);
    AAFwk::Want want;
    host.wrapper->customWant_ = std::make_shared<AAFwk::Want>(want);
    ASSERT_NE(host.pattern, nullptr);

    // The instance id did not change.
    int32_t patternInstanceId = host.wrapper->patternInstanceId_;
    host.wrapper->UpdateInstanceId(patternInstanceId);
    EXPECT_EQ(host.wrapper->GetPatternInstanceId(), patternInstanceId);

    // With a valid session the provider is informed about the parent.
    host.wrapper->UpdateInstanceId(300);
    EXPECT_EQ(host.wrapper->GetPatternInstanceId(), 300);
    EXPECT_NE(host.wrapper->instanceId_, 300);
    EXPECT_EQ(host.wrapper->GetInstanceIdFromHost(), host.pattern->GetInstanceIdFromHost());

    // Without a session only the pattern instance id is updated.
    host.wrapper->session_ = nullptr;
    host.wrapper->UpdateInstanceId(301);
    EXPECT_EQ(host.wrapper->GetPatternInstanceId(), 301);

    host.wrapper->hostPattern_ = nullptr;
    EXPECT_EQ(host.wrapper->GetInstanceIdFromHost(), INSTANCE_ID_UNDEFINED);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddEvents001
 * @tc.desc: Key, pointer and focus events report their result by session state.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddEvents001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    auto keyEvent = std::make_shared<OHOS::MMI::KeyEvent>(7);
    auto pointerEvent = std::make_shared<OHOS::MMI::PointerEvent>(8);

    EXPECT_FALSE(host.wrapper->NotifyFocusEventSync(true));
    EXPECT_FALSE(host.wrapper->NotifyFocusStateSync(true));
    EXPECT_FALSE(host.wrapper->NotifyBackPressedSync());
    EXPECT_FALSE(host.wrapper->NotifyPointerEventSync(pointerEvent));
    EXPECT_FALSE(host.wrapper->NotifyKeyEventSync(keyEvent, false));
    EXPECT_FALSE(host.wrapper->NotifyKeyEventAsync(keyEvent, false));
    EXPECT_FALSE(host.wrapper->NotifyAxisEventSync(nullptr));
    EXPECT_FALSE(host.wrapper->NotifyFocusEventAsync(true));
    EXPECT_FALSE(host.wrapper->NotifyFocusStateAsync(true));
    EXPECT_FALSE(host.wrapper->NotifyBackPressedAsync());
    EXPECT_FALSE(host.wrapper->NotifyPointerEventAsync(pointerEvent));
    EXPECT_FALSE(host.wrapper->NotifyKeyEventAsync(keyEvent));
    EXPECT_FALSE(host.wrapper->NotifyAxisEventAsync(nullptr));

    AttachSecuritySession(host);
    EXPECT_TRUE(host.wrapper->NotifyFocusEventAsync(true));
    EXPECT_TRUE(host.wrapper->NotifyFocusEventAsync(false));
    EXPECT_TRUE(host.wrapper->NotifyFocusStateAsync(true));
    EXPECT_TRUE(host.wrapper->NotifyFocusStateAsync(false));
    EXPECT_TRUE(host.wrapper->NotifyKeyEventAsync(keyEvent, true));
    // The security UIExtension does not forward these events, false is reported.
    EXPECT_FALSE(host.wrapper->NotifyPointerEventAsync(pointerEvent));
    EXPECT_FALSE(host.wrapper->NotifyKeyEventAsync(keyEvent));
    EXPECT_FALSE(host.wrapper->NotifyBackPressedAsync());
    EXPECT_FALSE(host.wrapper->NotifyAxisEventAsync(nullptr));
    EXPECT_FALSE(host.wrapper->NotifyPointerEventSync(pointerEvent));
    EXPECT_FALSE(host.wrapper->NotifyAxisEventSync(nullptr));
}

/**
 * @tc.name: SecuritySessionWrapperImplTddEvents002
 * @tc.desc: NotifyKeyEventSync reports an event timeout for a pre-IME key event when the host pattern is alive.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddEvents002, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host);
    SecurityErrorRecorder error;
    error.Listen(host.pattern);
    auto keyEvent = std::make_shared<OHOS::MMI::KeyEvent>(9);

    // The mock session of this target reports a timeout for pre-IME events.
    EXPECT_FALSE(host.wrapper->NotifyKeyEventSync(keyEvent, true));
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_EVENT_TIMEOUT);
    EXPECT_EQ(error.name, "handle_event_timeout");
    EXPECT_EQ(error.message, "the extension ability has timed out processing the key event.");

    // Without the host pattern no error is reported.
    host.wrapper->hostPattern_ = nullptr;
    EXPECT_FALSE(host.wrapper->NotifyKeyEventSync(keyEvent, true));
    EXPECT_EQ(error.count, 1);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddLifecycle001
 * @tc.desc: NotifyForeground, NotifyBackground and NotifyDestroy move the callbacks into the request when a
 *           session exists.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddLifecycle001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    // Without a session InitAllCallback installs nothing and the lifecycle requests have nothing to move.
    host.wrapper->InitAllCallback();
    EXPECT_EQ(host.wrapper->foregroundCallback_, nullptr);
    host.wrapper->NotifyForeground();
    host.wrapper->NotifyBackground(true);
    host.wrapper->NotifyDestroy(true);
    EXPECT_EQ(host.wrapper->foregroundCallback_, nullptr);
    EXPECT_EQ(host.wrapper->backgroundCallback_, nullptr);
    EXPECT_EQ(host.wrapper->destructionCallback_, nullptr);

    AttachSecuritySession(host);
    host.wrapper->InitAllCallback();
    ASSERT_NE(host.wrapper->foregroundCallback_, nullptr);
    ASSERT_NE(host.wrapper->backgroundCallback_, nullptr);
    ASSERT_NE(host.wrapper->destructionCallback_, nullptr);

    host.wrapper->NotifyForeground();
    EXPECT_EQ(host.wrapper->foregroundCallback_, nullptr);
    host.wrapper->NotifyBackground(true);
    EXPECT_EQ(host.wrapper->backgroundCallback_, nullptr);
    host.wrapper->NotifyDestroy(true);
    EXPECT_EQ(host.wrapper->destructionCallback_, nullptr);
    host.wrapper->NotifyBackground(false);
    host.wrapper->NotifyDestroy(false);
    host.wrapper->NotifyCreate();
    host.wrapper->NotifyConfigurationUpdate();
    EXPECT_NO_FATAL_FAILURE(host.wrapper->OnAccessibilityEvent(Accessibility::AccessibilityEventInfo(), 1));
}

/**
 * @tc.name: SecuritySessionWrapperImplTddProviderEvents001
 * @tc.desc: OnDisconnect reports the abnormal exit or fires onTerminated.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddProviderEvents001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host);
    auto eventHub = AceType::MakeRefPtr<UIExtensionHub>();
    host.node->eventHub_ = eventHub;
    SecurityErrorRecorder error;
    error.Listen(host.pattern);
    int32_t terminatedCode = -1;
    eventHub->SetOnTerminatedCallback([&terminatedCode](int32_t code, const RefPtr<WantWrap>& wantWrap) {
        terminatedCode = code;
    });

    host.wrapper->OnDisconnect(true);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_EXITED_ABNORMALLY);
    EXPECT_EQ(error.name, "extension_exit_abnormally");
    EXPECT_EQ(terminatedCode, -1);

    host.wrapper->OnDisconnect(false);
    EXPECT_EQ(terminatedCode, 0);
    EXPECT_EQ(error.count, 1);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddProviderEvents002
 * @tc.desc: OnExtensionTimeout reports the transparent error or the lifecycle timeout by the error code.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddProviderEvents002, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host);
    SecurityErrorRecorder error;
    error.Listen(host.pattern);

    host.wrapper->OnExtensionTimeout(ERROR_CODE_UIEXTENSION_TRANSPARENT);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_TRANSPARENT);
    EXPECT_EQ(error.name, "extension_node_transparent");
    EXPECT_EQ(error.message, "the extension ability has transparent node.");

    host.wrapper->OnExtensionTimeout(ERROR_CODE_UIEXTENSION_TRANSPARENT + 1);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_LIFECYCLE_TIMEOUT);
    EXPECT_EQ(error.name, "extension_lifecycle_timeout");
    EXPECT_EQ(error.message, "the lifecycle of extension ability is timeout, please check AMS log.");
}

/**
 * @tc.name: SecuritySessionWrapperImplTddProviderEvents003
 * @tc.desc: OnConnect stops when the session was released before the posted task ran.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddProviderEvents003, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host, 1);
    ASSERT_NE(host.wrapper->GetSessionId(), host.pattern->GetSessionId());
    SecurityErrorRecorder error;
    error.Listen(host.pattern);

    // A differing session id stops OnDisconnect and OnExtensionDetachToDisplay.
    EXPECT_NO_FATAL_FAILURE(host.wrapper->OnDisconnect(true));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->OnExtensionDetachToDisplay());
    EXPECT_EQ(error.count, 0);
    // OnConnect and OnExtensionTimeout only log or report for a matching session id.
    EXPECT_NO_FATAL_FAILURE(host.wrapper->OnConnect());
    EXPECT_NO_FATAL_FAILURE(host.wrapper->OnAccessibilityEvent(Accessibility::AccessibilityEventInfo(), 1));

    // Without a session OnConnect has nothing to attach to the window scene.
    host.wrapper->session_ = nullptr;
    host.wrapper->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    EXPECT_NO_FATAL_FAILURE(host.wrapper->OnConnect());
}

/**
 * @tc.name: SecuritySessionWrapperImplTddSession001
 * @tc.desc: Session related entry points return early without a session and work with a session.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddSession001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AAFwk::WantParams params;
    AAFwk::WantParams replyParams;
    std::vector<std::string> dumpParams = { "-tdd" };
    std::vector<std::string> dumpInfo;

    EXPECT_EQ(host.wrapper->GetSurfaceNode().get(), nullptr);
    EXPECT_EQ(host.wrapper->GetWant(), nullptr);
    EXPECT_FALSE(host.wrapper->IsSessionValid());
    EXPECT_EQ(host.wrapper->GetSessionId(), 0);
    host.wrapper->DestroySession();
    host.wrapper->SendDataAsync(params);
    EXPECT_EQ(host.wrapper->SendDataSync(params, replyParams),
        static_cast<int32_t>(Rosen::WSErrorCode::WS_ERROR_TRANSFER_DATA_FAILED));
    host.wrapper->NotifyUieDump(dumpParams, dumpInfo);
    host.wrapper->TransferAccessibilityHoverEvent(1.0f, 2.0f, 3, 4, 5);
    host.wrapper->TransferAccessibilityChildTreeRegister(1, 2, 3);
    host.wrapper->TransferAccessibilityChildTreeDeregister();
    host.wrapper->TransferAccessibilityDumpChildInfo(dumpParams, dumpInfo);
    host.wrapper->SetDensityDpiImpl(DpiFollowStrategy::FOLLOW_HOST_DPI);
    host.wrapper->NotifySizeChangeReason(WindowSizeChangeReason::ROTATION, nullptr);
    host.wrapper->ReDispatchWantParams();
    EXPECT_EQ(host.wrapper->GetReasonDump(), static_cast<uint32_t>(Rosen::SizeChangeReason::UNDEFINED));

    AttachSecuritySession(host);
    ASSERT_NE(host.wrapper->session_->GetExtensionDataHandler(), nullptr);
    EXPECT_TRUE(host.wrapper->IsSessionValid());
    host.wrapper->SendDataAsync(params);
    EXPECT_EQ(host.wrapper->SendDataSync(params, replyParams),
        static_cast<int32_t>(host.wrapper->session_->TransferComponentDataSync(params, replyParams)));
    host.wrapper->NotifyUieDump(dumpParams, dumpInfo);
    host.wrapper->TransferAccessibilityHoverEvent(1.0f, 2.0f, 3, 4, 5);
    host.wrapper->TransferAccessibilityChildTreeRegister(1, 2, 3);
    host.wrapper->TransferAccessibilityChildTreeDeregister();
    host.wrapper->TransferAccessibilityDumpChildInfo(dumpParams, dumpInfo);
    host.wrapper->SetDensityDpiImpl(DpiFollowStrategy::FOLLOW_HOST_DPI);
    EXPECT_EQ(host.wrapper->GetReasonDump(), static_cast<uint32_t>(Rosen::SizeChangeReason::UNDEFINED));

    AAFwk::Want want;
    host.wrapper->customWant_ = std::make_shared<AAFwk::Want>(want);
    host.wrapper->ReDispatchWantParams();
    // Mock container -2 does not exist.
    host.wrapper->instanceId_ = -2;
    host.wrapper->ReDispatchWantParams();
    host.wrapper->instanceId_ = 1;

    // DestroySession releases the consumer and the custom want.
    ASSERT_NE(host.wrapper->session_->GetExtensionDataHandler(), nullptr);
    host.wrapper->DestroySession();
    EXPECT_EQ(host.wrapper->session_, nullptr);
    EXPECT_EQ(host.wrapper->customWant_, nullptr);
    EXPECT_EQ(host.wrapper->GetWant(), nullptr);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddBusinessData001
 * @tc.desc: Business data is refused for an undefined code or without a session, and reported by the result
 *           of the data handler.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddBusinessData001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AAFwk::Want data;
    AAFwk::Want reply;
    constexpr auto businessCode = UIContentBusinessCode::EVENT_PROXY;

    EXPECT_FALSE(host.wrapper->SendBusinessDataSyncReply(UIContentBusinessCode::UNDEFINED, data, reply,
        RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        UIContentBusinessCode::UNDEFINED, data, BusinessDataSendType::ASYNC, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessDataSyncReply(businessCode, data, reply, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        businessCode, data, BusinessDataSendType::SYNC, RSSubsystemId::ARKUI_UIEXT));

    AttachSecuritySession(host);
    auto dataHandler = GetMockDataHandler(host);
    ASSERT_NE(dataHandler, nullptr);
    EXPECT_TRUE(host.wrapper->SendBusinessDataSyncReply(businessCode, data, reply, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_TRUE(host.wrapper->SendBusinessData(
        businessCode, data, BusinessDataSendType::ASYNC, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_TRUE(host.wrapper->SendBusinessData(
        businessCode, data, BusinessDataSendType::SYNC, RSSubsystemId::ARKUI_UIEXT));

    // The data handler reports a failure.
    dataHandler->sendResult = Rosen::DataHandlerErr::IPC_SEND_FAILED;
    EXPECT_FALSE(host.wrapper->SendBusinessDataSyncReply(businessCode, data, reply, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        businessCode, data, BusinessDataSendType::SYNC, RSSubsystemId::ARKUI_UIEXT));
    // Asynchronous sends do not check the result of the data handler.
    EXPECT_TRUE(host.wrapper->SendBusinessData(
        businessCode, data, BusinessDataSendType::ASYNC, RSSubsystemId::ARKUI_UIEXT));
}

/**
 * @tc.name: SecuritySessionWrapperImplTddConsumer001
 * @tc.desc: RegisterDataConsumer registers the consumer callback and reports failures of the data handler.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddConsumer001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    EXPECT_FALSE(host.wrapper->RegisterDataConsumer());
    AttachSecuritySession(host);
    ASSERT_TRUE(host.wrapper->RegisterDataConsumer());
    auto dataHandler = GetMockDataHandler(host);
    ASSERT_NE(dataHandler, nullptr);
    ASSERT_NE(dataHandler->consumerCallback, nullptr);

    // The data handler refuses a second registration for the same subsystem.
    dataHandler->registerResult = Rosen::DataHandlerErr::DUPLICATE_REGISTRATION;
    EXPECT_FALSE(host.wrapper->RegisterDataConsumer());
}

/**
 * @tc.name: SecuritySessionWrapperImplTddConsumer002
 * @tc.desc: The registered consumer callback dispatches business data to the host window or the host pattern.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddConsumer002, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host);
    ASSERT_TRUE(host.wrapper->RegisterDataConsumer());
    auto dataHandler = GetMockDataHandler(host);
    ASSERT_NE(dataHandler, nullptr);
    auto& consumerCallback = dataHandler->consumerCallback;
    ASSERT_NE(consumerCallback, nullptr);
    constexpr auto businessCode = UIContentBusinessCode::EVENT_PROXY;
    int32_t receiveCount = 0;
    int32_t receiveReplyCount = 0;
    host.pattern->RegisterUIExtBusinessConsumeCallback(businessCode,
        [&receiveCount](const AAFwk::Want& want) {
            receiveCount++;
            return 0;
        });
    host.pattern->RegisterUIExtBusinessConsumeReplyCallback(businessCode,
        [&receiveReplyCount](const AAFwk::Want& want, std::optional<AAFwk::Want>& reply) {
            receiveReplyCount++;
            reply = std::nullopt;
            return 0;
        });
    AAFwk::Want data;
    data.SetParam("tdd.key", 5);
    std::optional<AAFwk::Want> reply = std::nullopt;

    // Data of another subsystem is ignored.
    EXPECT_EQ(consumerCallback(Rosen::SubSystemId::WM_UIEXT, static_cast<uint32_t>(businessCode), std::move(data),
        reply), 0);
    EXPECT_EQ(receiveCount, 0);

    // Without a reply the data is consumed asynchronously by the host pattern.
    EXPECT_EQ(consumerCallback(Rosen::SubSystemId::ARKUI_UIEXT, static_cast<uint32_t>(businessCode),
        std::move(data), reply), 0);
    EXPECT_EQ(receiveCount, 1);
    EXPECT_FALSE(reply.has_value());

    // With a reply the host pattern is asked synchronously.
    reply = AAFwk::Want();
    EXPECT_EQ(consumerCallback(Rosen::SubSystemId::ARKUI_UIEXT, static_cast<uint32_t>(businessCode),
        std::move(data), reply), 0);
    EXPECT_EQ(receiveReplyCount, 1);
    EXPECT_FALSE(reply.has_value());

    // Window business codes are dispatched to the host window instead of the host pattern.
    EXPECT_EQ(consumerCallback(Rosen::SubSystemId::ARKUI_UIEXT,
        static_cast<uint32_t>(UIContentBusinessCode::WINDOW_CODE_BEGIN), std::move(data), reply), 1);
    EXPECT_EQ(consumerCallback(Rosen::SubSystemId::ARKUI_UIEXT,
        static_cast<uint32_t>(UIContentBusinessCode::WINDOW_CODE_END), std::move(data), reply), 1);
    EXPECT_EQ(receiveCount, 1);
    EXPECT_EQ(receiveReplyCount, 1);

    // Without a task executor nothing is dispatched.
    host.wrapper->taskExecutor_ = nullptr;
    EXPECT_EQ(consumerCallback(Rosen::SubSystemId::ARKUI_UIEXT,
        static_cast<uint32_t>(UIContentBusinessCode::WINDOW_CODE_BEGIN), std::move(data), reply), 1);
    reply = std::nullopt;
    EXPECT_EQ(consumerCallback(Rosen::SubSystemId::ARKUI_UIEXT, static_cast<uint32_t>(businessCode),
        std::move(data), reply), 0);
    EXPECT_EQ(receiveCount, 1);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddConsumer003
 * @tc.desc: The consumer callback stops when its session wrapper was released.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddConsumer003, TestSize.Level1)
{
    Rosen::DataConsumeCallback consumerCallback;
    {
        auto host = MakeSecurityHost();
        AttachSecuritySession(host);
        ASSERT_TRUE(host.wrapper->RegisterDataConsumer());
        consumerCallback = GetMockDataHandler(host)->consumerCallback;
        ASSERT_NE(consumerCallback, nullptr);
    }
    AAFwk::Want data;
    std::optional<AAFwk::Want> reply = std::nullopt;
    EXPECT_EQ(consumerCallback(Rosen::SubSystemId::ARKUI_UIEXT, 1, std::move(data), reply), 0);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddBusinessData002
 * @tc.desc: PostBusinessDataConsumeAsync and PostBusinessDataConsumeSyncReply need a task executor and a live
 *           host pattern with a matching session id.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddBusinessData002, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host);
    AAFwk::Want data;
    std::optional<AAFwk::Want> reply;
    constexpr auto businessCode = UIContentBusinessCode::EVENT_PROXY;
    int32_t receiveCount = 0;
    int32_t receiveReplyCount = 0;
    host.pattern->RegisterUIExtBusinessConsumeCallback(businessCode,
        [&receiveCount](const AAFwk::Want& want) {
            receiveCount++;
            return 0;
        });
    host.pattern->RegisterUIExtBusinessConsumeReplyCallback(businessCode,
        [&receiveReplyCount](const AAFwk::Want& want, std::optional<AAFwk::Want>& wantReply) {
            receiveReplyCount++;
            return 0;
        });
    auto taskExecutor = host.wrapper->taskExecutor_;

    host.wrapper->taskExecutor_ = nullptr;
    host.wrapper->PostBusinessDataConsumeAsync(static_cast<uint32_t>(businessCode), data);
    host.wrapper->PostBusinessDataConsumeSyncReply(static_cast<uint32_t>(businessCode), data, reply);
    host.wrapper->DispatchExtensionDataToHostWindow(static_cast<uint32_t>(businessCode), data);
    EXPECT_EQ(receiveCount, 0);
    EXPECT_EQ(receiveReplyCount, 0);
    host.wrapper->taskExecutor_ = taskExecutor;

    host.wrapper->hostPattern_ = nullptr;
    host.wrapper->PostBusinessDataConsumeAsync(static_cast<uint32_t>(businessCode), data);
    host.wrapper->PostBusinessDataConsumeSyncReply(static_cast<uint32_t>(businessCode), data, reply);
    host.wrapper->DispatchExtensionDataToHostWindow(static_cast<uint32_t>(businessCode), data);
    EXPECT_EQ(receiveCount, 0);
    EXPECT_EQ(receiveReplyCount, 0);
    host.wrapper->hostPattern_ = host.pattern;

    AttachSecuritySession(host, 1);
    ASSERT_NE(host.wrapper->GetSessionId(), host.pattern->GetSessionId());
    host.wrapper->PostBusinessDataConsumeAsync(static_cast<uint32_t>(businessCode), data);
    host.wrapper->PostBusinessDataConsumeSyncReply(static_cast<uint32_t>(businessCode), data, reply);
    host.wrapper->DispatchExtensionDataToHostWindow(static_cast<uint32_t>(businessCode), data);
    EXPECT_EQ(receiveCount, 0);
    EXPECT_EQ(receiveReplyCount, 0);

    AttachSecuritySession(host);
    host.wrapper->PostBusinessDataConsumeAsync(static_cast<uint32_t>(businessCode), data);
    EXPECT_EQ(receiveCount, 1);
    reply = std::nullopt;
    host.wrapper->PostBusinessDataConsumeSyncReply(static_cast<uint32_t>(businessCode), data, reply);
    EXPECT_EQ(receiveReplyCount, 1);
    // The pattern instance id does not resolve to a container, nothing is dispatched to the host window.
    host.wrapper->patternInstanceId_ = -2;
    host.wrapper->DispatchExtensionDataToHostWindow(static_cast<uint32_t>(businessCode), data);
    host.wrapper->patternInstanceId_ = host.pattern->instanceId_;
    host.wrapper->DispatchExtensionDataToHostWindow(static_cast<uint32_t>(businessCode), data);
}

/**
 * @tc.name: SecuritySessionWrapperImplTddDisplayArea001
 * @tc.desc: NotifyDisplayArea uses the parent session for the size change reason and applies a pending
 *           transaction for rotations.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddDisplayArea001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    AttachSecuritySession(host);
    RectF displayArea(100.0f, 100.0f, 300.0f, 400.0f);

    host.wrapper->session_->Rosen::Session::UpdateSizeChangeReason(Rosen::SizeChangeReason::ROTATION);
    host.wrapper->NotifyDisplayArea(displayArea);
    EXPECT_EQ(host.wrapper->reason_, static_cast<uint32_t>(Rosen::SizeChangeReason::ROTATION));
    EXPECT_EQ(host.wrapper->GetReasonDump(), static_cast<uint32_t>(Rosen::SizeChangeReason::ROTATION));

    // A parent session provides reason and persistent id.
    Rosen::SessionInfo parentInfo;
    auto parentSession = sptr<Rosen::ExtensionSession>::MakeSptr(parentInfo);
    parentSession->Rosen::Session::UpdateSizeChangeReason(Rosen::SizeChangeReason::SNAPSHOT_ROTATION);
    host.wrapper->session_->parentSession_ = parentSession;
    host.wrapper->NotifyDisplayArea(displayArea);
    EXPECT_EQ(host.wrapper->reason_, static_cast<uint32_t>(Rosen::SizeChangeReason::SNAPSHOT_ROTATION));

    // The pending transaction of the rotation is consumed and its duration is set.
    auto rsTransaction = std::make_shared<Rosen::RSTransaction>();
    host.wrapper->NotifySizeChangeReason(WindowSizeChangeReason::ROTATION, rsTransaction);
    ASSERT_FALSE(host.wrapper->transaction_.expired());
    host.wrapper->NotifyDisplayArea(displayArea);
    EXPECT_TRUE(host.wrapper->transaction_.expired());

    // The safe area info is optional.
    host.wrapper->uiExtensionSafeInfo_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyDisplayArea(displayArea));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyOriginAvoidArea(Rosen::AvoidArea(),
        static_cast<uint32_t>(Rosen::AvoidAreaType::TYPE_SYSTEM), WindowSizeChangeReason::UNDEFINED));
}

/**
 * @tc.name: SecuritySessionWrapperImplTddDisplayArea002
 * @tc.desc: NotifyOriginAvoidArea skips rotations and forwards other reasons with the collected avoid areas.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddDisplayArea002, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    Rosen::SessionInfo sessionInfo;
    host.wrapper->session_ = new TddSecurityRectSession(sessionInfo);
    host.wrapper->displayArea_ = RectF(10.5f, 20.4f, 300.6f, 400.2f);
    auto& record = g_tddSecurityRectRecord;
    Rosen::AvoidArea avoidArea;
    avoidArea.topRect_ = { 0, 90, 720, 90 };

    record.Reset();
    host.wrapper->NotifyOriginAvoidArea(avoidArea, static_cast<uint32_t>(Rosen::AvoidAreaType::TYPE_SYSTEM),
        WindowSizeChangeReason::ROTATION);
    EXPECT_FALSE(record.called);

    record.Reset();
    host.wrapper->NotifyOriginAvoidArea(avoidArea, static_cast<uint32_t>(Rosen::AvoidAreaType::TYPE_SYSTEM),
        WindowSizeChangeReason::RESIZE);
    ASSERT_TRUE(record.called);
    EXPECT_EQ(record.reason, Rosen::SizeChangeReason::AVOID_AREA_CHANGE);
    EXPECT_EQ(record.updateReason, "NotifyOriginAvoidArea");
    EXPECT_EQ(record.rect.posX_, 11);
    EXPECT_EQ(record.rect.posY_, 20);
    EXPECT_EQ(record.rect.width_, 301);
    EXPECT_EQ(record.rect.height_, 400);
    ASSERT_EQ(record.avoidAreas.size(), 1u);
    EXPECT_EQ(record.avoidAreas.begin()->second.topRect_.height_, 90u);
    record.Reset();

    // The window size change reason is forwarded to the session as is.
    host.wrapper->NotifySizeChangeReason(WindowSizeChangeReason::RESIZE, nullptr);
    EXPECT_EQ(host.wrapper->session_->GetSizeChangeReason(),
        static_cast<Rosen::SizeChangeReason>(WindowSizeChangeReason::RESIZE));
}

/**
 * @tc.name: SecuritySessionWrapperImplTddOccupiedArea001
 * @tc.desc: NotifyOccupiedAreaChangeInfo needs a session, info and the notify flag, a keyboard height is
 *           adjusted by the distance between the window and the display area.
 * @tc.type: FUNC
 */
HWTEST_F(SecuritySessionWrapperImplTddTest, SecuritySessionWrapperImplTddOccupiedArea001, TestSize.Level1)
{
    auto host = MakeSecurityHost();
    auto info = sptr<Rosen::OccupiedAreaChangeInfo>::MakeSptr();
    info->rect_.height_ = 500;

    EXPECT_FALSE(host.wrapper->NotifyOccupiedAreaChangeInfo(info, false));
    AttachSecuritySession(host);
    EXPECT_FALSE(host.wrapper->NotifyOccupiedAreaChangeInfo(nullptr, false));
    host.wrapper->isNotifyOccupiedAreaChange_ = false;
    EXPECT_FALSE(host.wrapper->NotifyOccupiedAreaChangeInfo(info, false));
    host.wrapper->isNotifyOccupiedAreaChange_ = true;

    auto windowRect = MockPipelineContext::GetCurrentContext()->GetCurrentWindowRect();
    ASSERT_GT(windowRect.Height(), 0);
    // The window bottom is below the display area bottom: the keyboard height is reduced by the gap.
    host.wrapper->displayArea_ = RectF(0.0f, 0.0f, 720.0f, static_cast<float>(windowRect.Height()) - 200.0f);
    EXPECT_TRUE(host.wrapper->NotifyOccupiedAreaChangeInfo(info, false));

    // The window bottom is above the display area bottom: the keyboard height grows by the gap.
    host.wrapper->displayArea_ = RectF(0.0f, 0.0f, 720.0f, static_cast<float>(windowRect.Height()) + 200.0f);
    EXPECT_TRUE(host.wrapper->NotifyOccupiedAreaChangeInfo(info, false));

    // Without a keyboard height the info is forwarded unchanged.
    info->rect_.height_ = 0;
    EXPECT_TRUE(host.wrapper->NotifyOccupiedAreaChangeInfo(info, false));
}
} // namespace OHOS::Ace::NG
