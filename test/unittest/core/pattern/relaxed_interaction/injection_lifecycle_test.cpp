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
#include "core/components_ng/relaxed_interaction/executors/scroll_simulating_executor.h"
#include "core/components_ng/relaxed_interaction/executors/simulate_touch_executor.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing::ext;

namespace OHOS::Ace::NG {
class InjectionTouchContext : public MockPipelineContext {
public:
    void OnTouchEvent(const TouchEvent& event, bool = false) override
    {
        onTouch(event);
    }
    std::function<void(const TouchEvent&)> onTouch;
};

class InjectionLifecycleTest : public testing::Test {
protected:
    void SetUp() override
    {
        context_ = AceType::MakeRefPtr<InjectionTouchContext>();
        context_->onTouch = [this](const TouchEvent& event) { events_.push_back(event); };
        command_.mode = ExecuteMode::SIMULATING;
        command_.isY2Set = true;
        command_.actionInfo.coordinates = { 10.0f, 20.0f, 10.0f, -220.0f };
    }
    void TearDown() override
    {
        SetDestroyedContextForTest(nullptr);
    }
    RefPtr<InjectionTouchContext> context_;
    std::vector<TouchEvent> events_;
    Command command_ = {};
};

HWTEST_F(InjectionLifecycleTest, ScrollCancellationReleasesLastContactOnce, TestSize.Level1)
{
    ScrollSimulatingExecutor executor(context_, command_);
    executor.Cancel();
    EXPECT_TRUE(events_.empty());
    ASSERT_EQ(executor.ExecuteStep(), ExecutorResult::PENDING);
    ASSERT_EQ(executor.ExecuteStep(), ExecutorResult::PENDING);
    ASSERT_EQ(events_.size(), 2u);
    const auto last = events_.back();
    executor.Cancel();
    executor.Cancel();
    ASSERT_EQ(events_.size(), 3u);
    EXPECT_EQ(events_.back().type, TouchType::CANCEL);
    EXPECT_FLOAT_EQ(events_.back().x, last.x);
    EXPECT_FLOAT_EQ(events_.back().y, last.y);
}

HWTEST_F(InjectionLifecycleTest, CompletedScrollNeedsNoAdditionalRelease, TestSize.Level1)
{
    ScrollSimulatingExecutor executor(context_, command_);
    ExecutorResult result = ExecutorResult::PENDING;
    for (int i = 0; i < 20 && result == ExecutorResult::PENDING; ++i) {
        result = executor.ExecuteStep();
    }
    ASSERT_EQ(result, ExecutorResult::SUCCESS);
    ASSERT_FALSE(events_.empty());
    EXPECT_EQ(events_.back().type, TouchType::UP);
    const auto count = events_.size();
    executor.Cancel();
    EXPECT_EQ(events_.size(), count);
}

HWTEST_F(InjectionLifecycleTest, ScrollCancellationDoesNotAccessUnavailableContext, TestSize.Level1)
{
    ScrollSimulatingExecutor destroyed(context_, command_);
    ASSERT_EQ(destroyed.ExecuteStep(), ExecutorResult::PENDING);
    SetDestroyedContextForTest(context_.GetRawPtr());
    destroyed.Cancel();
    EXPECT_EQ(events_.size(), 1u);
    SetDestroyedContextForTest(nullptr);
    ScrollSimulatingExecutor expired(context_, command_);
    ASSERT_EQ(expired.ExecuteStep(), ExecutorResult::PENDING);
    context_.Reset();
    expired.Cancel();
    EXPECT_EQ(events_.size(), 2u);
}

HWTEST_F(InjectionLifecycleTest, InvalidatedClickContextReportsTargetNotFound, TestSize.Level1)
{
    SetDestroyedContextForTest(context_.GetRawPtr());
    SimulateTouchExecutor executor(context_, PointF(10.0f, 20.0f));
    EXPECT_EQ(executor.ExecuteStep(), ExecutorResult::FAILED);
    EXPECT_EQ(executor.GetFailureState(), ExecutionState::TARGET_NOT_FOUND);
    ASSERT_EQ(events_.size(), 1u);
    EXPECT_EQ(events_.front().type, TouchType::DOWN);
}
} // namespace OHOS::Ace::NG
