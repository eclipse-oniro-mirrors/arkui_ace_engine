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

#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_manager.h"

#include <algorithm>
#include <cinttypes>
#include <utility>

#include "base/log/ace_trace.h"
#include "base/log/log_wrapper.h"
#include "base/thread/background_task_executor.h"
#include "base/utils/time_util.h"
#include "core/common/multi_thread_build_manager.h"
#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_node_clone.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/pipeline/base/element_register.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {
namespace {
// Reserved slice of each frame for framework work (layout/render sync) after item creation.
constexpr int64_t FRAMEWORK_SAFETY_MARGIN_NS = 1000000; // 1ms
// Fallback frame period when the window cannot provide one (host tests, early frames).
constexpr int64_t DEFAULT_VSYNC_PERIOD_NS = 16666667; // ~60Hz

int64_t EffectiveVsyncPeriod(int64_t vsyncPeriodNs)
{
    return vsyncPeriodNs > 0 ? vsyncPeriodNs : DEFAULT_VSYNC_PERIOD_NS;
}
} // namespace

ScrollPlaceholderManager::ScrollPlaceholderManager(int32_t instanceId) : instanceId_(instanceId) {}

void ScrollPlaceholderManager::SetPipelineContext(const WeakPtr<PipelineContext>& pipeline)
{
    pipeline_ = pipeline;
}

void ScrollPlaceholderManager::NotifyVsync(int64_t vsyncTimestampNs, int64_t vsyncPeriodNs)
{
    if (destroyed_.load(std::memory_order_relaxed)) {
        return;
    }
    CloseObservationFrame(vsyncTimestampNs);
    lastVsyncTimestampNs_ = vsyncTimestampNs;
    vsyncPeriodNs_ = vsyncPeriodNs;
    frameAnchored_ = true;
}

uint64_t ScrollPlaceholderManager::RegisterTemplate(
    const std::string& templateId, ScrollPlaceholderBuilder&& builder)
{
    if (destroyed_.load(std::memory_order_relaxed)) {
        return 0;
    }
    if (templateId.empty() || !builder) {
        registerRejected_.fetch_add(1, std::memory_order_relaxed);
        TAG_LOGW(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder register rejected: invalid templateId or empty builder, instanceId=%{public}d",
            instanceId_);
        return 0;
    }
    uint64_t generation = registry_.Register(templateId, std::move(builder));
    if (generation == 0) {
        return 0;
    }
    // Registration builds the resident copy source synchronously on the UI thread (the
    // framework generates the read-only template subtree in its container at registration
    // time). The builder is a JS function bound to the JS VM and never leaves this thread;
    // background tasks only traverse and copy the already built source.
    auto snapshot = registry_.LookupForCreate(templateId);
    if (snapshot.has_value() && snapshot->builder) {
        ResetPendingCloneSlots(templateId);
        registry_.SetTemplateSourceInstance(templateId, snapshot->builder());
        ScheduleBackgroundReplenish(templateId);
    }
    return generation;
}

void ScrollPlaceholderManager::SetProductReleaseNotifier(ScrollPlaceholderProductReleaseNotifier notifier)
{
    registry_.SetProductReleaseNotifier(std::move(notifier));
}

bool ScrollPlaceholderManager::UnregisterTemplate(const std::string& templateId)
{
    if (destroyed_.load(std::memory_order_relaxed)) {
        return false;
    }
    bool removed = registry_.Unregister(templateId);
    if (removed) {
        // Pending tasks of this template are stale by generation; drop them eagerly.
        PurgeTemplateRealBuilds(templateId, ScrollPlaceholderCancelReason::UNREGISTER);
        ResetPendingCloneSlots(templateId);
    }
    return removed;
}

bool ScrollPlaceholderManager::IsTemplateRegistered(const std::string& templateId) const
{
    return registry_.IsRegistered(templateId);
}

bool ScrollPlaceholderManager::ProbeTemplateClone(const std::string& templateId, std::string& subtreePath)
{
    subtreePath.clear();
    if (destroyed_.load(std::memory_order_relaxed)) {
        return false;
    }
    auto source = registry_.GetTemplateSourceInstance(templateId);
    if (!source) {
        subtreePath = "<no source instance>";
        return false;
    }
    // Validation is the clone itself: the real production copy path runs here on the
    // UI thread, so probe success and later background-clone success share behavior.
    // A walk over the copy fn accumulates the failing node's tag path so the
    // rejection diagnostic pinpoints the offending subtree location.
    std::function<bool(const RefPtr<UINode>&, std::string&)> probeNode =
        [&probeNode](const RefPtr<UINode>& node, std::string& path) -> bool {
        auto frame = AceType::DynamicCast<FrameNode>(node);
        if (!frame) {
            path = node->GetTag();
            return false;
        }
        const auto& pattern = frame->GetPattern();
        if (!pattern || !pattern->CloneForPlaceholder()) {
            path = node->GetTag();
            return false;
        }
        for (const auto& child : node->GetChildren()) {
            std::string childPath;
            if (!probeNode(child, childPath)) {
                path = node->GetTag() + " > " + childPath;
                return false;
            }
        }
        return true;
    };
    if (!probeNode(source, subtreePath)) {
        registerRejected_.fetch_add(1, std::memory_order_relaxed);
        TAG_LOGW(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder register probe rejected: unsupported component at %{public}s, "
            "templateId=%{public}s, instanceId=%{public}d",
            subtreePath.c_str(), templateId.c_str(), instanceId_);
        return false;
    }
    // Successful probe: the clone itself joins the instance pool (probing and
    // production share the copy path, so the product is a valid spare).
    auto copy = CloneScrollPlaceholderSubtreeTopDown(
        source, [this](const RefPtr<UINode>& node) { return CreatePlaceholderNodeCopy(node); });
    if (!copy) {
        subtreePath = source->GetTag();
        registerRejected_.fetch_add(1, std::memory_order_relaxed);
        return false;
    }
    registry_.CacheTemplateInstance(templateId, copy);
    ScheduleBackgroundReplenish(templateId);
    // One-shot source shape log: an empty or unexpectedly tiny source subtree here
    // means the template itself produced no visual content, which no shell-side log
    // can distinguish later.
    int32_t nodeCount = 0;
    int32_t depth = 0;
    CountScrollPlaceholderSubtree(source, nodeCount, depth);
    TAG_LOGI(AceLogTag::ACE_SCROLL,
        "ScrollPlaceholder template source admitted: templateId=%{public}s, rootTag=%{public}s, "
        "nodeCount=%{public}d, depth=%{public}d, instanceId=%{public}d",
        templateId.c_str(), source->GetTag().c_str(), nodeCount, depth, instanceId_);
    return true;
}

std::optional<ScrollPlaceholderTemplateSnapshot> ScrollPlaceholderManager::LookupTemplateForCreate(
    const std::string& templateId)
{
    return registry_.LookupForCreate(templateId);
}

void ScrollPlaceholderManager::SetTemplateSourceInstance(
    const std::string& templateId, const RefPtr<UINode>& instance)
{
    registry_.SetTemplateSourceInstance(templateId, instance);
}

RefPtr<UINode> ScrollPlaceholderManager::GetTemplateSourceInstance(const std::string& templateId) const
{
    return registry_.GetTemplateSourceInstance(templateId);
}

void ScrollPlaceholderManager::CacheTemplateInstance(
    const std::string& templateId, const RefPtr<UINode>& instance)
{
    registry_.CacheTemplateInstance(templateId, instance);
}

RefPtr<UINode> ScrollPlaceholderManager::AcquireTemplateInstance(const std::string& templateId)
{
    if (destroyed_.load(std::memory_order_relaxed) || templateId.empty()) {
        return nullptr;
    }
    // The instance pool stays maintained (registration seeds it, retirement returns
    // content to it) but an acquire always executes the template builder
    // synchronously on the UI thread: the restricted clone protocol copies layout
    // properties only, so a pooled clone renders without paint properties such as
    // the background color, while a builder product is full fidelity. Serve acquires
    // from the pool again once the clone protocol covers paint properties.
    auto snapshot = registry_.LookupForCreate(templateId);
    if (!snapshot.has_value() || !snapshot->builder) {
        TAG_LOGW(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder acquire missed: template not in registry, templateId=%{public}s, "
            "instanceId=%{public}d", templateId.c_str(), instanceId_);
        return nullptr;
    }
    int64_t buildStartNs = GetSysTimestamp();
    auto instance = snapshot->builder();
    int64_t buildCostUs = (GetSysTimestamp() - buildStartNs) / 1000;
    if (!instance) {
        TAG_LOGW(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder acquire failed: builder produced no product, "
            "templateId=%{public}s, instanceId=%{public}d (see the builder-exception log)",
            templateId.c_str(), instanceId_);
        return nullptr;
    }
    TAG_LOGD(AceLogTag::ACE_SCROLL,
        "ScrollPlaceholder instance built synchronously: templateId=%{public}s, costUs=%{public}" PRId64
        ", instanceId=%{public}d", templateId.c_str(), buildCostUs, instanceId_);
    return instance;
}

size_t ScrollPlaceholderManager::GetCachedInstanceCount(const std::string& templateId) const
{
    return registry_.GetCachedInstanceCount(templateId);
}

size_t ScrollPlaceholderManager::GetHotTemplateCount() const
{
    return registry_.GetHotTemplateCount();
}

size_t ScrollPlaceholderManager::GetPendingCloneCount(const std::string& templateId) const
{
    std::lock_guard<std::mutex> guard(cloneMutex_);
    return SumPendingClonesLocked(templateId);
}

void ScrollPlaceholderManager::ScheduleBackgroundReplenish(const std::string& templateId)
{
    if (destroyed_.load(std::memory_order_relaxed) || templateId.empty()) {
        return;
    }
    auto snapshot = registry_.LookupForCreate(templateId);
    if (!snapshot.has_value() || !snapshot->builder) {
        return;
    }
    // UI thread only: an entry that lost its source (re-register or LRU demotion) gets it
    // rebuilt from the template builder right here, so a resident source always exists for
    // the background traversal clones.
    if (!registry_.GetTemplateSourceInstance(templateId)) {
        registry_.SetTemplateSourceInstance(templateId, snapshot->builder());
    }
    size_t toSubmit = 0;
    {
        std::lock_guard<std::mutex> guard(cloneMutex_);
        size_t held = registry_.GetCachedInstanceCount(templateId) + SumPendingClonesLocked(templateId);
        size_t spareTarget = SCROLL_PLACEHOLDER_INSTANCE_CACHE_CAPACITY - 1;
        if (held < spareTarget) {
            toSubmit = spareTarget - held;
            pendingCloneCount_[templateId][snapshot->generation] += static_cast<uint32_t>(toSubmit);
        }
    }
    // The RefPtr keeps the manager alive until every submitted task finishes; the task never
    // touches the JS VM — it only reads the immutable source subtree and the mutex-guarded
    // registry state.
    auto self = AceType::Claim(this);
    for (size_t i = 0; i < toSubmit; i++) {
        if (!SubmitBackgroundCloneTask([self, templateId, generation = snapshot->generation]() {
                self->RunBackgroundClone(templateId, generation);
            })) {
            // Executor rejected the task: release the slot booked for it, otherwise the pool
            // would consider it in flight forever.
            ReleasePendingCloneSlot(templateId, snapshot->generation);
        }
    }
}

void ScrollPlaceholderManager::RunBackgroundClone(const std::string& templateId, uint64_t generation)
{
    // Runs off the UI thread through the BackgroundTaskExecutor and never invokes the
    // template builder (JS VM bound). The resident, immutable source instance is traversed
    // top-down; each visited node is re-created through the node creation interface as a
    // same-type node with the source properties copied over. The traversal runs inside a
    // thread-safe node scope, so the created nodes register into the mutex-guarded
    // multi-thread registry instead of racing the global element register. Every exit path
    // releases the pending slot; the skip reason is logged because a silently never
    // refilling pool turns every acquire into a synchronous UI-thread rebuild.
    const char* skipReason = nullptr;
    do {
        if (destroyed_.load(std::memory_order_relaxed)) {
            skipReason = "manager destroyed";
            break;
        }
        auto source = registry_.GetTemplateSourceInstance(templateId);
        if (!source) {
            skipReason = "no resident source";
            break;
        }
        bool previousScope = MultiThreadBuildManager::IsThreadSafeNodeScope();
        MultiThreadBuildManager::SetIsThreadSafeNodeScope(true);
        auto instance = CloneScrollPlaceholderSubtreeTopDown(
            source, [this](const RefPtr<UINode>& node) { return CreatePlaceholderNodeCopy(node); });
        MultiThreadBuildManager::SetIsThreadSafeNodeScope(previousScope);
        if (!instance) {
            skipReason = "clone produced no instance";
            break;
        }
        if (registry_.GetCurrentGeneration(templateId) != generation) {
            // Template re-registered or unregistered while the clone was in flight: the
            // stale result is dropped and never cached.
            skipReason = "stale generation";
            break;
        }
        // Background-thread product: no detached-root owner, so a rejection must not
        // invoke the (UI-thread-only) release notifier.
        registry_.CacheTemplateInstance(templateId, instance, /*notifyOnReject=*/false);
    } while (false);
    if (skipReason != nullptr) {
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "ScrollPlaceholder background clone skipped: reason=%{public}s, templateId=%{public}s, "
            "instanceId=%{public}d", skipReason, templateId.c_str(), instanceId_);
    }
    ReleasePendingCloneSlot(templateId, generation);
}

void ScrollPlaceholderManager::ReleasePendingCloneSlot(
    const std::string& templateId, uint64_t templateGeneration)
{
    std::lock_guard<std::mutex> guard(cloneMutex_);
    auto it = pendingCloneCount_.find(templateId);
    if (it == pendingCloneCount_.end()) {
        return;
    }
    auto generationIt = it->second.find(templateGeneration);
    if (generationIt == it->second.end()) {
        return;
    }
    generationIt->second = generationIt->second > 0 ? generationIt->second - 1 : 0;
    if (generationIt->second == 0) {
        it->second.erase(generationIt);
        if (it->second.empty()) {
            pendingCloneCount_.erase(it);
        }
    }
}

size_t ScrollPlaceholderManager::SumPendingClonesLocked(const std::string& templateId) const
{
    auto it = pendingCloneCount_.find(templateId);
    if (it == pendingCloneCount_.end()) {
        return 0;
    }
    size_t total = 0;
    for (const auto& entry : it->second) {
        total += entry.second;
    }
    return total;
}

void ScrollPlaceholderManager::ResetPendingCloneSlots(const std::string& templateId)
{
    std::lock_guard<std::mutex> guard(cloneMutex_);
    pendingCloneCount_.erase(templateId);
}

bool ScrollPlaceholderManager::SubmitBackgroundCloneTask(std::function<void()> task)
{
    return BackgroundTaskExecutor::GetInstance().PostTask(std::move(task), BgTaskPriority::LOW);
}

RefPtr<UINode> ScrollPlaceholderManager::CreatePlaceholderNodeCopy(const RefPtr<UINode>& node)
{
    // Same-type creation through the frame node creation interface, then property copy from
    // the source node. The caller runs this inside a thread-safe node scope, so the created
    // node registers into the mutex-guarded multi-thread registry instead of racing the
    // global element register; no JS VM is involved.
    // Restricted copy protocol (step2): the pattern participates through
    // Pattern::CloneForPlaceholder — the base returns nullptr (component not on the
    // restricted whitelist), which fails the whole subtree copy; whitelisted
    // render-only components return a fresh pattern that restores their
    // self-measure/layout algorithms without any callbacks or cross-thread state.
    // The layout property (text content / image src / border width) is copied
    // wholesale — a placeholder is a snapshot of the template — and the
    // layout-relevant render geometry (zIndex, stacking order) is carried over.
    auto source = AceType::DynamicCast<FrameNode>(node);
    CHECK_NULL_RETURN(source, nullptr);
    const auto& sourcePattern = source->GetPattern();
    CHECK_NULL_RETURN(sourcePattern, nullptr);
    auto clonedPattern = sourcePattern->CloneForPlaceholder();
    CHECK_NULL_RETURN(clonedPattern, nullptr);
    auto copy = FrameNode::CreateFrameNode(
        source->GetTag(), ElementRegister::GetInstance()->MakeUniqueId(), std::move(clonedPattern));
    CHECK_NULL_RETURN(copy, nullptr);
    const auto& layoutProperty = source->GetLayoutProperty();
    if (layoutProperty) {
        copy->SetLayoutProperty(layoutProperty->Clone());
    }
    const auto& sourceRenderContext = source->GetRenderContext();
    auto copyRenderContext = copy->GetRenderContext();
    if (sourceRenderContext && copyRenderContext && sourceRenderContext->HasZIndex()) {
        copyRenderContext->UpdateZIndex(sourceRenderContext->GetZIndex().value_or(0));
    }
    return copy;
}

ScrollPlaceholderPredictResult ScrollPlaceholderManager::Predict(
    const ScrollPlaceholderPredictParams& params, int64_t frameDeadlineNs) const
{
    ScrollPlaceholderPredictResult result = PredictCore(params, frameDeadlineNs);
    if (result.decision == ScrollPlaceholderDecision::BUILD_REAL_NOW) {
        predictBuildRealNow_.fetch_add(1, std::memory_order_relaxed);
    } else {
        predictUsePlaceholder_.fetch_add(1, std::memory_order_relaxed);
    }
    return result;
}

ScrollPlaceholderPredictResult ScrollPlaceholderManager::PredictCore(
    const ScrollPlaceholderPredictParams& params, int64_t frameDeadlineNs) const
{
    ScrollPlaceholderPredictResult result;
    result.estimateNs = EstimateRealBuildDuration(params);
    int64_t deadline = frameDeadlineNs > 0 ? frameDeadlineNs : GetVsyncDerivedFrameDeadlineNs();
    if (deadline <= 0 || destroyed_.load(std::memory_order_relaxed)) {
        // No frame anchor yet (feature engaged before the first vsync) or manager destroyed:
        // keep the legacy synchronous build path instead of forcing placeholders.
        result.decision = ScrollPlaceholderDecision::BUILD_REAL_NOW;
        return result;
    }
    result.budgetAvailable = true;
    result.remainingBudgetNs = GetRemainingFrameBudgetNs(deadline);
    if (result.estimateNs <= result.remainingBudgetNs) {
        result.decision = ScrollPlaceholderDecision::BUILD_REAL_NOW;
    } else {
        result.decision = ScrollPlaceholderDecision::USE_PLACEHOLDER;
    }
    return result;
}

int64_t ScrollPlaceholderManager::EstimateRealBuildDuration(const ScrollPlaceholderPredictParams& params) const
{
    return costModel_.EstimateRealBuildDuration(params.componentType, params.templateId);
}

int64_t ScrollPlaceholderManager::GetRemainingFrameBudgetNs(int64_t frameDeadlineNs) const
{
    int64_t remaining = frameDeadlineNs - GetSysTimestamp() - FRAMEWORK_SAFETY_MARGIN_NS;
    return remaining > 0 ? remaining : 0;
}

int64_t ScrollPlaceholderManager::GetVsyncDerivedFrameDeadlineNs() const
{
    if (!frameAnchored_ || lastVsyncTimestampNs_ <= 0) {
        return 0;
    }
    return lastVsyncTimestampNs_ + EffectiveVsyncPeriod(vsyncPeriodNs_);
}

void ScrollPlaceholderManager::RecordRealBuildDuration(
    const ScrollPlaceholderPredictParams& params, int64_t durationNs)
{
    costModel_.RecordRealBuildDuration(params.componentType, params.templateId, durationNs);
}

void ScrollPlaceholderManager::EnqueueRealBuild(const ScrollPlaceholderPredictParams& params,
    uint64_t templateGeneration, RealBuildTaskFunc&& task, ScrollPlaceholderRealBuildPriority priority)
{
    if (destroyed_.load(std::memory_order_relaxed) || !task) {
        return;
    }
    for (const auto& pending : pendingRealBuilds_) {
        if (pending.params.hostNodeId == params.hostNodeId && pending.params.index == params.index) {
            // Same item identity is already scheduled; keep the first task.
            return;
        }
    }
    RealBuildTask pendingTask;
    pendingTask.params = params;
    pendingTask.templateGeneration = templateGeneration;
    // Degraded-shell path: the id was never registered when this task was queued
    // (snapshot lookup failed, generation 0). Generations start at 1, so a late
    // RegisterTemplate would otherwise make the flush-time stale check drop this
    // task and leave the already-mounted shell permanently blank.
    pendingTask.unregisteredAtEnqueue = !pendingTask.params.templateId.empty() &&
                                        templateGeneration == 0 &&
                                        !registry_.IsRegistered(pendingTask.params.templateId);
    pendingTask.sequence = nextTaskSequence_++;
    pendingTask.priority = priority;
    pendingTask.task = std::move(task);
    pendingRealBuilds_.emplace_back(std::move(pendingTask));
    // Guarantee a consuming frame exists: the current frame may have already spent
    // its OnIdle slot, in which case nothing would flush the queue until the next
    // unrelated frame arrives.
    RequestFrameIfAlive();
}

void ScrollPlaceholderManager::FlushRealBuild(int64_t deadlineNs)
{
    if (destroyed_.load(std::memory_order_relaxed) || pendingRealBuilds_.empty()) {
        return;
    }
    flushRounds_.fetch_add(1, std::memory_order_relaxed);
    ACE_SCOPED_TRACE("ScrollPH.FlushRealBuild");
    // Visible items first, FIFO inside the same priority band.
    std::stable_sort(pendingRealBuilds_.begin(), pendingRealBuilds_.end(),
        [](const RealBuildTask& lhs, const RealBuildTask& rhs) { return lhs.priority < rhs.priority; });
    // Re-band against the CURRENT viewport before draining: adapters enqueue with a
    // static priority constant, so the sort above carries no visibility signal — a
    // storm backlog would drain in enqueue order, committing items the viewport has
    // long left behind while the on-screen shells wait behind them. Stable sort keeps
    // the priority/FIFO order inside each band.
    std::stable_sort(pendingRealBuilds_.begin(), pendingRealBuilds_.end(),
        [this](const RealBuildTask& lhs, const RealBuildTask& rhs) {
            return InHostVisibleRange(lhs.params.hostNodeId, lhs.params.index) &&
                   !InHostVisibleRange(rhs.params.hostNodeId, rhs.params.index);
        });
    std::deque<RealBuildTask> requeued;
    bool budgetExhausted = false;
    size_t forcedCommits = 0;
    while (!pendingRealBuilds_.empty()) {
        RealBuildTask pendingTask = std::move(pendingRealBuilds_.front());
        pendingRealBuilds_.pop_front();
        // Starvation escape: a task that already survived three flush rounds runs
        // now, budget aside — the estimate only calibrates after a successful
        // commit, so without this an over-budget loop can spin forever.
        bool forced = ++pendingTask.requeueCount >= 3;
        int64_t remaining = deadlineNs - GetSysTimestamp() - FRAMEWORK_SAFETY_MARGIN_NS;
        if (!forced && remaining <= 0) {
            TAG_LOGD(AceLogTag::ACE_SCROLL,
                "ScrollPH flush: no budget, remaining=%{public}lldns, requeue task idx=%{public}d",
                static_cast<long long>(remaining), pendingTask.params.index);
            requeued.push_back(std::move(pendingTask));
            budgetExhausted = true;
            break;
        }
        if (!pendingTask.params.templateId.empty() && !pendingTask.unregisteredAtEnqueue &&
            registry_.GetCurrentGeneration(pendingTask.params.templateId) != pendingTask.templateGeneration) {
            TAG_LOGD(AceLogTag::ACE_SCROLL,
                "ScrollPH flush: drop stale generation idx=%{public}d, templateId='%{public}s'",
                pendingTask.params.index, pendingTask.params.templateId.c_str());
            realBuildDropped_.fetch_add(1, std::memory_order_relaxed);
            continue;
        }
        int64_t estimate = costModel_.EstimateRealBuildDuration(
            pendingTask.params.componentType, pendingTask.params.templateId);
        if (!forced && estimate > remaining) {
            TAG_LOGD(AceLogTag::ACE_SCROLL,
                "ScrollPH flush: estimate %{public}lldns > remaining %{public}lldns, requeue idx=%{public}d",
                static_cast<long long>(estimate), static_cast<long long>(remaining),
                pendingTask.params.index);
            requeued.push_back(std::move(pendingTask));
            budgetExhausted = true;
            break;
        }
        if (forced) {
            if (forcedCommits >= MAX_FORCED_COMMITS_PER_FLUSH) {
                // Bound the synchronous drain: once a storm backlog ages past the escape
                // threshold wholesale, the forced path would otherwise run to queue
                // exhaustion in this single invocation — minutes of UI-thread pinning
                // with no frame in between. Carve the remainder back into the next
                // frame; progress stays guaranteed (bounded per frame).
                TAG_LOGI(AceLogTag::ACE_SCROLL,
                    "ScrollPH flush: forced-commit cap (%{public}zu) reached, defer rest to next frame",
                    MAX_FORCED_COMMITS_PER_FLUSH);
                requeued.push_back(std::move(pendingTask));
                budgetExhausted = true;
                break;
            }
            ++forcedCommits;
            TAG_LOGI(AceLogTag::ACE_SCROLL,
                "ScrollPH flush: forced commit after requeues, idx=%{public}d",
                pendingTask.params.index);
        }
        int64_t start = GetSysTimestamp();
        bool committed = pendingTask.task();
        int64_t duration = GetSysTimestamp() - start;
        costModel_.RecordRealBuildDuration(pendingTask.params.componentType, pendingTask.params.templateId, duration);
        if (committed) {
            realBuildExecuted_.fetch_add(1, std::memory_order_relaxed);
            TAG_LOGD(AceLogTag::ACE_SCROLL, "ScrollPH flush: committed idx=%{public}d, cost=%{public}lldns",
                pendingTask.params.index, static_cast<long long>(duration));
        } else {
            realBuildDropped_.fetch_add(1, std::memory_order_relaxed);
            TAG_LOGD(AceLogTag::ACE_SCROLL,
                "ScrollPH flush: commit returned false, drop idx=%{public}d", pendingTask.params.index);
        }
    }
    if (budgetExhausted) {
        while (!pendingRealBuilds_.empty()) {
            requeued.push_back(std::move(pendingRealBuilds_.front()));
            pendingRealBuilds_.pop_front();
        }
        realBuildRequeued_.fetch_add(requeued.size(), std::memory_order_relaxed);
        RequestFrameIfAlive();
    }
    pendingRealBuilds_ = std::move(requeued);
    // Post-flush drain: hosts use this to retire stale placeholder shells at
    // frame cadence; runs after the iteration above, so cancel/retire paths
    // touching the (already swapped) task queue are safe.
    for (auto& [hostNodeId, callback] : postFlushCallbacks_) {
        if (callback) {
            callback();
        }
    }
}

bool ScrollPlaceholderManager::HasPendingRealBuild() const
{
    return !pendingRealBuilds_.empty();
}

size_t ScrollPlaceholderManager::GetPendingRealBuildCount() const
{
    return pendingRealBuilds_.size();
}

void ScrollPlaceholderManager::CancelHostRealBuilds(int32_t hostNodeId, ScrollPlaceholderCancelReason reason)
{
    auto reasonIndex = static_cast<size_t>(reason);
    size_t cancelled = 0;
    std::deque<RealBuildTask> kept;
    for (auto& pending : pendingRealBuilds_) {
        if (pending.params.hostNodeId == hostNodeId) {
            cancelled++;
        } else {
            kept.push_back(std::move(pending));
        }
    }
    pendingRealBuilds_ = std::move(kept);
    if (cancelled > 0 && reasonIndex < CANCEL_REASON_COUNT) {
        cancelledByReason_[reasonIndex].fetch_add(cancelled, std::memory_order_relaxed);
    }
}

bool ScrollPlaceholderManager::CancelRealBuildTask(int32_t hostNodeId, int32_t index,
    ScrollPlaceholderCancelReason reason)
{
    for (auto iter = pendingRealBuilds_.begin(); iter != pendingRealBuilds_.end(); ++iter) {
        if (iter->params.hostNodeId == hostNodeId && iter->params.index == index) {
            pendingRealBuilds_.erase(iter);
            auto reasonIndex = static_cast<size_t>(reason);
            if (reasonIndex < CANCEL_REASON_COUNT) {
                cancelledByReason_[reasonIndex].fetch_add(1, std::memory_order_relaxed);
            }
            return true;
        }
    }
    return false;
}

void ScrollPlaceholderManager::SetPostFlushCallback(int32_t hostNodeId, std::function<void()> callback)
{
    if (callback) {
        postFlushCallbacks_[hostNodeId] = std::move(callback);
    }
}

void ScrollPlaceholderManager::ClearPostFlushCallback(int32_t hostNodeId)
{
    postFlushCallbacks_.erase(hostNodeId);
}

void ScrollPlaceholderManager::SetHostVisibleRange(int32_t hostNodeId, int32_t start, int32_t end)
{
    hostVisibleRanges_[hostNodeId] = { start, end };
}

bool ScrollPlaceholderManager::InHostVisibleRange(int32_t hostNodeId, int32_t index) const
{
    auto iter = hostVisibleRanges_.find(hostNodeId);
    if (iter == hostVisibleRanges_.end()) {
        // No window reported yet (pre-first-layout or a host that never scrolled):
        // fail open so legacy commit behavior is unchanged.
        return true;
    }
    return index >= iter->second.start && index <= iter->second.end;
}

void ScrollPlaceholderManager::Destroy()
{
    if (destroyed_.exchange(true, std::memory_order_relaxed)) {
        return;
    }
    size_t dropped = pendingRealBuilds_.size();
    pendingRealBuilds_.clear();
    if (!deferrals_.empty()) {
        liveDeferralCount_.fetch_sub(static_cast<int32_t>(deferrals_.size()), std::memory_order_relaxed);
        deferrals_.clear();
    }
    if (dropped > 0) {
        cancelledByReason_[static_cast<size_t>(ScrollPlaceholderCancelReason::PIPELINE_DESTROYED)]
            .fetch_add(dropped, std::memory_order_relaxed);
    }
    registry_.Clear();
    TAG_LOGD(AceLogTag::ACE_SCROLL,
        "ScrollPlaceholderManager destroyed, instanceId=%{public}d, dropped pending tasks=%{public}zu", instanceId_,
        dropped);
}

bool ScrollPlaceholderManager::IsDestroyed() const
{
    return destroyed_.load(std::memory_order_relaxed);
}

bool ScrollPlaceholderManager::TakeDeferralEntry(uint64_t key)
{
    if (deferrals_.erase(key) == 0) {
        return false;
    }
    liveDeferralCount_.fetch_sub(1, std::memory_order_relaxed);
    return true;
}

void ScrollPlaceholderManager::RecordDeferral(int32_t hostNodeId, int32_t index, const RefPtr<FrameNode>& shell)
{
    CHECK_NULL_VOID(shell);
    auto key = DeferralKey(hostNodeId, index);
    auto iter = deferrals_.find(key);
    if (iter != deferrals_.end()) {
        iter->second = WeakPtr<FrameNode>(shell);
        return;
    }
    deferrals_.emplace(key, WeakPtr<FrameNode>(shell));
    liveDeferralCount_.fetch_add(1, std::memory_order_relaxed);
}

void ScrollPlaceholderManager::ClearDeferral(int32_t hostNodeId, int32_t index)
{
    TakeDeferralEntry(DeferralKey(hostNodeId, index));
}

void ScrollPlaceholderManager::RemoveDeferralsByShell(int32_t hostNodeId, const RefPtr<FrameNode>& shell)
{
    // The table is keyed by (hostId, index) but the retirement funnel (RetireShell ->
    // sweep) does not know the index, so entries are matched by shell identity; the
    // host parameter only documents intent — a shell is only ever mounted on its own
    // host. Dead weak references are swept on the way through.
    (void)hostNodeId;
    for (auto iter = deferrals_.begin(); iter != deferrals_.end();) {
        auto recorded = iter->second.Upgrade();
        if (!recorded || recorded == shell) {
            auto key = iter->first;
            ++iter;
            TakeDeferralEntry(key);
            continue;
        }
        ++iter;
    }
}

RefPtr<FrameNode> ScrollPlaceholderManager::QueryDeferredShell(int32_t hostNodeId, int32_t index)
{
    auto key = DeferralKey(hostNodeId, index);
    auto iter = deferrals_.find(key);
    if (iter == deferrals_.end()) {
        return nullptr;
    }
    auto shell = iter->second.Upgrade();
    if (!shell) {
        // The retired shell's cleanup missed this entry: sweep it now so the index
        // resolves through the normal acquisition again.
        TakeDeferralEntry(key);
        return nullptr;
    }
    return shell;
}

bool ScrollPlaceholderManager::HasAnyDeferrals()
{
    return liveDeferralCount_.load(std::memory_order_relaxed) > 0;
}


ScrollPlaceholderPredictResult ScrollPlaceholderManager::NotifyRealBuildStart(
    const ScrollPlaceholderPredictParams& params)
{
    ScrollPlaceholderPredictResult result = PredictCore(params, 0);
    if (destroyed_.load(std::memory_order_relaxed)) {
        return result;
    }
    size_t componentIndex = ComponentIndex(params.componentType);
    auto& stats = frameStats_[componentIndex];
    if (result.budgetAvailable) {
        // Budget information available: record what the prediction would have decided.
        if (result.decision == ScrollPlaceholderDecision::BUILD_REAL_NOW) {
            stats.suggestedReal++;
        } else {
            stats.suggestedPlaceholder++;
        }
        stats.lastRemainingBudgetNs = result.remainingBudgetNs;
    }
    return result;
}

void ScrollPlaceholderManager::NotifyRealBuildEnd(
    const ScrollPlaceholderPredictParams& params, int64_t buildStartNs)
{
    if (destroyed_.load(std::memory_order_relaxed) || buildStartNs <= 0) {
        return;
    }
    int64_t durationNs = GetSysTimestamp() - buildStartNs;
    if (durationNs < 0) {
        durationNs = 0;
    }
    costModel_.RecordRealBuildDuration(params.componentType, params.templateId, durationNs);
    observedRealBuilds_.fetch_add(1, std::memory_order_relaxed);
    size_t componentIndex = ComponentIndex(params.componentType);
    auto& stats = frameStats_[componentIndex];
    stats.observedBuilds++;
    stats.totalBuildNs += durationNs;
    if (durationNs > stats.maxBuildNs) {
        stats.maxBuildNs = durationNs;
    }
    TAG_LOGD(AceLogTag::ACE_SCROLL,
        "ScrollPH item built: component=%{public}d host=%{public}d index=%{public}d cache=%{public}d "
        "costUs=%{public}" PRId64 " estimateUs=%{public}" PRId64,
        static_cast<int32_t>(params.componentType), params.hostNodeId, params.index,
        static_cast<int32_t>(params.cacheBuild), durationNs / 1000,
        EstimateRealBuildDuration(params) / 1000);
}

ScrollPlaceholderManager::FrameObservationStats ScrollPlaceholderManager::GetLastFrameObservation(
    ScrollPlaceholderComponentType componentType) const
{
    return lastFrameStats_[ComponentIndex(componentType)];
}

void ScrollPlaceholderManager::CloseObservationFrame(int64_t vsyncTimestampNs)
{
    for (size_t i = 0; i < COMPONENT_TYPE_COUNT; i++) {
        const auto& stats = frameStats_[i];
        if (stats.observedBuilds == 0) {
            continue;
        }
        int64_t avgBuildNs = stats.observedBuilds == 0 ? 0 : stats.totalBuildNs / stats.observedBuilds;
        int64_t estimateNs = costModel_.EstimateRealBuildDuration(
            static_cast<ScrollPlaceholderComponentType>(i), std::string());
        // One summary per frame and container type: measured average item cost plus what the
        // load prediction would have suggested (build now vs defer to placeholder) this frame.
        TAG_LOGD(AceLogTag::ACE_SCROLL,
            "ScrollPH frame summary: component=%{public}d realBuilt=%{public}u avgCostUs=%{public}" PRId64
            " maxCostUs=%{public}" PRId64 " estimateUs=%{public}" PRId64 " suggestReal=%{public}u "
            "suggestPlaceholder=%{public}u remainingBudgetUs=%{public}" PRId64 " vsync=%{public}" PRId64,
            static_cast<int32_t>(i), stats.observedBuilds, avgBuildNs / 1000, stats.maxBuildNs / 1000,
            estimateNs / 1000, stats.suggestedReal, stats.suggestedPlaceholder,
            stats.lastRemainingBudgetNs / 1000, vsyncTimestampNs);
        ACE_SCOPED_TRACE_COMMERCIAL(
            "ScrollPH.FrameSummary[component:%d realBuilt:%u avgCostUs:%" PRId64 " estimateUs:%" PRId64
            " suggestReal:%u suggestPlaceholder:%u]",
            static_cast<int32_t>(i), stats.observedBuilds, avgBuildNs / 1000, estimateNs / 1000,
            stats.suggestedReal, stats.suggestedPlaceholder);
    }
    lastFrameStats_ = frameStats_;
    frameStats_ = {};
}

size_t ScrollPlaceholderManager::ComponentIndex(ScrollPlaceholderComponentType componentType)
{
    auto index = static_cast<size_t>(componentType);
    return index < COMPONENT_TYPE_COUNT ? index : 0;
}

ScrollPlaceholderManager::Diagnostics ScrollPlaceholderManager::GetDiagnostics() const
{
    Diagnostics diagnostics;
    diagnostics.predictBuildRealNow = predictBuildRealNow_.load(std::memory_order_relaxed);
    diagnostics.predictUsePlaceholder = predictUsePlaceholder_.load(std::memory_order_relaxed);
    diagnostics.realBuildExecuted = realBuildExecuted_.load(std::memory_order_relaxed);
    diagnostics.realBuildRequeued = realBuildRequeued_.load(std::memory_order_relaxed);
    diagnostics.realBuildDropped = realBuildDropped_.load(std::memory_order_relaxed);
    diagnostics.registerRejected = registerRejected_.load(std::memory_order_relaxed);
    diagnostics.lruEvictedTemplates = registry_.GetEvictedTemplateCount();
    diagnostics.flushRounds = flushRounds_.load(std::memory_order_relaxed);
    diagnostics.requestFrameCount = requestFrameCount_.load(std::memory_order_relaxed);
    diagnostics.observedRealBuilds = observedRealBuilds_.load(std::memory_order_relaxed);
    for (size_t i = 0; i < CANCEL_REASON_COUNT; i++) {
        diagnostics.cancelledByReason[i] = cancelledByReason_[i].load(std::memory_order_relaxed);
    }
    return diagnostics;
}

void ScrollPlaceholderManager::RequestFrameIfAlive()
{
    requestFrameCount_.fetch_add(1, std::memory_order_relaxed);
    auto pipeline = pipeline_.Upgrade();
    if (pipeline) {
        pipeline->RequestFrame();
    }
}

void ScrollPlaceholderManager::PurgeTemplateRealBuilds(
    const std::string& templateId, ScrollPlaceholderCancelReason reason)
{
    auto reasonIndex = static_cast<size_t>(reason);
    size_t cancelled = 0;
    std::deque<RealBuildTask> kept;
    for (auto& pending : pendingRealBuilds_) {
        // A degraded shell never acquired template content; keep its real item build pending.
        if (pending.params.templateId == templateId && !pending.unregisteredAtEnqueue) {
            cancelled++;
        } else {
            kept.push_back(std::move(pending));
        }
    }
    pendingRealBuilds_ = std::move(kept);
    if (cancelled > 0 && reasonIndex < CANCEL_REASON_COUNT) {
        cancelledByReason_[reasonIndex].fetch_add(cancelled, std::memory_order_relaxed);
    }
}

} // namespace OHOS::Ace::NG
