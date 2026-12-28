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

#include <chrono>
#include <limits>
#include <thread>

#include "gtest/gtest.h"

#define private public
#define protected public
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_font_manager.h"
#include "test/mock/frameworks/core/common/mock_frontend.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/common/mock_window.h"

#include "base/utils/time_util.h"
#include "core/accessibility/accessibility_manager_ng.h"
#include "core/common/event_manager.h"
#include "core/common/statistic_event_reporter.h"
#include "core/components/theme/theme_constants.h"
#include "core/components_ng/base/async_load_config.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/drag_drop/drag_drop_manager.h"
#include "core/components_ng/manager/safe_area/safe_area_manager.h"
#include "core/components_ng/pattern/container_modal/container_modal_theme.h"
#include "core/components_ng/pattern/custom/custom_measure_layout_node.h"
#include "core/components_ng/pattern/custom/custom_node.h"
#include "core/components_ng/pattern/custom/custom_node_base.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/pipeline_ng/async_load_scheduler.h"
#include "core/pipeline_ng/pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t DEFAULT_INSTANCE_ID = 0;
constexpr int64_t FAR_FUTURE_DEADLINE = std::numeric_limits<int64_t>::max();
constexpr int64_t ONE_MS_IN_NS = 1000000;
constexpr int64_t DEFAULT_TIMEOUT_MS = 1000; // frozen API default (custom_node_base.cpp)
} // namespace

// Direct TDD of the real AsyncLoadScheduler: this target compiles
// async_load_scheduler.cpp (the pattern-test target links mock scope stubs
// instead, so the scheduler algorithm itself is only covered here). The
// fixture drives a real PipelineContext wired to a gmock MockWindow, so both
// AddAsyncLoadTask queuing and RequestFrame backpressure are observable.
class AsyncLoadSchedulerTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        auto window = std::make_shared<MockWindow>();
        EXPECT_CALL(*window, RequestFrame()).Times(AnyNumber()).WillRepeatedly(Invoke([]() {
            ++requestFrameCount_;
        }));
        EXPECT_CALL(*window, FlushTasks(testing::_)).Times(AnyNumber());
        EXPECT_CALL(*window, OnHide()).Times(AnyNumber());
        EXPECT_CALL(*window, OnShow()).Times(AnyNumber());
        EXPECT_CALL(*window, RecordFrameTime(_, _)).Times(AnyNumber());
        EXPECT_CALL(*window, FlushModifier()).Times(AnyNumber());
        EXPECT_CALL(*window, SetRootFrameNode(_)).Times(AnyNumber());
        auto frontend = AceType::MakeRefPtr<testing::NiceMock<MockFrontend>>();
        context_ = AceType::MakeRefPtr<PipelineContext>(
            window, AceType::MakeRefPtr<MockTaskExecutor>(), nullptr, frontend, DEFAULT_INSTANCE_ID);
        context_->SetEventManager(AceType::MakeRefPtr<EventManager>());
        context_->fontManager_ = FontManager::Create();
        context_->statisticEventReporter_ = std::make_shared<StatisticEventReporter>();
        MockContainer::SetUp();
        MockContainer::Current()->pipelineContext_ = context_;

        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        context_->SetThemeManager(themeManager);
        auto themeConstants = AceType::MakeRefPtr<ThemeConstants>(nullptr);
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<ContainerModalTheme>()));
        EXPECT_CALL(*themeManager, GetThemeConstants()).WillRepeatedly(Return(themeConstants));

        scheduler_ = context_->GetAsyncLoadScheduler();
        ASSERT_NE(scheduler_, nullptr);
    }

    static void TearDownTestSuite()
    {
        if (context_) {
            context_->Destroy();
            context_->window_.reset();
        }
        context_ = nullptr;
        scheduler_ = nullptr;
        MockContainer::TearDown();
    }

    void SetUp() override
    {
        requestFrameCount_ = 0;
        scheduler_->idleEntries_.clear();
        scheduler_->forceCount_ = 0;
        context_->asyncLoadTasks_.clear();
    }

    void TearDown() override {}

    static int32_t MakeNodeId()
    {
        return ElementRegister::GetInstance()->MakeUniqueId();
    }

    // A CustomNode whose first build engaged the deferral gate: state PENDING,
    // content deferred and the idle entry auto-registered through the real
    // pipeline facade (the production registration path).
    static RefPtr<CustomNode> MakePendingNode(std::optional<int32_t> timeoutMs)
    {
        auto nodeId = MakeNodeId();
        auto node = CustomNode::CreateCustomNode(nodeId, "SchedulerTestView");
        RenderFunction renderFunction = [contentId = MakeNodeId()](
                                             int64_t deadline, bool& isTimeout) -> RefPtr<UINode> {
            return FrameNode::CreateFrameNode("scheduler_content", contentId, AceType::MakeRefPtr<Pattern>());
        };
        node->SetRenderFunction(renderFunction);
        AsyncLoadConfig config;
        config.timeoutMs = timeoutMs;
        node->SetAsyncLoadConfig(std::make_shared<AsyncLoadConfig>(std::move(config)));
        node->AttachToMainTree(true, AceType::RawPtr(context_));
        node->Build(nullptr);
        return node;
    }

    // A CustomMeasureLayoutNode host driven through its own gate entry
    // (TryStartAsyncLoad), mirroring the measure-host production path.
    static RefPtr<CustomMeasureLayoutNode> MakePendingMeasureNode(std::optional<int32_t> timeoutMs)
    {
        auto node = CustomMeasureLayoutNode::CreateCustomMeasureLayoutNode(MakeNodeId(), "SchedulerMeasureView");
        RenderFunction renderFunction = [contentId = MakeNodeId()](
                                             int64_t deadline, bool& isTimeout) -> RefPtr<UINode> {
            return FrameNode::CreateFrameNode("scheduler_measure_content", contentId, AceType::MakeRefPtr<Pattern>());
        };
        node->SetRenderFunction(renderFunction);
        AsyncLoadConfig config;
        config.timeoutMs = timeoutMs;
        node->SetAsyncLoadConfig(std::make_shared<AsyncLoadConfig>(std::move(config)));
        node->AttachToMainTree(true, AceType::RawPtr(context_));
        node->TryStartAsyncLoad();
        return node;
    }

    // A render function that never settles within its slice: it reports a
    // timeout and yields no content, so the scheduler stays the only source of
    // side effects in the slicing test; the timeout contract restores the
    // render function for resumption (idle slicing).
    static RenderFunction MakeNeverFinishingRender()
    {
        return [](int64_t deadline, bool& isTimeout) -> RefPtr<UINode> {
            isTimeout = true;
            return nullptr;
        };
    }

    static int64_t FirstEntryTimestamp()
    {
        EXPECT_FALSE(scheduler_->idleEntries_.empty());
        return scheduler_->idleEntries_.front().enableTimestamp;
    }

    static RefPtr<PipelineContext> context_;
    static AsyncLoadScheduler* scheduler_;
    static int32_t requestFrameCount_;
};

RefPtr<PipelineContext> AsyncLoadSchedulerTestNg::context_ = nullptr;
AsyncLoadScheduler* AsyncLoadSchedulerTestNg::scheduler_ = nullptr;
int32_t AsyncLoadSchedulerTestNg::requestFrameCount_ = 0;

/**
 * @tc.name: SchedulerLazyCreation001
 * @tc.desc: the scheduler is created lazily and exactly once per pipeline: a
 *           freshly constructed pipeline owns none, the first facade query
 *           creates the single instance (owned by and bound to that pipeline)
 *           and every later query returns that same instance.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, SchedulerLazyCreation001, TestSize.Level1)
{
    // A pipeline that has never asked for its scheduler.
    auto window = std::make_shared<testing::NiceMock<MockWindow>>();
    auto frontend = AceType::MakeRefPtr<testing::NiceMock<MockFrontend>>();
    auto context = AceType::MakeRefPtr<PipelineContext>(
        window, AceType::MakeRefPtr<MockTaskExecutor>(), nullptr, frontend, DEFAULT_INSTANCE_ID);
    ASSERT_NE(context, nullptr);

    // Lazy: construction alone leaves the pipeline without a scheduler.
    ASSERT_EQ(context->asyncLoadScheduler_.get(), nullptr);

    // The first query creates it, owned by this pipeline...
    auto* created = context->GetAsyncLoadScheduler();
    ASSERT_NE(created, nullptr);
    EXPECT_EQ(context->asyncLoadScheduler_.get(), created);
    // ...and bound to it (not a shared or a foreign instance).
    EXPECT_EQ(&created->owner_, AceType::RawPtr(context));

    // Created once: later queries return that same instance, never a new one.
    EXPECT_EQ(context->GetAsyncLoadScheduler(), created);
    EXPECT_EQ(context->GetAsyncLoadScheduler(), created);

    context->Destroy();
    context->window_.reset();
    context = nullptr;
}

/**
 * @tc.name: BuildScopeEnterExit001
 * @tc.desc: the module-level build scope is closed by default, opened by
 *           EnterBuildScope and closed again by ExitBuildScope.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, BuildScopeEnterExit001, TestSize.Level1)
{
    EXPECT_FALSE(AsyncLoadScheduler::InBuildScope());
    AsyncLoadScheduler::EnterBuildScope();
    EXPECT_TRUE(AsyncLoadScheduler::InBuildScope());
    AsyncLoadScheduler::ExitBuildScope();
    EXPECT_FALSE(AsyncLoadScheduler::InBuildScope());
}

/**
 * @tc.name: BuildScopeNesting002
 * @tc.desc: the scope depth nests: an inner scope keeps the flag set until
 *           every level has exited (descendant suppression stays active
 *           across nested builds).
 */
HWTEST_F(AsyncLoadSchedulerTestNg, BuildScopeNesting002, TestSize.Level1)
{
    AsyncLoadScheduler::EnterBuildScope();
    AsyncLoadScheduler::EnterBuildScope();
    EXPECT_TRUE(AsyncLoadScheduler::InBuildScope());
    AsyncLoadScheduler::ExitBuildScope();
    EXPECT_TRUE(AsyncLoadScheduler::InBuildScope());
    AsyncLoadScheduler::ExitBuildScope();
    EXPECT_FALSE(AsyncLoadScheduler::InBuildScope());
}

/**
 * @tc.name: BuildScopeGuardRaii003
 * @tc.desc: the RAII guard brackets an executing asynchronous build: the scope
 *           is open inside the guarded region and closed after it, even on
 *           early returns.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, BuildScopeGuardRaii003, TestSize.Level1)
{
    {
        AsyncLoadScheduler::BuildScopeGuard guard;
        EXPECT_TRUE(AsyncLoadScheduler::InBuildScope());
    }
    EXPECT_FALSE(AsyncLoadScheduler::InBuildScope());
}

/**
 * @tc.name: RegisterSnapshotsDefaultTimeout001
 * @tc.desc: registration snapshots the node's resolved timeout (the frozen
 *           1000 ms API default when the config omits it) and holds the
 *           node's weak reference.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, RegisterSnapshotsDefaultTimeout001, TestSize.Level1)
{
    auto node = MakePendingNode(std::nullopt);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);
    const auto& entry = scheduler_->idleEntries_.front();
    EXPECT_EQ(entry.node.Upgrade(), node);
    EXPECT_EQ(entry.resolvedTimeoutMs, DEFAULT_TIMEOUT_MS);
}

/**
 * @tc.name: RegisterSnapshotsExplicitTimeout002
 * @tc.desc: an explicitly configured timeout crosses into the entry snapshot
 *           unchanged (the entry is the single countdown authority).
 */
HWTEST_F(AsyncLoadSchedulerTestNg, RegisterSnapshotsExplicitTimeout002, TestSize.Level1)
{
    auto node = MakePendingNode(250);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);
    EXPECT_EQ(scheduler_->idleEntries_.front().resolvedTimeoutMs, 250);
}

/**
 * @tc.name: RegisterReplacesPreviousEntry003
 * @tc.desc: one live entry per node: a remount re-registration replaces the
 *           previous entry instead of adding a second one and restarts the
 *           countdown (remount resume: fresh timer).
 */
HWTEST_F(AsyncLoadSchedulerTestNg, RegisterReplacesPreviousEntry003, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);
    auto oldTimestamp = FirstEntryTimestamp();
    std::this_thread::sleep_for(std::chrono::milliseconds(2));

    scheduler_->RegisterIdleEntry(WeakPtr<UINode>(node));
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);
    EXPECT_GT(scheduler_->idleEntries_.front().enableTimestamp, oldTimestamp);
}

/**
 * @tc.name: RegisterIgnoresExpiredWeak004
 * @tc.desc: an expired weak reference (node destroyed between the facade call
 *           and registration) registers nothing — no entry, no crash.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, RegisterIgnoresExpiredWeak004, TestSize.Level1)
{
    WeakPtr<UINode> dead;
    scheduler_->RegisterIdleEntry(dead);
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
}

/**
 * @tc.name: RegisterIgnoresNonCustomNode005
 * @tc.desc: only custom-component hosts join the idle set: a plain FrameNode
 *           weak reference is ignored (dispatch cannot talk to it).
 */
HWTEST_F(AsyncLoadSchedulerTestNg, RegisterIgnoresNonCustomNode005, TestSize.Level1)
{
    auto frame = FrameNode::CreateFrameNode("plain_frame", MakeNodeId(), AceType::MakeRefPtr<Pattern>());
    scheduler_->RegisterIdleEntry(WeakPtr<UINode>(frame));
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
}

/**
 * @tc.name: RemoveIdleEntryRemovesOnlyMatch006
 * @tc.desc: removal is per-node: the matching entry disappears, other entries
 *           stay, and removing an unregistered node is a no-op.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, RemoveIdleEntryRemovesOnlyMatch006, TestSize.Level1)
{
    auto node1 = MakePendingNode(500);
    auto node2 = MakePendingNode(500);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 2UL);

    scheduler_->RemoveIdleEntry(WeakPtr<UINode>(node1));
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);
    EXPECT_EQ(scheduler_->idleEntries_.front().node.Upgrade(), node2);

    auto stranger = MakePendingNode(500);
    scheduler_->RemoveIdleEntry(WeakPtr<UINode>(stranger));
    EXPECT_EQ(scheduler_->idleEntries_.size(), 1UL);
}

/**
 * @tc.name: ForceTaskBuildsPendingNode001
 * @tc.desc: the forced task of a live, attached, active node builds the whole
 *           content synchronously (DONE, content mounted) and spends exactly
 *           one unit of the per-frame force budget.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, ForceTaskBuildsPendingNode001, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    ASSERT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING);

    auto task = scheduler_->MakeForceTask(WeakPtr<UINode>(node));
    task();
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    EXPECT_EQ(node->GetChildren().size(), 1UL);
    EXPECT_EQ(scheduler_->forceCount_, 1);
}

/**
 * @tc.name: ForceTaskBuildScopeDuringBuild002
 * @tc.desc: the forced build is bracketed by the module build scope:
 *           descendants created inside it observe synchronous semantics, and
 *           the scope is closed again once the build settles.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, ForceTaskBuildScopeDuringBuild002, TestSize.Level1)
{
    bool scopeSeenDuringBuild = false;
    auto node = CustomNode::CreateCustomNode(MakeNodeId(), "SchedulerScopeView");
    RenderFunction renderFunction = [&scopeSeenDuringBuild](
                                         int64_t deadline, bool& isTimeout) -> RefPtr<UINode> {
        scopeSeenDuringBuild = AsyncLoadScheduler::InBuildScope();
        return FrameNode::CreateFrameNode("scheduler_content", MakeNodeId(), AceType::MakeRefPtr<Pattern>());
    };
    node->SetRenderFunction(renderFunction);
    AsyncLoadConfig config;
    config.timeoutMs = 500;
    node->SetAsyncLoadConfig(std::make_shared<AsyncLoadConfig>(std::move(config)));
    node->AttachToMainTree(true, AceType::RawPtr(context_));
    node->Build(nullptr);
    ASSERT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING);

    auto task = scheduler_->MakeForceTask(WeakPtr<UINode>(node));
    task();
    EXPECT_TRUE(scopeSeenDuringBuild);
    EXPECT_FALSE(AsyncLoadScheduler::InBuildScope());
}

/**
 * @tc.name: ForceTaskSkipsCompletedNode003
 * @tc.desc: a task that fires after the node completed (finished between
 *           transfer and execution) is a weak-reference skip: no rebuild, no
 *           budget spent, no crash.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, ForceTaskSkipsCompletedNode003, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    node->ForceLoad(); // settled out-of-band before the task executes
    ASSERT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    scheduler_->RemoveIdleEntry(WeakPtr<UINode>(node));

    auto task = scheduler_->MakeForceTask(WeakPtr<UINode>(node));
    task();
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    EXPECT_EQ(scheduler_->forceCount_, 0);
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
}

/**
 * @tc.name: ForceTaskSkipsDetachedNode004
 * @tc.desc: a task that fires after its node left the pipeline (instance
 *           switch) must not build: the entry is gone and the state is kept
 *           for the remount resume path.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, ForceTaskSkipsDetachedNode004, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    auto task = scheduler_->MakeForceTask(WeakPtr<UINode>(node));

    node->DetachFromMainTree(true, AceType::RawPtr(context_));
    ASSERT_FALSE(node->IsOnMainTree());
    ASSERT_TRUE(scheduler_->idleEntries_.empty()); // detach drops the entry

    task();
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING); // kept for resume
    EXPECT_EQ(scheduler_->forceCount_, 0);
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
}

/**
 * @tc.name: ForceTaskRequeuesFrozenNode005
 * @tc.desc: frozen components take no forced builds: the task returns the node
 *           to the idle set instead (countdown suspended until activation)
 *           and builds nothing.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, ForceTaskRequeuesFrozenNode005, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    scheduler_->RemoveIdleEntry(WeakPtr<UINode>(node)); // isolate the frozen path
    node->SetJSViewActive(false);
    ASSERT_FALSE(node->GetJsActive());

    auto task = scheduler_->MakeForceTask(WeakPtr<UINode>(node));
    task();
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING); // not built
    EXPECT_EQ(scheduler_->forceCount_, 0);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL); // returned to the idle set
    EXPECT_EQ(scheduler_->idleEntries_.front().node.Upgrade(), node);
    EXPECT_TRUE(context_->asyncLoadTasks_.empty()); // not requeued as a task
}

/**
 * @tc.name: ForceTaskSkipsExpiredWeak006
 * @tc.desc: a task holding an expired weak reference (node destroyed between
 *           transfer and execution) is a skip, not a lost load: nothing
 *           happens and nothing crashes.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, ForceTaskSkipsExpiredWeak006, TestSize.Level1)
{
    auto task = scheduler_->MakeForceTask(WeakPtr<UINode>());
    task();
    EXPECT_EQ(scheduler_->forceCount_, 0);
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
    EXPECT_TRUE(context_->asyncLoadTasks_.empty());
}

/**
 * @tc.name: ForceTaskRequeuesAtFrameLimit007
 * @tc.desc: at most FORCE_LIMIT_PER_FRAME forced builds per frame: a task
 *           firing at the limit requeues itself into the pipeline task queue
 *           without building; the next frame's checkpoint resets the budget
 *           and the requeued task then completes the build.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, ForceTaskRequeuesAtFrameLimit007, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    scheduler_->RemoveIdleEntry(WeakPtr<UINode>(node)); // isolate the requeue path
    scheduler_->forceCount_ = AsyncLoadScheduler::FORCE_LIMIT_PER_FRAME;

    auto task = scheduler_->MakeForceTask(WeakPtr<UINode>(node));
    task();
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING); // deferred to next frame
    EXPECT_EQ(scheduler_->forceCount_, AsyncLoadScheduler::FORCE_LIMIT_PER_FRAME); // budget untouched
    ASSERT_EQ(context_->asyncLoadTasks_.size(), 1UL); // requeued (queue requests a frame)

    // Next frame: FlushAsyncLoadTask resets the budget (OnVsyncFlush) and runs
    // the requeued task, which now builds.
    context_->FlushAsyncLoadTask();
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    EXPECT_EQ(node->GetChildren().size(), 1UL);
}

/**
 * @tc.name: ForceTaskBuildsMeasureHost008
 * @tc.desc: the dispatch helpers also drive the measure host kind: a forced
 *           task on a pending CustomMeasureLayoutNode settles it DONE.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, ForceTaskBuildsMeasureHost008, TestSize.Level1)
{
    auto node = MakePendingMeasureNode(500);
    ASSERT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING);

    auto task = scheduler_->MakeForceTask(WeakPtr<UINode>(node));
    task();
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    EXPECT_EQ(scheduler_->forceCount_, 1);
}

/**
 * @tc.name: VsyncFlushResetsForceBudget001
 * @tc.desc: the vsync checkpoint resets the per-frame force budget even when
 *           the idle set is empty (the counter never leaks across frames).
 */
HWTEST_F(AsyncLoadSchedulerTestNg, VsyncFlushResetsForceBudget001, TestSize.Level1)
{
    scheduler_->forceCount_ = 5;
    scheduler_->OnVsyncFlush(GetSysTimestamp());
    EXPECT_EQ(scheduler_->forceCount_, 0);
}

/**
 * @tc.name: VsyncFlushNoArgResetsForceBudgetAndNoOps009
 * @tc.desc: the production no-argument entry point resets the per-frame
 *           force budget itself even when the idle set is empty, and stays
 *           a no-op there (no queue request, nothing built).
 */
HWTEST_F(AsyncLoadSchedulerTestNg, VsyncFlushNoArgResetsForceBudgetAndNoOps009, TestSize.Level1)
{
    scheduler_->forceCount_ = 5;
    scheduler_->OnVsyncFlush();
    EXPECT_EQ(scheduler_->forceCount_, 0);
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
    EXPECT_TRUE(context_->asyncLoadTasks_.empty());
}

/**
 * @tc.name: VsyncFlushNoArgTransfersExpiredEntry010
 * @tc.desc: the production no-argument entry point reads the clock itself:
 *           a zero-timeout (pre-expired) entry is transferred into the
 *           pipeline force queue, same semantics as the injected overload.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, VsyncFlushNoArgTransfersExpiredEntry010, TestSize.Level1)
{
    auto node = MakePendingNode(0);
    scheduler_->OnVsyncFlush();
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
    EXPECT_EQ(context_->asyncLoadTasks_.size(), 1UL);
}

/**
 * @tc.name: VsyncFlushTransfersExpiredEntry002
 * @tc.desc: timeout backstop boundary: an entry expires exactly when
 *           now - registration >= resolvedTimeoutMs (one ns earlier it does
 *           not); the expired entry is transferred into the pipeline force
 *           queue (which requests a frame) and erased from the idle set, and
 *           the transferred task completes the build.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, VsyncFlushTransfersExpiredEntry002, TestSize.Level1)
{
    constexpr int64_t timeoutMs = 1000;
    auto node = MakePendingNode(static_cast<int32_t>(timeoutMs));
    auto registeredAt = FirstEntryTimestamp();
    requestFrameCount_ = 0;

    // one nanosecond before the deadline: still idle-only
    scheduler_->OnVsyncFlush(registeredAt + timeoutMs * ONE_MS_IN_NS - 1);
    EXPECT_EQ(scheduler_->idleEntries_.size(), 1UL);
    EXPECT_TRUE(context_->asyncLoadTasks_.empty());

    // exactly at the deadline: expired, transferred, erased
    scheduler_->OnVsyncFlush(registeredAt + timeoutMs * ONE_MS_IN_NS);
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
    ASSERT_EQ(context_->asyncLoadTasks_.size(), 1UL);
    EXPECT_GE(requestFrameCount_, 1); // the queue requests a frame

    context_->FlushAsyncLoadTask(); // executes the transferred forced build
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    EXPECT_EQ(node->GetChildren().size(), 1UL);
}

/**
 * @tc.name: VsyncFlushZeroTimeoutPreExpired003
 * @tc.desc: a zero timeout is pre-expired: the entry is forced on the first
 *           scheduling frame after registration.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, VsyncFlushZeroTimeoutPreExpired003, TestSize.Level1)
{
    auto node = MakePendingNode(0);
    scheduler_->OnVsyncFlush(GetSysTimestamp());
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
    EXPECT_EQ(context_->asyncLoadTasks_.size(), 1UL);
}

/**
 * @tc.name: VsyncFlushNegativeTimeoutNeverExpires004
 * @tc.desc: a negative timeout never forces: even a far-future checkpoint
 *           keeps the entry in the idle set (idle-only completion).
 */
HWTEST_F(AsyncLoadSchedulerTestNg, VsyncFlushNegativeTimeoutNeverExpires004, TestSize.Level1)
{
    auto node = MakePendingNode(-1);
    scheduler_->OnVsyncFlush(std::numeric_limits<int64_t>::max());
    EXPECT_EQ(scheduler_->idleEntries_.size(), 1UL);
    EXPECT_TRUE(context_->asyncLoadTasks_.empty());
}

/**
 * @tc.name: VsyncFlushCleansExpiredWeakEntry005
 * @tc.desc: weak-reference cleanup: an entry whose node died is dropped by the
 *           checkpoint without transferring a task.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, VsyncFlushCleansExpiredWeakEntry005, TestSize.Level1)
{
    AsyncLoadScheduler::IdleEntry deadEntry;
    deadEntry.node = WeakPtr<UINode>(); // expired
    deadEntry.enableTimestamp = GetSysTimestamp();
    deadEntry.resolvedTimeoutMs = 500;
    scheduler_->idleEntries_.push_back(deadEntry);

    scheduler_->OnVsyncFlush(GetSysTimestamp());
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
    EXPECT_TRUE(context_->asyncLoadTasks_.empty());
}

/**
 * @tc.name: VsyncFlushCleansCompletedEntry006
 * @tc.desc: an entry whose node finished out-of-band (completed without the
 *           scheduler's involvement) is dropped: DONE nodes never re-force.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, VsyncFlushCleansCompletedEntry006, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    node->RunAsyncLoadOnIdle(FAR_FUTURE_DEADLINE); // completed outside the scheduler
    ASSERT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL); // completion drops it lazily

    scheduler_->OnVsyncFlush(GetSysTimestamp());
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
    EXPECT_TRUE(context_->asyncLoadTasks_.empty());
}

/**
 * @tc.name: VsyncFlushFrozenSuspendsCountdown007
 * @tc.desc: freeze semantics: while the node is frozen every skipped frame
 *           refreshes the entry timestamp (countdown suspended), so the full
 *           timeout re-runs from the activation point — the entry expires
 *           only long after unfreezing.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, VsyncFlushFrozenSuspendsCountdown007, TestSize.Level1)
{
    constexpr int64_t timeoutMs = 100;
    auto node = MakePendingNode(static_cast<int32_t>(timeoutMs));
    node->SetJSViewActive(false);

    // Long past the original deadline while frozen: the timestamp refresh
    // suspends the countdown instead of expiring the entry.
    auto frozenCheckpoint = GetSysTimestamp() + 10 * timeoutMs * ONE_MS_IN_NS;
    scheduler_->OnVsyncFlush(frozenCheckpoint);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);
    EXPECT_EQ(scheduler_->idleEntries_.front().enableTimestamp, frozenCheckpoint);
    EXPECT_TRUE(context_->asyncLoadTasks_.empty());

    node->SetJSViewActive(true);
    auto reactivatedAt = scheduler_->idleEntries_.front().enableTimestamp;
    // Not yet expired from the activation point...
    scheduler_->OnVsyncFlush(reactivatedAt + timeoutMs * ONE_MS_IN_NS - 1);
    EXPECT_EQ(scheduler_->idleEntries_.size(), 1UL);
    // ...and expired a full timeout after it.
    scheduler_->OnVsyncFlush(reactivatedAt + timeoutMs * ONE_MS_IN_NS);
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
    EXPECT_EQ(context_->asyncLoadTasks_.size(), 1UL);
}

/**
 * @tc.name: VsyncFlushTransfersMultipleExpired008
 * @tc.desc: several expired entries transfer in one checkpoint, one task each
 *           (batch transfer on the timeout backstop).
 */
HWTEST_F(AsyncLoadSchedulerTestNg, VsyncFlushTransfersMultipleExpired008, TestSize.Level1)
{
    auto node1 = MakePendingNode(0);
    auto node2 = MakePendingNode(0);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 2UL);

    scheduler_->OnVsyncFlush(GetSysTimestamp());
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
    EXPECT_EQ(context_->asyncLoadTasks_.size(), 2UL);

    context_->FlushAsyncLoadTask();
    EXPECT_EQ(node1->asyncLoadState_, AsyncLoadState::DONE);
    EXPECT_EQ(node2->asyncLoadState_, AsyncLoadState::DONE);
}

/**
 * @tc.name: IdleFlushEmptySetNoFrame001
 * @tc.desc: with nothing registered the idle consumer is a silent no-op: no
 *           frame request and no queued task, with or without idle budget.
 *           A control makes the silence observable: the identical calls do
 *           request a frame once the set holds runnable work.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, IdleFlushEmptySetNoFrame001, TestSize.Level1)
{
    ASSERT_TRUE(scheduler_->idleEntries_.empty()); // nothing registered
    requestFrameCount_ = 0;

    scheduler_->FlushIdleBuild(FAR_FUTURE_DEADLINE); // full idle budget
    scheduler_->FlushIdleBuild(0); // no idle budget
    EXPECT_EQ(requestFrameCount_, 0); // empty set: no frame requested either way
    EXPECT_TRUE(context_->asyncLoadTasks_.empty());

    // Control — the same out-of-budget call on a set with runnable work.
    auto node = MakePendingNode(500);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);
    scheduler_->FlushIdleBuild(0);
    EXPECT_EQ(requestFrameCount_, 1); // runnable work does request the retry frame
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING); // nothing is built out of budget
}

/**
 * @tc.name: IdleFlushNoBudgetRequestsFrame002
 * @tc.desc: with the frame budget already exhausted, runnable pending work
 *           requests exactly one frame (retry on the next idle) and the entry
 *           is left untouched.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, IdleFlushNoBudgetRequestsFrame002, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    requestFrameCount_ = 0;

    scheduler_->FlushIdleBuild(0); // deadline already in the past
    EXPECT_EQ(requestFrameCount_, 1);
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING); // nothing built
    EXPECT_EQ(scheduler_->idleEntries_.size(), 1UL);
}

/**
 * @tc.name: IdleFlushNoBudgetFrozenQuiet003
 * @tc.desc: out of budget, a frozen-only set stays quiet: no frame is
 *           requested for invisible content and the entry is kept untouched.
 *           A control isolates the cause: the identical call on the same
 *           entry requests a frame as soon as the node is reactivated.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, IdleFlushNoBudgetFrozenQuiet003, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    node->SetJSViewActive(false);
    ASSERT_FALSE(node->GetJsActive());
    requestFrameCount_ = 0;

    scheduler_->FlushIdleBuild(0); // no idle budget this frame
    EXPECT_EQ(requestFrameCount_, 0); // frozen: no frame for invisible content
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);
    EXPECT_EQ(scheduler_->idleEntries_.front().node.Upgrade(), node); // entry retained
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING); // nothing built

    // Control — only the active flag differs between the two calls.
    node->SetJSViewActive(true);
    ASSERT_TRUE(node->GetJsActive());
    requestFrameCount_ = 0;
    scheduler_->FlushIdleBuild(0);
    EXPECT_EQ(requestFrameCount_, 1); // active: the retry frame is requested
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING); // still out of budget
}

/**
 * @tc.name: IdleFlushBuildsAndDrains004
 * @tc.desc: the idle consumer builds within the budget: the node settles DONE
 *           with its content mounted and the completed entry is erased from
 *           the idle set in the same pass.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, IdleFlushBuildsAndDrains004, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    requestFrameCount_ = 0;

    scheduler_->FlushIdleBuild(FAR_FUTURE_DEADLINE);
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    EXPECT_EQ(node->GetChildren().size(), 1UL);
    EXPECT_TRUE(scheduler_->idleEntries_.empty()); // drained
}

/**
 * @tc.name: IdleFlushUnfinishedSliceKept005
 * @tc.desc: idle slicing: a build that reports a timeout stays PENDING with
 *           its render function restored, the entry is kept for the next
 *           slice and the consumer itself keeps frames flowing (exactly one
 *           request: the scheduler is the only requester in this setup).
 */
HWTEST_F(AsyncLoadSchedulerTestNg, IdleFlushUnfinishedSliceKept005, TestSize.Level1)
{
    auto node = CustomNode::CreateCustomNode(MakeNodeId(), "SchedulerSliceView");
    node->SetRenderFunction(MakeNeverFinishingRender());
    AsyncLoadConfig config;
    config.timeoutMs = 500;
    node->SetAsyncLoadConfig(std::make_shared<AsyncLoadConfig>(std::move(config)));
    node->AttachToMainTree(true, AceType::RawPtr(context_));
    node->Build(nullptr);
    ASSERT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING);
    requestFrameCount_ = 0;

    scheduler_->FlushIdleBuild(FAR_FUTURE_DEADLINE);
    EXPECT_TRUE(node->IsAsyncLoadPending()); // still tracked (LOADING)
    EXPECT_NE(node->renderFunction_, nullptr); // restored for resumption
    EXPECT_EQ(scheduler_->idleEntries_.size(), 1UL); // entry kept
    EXPECT_EQ(requestFrameCount_, 1); // the consumer's keep-alive request for the next slice
}

/**
 * @tc.name: IdleFlushSkipsFrozenNode006
 * @tc.desc: frozen components consume no idle budget: in a mixed set only the
 *           active node builds, the frozen one stays PENDING with its entry
 *           retained for the post-activation resume.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, IdleFlushSkipsFrozenNode006, TestSize.Level1)
{
    auto active = MakePendingNode(500);
    auto frozen = MakePendingNode(500);
    frozen->SetJSViewActive(false);

    scheduler_->FlushIdleBuild(FAR_FUTURE_DEADLINE);
    EXPECT_EQ(active->asyncLoadState_, AsyncLoadState::DONE);
    EXPECT_EQ(active->GetChildren().size(), 1UL);
    EXPECT_EQ(frozen->asyncLoadState_, AsyncLoadState::PENDING);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);
    EXPECT_EQ(scheduler_->idleEntries_.front().node.Upgrade(), frozen);
}

/**
 * @tc.name: IdleFlushCleansCompletedEntry007
 * @tc.desc: an entry whose node finished out-of-band is cleaned by the idle
 *           consumer's weak-state pass (DONE nodes drop out of the set).
 */
HWTEST_F(AsyncLoadSchedulerTestNg, IdleFlushCleansCompletedEntry007, TestSize.Level1)
{
    auto node = MakePendingNode(500);
    node->RunAsyncLoadOnIdle(FAR_FUTURE_DEADLINE); // completed outside the scheduler
    ASSERT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);

    scheduler_->FlushIdleBuild(FAR_FUTURE_DEADLINE);
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
}

/**
 * @tc.name: IdleFlushCleansExpiredWeakEntry008
 * @tc.desc: weak-reference cleanup by the idle consumer: an entry whose weak
 *           reference outlived its node is dropped by the next flush without
 *           being built, and the live entry queued behind it still builds
 *           normally in the same pass.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, IdleFlushCleansExpiredWeakEntry008, TestSize.Level1)
{
    // An expired entry: its host died without the detach path removing it.
    AsyncLoadScheduler::IdleEntry deadEntry;
    deadEntry.node = WeakPtr<UINode>();
    deadEntry.enableTimestamp = GetSysTimestamp();
    deadEntry.resolvedTimeoutMs = 500;
    ASSERT_EQ(deadEntry.node.Upgrade(), nullptr); // really expired
    scheduler_->idleEntries_.push_front(deadEntry);

    auto node = MakePendingNode(500);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 2UL); // the live entry sits behind the dead one

    scheduler_->FlushIdleBuild(FAR_FUTURE_DEADLINE);
    EXPECT_TRUE(scheduler_->idleEntries_.empty()); // expired entry dropped, live entry drained
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::DONE); // the live build was not disturbed
    EXPECT_EQ(node->GetChildren().size(), 1UL);
}

/**
 * @tc.name: IdleFlushBudgetExhaustedSlices009
 * @tc.desc: budget exhaustion mid-pass: when the deadline fires between two
 *           builds, the first entry completes, the second stays PENDING with
 *           its entry kept, and the loop requests a frame to resume.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, IdleFlushBudgetExhaustedSlices009, TestSize.Level1)
{
    auto first = CustomNode::CreateCustomNode(MakeNodeId(), "SchedulerSlowView");
    RenderFunction slowRender = [](int64_t deadline, bool& isTimeout) -> RefPtr<UINode> {
        std::this_thread::sleep_for(std::chrono::milliseconds(2)); // exceeds the 1 ms budget
        return FrameNode::CreateFrameNode("scheduler_content", MakeNodeId(), AceType::MakeRefPtr<Pattern>());
    };
    first->SetRenderFunction(slowRender);
    AsyncLoadConfig slowConfig;
    slowConfig.timeoutMs = 500;
    first->SetAsyncLoadConfig(std::make_shared<AsyncLoadConfig>(std::move(slowConfig)));
    first->AttachToMainTree(true, AceType::RawPtr(context_));
    first->Build(nullptr);

    auto second = MakePendingNode(500);
    ASSERT_EQ(scheduler_->idleEntries_.size(), 2UL);
    requestFrameCount_ = 0;

    auto deadline = GetSysTimestamp() + ONE_MS_IN_NS; // 1 ms of idle budget
    scheduler_->FlushIdleBuild(deadline);
    EXPECT_EQ(first->asyncLoadState_, AsyncLoadState::DONE); // built inside the budget
    EXPECT_EQ(second->asyncLoadState_, AsyncLoadState::PENDING); // sliced off
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);
    EXPECT_EQ(scheduler_->idleEntries_.front().node.Upgrade(), second);
    EXPECT_GE(requestFrameCount_, 1); // unfinished work keeps frames flowing
}

/**
 * @tc.name: IdleFlushBuildsMeasureHost010
 * @tc.desc: the idle consumer dispatches to the measure host kind too: the
 *           entry builds through the host's render function and drains.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, IdleFlushBuildsMeasureHost010, TestSize.Level1)
{
    auto node = MakePendingMeasureNode(500);
    ASSERT_EQ(node->asyncLoadState_, AsyncLoadState::PENDING);

    scheduler_->FlushIdleBuild(FAR_FUTURE_DEADLINE);
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
}

/**
 * @tc.name: ContextFlushDrivesTimeoutBackstop001
 * @tc.desc: production wiring end-to-end: a zero-timeout component registered
 *           by Build() is transferred by the per-frame checkpoint inside
 *           PipelineContext::FlushAsyncLoadTask and the transferred task
 *           settles the content — no scheduler state leaks between steps.
 */
HWTEST_F(AsyncLoadSchedulerTestNg, ContextFlushDrivesTimeoutBackstop001, TestSize.Level1)
{
    auto node = MakePendingNode(0); // pre-expired
    ASSERT_EQ(scheduler_->idleEntries_.size(), 1UL);

    context_->FlushAsyncLoadTask();
    EXPECT_TRUE(scheduler_->idleEntries_.empty());
    EXPECT_TRUE(context_->asyncLoadTasks_.empty()); // drained by the same flush
    EXPECT_EQ(node->asyncLoadState_, AsyncLoadState::DONE);
    EXPECT_EQ(node->GetChildren().size(), 1UL);
}
} // namespace OHOS::Ace::NG
