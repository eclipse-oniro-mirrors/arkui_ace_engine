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

#include "gtest/gtest.h"

#include "base/memory/ace_type.h"

#define private public
#define protected public
#include "session/host/include/extension_session.h"
#include "session/host/include/session.h"
#include "session_manager/include/extension_session_manager.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "accessibility_event_info.h"
#include "string_wrapper.h"
#include "transaction/rs_transaction.h"
#include "wm/data_handler_interface.h"

#include "adapter/ohos/entrance/ace_container.h"
#include "adapter/ohos/entrance/mmi_event_convertor.h"
#include "base/error/error_code.h"
#include "core/common/container.h"
#include "core/components_ng/pattern/ui_extension/platform_container_handler.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/session_wrapper_impl.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/ui_extension_pattern.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_config.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_utils.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_container_handler.h"
#include "core/components_v2/inspector/inspector_constants.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr char UI_EXTENSION_TYPE_KEY_TDD[] = "ability.want.params.uiExtensionType";
constexpr char UIEXTENSION_CONFIG_FIELD_TDD[] = "ohos.system.window.uiextension.params";
constexpr char UIEXTENSION_CONFIG_MENUBAR_TDD[] = "ohos.system.atomicservice.menubar.params";
const std::string EMBEDDED_UI_TDD("embeddedUI");
// Same value as the file local TDD_INVALID_WINDOW_ID of session_wrapper_impl.cpp.
constexpr int32_t TDD_INVALID_WINDOW_ID = -1;

/**
 * Task executor that queues posted tasks instead of running them, so a test can change the
 * session wrapper state between PostTask and the task execution.
 */
class DeferredTaskExecutor : public TaskExecutor {
public:
    bool OnPostTask(Task&& task, TaskType type, uint32_t delayTime, const std::string& name,
        PriorityType priorityType = PriorityType::LOW,
        VsyncBarrierOption barrierOption = VsyncBarrierOption::NO_BARRIER) const override
    {
        if (!task) {
            return false;
        }
        tasks_.emplace_back(std::move(task));
        return true;
    }

    bool OnPostTaskWithoutTraceId(Task&& task, TaskType type, uint32_t delayTime, const std::string& name,
        PriorityType priorityType = PriorityType::LOW) const override
    {
        return OnPostTask(std::move(task), type, delayTime, name, priorityType);
    }

    Task WrapTaskWithTraceId(Task&& task, int32_t id) const override
    {
        return std::move(task);
    }

    // PostSyncTask runs the task inline when it is already on the target thread.
    bool WillRunOnCurrentThread(TaskType type) const override
    {
        return true;
    }

    void AddTaskObserver(Task&& callback) override {}

    void RemoveTaskObserver() override {}

    void RemoveTask(TaskType type, const std::string& name) override {}

    void RunPendingTasks()
    {
        auto pending = std::move(tasks_);
        tasks_.clear();
        for (auto& task : pending) {
            task();
        }
    }

    size_t PendingTaskCount() const
    {
        return tasks_.size();
    }

private:
    mutable std::vector<Task> tasks_;
};

// Records the arguments of the session rect update triggered by the session wrapper.
struct TddUpdateRectRecord {
    bool called = false;
    Rosen::WSRect rect;
    Rosen::SizeChangeReason reason = Rosen::SizeChangeReason::UNDEFINED;
    std::string updateReason;
    std::map<Rosen::AvoidAreaType, Rosen::AvoidArea> avoidAreas;
    bool registerCallback = false;

    void Reset()
    {
        called = false;
        rect = {};
        reason = Rosen::SizeChangeReason::UNDEFINED;
        updateReason.clear();
        avoidAreas.clear();
        registerCallback = false;
    }
};
TddUpdateRectRecord g_tddUpdateRectRecord;

class TddUpdateRectSession : public Rosen::ExtensionSession {
public:
    explicit TddUpdateRectSession(const Rosen::SessionInfo& info) : ExtensionSession(info) {}

    Rosen::WSError UpdateRectWithLayoutInfo(const Rosen::WSRect& rect, Rosen::SizeChangeReason reason,
        const std::string& updateReason, const std::shared_ptr<Rosen::RSTransaction>& rsTransaction,
        const std::map<Rosen::AvoidAreaType, Rosen::AvoidArea>& avoidAreas, bool registerCallback) override
    {
        g_tddUpdateRectRecord.called = true;
        g_tddUpdateRectRecord.rect = rect;
        g_tddUpdateRectRecord.reason = reason;
        g_tddUpdateRectRecord.updateReason = updateReason;
        g_tddUpdateRectRecord.avoidAreas = avoidAreas;
        g_tddUpdateRectRecord.registerCallback = registerCallback;
        return Rosen::WSError::WS_OK;
    }
};

// The session wrapper only holds a weak reference to its host pattern, so the test has to keep
// the node (and with it the pattern) alive for the whole case.
struct TddSessionHost {
    RefPtr<FrameNode> node;
    RefPtr<UIExtensionPattern> pattern;
    RefPtr<SessionWrapperImpl> wrapper;
};

TddSessionHost MakeSessionHost(bool isTransferringCaller = false,
    SessionType sessionType = SessionType::UI_EXTENSION_ABILITY)
{
    TddSessionHost host;
    host.node = FrameNode::GetOrCreateFrameNode(V2::UI_EXTENSION_COMPONENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    host.pattern = host.node->GetPattern<UIExtensionPattern>();
    host.wrapper = AceType::MakeRefPtr<SessionWrapperImpl>(
        host.pattern, host.pattern->instanceId_, isTransferringCaller, sessionType);
    host.wrapper->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    return host;
}

void AttachSession(const TddSessionHost& host, int32_t persistentId = 0)
{
    Rosen::SessionInfo sessionInfo;
    host.wrapper->session_ = new Rosen::ExtensionSession(sessionInfo);
    // The wrapper reports its own persistentId_, the host pattern without a session wrapper reports 0.
    host.wrapper->persistentId_ = persistentId;
}

// Flushes pending async tasks of the ExtensionSessionManager singleton thread. RequestExtensionSession
// posts a synchronous task with the same IMMEDIATE priority as the async ones, so it queues behind all
// pending tasks and blocks until they finish; without it, tasks queued during a test (activation,
// background, destruction) would run during singleton static destruction at process exit. The empty
// SessionInfo is safe: the request only builds a local session and logs, no IPC is involved.
void DrainExtensionSessionManagerTasks()
{
    Rosen::SessionInfo sessionInfo;
    Rosen::ExtensionSessionManager::GetInstance().RequestExtensionSession(sessionInfo);
}

class ExtensionSessionManagerDrainEnvironment : public testing::Environment {
public:
    void TearDown() override
    {
        DrainExtensionSessionManagerTasks();
    }
};

[[maybe_unused]] const bool g_extensionSessionManagerDrainEnvRegistered = []() {
    testing::AddGlobalTestEnvironment(new ExtensionSessionManagerDrainEnvironment());
    return true;
}();

bool GetBoolWantParam(const AAFwk::WantParams& params, const std::string& key)
{
    AAFwk::Want want;
    want.SetParams(params);
    return want.GetBoolParam(key, false);
}

struct ErrorRecorder {
    int32_t code = 0;
    int32_t count = 0;
    std::string name;
    std::string message;

    void Listen(const RefPtr<UIExtensionPattern>& pattern)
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

// Stands in for the window manager and the ability manager, which are not part of the unit tests.
// They carry the session info that CreateSession handed to the window manager over to the
// UIExtension process, where the window calls UIContent::SetUIExtensionDensityFollowHost with the
// dpi strategy of the session config. UIContentImpl::SetUIExtensionDensityFollowHost converts the
// strategy back and saves it in the pipeline of that process; the adapter is not linked into this
// target, so the double applies the same two steps.
struct TddDpiStrategyTransport {
    // Host process: takes the session info the outer session handed to the window manager.
    void Send(const Rosen::SessionInfo& sessionInfo)
    {
        rosenStrategy_ = sessionInfo.config_.dpiFollowStrategy_;
        sendCount_++;
    }

    // Provider process: saves the received strategy in the pipeline like
    // UIContentImpl::SetUIExtensionDensityFollowHost does.
    void DeliverToProvider(const RefPtr<PipelineBase>& pipeline) const
    {
        pipeline->SetUIExtensionDensityFollowHost(ConvertFromRosenDpiFollowStrategy(rosenStrategy_));
    }

    Rosen::DpiFollowStrategy rosenStrategy_ = static_cast<Rosen::DpiFollowStrategy>(ROSEN_NONE);
    int32_t sendCount_ = 0;
};
} // namespace

class SessionWrapperImplTddTest : public testing::Test {
public:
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
        DrainExtensionSessionManagerTasks();
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }

    void TearDown() override
    {
        DrainExtensionSessionManagerTasks();
    }
};

/**
 * @tc.name: SessionWrapperImplTddCreateSession001
 * @tc.desc: CreateSession refuses to start an EmbeddedUIExtensionAbility for a UIExtensionComponent.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCreateSession001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    ASSERT_NE(host.wrapper->hostPattern_.Upgrade(), nullptr);
    ErrorRecorder error;
    error.Listen(host.pattern);

    AAFwk::Want want;
    want.SetParam(UI_EXTENSION_TYPE_KEY_TDD, EMBEDDED_UI_TDD);
    SessionConfig config;
    host.wrapper->CreateSession(want, config);

    EXPECT_EQ(host.wrapper->session_, nullptr);
    EXPECT_EQ(host.wrapper->lifecycleListener_, nullptr);
    EXPECT_EQ(error.count, 0);
}

/**
 * @tc.name: SessionWrapperImplTddCreateSession002
 * @tc.desc: CreateSession of a UIExtensionComponent nested in a UIExtension sub window reports FORBID_CASCADE.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCreateSession002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    ErrorRecorder error;
    error.Listen(host.pattern);
    // Mock container 4 is a UIExtension ability host sub window.
    host.wrapper->instanceId_ = 4;
    host.wrapper->sessionType_ = SessionType::UI_EXTENSION_ABILITY;

    AAFwk::Want want;
    SessionConfig config;
    host.wrapper->CreateSession(want, config);

    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_FORBID_CASCADE);
    EXPECT_EQ(error.name, "extension_pulling_up_fail");
    EXPECT_EQ(host.wrapper->session_, nullptr);
}

/**
 * @tc.name: SessionWrapperImplTddCreateSession003
 * @tc.desc: CreateSession of an EmbeddedComponent rejects nesting in a UIExtension window and tags its want when
 *           the host is a normal window.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCreateSession003, TestSize.Level1)
{
    auto host = MakeSessionHost(false, SessionType::EMBEDDED_UI_EXTENSION);
    ErrorRecorder error;
    error.Listen(host.pattern);
    AAFwk::Want want;
    SessionConfig config;

    // Mock container 3 is a UIExtension window, nesting is not allowed.
    host.wrapper->instanceId_ = 3;
    host.wrapper->CreateSession(want, config);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_FORBID_CASCADE);
    EXPECT_EQ(error.name, "extension_pulling_up_fail");
    EXPECT_EQ(host.wrapper->session_, nullptr);

    // Mock container 2 is a normal window, the session is created with the embedded tag.
    host.wrapper->instanceId_ = 2;
    error.code = 0;
    host.wrapper->CreateSession(want, config);
    EXPECT_EQ(error.code, 0);
    ASSERT_NE(host.wrapper->session_, nullptr);
    const auto& sessionInfo = host.wrapper->session_->GetSessionInfo();
    ASSERT_NE(sessionInfo.want, nullptr);
    EXPECT_EQ(sessionInfo.want->GetStringParam(UI_EXTENSION_TYPE_KEY_TDD), EMBEDDED_UI_TDD);
    EXPECT_EQ(sessionInfo.uiExtensionUsage_, static_cast<uint32_t>(config.uiExtensionUsage));
}

/**
 * @tc.name: SessionWrapperImplTddCreateSession004
 * @tc.desc: CreateSession succeeds and registers the lifecycle listener, the callbacks and the data consumer.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCreateSession004, TestSize.Level1)
{
    auto host = MakeSessionHost(true);
    host.wrapper->instanceId_ = 1;
    AAFwk::Want want;
    SessionConfig config;

    host.wrapper->CreateSession(want, config);

    ASSERT_NE(host.wrapper->session_, nullptr);
    EXPECT_TRUE(host.wrapper->IsSessionValid());
    EXPECT_EQ(host.wrapper->GetSessionId(), host.wrapper->session_->GetPersistentId());
    EXPECT_EQ(host.wrapper->persistentId_, host.wrapper->session_->GetPersistentId());
    EXPECT_NE(host.wrapper->lifecycleListener_, nullptr);
    EXPECT_NE(host.wrapper->foregroundCallback_, nullptr);
    EXPECT_NE(host.wrapper->backgroundCallback_, nullptr);
    EXPECT_NE(host.wrapper->destructionCallback_, nullptr);
    ASSERT_NE(host.wrapper->customWant_, nullptr);
    EXPECT_EQ(host.wrapper->GetWant(), host.wrapper->customWant_);
    // The container of the mock has no parent token, so the caller token is also the root token.
    const auto& sessionInfo = host.wrapper->session_->GetSessionInfo();
    EXPECT_EQ(sessionInfo.rootToken_.GetRefPtr(), sessionInfo.callerToken_.GetRefPtr());
    // Container 1 is a UIExtension window, the window type of its parent is reported.
    EXPECT_EQ(sessionInfo.parentWindowType_, Platform::AceContainer::GetContainer(1)->GetParentWindowType());
    // A second consumer registration for the same subsystem is refused by the data handler.
    EXPECT_FALSE(host.wrapper->RegisterDataConsumer());
}

/**
 * @tc.name: SessionWrapperImplTddCreateSession005
 * @tc.desc: CreateSession of a host that is not a UIExtension window reports its own window type.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCreateSession005, TestSize.Level1)
{
    auto host = MakeSessionHost(false);
    host.wrapper->instanceId_ = 2;
    AAFwk::Want want;
    SessionConfig config;

    host.wrapper->CreateSession(want, config);

    ASSERT_NE(host.wrapper->session_, nullptr);
    const auto& sessionInfo = host.wrapper->session_->GetSessionInfo();
    EXPECT_EQ(sessionInfo.rootToken_.GetRefPtr(), sessionInfo.callerToken_.GetRefPtr());
    EXPECT_EQ(sessionInfo.parentWindowType_, Platform::AceContainer::GetContainer(2)->GetWindowType());
}

/**
 * @tc.name: SessionWrapperImplTddCreateSession006
 * @tc.desc: CreateSession returns early when the host pattern or the container of the host is missing.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCreateSession006, TestSize.Level1)
{
    auto host = MakeSessionHost();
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
 * @tc.name: SessionWrapperImplTddCreateSession007
 * @tc.desc: In a nested scenario the session of the outer component passes its dpi strategy to the provider
 *           process and the inner component, which does not configure the strategy, only inherits
 *           FOLLOW_HOST_DPI_ALL; the other strategies keep FOLLOW_UI_EXTENSION_ABILITY_DPI.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCreateSession007, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    const auto savedHostStrategy = pipeline->GetUIExtensionDensityFollowHost();
    // The outer component is hosted by a normal window, the inner one by the UIExtension window
    // of the provider process.
    auto outer = MakeSessionHost();
    outer.wrapper->instanceId_ = 2;
    auto inner = MakeSessionHost();
    inner.wrapper->instanceId_ = 1;
    // The inner component does not configure dpiFollowStrategy.
    inner.pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false);
    TddDpiStrategyTransport transport;
    AAFwk::Want want;
    SessionConfig config;

    // The mock environment has a single pipeline: it holds the whitelist strategy of the host
    // process while the session of the outer component is created, then the strategy that the
    // provider process received.
    struct NestedCase {
        const char* desc;
        DpiFollowStrategy hostStrategy;
        DpiFollowStrategy outerStrategy;
        bool isOuterStrategySet;
        uint32_t expectedRosenStrategy;
        DpiFollowStrategy expectedInnerStrategy;
    };
    const NestedCase nestedCases[] = {
        { "outer not configured, host not whitelisted", DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false, ROSEN_NONE,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
        { "outer not configured, host strategy is not FOLLOW_HOST_DPI_ALL", DpiFollowStrategy::FOLLOW_HOST_DPI,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false, ROSEN_NONE,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
        { "outer not configured, host whitelisted", DpiFollowStrategy::FOLLOW_HOST_DPI_ALL,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false, ROSEN_FOLLOW_HOST_DPI_ALL,
            DpiFollowStrategy::FOLLOW_HOST_DPI_ALL },
        { "outer configured with FOLLOW_HOST_DPI", DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI,
            DpiFollowStrategy::FOLLOW_HOST_DPI, true, ROSEN_FOLLOW_HOST_DPI_UEA,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
        { "outer configured with FOLLOW_UI_EXTENSION_ABILITY_DPI", DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, true, ROSEN_NONE,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
        { "outer configured with FOLLOW_HOST_DPI_ALL", DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI,
            DpiFollowStrategy::FOLLOW_HOST_DPI_ALL, true, ROSEN_FOLLOW_HOST_DPI_ALL,
            DpiFollowStrategy::FOLLOW_HOST_DPI_ALL },
        { "outer configured with FOLLOW_HOST_DPI, host whitelisted", DpiFollowStrategy::FOLLOW_HOST_DPI_ALL,
            DpiFollowStrategy::FOLLOW_HOST_DPI, true, ROSEN_FOLLOW_HOST_DPI_UEA,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
        { "outer configured with FOLLOW_UI_EXTENSION_ABILITY_DPI, host whitelisted",
            DpiFollowStrategy::FOLLOW_HOST_DPI_ALL, DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, true,
            ROSEN_NONE, DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
    };

    for (const auto& nestedCase : nestedCases) {
        SCOPED_TRACE(nestedCase.desc);
        /**
         * @tc.steps: step1. CreateSession of the outer component in the host process
         * @tc.expected: the session info handed to the window manager carries the expected dpi strategy
         */
        pipeline->SetUIExtensionDensityFollowHost(nestedCase.hostStrategy);
        outer.pattern->SetDpiFollowStrategy(nestedCase.outerStrategy, nestedCase.isOuterStrategySet);
        outer.wrapper->CreateSession(want, config);
        ASSERT_NE(outer.wrapper->session_, nullptr);
        transport.Send(outer.wrapper->session_->GetSessionInfo());
        EXPECT_EQ(static_cast<uint32_t>(transport.rosenStrategy_), nestedCase.expectedRosenStrategy);

        /**
         * @tc.steps: step2. the window manager hands the dpi strategy over to the provider process,
         *             which saves it in its pipeline
         * @tc.steps: step3. CreateSession of the inner component, which does not configure the strategy
         * @tc.expected: only FOLLOW_HOST_DPI_ALL is inherited, the other strategies keep the default
         */
        transport.DeliverToProvider(pipeline);
        inner.wrapper->CreateSession(want, config);
        EXPECT_EQ(inner.pattern->GetSessionViewportConfig().dpiFollowStrategy_, nestedCase.expectedInnerStrategy);
        EXPECT_EQ(inner.pattern->GetEffectiveDpiFollowStrategy(), nestedCase.expectedInnerStrategy);
    }

    pipeline->SetUIExtensionDensityFollowHost(savedHostStrategy);
}

/**
 * @tc.name: SessionWrapperImplTddLifecycleListener001
 * @tc.desc: The lifecycle listener forwards the provider events to the session wrapper.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddLifecycleListener001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    host.wrapper->instanceId_ = 1;
    AAFwk::Want want;
    SessionConfig config;
    host.wrapper->CreateSession(want, config);
    ASSERT_NE(host.wrapper->session_, nullptr);
    ASSERT_NE(host.wrapper->lifecycleListener_, nullptr);
    // The session id of the wrapper and the host pattern match, so every forwarded event is accepted.
    host.wrapper->persistentId_ = 0;
    auto listener = host.wrapper->lifecycleListener_;
    ErrorRecorder error;
    error.Listen(host.pattern);
    int32_t releaseCode = -1;
    host.pattern->SetOnReleaseCallback([&releaseCode](int32_t code) { releaseCode = code; });

    listener->OnActivation();
    listener->OnForeground();
    listener->OnBackground();
    listener->OnConnect();
    EXPECT_EQ(error.count, 0);

    listener->OnDisconnect();
    EXPECT_EQ(releaseCode, 0);
    listener->OnExtensionDied();
    EXPECT_EQ(releaseCode, 1);

    listener->OnExtensionTimeout(ERROR_CODE_UIEXTENSION_TRANSPARENT);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_TRANSPARENT);
    EXPECT_EQ(error.name, "extension_node_transparent");
    listener->OnExtensionDetachToDisplay();
    Accessibility::AccessibilityEventInfo info;
    listener->OnAccessibilityEvent(info, 1);
    EXPECT_EQ(error.count, 1);

    // The listener outlives its session wrapper, the weak reference upgrade fails.
    host.wrapper = nullptr;
    listener->OnConnect();
    listener->OnDisconnect();
    listener->OnExtensionDied();
    listener->OnExtensionTimeout(ERROR_CODE_UIEXTENSION_TRANSPARENT);
    listener->OnExtensionDetachToDisplay();
    listener->OnAccessibilityEvent(info, 1);
    EXPECT_EQ(error.count, 1);
}

/**
 * @tc.name: SessionWrapperImplTddLifecycleListener002
 * @tc.desc: Lifecycle events are dropped or only logged when the session id differs from the host pattern
 *           session id.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddLifecycleListener002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    host.wrapper->instanceId_ = 1;
    AAFwk::Want want;
    SessionConfig config;
    host.wrapper->CreateSession(want, config);
    ASSERT_NE(host.wrapper->lifecycleListener_, nullptr);
    auto listener = host.wrapper->lifecycleListener_;
    ErrorRecorder error;
    error.Listen(host.pattern);
    int32_t releaseCode = -1;
    host.pattern->SetOnReleaseCallback([&releaseCode](int32_t code) { releaseCode = code; });

    // The created session has a real persistent id, the host pattern still reports 0.
    ASSERT_NE(host.wrapper->GetSessionId(), host.pattern->GetSessionId());
    // OnDisconnect and OnExtensionDetachToDisplay stop before the host is notified.
    listener->OnDisconnect();
    listener->OnExtensionDied();
    listener->OnExtensionDetachToDisplay();
    EXPECT_EQ(releaseCode, -1);
    EXPECT_EQ(error.count, 0);
    // OnConnect and OnAccessibilityEvent only log a mismatch and still notify the host.
    listener->OnConnect();
    listener->OnAccessibilityEvent(Accessibility::AccessibilityEventInfo(), 1);
    EXPECT_EQ(releaseCode, -1);
    EXPECT_EQ(error.count, 0);
    // OnExtensionTimeout only logs a mismatch and still reports the error.
    listener->OnExtensionTimeout(ERROR_CODE_UIEXTENSION_LIFECYCLE_TIMEOUT);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_LIFECYCLE_TIMEOUT);
    EXPECT_EQ(releaseCode, -1);
}

/**
 * @tc.name: SessionWrapperImplTddTimeout001
 * @tc.desc: OnExtensionTimeout reports the transparent error or the lifecycle timeout by the error code.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddTimeout001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    ErrorRecorder error;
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
 * @tc.name: SessionWrapperImplTddCallbacks001
 * @tc.desc: Error callbacks report the foreground/background/destruction failure codes when the host does not
 *           follow the old version convention.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCallbacks001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    ErrorRecorder error;
    error.Listen(host.pattern);
    int32_t terminatedCount = 0;
    host.pattern->SetOnTerminatedCallback(
        [&terminatedCount](int32_t code, const RefPtr<WantWrap>& wantWrap) { terminatedCount++; });
    ASSERT_FALSE(host.pattern->IsCompatibleOldVersion());

    host.wrapper->InitForegroundCallback();
    host.wrapper->foregroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING, 0);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_FOREGROUND_FAILED);
    EXPECT_EQ(error.name, "start_ability_fail");
    host.wrapper->InitBackgroundCallback();
    host.wrapper->backgroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_BACKGROUND_FAILED);
    EXPECT_EQ(error.name, "background_fail");
    host.wrapper->InitDestructionCallback();
    host.wrapper->destructionCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_DESTRUCTION_FAILED);
    EXPECT_EQ(error.name, "terminate_fail");
    EXPECT_EQ(error.count, 3);

    // WS_OK only reports the ability error code, no error callback is fired.
    int32_t abilityErrorCode = 0;
    host.pattern->SetOnAbilityErrorCodeCallback(
        [&abilityErrorCode](const UIExtensionOperationPhase& phase, int32_t code) { abilityErrorCode = code; });
    host.wrapper->InitForegroundCallback();
    host.wrapper->foregroundCallback_(OHOS::Rosen::WSError::WS_OK, 1000);
    EXPECT_EQ(abilityErrorCode, 1000);
    EXPECT_EQ(error.count, 3);
    host.wrapper->InitBackgroundCallback();
    host.wrapper->backgroundCallback_(OHOS::Rosen::WSError::WS_OK);
    host.wrapper->InitDestructionCallback();
    host.wrapper->destructionCallback_(OHOS::Rosen::WSError::WS_OK);
    EXPECT_EQ(error.count, 3);
}

/**
 * @tc.name: SessionWrapperImplTddCallbacks002
 * @tc.desc: Error callbacks keep the window manager error code when the host follows the old version convention.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCallbacks002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    ASSERT_TRUE(host.pattern->IsCompatibleOldVersion());
    ErrorRecorder error;
    error.Listen(host.pattern);
    constexpr int32_t rawErrorCode = static_cast<int32_t>(OHOS::Rosen::WSError::WS_DO_NOTHING);

    host.wrapper->InitForegroundCallback();
    host.wrapper->foregroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING, 0);
    EXPECT_EQ(error.code, rawErrorCode);
    host.wrapper->InitBackgroundCallback();
    host.wrapper->backgroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING);
    EXPECT_EQ(error.code, rawErrorCode);
    host.wrapper->InitDestructionCallback();
    host.wrapper->destructionCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING);
    EXPECT_EQ(error.code, rawErrorCode);
    EXPECT_EQ(error.count, 3);
}

/**
 * @tc.name: SessionWrapperImplTddCallbacks003
 * @tc.desc: Session callbacks stop when the task executor captured at init time is released.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCallbacks003, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    {
        auto taskExecutor = AceType::MakeRefPtr<MockTaskExecutor>();
        host.wrapper->taskExecutor_ = taskExecutor;
        host.wrapper->InitAllCallback();
    }
    // Only the weak reference inside the callbacks is left.
    host.wrapper->taskExecutor_ = nullptr;
    auto sessionCallbacks = host.wrapper->session_->GetExtensionSessionEventCallback();
    ASSERT_NE(sessionCallbacks, nullptr);
    AAFwk::Want want;
    AAFwk::WantParams params;

    EXPECT_NO_FATAL_FAILURE(host.wrapper->foregroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING, 0));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->backgroundCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->destructionCallback_(OHOS::Rosen::WSError::WS_DO_NOTHING));
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->transferAbilityResultFunc_(0, want));
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->transferExtensionDataFunc_(params));
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyRemoteReadyFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifySyncOnFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyAsyncOnFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyBindModalFunc_());
    EXPECT_NO_FATAL_FAILURE(sessionCallbacks->notifyExtensionEventFunc_(100));
}

/**
 * @tc.name: SessionWrapperImplTddCallbacks004
 * @tc.desc: Session callbacks stop when the host pattern is gone.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCallbacks004, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    host.wrapper->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    host.wrapper->InitAllCallback();
    host.wrapper->hostPattern_ = nullptr;
    auto sessionCallbacks = host.wrapper->session_->GetExtensionSessionEventCallback();
    ASSERT_NE(sessionCallbacks, nullptr);
    AAFwk::Want want;
    AAFwk::WantParams params;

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
}

/**
 * @tc.name: SessionWrapperImplTddCallbacks005
 * @tc.desc: transferAbilityResultFunc_ fires onTerminated instead of onResult for a host that registered an
 *           onTerminated callback.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCallbacks005, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    int32_t resultCount = 0;
    int32_t terminatedCode = -1;
    bool terminatedWithNullWant = false;
    host.pattern->SetOnResultCallback([&resultCount](int32_t code, const AAFwk::Want& want) { resultCount++; });
    host.pattern->SetOnTerminatedCallback([&terminatedCode, &terminatedWithNullWant](
        int32_t code, const RefPtr<WantWrap>& wantWrap) {
        terminatedCode = code;
        terminatedWithNullWant = wantWrap == nullptr;
    });
    ASSERT_FALSE(host.pattern->IsCompatibleOldVersion());
    host.wrapper->InitTransferAbilityResultFunc();

    auto sessionCallbacks = host.wrapper->session_->GetExtensionSessionEventCallback();
    ASSERT_NE(sessionCallbacks, nullptr);
    AAFwk::Want want;
    want.SetParam("tdd.key", std::string("tdd.value"));
    sessionCallbacks->transferAbilityResultFunc_(1234, want);

    EXPECT_EQ(resultCount, 0);
    EXPECT_EQ(terminatedCode, 1234);
    EXPECT_FALSE(terminatedWithNullWant);
}

/**
 * @tc.name: SessionWrapperImplTddCallbacks006
 * @tc.desc: transferAbilityResultFunc_ fires onResult for a host that follows the old version convention.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCallbacks006, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    ASSERT_TRUE(host.pattern->IsCompatibleOldVersion());
    int32_t resultCount = 0;
    int32_t resultCode = -1;
    std::string resultValue;
    host.pattern->SetOnResultCallback([&resultCount, &resultCode, &resultValue](
        int32_t code, const AAFwk::Want& want) {
        resultCount++;
        resultCode = code;
        resultValue = want.GetStringParam("tdd.key");
    });
    host.wrapper->InitTransferAbilityResultFunc();

    auto sessionCallbacks = host.wrapper->session_->GetExtensionSessionEventCallback();
    ASSERT_NE(sessionCallbacks, nullptr);
    AAFwk::Want want;
    want.SetParam("tdd.key", std::string("tdd.value"));
    sessionCallbacks->transferAbilityResultFunc_(56, want);

    EXPECT_EQ(resultCount, 1);
    EXPECT_EQ(resultCode, 56);
    EXPECT_EQ(resultValue, "tdd.value");
}

/**
 * @tc.name: SessionWrapperImplTddCallbacks007
 * @tc.desc: Session callbacks deliver the provider data to the host callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCallbacks007, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    int32_t receiveCount = 0;
    int32_t remoteReadyCount = 0;
    int32_t syncCount = 0;
    int32_t asyncCount = 0;
    int32_t bindModalCount = 0;
    host.pattern->SetOnReceiveCallback([&receiveCount](const AAFwk::WantParams& params) {
        receiveCount++;
        EXPECT_EQ(params.GetStringParam("tdd.key"), "tdd.value");
    });
    host.pattern->SetOnRemoteReadyCallback(
        [&remoteReadyCount](const RefPtr<UIExtensionProxy>& proxy) { remoteReadyCount++; });
    host.pattern->SetSyncCallbacks(std::list<std::function<void(const RefPtr<UIExtensionProxy>&)>> {
        [&syncCount](const RefPtr<UIExtensionProxy>& proxy) { syncCount++; } });
    host.pattern->SetAsyncCallbacks(std::list<std::function<void(const RefPtr<UIExtensionProxy>&)>> {
        [&asyncCount](const RefPtr<UIExtensionProxy>& proxy) { asyncCount++; } });
    host.pattern->SetBindModalCallback([&bindModalCount]() { bindModalCount++; });
    host.wrapper->InitAllCallback();

    auto sessionCallbacks = host.wrapper->session_->GetExtensionSessionEventCallback();
    ASSERT_NE(sessionCallbacks, nullptr);
    AAFwk::WantParams params;
    params.SetParam("tdd.key", AAFwk::String::Box("tdd.value"));
    sessionCallbacks->transferExtensionDataFunc_(params);
    sessionCallbacks->notifyRemoteReadyFunc_();
    sessionCallbacks->notifySyncOnFunc_();
    sessionCallbacks->notifyAsyncOnFunc_();
    sessionCallbacks->notifyBindModalFunc_();
    // An unknown event id is ignored by the host pattern.
    sessionCallbacks->notifyExtensionEventFunc_(100);

    EXPECT_EQ(receiveCount, 1);
    EXPECT_EQ(remoteReadyCount, 1);
    EXPECT_EQ(syncCount, 1);
    EXPECT_EQ(asyncCount, 1);
    EXPECT_EQ(bindModalCount, 1);
}

/**
 * @tc.name: SessionWrapperImplTddCallbacks008
 * @tc.desc: notifyGetAvoidAreaByTypeFunc_ and getStatusBarHeightFunc_ resolve the container by instance id.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddCallbacks008, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    Rosen::AvoidArea avoidArea;
    avoidArea.topRect_ = { 0, 120, 720, 60 };
    auto container = Platform::AceContainer::GetContainer(host.wrapper->instanceId_);
    ASSERT_NE(container, nullptr);

    host.wrapper->InitNotifyGetAvoidAreaByTypeFunc();
    host.wrapper->InitGetStatusBarHeightFunc();
    auto sessionCallbacks = host.wrapper->session_->GetExtensionSessionEventCallback();
    ASSERT_NE(sessionCallbacks, nullptr);
    auto retAvoidArea = sessionCallbacks->notifyGetAvoidAreaByTypeFunc_(Rosen::AvoidAreaType::TYPE_SYSTEM, 12);
    EXPECT_EQ(retAvoidArea.topRect_.posX_, container->GetAvoidAreaByType(
        Rosen::AvoidAreaType::TYPE_SYSTEM, 12).topRect_.posX_);
    EXPECT_EQ(sessionCallbacks->getStatusBarHeightFunc_(), container->GetStatusBarHeight());

    // Mock container -2 does not exist, default values are returned.
    host.wrapper->instanceId_ = -2;
    host.wrapper->InitNotifyGetAvoidAreaByTypeFunc();
    host.wrapper->InitGetStatusBarHeightFunc();
    retAvoidArea = sessionCallbacks->notifyGetAvoidAreaByTypeFunc_(Rosen::AvoidAreaType::TYPE_SYSTEM, 12);
    EXPECT_EQ(retAvoidArea.topRect_.posX_, Rosen::AvoidArea().topRect_.posX_);
    EXPECT_EQ(sessionCallbacks->getStatusBarHeightFunc_(), 0);
}

/**
 * @tc.name: SessionWrapperImplTddDisconnect001
 * @tc.desc: OnDisconnect reports the abnormal exit or fires onTerminated for a host with an onTerminated callback.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddDisconnect001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    ErrorRecorder error;
    error.Listen(host.pattern);
    int32_t terminatedCode = -1;
    host.pattern->SetOnTerminatedCallback(
        [&terminatedCode](int32_t code, const RefPtr<WantWrap>& wantWrap) { terminatedCode = code; });
    ASSERT_FALSE(host.pattern->IsCompatibleOldVersion());

    host.wrapper->OnDisconnect(true);
    EXPECT_EQ(error.code, ERROR_CODE_UIEXTENSION_EXITED_ABNORMALLY);
    EXPECT_EQ(error.name, "extension_exit_abnormally");
    EXPECT_EQ(terminatedCode, -1);

    host.wrapper->OnDisconnect(false);
    EXPECT_EQ(terminatedCode, 0);
    EXPECT_EQ(error.count, 1);
}

/**
 * @tc.name: SessionWrapperImplTddDisconnect002
 * @tc.desc: OnDisconnect fires onRelease for a host that follows the old version convention.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddDisconnect002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    ASSERT_TRUE(host.pattern->IsCompatibleOldVersion());
    ErrorRecorder error;
    error.Listen(host.pattern);
    std::vector<int32_t> releaseCodes;
    host.pattern->SetOnReleaseCallback([&releaseCodes](int32_t code) { releaseCodes.push_back(code); });

    host.wrapper->OnDisconnect(true);
    host.wrapper->OnDisconnect(false);

    ASSERT_EQ(releaseCodes.size(), 2u);
    EXPECT_EQ(releaseCodes[0], 1);
    EXPECT_EQ(releaseCodes[1], 0);
    EXPECT_EQ(error.count, 0);
}

/**
 * @tc.name: SessionWrapperImplTddProviderEvents001
 * @tc.desc: OnConnect, OnExtensionDetachToDisplay and OnAccessibilityEvent tolerate a session id that differs
 *           from the host pattern session id.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddProviderEvents001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host, 1);
    ASSERT_NE(host.wrapper->GetSessionId(), host.pattern->GetSessionId());
    ErrorRecorder error;
    error.Listen(host.pattern);

    EXPECT_NO_FATAL_FAILURE(host.wrapper->OnExtensionDetachToDisplay());
    EXPECT_NO_FATAL_FAILURE(host.wrapper->OnAccessibilityEvent(Accessibility::AccessibilityEventInfo(), 1));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->OnConnect());
    EXPECT_EQ(error.count, 0);
}

/**
 * @tc.name: SessionWrapperImplTddProviderEvents002
 * @tc.desc: OnConnect stops when the session was released before the posted task ran.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddProviderEvents002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    auto taskExecutor = AceType::MakeRefPtr<DeferredTaskExecutor>();
    host.wrapper->taskExecutor_ = taskExecutor;

    host.wrapper->OnConnect();
    ASSERT_EQ(taskExecutor->PendingTaskCount(), 1u);
    // The session is gone before the task runs.
    host.wrapper->session_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(taskExecutor->RunPendingTasks());
    EXPECT_EQ(taskExecutor->PendingTaskCount(), 0u);
}

/**
 * @tc.name: SessionWrapperImplTddWindowScene001
 * @tc.desc: A scene board host without a window scene node reports an invalid window scene id, and the
 *           occupied area still follows the window scene rect.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddWindowScene001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    EXPECT_EQ(host.wrapper->GetWindowScene(), nullptr);
    EXPECT_EQ(host.wrapper->GetWindowSceneId(), TDD_INVALID_WINDOW_ID);
    Rosen::WSRect defaultRect = { 0, 0, 0, 0 };
    EXPECT_EQ(host.wrapper->GetWindowSceneRect().width_, defaultRect.width_);
    EXPECT_EQ(host.wrapper->GetWindowSceneRect().height_, defaultRect.height_);

    // The UIExtension host is a scene board window (mock instance id 3), the occupied area is computed
    // from the window scene rect.
    host.wrapper->instanceId_ = 3;
    auto container = Platform::AceContainer::GetContainer(host.wrapper->instanceId_);
    ASSERT_NE(container, nullptr);
    EXPECT_TRUE(container->IsSceneBoardWindow());
    auto info = sptr<Rosen::OccupiedAreaChangeInfo>::MakeSptr();
    info->rect_.height_ = 300;
    host.wrapper->displayArea_ = RectF(0.0f, 0.0f, 720.0f, 2400.0f);
    host.wrapper->isNotifyOccupiedAreaChange_ = true;
    EXPECT_TRUE(host.wrapper->InnerNotifyOccupiedAreaChangeInfo(info, false, 1));
    host.wrapper->isNotifyOccupiedAreaChange_ = false;
    EXPECT_FALSE(host.wrapper->InnerNotifyOccupiedAreaChangeInfo(info, false, 2));
    host.wrapper->hostPattern_ = nullptr;
    EXPECT_EQ(host.wrapper->GetDisplayAreaWithWindowScene(), host.wrapper->displayArea_);
}

/**
 * @tc.name: SessionWrapperImplTddParent001
 * @tc.desc: UpdateExtensionParent, NotifyExtensionParentChanged and UpdateWindowSceneId return early when a
 *           prerequisite is missing, GetCallerPersistentId depends on the host window kind.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddParent001, TestSize.Level1)
{
    auto host = MakeSessionHost();

    // Scene board host: the window scene id is the caller persistent id, no window scene is attached.
    host.wrapper->instanceId_ = 3;
    auto container = Platform::AceContainer::GetContainer(host.wrapper->instanceId_);
    ASSERT_NE(container, nullptr);
    auto pipeline = container->GetPipelineContext();
    ASSERT_NE(pipeline, nullptr);
    EXPECT_TRUE(container->IsSceneBoardWindow());
    EXPECT_EQ(host.wrapper->GetCallerPersistentId(pipeline), TDD_INVALID_WINDOW_ID);

    // A host that is neither a dynamic component nor a scene board reports its window id.
    host.wrapper->instanceId_ = 1;
    container = Platform::AceContainer::GetContainer(host.wrapper->instanceId_);
    pipeline = container->GetPipelineContext();
    ASSERT_NE(pipeline, nullptr);
    EXPECT_FALSE(container->IsSceneBoardWindow());
    EXPECT_EQ(host.wrapper->GetCallerPersistentId(pipeline), static_cast<int32_t>(pipeline->GetWindowId()));

    // Without a session nothing is updated. The parent update itself requests the ability manager of the
    // system through the window manager and is not driven from the unit test.
    host.wrapper->windowSceneId_ = 7;
    host.wrapper->UpdateWindowSceneId();
    EXPECT_EQ(host.wrapper->windowSceneId_, 7u);
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateExtensionParent(1, 2));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyExtensionParentChanged());

    // Without a host pattern the caller persistent id is still resolved from the container.
    host.wrapper->hostPattern_ = nullptr;
    EXPECT_EQ(host.wrapper->GetCallerPersistentId(pipeline), static_cast<int32_t>(pipeline->GetWindowId()));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateExtensionParent(1, 2));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyExtensionParentChanged());
    host.wrapper->hostPattern_ = host.pattern;

    // Mock container -2 does not exist.
    host.wrapper->instanceId_ = -2;
    EXPECT_EQ(host.wrapper->GetCallerPersistentId(pipeline), 0);
    EXPECT_EQ(host.wrapper->GetCallerPersistentId(nullptr), 0);
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateExtensionParent(1, 2));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyExtensionParentChanged());
    host.wrapper->UpdateWindowSceneId();
    EXPECT_EQ(host.wrapper->windowSceneId_, 7u);
}

/**
 * @tc.name: SessionWrapperImplTddInstanceId001
 * @tc.desc: UpdateInstanceId ignores an unchanged id and a container without task executor, otherwise it rebinds
 *           the task executor and the callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddInstanceId001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    host.wrapper->instanceId_ = 200;
    auto taskExecutor = host.wrapper->taskExecutor_;

    host.wrapper->UpdateInstanceId(200);
    EXPECT_EQ(host.wrapper->taskExecutor_, taskExecutor);

    // The container has no task executor.
    auto containerExecutor = MockContainer::Current()->taskExecutor_;
    MockContainer::Current()->taskExecutor_ = nullptr;
    host.wrapper->UpdateInstanceId(301);
    EXPECT_EQ(host.wrapper->instanceId_, 200);
    EXPECT_EQ(host.wrapper->taskExecutor_, taskExecutor);
    MockContainer::Current()->taskExecutor_ = containerExecutor;

    // Without a session the instance id and the task executor are re-bound and the callbacks are left
    // untouched. A valid session would also inform the provider about the new parent, which needs the
    // ability manager of the system.
    EXPECT_EQ(host.wrapper->session_, nullptr);
    host.wrapper->UpdateInstanceId(301);
    EXPECT_EQ(host.wrapper->instanceId_, 301);
    EXPECT_EQ(host.wrapper->GetInstanceId(), 301);
    EXPECT_EQ(host.wrapper->taskExecutor_, containerExecutor);
    EXPECT_EQ(host.wrapper->foregroundCallback_, nullptr);
    EXPECT_EQ(host.wrapper->backgroundCallback_, nullptr);
}

/**
 * @tc.name: SessionWrapperImplTddForeground001
 * @tc.desc: NotifyForeground sends the current viewport config only when the host flags a change and recreates
 *           the foreground callback that was moved into the activate request.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddForeground001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AAFwk::Want want;
    SessionConfig config;
    host.wrapper->instanceId_ = 1;
    host.wrapper->CreateSession(want, config);
    ASSERT_NE(host.wrapper->session_, nullptr);
    ASSERT_NE(host.wrapper->foregroundCallback_, nullptr);

    // Viewport config unchanged: the session viewport config is not re-sent.
    ASSERT_FALSE(host.pattern->IsViewportConfigChanged());
    host.wrapper->NotifyForeground();
    EXPECT_EQ(host.wrapper->foregroundCallback_, nullptr);

    // The moved callback is re-initialized, a changed viewport config is pushed to the provider.
    SessionViewportConfig sessionViewportConfig;
    sessionViewportConfig.density_ = 3.25;
    host.pattern->SetSessionViewportConfig(sessionViewportConfig);
    host.pattern->SetViewportConfigChanged(true);
    host.wrapper->NotifyForeground();
    EXPECT_FALSE(host.pattern->IsViewportConfigChanged());
    EXPECT_EQ(host.wrapper->foregroundCallback_, nullptr);

    // Missing prerequisites are tolerated.
    auto session = host.wrapper->session_;
    host.wrapper->session_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyForeground());
    host.wrapper->session_ = session;
    host.wrapper->instanceId_ = -2;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyForeground());
    host.wrapper->instanceId_ = 1;
    host.wrapper->hostPattern_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyForeground());
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateSessionViewportConfig());
    host.wrapper->hostPattern_ = host.pattern;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateSessionViewportConfig());
}

/**
 * @tc.name: SessionWrapperImplTddForeground002
 * @tc.desc: NotifyBackground and NotifyDestroy move the error callbacks into the request only when errors are
 *           handled.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddForeground002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    host.wrapper->InitBackgroundCallback();
    host.wrapper->InitDestructionCallback();
    ASSERT_EQ(host.wrapper->backgroundCallback_, nullptr);
    ASSERT_EQ(host.wrapper->destructionCallback_, nullptr);

    // Without a session the callbacks are left untouched.
    host.wrapper->NotifyBackground(true);
    host.wrapper->NotifyDestroy(true);
    EXPECT_EQ(host.wrapper->backgroundCallback_, nullptr);
    EXPECT_EQ(host.wrapper->destructionCallback_, nullptr);

    AttachSession(host);
    host.wrapper->InitBackgroundCallback();
    host.wrapper->InitDestructionCallback();
    ASSERT_NE(host.wrapper->backgroundCallback_, nullptr);
    ASSERT_NE(host.wrapper->destructionCallback_, nullptr);

    host.wrapper->NotifyBackground(true);
    EXPECT_EQ(host.wrapper->backgroundCallback_, nullptr);
    host.wrapper->NotifyBackground(false);
    host.wrapper->NotifyDestroy(true);
    EXPECT_EQ(host.wrapper->destructionCallback_, nullptr);
    host.wrapper->NotifyDestroy(false);
    host.wrapper->NotifyDestroy();
    host.wrapper->NotifyCreate();
    host.wrapper->NotifyConfigurationUpdate();
}

/**
 * @tc.name: SessionWrapperImplTddSession001
 * @tc.desc: Session related entry points return early without a session and work with a session.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddSession001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AAFwk::WantParams params;
    AAFwk::WantParams replyParams;
    AAFwk::Want data;
    AAFwk::Want reply;
    std::vector<std::string> dumpParams = { "-tdd" };
    std::vector<std::string> dumpInfo;
    auto keyEvent = std::make_shared<OHOS::MMI::KeyEvent>(1);
    auto pointerEvent = std::make_shared<OHOS::MMI::PointerEvent>(1);

    EXPECT_EQ(host.wrapper->GetSurfaceNode(), nullptr);
    EXPECT_EQ(host.wrapper->GetWant(), nullptr);
    EXPECT_FALSE(host.wrapper->IsSessionValid());
    EXPECT_EQ(host.wrapper->GetSessionId(), 0);
    EXPECT_EQ(host.wrapper->SendDataSync(params, replyParams),
        static_cast<int32_t>(Rosen::WSErrorCode::WS_ERROR_TRANSFER_DATA_FAILED));
    host.wrapper->SendDataAsync(params);
    host.wrapper->NotifyUieDump(dumpParams, dumpInfo);
    host.wrapper->TransferAccessibilityHoverEvent(1.0f, 2.0f, 3, 4, 5);
    host.wrapper->TransferAccessibilityChildTreeRegister(1, 2, 3);
    host.wrapper->TransferAccessibilityChildTreeDeregister();
    host.wrapper->TransferAccessibilityDumpChildInfo(dumpParams, dumpInfo);
    host.wrapper->NotifyHostWindowMode(1);
    host.wrapper->OnReleaseDone();
    EXPECT_FALSE(host.wrapper->SendBusinessDataSyncReply(UIContentBusinessCode::EVENT_PROXY, data, reply,
        RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        UIContentBusinessCode::EVENT_PROXY, data, BusinessDataSendType::ASYNC, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        UIContentBusinessCode::EVENT_PROXY, data, BusinessDataSendType::SYNC, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->RegisterDataConsumer());
    EXPECT_EQ(host.wrapper->GetReasonDump(), static_cast<uint32_t>(Rosen::SizeChangeReason::UNDEFINED));

    AttachSession(host);
    ASSERT_NE(host.wrapper->session_->GetExtensionDataHandler(), nullptr);
    EXPECT_TRUE(host.wrapper->IsSessionValid());
    EXPECT_NO_FATAL_FAILURE(host.wrapper->GetSurfaceNode());
    host.wrapper->SendDataAsync(params);
    host.wrapper->NotifyUieDump(dumpParams, dumpInfo);
    host.wrapper->TransferAccessibilityHoverEvent(1.0f, 2.0f, 3, 4, 5);
    host.wrapper->TransferAccessibilityChildTreeRegister(1, 2, 3);
    host.wrapper->TransferAccessibilityChildTreeDeregister();
    host.wrapper->TransferAccessibilityDumpChildInfo(dumpParams, dumpInfo);
    host.wrapper->NotifyHostWindowMode(1);
    host.wrapper->OnReleaseDone();
    EXPECT_FALSE(host.wrapper->IsSessionValid());
    EXPECT_EQ(host.wrapper->GetSessionId(), 0);
}

/**
 * @tc.name: SessionWrapperImplTddSession002
 * @tc.desc: DestroySession releases the session, the consumer and the custom want.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddSession002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    host.wrapper->DestroySession();
    AttachSession(host);
    AAFwk::Want want;
    host.wrapper->customWant_ = std::make_shared<AAFwk::Want>(want);
    ASSERT_NE(host.wrapper->session_->GetExtensionDataHandler(), nullptr);
    host.wrapper->DestroySession();
    EXPECT_EQ(host.wrapper->session_, nullptr);
    EXPECT_EQ(host.wrapper->customWant_, nullptr);
    EXPECT_EQ(host.wrapper->persistentId_, 0);

    // A session without a data handler can still be destroyed.
    AttachSession(host);
    host.wrapper->session_->dataHandler_ = nullptr;
    EXPECT_EQ(host.wrapper->session_->GetExtensionDataHandler(), nullptr);
    host.wrapper->DestroySession();
    EXPECT_EQ(host.wrapper->session_, nullptr);
}

/**
 * @tc.name: SessionWrapperImplTddSession003
 * @tc.desc: A second data consumer registration for the same subsystem fails and business data is refused without
 *           a data handler.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddSession003, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    AAFwk::Want data;
    AAFwk::Want reply;
    ASSERT_TRUE(host.wrapper->RegisterDataConsumer());
    EXPECT_FALSE(host.wrapper->RegisterDataConsumer());

    host.wrapper->DestroySession();
    AttachSession(host);
    host.wrapper->session_->dataHandler_ = nullptr;
    EXPECT_FALSE(host.wrapper->RegisterDataConsumer());
    EXPECT_FALSE(host.wrapper->SendBusinessDataSyncReply(UIContentBusinessCode::EVENT_PROXY, data, reply,
        RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        UIContentBusinessCode::EVENT_PROXY, data, BusinessDataSendType::ASYNC, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        UIContentBusinessCode::EVENT_PROXY, data, BusinessDataSendType::SYNC, RSSubsystemId::ARKUI_UIEXT));
    host.wrapper->NotifyHostWindowMode(1);
    host.wrapper->ReDispatchWantParams();
}

/**
 * @tc.name: SessionWrapperImplTddBusinessData001
 * @tc.desc: Business data of the host session is sent through the IPC peer of the provider, so a send fails in
 *           the test even with a registered consumer, asynchronous sends do not check the result.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddBusinessData001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    constexpr auto businessCode = UIContentBusinessCode::EVENT_PROXY;
    int32_t receiveCount = 0;
    host.pattern->RegisterUIExtBusinessConsumeCallback(businessCode,
        [&receiveCount](const AAFwk::Want& want) {
            receiveCount++;
            return 0;
        });
    AAFwk::Want data;
    AAFwk::Want reply;

    // Without a registered consumer the data handler refuses the transfer.
    EXPECT_FALSE(host.wrapper->SendBusinessDataSyncReply(businessCode, data, reply, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        businessCode, data, BusinessDataSendType::SYNC, RSSubsystemId::ARKUI_UIEXT));

    // The registered consumer lives in the provider process, the IPC peer is missing in the test.
    ASSERT_TRUE(host.wrapper->RegisterDataConsumer());
    EXPECT_FALSE(host.wrapper->SendBusinessDataSyncReply(businessCode, data, reply, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        businessCode, data, BusinessDataSendType::SYNC, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_EQ(receiveCount, 0);
    // Asynchronous sends do not look at the result of the data handler.
    EXPECT_TRUE(host.wrapper->SendBusinessData(
        businessCode, data, BusinessDataSendType::ASYNC, RSSubsystemId::ARKUI_UIEXT));

    // A second consumer registration for the same subsystem is refused.
    EXPECT_FALSE(host.wrapper->RegisterDataConsumer());
}

/**
 * @tc.name: SessionWrapperImplTddBusinessData002
 * @tc.desc: DispatchExtensionDataToHostWindow needs a task executor.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddBusinessData002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    // Without a task executor nothing is dispatched to the host window.
    host.wrapper->taskExecutor_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->DispatchExtensionDataToHostWindow(
        static_cast<uint32_t>(UIContentBusinessCode::WINDOW_CODE_BEGIN), AAFwk::Want()));
    host.wrapper->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    host.wrapper->DispatchExtensionDataToHostWindow(
        static_cast<uint32_t>(UIContentBusinessCode::WINDOW_CODE_BEGIN), AAFwk::Want());
}

/**
 * @tc.name: SessionWrapperImplTddBusinessData003
 * @tc.desc: PostBusinessDataConsumeAsync and PostBusinessDataConsumeSyncReply need a task executor and a live
 *           host pattern with a matching session id.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddBusinessData003, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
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
            wantReply = AAFwk::Want();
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

    AttachSession(host, 1);
    ASSERT_NE(host.wrapper->GetSessionId(), host.pattern->GetSessionId());
    host.wrapper->PostBusinessDataConsumeAsync(static_cast<uint32_t>(businessCode), data);
    host.wrapper->PostBusinessDataConsumeSyncReply(static_cast<uint32_t>(businessCode), data, reply);
    host.wrapper->DispatchExtensionDataToHostWindow(static_cast<uint32_t>(businessCode), data);
    EXPECT_EQ(receiveCount, 0);
    EXPECT_EQ(receiveReplyCount, 0);

    AttachSession(host);
    host.wrapper->PostBusinessDataConsumeAsync(static_cast<uint32_t>(businessCode), data);
    EXPECT_EQ(receiveCount, 1);
    // The reply of the host callback is handed back through the reply reference of the caller.
    reply = std::nullopt;
    host.wrapper->PostBusinessDataConsumeSyncReply(static_cast<uint32_t>(businessCode), data, reply);
    EXPECT_EQ(receiveReplyCount, 1);
    EXPECT_TRUE(reply.has_value());
    host.wrapper->DispatchExtensionDataToHostWindow(static_cast<uint32_t>(businessCode), data);
}

/**
 * @tc.name: SessionWrapperImplTddBusinessData004
 * @tc.desc: Business data of an undefined code is refused.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddBusinessData004, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    AAFwk::Want data;
    AAFwk::Want reply;

    EXPECT_FALSE(host.wrapper->SendBusinessDataSyncReply(UIContentBusinessCode::UNDEFINED, data, reply,
        RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        UIContentBusinessCode::UNDEFINED, data, BusinessDataSendType::ASYNC, RSSubsystemId::ARKUI_UIEXT));
    EXPECT_FALSE(host.wrapper->SendBusinessData(
        UIContentBusinessCode::UNDEFINED, data, BusinessDataSendType::SYNC, RSSubsystemId::ARKUI_UIEXT));
}

/**
 * @tc.name: SessionWrapperImplTddEvents001
 * @tc.desc: Key, pointer and focus events report their result by session state.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddEvents001, TestSize.Level1)
{
    auto host = MakeSessionHost();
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
    EXPECT_FALSE(host.wrapper->NotifyPointerEventAsync(nullptr));
    EXPECT_FALSE(host.wrapper->NotifyKeyEventAsync(nullptr));
    EXPECT_FALSE(host.wrapper->NotifyAxisEventAsync(nullptr));

    AttachSession(host);
    EXPECT_TRUE(host.wrapper->NotifyFocusEventAsync(true));
    EXPECT_TRUE(host.wrapper->NotifyFocusEventAsync(false));
    EXPECT_TRUE(host.wrapper->NotifyFocusStateAsync(true));
    EXPECT_TRUE(host.wrapper->NotifyFocusStateAsync(false));
    EXPECT_TRUE(host.wrapper->NotifyKeyEventAsync(keyEvent, true));
    // NotifyPointerEventAsync and NotifyKeyEventAsync(keyEvent) always report false.
    EXPECT_FALSE(host.wrapper->NotifyPointerEventAsync(pointerEvent));
    EXPECT_FALSE(host.wrapper->NotifyKeyEventAsync(keyEvent));
    EXPECT_FALSE(host.wrapper->NotifyKeyEventAsync(nullptr));
    EXPECT_FALSE(host.wrapper->NotifyBackPressedAsync());
    EXPECT_FALSE(host.wrapper->NotifyAxisEventAsync(nullptr));
}

/**
 * @tc.name: SessionWrapperImplTddEvents002
 * @tc.desc: NotifyKeyEventSync does not report an event timeout when the host pattern is gone.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddEvents002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    ErrorRecorder error;
    error.Listen(host.pattern);
    auto keyEvent = std::make_shared<OHOS::MMI::KeyEvent>(9);

    // The real window session never times out in the test environment.
    EXPECT_FALSE(host.wrapper->NotifyKeyEventSync(keyEvent, false));
    EXPECT_EQ(error.count, 0);

    host.wrapper->hostPattern_ = nullptr;
    EXPECT_FALSE(host.wrapper->NotifyKeyEventSync(keyEvent, true));
    EXPECT_EQ(error.count, 0);
}

/**
 * @tc.name: SessionWrapperImplTddDisplayArea001
 * @tc.desc: NotifyDisplayArea uses the parent session for the size change reason and applies a pending
 *           transaction for rotations.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddDisplayArea001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    RectF displayArea(100.0f, 100.0f, 300.0f, 400.0f);

    // No parent session and a rotation reason: the session reason is reset to UNDEFINED.
    host.wrapper->session_->UpdateSizeChangeReason(Rosen::SizeChangeReason::ROTATION);
    host.wrapper->NotifyDisplayArea(displayArea);
    EXPECT_EQ(host.wrapper->reason_, static_cast<uint32_t>(Rosen::SizeChangeReason::ROTATION));
    EXPECT_EQ(host.wrapper->GetReasonDump(), static_cast<uint32_t>(Rosen::SizeChangeReason::ROTATION));
    EXPECT_EQ(host.wrapper->session_->GetSizeChangeReason(), Rosen::SizeChangeReason::UNDEFINED);

    // A parent session provides reason and persistent id.
    Rosen::SessionInfo parentInfo;
    auto parentSession = sptr<Rosen::ExtensionSession>::MakeSptr(parentInfo);
    parentSession->UpdateSizeChangeReason(Rosen::SizeChangeReason::SNAPSHOT_ROTATION);
    host.wrapper->session_->parentSession_ = parentSession;
    host.wrapper->NotifyDisplayArea(displayArea);
    EXPECT_EQ(host.wrapper->reason_, static_cast<uint32_t>(Rosen::SizeChangeReason::SNAPSHOT_ROTATION));
    EXPECT_EQ(host.wrapper->session_->GetSizeChangeReason(), Rosen::SizeChangeReason::UNDEFINED);

    // The pending transaction of the rotation is consumed and its duration is set.
    auto rsTransaction = std::make_shared<Rosen::RSTransaction>();
    host.wrapper->NotifySizeChangeReason(WindowSizeChangeReason::SNAPSHOT_ROTATION, rsTransaction);
    ASSERT_FALSE(host.wrapper->transaction_.expired());
    host.wrapper->NotifyDisplayArea(displayArea);
    EXPECT_TRUE(host.wrapper->transaction_.expired());

    // The safe area info is optional.
    host.wrapper->uiExtensionSafeInfo_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyDisplayArea(displayArea));
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyOriginAvoidArea(Rosen::AvoidArea(),
        static_cast<uint32_t>(Rosen::AvoidAreaType::TYPE_SYSTEM), WindowSizeChangeReason::UNDEFINED));
    host.wrapper->session_ = nullptr;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->NotifyOriginAvoidArea(Rosen::AvoidArea(),
        static_cast<uint32_t>(Rosen::AvoidAreaType::TYPE_SYSTEM), WindowSizeChangeReason::UNDEFINED));
}

/**
 * @tc.name: SessionWrapperImplTddDisplayArea002
 * @tc.desc: NotifyOriginAvoidArea skips rotations and forwards other reasons with the collected avoid areas.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddDisplayArea002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    Rosen::SessionInfo sessionInfo;
    host.wrapper->session_ = new TddUpdateRectSession(sessionInfo);
    host.wrapper->displayArea_ = RectF(10.5f, 20.4f, 300.6f, 400.2f);
    auto& record = g_tddUpdateRectRecord;
    Rosen::AvoidArea avoidArea;
    avoidArea.topRect_ = { 0, 90, 720, 90 };

    record.Reset();
    host.wrapper->NotifyOriginAvoidArea(avoidArea, static_cast<uint32_t>(Rosen::AvoidAreaType::TYPE_SYSTEM),
        WindowSizeChangeReason::SNAPSHOT_ROTATION);
    EXPECT_FALSE(record.called);
    // The avoid area is still cached for the session wrapper.
    ASSERT_NE(host.wrapper->uiExtensionSafeInfo_, nullptr);
    EXPECT_EQ(host.wrapper->uiExtensionSafeInfo_->GetAvoidArea().size(), 1u);

    record.Reset();
    host.wrapper->NotifyOriginAvoidArea(avoidArea, static_cast<uint32_t>(Rosen::AvoidAreaType::TYPE_SYSTEM),
        WindowSizeChangeReason::RESIZE);
    ASSERT_TRUE(record.called);
    EXPECT_EQ(record.reason, Rosen::SizeChangeReason::AVOID_AREA_CHANGE);
    EXPECT_EQ(record.updateReason, "NotifyOriginAvoidArea");
    EXPECT_TRUE(record.registerCallback);
    EXPECT_EQ(record.rect.posX_, 11);
    EXPECT_EQ(record.rect.posY_, 20);
    EXPECT_EQ(record.rect.width_, 301);
    EXPECT_EQ(record.rect.height_, 400);
    ASSERT_EQ(record.avoidAreas.size(), 1u);
    EXPECT_EQ(record.avoidAreas.begin()->second.topRect_.height_, 90u);
    record.Reset();
}

/**
 * @tc.name: SessionWrapperImplTddOccupiedArea001
 * @tc.desc: NotifyOccupiedAreaChangeInfo waits for the layout when the window rect changed.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddOccupiedArea001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    auto info = sptr<Rosen::OccupiedAreaChangeInfo>::MakeSptr();
    info->rect_.height_ = 500;
    host.wrapper->isNotifyOccupiedAreaChange_ = true;

    // The task executor is required.
    auto taskExecutor = host.wrapper->taskExecutor_;
    host.wrapper->taskExecutor_ = nullptr;
    EXPECT_FALSE(host.wrapper->NotifyOccupiedAreaChangeInfo(info, false));
    host.wrapper->taskExecutor_ = taskExecutor;
    EXPECT_FALSE(host.wrapper->NotifyOccupiedAreaChangeInfo(nullptr, false));
    host.wrapper->isNotifyOccupiedAreaChange_ = false;
    EXPECT_FALSE(host.wrapper->NotifyOccupiedAreaChangeInfo(info, false));
    host.wrapper->isNotifyOccupiedAreaChange_ = true;

    // A stale wait task is dropped, a task that does not wait is applied.
    host.wrapper->lastOccupiedAreaTime_ = 10;
    EXPECT_FALSE(host.wrapper->InnerNotifyOccupiedAreaChangeInfo(info, true, 9));
    EXPECT_EQ(host.wrapper->lastOccupiedAreaTime_, 10);
    EXPECT_TRUE(host.wrapper->InnerNotifyOccupiedAreaChangeInfo(info, false, 9));
    EXPECT_EQ(host.wrapper->lastOccupiedAreaTime_, 9);
    EXPECT_FALSE(host.wrapper->InnerNotifyOccupiedAreaChangeInfo(nullptr, false, 10));
    host.wrapper->isNotifyOccupiedAreaChange_ = false;
    EXPECT_FALSE(host.wrapper->InnerNotifyOccupiedAreaChangeInfo(info, false, 10));
    host.wrapper->isNotifyOccupiedAreaChange_ = true;
    // A closed keyboard is notified as well.
    info->rect_.height_ = 0;
    EXPECT_TRUE(host.wrapper->InnerNotifyOccupiedAreaChangeInfo(info, false, 11));
    info->rect_.height_ = 500;

    // The window rect differs from the one of the last display area, the change waits for the layout.
    host.wrapper->displayAreaWindow_ = Rect(-1, -1, 0, 0);
    EXPECT_NE(host.wrapper->displayAreaWindow_, MockPipelineContext::GetCurrentContext()->GetCurrentWindowRect());
    EXPECT_TRUE(host.wrapper->NotifyOccupiedAreaChangeInfo(info, true));
    EXPECT_GT(host.wrapper->lastOccupiedAreaTime_, 11);
}

/**
 * @tc.name: SessionWrapperImplTddOccupiedArea002
 * @tc.desc: The keyboard height is adjusted by the distance between the window and the display area.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddOccupiedArea002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AttachSession(host);
    auto info = sptr<Rosen::OccupiedAreaChangeInfo>::MakeSptr();
    info->rect_.height_ = 500;
    auto windowRect = MockPipelineContext::GetCurrentContext()->GetCurrentWindowRect();
    ASSERT_GT(windowRect.Height(), 0);

    // The display area ends above the window bottom: the keyboard height is reduced by the gap.
    host.wrapper->displayArea_ = RectF(0.0f, 0.0f, 720.0f, static_cast<float>(windowRect.Height()) - 200.0f);
    EXPECT_TRUE(host.wrapper->InnerNotifyOccupiedAreaChangeInfo(info, false, 1));
    EXPECT_EQ(host.wrapper->lastOccupiedAreaTime_, 1);

    // The window bottom is above the display area bottom: the keyboard height grows by the gap.
    host.wrapper->displayArea_ = RectF(0.0f, 0.0f, 720.0f, static_cast<float>(windowRect.Height()) + 200.0f);
    EXPECT_TRUE(host.wrapper->InnerNotifyOccupiedAreaChangeInfo(info, false, 2));

    // Without a keyboard height nothing is adjusted.
    info->rect_.height_ = 0;
    EXPECT_TRUE(host.wrapper->InnerNotifyOccupiedAreaChangeInfo(info, false, 3));
}

/**
 * @tc.name: SessionWrapperImplTddWant001
 * @tc.desc: UpdateWantPtr copies atomic service parameters into the menu bar config.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddWant001, TestSize.Level1)
{
    auto host = MakeSessionHost();
    ASSERT_NE(Platform::AceContainer::GetContainer(host.wrapper->GetInstanceId()), nullptr);
    AAFwk::Want want;
    want.SetParam("com.atomicservice.tdd.key", std::string("menu.value"));
    want.SetParam("tdd.key", std::string("keep.value"));
    auto wantPtr = std::make_shared<AAFwk::Want>(want);

    host.wrapper->UpdateWantPtr(wantPtr);

    ASSERT_NE(wantPtr, nullptr);
    auto& params = wantPtr->GetParams();
    // The atomic service parameter stays in the want and is copied into the menu bar config.
    EXPECT_EQ(params.GetStringParam("com.atomicservice.tdd.key"), "menu.value");
    EXPECT_EQ(params.GetStringParam("tdd.key"), "keep.value");
    auto configParam = params.GetWantParams(UIEXTENSION_CONFIG_FIELD_TDD);
    auto menuBarParam = configParam.GetWantParams(UIEXTENSION_CONFIG_MENUBAR_TDD);
    EXPECT_EQ(menuBarParam.GetStringParam("com.atomicservice.tdd.key"), "menu.value");
    EXPECT_EQ(menuBarParam.GetStringParam("tdd.key"), "");

    // A null want is ignored.
    std::shared_ptr<AAFwk::Want> nullWant;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateWantPtr(nullWant));
}

/**
 * @tc.name: SessionWrapperImplTddWant002
 * @tc.desc: UpdateConfigParamByContainerHandler leaves the config untouched for a container without a
 *           container handler.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddWant002, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AAFwk::WantParams configParam;
    const std::string nestingKey = "ohos.ace.uiextension.allowCrossProcessNesting";

    // The containers of the mock have no container handler, the config is not extended.
    host.wrapper->instanceId_ = 1;
    host.wrapper->UpdateConfigParamByContainerHandler(configParam);
    EXPECT_FALSE(GetBoolWantParam(configParam, nestingKey));
    host.wrapper->instanceId_ = 2;
    host.wrapper->UpdateConfigParamByContainerHandler(configParam);
    EXPECT_FALSE(GetBoolWantParam(configParam, nestingKey));

    // Mock container -2 does not exist.
    host.wrapper->instanceId_ = -2;
    EXPECT_NO_FATAL_FAILURE(host.wrapper->UpdateConfigParamByContainerHandler(configParam));
    EXPECT_FALSE(GetBoolWantParam(configParam, nestingKey));
}

/**
 * @tc.name: SessionWrapperImplTddWant003
 * @tc.desc: ReDispatchWantParams needs a session, a data handler and a container.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddWant003, TestSize.Level1)
{
    auto host = MakeSessionHost();
    AAFwk::Want want;
    host.wrapper->customWant_ = std::make_shared<AAFwk::Want>(want);

    host.wrapper->ReDispatchWantParams();
    AttachSession(host);
    host.wrapper->instanceId_ = -2;
    host.wrapper->ReDispatchWantParams();
    host.wrapper->instanceId_ = 1;
    host.wrapper->ReDispatchWantParams();
    ASSERT_NE(host.wrapper->session_->GetExtensionDataHandler(), nullptr);
    host.wrapper->session_->dataHandler_ = nullptr;
    host.wrapper->ReDispatchWantParams();
}

/**
 * @tc.name: SessionWrapperImplTddNodeId001
 * @tc.desc: GetFrameNodeId reports -1 for a missing host pattern or host node.
 * @tc.type: FUNC
 */
HWTEST_F(SessionWrapperImplTddTest, SessionWrapperImplTddNodeId001, TestSize.Level1)
{
    auto detachedPattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_EQ(detachedPattern->GetHost(), nullptr);
    auto wrapper = AceType::MakeRefPtr<SessionWrapperImpl>(
        detachedPattern, 1, false, SessionType::UI_EXTENSION_ABILITY);
    EXPECT_EQ(wrapper->uiExtensionId_, detachedPattern->GetUiExtensionId());
    EXPECT_EQ(wrapper->GetFrameNodeId(), -1);
    EXPECT_FALSE(wrapper->IsWindowModeFollowHost());
    EXPECT_FALSE(wrapper->NotifyFocusEventAsync(true));
    EXPECT_EQ(wrapper->GetWindowSceneId(), TDD_INVALID_WINDOW_ID);

    wrapper->hostPattern_ = nullptr;
    EXPECT_EQ(wrapper->GetFrameNodeId(), -1);
    EXPECT_FALSE(wrapper->IsWindowModeFollowHost());
    EXPECT_EQ(wrapper->GetWindowSceneId(), TDD_INVALID_WINDOW_ID);

    // The window mode follow host flag is read from the host pattern.
    auto host = MakeSessionHost();
    EXPECT_EQ(host.wrapper->GetFrameNodeId(), host.node->GetId());
    EXPECT_FALSE(host.wrapper->IsWindowModeFollowHost());
    host.pattern->SetIsWindowModeFollowHost(true);
    EXPECT_TRUE(host.wrapper->IsWindowModeFollowHost());
}
} // namespace OHOS::Ace::NG
