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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_RELAXED_INTERACTION_RELAXED_INTERACTION_MANAGER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_RELAXED_INTERACTION_RELAXED_INTERACTION_MANAGER_H

#include <chrono>
#include <cstdint>
#include <deque>
#include <functional>
#include <memory>
#include <string>

#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/relaxed_interaction/relaxed_interaction_types.h"

namespace OHOS::Ace {
class JsonValue;
} // namespace OHOS::Ace

namespace OHOS::Ace::NG {

class BaseExecutor;
class ExecutorGenerator;
class ExecutorChoreographer;
class PipelineContext;

class RelaxedInteractionManager : public AceType {
    DECLARE_ACE_TYPE(RelaxedInteractionManager, AceType);

public:
    explicit RelaxedInteractionManager(WeakPtr<PipelineContext> context);
    ~RelaxedInteractionManager() = default;

    ProcessResult ProcessCommand(const std::string& jsonStr);
    ProcessResult ProcessCommand(
        const std::string& jsonStr, const std::function<void(ExecutionState)>& finishCallback);
    ProcessResult ProcessCommand(const std::string& jsonStr,
        const std::function<void(ExecutionState)>& finishCallback, bool interruptibleByUser, bool isPcCommand = false);

    ExecutionState ExecuteNextStep();

    bool HasPendingWorkflow() const;
    bool IsContextAvailable() const;

    void Clear();
    void Clear(ExecutionState reason);

    // P2 security seam: stores the caller-provided deny policy, consulted by the deny
    // closure wired in the constructor; the production security-gate fallback stays armed.
    void SetDenyCallback(RelaxedDenyCallback callback);

    // P2 conflict matrix: input class of the workflow being executed.
    bool IsPointerClassInjectionRunning() const;
    bool IsKeyClassInjectionRunning() const;

    enum class UserInput { POINTER, KEY, OTHER };
    void InterruptForUserInput(UserInput input, bool interruptLegacy = true);

    // Per-command execution timeout; kept configurable for host tests.
    void SetCommandTimeoutMs(int32_t timeoutMs)
    {
        commandTimeoutMs_ = timeoutMs > 0 ? timeoutMs : DEFAULT_COMMAND_TIMEOUT_MS;
    }

    static constexpr int32_t DEFAULT_COMMAND_TIMEOUT_MS = 5000;
    // Scheduling slack on top of a declared hold before the workflow may be judged TIMEOUT.
    static constexpr int32_t WORKFLOW_TIMEOUT_MARGIN_MS = 500;

private:
    ProcessResult ProcessCommandInternal(const std::string& jsonStr,
        const std::function<void(ExecutionState)>& finishCallback, bool preserveLegacySemantics,
        bool interruptibleByUser = false, bool isPcCommand = false);
    ProcessResult ParseAndEnqueueCommand(const std::unique_ptr<JsonValue>& json,
        const std::function<void(ExecutionState)>& finishCallback, bool preserveLegacySemantics,
        bool interruptibleByUser, bool isPcCommand);
    void ClearInterruptedWorkflows(bool currentStepFinished = false);
    bool HandleDeferredClear(ExecutorResult result, ExecutionState& state);
    ExecutionState DoExecuteNextStep(std::function<void(ExecutionState)>& finishCallback);
    ExecutionState ExecuteStepWithoutWorkflow(ExecutorResult result);
    ExecutionState ExecuteLegacyWorkflow(ExecutorResult result);
    void CompleteCurrentWorkflow(std::function<void(ExecutionState)>& finishCallback, bool stepFinished);
    // Completes the running workflow with TIMEOUT when it exceeds the per-command timeout.
    bool HandleWorkflowTimeout(std::function<void(ExecutionState)>& timeoutCallback);
    // Installs the composed deny closure (caller policy first, production security-gate
    // fallback) on the executor generator.
    void WireDenySeam();
    // Production deny fallback: an active security context plus a DENY-marked node at the
    // injection point refuses the injection (audited via ReportDeniedCommand).
    // Keyboard-class commands (no injection point) reuse the shared
    // IsFocusedTargetDenied gate directly from the wired deny closure.
    bool ProductionDenyPolicy(double x, double y);
    std::string ExecutionStateToString(ExecutionState state);
    std::string ExecutorsToString(const std::vector<std::unique_ptr<BaseExecutor>>& executors);

    WeakPtr<PipelineContext> context_;
    std::unique_ptr<ExecutorGenerator> executorGenerator_;
    std::unique_ptr<ExecutorChoreographer> choreographer_;
    enum class InterruptionPolicy {
        IGNORE_USER_INPUT,
        INTERRUPTIBLE,
        INTERRUPTED,
    };
    struct WorkflowState {
        size_t remainingExecutors = 0;
        std::function<void(ExecutionState)> finishCallback;
        bool preserveLegacySemantics = false;
        InterruptionPolicy interruptionPolicy = InterruptionPolicy::IGNORE_USER_INPUT;
        // Snapshot of the security context at enqueue time. The gate context is thread-local and a later
        // command may overwrite it before this workflow finishes, so each workflow restores its own
        // snapshot before every execution step. agentTokenId is the access token id of the originating
        // controller(agent) relayed by the UISession caller (see SecurityAuthInfo).
        bool needSecurityAuth = false;
        uint64_t agentTokenId = UINT64_MAX;
        // Longest declared in-workflow hold (e.g. press_key hold_ms); extends the effective
        // timeout so a legitimate boundary hold (hold_ms = 5000) is not judged TIMEOUT.
        int32_t holdDurationMs = 0;
        std::string commandType;
        std::chrono::steady_clock::time_point startTime {};
        bool isPcCommand = false;
    };
    enum class ExecutionPhase {
        IDLE,
        EXECUTING,
        CLEAR_PENDING,
    };
    std::deque<WorkflowState> workflowStates_;
    std::deque<std::function<void(ExecutionState)>> pendingUserCompletions_;
    ExecutionPhase executionPhase_ = ExecutionPhase::IDLE;
    ExecutionState clearReason_ = ExecutionState::FAILED;
    int32_t commandTimeoutMs_ = DEFAULT_COMMAND_TIMEOUT_MS;
    // Caller-provided deny policy (P2 seam): consulted by the deny closure wired in the
    // constructor before the production security-gate fallback.
    RelaxedDenyCallback denyCallback_;
};

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_RELAXED_INTERACTION_RELAXED_INTERACTION_MANAGER_H
