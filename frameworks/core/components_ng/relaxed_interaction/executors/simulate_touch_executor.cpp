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

#include "core/components_ng/relaxed_interaction/executors/simulate_touch_executor.h"

#include <string>
#include <unistd.h>

#include "base/log/log.h"
#include "base/utils/time_util.h"
#include "core/event/touch_event.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/relaxed_interaction/utils/relaxed_event_factory.h"

namespace OHOS::Ace::NG {

SimulateTouchExecutor::SimulateTouchExecutor(WeakPtr<PipelineContext> context, const PointF& coordinates,
    int32_t clickCount)
    : BaseExecutor(context), coordinates_(coordinates), clickCount_(clickCount > 0 ? clickCount : 1)
{}

ExecutorResult SimulateTouchExecutor::ExecuteStep()
{
    if (clicksDone_ >= clickCount_) {
        // Completion guard: no further input after the declared click_count is delivered.
        return ExecutorResult::SUCCESS;
    }
    auto context = context_.Upgrade();
    if (!context) {
        TAG_LOGE(AceLogTag::ACE_UIEVENT, "Pipeline context is null");
        return SetFailureState(ExecutionState::TARGET_NOT_FOUND);
    }
    if (IsDenied(coordinates_)) {
        // IsDenied already recorded the verdict-matched state (security gate or caller policy).
        return ExecutorResult::FAILED;
    }

    if (IsTargetDeniedAt(coordinates_.GetX(), coordinates_.GetY())) {
        return SetFailureState(ExecutionState::SECURITY_DENIED);
    }
    if (DetectSpecialComponentHit(coordinates_.GetX(), coordinates_.GetY())) {
        return ExecutorResult::FAILED;
    }

    // Create touch event
    TouchEvent downEvent = RelaxedEventFactory::CreateTouchEvent(coordinates_, TouchType::DOWN);
    TouchEvent upEvent = RelaxedEventFactory::CreateTouchEvent(coordinates_, TouchType::UP);

    // DOWN and UP are dispatched synchronously in this step; normal user input cannot interrupt between them.
    context->OnTouchEvent(downEvent);
    if (context->IsDestroyed()) {
        return SetFailureState(ExecutionState::TARGET_NOT_FOUND);
    }
    context->OnTouchEvent(upEvent);

    // One DOWN/UP group per frame-paced step so multi-click gestures observe the click_count rhythm.
    ++clicksDone_;
    return clicksDone_ < clickCount_ ? ExecutorResult::PENDING : ExecutorResult::SUCCESS;
}

} // namespace OHOS::Ace::NG
