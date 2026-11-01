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
#include <vector>

#include "mock_pipeline_destruction.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/components_ng/relaxed_interaction/executors/key_executor.h"
#include "core/event/key_event.h"

using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
PipelineBase* g_destroyedContext = nullptr;
}

void SetDestroyedContextForTest(PipelineBase* context)
{
    g_destroyedContext = context;
}

extern "C" bool RealPipelineIsDestroyed(PipelineBase* context)
    asm("__real__ZN4OHOS3Ace12PipelineBase11IsDestroyedEv");
extern "C" bool WrapPipelineIsDestroyed(PipelineBase* context)
    asm("__wrap__ZN4OHOS3Ace12PipelineBase11IsDestroyedEv");

extern "C" bool WrapPipelineIsDestroyed(PipelineBase* context)
{
    return context == g_destroyedContext || RealPipelineIsDestroyed(context);
}

class KeyPipelineContext : public MockPipelineContext {
public:
    bool OnNonPointerEvent(const NonPointerEvent& event) override
    {
        return onEvent ? onEvent(event) : false;
    }

    std::function<bool(const NonPointerEvent&)> onEvent;
};

class KeyExecutorTest : public testing::Test {
protected:
    void SetUp() override
    {
        context_ = AceType::MakeRefPtr<KeyPipelineContext>();
        context_->onEvent = [this](const NonPointerEvent& event) {
            if (event.eventType != UIInputEventType::KEY) {
                return false;
            }
            const auto& key = static_cast<const KeyEvent&>(event);
            events_.push_back(key);
            if (destroyOnDown_ && key.action == KeyAction::DOWN) {
                SetDestroyedContextForTest(context_.GetRawPtr());
            }
            return key.action == KeyAction::DOWN ? downHandled_ : upHandled_;
        };
    }

    void TearDown() override
    {
        SetDestroyedContextForTest(nullptr);
    }

    RefPtr<KeyPipelineContext> context_;
    std::vector<KeyEvent> events_;
    bool downHandled_ = true;
    bool upHandled_ = true;
    bool destroyOnDown_ = false;
};

HWTEST_F(KeyExecutorTest, DispatchesMatchingDownAndUp, TestSize.Level1)
{
    KeyExecutor executor(context_, static_cast<int32_t>(KeyCode::KEY_TAB));
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::SUCCESS);
    ASSERT_EQ(events_.size(), 2u);
    const auto& down = events_[0];
    const auto& up = events_[1];
    EXPECT_EQ(down.code, KeyCode::KEY_TAB);
    EXPECT_EQ(down.action, KeyAction::DOWN);
    EXPECT_EQ(down.sourceType, SourceType::KEYBOARD);
    EXPECT_TRUE(down.IsExactlyKey({ KeyCode::KEY_TAB }));
    EXPECT_TRUE(down.isInjected);
    EXPECT_EQ(up.code, down.code);
    EXPECT_EQ(up.action, KeyAction::UP);
    EXPECT_TRUE(up.pressedCodes.empty());
    EXPECT_TRUE(up.isInjected);
}

HWTEST_F(KeyExecutorTest, DestructionDuringDownStopsDispatch, TestSize.Level1)
{
    destroyOnDown_ = true;
    KeyExecutor executor(context_, static_cast<int32_t>(KeyCode::KEY_TAB));
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::FAILED);
    EXPECT_EQ(executor.GetFailureState(), ExecutionState::TARGET_NOT_FOUND);
    ASSERT_EQ(events_.size(), 1u);
    EXPECT_EQ(events_[0].action, KeyAction::DOWN);
}

HWTEST_F(KeyExecutorTest, ReleasesKeyWhenDownIsNotHandled, TestSize.Level1)
{
    downHandled_ = false;
    KeyExecutor executor(context_, static_cast<int32_t>(KeyCode::KEY_TAB));
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::SUCCESS);
    ASSERT_EQ(events_.size(), 2u);
    EXPECT_EQ(events_[1].action, KeyAction::UP);
}

HWTEST_F(KeyExecutorTest, UnhandledKeyReportsFailure, TestSize.Level1)
{
    downHandled_ = false;
    upHandled_ = false;
    KeyExecutor executor(context_, static_cast<int32_t>(KeyCode::KEY_TAB));
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::FAILED);
    EXPECT_EQ(events_.size(), 2u);
}

HWTEST_F(KeyExecutorTest, ExpiredContextReportsFailure, TestSize.Level1)
{
    KeyExecutor executor(context_, static_cast<int32_t>(KeyCode::KEY_TAB));
    context_.Reset();
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::FAILED);
}
} // namespace OHOS::Ace::NG
