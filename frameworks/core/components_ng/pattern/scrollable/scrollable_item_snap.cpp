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

#include "core/components_ng/pattern/scrollable/scrollable.h"

#include <cmath>
#include <functional>
#include <limits>

#include "base/log/log.h"
#include "base/thread/task_executor.h"
#include "base/utils/time_util.h"
#include "core/animation/scroll_motion.h"
#include "core/common/container.h"
#include "core/components_ng/base/modifier.h"
#include "core/components_ng/pattern/scrollable/item_snap_prediction.h"
#include "core/components_ng/pattern/scrollable/scroll_snap_strategy.h"
#include "core/components_ng/pattern/scrollable/scrollable_animation_consts.h"
#include "core/components_ng/pattern/scrollable/scrollable_pattern.h"
#include "core/components_ng/render/animation_utils.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {
namespace {
// A layout-dependent final target legitimately needs one or two stabilization stages (each
// re-resolves after a layout pass). A chain that keeps re-resolving DIFFERENT endpoints is
// runaway — observed with mock animation backends whose spring-to-content writeback defers
// the pattern sync — so the number of published stabilizations is bounded.
constexpr uint32_t MAX_ITEM_SNAP_STABILIZATIONS = 6;

// Spring curve for one item snap stage; long stages reduce the minimum amplitude ratio so the
// spring settles without visible oscillation around the target. Final provider stages use
// the same slow spring as built-in item alignment.
RefPtr<ResponsiveSpringMotion> CreateItemSnapSpringCurve(float endPos, float currentPos)
{
    auto curve = AceType::MakeRefPtr<ResponsiveSpringMotion>(
        ITEM_SNAP_FIXED_RESPONSE, ITEM_SNAP_FIXED_DAMPING, 0.0f);
    if (NearZero(endPos - currentPos)) {
        return curve;
    }
    auto minimumAmplitudeRatio =
        static_cast<float>(SNAP_SPRING_MINIMUM_AMPLITUDE_PX / std::abs(endPos - currentPos));
    minimumAmplitudeRatio = std::min(minimumAmplitudeRatio, SNAP_SPRING_AMPLITUDE_RATIO);
    if (LessNotEqualCustomPrecision(minimumAmplitudeRatio,
        ResponsiveSpringMotion::DEFAULT_RESPONSIVE_SPRING_AMPLITUDE_RATIO)) {
        curve->UpdateMinimumAmplitudeRatio(minimumAmplitudeRatio);
    }
    return curve;
}
// Re-evaluate the cached provider target after layout, without issuing another user callback.
std::function<void(float)> CreateItemSnapContinuation(const WeakPtr<Scrollable>& weak, bool fromScrollBar,
    int32_t source, std::function<float(float)>&& targetGetter, std::function<void(float)>&& onFinish)
{
    return [weak, fromScrollBar, source, targetGetter = std::move(targetGetter), onFinish = std::move(onFinish)](
               float velocity) mutable {
        auto scroll = weak.Upgrade();
        CHECK_NULL_VOID(scroll);
        const float target = targetGetter(velocity);
        if (!std::isfinite(target) || NearEqual(target, scroll->GetCurrentPos(), 0.1f)) {
            onFinish(velocity);
            return;
        }
        scroll->StartItemSnapTwoStageAnimation(
            0.0f, velocity, fromScrollBar, std::move(targetGetter), source);
    };
}
} // namespace

void Scrollable::SetItemSnapTakeoverDistance(float distance)
{
    itemSnapTakeoverDistance_ = distance;
}

void Scrollable::SetItemSnapFlingRate(float rate)
{
    itemSnapFlingRate_ = rate;
}

void Scrollable::SetItemSnapTrackingCallback(std::function<void()>&& callback)
{
    itemSnapTrackingCallback_ = std::move(callback);
}

bool Scrollable::IsItemSnapTracking() const
{
    return static_cast<bool>(itemSnapTrackingCallback_);
}

float Scrollable::GetItemSnapFlingRate() const
{
    return itemSnapFlingRate_;
}

void Scrollable::SetItemSnapTargetReady(bool ready)
{
    itemSnapTargetReady_ = ready;
}

void Scrollable::SetItemSnapLookaheadDistance(float distance)
{
    itemSnapLookaheadDistance_ = distance;
}

void Scrollable::RunItemSnapStage(
    float endPos, float velocity, bool finalStage, std::function<void(float)>&& onHandoff)
{
    itemSnapContentBias_ = 0.0f;
    endPos_ = endPos;
    itemSnapMonotonicSpring_ = finalStage;
    if (finalStage && (endPos - currentPos_) * velocity < 0.0f) {
        velocity = 0.0f;
    }
    snapVelocity_ = velocity;
    // finalPosition_ carries the FINAL snap target only; during the approach stage it keeps its
    // previous value so interrupt logic never mistakes the approach waypoint for the target.
    if (finalStage) {
        finalPosition_ = endPos;
    }
    ACE_SCOPED_TRACE("Item snap stage start, start:%f, end:%f, vel:%f, final:%u, id:%d", currentPos_, endPos,
        velocity, finalStage, nodeId_);
    AnimationOption option;
    option.SetDuration(CUSTOM_SPRING_ANIMATION_DURATION);
    option.SetCurve(CreateItemSnapSpringCurve(endPos, currentPos_));
    if (!snapOffsetProperty_) {
        GetSnapProperty();
    }
    snapOffsetProperty_->Set(currentPos_);
    snapOffsetProperty_->SetPropertyUnit(PropertyUnit::PIXEL_POSITION);
    // The item snap chain owns its lifecycle via the generation token instead of
    // updateSnapAnimationCount_: interrupted/superseded stages are invalidated atomically, so a
    // late removed-callback can neither leak the counter nor hijack a newer chain's handoff.
    const uint32_t generation = ++itemSnapGeneration_;
    itemSnapChainActive_ = true;
    snapOffsetProperty_->AnimateWithVelocity(option, endPos, velocity,
        [weak = AceType::WeakClaim(this), id = Container::CurrentId(), finalStage, source = snapAnimationSource_,
            generation, onHandoff = std::move(onHandoff)]() mutable {
            ContainerScope scope(id);
            auto scroll = weak.Upgrade();
            CHECK_NULL_VOID(scroll);
            scroll->OnItemSnapStageFinished(generation, finalStage, source, std::move(onHandoff));
        });
    state_ = AnimationState::SNAP;
    auto context = context_.Upgrade();
    CHECK_NULL_VOID(context);
    lastVsyncTime_ = context->GetVsyncTime();
    MarkNeedFlushAnimationStartTime();
    FlushItemSnapAnimationStart();
}

void Scrollable::RunItemSnapApproach(
    float approachDelta, float flingDelta, float velocity, std::function<void(float)>&& onHandoff)
{
    auto context = context_.Upgrade();
    CHECK_NULL_VOID(context);
    if (!snapOffsetProperty_) {
        GetSnapProperty();
    }
    const double limit = std::numeric_limits<float>::max();
    itemSnapContentBias_ = 0.0f;
    endPos_ = static_cast<float>(
        std::clamp(currentPos_ + static_cast<double>(approachDelta), -limit, limit));
    const bool earlyHandoff = std::isfinite(flingDelta) && std::abs(flingDelta) > std::abs(approachDelta);
    // For |approachDelta| < |flingDelta|, preserve the fling destination and hand off at approach.
    // For |approachDelta| >= |flingDelta|, animate to approach and wait for completion before snap.
    const double motionEnd = earlyHandoff ? currentPos_ + static_cast<double>(flingDelta) : endPos_;
    const auto generation = ++itemSnapGeneration_;
    // Initializing a custom property can synchronously invoke its update callback. Keep it
    // outside SNAP and abandon this startup if that callback cancels or replaces the chain.
    snapOffsetProperty_->Set(currentPos_);
    if (itemSnapGeneration_ != generation) {
        return;
    }
    itemSnapApproach_ = ItemSnapApproach { generation, endPos_, earlyHandoff, std::move(onHandoff) };
    itemSnapChainActive_ = true;
    itemSnapMonotonicSpring_ = false;
    state_ = AnimationState::SNAP;
    lastVsyncTime_ = context->GetVsyncTime();
    snapOffsetProperty_->SetPropertyUnit(PropertyUnit::PIXEL_POSITION);
    snapOffsetProperty_->SetThresholdType(ThresholdType::LAYOUT);
    const auto friction = GetFlingFriction();
    float response = std::isfinite(friction) && friction > 0.0 ?
        static_cast<float>(std::abs(2.0 * ACE_PI / (FRICTION_SCALE * friction))) : SNAP_SPRING_RESPONSE;
    if (!std::isfinite(response) || response <= 0.0f) {
        response = SNAP_SPRING_RESPONSE;
    }
    AnimationOption option;
    option.SetDuration(CUSTOM_SPRING_ANIMATION_DURATION);
    option.SetFinishCallbackType(FinishCallbackType::LOGICALLY);
    option.SetCurve(AceType::MakeRefPtr<ResponsiveSpringMotion>(response, 1.0f, 0.0f));
    snapOffsetProperty_->AnimateWithVelocity(option, static_cast<float>(std::clamp(motionEnd, -limit, limit)), velocity,
        [weak = WeakClaim(this), id = Container::CurrentId(), generation]() {
            ContainerScope scope(id);
            auto scroll = weak.Upgrade();
            CHECK_NULL_VOID(scroll);
            // A boundary can finish the motion before its requested distance is available.
            scroll->CompleteItemSnapApproach(generation, scroll->GetCurrentPos());
        });
    MarkNeedFlushAnimationStartTime();
    FlushItemSnapAnimationStart();
}

bool Scrollable::ProcessItemSnapApproach(float position)
{
    if (!itemSnapApproach_) {
        return false;
    }
    if (!std::isfinite(position)) {
        return true;
    }
    const auto generation = itemSnapApproach_->generation;
    const float target = itemSnapApproach_->endPos;
    const float current = currentPos_;
    if ((position - current) * (target - current) < 0.0f) {
        return true;
    }
    // Measure the uncut motion: clipping the last frame's distance must not erase its speed.
    if (!UpdateSnapVelocity(position)) {
        return true;
    }
    const auto bounded = std::clamp(position, std::min(current, target), std::max(current, target));
    if (itemSnapApproach_->earlyHandoff && NearEqual(bounded, target)) {
        CompleteItemSnapApproach(generation, target);
    } else {
        ProcessListSnapMotion(bounded);
    }
    return true;
}

void Scrollable::CompleteItemSnapApproach(uint32_t generation, float position)
{
    if (!itemSnapApproach_ || itemSnapGeneration_ != generation) {
        return;
    }
    auto approach = std::move(itemSnapApproach_.value());
    itemSnapApproach_.reset();
    const float handoffVelocity = snapVelocity_;
    // Logical spring completion can precede the exact final property sample. Normalize a
    // normally completed endpoint, but preserve the actual position when a boundary stopped it.
    if (!approach.earlyHandoff && state_ == AnimationState::SNAP &&
        NearEqual(position, approach.endPos, SNAP_SPRING_MINIMUM_AMPLITUDE_PX)) {
        position = approach.endPos;
    }
    // Invalidate the old backend completion before cancelling its animation property.
    const auto handoffGeneration = ++itemSnapGeneration_;
    ProcessListSnapMotion(position);
    if (itemSnapGeneration_ != handoffGeneration) {
        return;
    }
    StopSnapAnimation();
    // The handoff carries ONE velocity: the LIVE residual at the handoff instant (snapVelocity_)
    // — what the motion still has left when the approach stage ends. It feeds the provider
    // decision and the stage-2 spring's initial velocity alike, matching 7d522397f33: a fully
    // decayed approach reports a near-zero velocity, a cut-short or immediate handoff still
    // carries real speed. The release velocity is NOT re-reported here.
    PostItemSnapHandoff(handoffGeneration, handoffVelocity, std::move(approach.onHandoff));
}

void Scrollable::FlushItemSnapAnimationStart()
{
    auto pipeline = context_.Upgrade();
    if (pipeline && pipeline->GetWindow()) {
        const auto startTime = ResolveItemSnapStartTime(
            pipeline->GetVsyncTime(), static_cast<uint64_t>(GetSysTimestamp()));
        pipeline->GetWindow()->FlushAnimationStartTime(startTime);
        pipeline->GetWindow()->RequestFrame();
    }
}

// Feat-20260806915268 item snap stage helpers (definitions live in scrollable_item_snap.cpp).
// Resets the chain to idle and publishes the motion stop; shared by the genuine final-stage
// completion and the stabilization-budget exhaustion path below.
void Scrollable::FinalizeItemSnapStage(int32_t source)
{
    state_ = AnimationState::IDLE;
    nextStep_.reset();
    itemSnapChainActive_ = false;
    axisSnapDistance_ = 0.f;
    snapDirection_ = SnapDirection::NONE;
    snapAnimationFromScrollBar_ = false;
    ACE_SCOPED_TRACE("Item snap final stage finish, id:%d", nodeId_);
    ProcessScrollMotionStop(source);
}

// Dispatches a finished stage by generation; posts the handoff as a UI task and re-checks
// the generation before running it. The handoff carries ONE velocity: the live velocity at
// the handoff instant — what the motion still has left when the finishing stage ends. It
// feeds the re-evaluation's decision and the next stage spring's physical continuity alike.
// The provider's distance-limited first stage hands off through CompleteItemSnapApproach.
void Scrollable::OnItemSnapStageFinished(uint32_t generation, bool finalStage, int32_t source,
    std::function<void(float)>&& onHandoff)
{
    if (itemSnapGeneration_ != generation) {
        // Superseded by a newer stage or interrupted: this stage is fully invalidated.
        return;
    }
    // Completion may also arrive from a backend cancellation. Consume this generation
    // before publishing a continuation so a repeated completion cannot finish the chain twice
    // (the moved-out-handoff duplicate is discarded by the check above instead of running the
    // final cleanup a second time and double-firing the stop events).
    const auto continuationGeneration = ++itemSnapGeneration_;
    if (finalStage && !onHandoff) {
        FinalizeItemSnapStage(source);
        return;
    }
    if (onHandoff) {
        // Layout-dependent final targets can require another stabilization stage, but a chain
        // whose re-resolution keeps moving the endpoint is runaway; publish the stop instead
        // of yet another stage once the stabilization budget is spent.
        if (++itemSnapStabilizations_ > MAX_ITEM_SNAP_STABILIZATIONS) {
            FinalizeItemSnapStage(source);
            return;
        }
        // Hand off while the snap chain is still current, carrying the LIVE velocity at the
        // handoff instant (snapVelocity_): what the motion still has left when the finishing
        // stage ends. It drives the re-evaluation's decision and the next stage spring's
        // initial velocity, so the takeover stays visually continuous. A stage that runs its
        // full spring course ends nearly at rest (1~10 px/s on a real backend), so a fully
        // decayed stage reports a velocity close to zero; a cut-short stage or an immediate
        // handoff (near-zero delta) still carries real speed. continuationGeneration (not
        // the consumed stage generation) keeps this handoff live for the posted task.
        PostItemSnapHandoff(continuationGeneration, snapVelocity_, std::move(onHandoff));
    }
}

void Scrollable::PostItemSnapHandoff(uint32_t generation, float velocity, std::function<void(float)>&& onHandoff)
{
    // Defer the handoff out of property updates and animation completion callbacks: starting
    // a replacement spring reentrantly risks backend replacement/reentrancy issues and
    // breaks animation scheduling. The handoff runs on the next UI task (frame boundary) and is
    // cancelled by a newer generation.
    auto context = context_.Upgrade();
    CHECK_NULL_VOID(context);
    auto weak = WeakClaim(this);
    auto id = Container::CurrentId();
    auto taskExecutor = SingleTaskExecutor::Make(context->GetTaskExecutor(), TaskExecutor::TaskType::UI);
    state_ = AnimationState::TRANSITION;
    itemSnapTakeoverPending_ = true;
    auto posted = taskExecutor.PostTask(
        [weak, id, generation, velocity, onHandoff = std::move(onHandoff)]() mutable {
            ContainerScope scope(id);
            auto scroll = weak.Upgrade();
            CHECK_NULL_VOID(scroll);
            if (scroll->itemSnapGeneration_ != generation) {
                return;
            }
            scroll->itemSnapTakeoverPending_ = false;
            scroll->state_ = AnimationState::IDLE;
            onHandoff(velocity);
        },
        "ArkUIScrollItemSnapHandoff");
    if (!posted) {
        CancelItemSnapChain();
        state_ = AnimationState::IDLE;
        ProcessScrollMotionStop(snapAnimationSource_);
    }
}

bool Scrollable::IsItemSnapBypassedByStrategy()
{
    auto host = weakHost_.Upgrade();
    auto pattern = host ? host->GetPattern<ScrollablePattern>() : nullptr;
    return pattern && pattern->GetScrollSnapStrategy().IsEnabled();
}

void Scrollable::ProcessAxisUpdateEvent(float mainDelta, bool fromScrollBar)
{
    // Wheel and arrow-key deltas bypass item snap strategies, but legacy scrollSnap and
    // scrollSnapAlign still snap.
    const bool allowSnap = !IsItemSnapBypassedByStrategy();
    if (!allowSnap) {
        // Kill the chain even when no snap spring is in flight: a parked provider handoff
        // (TRANSITION) or a friction settle deferral (needItemSnapSettle_) would otherwise take
        // over after this input.
        const bool snapRunning = IsSnapAnimationRunning();
        CancelItemSnapChain();
        if (snapRunning) {
            StopSnapAnimation();
            currentPos_ = 0.0;
        }
    }
    UpdateAxisMotion(mainDelta, fromScrollBar, allowSnap);
}

// Feat-20260806915268 cmetrics helper: the snap branch of ProcessAxisUpdateEvent, extracted
// verbatim (zero behavior change) to keep the parent under the 50-nbnc gate.
bool Scrollable::HandleAxisSnapUpdate(float mainDelta, bool fromScrollBar)
{
    auto snapType = GetSnapType();
    if (snapType == SnapType::NONE_SNAP || !startSnapAnimationCallback_) {
        return false;
    }
    auto context = context_.Upgrade();
    CHECK_NULL_RETURN(context, true);
    auto currentVsyncTime = context->GetVsyncTime();
    CHECK_NULL_RETURN(lastAxisVsyncTime_ != currentVsyncTime, true);
    auto snapDelta = 0.f;
    auto snapDirection = SnapDirection::NONE;
    auto isInitScroll = (snapType == SnapType::LIST_SNAP && snapDirection_ == SnapDirection::NONE) ||
                        (snapType == SnapType::SCROLL_SNAP && state_ == AnimationState::IDLE);
    if (isInitScroll) {
        snapDirection = Positive(mainDelta) ? SnapDirection::FORWARD : SnapDirection::BACKWARD;
    } else {
        if (snapDirection_ == SnapDirection::BACKWARD && !Positive(mainDelta)) {
            snapDelta = endPos_ - currentPos_;
            snapDirection = SnapDirection::BACKWARD;
        } else if (snapDirection_ == SnapDirection::FORWARD && Positive(mainDelta)) {
            snapDelta = endPos_ - currentPos_;
            snapDirection = SnapDirection::FORWARD;
        } else if ((snapDirection_ == SnapDirection::BACKWARD && Positive(mainDelta)) ||
                   (snapDirection_ == SnapDirection::FORWARD && !Positive(mainDelta))) {
            snapDelta = 0.f;
            snapDirection = SnapDirection::NONE;
        }
    }
    ACE_SCOPED_TRACE("ProcessAxisUpdateEvent start SnapAnimation, snapDelta:%f, snapDirection:%d, "
                     "lastSnapDirection:%d, id:%d, tag:%s",
        snapDelta, snapDirection, snapDirection_, nodeId_, nodeTag_.c_str());
    SnapAnimationOptions snapAnimationOptions = { .snapDelta = snapDelta, .animationVelocity = currentVelocity_,
        .snapDirection = snapDirection, .source = SCROLL_FROM_AXIS, .fromScrollBar = fromScrollBar };
    if (startSnapAnimationCallback_(snapAnimationOptions)) {
        // Only a started snap animation consumes the vsync slot; a declined attempt must
        // stay retryable within the same frame (keyboard reverse key declines with zero delta).
        lastAxisVsyncTime_ = currentVsyncTime;
        // A provider strategy only PARKS its kickoff (StartItemSnapAnimation returns true
        // before running). The axis path has no HandleDragEnd / StartScrollAnimation exit
        // that would flush it, so without this the wheel scrolls nothing on provider
        // grids. Built-in align has nothing parked; the flush is a no-op there.
        FlushPendingItemSnapKickoff();
    }
    auto isNeedAdjustDirection = (snapType == SnapType::SCROLL_SNAP && snapDirection == SnapDirection::NONE);
    if (isNeedAdjustDirection) {
        snapDirection_ = Positive(mainDelta) ? SnapDirection::FORWARD : SnapDirection::BACKWARD;
    } else {
        snapDirection_ = snapDirection;
    }
    return true;
}

// Feat-20260806915268: two-stage item snap for a custom ScrollSnapOffsetProvider. Stage 1 (approach)
// follows the original [flingDelta] destination, extended to [approachDelta] only when needed.
// For 0 < |approachDelta| < |flingDelta| it hands off at approach; for
// |approachDelta| >= |flingDelta| it waits for completion, including the equal-budget case.
// [targetGetter] is invoked with the handoff velocity to resolve the absolute final target, and stage 2 springs
// to that target. Every handoff — the initial one from CompleteItemSnapApproach and the
// later re-evaluations from OnItemSnapStageFinished — carries the LIVE handoff-instant
// residual velocity (snapVelocity_) for both the provider decision and the next stage
// spring's continuity. Both stages are interruptible by a new gesture through the
// existing snap-animation stop paths. When [approachDelta] is near zero the approach stage
// is skipped.
void Scrollable::StartItemSnapTwoStageAnimation(float approachDelta, float scrollSnapVelocity, bool fromScrollBar,
    std::function<float(float handoffVelocity)>&& targetGetter, int32_t source, float flingDelta)
{
    CancelItemSnapChain();
    StopSnapController();
    snapAnimationFromScrollBar_ = fromScrollBar;
    snapAnimationSource_ = source;
    if (!snapOffsetProperty_) {
        GetSnapProperty();
    }
    snapVelocity_ = scrollSnapVelocity;

    auto handoff = [weak = AceType::WeakClaim(this), targetGetter = std::move(targetGetter), fromScrollBar, source](
                       float velocity) mutable {
        auto scroll = weak.Upgrade();
        CHECK_NULL_VOID(scroll);
        if (!targetGetter) {
            return;
        }
        float resolved = targetGetter(velocity);
        if (!std::isfinite(resolved)) {
            // Non-finite final target: cancel the snap chain and restore the idle state so the
            // scrollable keeps responding to gestures (the position stays at the approach end).
            scroll->state_ = AnimationState::IDLE;
            scroll->itemSnapChainActive_ = false;
            scroll->nextStep_.reset();
            scroll->axisSnapDistance_ = 0.f;
            scroll->snapDirection_ = SnapDirection::NONE;
            scroll->ProcessScrollMotionStop(source);
            return;
        }
        scroll->snapAnimationFromScrollBar_ = fromScrollBar;
        scroll->snapAnimationSource_ = source;
        auto finish = [weak, source](float) {
            auto current = weak.Upgrade();
            CHECK_NULL_VOID(current);
            current->OnItemSnapStageFinished(current->itemSnapGeneration_, true, source, nullptr);
        };
        scroll->RunItemSnapStage(resolved, velocity, true,
            CreateItemSnapContinuation(weak, fromScrollBar, source, std::move(targetGetter), std::move(finish)));
    };

    if (NearZero(approachDelta)) {
        handoff(scrollSnapVelocity);
        return;
    }
    RunItemSnapApproach(approachDelta, flingDelta, scrollSnapVelocity, std::move(handoff));
}

bool Scrollable::TryItemSnapTakeover()
{
    if (state_ != AnimationState::FRICTION || !needItemSnapSettle_ || !startSnapAnimationCallback_ ||
        (itemSnapTrackingCallback_ && !itemSnapTargetReady_) ||
        GetSnapType() == SnapType::NONE_SNAP ||
        !std::isfinite(itemSnapTakeoverDistance_) || !GreatNotEqual(itemSnapTakeoverDistance_, 0.0f) ||
        GreatNotEqual(std::abs(finalPosition_ - currentPos_), itemSnapTakeoverDistance_) ||
        isTouching_ || scrollPause_ || canOverScroll_) {
        return false;
    }
    auto context = context_.Upgrade();
    CHECK_NULL_RETURN(context, false);
    auto executor = context->GetTaskExecutor();
    CHECK_NULL_RETURN(executor, false);
    const auto generation = ++itemSnapGeneration_;
    const auto remaining = finalPosition_ - currentPos_;
    const auto velocity = currentVelocity_;
    needItemSnapSettle_ = false;
    itemSnapTakeoverDistance_ = 0.0f;
    // A removed friction callback must not stop the replacement spring.
    ++frictionGeneration_;
    StopFrictionAnimation();
    state_ = AnimationState::TRANSITION;
    itemSnapTakeoverPending_ = true;
    const auto id = Container::CurrentId();
    ACE_SCOPED_TRACE("Item snap takeover, pos:%f, remaining:%f, velocity:%f, id:%d",
        currentPos_, remaining, velocity, nodeId_);
    auto posted = executor->PostTask([weak = WeakClaim(this), generation, remaining, velocity, id]() {
        ContainerScope scope(id);
        auto scroll = weak.Upgrade();
        CHECK_NULL_VOID(scroll);
        scroll->CompleteItemSnapTakeover(generation, remaining, velocity);
    }, TaskExecutor::TaskType::UI, "ArkUIScrollItemSnapTakeover");
    if (!posted) {
        itemSnapTakeoverPending_ = false;
        state_ = AnimationState::IDLE;
        ProcessScrollMotionStop(SCROLL_FROM_ANIMATION);
    }
    return true;
}

void Scrollable::CompleteItemSnapTakeover(uint32_t generation, float remaining, float velocity)
{
    if (itemSnapGeneration_ != generation || isTouching_ ||
        state_ != AnimationState::TRANSITION) {
        return;
    }
    SnapAnimationOptions options {
        .snapDelta = remaining,
        .animationVelocity = velocity,
        .source = snapAnimationSource_,
        .fromScrollBar = snapAnimationFromScrollBar_,
        .fromItemSnapFlingStop = true,
        .fromItemSnapTakeover = true,
    };
    itemSnapTakeoverPending_ = false;
    state_ = AnimationState::IDLE;
    if (startSnapAnimationCallback_ && startSnapAnimationCallback_(options)) {
        FlushPendingItemSnapKickoff();
        // An idle frame must not backdate the replacement spring.
        FlushItemSnapAnimationStart();
        return;
    }
    ProcessScrollMotionStop(SCROLL_FROM_ANIMATION);
}

} // namespace OHOS::Ace::NG
