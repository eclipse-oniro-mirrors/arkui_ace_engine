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

#include "core/components/common/properties/animation_option.h"
#include "core/components_ng/pattern/swiper/arc_swiper_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t ITEM_COUNT = 4;
constexpr int32_t CUSTOM_DURATION = 600;
constexpr int32_t HORIZONTAL_DEFAULT_DURATION = 750;  // HORIZONTAL_ANIMAION_DEFAULT_DURATION
constexpr int32_t VERTICAL_DEFAULT_DURATION = 330;    // VERTICAL_ANIMAION_DEFAULT_DURATION
} // namespace

class ArcSwiperPatternTddTestNg : public SwiperTestNg {
public:
    RefPtr<ArcSwiperPattern> CreateArcPattern()
    {
        SwiperModelNG model = CreateArcSwiper();
        CreateSwiperItems(ITEM_COUNT);
        CreateSwiperDone(model);
        return frameNode_->GetPattern<ArcSwiperPattern>();
    }
};

/**
 * @tc.name: ArcSwiperIsPreItem001
 * @tc.desc: IsPreItem resolves by translate direction, item half position and rollback flag
 * @tc.type: FUNC
 */
HWTEST_F(ArcSwiperPatternTddTestNg, ArcSwiperIsPreItem001, TestSize.Level1)
{
    auto pattern = CreateArcPattern();
    ASSERT_NE(pattern, nullptr);
    // Deterministic LTR direction for the translate sign.
    frameNode_->GetLayoutProperty()->UpdateLayoutDirection(TextDirection::LTR);
    // Four items: indexes 0/1 are in the first half, 2/3 in the second half.
    for (int32_t index = 0; index < ITEM_COUNT; index++) {
        SwiperLayoutAlgorithm::SwiperItemInfo info;
        info.node = FrameNode::CreateFrameNode(
            "ArcSwiperItem", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
        pattern->itemPosition_[index] = info;
    }

    // Negative translate: first half returns !rollback, second half returns rollback.
    EXPECT_TRUE(pattern->IsPreItem(0, -10.0f, false));
    EXPECT_FALSE(pattern->IsPreItem(0, -10.0f, true));
    EXPECT_FALSE(pattern->IsPreItem(3, -10.0f, false));
    EXPECT_TRUE(pattern->IsPreItem(3, -10.0f, true));

    // Positive translate: first half returns rollback, second half returns !rollback.
    EXPECT_FALSE(pattern->IsPreItem(1, 10.0f, false));
    EXPECT_TRUE(pattern->IsPreItem(1, 10.0f, true));
    EXPECT_TRUE(pattern->IsPreItem(2, 10.0f, false));
    EXPECT_FALSE(pattern->IsPreItem(2, 10.0f, true));
}

/**
 * @tc.name: ArcSwiperIsScrollOverCritical001
 * @tc.desc: IsScrollOverCritical is false only when the target index equals the current index
 * @tc.type: FUNC
 */
HWTEST_F(ArcSwiperPatternTddTestNg, ArcSwiperIsScrollOverCritical001, TestSize.Level1)
{
    auto pattern = CreateArcPattern();
    ASSERT_NE(pattern, nullptr);
    pattern->currentIndex_ = 1;

    // No target index: over critical.
    pattern->targetIndex_ = std::nullopt;
    EXPECT_TRUE(pattern->IsScrollOverCritical());

    // Target equals current: not over critical.
    pattern->targetIndex_ = 1;
    EXPECT_FALSE(pattern->IsScrollOverCritical());

    // Target differs from current: over critical.
    pattern->targetIndex_ = 2;
    EXPECT_TRUE(pattern->IsScrollOverCritical());
}

/**
 * @tc.name: ArcSwiperEnableTransitionAnimation001
 * @tc.desc: EnableTransitionAnimation is true by default and false when the transition
 *           animation is disabled
 * @tc.type: FUNC
 */
HWTEST_F(ArcSwiperPatternTddTestNg, ArcSwiperEnableTransitionAnimation001, TestSize.Level1)
{
    auto pattern = CreateArcPattern();
    ASSERT_NE(pattern, nullptr);
    EXPECT_TRUE(pattern->EnableTransitionAnimation());

    pattern->SetDisableTransitionAnimation(true);
    EXPECT_TRUE(pattern->IsDisableTransitionAnimation());
    EXPECT_FALSE(pattern->EnableTransitionAnimation());

    pattern->SetDisableTransitionAnimation(false);
    EXPECT_TRUE(pattern->EnableTransitionAnimation());
}

/**
 * @tc.name: ArcSwiperGetDurationAndCalcTime001
 * @tc.desc: GetDuration falls back to the direction based defaults and CalcTime scales the
 *           time by duration/baseTime
 * @tc.type: FUNC
 */
HWTEST_F(ArcSwiperPatternTddTestNg, ArcSwiperGetDurationAndCalcTime001, TestSize.Level1)
{
    auto pattern = CreateArcPattern();
    ASSERT_NE(pattern, nullptr);

    // Enabled transition animation, horizontal: default duration 750.
    EXPECT_EQ(pattern->GetDuration(), HORIZONTAL_DEFAULT_DURATION);
    EXPECT_EQ(pattern->CalcTime(300), 300);

    // Disabled transition animation: falls back to NO_ANIMATION default (400).
    pattern->SetDisableTransitionAnimation(true);
    EXPECT_EQ(pattern->GetDuration(), 400);
    EXPECT_EQ(pattern->CalcTime(300), 300 * 400 / HORIZONTAL_DEFAULT_DURATION);

    // Vertical direction with a custom duration: vertical base time is used.
    SwiperModelNG model = CreateArcSwiper();
    model.SetDirection(Axis::VERTICAL);
    model.SetDuration(CUSTOM_DURATION);
    CreateSwiperItems(ITEM_COUNT);
    CreateSwiperDone(model);
    auto verticalPattern = frameNode_->GetPattern<ArcSwiperPattern>();
    ASSERT_NE(verticalPattern, nullptr);
    EXPECT_EQ(verticalPattern->GetDuration(), CUSTOM_DURATION);
    EXPECT_EQ(verticalPattern->CalcTime(300), 300 * CUSTOM_DURATION / VERTICAL_DEFAULT_DURATION);
}

/**
 * @tc.name: ArcSwiperResetAnimationParam001
 * @tc.desc: ResetAnimationParam restores the animation parameters to their initial values
 * @tc.type: FUNC
 */
HWTEST_F(ArcSwiperPatternTddTestNg, ArcSwiperResetAnimationParam001, TestSize.Level1)
{
    auto pattern = CreateArcPattern();
    ASSERT_NE(pattern, nullptr);
    // Dirty the animation parameters.
    pattern->horizontalExitNodeScale_ = 5.0f;
    pattern->horizontalExitNodeBlur_ = 30.0f;
    pattern->horizontalExitNodeOpacity_ = 0.2f;
    pattern->horizontalEntryNodeOpacity_ = 0.8f;
    pattern->verticalExitNodeScale_ = 4.0f;
    pattern->verticalExitNodeOpacity_ = 0.3f;
    pattern->verticalEntryNodeOpacity_ = 0.9f;
    pattern->verticalEntryNodeBlur_ = 12.0f;

    pattern->ResetAnimationParam();
    EXPECT_FLOAT_EQ(pattern->horizontalExitNodeScale_, 1.0f);
    EXPECT_FLOAT_EQ(pattern->horizontalExitNodeBlur_, 0.0f);
    EXPECT_FLOAT_EQ(pattern->horizontalExitNodeOpacity_, 1.0f);
    EXPECT_FLOAT_EQ(pattern->horizontalEntryNodeOpacity_, 0.0f);
    EXPECT_FLOAT_EQ(pattern->verticalExitNodeScale_, 1.0f);
    EXPECT_FLOAT_EQ(pattern->verticalExitNodeOpacity_, 1.0f);
    EXPECT_FLOAT_EQ(pattern->verticalEntryNodeOpacity_, 0.0f);
    EXPECT_FLOAT_EQ(pattern->verticalEntryNodeBlur_, 0.0f);
}

/**
 * @tc.name: ArcSwiperBuildDefaultTranslateAnimationOption001
 * @tc.desc: BuildDefaultTranslateAnimationOption applies the duration, the animate frame rate
 *           range and the finish callback type
 * @tc.type: FUNC
 */
HWTEST_F(ArcSwiperPatternTddTestNg, ArcSwiperBuildDefaultTranslateAnimationOption001, TestSize.Level1)
{
    auto pattern = CreateArcPattern();
    ASSERT_NE(pattern, nullptr);
    auto rateRange = AceType::MakeRefPtr<FrameRateRange>(30, 120, 60);
    pattern->SetFrameRateRange(rateRange, SwiperDynamicSyncSceneType::ANIMATE);

    AnimationOption option;
    pattern->BuildDefaultTranslateAnimationOption(option, 100.0f);
    EXPECT_EQ(option.GetDuration(), pattern->GetDuration());
    EXPECT_NE(option.GetCurve(), nullptr);
    EXPECT_EQ(option.GetFrameRateRange(), rateRange);
}

/**
 * @tc.name: ArcSwiperResetCurrentFrameNodeAnimation001
 * @tc.desc: ResetCurrentFrameNodeAnimation and ResetParentNodeColor handle a missing current
 *           index entry without side effects
 * @tc.type: FUNC
 */
HWTEST_F(ArcSwiperPatternTddTestNg, ArcSwiperResetCurrentFrameNodeAnimation001, TestSize.Level1)
{
    auto pattern = CreateArcPattern();
    ASSERT_NE(pattern, nullptr);
    pattern->currentIndex_ = 2;
    ASSERT_EQ(pattern->itemPosition_.find(pattern->currentIndex_), pattern->itemPosition_.end());

    ASSERT_NO_FATAL_FAILURE(pattern->ResetCurrentFrameNodeAnimation());
    ASSERT_NO_FATAL_FAILURE(pattern->ResetParentNodeColor());
}
} // namespace OHOS::Ace::NG
