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

#include "relaxed_interaction_manager_test_ng.h"

#include <functional>

#include "base/utils/system_properties.h"
#include "core/components_ng/pattern/command/ui_command_security_gate.h"
#include "core/components_ng/relaxed_interaction/executor_choreographer.h"
#include "core/components_ng/relaxed_interaction/utils/workflow_dumper.h"
#include "core/components_ng/relaxed_interaction/executor_generator.h"
#include "core/components_ng/relaxed_interaction/base_command_parser.h"

#include "gtest/gtest.h"
#include <map>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <vector>
#include "base/log/log_wrapper.h"
#include "core/common/container_scope.h"
#include "core/components_ng/relaxed_interaction/parsers/key_command_parser.h"
#include "core/components_ng/relaxed_interaction/parsers/scroll_command_parser.h"
#include "core/components_ng/relaxed_interaction/relaxed_interaction_types.h"
#include "core/interfaces/native/node/relaxed_command_processor.h"
#include "interfaces/native/ui_event_injection.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
constexpr int INVALID_EXECUTOR_RESULT_VALUE = 999;
const std::string VALID_BACKPRESS_JSON = R"({
  "cmd": {
    "type": "backpress"
  }
})";

const std::string INVALID_JSON_EMPTY = "{}";

const std::string INVALID_JSON_SYNTAX = "{invalid json}";

const std::string INVALID_CMD_MISSING_TYPE = R"({
  "cmd": {}
})";

const std::string INVALID_CMD_UNKNOWN_TYPE = R"({
  "cmd": {
    "type": "unknown_type"
  }
})";

const std::string VALID_BACKPRESS_JSON_WITH_FALLBACK = R"({
  "cmd": {
    "type": "backpress"
  },
  "fallback_cmd": {}
})";

const std::string VALID_TAP_JSON = R"({
  "cmd": {
    "type": "tap"
  }
})";

const std::string VALID_SLIDE_JSON = R"({
  "cmd": {
    "type": "slide"
  }
})";

const std::string VALID_KEY_JSON = R"({
  "cmd": {
    "type": "key",
    "action_info": {
      "code": 2049
    }
  }
})";

// Mock executor that returns configurable results
class MockExecutor : public BaseExecutor {
public:
    explicit MockExecutor(ExecutorResult result, bool isSingleStep = true, std::function<void()> onExecute = nullptr)
        : BaseExecutor(nullptr), result_(result), isSingleStep_(isSingleStep), onExecute_(std::move(onExecute))
    {}
    ExecutorResult ExecuteStep() override
    {
        if (onExecute_) {
            onExecute_();
        }
        return result_;
    }
    std::string GetType() const override
    {
        return "mock";
    }
    bool IsSingleStep() const override
    {
        return isSingleStep_;
    }
    void SetResult(ExecutorResult result)
    {
        result_ = result;
    }

private:
    ExecutorResult result_;
    bool isSingleStep_;
    std::function<void()> onExecute_;
};

class MockExecutorUnknownResult : public BaseExecutor {
public:
    MockExecutorUnknownResult() : BaseExecutor(nullptr) {}

    ExecutorResult ExecuteStep() override
    {
        return static_cast<ExecutorResult>(INVALID_EXECUTOR_RESULT_VALUE);
    }

    std::string GetType() const override
    {
        return "mock_unknown";
    }

    bool IsSingleStep() const override
    {
        return true;
    }
};

class RelaxedInteractionManagerConstructorTest : public RelaxedInteractionManagerTestBase {};
class RelaxedInteractionManagerProcessCommandTest : public RelaxedInteractionManagerTestBase {};
class RelaxedInteractionManagerExecuteNextStepTest : public RelaxedInteractionManagerTestBase {};
class RelaxedInteractionManagerClearTest : public RelaxedInteractionManagerTestBase {};
class RelaxedInteractionManagerExecutorsToStringTest : public RelaxedInteractionManagerTestBase {};
class RelaxedInteractionManagerExecutionStateToStringTest : public RelaxedInteractionManagerTestBase {};
class CompletionPipelineContext : public MockPipelineContext {
public:
    bool OnNonPointerEvent(const NonPointerEvent&) override
    {
        return true;
    }
};

class RelaxedInteractionManagerCompletionTest : public RelaxedInteractionManagerTestBase {
public:
    static void SetUpTestCase()
    {
        mockPipelineContext_ = AceType::MakeRefPtr<CompletionPipelineContext>();
    }
};

class DestroyingExecutor : public MockExecutor {
public:
    explicit DestroyingExecutor(RelaxedInteractionManager* manager) : MockExecutor(ExecutorResult::PENDING),
        manager_(manager) {}

    ExecutorResult ExecuteStep() override
    {
        manager_->Clear(ExecutionState::TARGET_NOT_FOUND);
        // The executor must remain alive while its component callback tears down the instance.
        EXPECT_EQ(GetType(), "mock");
        return ExecutorResult::PENDING;
    }

private:
    RelaxedInteractionManager* manager_;
};

class ReentrantCancelExecutor : public MockExecutor {
public:
    ReentrantCancelExecutor(RelaxedInteractionManager* manager, bool& returned)
        : MockExecutor(ExecutorResult::PENDING), manager_(manager), returned_(returned) {}

    void Cancel() override
    {
        manager_->Clear(ExecutionState::TARGET_NOT_FOUND);
        EXPECT_EQ(GetType(), "mock");
        returned_ = true;
    }

private:
    RelaxedInteractionManager* manager_;
    bool& returned_;
};

HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_ReentrantCancellationPreservesNewCommand, TestSize.Level1)
{
    bool returned = false;
    int32_t oldCount = 0;
    int32_t newCount = 0;
    auto completion = [this, &oldCount, &newCount](ExecutionState reason) {
        EXPECT_EQ(reason, ExecutionState::INTERRUPTED_BY_USER);
        ++oldCount;
        EXPECT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, [&newCount](ExecutionState) { ++newCount; }, true),
            ProcessResult::SUCCESS);
    };
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<ReentrantCancelExecutor>(AceType::RawPtr(manager_), returned));
    manager_->choreographer_->Enqueue(std::move(executors));
    manager_->workflowStates_.push_back({ 1, completion, false,
        RelaxedInteractionManager::InterruptionPolicy::INTERRUPTIBLE });
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    manager_->Clear(ExecutionState::INTERRUPTED_BY_USER);
    EXPECT_TRUE(returned);
    EXPECT_EQ(oldCount, 1);
    EXPECT_EQ(newCount, 0);
    manager_->Clear(ExecutionState::TARGET_NOT_FOUND);
    EXPECT_EQ(oldCount, 1);
    EXPECT_EQ(newCount, 1);
}

HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_TargetFailureSurvivesChoreographerReset, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<RelaxedInteractionManager>(WeakPtr<PipelineContext>());
    ExecutionState actual = ExecutionState::NONE;
    const std::string command = R"({"cmd":{"type":"click","mode":"target",)"
                                R"("action_info":{"coordinates":{"x1":10,"y1":10}}}})";
    ASSERT_EQ(manager->ProcessCommand(command,
        [&actual](ExecutionState result) { actual = result; }), ProcessResult::SUCCESS);
    EXPECT_EQ(manager->ExecuteNextStep(), ExecutionState::TARGET_NOT_FOUND);
    EXPECT_EQ(actual, ExecutionState::TARGET_NOT_FOUND);
    manager->ExecuteNextStep();
    EXPECT_EQ(actual, ExecutionState::TARGET_NOT_FOUND);
}

HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_InterruptionAndDestructionAreDistinct, TestSize.Level1)
{
    for (const auto reason : { ExecutionState::INTERRUPTED_BY_USER, ExecutionState::TARGET_NOT_FOUND }) {
        std::vector<ExecutionState> results;
        auto callback = [&results](ExecutionState state) { results.push_back(state); };
        ASSERT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, callback, true), ProcessResult::SUCCESS);
        ASSERT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, callback, true), ProcessResult::SUCCESS);
        manager_->Clear(reason);
        manager_->ExecuteNextStep();
        ASSERT_EQ(results.size(), 2u);
        EXPECT_EQ(results[0], reason);
        EXPECT_EQ(results[1], reason);
        manager_->Clear(reason);
        EXPECT_EQ(results.size(), 2u);
    }
}

HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_DestructionInsideExecutorIsDeferred, TestSize.Level1)
{
    int32_t count = 0;
    auto completion = [&count](ExecutionState result) {
        EXPECT_EQ(result, ExecutionState::TARGET_NOT_FOUND);
        ++count;
    };
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<DestroyingExecutor>(AceType::RawPtr(manager_)));
    manager_->choreographer_->Enqueue(std::move(executors));
    manager_->workflowStates_.push_back({ 1, completion, false,
        RelaxedInteractionManager::InterruptionPolicy::INTERRUPTIBLE });
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::TARGET_NOT_FOUND);
    EXPECT_EQ(count, 1);
    manager_->ExecuteNextStep();
    EXPECT_EQ(count, 1);
}

/**
 * @tc.name: RelaxedInteractionManager_Constructor
 * @tc.desc: Test RelaxedInteractionManager constructor initializes executorGenerator_ and choreographer_
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerConstructorTest, RelaxedInteractionManager_Constructor, TestSize.Level1)
{
    ASSERT_NE(manager_->executorGenerator_, nullptr);
    ASSERT_NE(manager_->choreographer_, nullptr);
}

/**
 * @tc.name: RelaxedInteractionManager_Constructor_NullContext
 * @tc.desc: Test RelaxedInteractionManager constructor with null context
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerConstructorTest, Constructor_NullContext, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<RelaxedInteractionManager>(WeakPtr<PipelineContext>());
    ASSERT_NE(mgr, nullptr);
    ASSERT_NE(mgr->executorGenerator_, nullptr);
    ASSERT_NE(mgr->choreographer_, nullptr);
}

/**
 * @tc.name: ProcessCommand_ValidBackpressJson
 * @tc.desc: Test ProcessCommand returns SUCCESS when valid backpress JSON is provided
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_ValidBackpressJson, TestSize.Level1)
{
    auto result = manager_->ProcessCommand(VALID_BACKPRESS_JSON);
    EXPECT_EQ(result, ProcessResult::SUCCESS);
}

/**
 * @tc.name: ProcessCommand_InvalidJsonSyntax
 * @tc.desc: Test ProcessCommand returns PARSE_ERROR when JSON has syntax error
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_InvalidJsonSyntax, TestSize.Level1)
{
    auto result = manager_->ProcessCommand(INVALID_JSON_SYNTAX);
    EXPECT_EQ(result, ProcessResult::PARSE_ERROR);
}

/**
 * @tc.name: ProcessCommand_InvalidJsonEmpty
 * @tc.desc: Test ProcessCommand returns VALIDATION_ERROR when JSON is empty object
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_InvalidJsonEmpty, TestSize.Level1)
{
    auto result = manager_->ProcessCommand(INVALID_JSON_EMPTY);
    EXPECT_EQ(result, ProcessResult::VALIDATION_ERROR);
}

/**
 * @tc.name: ProcessCommand_InvalidCmdMissingType
 * @tc.desc: Test ProcessCommand returns VALIDATION_ERROR when cmd is missing type field
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_InvalidCmdMissingType, TestSize.Level1)
{
    auto result = manager_->ProcessCommand(INVALID_CMD_MISSING_TYPE);
    EXPECT_EQ(result, ProcessResult::VALIDATION_ERROR);
}

/**
 * @tc.name: ProcessCommand_InvalidCmdUnknownType
 * @tc.desc: Test ProcessCommand returns VALIDATION_ERROR when cmd has unknown type
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_InvalidCmdUnknownType, TestSize.Level1)
{
    auto result = manager_->ProcessCommand(INVALID_CMD_UNKNOWN_TYPE);
    EXPECT_EQ(result, ProcessResult::VALIDATION_ERROR);
}

/**
 * @tc.name: ProcessCommand_ValidTapJson
 * @tc.desc: Test ProcessCommand returns SUCCESS when valid tap JSON is provided
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_ValidTapJson, TestSize.Level1)
{
    auto result = manager_->ProcessCommand(VALID_TAP_JSON);
    EXPECT_EQ(result, ProcessResult::SUCCESS);
}

/**
 * @tc.name: ProcessCommand_ValidSlideJson
 * @tc.desc: Test ProcessCommand returns SUCCESS when valid slide JSON is provided
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_ValidSlideJson, TestSize.Level1)
{
    auto result = manager_->ProcessCommand(VALID_SLIDE_JSON);
    EXPECT_EQ(result, ProcessResult::SUCCESS);
}

/**
 * @tc.name: ProcessCommand_FallbackCmdPath
 * @tc.desc: Test ProcessCommand with fallback_cmd key takes fallback path but returns VALIDATION_ERROR for empty
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_FallbackCmdPath, TestSize.Level1)
{
    auto result = manager_->ProcessCommand(VALID_BACKPRESS_JSON_WITH_FALLBACK);
    // When "fallback_cmd" key is present, only ParseFallbackCmd path is taken (cmd is ignored).
    // The fallback_cmd value is "{}" which produces no executor, so VALIDATION_ERROR is returned.
    EXPECT_EQ(result, ProcessResult::VALIDATION_ERROR);
}

/**
 * @tc.name: ProcessCommand_EmptyString
 * @tc.desc: Test ProcessCommand returns PARSE_ERROR when empty string is provided
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_EmptyString, TestSize.Level1)
{
    auto result = manager_->ProcessCommand("");
    EXPECT_EQ(result, ProcessResult::PARSE_ERROR);
}

/**
 * @tc.name: ProcessCommand_SequentialCalls
 * @tc.desc: Test ProcessCommand called sequentially replaces choreographer state correctly
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_SequentialCalls, TestSize.Level1)
{
    auto result1 = manager_->ProcessCommand(VALID_BACKPRESS_JSON);
    EXPECT_EQ(result1, ProcessResult::SUCCESS);
    // Second call should also succeed and enqueue new executors
    auto result2 = manager_->ProcessCommand(VALID_TAP_JSON);
    EXPECT_EQ(result2, ProcessResult::SUCCESS);
}

/**
 * @tc.name: ProcessCommand_NullContext
 * @tc.desc: Test ProcessCommand with null context manager does not crash
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_NullContext, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<RelaxedInteractionManager>(WeakPtr<PipelineContext>());
    auto result = mgr->ProcessCommand(VALID_BACKPRESS_JSON);
    // Executor generation with null context should still succeed (executors may fail at execution time)
    EXPECT_EQ(result, ProcessResult::SUCCESS);
}

/**
 * @tc.name: Completion_InvokedOnceOnSuccess
 * @tc.desc: Test completion callback is invoked once with SUCCESS when the command succeeds
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_InvokedOnceOnSuccess, TestSize.Level1)
{
    int32_t callbackCount = 0;
    ExecutionState callbackState = ExecutionState::NONE;
    std::function<void(ExecutionState)> completion = [&callbackCount, &callbackState](ExecutionState state) {
        ++callbackCount;
        callbackState = state;
    };
    auto result = manager_->ProcessCommand(VALID_KEY_JSON, completion, true);
    EXPECT_EQ(result, ProcessResult::SUCCESS);
    EXPECT_EQ(callbackCount, 0);

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::SUCCESS);
    EXPECT_EQ(callbackCount, 1);
    EXPECT_EQ(callbackState, ExecutionState::SUCCESS);

    state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
    EXPECT_EQ(callbackCount, 1);
}

/**
 * @tc.name: Completion_InvokedOnceOnFailure
 * @tc.desc: Test completion callback is invoked once with FAILED when the command fails
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_InvokedOnceOnFailure, TestSize.Level1)
{
    int32_t callbackCount = 0;
    ExecutionState callbackState = ExecutionState::NONE;
    std::function<void(ExecutionState)> completion = [&callbackCount, &callbackState](ExecutionState state) {
        ++callbackCount;
        callbackState = state;
    };
    auto result = manager_->ProcessCommand(VALID_BACKPRESS_JSON, completion);
    EXPECT_EQ(result, ProcessResult::SUCCESS);
    EXPECT_EQ(callbackCount, 0);

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
    EXPECT_EQ(callbackCount, 1);
    EXPECT_EQ(callbackState, ExecutionState::FAILED);
}

/**
 * @tc.name: Completion_NotInvokedWhenParseError
 * @tc.desc: Test completion callback is not registered when the command is rejected
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_NotInvokedWhenParseError, TestSize.Level1)
{
    int32_t callbackCount = 0;
    std::function<void(ExecutionState)> completion = [&callbackCount](ExecutionState state) { ++callbackCount; };
    auto result = manager_->ProcessCommand(INVALID_JSON_SYNTAX, completion);
    EXPECT_EQ(result, ProcessResult::PARSE_ERROR);
    EXPECT_EQ(callbackCount, 0);

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
    EXPECT_EQ(callbackCount, 0);
}

/**
 * @tc.name: Completion_NullCallbackAllowed
 * @tc.desc: Test ProcessCommand accepts a null completion callback
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_NullCallbackAllowed, TestSize.Level1)
{
    auto result = manager_->ProcessCommand(VALID_KEY_JSON, nullptr, true);
    EXPECT_EQ(result, ProcessResult::SUCCESS);

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::SUCCESS);
}

/**
 * @tc.name: Completion_InvokedWhenClearWithPendingCommand
 * @tc.desc: Test explicit Clear(FAILED) invokes pending completion with FAILED
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_InvokedWhenClearWithPendingCommand, TestSize.Level1)
{
    int32_t callbackCount = 0;
    ExecutionState callbackState = ExecutionState::NONE;
    std::function<void(ExecutionState)> completion = [&callbackCount, &callbackState](ExecutionState state) {
        ++callbackCount;
        callbackState = state;
    };
    auto result = manager_->ProcessCommand(VALID_KEY_JSON, completion, true);
    EXPECT_EQ(result, ProcessResult::SUCCESS);
    EXPECT_EQ(callbackCount, 0);

    manager_->Clear(ExecutionState::FAILED);
    EXPECT_EQ(callbackCount, 1);
    EXPECT_EQ(callbackState, ExecutionState::FAILED);
}

/**
 * @tc.name: Completion_QueuedCommandsExecuteIndependently
 * @tc.desc: Test completing one command preserves the next accepted command and its completion
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_QueuedCommandsExecuteIndependently, TestSize.Level1)
{
    int32_t successCallbackCount = 0;
    int32_t droppedCallbackCount = 0;
    ExecutionState droppedState = ExecutionState::NONE;
    std::function<void(ExecutionState)> firstCompletion = [&successCallbackCount](ExecutionState state) {
        if (state == ExecutionState::SUCCESS) {
            ++successCallbackCount;
        }
    };
    auto secondCompletion = [&droppedCallbackCount, &droppedState](ExecutionState state) {
        ++droppedCallbackCount;
        droppedState = state;
    };
    auto result1 = manager_->ProcessCommand(VALID_KEY_JSON, firstCompletion, true);
    EXPECT_EQ(result1, ProcessResult::SUCCESS);
    auto result2 = manager_->ProcessCommand(VALID_KEY_JSON, secondCompletion, true);
    EXPECT_EQ(result2, ProcessResult::SUCCESS);

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::SUCCESS);
    EXPECT_TRUE(manager_->HasPendingWorkflow());
    EXPECT_EQ(successCallbackCount, 1);
    EXPECT_EQ(droppedCallbackCount, 0);

    state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::SUCCESS);
    EXPECT_EQ(droppedCallbackCount, 1);
    EXPECT_EQ(droppedState, ExecutionState::SUCCESS);
}

HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_FireAndForgetDoesNotStealCallback, TestSize.Level1)
{
    int32_t callbackCount = 0;
    ExecutionState callbackState = ExecutionState::NONE;
    ASSERT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, nullptr, true), ProcessResult::SUCCESS);
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&callbackCount, &callbackState](ExecutionState state) {
        ++callbackCount;
        callbackState = state;
    }), ProcessResult::SUCCESS);

    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_TRUE(manager_->HasPendingWorkflow());
    EXPECT_EQ(callbackCount, 0);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    EXPECT_EQ(callbackCount, 1);
    EXPECT_EQ(callbackState, ExecutionState::FAILED);
}

HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_FailureDoesNotUseNextCommandAsFallback, TestSize.Level1)
{
    std::vector<ExecutionState> results;
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&results](ExecutionState state) {
        results.push_back(state);
    }), ProcessResult::SUCCESS);
    ASSERT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, [&results](ExecutionState state) {
        results.push_back(state);
    }, true), ProcessResult::SUCCESS);

    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    EXPECT_TRUE(manager_->HasPendingWorkflow());
    ASSERT_EQ(results.size(), 1u);
    EXPECT_EQ(results[0], ExecutionState::FAILED);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    ASSERT_EQ(results.size(), 2u);
    EXPECT_EQ(results[1], ExecutionState::SUCCESS);
}

HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_CallbackSubmissionRemainsPending, TestSize.Level1)
{
    int32_t firstCount = 0;
    int32_t secondCount = 0;
    ASSERT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, [this, &firstCount, &secondCount](ExecutionState state) {
        ++firstCount;
        EXPECT_EQ(state, ExecutionState::SUCCESS);
        EXPECT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, [&secondCount](ExecutionState nextState) {
            ++secondCount;
            EXPECT_EQ(nextState, ExecutionState::SUCCESS);
        }, true), ProcessResult::SUCCESS);
    }, true), ProcessResult::SUCCESS);

    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_TRUE(manager_->HasPendingWorkflow());
    EXPECT_EQ(firstCount, 1);
    EXPECT_EQ(secondCount, 0);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(secondCount, 1);
    manager_->ExecuteNextStep();
    EXPECT_EQ(firstCount, 1);
    EXPECT_EQ(secondCount, 1);
}

HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_ClearPreservesNewCallbackSubmission, TestSize.Level1)
{
    int32_t cancelledCount = 0;
    int32_t newCount = 0;
    ASSERT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, [this, &cancelledCount, &newCount](ExecutionState state) {
        ++cancelledCount;
        EXPECT_EQ(state, ExecutionState::FAILED);
        EXPECT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, [&newCount](ExecutionState nextState) {
            ++newCount;
            EXPECT_EQ(nextState, ExecutionState::SUCCESS);
        }, true), ProcessResult::SUCCESS);
    }, true), ProcessResult::SUCCESS);
    ASSERT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, [&cancelledCount](ExecutionState state) {
        ++cancelledCount;
        EXPECT_EQ(state, ExecutionState::FAILED);
    }, true), ProcessResult::SUCCESS);

    manager_->Clear(ExecutionState::FAILED);
    EXPECT_EQ(cancelledCount, 2);
    EXPECT_EQ(newCount, 0);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(newCount, 1);
    manager_->Clear();
    EXPECT_EQ(cancelledCount, 2);
    EXPECT_EQ(newCount, 1);
}

HWTEST_F(RelaxedInteractionManagerCompletionTest, Completion_FallbackStaysWithinItsCommand, TestSize.Level1)
{
    std::vector<ExecutionState> results;
    ASSERT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, [&results](ExecutionState state) {
        results.push_back(state);
    }, true), ProcessResult::SUCCESS);
    manager_->choreographer_->Clear();
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::FAILED));
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS));
    manager_->workflowStates_.front().remainingExecutors = executors.size();
    manager_->choreographer_->Enqueue(std::move(executors));
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&results](ExecutionState state) {
        results.push_back(state);
    }), ProcessResult::SUCCESS);

    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    EXPECT_TRUE(results.empty());
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_TRUE(manager_->HasPendingWorkflow());
    ASSERT_EQ(results.size(), 1u);
    EXPECT_EQ(results[0], ExecutionState::SUCCESS);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    ASSERT_EQ(results.size(), 2u);
    EXPECT_EQ(results[1], ExecutionState::FAILED);
}

/**
 * @tc.name: ExecuteNextStep_NoExecutors_ReturnsFailed
 * @tc.desc: Test ExecuteNextStep returns FAILED when no executors are queued
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_NoExecutors_ReturnsFailed, TestSize.Level1)
{
    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

/**
 * @tc.name: ExecuteNextStep_ExecutorFailed_NoNext_ReturnsFailed
 * @tc.desc: Test ExecuteNextStep returns FAILED when executor fails and no next executor
 * @tc.type: FUNC
 */
HWTEST_F(
    RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_ExecutorFailed_NoNext_ReturnsFailed, TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::FAILED));
    manager_->choreographer_->Enqueue(std::move(executors));

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

/**
 * @tc.name: ExecuteNextStep_ExecutorSuccess_ClearsAll
 * @tc.desc: Test ExecuteNextStep returns SUCCESS and clears all executors when executor succeeds
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_ExecutorSuccess_ClearsAll, TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS));
    manager_->choreographer_->Enqueue(std::move(executors));

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::SUCCESS);

    // After success, choreographer should be cleared, next call returns FAILED
    state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

/**
 * @tc.name: ExecuteNextStep_ExecutorPending_ReturnsRunning
 * @tc.desc: Test ExecuteNextStep returns RUNNING when executor returns PENDING
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_ExecutorPending_ReturnsRunning, TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::PENDING));
    manager_->choreographer_->Enqueue(std::move(executors));

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::RUNNING);
}

/**
 * @tc.name: ExecuteNextStep_ExecutorFailed_HasNext_ReturnsRunning
 * @tc.desc: Test ExecuteNextStep returns RUNNING when executor fails but has next executor
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_ExecutorFailed_HasNext_ReturnsRunning,
    TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::FAILED));
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS));
    manager_->choreographer_->Enqueue(std::move(executors));

    // First executor fails, but there's a next one
    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::RUNNING);

    // Second executor succeeds
    state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::SUCCESS);
}

/**
 * @tc.name: ExecuteNextStep_PendingThenSuccess
 * @tc.desc: Test ExecuteNextStep transitions from PENDING to SUCCESS
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_PendingThenSuccess, TestSize.Level1)
{
    auto mockExec = std::make_unique<MockExecutor>(ExecutorResult::PENDING);
    auto rawPtr = mockExec.get();
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::move(mockExec));
    manager_->choreographer_->Enqueue(std::move(executors));

    // First call returns RUNNING (PENDING)
    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::RUNNING);

    // Change executor result to SUCCESS
    rawPtr->SetResult(ExecutorResult::SUCCESS);

    // Next call returns SUCCESS
    state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::SUCCESS);
}

/**
 * @tc.name: ExecuteNextStep_RestoresWorkflowSecurityContext
 * @tc.desc: Test each queued workflow restores the security context captured at enqueue time
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_RestoresWorkflowSecurityContext, TestSize.Level1)
{
    UiCommandSecurityGate::ClearContext();
    UiCommandSecurityGate::SetContext(CommandSecurityContext { true, 100 });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [](ExecutionState) {}), ProcessResult::SUCCESS);

    manager_->choreographer_->Clear();
    CommandSecurityContext observed;
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS, true, [&observed]() {
        observed = UiCommandSecurityGate::GetContext();
    }));
    manager_->choreographer_->Enqueue(std::move(executors));

    // The next command's seed overwrites the thread-local context before the workflow runs.
    UiCommandSecurityGate::SetContext(CommandSecurityContext { false, 200 });

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::SUCCESS);
    EXPECT_TRUE(observed.needSecurityAuth);
    EXPECT_EQ(observed.agentTokenId, 100u);
    // Context must not leak once the queue drains.
    EXPECT_FALSE(UiCommandSecurityGate::GetContext().needSecurityAuth);
    EXPECT_EQ(UiCommandSecurityGate::GetContext().agentTokenId, UINT64_MAX);
    UiCommandSecurityGate::ClearContext();
}

/**
 * @tc.name: ExecuteNextStep_QueuedWorkflowsKeepDistinctSecurityContexts
 * @tc.desc: Test two queued workflows each execute with their own security context
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_QueuedWorkflowsKeepDistinctSecurityContexts,
    TestSize.Level1)
{
    UiCommandSecurityGate::ClearContext();
    UiCommandSecurityGate::SetContext(CommandSecurityContext { true, 100 });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [](ExecutionState) {}), ProcessResult::SUCCESS);
    UiCommandSecurityGate::SetContext(CommandSecurityContext { false, 200 });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [](ExecutionState) {}), ProcessResult::SUCCESS);

    manager_->choreographer_->Clear();
    CommandSecurityContext observed[2];
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS, true, [&observed]() {
        observed[0] = UiCommandSecurityGate::GetContext();
    }));
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS, true, [&observed]() {
        observed[1] = UiCommandSecurityGate::GetContext();
    }));
    manager_->choreographer_->Enqueue(std::move(executors));

    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_TRUE(observed[0].needSecurityAuth);
    EXPECT_EQ(observed[0].agentTokenId, 100u);
    EXPECT_FALSE(observed[1].needSecurityAuth);
    EXPECT_EQ(observed[1].agentTokenId, 200u);
    UiCommandSecurityGate::ClearContext();
}

/**
 * @tc.name: ExecuteNextStep_PendingThenFailed_NoNext
 * @tc.desc: Test ExecuteNextStep transitions from PENDING to FAILED with no next executor
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_PendingThenFailed_NoNext, TestSize.Level1)
{
    auto mockExec = std::make_unique<MockExecutor>(ExecutorResult::PENDING);
    auto rawPtr = mockExec.get();
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::move(mockExec));
    manager_->choreographer_->Enqueue(std::move(executors));

    // First call returns RUNNING (PENDING)
    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::RUNNING);

    // Change executor result to FAILED
    rawPtr->SetResult(ExecutorResult::FAILED);

    // Next call returns FAILED (no more executors)
    state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

/**
 * @tc.name: ExecuteNextStep_MultipleFailuresThenSuccess
 * @tc.desc: Test multiple executors fail before one succeeds
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_MultipleFailuresThenSuccess, TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::FAILED));
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::FAILED));
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS));
    manager_->choreographer_->Enqueue(std::move(executors));

    // First fails, has next
    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::RUNNING);

    // Second fails, has next
    state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::RUNNING);

    // Third succeeds, clears all
    state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::SUCCESS);
}

/**
 * @tc.name: ExecuteNextStep_AllFail_ReturnsFailed
 * @tc.desc: Test all executors fail returns FAILED
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_AllFail_ReturnsFailed, TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::FAILED));
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::FAILED));
    manager_->choreographer_->Enqueue(std::move(executors));

    // First fails, has next
    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::RUNNING);

    // Second fails, no next
    state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

/**
 * @tc.name: ExecuteNextStep_NullContext
 * @tc.desc: Test ExecuteNextStep with null context manager does not crash
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_NullContext, TestSize.Level1)
{
    auto mgr = AceType::MakeRefPtr<RelaxedInteractionManager>(WeakPtr<PipelineContext>());
    auto state = mgr->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

/**
 * @tc.name: ExecuteNextStep_EnqueueEmptyVector
 * @tc.desc: Test ExecuteNextStep after Enqueue with empty vector returns FAILED
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_EnqueueEmptyVector, TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    manager_->choreographer_->Enqueue(std::move(executors));

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

/**
 * @tc.name: Clear_ResetsChoreographer
 * @tc.desc: Test Clear method clears choreographer_ internal state
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerClearTest, Clear_ResetsChoreographer, TestSize.Level1)
{
    manager_->ProcessCommand(VALID_BACKPRESS_JSON);
    manager_->Clear();

    // After clear, ExecuteNextStep should return FAILED
    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

/**
 * @tc.name: Clear_AfterSuccessfulExecution
 * @tc.desc: Test Clear after successful execution
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerClearTest, Clear_AfterSuccessfulExecution, TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS));
    manager_->choreographer_->Enqueue(std::move(executors));

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::SUCCESS);

    manager_->Clear();
    state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

/**
 * @tc.name: Clear_NoopWhenEmpty
 * @tc.desc: Test Clear on empty manager resets state, subsequent ExecuteNextStep returns FAILED
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerClearTest, Clear_NoopWhenEmpty, TestSize.Level1)
{
    manager_->Clear();
    manager_->Clear();

    // Verify Clear actually cleared state by checking ExecuteNextStep
    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

/**
 * @tc.name: ExecutorsToString_SingleExecutor_NoComma
 * @tc.desc: Test ExecutorsToString with single executor contains exactly one executor description
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecutorsToStringTest, ExecutorsToString_SingleExecutor_NoComma, TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS));
    auto result = manager_->ExecutorsToString(executors);
    EXPECT_FALSE(result.empty());
    EXPECT_EQ(result, executors[0]->GetDescription());
}

/**
 * @tc.name: ExecutorsToString_MultipleExecutors_WithComma
 * @tc.desc: Test ExecutorsToString with multiple executors produces comma-separated descriptions
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecutorsToStringTest, ExecutorsToString_MultipleExecutors_WithComma, TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::FAILED));
    executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS));
    auto result = manager_->ExecutorsToString(executors);
    std::string expected = executors[0]->GetDescription() + "," + executors[1]->GetDescription();
    EXPECT_EQ(result, expected);
}

/**
 * @tc.name: ExecutionStateToString_NONE
 * @tc.desc: Test ExecutionStateToString with NONE returns "NONE"
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecutionStateToStringTest, ExecutionStateToString_NONE, TestSize.Level1)
{
    auto result = manager_->ExecutionStateToString(ExecutionState::NONE);
    EXPECT_EQ(result, "NONE");
}

HWTEST_F(RelaxedInteractionManagerExecutionStateToStringTest, ExecutionStateToString_UserInterruption, TestSize.Level1)
{
    EXPECT_EQ(manager_->ExecutionStateToString(ExecutionState::INTERRUPTED_BY_USER), "INTERRUPTED_BY_USER");
}

/**
 * @tc.name: ExecutionStateToString_InvalidValue_ReturnsUnknown
 * @tc.desc: Test ExecutionStateToString with invalid enum value returns "UNKNOWN"
 * @tc.type: FUNC
 */
HWTEST_F(RelaxedInteractionManagerExecutionStateToStringTest, ExecutionStateToString_InvalidValue_ReturnsUnknown,
    TestSize.Level1)
{
    constexpr int invalidExecutionStateValue = 999;
    auto invalidState = static_cast<ExecutionState>(invalidExecutionStateValue);
    auto result = manager_->ExecutionStateToString(invalidState);
    EXPECT_EQ(result, "UNKNOWN");
}

HWTEST_F(RelaxedInteractionManagerProcessCommandTest, ProcessCommand_DebugEnabled_LogsExecutors, TestSize.Level1)
{
    bool originalDebugEnabled = SystemProperties::debugEnabled_;
    SystemProperties::debugEnabled_ = true;
    auto result = manager_->ProcessCommand(VALID_BACKPRESS_JSON);
    EXPECT_EQ(result, ProcessResult::SUCCESS);
    SystemProperties::debugEnabled_ = originalDebugEnabled;
}

HWTEST_F(
    RelaxedInteractionManagerExecuteNextStepTest, ExecuteNextStep_UnknownExecutorResult_ReturnsFailed, TestSize.Level1)
{
    std::vector<std::unique_ptr<BaseExecutor>> executors;
    executors.emplace_back(std::make_unique<MockExecutorUnknownResult>());
    manager_->choreographer_->Enqueue(std::move(executors));

    auto state = manager_->ExecuteNextStep();
    EXPECT_EQ(state, ExecutionState::FAILED);
}

class CallbackCommandParser : public BaseCommandParser {
public:
    CallbackCommandParser() : BaseCommandParser(nullptr) {}
    std::vector<std::unique_ptr<BaseExecutor>> Parse(const std::unique_ptr<JsonValue>&) override
    {
        return std::move(executors);
    }
    std::vector<std::unique_ptr<BaseExecutor>> executors;
};

class RelaxedInteractionManagerCallbackTest : public RelaxedInteractionManagerTestBase {
public:
    CallbackCommandParser* Prepare(std::initializer_list<ExecutorResult> results)
    {
        auto parser = std::make_unique<CallbackCommandParser>();
        auto raw = parser.get();
        for (auto result : results) {
            parser->executors.emplace_back(std::make_unique<MockExecutor>(result));
        }
        manager_->executorGenerator_->parserRegistry_[BACKPRESS] = std::move(parser);
        return raw;
    }
};

HWTEST_F(RelaxedInteractionManagerCallbackTest, CallbackEntryPreservesLegacyCommandTypes, TestSize.Level1)
{
    for (const auto* type : { CLICK, CONTENT_SWITCH, SCROLL, TAP, SLIDE }) {
        auto parser = std::make_unique<CallbackCommandParser>();
        parser->executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::SUCCESS));
        manager_->executorGenerator_->parserRegistry_[type] = std::move(parser);
        int count = 0;
        const auto command = std::string(R"({"cmd":{"type":")") + type + "\"}}";
        ASSERT_EQ(manager_->ProcessCommand(command, [&count](ExecutionState state) {
            EXPECT_EQ(state, ExecutionState::SUCCESS);
            ++count;
        }), ProcessResult::SUCCESS);
        EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
        EXPECT_EQ(count, 1);
    }
    EXPECT_EQ(manager_->ProcessCommand(VALID_KEY_JSON, nullptr), ProcessResult::NO_VALID_CMD);
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, InjectionRejectsUnsupportedCommandType, TestSize.Level1)
{
    EXPECT_EQ(manager_->ProcessCommand(INVALID_CMD_UNKNOWN_TYPE, nullptr, true), ProcessResult::NO_VALID_CMD);
    EXPECT_FALSE(manager_->HasPendingWorkflow());
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, ActiveExecutorKeepsWorkflowPending, TestSize.Level1)
{
    Prepare({ ExecutorResult::PENDING });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, nullptr, true), ProcessResult::SUCCESS);
    ASSERT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    EXPECT_TRUE(manager_->HasPendingWorkflow());
    manager_->Clear(ExecutionState::TARGET_NOT_FOUND);
    EXPECT_FALSE(manager_->HasPendingWorkflow());
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, InterruptionWithExpiredContextCompletesOnce, TestSize.Level1)
{
    auto context = AceType::MakeRefPtr<MockPipelineContext>();
    manager_ = AceType::MakeRefPtr<RelaxedInteractionManager>(WeakPtr<PipelineContext>(context));
    Prepare({ ExecutorResult::PENDING });
    int count = 0;
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&count](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::INTERRUPTED_BY_USER);
        ++count;
    }, true), ProcessResult::SUCCESS);
    context.Reset();
    manager_->Clear(ExecutionState::INTERRUPTED_BY_USER);
    EXPECT_EQ(count, 0);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    EXPECT_EQ(count, 1);
    EXPECT_FALSE(manager_->HasPendingWorkflow());
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, InterruptionWithDestroyedContextCompletesOnce, TestSize.Level1)
{
    struct ResetDestruction {
        ~ResetDestruction() { SetDestroyedContextForTest(nullptr); }
    } resetDestruction;
    Prepare({ ExecutorResult::PENDING });
    int count = 0;
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&count](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::INTERRUPTED_BY_USER);
        ++count;
    }, true), ProcessResult::SUCCESS);
    SetDestroyedContextForTest(mockPipelineContext_.GetRawPtr());
    manager_->Clear(ExecutionState::INTERRUPTED_BY_USER);
    EXPECT_EQ(count, 0);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    EXPECT_EQ(count, 1);
    EXPECT_FALSE(manager_->HasPendingWorkflow());
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, RepeatedClearKeepsDestructionAndFailurePriority, TestSize.Level1)
{
    struct ClearCase {
        ExecutionState first;
        ExecutionState second;
        ExecutionState expected;
    };
    for (const auto& item : {
             ClearCase { ExecutionState::INTERRUPTED_BY_USER, ExecutionState::TARGET_NOT_FOUND,
                 ExecutionState::TARGET_NOT_FOUND },
             ClearCase { ExecutionState::TARGET_NOT_FOUND, ExecutionState::INTERRUPTED_BY_USER,
                 ExecutionState::TARGET_NOT_FOUND },
             ClearCase { ExecutionState::FAILED, ExecutionState::INTERRUPTED_BY_USER, ExecutionState::FAILED },
             ClearCase { ExecutionState::INTERRUPTED_BY_USER, ExecutionState::FAILED, ExecutionState::FAILED },
             ClearCase { ExecutionState::INTERRUPTED_BY_USER, ExecutionState::INTERRUPTED_BY_USER,
                 ExecutionState::INTERRUPTED_BY_USER } }) {
        int count = 0;
        auto parser = Prepare({});
        parser->executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::PENDING, false, [this, item]() {
            manager_->Clear(item.first);
            manager_->Clear(item.second);
        }));
        ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&count, item](ExecutionState state) {
            EXPECT_EQ(state, item.expected);
            ++count;
        }, true), ProcessResult::SUCCESS);
        manager_->ExecuteNextStep();
        manager_->ExecuteNextStep();
        EXPECT_EQ(count, 1);
        EXPECT_FALSE(manager_->HasPendingWorkflow());
    }
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, PendingFallbackAndFinalCallback, TestSize.Level1)
{
    auto parser = Prepare({ ExecutorResult::PENDING, ExecutorResult::SUCCESS });
    auto executor = static_cast<MockExecutor*>(parser->executors.front().get());
    int count = 0;
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&count](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::SUCCESS);
        ++count;
    }), ProcessResult::SUCCESS);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    EXPECT_EQ(count, 0);
    executor->SetResult(ExecutorResult::FAILED);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    EXPECT_EQ(count, 0);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(count, 1);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    EXPECT_EQ(count, 1);
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, ClearDuringExecutionIsDeferred, TestSize.Level1)
{
    int count = 0;
    auto parser = Prepare({});
    parser->executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::PENDING, false, [this, &count]() {
        manager_->Clear(ExecutionState::INTERRUPTED_BY_USER);
        EXPECT_EQ(count, 0);
        EXPECT_TRUE(manager_->choreographer_->HasCurrent());
    }));
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&count](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::INTERRUPTED_BY_USER);
        ++count;
    }, true), ProcessResult::SUCCESS);

    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    EXPECT_EQ(count, 0);
    EXPECT_TRUE(manager_->HasPendingWorkflow());
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    EXPECT_EQ(count, 1);
    EXPECT_FALSE(manager_->HasPendingWorkflow());
    manager_->Clear(ExecutionState::INTERRUPTED_BY_USER);
    EXPECT_EQ(count, 1);
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, UserInputPreservesLegacyCurrentAndQueuedRequests, TestSize.Level1)
{
    int legacyCount = 0;
    int interruptedCount = 0;
    auto parser = Prepare({ ExecutorResult::PENDING });
    auto legacy = static_cast<MockExecutor*>(parser->executors.front().get());
    auto legacyCallback = [&legacyCount](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::SUCCESS);
        ++legacyCount;
    };
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, legacyCallback), ProcessResult::SUCCESS);
    Prepare({ ExecutorResult::FAILED, ExecutorResult::PENDING });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&interruptedCount](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::INTERRUPTED_BY_USER);
        ++interruptedCount;
    }, true), ProcessResult::SUCCESS);
    Prepare({ ExecutorResult::SUCCESS });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, legacyCallback), ProcessResult::SUCCESS);
    ASSERT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    manager_->Clear(ExecutionState::INTERRUPTED_BY_USER);
    EXPECT_EQ(interruptedCount, 0);
    EXPECT_EQ(manager_->choreographer_->GetQueueSize(), 1u);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    EXPECT_EQ(interruptedCount, 1);
    EXPECT_EQ(legacyCount, 0);
    legacy->SetResult(ExecutorResult::SUCCESS);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(legacyCount, 2);
    EXPECT_FALSE(manager_->HasPendingWorkflow());
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, UserInputPreservesLegacyStepResults, TestSize.Level1)
{
    for (auto result : { ExecutorResult::SUCCESS, ExecutorResult::FAILED, ExecutorResult::PENDING }) {
        int legacyCount = 0;
        int interruptedCount = 0;
        auto parser = Prepare({});
        parser->executors.emplace_back(std::make_unique<MockExecutor>(result, false, [this]() {
            manager_->Clear(ExecutionState::INTERRUPTED_BY_USER);
        }));
        ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&legacyCount](ExecutionState) {
            ++legacyCount;
        }), ProcessResult::SUCCESS);
        Prepare({ ExecutorResult::FAILED, ExecutorResult::SUCCESS });
        ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&interruptedCount](ExecutionState state) {
            EXPECT_EQ(state, ExecutionState::INTERRUPTED_BY_USER);
            ++interruptedCount;
        }, true), ProcessResult::SUCCESS);
        manager_->ExecuteNextStep();
        EXPECT_EQ(legacyCount, result == ExecutorResult::PENDING ? 0 : 1);
        EXPECT_EQ(interruptedCount, 0);
        EXPECT_EQ(manager_->choreographer_->GetQueueSize(), 0u);
        manager_->ExecuteNextStep();
        EXPECT_EQ(interruptedCount, 1);
        EXPECT_EQ(legacyCount, result == ExecutorResult::PENDING ? 0 : 1);
        manager_->Clear();
    }
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, UserInputDoesNotCancelRequestsSubmittedAfterInterruption,
    TestSize.Level1)
{
    int firstCount = 0;
    int nextCount = 0;
    auto parser = Prepare({});
    parser->executors.emplace_back(std::make_unique<MockExecutor>(ExecutorResult::PENDING, false, [this, &nextCount]() {
        manager_->Clear(ExecutionState::INTERRUPTED_BY_USER);
        Prepare({ ExecutorResult::SUCCESS });
        EXPECT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&nextCount](ExecutionState state) {
            EXPECT_EQ(state, ExecutionState::SUCCESS);
            ++nextCount;
        }, true), ProcessResult::SUCCESS);
    }));
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&firstCount](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::INTERRUPTED_BY_USER);
        ++firstCount;
    }, true), ProcessResult::SUCCESS);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    EXPECT_EQ(firstCount, 0);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(firstCount, 1);
    EXPECT_EQ(nextCount, 1);
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, NullCallbackNDKIsCancelledButLegacyWithoutCallbackContinues,
    TestSize.Level1)
{
    Prepare({ ExecutorResult::PENDING });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON), ProcessResult::SUCCESS);
    Prepare({ ExecutorResult::PENDING });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, nullptr, true), ProcessResult::SUCCESS);
    manager_->Clear(ExecutionState::INTERRUPTED_BY_USER);
    EXPECT_EQ(manager_->choreographer_->GetQueueSize(), 1u);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    EXPECT_EQ(manager_->workflowStates_.size(), 1u);
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, DestroyPreservesLegacyCallbackAndCompletesNDKOnce, TestSize.Level1)
{
    int legacyCount = 0;
    int interruptedCount = 0;
    int destroyedCount = 0;
    Prepare({ ExecutorResult::PENDING });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&legacyCount](ExecutionState) {
        ++legacyCount;
    }), ProcessResult::SUCCESS);
    Prepare({ ExecutorResult::PENDING });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&interruptedCount](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::INTERRUPTED_BY_USER);
        ++interruptedCount;
    }, true), ProcessResult::SUCCESS);
    manager_->Clear(ExecutionState::INTERRUPTED_BY_USER);
    EXPECT_EQ(interruptedCount, 0);
    Prepare({ ExecutorResult::PENDING });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&destroyedCount](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::TARGET_NOT_FOUND);
        ++destroyedCount;
    }, true), ProcessResult::SUCCESS);
    manager_->Clear(ExecutionState::TARGET_NOT_FOUND);
    manager_->Clear(ExecutionState::TARGET_NOT_FOUND);
    EXPECT_EQ(legacyCount, 0);
    EXPECT_EQ(interruptedCount, 1);
    EXPECT_EQ(destroyedCount, 1);
    EXPECT_FALSE(manager_->HasPendingWorkflow());
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, QueuedCommandsAreIsolatedAndReentrant, TestSize.Level1)
{
    int count = 0;
    Prepare({ ExecutorResult::SUCCESS, ExecutorResult::FAILED });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [this, &count](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::SUCCESS);
        ++count;
        Prepare({ ExecutorResult::FAILED });
        EXPECT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&count](ExecutionState next) {
            EXPECT_EQ(next, ExecutionState::FAILED);
            ++count;
        }), ProcessResult::SUCCESS);
    }), ProcessResult::SUCCESS);
    Prepare({ ExecutorResult::FAILED });
    ASSERT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&count](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::FAILED);
        ++count;
    }), ProcessResult::SUCCESS);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(count, 1);
    EXPECT_TRUE(manager_->HasPendingWorkflow());
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    EXPECT_EQ(count, 2);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    EXPECT_EQ(count, 3);
    EXPECT_FALSE(manager_->HasPendingWorkflow());
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, LegacySuccessClearsLegacyQueueAndPreservesCallbackRequest,
    TestSize.Level1)
{
    Prepare({ ExecutorResult::SUCCESS, ExecutorResult::FAILED });
    EXPECT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON), ProcessResult::SUCCESS);
    Prepare({ ExecutorResult::FAILED });
    EXPECT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON), ProcessResult::SUCCESS);
    int count = 0;
    Prepare({ ExecutorResult::SUCCESS });
    EXPECT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&count](ExecutionState) { ++count; }),
        ProcessResult::SUCCESS);
    Prepare({ ExecutorResult::FAILED, ExecutorResult::SUCCESS });
    EXPECT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON), ProcessResult::SUCCESS);
    Prepare({ ExecutorResult::FAILED });
    EXPECT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, [&count](ExecutionState state) {
        EXPECT_EQ(state, ExecutionState::FAILED);
        ++count;
    }), ProcessResult::SUCCESS);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(count, 0);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(count, 1);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    EXPECT_EQ(count, 1);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::SUCCESS);
    EXPECT_EQ(count, 1);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    EXPECT_EQ(count, 2);
    EXPECT_FALSE(manager_->HasPendingWorkflow());
}

HWTEST_F(RelaxedInteractionManagerCallbackTest, InvalidCommandAndClearNeverCompleteAnUnexecutedCommand,
    TestSize.Level1)
{
    int count = 0;
    auto callback = [&count](ExecutionState) { ++count; };
    EXPECT_EQ(manager_->ProcessCommand(INVALID_JSON_SYNTAX, callback), ProcessResult::PARSE_ERROR);
    EXPECT_EQ(manager_->ProcessCommand(INVALID_CMD_MISSING_TYPE, callback), ProcessResult::VALIDATION_ERROR);
    EXPECT_EQ(manager_->ProcessCommand(INVALID_CMD_UNKNOWN_TYPE, callback), ProcessResult::NO_VALID_CMD);
    Prepare({ ExecutorResult::PENDING });
    EXPECT_EQ(manager_->ProcessCommand(VALID_BACKPRESS_JSON, callback), ProcessResult::SUCCESS);
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::RUNNING);
    manager_->Clear();
    EXPECT_EQ(manager_->ExecuteNextStep(), ExecutionState::FAILED);
    EXPECT_EQ(count, 0);
}

} // namespace OHOS::Ace::NG

namespace OHOS::Ace::NG {
namespace {
using Result = OH_ArkUI_NativeModule_UIEventInjection_ResultCode;
const std::string COMMAND = R"({"schemaVersion":"26.1.0.1","cmd":{"type":"backpress"}})";
std::map<int32_t, std::vector<std::function<void(ExecutionState)>>> g_completions;
ProcessResult g_processResult = ProcessResult::SUCCESS;
std::string g_command;
int32_t g_processScope = -1;
std::thread::id g_processThread;

class ScopedLogSuppression {
public:
    ScopedLogSuppression() : level_(LogWrapper::GetLogLevel()), debug_(SystemProperties::GetDebugEnabled())
    {
        LogWrapper::SetLogLevel(LogLevel::FATAL);
        SystemProperties::debugEnabled_ = false;
    }
    ~ScopedLogSuppression()
    {
        LogWrapper::SetLogLevel(level_);
        SystemProperties::debugEnabled_ = debug_;
    }

private:
    LogLevel level_;
    bool debug_;
};

class QueuedExecutor : public MockTaskExecutor {
public:
    bool OnPostTask(Task&& task, TaskType type, uint32_t delayTime, const std::string& name,
        PriorityType priorityType, VsyncBarrierOption barrierOption) const override
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (reject_) {
            return false;
        }
        tasks_.push(std::move(task));
        return true;
    }

    bool WillRunOnCurrentThread(TaskType type) const override
    {
        return std::this_thread::get_id() == uiThread_;
    }

    Task PopTask()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (tasks_.empty()) {
            return {};
        }
        auto task = std::move(tasks_.front());
        tasks_.pop();
        return task;
    }

    void Drain()
    {
        while (auto task = PopTask()) {
            task();
        }
    }

    bool reject_ = false;

private:
    std::thread::id uiThread_ = std::this_thread::get_id();
    mutable std::mutex mutex_;
    mutable std::queue<Task> tasks_;
};

struct CompletionState {
    Result result = OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_SUCCESS;
    int32_t count = 0;
    int32_t scope = -1;
    std::thread::id thread;
};

void OnCompletion(Result result, void* userData)
{
    auto* state = static_cast<CompletionState*>(userData);
    state->result = result;
    state->scope = ContainerScope::CurrentId();
    state->thread = std::this_thread::get_id();
    ++state->count;
}

int32_t Submit(const std::string& command, CompletionState* state, int32_t instanceId = 31)
{
    ArkUIInjectRelaxedCommandParams params = {};
    params.instanceId = instanceId;
    params.json = command.data();
    params.jsonSize = static_cast<uint32_t>(command.size());
    params.callback = state ? reinterpret_cast<void (*)(int32_t, void*)>(OnCompletion) : nullptr;
    params.userData = state;
    return InjectRelaxedCommandImpl(&params);
}
} // namespace

// Compile the real backend and parsers, with the pipeline boundary captured for this target.
ProcessResult PipelineContext::ProcessCommand(const std::string& command,
    const std::function<void(ExecutionState)>& completion)
{
    g_command = command;
    g_processScope = ContainerScope::CurrentId();
    g_processThread = std::this_thread::get_id();
    if (g_processResult == ProcessResult::SUCCESS) {
        g_completions[g_processScope].push_back(completion);
    }
    return g_processResult;
}

class RelaxedCommandProcessorTest : public testing::Test {
public:
    void SetUp() override
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp(MockPipelineContext::GetCurrent());
        executor_ = AceType::MakeRefPtr<QueuedExecutor>();
        MockContainer::Current()->SetTaskExecutor(executor_);
        g_completions.clear();
        g_processResult = ProcessResult::SUCCESS;
        g_command.clear();
        g_processScope = -1;
    }

    void TearDown() override
    {
        SetDestroyedContextForTest(nullptr);
        executor_->Drain();
        g_completions.clear();
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }

    RefPtr<QueuedExecutor> executor_;
};

HWTEST_F(RelaxedCommandProcessorTest, Completion_RestoresTypedCallbackAndMapsResult, TestSize.Level1)
{
    for (const auto state : { ExecutionState::SUCCESS, ExecutionState::TARGET_NOT_FOUND,
             ExecutionState::FAILED, ExecutionState::INTERRUPTED_BY_USER }) {
        CompletionState completionState;
        const auto previousScope = ContainerScope::CurrentId();
        ASSERT_EQ(Submit(COMMAND, &completionState), ARKUI_ERROR_CODE_NO_ERROR);
        EXPECT_EQ(completionState.count, 0);
        EXPECT_TRUE(g_command.empty());
        executor_->Drain();
        EXPECT_EQ(g_command, COMMAND);
        EXPECT_EQ(g_processScope, 31);
        EXPECT_EQ(ContainerScope::CurrentId(), previousScope);
        auto completion = g_completions[31].back();
        completion(state);
        EXPECT_EQ(completionState.count, 1);
        EXPECT_EQ(completionState.scope, 31);
        const std::map<ExecutionState, Result> expected = {
            { ExecutionState::SUCCESS, OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_SUCCESS },
            { ExecutionState::TARGET_NOT_FOUND, OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_TARGET_NOT_FOUND },
            { ExecutionState::FAILED, OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_COMMAND_NOT_SUPPORTED },
            { ExecutionState::INTERRUPTED_BY_USER,
                OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_INTERRUPTED_BY_USER },
        };
        EXPECT_EQ(completionState.result, expected.at(state));
        g_command.clear();
    }
}

HWTEST_F(RelaxedCommandProcessorTest, Rejection_DoesNotRetainCallback, TestSize.Level1)
{
    for (const auto* command : {
             "{}", "invalid", "[]", R"({"schemaVersion":"26.1.0.1","cmd":[]})",
             R"({"schemaVersion":"1","cmd":{"type":"backpress"}})",
             R"({"schemaVersion":"26.1.0.1","cmd":{"type":"backpress"},"fallback_cmd":{}})",
             R"({"schemaVersion":2,"cmd":{"type":"backpress"}})",
             R"({"schemaVersion":"26.1.0.1","cmd":{"type":"unknown"}})",
             R"({"schemaVersion":"26.1.0.1","cmd":{"type":"key","action_info":{"keyCode":2049}}})",
             R"({"schemaVersion":"26.1.0.1","cmd":{"type":"key","action_info":{"code":999}}})",
             R"({"schemaVersion":"26.1.0.1","cmd":{"type":"click"}})",
             R"({"schemaVersion":"26.1.0.1","cmd":{"type":"content_switch","mode":"target",)"
             R"("action_info":{"count":0,"coordinates":{"pos":{"x":1,"y":1}}}}})" }) {
        CompletionState state;
        EXPECT_EQ(Submit(command, &state), ARKUI_ERROR_CODE_PARAM_INVALID) << command;
        executor_->Drain();
        EXPECT_TRUE(g_completions.empty());
        EXPECT_TRUE(g_command.empty());
        EXPECT_EQ(state.count, 0);
    }
    std::string hidden = COMMAND;
    hidden.push_back('\0');
    hidden += "hidden";
    EXPECT_EQ(Submit(hidden, nullptr), ARKUI_ERROR_CODE_PARAM_INVALID);
}

HWTEST_F(RelaxedCommandProcessorTest, LogSettingsDoNotChangeValidationOrCompletion, TestSize.Level1)
{
    ScopedLogSuppression suppression;
    MockContainer::SetGetContainerCallback([](int32_t instanceId) -> RefPtr<Container> {
        return instanceId == 31 ? MockContainer::Current() : nullptr;
    });
    CompletionState state;
    EXPECT_EQ(InjectRelaxedCommandImpl(nullptr), ARKUI_ERROR_CODE_PARAM_INVALID);
    EXPECT_EQ(Submit("invalid", &state), ARKUI_ERROR_CODE_PARAM_INVALID);
    EXPECT_EQ(Submit(COMMAND, &state, -1), ARKUI_ERROR_CODE_UI_CONTEXT_INVALID);
    executor_->reject_ = true;
    EXPECT_EQ(Submit(COMMAND, &state), ARKUI_ERROR_CODE_PARAM_INVALID);
    EXPECT_EQ(state.count, 0);
    executor_->reject_ = false;
    ASSERT_EQ(Submit(COMMAND, &state), ARKUI_ERROR_CODE_NO_ERROR);
    executor_->Drain();
    ASSERT_EQ(g_completions[31].size(), 1u);
    g_completions[31][0](ExecutionState::SUCCESS);
    EXPECT_EQ(state.count, 1);
    EXPECT_EQ(state.result, OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_SUCCESS);

    for (const auto* invalid : { "[]", "{}", R"({"action_info":{}})",
             R"({"action_info":{"code":"invalid"}})", R"({"action_info":{"code":2049.5}})" }) {
        EXPECT_FALSE(KeyCommandParser::Validate(JsonUtil::ParseJsonString(invalid)));
    }
    EXPECT_TRUE(KeyCommandParser::Validate(
        JsonUtil::ParseJsonString(R"({"action_info":{"code":2049}})")));
    ScrollCommandParser parser { WeakPtr<PipelineContext>() };
    auto json = JsonUtil::ParseJsonString(
        R"({"mode":"simulating","action_info":{"coordinates":{"x1":10,"y1":20}}})");
    EXPECT_EQ(parser.Parse(json).size(), 1u);
    SystemProperties::debugEnabled_ = true;
    EXPECT_TRUE(KeyCommandParser::Validate(
        JsonUtil::ParseJsonString(R"({"action_info":{"code":2049}})")));
    MockContainer::SetGetContainerCallback(nullptr);
}

HWTEST_F(RelaxedCommandProcessorTest, NullCallback_IsAccepted, TestSize.Level1)
{
    auto command = COMMAND;
    command.push_back('\0');
    ASSERT_EQ(Submit(command, nullptr), ARKUI_ERROR_CODE_NO_ERROR);
    executor_->Drain();
    ASSERT_EQ(g_completions[31].size(), 1u);
    g_completions[31].back()(ExecutionState::SUCCESS);
}

HWTEST_F(RelaxedCommandProcessorTest, InvalidContextAndTaskExecutor_AreRejected, TestSize.Level1)
{
    EXPECT_EQ(InjectRelaxedCommandImpl(nullptr), ARKUI_ERROR_CODE_PARAM_INVALID);
    ArkUIInjectRelaxedCommandParams params = {};
    EXPECT_EQ(InjectRelaxedCommandImpl(&params), ARKUI_ERROR_CODE_PARAM_INVALID);
    params.json = COMMAND.data();
    EXPECT_EQ(InjectRelaxedCommandImpl(&params), ARKUI_ERROR_CODE_PARAM_INVALID);
    MockContainer::Current()->SetTaskExecutor(nullptr);
    EXPECT_EQ(Submit(COMMAND, nullptr), ARKUI_ERROR_CODE_UI_CONTEXT_INVALID);
    MockContainer::TearDown();
    EXPECT_EQ(Submit(COMMAND, nullptr), ARKUI_ERROR_CODE_UI_CONTEXT_INVALID);
    EXPECT_TRUE(g_completions.empty());
}

HWTEST_F(RelaxedCommandProcessorTest, WorkerSubmission_CopiesInputAndRunsOnUI, TestSize.Level1)
{
    CompletionState state;
    int32_t result = -1;
    std::thread worker([&result, &state]() {
        auto command = COMMAND;
        result = Submit(command, &state);
        command.assign("destroyed caller buffer");
    });
    worker.join();
    EXPECT_EQ(result, ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_TRUE(g_command.empty());
    EXPECT_EQ(state.count, 0);
    executor_->Drain();
    EXPECT_EQ(g_command, COMMAND);
    EXPECT_EQ(g_processThread, std::this_thread::get_id());
    ASSERT_EQ(g_completions[31].size(), 1u);
    g_completions[31].back()(ExecutionState::SUCCESS);
    EXPECT_EQ(state.thread, std::this_thread::get_id());
    EXPECT_EQ(state.count, 1);
}

HWTEST_F(RelaxedCommandProcessorTest, PostFailure_RejectsWithoutCallback, TestSize.Level1)
{
    CompletionState state;
    executor_->reject_ = true;
    EXPECT_EQ(Submit(COMMAND, &state), ARKUI_ERROR_CODE_PARAM_INVALID);
    executor_->Drain();
    EXPECT_EQ(state.count, 0);
    EXPECT_TRUE(g_completions.empty());
}

HWTEST_F(RelaxedCommandProcessorTest, AcceptedButUnsupported_ReportsExecutionFailure, TestSize.Level1)
{
    for (const auto result : { ProcessResult::PARSE_ERROR, ProcessResult::VALIDATION_ERROR,
             ProcessResult::NO_VALID_CMD }) {
        CompletionState state;
        g_processResult = result;
        ASSERT_EQ(Submit(COMMAND, &state), ARKUI_ERROR_CODE_NO_ERROR);
        executor_->Drain();
        EXPECT_EQ(state.count, 1);
        EXPECT_EQ(state.result, OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_COMMAND_NOT_SUPPORTED);
    }
}

HWTEST_F(RelaxedCommandProcessorTest, UnregisteredOrReplacedInstance_CompletesWithTargetNotFound, TestSize.Level1)
{
    CompletionState first;
    ASSERT_EQ(Submit(COMMAND, &first), ARKUI_ERROR_CODE_NO_ERROR);
    MockContainer::SetGetContainerCallback([](int32_t) -> RefPtr<Container> { return nullptr; });
    executor_->Drain();
    EXPECT_EQ(first.count, 1);
    EXPECT_EQ(first.result, OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_TARGET_NOT_FOUND);
    MockContainer::SetGetContainerCallback(nullptr);
    CompletionState second;
    ASSERT_EQ(Submit(COMMAND, &second), ARKUI_ERROR_CODE_NO_ERROR);
    auto replacement = AceType::MakeRefPtr<MockContainer>(MockPipelineContext::GetCurrent());
    MockContainer::SetGetContainerCallback([replacement](int32_t) -> RefPtr<Container> { return replacement; });
    executor_->Drain();
    EXPECT_EQ(second.count, 1);
    EXPECT_EQ(second.result, OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_TARGET_NOT_FOUND);
    EXPECT_TRUE(g_command.empty());
}

HWTEST_F(RelaxedCommandProcessorTest, ExpiredOwner_CompletesWithTargetNotFound, TestSize.Level1)
{
    CompletionState state;
    ASSERT_EQ(Submit(COMMAND, &state), ARKUI_ERROR_CODE_NO_ERROR);
    MockContainer::TearDown();
    executor_->Drain();
    EXPECT_EQ(state.count, 1);
    EXPECT_EQ(state.result, OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_TARGET_NOT_FOUND);
    EXPECT_TRUE(g_command.empty());
}

HWTEST_F(RelaxedCommandProcessorTest, MissingOrDestroyedPipeline_CompletesWithTargetNotFound, TestSize.Level1)
{
    for (bool destroyed : { false, true }) {
        auto pipeline = MockPipelineContext::GetCurrent();
        auto owner = AceType::MakeRefPtr<MockContainer>(destroyed ? pipeline : nullptr);
        owner->SetTaskExecutor(executor_);
        MockContainer::SetGetContainerCallback([owner](int32_t) -> RefPtr<Container> { return owner; });
        CompletionState state;
        ASSERT_EQ(Submit(COMMAND, &state), ARKUI_ERROR_CODE_NO_ERROR);
        if (destroyed) {
            SetDestroyedContextForTest(pipeline.GetRawPtr());
        }
        executor_->Drain();
        EXPECT_EQ(state.count, 1);
        EXPECT_EQ(state.result, OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_TARGET_NOT_FOUND);
        EXPECT_TRUE(g_command.empty());
        SetDestroyedContextForTest(nullptr);
        MockContainer::SetGetContainerCallback(nullptr);
    }
}

HWTEST_F(RelaxedCommandProcessorTest, ConcurrentInstances_DoNotShareCallbacksOrBusyGate, TestSize.Level1)
{
    auto firstOwner = MockContainer::Current();
    auto secondOwner = AceType::MakeRefPtr<MockContainer>(MockPipelineContext::GetCurrent());
    secondOwner->SetTaskExecutor(executor_);
    MockContainer::SetGetContainerCallback([firstOwner, secondOwner](int32_t id) -> RefPtr<Container> {
        return id == 31 ? firstOwner : (id == 32 ? secondOwner : nullptr);
    });
    std::vector<CompletionState> states(8);
    std::vector<int32_t> results(8, -1);
    std::vector<std::thread> workers;
    for (size_t i = 0; i < states.size(); ++i) {
        workers.emplace_back([&results, &states, i]() { results[i] = Submit(COMMAND, &states[i], 31 + i % 2); });
    }
    for (auto& worker : workers) {
        worker.join();
    }
    executor_->Drain();
    ASSERT_EQ(g_completions[31].size(), 4u);
    ASSERT_EQ(g_completions[32].size(), 4u);
    for (auto& completion : g_completions[31]) {
        completion(ExecutionState::SUCCESS);
    }
    for (auto& completion : g_completions[32]) {
        completion(ExecutionState::INTERRUPTED_BY_USER);
    }
    for (size_t i = 0; i < states.size(); ++i) {
        EXPECT_EQ(results[i], ARKUI_ERROR_CODE_NO_ERROR);
        EXPECT_EQ(states[i].count, 1);
        EXPECT_EQ(states[i].scope, 31 + i % 2);
        EXPECT_EQ(states[i].result, i % 2 == 0 ? OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_SUCCESS
            : OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_INTERRUPTED_BY_USER);
    }
}

HWTEST_F(RelaxedCommandProcessorTest, ValidOptionalScrollDefaults_AreAcceptedFromWorker, TestSize.Level1)
{
    const std::string command = R"({"schemaVersion":"26.1.0.1","cmd":{"type":"scroll","mode":"simulating",)"
                                R"("action_info":{"coordinates":{"x1":10,"y1":10}}}})";
    int32_t result = -1;
    std::thread worker([&result, &command]() { result = Submit(command, nullptr); });
    worker.join();
    EXPECT_EQ(result, ARKUI_ERROR_CODE_NO_ERROR);
    executor_->Drain();
    EXPECT_EQ(g_command, command);
}
} // namespace OHOS::Ace::NG
