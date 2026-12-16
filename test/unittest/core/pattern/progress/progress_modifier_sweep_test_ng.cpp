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

#include "progress_test_ng.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/pattern/progress/progress_modifier.h"

namespace OHOS::Ace::NG {
namespace {
constexpr float SWEEP_VALUE = 50.0f;
constexpr float RING_SWEEP_VALUE = 30.0f;
const SizeF SWEEP_CONTENT_SIZE(200.0f, 100.0f);
} // namespace

/**
 * @tc.name: ProgressModifierCapsuleSweepBattery
 * @tc.desc: Test modifier capsule sweeping animation start stop and sweep state combinations
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModifierCapsuleSweepBattery, TestSize.Level1)
{
    auto modifier = CreateProgressModifier();
    ASSERT_NE(modifier, nullptr);
    modifier->SetProgressType(ProgressType::CAPSULE);
    modifier->SetMaxValue(MAX_VALUE_OF_PROGRESS);
    modifier->SetContentSize(SWEEP_CONTENT_SIZE);

    modifier->SetSweepEffect(true);
    modifier->SetVisible(true);
    modifier->SetInVisibleArea(true);
    modifier->StartCapsuleSweepingAnimation(SWEEP_VALUE);
    EXPECT_TRUE(modifier->isSweeping_);

    modifier->SetInVisibleArea(false);
    modifier->StartCapsuleSweepingAnimation(SWEEP_VALUE);

    modifier->SetSweepEffect(false);
    modifier->StartCapsuleSweepingAnimation(SWEEP_VALUE);
    modifier->SetVisible(false);
    modifier->StartCapsuleSweepingAnimation(SWEEP_VALUE);
}

/**
 * @tc.name: ProgressModifierRingSweepBattery
 * @tc.desc: Test modifier ring sweeping animation start stop and max value states
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModifierRingSweepBattery, TestSize.Level1)
{
    auto modifier = CreateProgressModifier();
    ASSERT_NE(modifier, nullptr);
    modifier->SetProgressType(ProgressType::RING);
    modifier->SetMaxValue(MAX_VALUE_OF_PROGRESS);
    modifier->SetContentSize(SWEEP_CONTENT_SIZE);

    modifier->SetRingSweepEffect(true);
    modifier->SetVisible(true);
    modifier->SetInVisibleArea(true);
    modifier->StartRingSweepingAnimation(RING_SWEEP_VALUE);
    EXPECT_TRUE(modifier->isSweeping_);

    modifier->SetRingSweepEffect(false);
    modifier->StartRingSweepingAnimation(RING_SWEEP_VALUE);

    modifier->SetRingSweepEffect(true);
    modifier->SetMaxValue(0.0f);
    modifier->StartRingSweepingAnimation(RING_SWEEP_VALUE);
}

/**
 * @tc.name: ProgressModifierDrawAndStatusBattery
 * @tc.desc: Test modifier onDraw content modifier branch and sweep speed and loading status states
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModifierDrawAndStatusBattery, TestSize.Level1)
{
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, Restore()).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawPath(_)).Times(AtLeast(0));
    EXPECT_CALL(canvas, Save()).Times(AtLeast(0));
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawRect(_)).Times(AtLeast(0));
    DrawingContext context { canvas, CONTEXT_WIDTH, CONTEXT_HEIGHT };

    auto modifier = CreateProgressModifier();
    ASSERT_NE(modifier, nullptr);
    modifier->SetProgressType(ProgressType::CAPSULE);
    modifier->SetMaxValue(MAX_VALUE_OF_PROGRESS);

    modifier->SetUseContentModifier(true);
    modifier->onDraw(context);

    modifier->useContentModifier_ = nullptr;
    modifier->SetUseContentModifier(false);

    auto modifierDraw = CreateProgressModifier();
    modifierDraw->SetProgressType(ProgressType::CAPSULE);
    modifierDraw->SetMaxValue(MAX_VALUE_OF_PROGRESS);
    modifierDraw->SetContentSize(SizeF(CONTEXT_WIDTH, CONTEXT_HEIGHT));
    modifierDraw->onDraw(context);
    modifierDraw->SetContentSize(SizeF(CONTEXT_HEIGHT, CONTEXT_WIDTH));
    modifierDraw->onDraw(context);

    modifier->SetSweepEffect(true);
    modifier->SetVisible(false);
    modifier->StartCapsuleSweepingAnimation(SWEEP_VALUE);
    modifier->SetVisible(true);
    modifier->SetInVisibleArea(true);
    modifier->SetContentSize(SizeF(0.0f, 0.0f));
    modifier->StartCapsuleSweepingAnimation(SWEEP_VALUE);
    EXPECT_TRUE(modifier->isSweeping_);
    modifier->SetProgressType(ProgressType::RING);
    modifier->StartRingSweepingAnimation(RING_SWEEP_VALUE);
    modifier->SetProgressStatus(ProgressStatus::LOADING);
    EXPECT_TRUE(modifier->isLoading_);
    modifier->SetInVisibleArea(false);
}


/**
 * @tc.name: ProgressModifierFormRenderBattery
 * @tc.desc: Test modifier loading animation under form render pipeline state
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModifierFormRenderBattery, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsFormRender(true);
    auto modifier = CreateProgressModifier();
    ASSERT_NE(modifier, nullptr);
    modifier->SetProgressType(ProgressType::RING);
    modifier->SetMaxValue(MAX_VALUE_OF_PROGRESS);
    modifier->SetVisible(true);
    modifier->SetInVisibleArea(true);
    modifier->SetProgressStatus(ProgressStatus::LOADING);
    EXPECT_TRUE(modifier->isLoading_);

    pipeline->SetIsFormRender(false);
    modifier->SetProgressStatus(ProgressStatus::PROGRESSING);
}


/**
 * @tc.name: ProgressModifierCapsuleDrawBattery
 * @tc.desc: Test modifier capsule draw horizontal vertical gradient and isDefault radius states
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModifierCapsuleDrawBattery, TestSize.Level1)
{
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, Restore()).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawPath(_)).Times(AtLeast(0));
    EXPECT_CALL(canvas, Save()).Times(AtLeast(0));
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawRect(_)).Times(AtLeast(0));
    DrawingContext context { canvas, CONTEXT_WIDTH, CONTEXT_HEIGHT };

    auto modifier = CreateProgressModifier();
    ASSERT_NE(modifier, nullptr);
    modifier->SetProgressType(ProgressType::CAPSULE);
    modifier->SetMaxValue(MAX_VALUE_OF_PROGRESS);
    modifier->SetUseContentModifier(false);

    modifier->SetContentSize(SizeF(200.0f, 100.0f));
    modifier->onDraw(context);
    EXPECT_GE(modifier->contentSize_->Get().Width(), modifier->contentSize_->Get().Height());

    modifier->SetContentSize(SizeF(100.0f, 200.0f));
    modifier->SetCapsuleBorderRadius(60.0f);
    modifier->SetValue(10.0f);
    modifier->onDraw(context);
    EXPECT_EQ(modifier->capsuleBorderRadius_->Get(), 60.0f);

    modifier->SetCapsuleBorderRadius(40.0f);
    modifier->onDraw(context);
    EXPECT_EQ(modifier->capsuleBorderRadius_->Get(), 40.0f);

    modifier->SetCapsuleBorderRadius(60.0f);
    modifier->SetValue(110.0f);
    modifier->onDraw(context);

    modifier->SetCapsuleBorderRadius(40.0f);
    modifier->onDraw(context);
    EXPECT_EQ(modifier->value_->Get(), 110.0f);
}


/**
 * @tc.name: ProgressModifierApiVersionDrawBattery
 * @tc.desc: Test modifier capsule draw under api nine min version and api twenty-six target version
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModifierApiVersionDrawBattery, TestSize.Level1)
{
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, Restore()).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawPath(_)).Times(AtLeast(0));
    EXPECT_CALL(canvas, Save()).Times(AtLeast(0));
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawRect(_)).Times(AtLeast(0));
    DrawingContext context { canvas, CONTEXT_WIDTH, CONTEXT_HEIGHT };
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupTarget = container->apiTargetVersion_;

    pipeline->SetMinPlatformVersion(9);
    auto modifierNine = CreateProgressModifier();
    ASSERT_NE(modifierNine, nullptr);
    modifierNine->SetProgressType(ProgressType::CAPSULE);
    modifierNine->SetMaxValue(MAX_VALUE_OF_PROGRESS);
    modifierNine->SetUseContentModifier(false);
    modifierNine->SetContentSize(SizeF(200.0f, 100.0f));
    modifierNine->onDraw(context);
    modifierNine->SetContentSize(SizeF(100.0f, 200.0f));
    modifierNine->onDraw(context);

    pipeline->SetMinPlatformVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
    container->apiTargetVersion_ = 26;
    auto modifierGradient = CreateProgressModifier();
    ASSERT_NE(modifierGradient, nullptr);
    modifierGradient->SetProgressType(ProgressType::CAPSULE);
    modifierGradient->SetMaxValue(MAX_VALUE_OF_PROGRESS);
    modifierGradient->SetUseContentModifier(false);
    modifierGradient->SetContentSize(SizeF(200.0f, 100.0f));
    modifierGradient->onDraw(context);

    modifierGradient->SetContentSize(SizeF(100.0f, 200.0f));
    modifierGradient->SetCapsuleBorderRadius(60.0f);
    modifierGradient->SetValue(10.0f);
    modifierGradient->onDraw(context);
    modifierGradient->SetCapsuleBorderRadius(40.0f);
    modifierGradient->onDraw(context);
    modifierGradient->SetCapsuleBorderRadius(60.0f);
    modifierGradient->SetValue(110.0f);
    modifierGradient->onDraw(context);
    modifierGradient->SetCapsuleBorderRadius(40.0f);
    modifierGradient->onDraw(context);
    EXPECT_EQ(modifierGradient->value_->Get(), 110.0f);

    container->apiTargetVersion_ = backupTarget;
}


/**
 * @tc.name: ProgressModifierLinearSweepBattery
 * @tc.desc: Test modifier linear sweeping animation ring gradient and zero value states
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModifierLinearSweepBattery, TestSize.Level1)
{
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, Restore()).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawPath(_)).Times(AtLeast(0));
    EXPECT_CALL(canvas, Save()).Times(AtLeast(0));
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawRect(_)).Times(AtLeast(0));
    DrawingContext context { canvas, CONTEXT_WIDTH, CONTEXT_HEIGHT };

    auto modifier = CreateProgressModifier();
    ASSERT_NE(modifier, nullptr);
    modifier->SetProgressType(ProgressType::LINEAR);
    modifier->SetMaxValue(MAX_VALUE_OF_PROGRESS);
    modifier->SetVisible(true);
    modifier->SetInVisibleArea(true);

    modifier->SetLinearSweepEffect(true);
    modifier->SetContentSize(SWEEP_CONTENT_SIZE);
    modifier->StartLinearSweepingAnimation(SWEEP_VALUE);
    EXPECT_TRUE(modifier->isSweeping_);

    modifier->SetLinearSweepEffect(false);
    modifier->StartLinearSweepingAnimation(SWEEP_VALUE);

    modifier->SetLinearSweepEffect(true);
    modifier->SetContentSize(SizeF(0.0f, 0.0f));
    modifier->StartLinearSweepingAnimation(SWEEP_VALUE);

    auto ringModifier = CreateProgressModifier();
    ASSERT_NE(ringModifier, nullptr);
    ringModifier->SetProgressType(ProgressType::RING);
    ringModifier->SetMaxValue(MAX_VALUE_OF_PROGRESS);
    ringModifier->SetVisible(true);
    ringModifier->SetInVisibleArea(true);
    NG::Gradient gradient;
    NG::GradientColor gradientColor;
    gradientColor.SetLinearColor(LinearColor(FRONT_COLOR));
    gradientColor.SetDimension(Dimension(1.0f));
    gradient.AddColor(gradientColor);
    ringModifier->SetRingProgressColor(gradient);
    ringModifier->SetContentSize(SWEEP_CONTENT_SIZE);
    ringModifier->onDraw(context);

    ringModifier->SetValue(0.0f);
    ringModifier->onDraw(context);
    EXPECT_EQ(ringModifier->value_->Get(), 0.0f);
}


/**
 * @tc.name: ProgressModifierMiddleVersionDrawBattery
 * @tc.desc: Test modifier capsule draw under api twelve target version middle branch
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModifierMiddleVersionDrawBattery, TestSize.Level1)
{
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, Restore()).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawPath(_)).Times(AtLeast(0));
    EXPECT_CALL(canvas, Save()).Times(AtLeast(0));
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(AtLeast(0));
    EXPECT_CALL(canvas, DrawRect(_)).Times(AtLeast(0));
    DrawingContext context { canvas, CONTEXT_WIDTH, CONTEXT_HEIGHT };
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupVersion = container->apiTargetVersion_;
    container->apiTargetVersion_ = 12;

    auto modifier = CreateProgressModifier();
    ASSERT_NE(modifier, nullptr);
    modifier->SetProgressType(ProgressType::CAPSULE);
    modifier->SetMaxValue(MAX_VALUE_OF_PROGRESS);
    modifier->SetUseContentModifier(false);
    modifier->SetContentSize(SizeF(200.0f, 100.0f));
    modifier->onDraw(context);
    modifier->SetContentSize(SizeF(100.0f, 200.0f));
    modifier->onDraw(context);
    EXPECT_EQ(modifier->contentSize_->Get().Width(), 100.0f);

    container->apiTargetVersion_ = backupVersion;
}

} // namespace OHOS::Ace::NG
