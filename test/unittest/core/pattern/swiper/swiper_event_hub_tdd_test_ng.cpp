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
#include "swiper_test_ng.h"

#include "core/components_ng/base/observer_handler.h"
#include "core/components_ng/pattern/swiper/swiper_pattern.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TEST_INDEX = 1;
constexpr int32_t TEST_TARGET_INDEX = 2;

// Registers a swiper content update handle that records the notified swiper content.
struct SwiperContentObserverScope {
    int32_t notifiedUniqueId = -1;
    int32_t notifiedCount = 0;

    SwiperContentObserverScope()
    {
        UIObserverHandler::GetInstance().SetHandleSwiperContentUpdateFuncForAni(
            [this](const SwiperContentInfo& info) {
                notifiedUniqueId = info.uniqueId;
                notifiedCount++;
            });
    }

    ~SwiperContentObserverScope()
    {
        UIObserverHandler::GetInstance().SetHandleSwiperContentUpdateFuncForAni(nullptr);
    }
};
} // namespace

class SwiperEventHubTddTestNg : public SwiperTestNg {
public:
    void TearDown() override
    {
        auto eventHub = frameNode_ ? frameNode_->GetEventHub<SwiperEventHub>() : nullptr;
        if (eventHub) {
            eventHub->delayCallback_ = nullptr;
        }
        UIObserverHandler::GetInstance().SetHandleSwiperContentUpdateFuncForAni(nullptr);
        SwiperTestNg::TearDown();
    }
};

/**
 * @tc.name: EventHubFireUnselectedEvent001
 * @tc.desc: FireUnselectedEvent skips null/unsettable event entries and fires the valid ones
 * @tc.type: FUNC
 */
HWTEST_F(SwiperEventHubTddTestNg, EventHubFireUnselectedEvent001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    auto eventHub = frameNode_->GetEventHub<SwiperEventHub>();
    ASSERT_NE(eventHub, nullptr);

    int32_t firedIndex = -1;
    eventHub->AddOnUnselectedEvent(nullptr);
    eventHub->AddOnUnselectedEvent(std::make_shared<ChangeEvent>(
        [&firedIndex](int32_t index) { firedIndex = index; }));
    eventHub->AddOnUnselectedEvent(nullptr);

    eventHub->FireUnselectedEvent(TEST_INDEX);
    EXPECT_EQ(firedIndex, TEST_INDEX);
}

/**
 * @tc.name: EventHubFireScrollStateChangedEvent001
 * @tc.desc: FireScrollStateChangedEvent returns early without an event and fires it with the
 *           state otherwise
 * @tc.type: FUNC
 */
HWTEST_F(SwiperEventHubTddTestNg, EventHubFireScrollStateChangedEvent001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    auto eventHub = frameNode_->GetEventHub<SwiperEventHub>();
    ASSERT_NE(eventHub, nullptr);

    // No event set: early return, nothing recorded.
    int32_t firedState = -1;
    eventHub->FireScrollStateChangedEvent(ScrollState::SCROLL);
    EXPECT_EQ(firedState, -1);

    // Valid event: fired with the scroll state as int32.
    eventHub->AddOnScrollStateChangedEvent(std::make_shared<ChangeEvent>(
        [&firedState](int32_t state) { firedState = state; }));
    eventHub->FireScrollStateChangedEvent(ScrollState::IDLE);
    EXPECT_EQ(firedState, static_cast<int32_t>(ScrollState::IDLE));
}

/**
 * @tc.name: EventHubFireChangeEvent001
 * @tc.desc: FireChangeEvent fires pre-index events skipping null entries and defers the js
 *           change event to the after-layout task in layout
 * @tc.type: FUNC
 */
HWTEST_F(SwiperEventHubTddTestNg, EventHubFireChangeEvent001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    auto eventHub = frameNode_->GetEventHub<SwiperEventHub>();
    ASSERT_NE(eventHub, nullptr);

    int32_t firedPreIndex = -1;
    int32_t firedCurrentIndex = -1;
    eventHub->AddOnChangeEventWithPreIndex(nullptr);
    eventHub->AddOnChangeEventWithPreIndex(
        std::make_shared<ChangeEventWithPreIndex>([&firedPreIndex, &firedCurrentIndex](
            int32_t preIndex, int32_t currentIndex) {
            firedPreIndex = preIndex;
            firedCurrentIndex = currentIndex;
        }));

    // Not in layout: fired immediately.
    eventHub->FireChangeEvent(0, TEST_INDEX, false);
    EXPECT_EQ(firedPreIndex, 0);
    EXPECT_EQ(firedCurrentIndex, TEST_INDEX);
}

/**
 * @tc.name: EventHubFireAnimationStartEvent001
 * @tc.desc: FireAnimationStartEvent skips null event entries, fires the valid ones and consumes
 *           a pending delayed end callback
 * @tc.type: FUNC
 */
HWTEST_F(SwiperEventHubTddTestNg, EventHubFireAnimationStartEvent001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    auto eventHub = frameNode_->GetEventHub<SwiperEventHub>();
    ASSERT_NE(eventHub, nullptr);

    int32_t firedIndex = -1;
    int32_t firedTargetIndex = -1;
    int32_t startFiredCount = 0;
    // Delayed end callback registered by an end event without a preceding start event.
    eventHub->FireAnimationEndEvent(TEST_INDEX, {});
    ASSERT_NE(eventHub->delayCallback_, nullptr);

    eventHub->AddAnimationStartEvent(nullptr);
    eventHub->AddAnimationStartEvent(std::make_shared<AnimationStartEvent>(
        [&firedIndex, &firedTargetIndex, &startFiredCount](int32_t index, int32_t targetIndex,
            const AnimationCallbackInfo& info) {
            firedIndex = index;
            firedTargetIndex = targetIndex;
            startFiredCount++;
        }));

    eventHub->FireAnimationStartEvent(TEST_INDEX, TEST_TARGET_INDEX, {});
    EXPECT_EQ(firedIndex, TEST_INDEX);
    EXPECT_EQ(firedTargetIndex, TEST_TARGET_INDEX);
    EXPECT_EQ(startFiredCount, 1);
    // The delayed end callback was consumed by the start event.
    EXPECT_EQ(eventHub->delayCallback_, nullptr);
}

/**
 * @tc.name: EventHubFireAnimationEndEvent001
 * @tc.desc: FireAnimationEndEvent skips null end entries and triggers the content transition
 *           end when the start count drops back to zero
 * @tc.type: FUNC
 */
HWTEST_F(SwiperEventHubTddTestNg, EventHubFireAnimationEndEvent001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    auto eventHub = frameNode_->GetEventHub<SwiperEventHub>();
    ASSERT_NE(eventHub, nullptr);

    int32_t endFiredCount = 0;
    eventHub->AddAnimationEndEvent(nullptr);
    eventHub->AddAnimationEndEvent(std::make_shared<AnimationEndEvent>(
        [&endFiredCount](int32_t index, const AnimationCallbackInfo& info) { endFiredCount++; }));

    eventHub->FireAnimationStartEvent(TEST_INDEX, TEST_TARGET_INDEX, {});
    eventHub->FireAnimationEndEvent(TEST_INDEX, {});
    EXPECT_EQ(endFiredCount, 1);
    EXPECT_EQ(eventHub->aniStartCalledCount_, 0);
}

/**
 * @tc.name: EventHubFireAnimationEndOnForceEvent001
 * @tc.desc: FireAnimationEndOnForceEvent defers the end events to the build finish callback
 *           and skips null entries inside it
 * @tc.type: FUNC
 */
HWTEST_F(SwiperEventHubTddTestNg, EventHubFireAnimationEndOnForceEvent001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    auto eventHub = frameNode_->GetEventHub<SwiperEventHub>();
    ASSERT_NE(eventHub, nullptr);

    int32_t endFiredCount = 0;
    eventHub->AddAnimationEndEvent(nullptr);
    eventHub->AddAnimationEndEvent(std::make_shared<AnimationEndEvent>(
        [&endFiredCount](int32_t index, const AnimationCallbackInfo& info) { endFiredCount++; }));

    eventHub->FireAnimationStartEvent(TEST_INDEX, TEST_TARGET_INDEX, {});
    eventHub->FireAnimationEndOnForceEvent(TEST_INDEX, {});
    // End events are deferred until the build finish callback is flushed.
    EXPECT_EQ(endFiredCount, 0);
    MockPipelineContext::GetCurrent()->FlushBuildFinishCallbacks();
    EXPECT_EQ(endFiredCount, 1);
    EXPECT_EQ(eventHub->aniStartCalledCount_, 0);
}

/**
 * @tc.name: EventHubFireSelectedEvent001
 * @tc.desc: FireSelectedEvent skips null event entries and fires the valid ones
 * @tc.type: FUNC
 */
HWTEST_F(SwiperEventHubTddTestNg, EventHubFireSelectedEvent001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    auto eventHub = frameNode_->GetEventHub<SwiperEventHub>();
    ASSERT_NE(eventHub, nullptr);

    int32_t firedIndex = -1;
    eventHub->AddOnSlectedEvent(nullptr);
    eventHub->AddOnSlectedEvent(std::make_shared<ChangeEvent>(
        [&firedIndex](int32_t index) { firedIndex = index; }));

    eventHub->FireSelectedEvent(TEST_INDEX);
    EXPECT_EQ(firedIndex, TEST_INDEX);
}

/**
 * @tc.name: EventHubNotifySwiperObserver001
 * @tc.desc: The swiper content observer is notified for a pure swiper and skipped when the
 *           swiper is not pure
 * @tc.type: FUNC
 */
HWTEST_F(SwiperEventHubTddTestNg, EventHubNotifySwiperObserver001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    CreateSwiperItems(3);
    CreateSwiperDone();
    auto eventHub = frameNode_->GetEventHub<SwiperEventHub>();
    ASSERT_NE(eventHub, nullptr);
    auto pattern = frameNode_->GetPattern<SwiperPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetIsPureSwiper(true);

    SwiperContentObserverScope scope;
    eventHub->FireChangeEvent(0, TEST_INDEX, false);
    EXPECT_EQ(scope.notifiedCount, 1);
    EXPECT_EQ(scope.notifiedUniqueId, frameNode_->GetId());

    // Not a pure swiper (e.g. inside Tabs): the observer is skipped.
    pattern->SetIsPureSwiper(false);
    eventHub->FireChangeEvent(0, TEST_INDEX, false);
    EXPECT_EQ(scope.notifiedCount, 1);
}

/**
 * @tc.name: EventHubFireChangeDoneEvent001
 * @tc.desc: FireChangeDoneEvent sets the direction and invokes the registered callback
 * @tc.type: FUNC
 */
HWTEST_F(SwiperEventHubTddTestNg, EventHubFireChangeDoneEvent001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    auto eventHub = frameNode_->GetEventHub<SwiperEventHub>();
    ASSERT_NE(eventHub, nullptr);

    int32_t doneCount = 0;
    eventHub->SetChangeDoneEvent([&doneCount]() { doneCount++; });

    eventHub->FireChangeDoneEvent(true);
    EXPECT_EQ(doneCount, 1);
    EXPECT_EQ(eventHub->direction_, Direction::NEXT);

    eventHub->FireChangeDoneEvent(false);
    EXPECT_EQ(doneCount, 2);
    EXPECT_EQ(eventHub->direction_, Direction::PRE);
}
} // namespace OHOS::Ace::NG
