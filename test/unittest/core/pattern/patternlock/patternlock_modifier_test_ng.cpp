/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
#include "patternlock_test_ng.h"

namespace OHOS::Ace::NG {
namespace {} // namespace
constexpr Dimension DEFAULT_CIRCLE_RADIUS = 6.0_vp;
constexpr Dimension DEFAULT_ACTIVE_CIRCLE_RADIUS = 7.0_vp;
constexpr Dimension DEFAULT_BACKGROUND_CIRCLE_RADIUS = 11.0_vp;
class PatternLockModifierTestNg : public PatternLockTestNg {
public:
};

/**
 * @tc.name: PatternLockModifierTest001
 * @tc.desc: Test PatternLockModifier onDraw function.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest001, TestSize.Level1)
{
    PatternLockModifier patternlockModifier(nullptr);
    Testing::MockCanvas rsCanvas;
    DrawingContext context { rsCanvas, 100.0f, 100.0f };
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawCircle(_, _)).Times(9);
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Save()).Times(1);
    EXPECT_CALL(rsCanvas, Restore()).Times(1);
    patternlockModifier.onDraw(context);
}

/**
 * @tc.name: PatternLockModifierTest002
 * @tc.desc: Test GetCircleCenterByXY function can get correct offset.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest002, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    modifier->SetSideLength(36.0);
    int32_t x = 1;
    int32_t y = 1;
    auto cellCenter = modifier->GetCircleCenterByXY(OffsetF(1.0, 1.0), x, y);
    EXPECT_EQ(cellCenter.GetX(), 7.0);
    EXPECT_EQ(cellCenter.GetY(), 7.0);
}

/**
 * @tc.name: PatternLockModifierTest003
 * @tc.desc: Test PaintLockLine function.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest003, TestSize.Level1)
{
    Testing::MockCanvas canvas;
    OffsetF offset;
    /**
     * @tc.case: case1. PatternLock's choosePoint count = 0.
     */
    std::vector<PatternLockCell> vecCell;
    auto patternlockModifier1 = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    patternlockModifier1->SetChoosePoint(vecCell);
    EXPECT_CALL(canvas, Save()).Times(0);
    EXPECT_CALL(canvas, Restore()).Times(0);
    patternlockModifier1->PaintLockLine(canvas, offset);
    /**
     * @tc.case: case2. pathStrokeWidth_ <= 0.
     */
    std::vector<PatternLockCell> vecCell2 = { PatternLockCell(0, 1), PatternLockCell(0, 2) };
    auto patternlockModifier2 = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    patternlockModifier2->SetChoosePoint(vecCell2);
    patternlockModifier2->SetPathStrokeWidth(0.0);
    EXPECT_CALL(canvas, Save()).Times(0);
    EXPECT_CALL(canvas, Restore()).Times(0);
    patternlockModifier2->PaintLockLine(canvas, offset);
    /**
     * @tc.case: case3. isMoveEventValid_ is flase.
     */
    std::vector<PatternLockCell> vecCell3 = { PatternLockCell(0, 1), PatternLockCell(0, 2), PatternLockCell(1, 2) };
    auto patternlockModifier3 = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    patternlockModifier3->SetChoosePoint(vecCell3);
    patternlockModifier3->SetPathStrokeWidth(Dimension(10.0).ConvertToPx());
    EXPECT_CALL(canvas, AttachPen(_)).WillOnce(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawPath(_)).Times(1);
    EXPECT_CALL(canvas, DetachPen()).WillOnce(ReturnRef(canvas));
    EXPECT_CALL(canvas, Save()).Times(1);
    EXPECT_CALL(canvas, Restore()).Times(1);
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(1);
    patternlockModifier3->PaintLockLine(canvas, offset);
    /**
     * @tc.case: case4. isMoveEventValid_ is true.
     */
    std::vector<PatternLockCell> vecCell4 = { PatternLockCell(0, 1), PatternLockCell(0, 2), PatternLockCell(1, 2),
        PatternLockCell(2, 2) };
    auto patternlockModifier4 = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    patternlockModifier4->SetChoosePoint(vecCell4);
    patternlockModifier4->SetPathStrokeWidth(Dimension(10.0).ConvertToPx());
    patternlockModifier4->SetIsMoveEventValid(true);
    patternlockModifier4->sideLength_->Set(SIDE_LENGTH.Value());
    EXPECT_CALL(canvas, AttachPen(_)).WillOnce(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawPath(_)).Times(1);
    EXPECT_CALL(canvas, DetachPen()).WillOnce(ReturnRef(canvas));
    EXPECT_CALL(canvas, Save()).Times(1);
    EXPECT_CALL(canvas, Restore()).Times(1);
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(1);
    patternlockModifier4->PaintLockLine(canvas, offset);
}

/**
 * @tc.name: PatternLockModifierTest004
 * @tc.desc: Test PaintLockCircle function.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest004, TestSize.Level1)
{
    Testing::MockCanvas canvas;
    OffsetF offset;
    std::vector<PatternLockCell> vecCell = { PatternLockCell(0, 0), PatternLockCell(0, 2), PatternLockCell(1, 2) };
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    patternlockModifier->SetChoosePoint(vecCell);
    patternlockModifier->SetSideLength(SIDE_LENGH);
    /**
     * @tc.case: case1. Current Point (x, y) is not checked.
     */
    patternlockModifier->SetCircleRadius(POINT_NOT_CHECK_FLOAT);
    patternlockModifier->SetActiveCircleRadius(POINT_NOT_CHECK_FLOAT);
    EXPECT_FALSE(patternlockModifier->CheckChoosePoint(1, 4));
    EXPECT_CALL(canvas, AttachBrush(_)).Times(1).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(1);
    EXPECT_CALL(canvas, DetachBrush()).Times(1).WillRepeatedly(ReturnRef(canvas));
    patternlockModifier->PaintLockCircle(canvas, offset, 1, 4);
    /**
     * @tc.case: case2. Current Point (x, y) is checked, isMoveEventValid_ is false, isHover_is false, hover index is
     * current Point index and the selected Point is not the last Point.
     */
    patternlockModifier->SetCircleRadius(POINT_CHECK_FLOAT);
    patternlockModifier->SetActiveCircleRadius(POINT_CHECK_FLOAT);
    patternlockModifier->SetHoverIndex(GetPointIndex(0, 0));
    EXPECT_FALSE(patternlockModifier->isMoveEventValid_->Get());
    EXPECT_FALSE(patternlockModifier->isHover_->Get());
    EXPECT_EQ(patternlockModifier->hoverIndex_->Get(), GetPointIndex(0, 0));
    EXPECT_TRUE(patternlockModifier->CheckChoosePoint(0, 0));
    EXPECT_CALL(canvas, AttachBrush(_)).Times(2).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(2);
    EXPECT_CALL(canvas, DetachBrush()).Times(2).WillRepeatedly(ReturnRef(canvas));
    patternlockModifier->PaintLockCircle(canvas, offset, 0, 0);
    patternlockModifier->PaintActiveCircle(canvas, offset);
    /**
     * @tc.case: case3. Current Point (x, y) is checked, isMoveEventValid_ is true, isHover_is true, hover index is
     * current Point index and the selected Point is not the last Point.
     */
    patternlockModifier->SetIsMoveEventValid(true);
    patternlockModifier->SetIsHover(true);
    EXPECT_TRUE(patternlockModifier->isMoveEventValid_->Get());
    EXPECT_TRUE(patternlockModifier->isHover_->Get());
    EXPECT_EQ(patternlockModifier->hoverIndex_->Get(), GetPointIndex(0, 0));
    EXPECT_TRUE(patternlockModifier->CheckChoosePoint(0, 0));
    EXPECT_CALL(canvas, AttachBrush(_)).Times(3).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(3);
    EXPECT_CALL(canvas, DetachBrush()).Times(3).WillRepeatedly(ReturnRef(canvas));
    patternlockModifier->PaintLockCircle(canvas, offset, 0, 0);
    patternlockModifier->PaintActiveCircle(canvas, offset);
}

/**
 * @tc.name: PatternLockModifierTest005
 * @tc.desc: Test PaintLockCircle function.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest005, TestSize.Level1)
{
    Testing::MockCanvas canvas;
    OffsetF offset;
    std::vector<PatternLockCell> vecCell = { PatternLockCell(0, 0), PatternLockCell(0, 2), PatternLockCell(1, 2) };
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    patternlockModifier->SetChoosePoint(vecCell);
    patternlockModifier->SetSideLength(SIDE_LENGH);
    /**
     * @tc.case: case1. last Point (x, y) is checked, isHover_is false, hover index is not current Point,
     * isMoveEventValid_ is false and challengeResult_ has value.
     */
    std::optional<PatternLockChallengeResult> ngChallengeResult = PatternLockChallengeResult::WRONG;
    ngChallengeResult = PatternLockChallengeResult::CORRECT;
    patternlockModifier->SetChallengeResult(ngChallengeResult);
    EXPECT_FALSE(patternlockModifier->isMoveEventValid_->Get());
    EXPECT_FALSE(patternlockModifier->isHover_->Get());
    EXPECT_NE(patternlockModifier->hoverIndex_->Get(), GetPointIndex(1, 2));
    EXPECT_TRUE(patternlockModifier->challengeResult_.has_value());
    EXPECT_TRUE(patternlockModifier->CheckChoosePointIsLastIndex(1, 2, 1));
    EXPECT_CALL(canvas, AttachBrush(_)).Times(2).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(2);
    EXPECT_CALL(canvas, DetachBrush()).Times(2).WillRepeatedly(ReturnRef(canvas));
    patternlockModifier->PaintLockCircle(canvas, offset, 1, 2);
    patternlockModifier->PaintActiveCircle(canvas, offset);
    /**
     * @tc.case: case2. last Point (x, y) is checked, isHover_is true, hover index is not current Point,
     * isMoveEventValid_ is true and challengeResult_ has value.
     */
    patternlockModifier->SetIsMoveEventValid(true);
    patternlockModifier->SetIsHover(true);
    patternlockModifier->SetCircleRadius(LAST_POINT_CHECK_FLOAT);
    patternlockModifier->SetChallengeResult(ngChallengeResult);
    EXPECT_TRUE(patternlockModifier->isMoveEventValid_->Get());
    EXPECT_TRUE(patternlockModifier->isHover_->Get());
    EXPECT_NE(patternlockModifier->hoverIndex_->Get(), GetPointIndex(1, 2));
    EXPECT_TRUE(patternlockModifier->challengeResult_.has_value());
    EXPECT_TRUE(patternlockModifier->CheckChoosePointIsLastIndex(1, 2, 1));
    EXPECT_CALL(canvas, AttachBrush(_)).Times(2).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(2);
    EXPECT_CALL(canvas, DetachBrush()).Times(2).WillRepeatedly(ReturnRef(canvas));
    patternlockModifier->PaintLockCircle(canvas, offset, 1, 2);
    patternlockModifier->PaintActiveCircle(canvas, offset);
}

/**
 * @tc.name: PatternLockModifierTest006
 * @tc.desc: Test ConnectedCircleAnimate and ConnectedLineAnimate functions.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patternlockModifier and  Set ChoosePoint
     */
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    std::vector<PatternLockCell> vecCell = { PatternLockCell(0, 0) };
    patternlockModifier->SetChoosePoint(vecCell);
    /**
     * @tc.steps: step2. call ConnectedCircleAnimate and ConnectedLineAnimate func
     * @tc.expected:the value of Animatable Properties is updated
     */
    patternlockModifier->SetCircleRadius(CIRCLE_RADIUS.Value());
    patternlockModifier->StartConnectedCircleAnimate(1, 1);
    patternlockModifier->StartConnectedLineAnimate(1, 1);
    EXPECT_EQ(patternlockModifier->GetBackgroundCircleRadius(0), 0);
    EXPECT_EQ(patternlockModifier->GetActiveCircleRadius(0), 0);
    EXPECT_EQ(patternlockModifier->GetLightRingCircleRadius(0), 0);
    EXPECT_EQ(patternlockModifier->GetLightRingAlphaF(0), 0);
    OffsetF pointEnd = patternlockModifier->GetCircleCenterByXY(patternlockModifier->offset_->Get(), 1, 1);
    EXPECT_TRUE(patternlockModifier->GetConnectedLineTailPoint() == pointEnd);
    /**
     * @tc.steps: step3. call SetConnectedLineTailPoint func
     * @tc.expected:the value of connectedLineTailPoint_ is updated
     */
    patternlockModifier->connectedLineTailPoint_->Set(OffsetF());
    patternlockModifier->isMoveEventValid_->Set(true);
    patternlockModifier->isTouchDown_ = true;
    patternlockModifier->SetConnectedLineTailPoint(1, 1);
    pointEnd = patternlockModifier->GetCircleCenterByXY(patternlockModifier->offset_->Get(), 1, 1);
    EXPECT_TRUE(patternlockModifier->GetConnectedLineTailPoint() == pointEnd);

    /**
     * @tc.steps: step4. call SetConnectedLineTailPoint func when choosePoint_ is empty
     * @tc.expected:the value of connectedLineTailPoint_ is not updated
     */
    pointEnd = OffsetF();
    patternlockModifier->choosePoint_.clear();
    patternlockModifier->connectedLineTailPoint_->Set(pointEnd);
    patternlockModifier->SetConnectedLineTailPoint(1, 1);
    EXPECT_TRUE(patternlockModifier->GetConnectedLineTailPoint() == pointEnd);
}

/**
 * @tc.name: PatternLockModifierTest007
 * @tc.desc: Test StartCanceledAnimate function.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patternlockModifier and  Set ChoosePoint
     */
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    std::vector<PatternLockCell> vecCell = { PatternLockCell(0, 0) };
    patternlockModifier->SetChoosePoint(vecCell);
    /**
     * @tc.steps: step2. call StartCanceledAnimate func
     * @tc.expected:the value of canceledLineTailPoint_ is updated
     */
    patternlockModifier->StartCanceledAnimate();
    OffsetF pointEnd = patternlockModifier->GetCircleCenterByXY(patternlockModifier->offset_->Get(), 0, 0);
    EXPECT_TRUE(patternlockModifier->GetCanceledLineTailPoint() == pointEnd);
}

/**
 * @tc.name: PatternLockModifierTest008
 * @tc.desc: Test PaintLightRing function.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patternlockModifier
     */
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    /**
     * @tc.steps: step2. call PaintLightRing func
     * @tc.expected:Related function is called.
     */
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachPen(_)).WillOnce(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillOnce(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawPath(_)).Times(1);
    patternlockModifier->PaintLightRing(canvas, 0, 0, CIRCLE_RADIUS.Value(), 1);
}

/**
 * @tc.name: PatternLockModifierTest009
 * @tc.desc: Test PaintLockLine function.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patternlockModifier
     */
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    std::vector<PatternLockCell> vecCell = { PatternLockCell(0, 0) };
    patternlockModifier->SetChoosePoint(vecCell);
    patternlockModifier->sideLength_->Set(SIDE_LENGTH.Value());
    patternlockModifier->needCanceledLine_ = true;
    patternlockModifier->pathStrokeWidth_->Set(PATH_STROKE_WIDTH.Value());
    /**
     * @tc.steps: step2. Call PaintLockLine func
     * @tc.expected:Related function is called.
     */

    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachPen(_)).WillOnce(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawPath(_)).Times(1);
    EXPECT_CALL(canvas, DetachPen()).WillOnce(ReturnRef(canvas));
    EXPECT_CALL(canvas, Save()).Times(1);
    EXPECT_CALL(canvas, Restore()).Times(1);
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(1);
    patternlockModifier->PaintLockLine(canvas, patternlockModifier->offset_->Get());

    /**
     * @tc.steps: step3. Add one choosePoint then call PaintLockLine func
     * @tc.expected:Related function is called.
     */
    patternlockModifier->choosePoint_.emplace_back(PatternLockCell(1, 1));
    EXPECT_CALL(canvas, AttachPen(_)).WillOnce(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawPath(_)).Times(1);
    EXPECT_CALL(canvas, DetachPen()).WillOnce(ReturnRef(canvas));
    EXPECT_CALL(canvas, Save()).Times(1);
    EXPECT_CALL(canvas, Restore()).Times(1);
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(1);
    patternlockModifier->PaintLockLine(canvas, patternlockModifier->offset_->Get());
}

/**
 * @tc.name: PatternLockModifierTest010
 * @tc.desc: Test SetHoverColor, SetSelectColor and SetChallengeResult function.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patternlockModifier
     */
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    /**
     * @tc.steps: step2. call SetHoverColor func
     */
    patternlockModifier->SetHoverColor(HOVER_COLOR);
    EXPECT_EQ(patternlockModifier->hoverColor_->Get(), HOVER_COLOR);
    patternlockModifier->SetHoverColor(HOVER_COLOR);
    EXPECT_EQ(patternlockModifier->hoverColor_->Get(), HOVER_COLOR);
    /**
     * @tc.steps: step3. call SetSelectColor func
     */
    patternlockModifier->SetSelectColor(SELECTED_COLOR);
    EXPECT_EQ(patternlockModifier->selectedColor_->Get(), SELECTED_COLOR);
    patternlockModifier->SetSelectColor(SELECTED_COLOR);
    EXPECT_EQ(patternlockModifier->selectedColor_->Get(), SELECTED_COLOR);
    /**
     * @tc.steps: step4. call SetChallengeResult func
     */
    std::optional<PatternLockChallengeResult> ngChallengeResult = PatternLockChallengeResult::WRONG;
    patternlockModifier->SetChallengeResult(ngChallengeResult);
    EXPECT_TRUE(patternlockModifier->challengeResult_.has_value());
    patternlockModifier->SetChallengeResult(ngChallengeResult);
    EXPECT_TRUE(patternlockModifier->challengeResult_.has_value());
    ngChallengeResult.reset();
    patternlockModifier->SetChallengeResult(ngChallengeResult);
    EXPECT_FALSE(patternlockModifier->challengeResult_.has_value());
}

/**
 * @tc.name: PatternLockModifierTest011
 * @tc.desc: Test SetContentOffset function.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patternlockModifier
     */
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    /**
     * @tc.steps: step2. call SetContentOffset func
     * @tc.expected:the value of offset_ is updated
     */
    patternlockModifier->SetContentOffset(OffsetF(CONTENT_OFFSET_FLOAT, CONTENT_OFFSET_FLOAT));
    EXPECT_EQ(patternlockModifier->offset_->Get(), OffsetF(CONTENT_OFFSET_FLOAT, CONTENT_OFFSET_FLOAT));
    /**
     * @tc.steps: step3. set ChoosePoint_ of patternlockModifier
     * @tc.expected:the ChoosePoint_ is not empty
     */
    std::vector<PatternLockCell> vecCell = { PatternLockCell(1, 1) };
    patternlockModifier->SetChoosePoint(vecCell);
    EXPECT_FALSE(patternlockModifier->choosePoint_.empty());
    /**
     * @tc.steps: step4. call SetContentOffset func
     * @tc.expected:connectedLineTailPoint_ and canceledLineTailPoint_ are updated
     */
    patternlockModifier->SetSideLength(DEFAULT_SIDE_LENGTH);
    patternlockModifier->SetContentOffset(OffsetF(0.0f, 0.0f));
    auto firstPointOffset = OffsetF(DEFAULT_SIDE_LENGTH / PATTERN_LOCK_COL_COUNT / RADIUS_TO_DIAMETER,
        DEFAULT_SIDE_LENGTH / PATTERN_LOCK_COL_COUNT / RADIUS_TO_DIAMETER);
    EXPECT_EQ(patternlockModifier->connectedLineTailPoint_->Get(), firstPointOffset);
    EXPECT_EQ(patternlockModifier->canceledLineTailPoint_->Get(), firstPointOffset);
}

/**
 * @tc.name: PatternLockModifierTest012
 * @tc.desc: Test ConnectedCircleAnimate functions when disableWaveEffect.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patternlockModifier and  Set ChoosePoint
     */
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    std::vector<PatternLockCell> vecCell = { PatternLockCell(0, 0) };
    patternlockModifier->SetChoosePoint(vecCell);
    /**
     * @tc.steps: step2. set wave, call ConnectedCircleAnimate and ConnectedLineAnimate func
     * @tc.expected:the value of Animatable Properties is updated
     */
    patternlockModifier->SetCircleRadius(CIRCLE_RADIUS.Value());
    patternlockModifier->SetEnableWaveEffect(false);
    patternlockModifier->StartConnectedCircleAnimate(1, 1);
    patternlockModifier->StartConnectedLineAnimate(1, 1);
    EXPECT_EQ(patternlockModifier->GetBackgroundCircleRadius(0), 0);
    EXPECT_EQ(patternlockModifier->GetActiveCircleRadius(0), 0);
    EXPECT_EQ(patternlockModifier->GetLightRingCircleRadius(0), 0);
    EXPECT_EQ(patternlockModifier->GetLightRingAlphaF(0), 0);
    OffsetF pointEnd = patternlockModifier->GetCircleCenterByXY(patternlockModifier->offset_->Get(), 1, 1);
    EXPECT_TRUE(patternlockModifier->GetConnectedLineTailPoint() == pointEnd);
}

/**
 * @tc.name: PatternLockModifierTest013
 * @tc.desc: Test the function of SetCircleRadius.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patternlockModifier and Set SideLength.
     */
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    patternlockModifier->SetBackgroundCircleRadiusScale(
        DEFAULT_BACKGROUND_CIRCLE_RADIUS.Value() / DEFAULT_CIRCLE_RADIUS.Value());
    patternlockModifier->SetSideLength(275);
    /**
     * @tc.steps: step2. set CircleRadius 24\25\100
     * @tc.expected:the max value of ActiveCircleRadius is SideLength/11
     */
    patternlockModifier->SetCircleRadius(24);
    patternlockModifier->SetActiveCircleRadius(0);
    EXPECT_EQ(patternlockModifier->GetActiveCircleRadius(0), 24);

    patternlockModifier->SetCircleRadius(25);
    patternlockModifier->SetActiveCircleRadius(0);
    EXPECT_EQ(patternlockModifier->GetActiveCircleRadius(0), 25);

    patternlockModifier->SetCircleRadius(100);
    patternlockModifier->SetActiveCircleRadius(0);
    EXPECT_EQ(patternlockModifier->GetActiveCircleRadius(0), 25);
}

/**
 * @tc.name: PatternLockModifierTest014
 * @tc.desc: Test the function of SetCircleRadius.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patternlockModifier and Set SideLength.
     */
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    std::vector<PatternLockCell> vecCell = { PatternLockCell(1, 1) };
    patternlockModifier->SetChoosePoint(vecCell);
    patternlockModifier->SetBackgroundCircleRadiusScale(
        DEFAULT_BACKGROUND_CIRCLE_RADIUS.Value() / DEFAULT_CIRCLE_RADIUS.Value());
    patternlockModifier->SetActiveCircleRadiusScale(
        DEFAULT_ACTIVE_CIRCLE_RADIUS.Value() / DEFAULT_CIRCLE_RADIUS.Value());
    patternlockModifier->SetSideLength(275);
    /**
     * @tc.steps: step2. set CircleRadius 24\25\100
     * @tc.expected:the max value of ActiveCircleRadius is SideLength/11
     */
    patternlockModifier->SetCircleRadius(24);
    EXPECT_EQ(patternlockModifier->GetActiveCircleRadius(0), 28);
}

/**
 * @tc.name: PatternLockModifierTest015
 * @tc.desc: Test SetCorrectColor syncs pointAnimateColor_ in CORRECT steady state.
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierTest015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patternlockModifier and enter CORRECT steady state.
     * Bypass SetChallengeResult to avoid relying on AnimationUtils with a null context;
     * directly set challengeResult_ (test header exposes private members).
     */
    auto patternlockModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    patternlockModifier->challengeResult_ = PatternLockChallengeResult::CORRECT;
    /**
     * @tc.steps: step2. Update correctColor_ as UpdateContentModifier does on theme switch.
     * @tc.expected: correctColor_ property is updated.
     */
    const Color newCorrectColor = Color(0xFF112233);
    patternlockModifier->SetCorrectColor(newCorrectColor);
    EXPECT_EQ(patternlockModifier->correctColor_->Get(), newCorrectColor);
    /**
     * @tc.expected: pointAnimateColor_ (the value actually consumed by onDraw in CORRECT
     * state) is synced so the display reflects the new correctColor.
     */
    EXPECT_EQ(patternlockModifier->pointAnimateColor_->Get().ToColor(), newCorrectColor);
    /**
     * @tc.steps: step3. Set the same color again.
     * @tc.expected: setter is a no-op (unchanged).
     */
    patternlockModifier->SetCorrectColor(newCorrectColor);
    EXPECT_EQ(patternlockModifier->correctColor_->Get(), newCorrectColor);
    EXPECT_EQ(patternlockModifier->pointAnimateColor_->Get().ToColor(), newCorrectColor);
    /**
     * @tc.steps: step4. Leave the CORRECT state and update correctColor_ again.
     * @tc.expected: correctColor_ is updated but pointAnimateColor_ is not touched, because
     * onDraw no longer draws chosen points with pointAnimateColor_ outside CORRECT state.
     */
    patternlockModifier->challengeResult_.reset();
    auto pointAnimateBefore = patternlockModifier->pointAnimateColor_->Get().ToColor();
    patternlockModifier->SetCorrectColor(Color(0xFF445566));
    EXPECT_EQ(patternlockModifier->correctColor_->Get(), Color(0xFF445566));
    EXPECT_EQ(patternlockModifier->pointAnimateColor_->Get().ToColor(), pointAnimateBefore);
    /**
     * @tc.steps: step5. Enter the WRONG challenge state and update correctColor_ again.
     * @tc.expected: correctColor_ is updated but pointAnimateColor_ is not synced, because
     * SetCorrectColor only syncs pointAnimateColor_ in the CORRECT steady state; the WRONG
     * state (challengeResult_ has a value but is not CORRECT) must be excluded too.
     */
    patternlockModifier->challengeResult_ = PatternLockChallengeResult::WRONG;
    pointAnimateBefore = patternlockModifier->pointAnimateColor_->Get().ToColor();
    patternlockModifier->SetCorrectColor(Color(0xFF778899));
    EXPECT_EQ(patternlockModifier->correctColor_->Get(), Color(0xFF778899));
    EXPECT_EQ(patternlockModifier->pointAnimateColor_->Get().ToColor(), pointAnimateBefore);
    EXPECT_TRUE(patternlockModifier->challengeResult_.has_value());
}

}

namespace OHOS::Ace::NG {

/**
 * @tc.name: PatternLockModifierApiTenDrawBattery001
 * @tc.desc: onDraw API10+ paths with foreground on/off and ApiNine line/circle paint variants
 * @tc.target: patternlock_modifier.cpp:143:1
 * @tc.target: patternlock_modifier.cpp:148:0
 * @tc.target: patternlock_modifier.cpp:148:1
 * @tc.target: patternlock_modifier.cpp:152:0
 * @tc.target: patternlock_modifier.cpp:152:1
 * @tc.target: patternlock_modifier.cpp:153:0
 * @tc.target: patternlock_modifier.cpp:153:1
 * @tc.target: patternlock_modifier.cpp:158:0
 * @tc.target: patternlock_modifier.cpp:158:1
 * @tc.target: patternlock_modifier.cpp:159:0
 * @tc.target: patternlock_modifier.cpp:159:1
 * @tc.target: patternlock_modifier.cpp:186:0
 * @tc.target: patternlock_modifier.cpp:192:0
 * @tc.target: patternlock_modifier.cpp:192:1
 * @tc.target: patternlock_modifier.cpp:209:0
 * @tc.target: patternlock_modifier.cpp:209:1
 * @tc.target: patternlock_modifier.cpp:214:0
 * @tc.target: patternlock_modifier.cpp:214:1
 * @tc.target: patternlock_modifier.cpp:221:0
 * @tc.target: patternlock_modifier.cpp:221:1
 * @tc.target: patternlock_modifier.cpp:222:0
 * @tc.target: patternlock_modifier.cpp:222:1
 * @tc.target: patternlock_modifier.cpp:223:0
 * @tc.target: patternlock_modifier.cpp:223:1
 * @tc.target: patternlock_modifier.cpp:224:0
 * @tc.target: patternlock_modifier.cpp:224:1
 * @tc.target: patternlock_modifier.cpp:256:0
 * @tc.target: patternlock_modifier.cpp:258:0
 * @tc.target: patternlock_modifier.cpp:258:1
 * @tc.target: patternlock_modifier.cpp:259:0
 * @tc.target: patternlock_modifier.cpp:259:1
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierApiTenDrawBattery001, TestSize.Level1)
{
    Testing::MockCanvas rsCanvas;
    DrawingContext context { rsCanvas, 100.0f, 100.0f };
    EXPECT_CALL(rsCanvas, DrawCircle(_, _)).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, DrawPath(_)).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, DrawLine(_, _)).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Save()).WillRepeatedly(Return());
    EXPECT_CALL(rsCanvas, Restore()).WillRepeatedly(Return());
    EXPECT_CALL(rsCanvas, ClipPath(_, _, _)).Times(AnyNumber());

    // ===== 靶点 patternlock_modifier.cpp:143/148/152/153 (API10+, foreground off) =====
    int32_t lastPlatformVersion = PipelineBase::GetCurrentContext()->GetMinPlatformVersion();
    MockPipelineContext::GetCurrentContext()->SetMinPlatformVersion(
        static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    auto modifierApiTen = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    modifierApiTen->SetEnableForeground(false);
    modifierApiTen->onDraw(context);
    // ===== 靶点 patternlock_modifier.cpp:148/158/159 (API10+, foreground on) =====
    modifierApiTen->SetEnableForeground(true);
    modifierApiTen->onDraw(context);
    MockPipelineContext::GetCurrentContext()->SetMinPlatformVersion(lastPlatformVersion);
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(lastPlatformVersion);

    // ===== 靶点 patternlock_modifier.cpp:209/214/221/223 (ApiNine line, upper clamps) =====
    auto modifierApiNine = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    modifierApiNine->SetChoosePoint({ PatternLockCell(1, 1), PatternLockCell(2, 2) });
    modifierApiNine->SetPathStrokeWidth(Dimension(10.0).ConvertToPx());
    modifierApiNine->SetIsMoveEventValid(true);
    modifierApiNine->SetCellCenterOffset(OffsetF(200.0f, 200.0f));
    modifierApiNine->PaintLockLineForApiNine(rsCanvas, OffsetF(1.0f, 1.0f));
    // ===== 靶点 patternlock_modifier.cpp:222/224 (ApiNine line, lower clamps) =====
    modifierApiNine->SetCellCenterOffset(OffsetF(-20.0f, -20.0f));
    modifierApiNine->PaintLockLineForApiNine(rsCanvas, OffsetF(1.0f, 1.0f));
    // ===== 靶点 patternlock_modifier.cpp:256/258/259 (ApiNine circles with chosen cells) =====
    modifierApiNine->SetCellCenterOffset(OffsetF(5.0f, 5.0f));
    modifierApiNine->onDraw(context);
    // ===== 靶点 patternlock_modifier.cpp:186 (ApiNine line, empty choosePoint) =====
    auto modifierEmpty = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    modifierEmpty->PaintLockLineForApiNine(rsCanvas, OffsetF());
    // ===== 靶点 patternlock_modifier.cpp:192 (ApiNine line, stroke width not positive) =====
    modifierEmpty->SetChoosePoint({ PatternLockCell(1, 1) });
    modifierEmpty->SetPathStrokeWidth(0.0);
    modifierEmpty->PaintLockLineForApiNine(rsCanvas, OffsetF());
}


/**
 * @tc.name: PatternLockModifierHostChainBattery002
 * @tc.desc: challenge animate and radius setters with real pattern host chains
 * @tc.target: patternlock_modifier.cpp:647:0
 * @tc.target: patternlock_modifier.cpp:650:0
 * @tc.target: patternlock_modifier.cpp:656:0
 * @tc.target: patternlock_modifier.cpp:657:0
 * @tc.target: patternlock_modifier.cpp:660:0
 * @tc.target: patternlock_modifier.cpp:660:1
 * @tc.target: patternlock_modifier.cpp:698:0
 * @tc.target: patternlock_modifier.cpp:743:1
 * @tc.target: patternlock_modifier.cpp:744:0
 * @tc.target: patternlock_modifier.cpp:744:1
 * @tc.target: patternlock_modifier.cpp:751:0
 * @tc.target: patternlock_modifier.cpp:752:0
 * @tc.target: patternlock_modifier.cpp:763:0
 * @tc.target: patternlock_modifier.cpp:796:0
 * @tc.target: patternlock_modifier.cpp:804:0
 * @tc.target: patternlock_modifier.cpp:811:0
 * @tc.target: patternlock_modifier.cpp:812:0
 * @tc.target: patternlock_modifier.cpp:821:0
 * @tc.target: patternlock_modifier.cpp:829:0
 * @tc.target: patternlock_modifier.cpp:836:0
 * @tc.target: patternlock_modifier.cpp:837:0
 * @tc.target: patternlock_modifier.cpp:853:0
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierHostChainBattery002, TestSize.Level1)
{
    Create([](PatternLockModelNG model) {});
    ASSERT_NE(pattern_, nullptr);
    auto modifier = AceType::MakeRefPtr<PatternLockModifier>(pattern_);
    ASSERT_NE(modifier, nullptr);

    // ===== 靶点 patternlock_modifier.cpp:647/650/656/657 (CORRECT animate, real host) =====
    auto correct = std::optional<NG::PatternLockChallengeResult>(NG::PatternLockChallengeResult::CORRECT);
    modifier->SetChallengeResult(correct);
    ASSERT_TRUE(modifier->challengeResult_.has_value());
    EXPECT_EQ(modifier->challengeResult_.value(), NG::PatternLockChallengeResult::CORRECT);
    // ===== 靶点 patternlock_modifier.cpp:660 (WRONG animate, real host) =====
    auto wrong = std::optional<NG::PatternLockChallengeResult>(NG::PatternLockChallengeResult::WRONG);
    modifier->SetChallengeResult(wrong);
    ASSERT_TRUE(modifier->challengeResult_.has_value());
    EXPECT_EQ(modifier->challengeResult_.value(), NG::PatternLockChallengeResult::WRONG);

    // ===== 靶点 patternlock_modifier.cpp:763/796/821/853 (radius getters, invalid index) =====
    EXPECT_EQ(modifier->GetBackgroundCircleRadius(-1), 0);
    EXPECT_EQ(modifier->GetActiveCircleRadius(9), 0);
    EXPECT_EQ(modifier->GetLightRingCircleRadius(-1), 0);
    EXPECT_EQ(modifier->GetLightRingAlphaF(9), 0);

    // ===== 靶点 patternlock_modifier.cpp:743/744/751/752 (wave radius, real host) =====
    modifier->SetEnableWaveEffect(true);
    modifier->SetBackgroundCircleRadius(2);
    // ===== 靶点 patternlock_modifier.cpp:804/811/812 (light ring radius, real host) =====
    modifier->SetLightRingCircleRadius(2);
    // ===== 靶点 patternlock_modifier.cpp:829/836/837 (light ring alpha, real host) =====
    modifier->SetLightRingAlphaF(2);
}

/**
 * @tc.name: PatternLockModifierStateAndPaintBattery003
 * @tc.desc: touch state transitions and choose point checks
 * @tc.target: patternlock_modifier.cpp:866:2
 * @tc.target: patternlock_modifier.cpp:873:0
 * @tc.target: patternlock_modifier.cpp:874:0
 * @tc.target: patternlock_modifier.cpp:956:2
 * @tc.target: patternlock_modifier.cpp:958:1
 * @tc.target: patternlock_modifier.cpp:517:1
 * @tc.target: patternlock_modifier.cpp:459:2
 * @tc.target: patternlock_modifier.cpp:469:1
 * @tc.target: patternlock_modifier.cpp:470:3
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierStateAndPaintBattery003, TestSize.Level1)
{
    Create([](PatternLockModelNG model) {});
    ASSERT_NE(pattern_, nullptr);
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(AnyNumber());
    EXPECT_CALL(canvas, DrawPath(_)).Times(AnyNumber());
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(AnyNumber());
    EXPECT_CALL(canvas, AttachPen(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));

    auto modifier = AceType::MakeRefPtr<PatternLockModifier>(pattern_);
    ASSERT_NE(modifier, nullptr);

    // ===== 靶点 patternlock_modifier.cpp:866/873/874 (connected line, touch down + move valid) =====
    modifier->SetSideLength(300.0f);
    modifier->SetChoosePoint({ PatternLockCell(1, 1) });
    modifier->SetIsTouchDown(true);
    modifier->SetIsMoveEventValid(true);
    modifier->SetCellCenterOffset(OffsetF(5.0f, 5.0f));
    modifier->SetConnectedLineTailPoint(1, 1);
    EXPECT_NE(modifier->GetConnectedLineTailPoint(), OffsetF());

    // ===== 靶点 patternlock_modifier.cpp:956/958 (touch state transitions) =====
    modifier->SetIsTouchDown(false);
    EXPECT_TRUE(modifier->needCanceledLine_);
    modifier->SetIsTouchDown(true);
    EXPECT_FALSE(modifier->needCanceledLine_);

    // ===== 靶点 patternlock_modifier.cpp:517/459/469/470 (bounds and choose point checks) =====
    modifier->SetChoosePoint({ PatternLockCell(4, 1) });
    modifier->SetCircleRadius(modifier->circleRadius_->Get() + 5.0f);
    modifier->SetChoosePoint({ PatternLockCell(1, 1) });
    EXPECT_FALSE(modifier->CheckChoosePoint(3, 3));
    EXPECT_TRUE(modifier->CheckChoosePoint(1, 1));
    EXPECT_FALSE(modifier->CheckChoosePointIsLastIndex(3, 3, 1));
    EXPECT_TRUE(modifier->CheckChoosePointIsLastIndex(1, 1, 1));
}

/**
 * @tc.name: PatternLockModifierPaintVariantBattery005
 * @tc.desc: point end clamps, clip radius, bounds rect and paint line variants
 * @tc.target: patternlock_modifier.cpp:972:0
 * @tc.target: patternlock_modifier.cpp:974:0
 * @tc.target: patternlock_modifier.cpp:995:0
 * @tc.target: patternlock_modifier.cpp:1017:0
 * @tc.target: patternlock_modifier.cpp:1018:0
 * @tc.target: patternlock_modifier.cpp:324:0
 * @tc.target: patternlock_modifier.cpp:352:0
 * @tc.target: patternlock_modifier.cpp:359:0
 * @tc.target: patternlock_modifier.cpp:360:0
 * @tc.target: patternlock_modifier.cpp:305:0
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierPaintVariantBattery005, TestSize.Level1)
{
    Create([](PatternLockModelNG model) {});
    ASSERT_NE(pattern_, nullptr);
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(AnyNumber());
    EXPECT_CALL(canvas, DrawPath(_)).Times(AnyNumber());
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(AnyNumber());
    EXPECT_CALL(canvas, AttachPen(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));

    auto modifier = AceType::MakeRefPtr<PatternLockModifier>(pattern_);
    ASSERT_NE(modifier, nullptr);
    modifier->SetChoosePoint({ PatternLockCell(1, 1) });

    // ===== 靶点 patternlock_modifier.cpp:972/974 (point end lower clamps) =====
    modifier->SetCellCenterOffset(OffsetF(-100.0f, -100.0f));
    modifier->SetCanceledLineTailPoint();

    // ===== 靶点 patternlock_modifier.cpp:995 (clip radius compare) =====
    modifier->SetCircleClip(canvas);

    // ===== 靶点 patternlock_modifier.cpp:1017/1018 (bounds rect, negative offset) =====
    modifier->SetContentOffset(OffsetF(-5.0f, -5.0f));
    modifier->SetPathStrokeWidth(20.0f);
    modifier->UpdateBoundsRect();

    // ===== 靶点 patternlock_modifier.cpp:324/352/359/360 (paint lines with canceled state) =====
    modifier->SetChoosePoint({ PatternLockCell(1, 1), PatternLockCell(2, 2) });
    modifier->SetPathStrokeWidth(Dimension(10.0).ConvertToPx());
    modifier->SetIsMoveEventValid(true);
    modifier->PaintLockLine(canvas, OffsetF(1.0f, 1.0f));
    modifier->SetIsTouchDown(false);
    modifier->SetCellCenterOffset(OffsetF(50.0f, 50.0f));
    modifier->PaintLockLine(canvas, OffsetF(1.0f, 1.0f));

    // ===== 靶点 patternlock_modifier.cpp:305 (active circle, foreground on) =====
    modifier->SetEnableForeground(true);
    modifier->PaintActiveCircle(canvas, OffsetF(1.0f, 1.0f));
}
} // namespace OHOS::Ace::NG

namespace OHOS::Ace::NG {

/**
 * @tc.name: PatternLockModifierDualPatternBattery004
 * @tc.desc: null-pattern host chains, index bounds variants and touch state combinations
 * @tc.target: patternlock_modifier.cpp:743:1
 * @tc.target: patternlock_modifier.cpp:751:0
 * @tc.target: patternlock_modifier.cpp:752:1
 * @tc.target: patternlock_modifier.cpp:763:1
 * @tc.target: patternlock_modifier.cpp:804:1
 * @tc.target: patternlock_modifier.cpp:811:0
 * @tc.target: patternlock_modifier.cpp:812:1
 * @tc.target: patternlock_modifier.cpp:821:1
 * @tc.target: patternlock_modifier.cpp:829:1
 * @tc.target: patternlock_modifier.cpp:836:0
 * @tc.target: patternlock_modifier.cpp:837:1
 * @tc.target: patternlock_modifier.cpp:866:2
 * @tc.target: patternlock_modifier.cpp:873:0
 * @tc.target: patternlock_modifier.cpp:874:0
 * @tc.target: patternlock_modifier.cpp:956:2
 * @tc.target: patternlock_modifier.cpp:958:1
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierDualPatternBattery004, TestSize.Level1)
{
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(AnyNumber());
    EXPECT_CALL(canvas, DrawPath(_)).Times(AnyNumber());
    EXPECT_CALL(canvas, DrawLine(_, _)).Times(AnyNumber());
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(AnyNumber());
    EXPECT_CALL(canvas, AttachPen(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));

    // ===== 靶点 patternlock_modifier.cpp:743/751/752/804/811/812/829/836/837 (null pattern chains) =====
    auto nullModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);
    nullModifier->SetEnableWaveEffect(true);
    nullModifier->SetBackgroundCircleRadius(2);
    nullModifier->SetBackgroundCircleRadius(-1);
    nullModifier->SetLightRingCircleRadius(2);
    nullModifier->SetLightRingCircleRadius(9);
    nullModifier->SetLightRingAlphaF(2);
    nullModifier->SetLightRingAlphaF(-1);

    // ===== 靶点 patternlock_modifier.cpp:763/821 (radius getters, valid and invalid index) =====
    EXPECT_EQ(nullModifier->GetBackgroundCircleRadius(0), 0);
    EXPECT_EQ(nullModifier->GetBackgroundCircleRadius(9), 0);
    EXPECT_EQ(nullModifier->GetLightRingCircleRadius(0), 0);
    EXPECT_EQ(nullModifier->GetLightRingCircleRadius(9), 0);

    // ===== 靶点 patternlock_modifier.cpp:866/873/874 (touch down + move valid, null host) =====
    nullModifier->SetChoosePoint({ PatternLockCell(1, 1) });
    nullModifier->SetIsTouchDown(true);
    nullModifier->SetIsMoveEventValid(true);
    nullModifier->SetCellCenterOffset(OffsetF(5.0f, 5.0f));
    nullModifier->SetConnectedLineTailPoint(1, 1);

    // ===== 靶点 patternlock_modifier.cpp:956/958 (same-state transitions) =====
    nullModifier->SetIsTouchDown(false);
    nullModifier->SetIsTouchDown(false);
    nullModifier->SetIsTouchDown(true);
    nullModifier->SetIsTouchDown(true);
}

/**
 * @tc.name: PatternLockModifierApiNineStateBattery006
 * @tc.desc: choose point check variants, ApiNine draw with move invalid and equal or far cell centers
 * @tc.target: patternlock_modifier.cpp:459:2
 * @tc.target: patternlock_modifier.cpp:469:1
 * @tc.target: patternlock_modifier.cpp:469:2
 * @tc.target: patternlock_modifier.cpp:470:3
 * @tc.target: patternlock_modifier.cpp:214:0
 * @tc.target: patternlock_modifier.cpp:259:1
 * @tc.target: patternlock_modifier.cpp:305:0
 * @tc.target: patternlock_modifier.cpp:324:0
 * @tc.target: patternlock_modifier.cpp:360:0
 * @tc.type: FUNC
 */
HWTEST_F(PatternLockTestNg, PatternLockModifierApiNineStateBattery006, TestSize.Level1)
{
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(AnyNumber());
    EXPECT_CALL(canvas, DrawPath(_)).Times(AnyNumber());
    EXPECT_CALL(canvas, DrawLine(_, _)).Times(AnyNumber());
    EXPECT_CALL(canvas, AttachPen(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));

    auto nullModifier = AceType::MakeRefPtr<PatternLockModifier>(nullptr);

    // ===== 靶点 patternlock_modifier.cpp:459/469/470 (choose point check variants) =====
    nullModifier->SetChoosePoint({});
    EXPECT_FALSE(nullModifier->CheckChoosePoint(1, 1));
    EXPECT_FALSE(nullModifier->CheckChoosePointIsLastIndex(1, 1, 1));
    nullModifier->SetChoosePoint({ PatternLockCell(1, 1), PatternLockCell(2, 2) });
    EXPECT_TRUE(nullModifier->CheckChoosePointIsLastIndex(2, 2, 1));
    EXPECT_FALSE(nullModifier->CheckChoosePointIsLastIndex(2, 1, 1));
    EXPECT_FALSE(nullModifier->CheckChoosePointIsLastIndex(1, 1, 5));

    // ===== 靶点 patternlock_modifier.cpp:214 (ApiNine line, move invalid) =====
    nullModifier->SetChoosePoint({ PatternLockCell(1, 1), PatternLockCell(2, 2) });
    nullModifier->SetPathStrokeWidth(Dimension(10.0).ConvertToPx());
    nullModifier->SetIsMoveEventValid(false);
    nullModifier->PaintLockLineForApiNine(canvas, OffsetF(1.0f, 1.0f));

    // ===== 靶点 patternlock_modifier.cpp:259 (ApiNine circles, move invalid) =====
    nullModifier->SetCellCenterOffset(OffsetF(5.0f, 5.0f));
    DrawingContext drawContext { canvas, 100.0f, 100.0f };
    nullModifier->onDraw(drawContext);

    // ===== 靶点 patternlock_modifier.cpp:305 (active circle, foreground off) =====
    nullModifier->SetEnableForeground(false);
    nullModifier->PaintActiveCircle(canvas, OffsetF(1.0f, 1.0f));

    // ===== 靶点 patternlock_modifier.cpp:324/360 (line paths, equal and far cell centers) =====
    Create([](PatternLockModelNG model) {});
    ASSERT_NE(pattern_, nullptr);
    auto modifier = AceType::MakeRefPtr<PatternLockModifier>(pattern_);
    modifier->SetSideLength(300.0f);
    modifier->SetChoosePoint({ PatternLockCell(1, 1), PatternLockCell(2, 2) });
    modifier->SetPathStrokeWidth(Dimension(10.0).ConvertToPx());
    modifier->SetIsMoveEventValid(true);
    modifier->SetCellCenterOffset(OffsetF(101.0f, 101.0f));
    modifier->PaintLockLine(canvas, OffsetF(1.0f, 1.0f));
    modifier->SetCellCenterOffset(OffsetF(5.0f, 200.0f));
    modifier->SetIsTouchDown(false);
    modifier->PaintLockLine(canvas, OffsetF(1.0f, 1.0f));
}
} // namespace OHOS::Ace::NG
