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

#include "swiper_test_ng.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "core/components_ng/pattern/swiper_indicator/dot_indicator/dot_indicator_paint_property.h"
#include "core/components_ng/pattern/swiper_indicator/dot_indicator/overlength_dot_indicator_paint_method.h"
#include "core/components_ng/pattern/swiper_indicator/indicator_common/swiper_indicator_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t ITEM_COUNT = 10;
constexpr int32_t MAX_DISPLAY_COUNT = 7;
} // namespace

class OverlengthDotIndicatorPaintMethodTestNg : public SwiperTestNg {
public:
    void CreateSwiperWithIndicator();

protected:
    RefPtr<OverlengthDotIndicatorModifier> modifier_;
    RefPtr<OverlengthDotIndicatorPaintMethod> paintMethod_;
    RefPtr<PaintWrapper> paintWrapper_;
};

void OverlengthDotIndicatorPaintMethodTestNg::CreateSwiperWithIndicator()
{
    SwiperModelNG model = CreateSwiper();
    model.SetDirection(Axis::HORIZONTAL);
    model.SetIndicatorType(SwiperIndicatorType::DOT);
    CreateSwiperItems();
    CreateSwiperDone();
    modifier_ = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    paintMethod_ = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier_);
    paintMethod_->SetItemCount(ITEM_COUNT);
    paintMethod_->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    auto geometryNode = frameNode_->GetGeometryNode();
    auto paintProperty = indicatorNode_->GetPaintProperty<DotIndicatorPaintProperty>();
    paintProperty->Reset();
    paintProperty->UpdateColor(Color::RED);
    auto renderContext = indicatorNode_->GetRenderContext();
    paintWrapper_ = AceType::MakeRefPtr<PaintWrapper>(renderContext, geometryNode, paintProperty);
}

/**
 * @tc.name: SetMaxDisplayCount001
 * @tc.desc: Test SetMaxDisplayCount below the minimum display count: rejected.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, SetMaxDisplayCount001, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    auto paintMethod = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier);
    paintMethod->SetItemCount(ITEM_COUNT);
    paintMethod->SetMaxDisplayCount(5); // below DISPLAY_COUNT_MIN (6)
    EXPECT_EQ(paintMethod->maxDisplayCount_, 0);
    EXPECT_EQ(paintMethod->itemCount_, ITEM_COUNT);
    EXPECT_EQ(paintMethod->realItemCount_, 0);
}

/**
 * @tc.name: SetMaxDisplayCount002
 * @tc.desc: Test SetMaxDisplayCount with a valid count and more items: the item count
 *           becomes maxDisplayCount + 1 and the real item count is kept.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, SetMaxDisplayCount002, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    auto paintMethod = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier);
    paintMethod->SetItemCount(ITEM_COUNT);
    paintMethod->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    EXPECT_EQ(paintMethod->maxDisplayCount_, MAX_DISPLAY_COUNT);
    EXPECT_EQ(paintMethod->realItemCount_, ITEM_COUNT);
    EXPECT_EQ(paintMethod->itemCount_, MAX_DISPLAY_COUNT + 1);
}

/**
 * @tc.name: SetMaxDisplayCount003
 * @tc.desc: Test SetMaxDisplayCount with a valid count and fewer items: the item count
 *           stays unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, SetMaxDisplayCount003, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    auto paintMethod = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier);
    paintMethod->SetItemCount(5);
    paintMethod->SetMaxDisplayCount(MAX_DISPLAY_COUNT); // maxDisplayCount >= item count
    EXPECT_EQ(paintMethod->maxDisplayCount_, MAX_DISPLAY_COUNT);
    EXPECT_EQ(paintMethod->realItemCount_, 5);
    EXPECT_EQ(paintMethod->itemCount_, 5);
}

/**
 * @tc.name: SetMaxDisplayCount004
 * @tc.desc: Test SetMaxDisplayCount above the maximum display count: rejected.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, SetMaxDisplayCount004, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    auto paintMethod = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier);
    paintMethod->SetItemCount(ITEM_COUNT);
    paintMethod->SetMaxDisplayCount(10); // above DISPLAY_COUNT_MAX (9)
    EXPECT_EQ(paintMethod->maxDisplayCount_, 0);
    EXPECT_EQ(paintMethod->itemCount_, ITEM_COUNT);
}

/**
 * @tc.name: UpdateBackground001
 * @tc.desc: Test UpdateBackground with the START touch bottom type: all points shift
 *           left and the small right points get extra offsets.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateBackground001, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    paintMethod_->vectorBlackPointCenterX_ = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f, 80.0f };
    paintMethod_->longPointCenterX_ = { 60.0f, 70.0f };
    paintMethod_->touchBottomType_ = TouchBottomType::START;
    paintMethod_->touchBottomRate_ = 0.5f;
    paintMethod_->UpdateBackground(paintWrapper_.GetRawPtr());
    auto& updated = paintMethod_->vectorBlackPointCenterX_;
    ASSERT_EQ(updated.size(), 8);
    // the points stay monotonically increasing after the uniform shift
    for (size_t i = 1; i < updated.size(); ++i) {
        EXPECT_LT(updated[i - 1], updated[i]);
    }
    // the small right points ([maxDisplayCount - 2] and [maxDisplayCount - 1]) carry
    // extra offsets that shrink the gap between them below the regular gap
    float regularGap = updated[4] - updated[3];
    float smallPointGap = updated[6] - updated[5];
    EXPECT_LT(smallPointGap, regularGap);
    // the long point stays ordered
    EXPECT_LT(paintMethod_->longPointCenterX_.first, paintMethod_->longPointCenterX_.second);
}

/**
 * @tc.name: UpdateBackground002
 * @tc.desc: Test UpdateBackground with the END touch bottom type: points are remapped
 *           from the right part of the vector and shifted left.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateBackground002, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    paintMethod_->vectorBlackPointCenterX_ = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f, 80.0f };
    paintMethod_->longPointCenterX_ = { 60.0f, 70.0f };
    paintMethod_->touchBottomType_ = TouchBottomType::END;
    paintMethod_->touchBottomRate_ = 0.5f;
    paintMethod_->UpdateBackground(paintWrapper_.GetRawPtr());
    auto& updated = paintMethod_->vectorBlackPointCenterX_;
    ASSERT_EQ(updated.size(), 8);
    // the first two small points carry extra offsets: 0.875w and 0.25w shift the pair
    // below the regular gap
    float regularGap = updated[3] - updated[2];
    EXPECT_LT(updated[1] - updated[0], regularGap);
    // the remapped points stay ordered
    for (int32_t i = 2; i < 7; ++i) {
        EXPECT_LT(updated[i - 1], updated[i]);
    }
    // the point beyond the display count is untouched by the remap loop
    EXPECT_LT(updated[6], updated[7]);
    EXPECT_LT(paintMethod_->longPointCenterX_.first, paintMethod_->longPointCenterX_.second);
}

/**
 * @tc.name: UpdateBackground003
 * @tc.desc: Test UpdateBackground without a touch bottom type: the vectors stay
 *           unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateBackground003, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    LinearVector<float> centers = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f, 80.0f };
    paintMethod_->vectorBlackPointCenterX_ = centers;
    paintMethod_->touchBottomType_ = TouchBottomType::NONE;
    paintMethod_->UpdateBackground(paintWrapper_.GetRawPtr());
    auto& updated = paintMethod_->vectorBlackPointCenterX_;
    ASSERT_EQ(updated.size(), centers.size());
    for (size_t i = 0; i < centers.size(); ++i) {
        EXPECT_FLOAT_EQ(updated[i], centers[i]);
    }
}

/**
 * @tc.name: UpdateBackground004
 * @tc.desc: Test UpdateBackground with the START type and no display count limit:
 *           the points shift without the small point extra offsets.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateBackground004, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    paintMethod_->maxDisplayCount_ = 0; // no overlong display limit
    paintMethod_->realItemCount_ = 0;
    paintMethod_->itemCount_ = 4; // four items without a display count limit
    LinearVector<float> centers = { 10.0f, 20.0f, 30.0f, 40.0f };
    paintMethod_->vectorBlackPointCenterX_ = centers;
    paintMethod_->longPointCenterX_ = { 30.0f, 40.0f };
    paintMethod_->touchBottomType_ = TouchBottomType::START;
    paintMethod_->touchBottomRate_ = 0.5f;
    paintMethod_->UpdateBackground(paintWrapper_.GetRawPtr());
    auto& updated = paintMethod_->vectorBlackPointCenterX_;
    ASSERT_EQ(updated.size(), centers.size());
    // no small point extra offsets without a display count limit: the uniform shift
    // keeps the points monotonically increasing
    for (size_t i = 1; i < updated.size(); ++i) {
        EXPECT_LT(updated[i - 1], updated[i]);
    }
    EXPECT_LT(paintMethod_->longPointCenterX_.first, paintMethod_->longPointCenterX_.second);
}

/**
 * @tc.name: UpdateBackground005
 * @tc.desc: Test UpdateBackground with a custom size value: the diameter sum uses
 *           the selected item width.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateBackground005, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    paintMethod_->IsCustomSizeValue_ = true;
    LinearVector<float> centers = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f, 80.0f };
    paintMethod_->vectorBlackPointCenterX_ = centers;
    paintMethod_->longPointCenterX_ = { 60.0f, 70.0f };
    paintMethod_->touchBottomType_ = TouchBottomType::START;
    paintMethod_->touchBottomRate_ = 0.5f;
    paintMethod_->UpdateBackground(paintWrapper_.GetRawPtr());
    auto& updated = paintMethod_->vectorBlackPointCenterX_;
    EXPECT_LT(updated[0], centers[0]);
    EXPECT_LT(paintMethod_->longPointCenterX_.first, 60.0f);
}

/**
 * @tc.name: UpdateContentModifier001
 * @tc.desc: Test UpdateContentModifier with the START touch bottom type: the press
 *           indicator is painted and the modifier turns pressed.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateContentModifier001, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    paintMethod_->touchBottomType_ = TouchBottomType::START;
    EXPECT_FALSE(modifier_->GetIsPressed());
    paintMethod_->UpdateContentModifier(paintWrapper_.GetRawPtr());
    EXPECT_TRUE(modifier_->GetIsPressed());
}

/**
 * @tc.name: UpdateContentModifier002
 * @tc.desc: Test UpdateContentModifier with no touch bottom but the paint method
 *           pressed: the press indicator is painted.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateContentModifier002, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    paintMethod_->touchBottomType_ = TouchBottomType::NONE;
    paintMethod_->isPressed_ = true;
    EXPECT_FALSE(modifier_->GetIsPressed());
    paintMethod_->UpdateContentModifier(paintWrapper_.GetRawPtr());
    EXPECT_TRUE(modifier_->GetIsPressed());
}

/**
 * @tc.name: UpdateContentModifier003
 * @tc.desc: Test UpdateContentModifier with hover state: the normal indicator is not
 *           repainted while hovering.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateContentModifier003, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    paintMethod_->touchBottomType_ = TouchBottomType::NONE;
    paintMethod_->isPressed_ = false;
    paintMethod_->isHover_ = true;
    modifier_->SetIsHover(true);
    paintMethod_->UpdateContentModifier(paintWrapper_.GetRawPtr());
    // hovering: neither the pressed path nor the normal reset path runs
    EXPECT_TRUE(modifier_->GetIsHover());
    EXPECT_FALSE(modifier_->GetIsPressed());
}

/**
 * @tc.name: UpdateContentModifier004
 * @tc.desc: Test UpdateContentModifier with a normal state: the normal indicator is
 *           painted and the hover/pressed flags are cleared.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateContentModifier004, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    paintMethod_->touchBottomType_ = TouchBottomType::NONE;
    paintMethod_->isPressed_ = false;
    paintMethod_->isHover_ = false;
    modifier_->SetIsHover(true);
    modifier_->SetIsPressed(true);
    paintMethod_->UpdateContentModifier(paintWrapper_.GetRawPtr());
    EXPECT_FALSE(modifier_->GetIsHover());
    EXPECT_FALSE(modifier_->GetIsPressed());
}

/**
 * @tc.name: UpdateContentModifier005
 * @tc.desc: Test UpdateContentModifier with a custom icon layout: the modifier takes
 *           the custom icon state of the indicator pattern.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateContentModifier005, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    auto indicatorPattern = indicatorNode_->GetPattern<SwiperIndicatorPattern>();
    ASSERT_NE(indicatorPattern, nullptr);
    indicatorPattern->hasCustomDotIndicatorLayout_ = true;
    paintMethod_->UpdateContentModifier(paintWrapper_.GetRawPtr());
    EXPECT_TRUE(modifier_->GetHasCustomIcon());
}

/**
 * @tc.name: UpdateContentModifier006
 * @tc.desc: Test UpdateContentModifier initializing the overlong status when the
 *           modifier has no overlong type yet.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateContentModifier006, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    EXPECT_EQ(modifier_->GetCurrentOverlongType(), OverlongType::NONE);
    modifier_->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    modifier_->SetRealItemCount(ITEM_COUNT);
    paintMethod_->UpdateContentModifier(paintWrapper_.GetRawPtr());
    // InitOverlongStatus ran for page 0
    EXPECT_EQ(modifier_->GetCurrentOverlongType(), OverlongType::LEFT_NORMAL_RIGHT_FADEOUT);
    EXPECT_EQ(modifier_->GetVisualSelectedSlot(), 0);
}

/**
 * @tc.name: PaintPressIndicator001
 * @tc.desc: Test PaintPressIndicator with the modifier already pressed: the press
 *           paint property is updated.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, PaintPressIndicator001, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    modifier_->SetIsPressed(true);
    modifier_->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    modifier_->SetRealItemCount(ITEM_COUNT);
    paintMethod_->PaintPressIndicator(paintWrapper_.GetRawPtr());
    EXPECT_TRUE(modifier_->IsDraggingIndicator());
    EXPECT_TRUE(modifier_->GetIsPressed());
}

/**
 * @tc.name: PaintPressIndicator002
 * @tc.desc: Test PaintPressIndicator with the modifier hovering: the modifier turns
 *           pressed through the hover conversion.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, PaintPressIndicator002, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    modifier_->SetIsHover(true);
    modifier_->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    modifier_->SetRealItemCount(ITEM_COUNT);
    paintMethod_->PaintPressIndicator(paintWrapper_.GetRawPtr());
    EXPECT_TRUE(modifier_->IsDraggingIndicator());
    EXPECT_TRUE(modifier_->GetIsPressed());
}

/**
 * @tc.name: PaintPressIndicator003
 * @tc.desc: Test PaintPressIndicator from the normal state: the normal to press
 *           conversion runs.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, PaintPressIndicator003, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    modifier_->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    modifier_->SetRealItemCount(ITEM_COUNT);
    paintMethod_->PaintPressIndicator(paintWrapper_.GetRawPtr());
    EXPECT_TRUE(modifier_->IsDraggingIndicator());
}

/**
 * @tc.name: PaintNormalIndicator001
 * @tc.desc: Test PaintNormalIndicator while the modifier is hovering: the hover to
 *           normal conversion runs.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, PaintNormalIndicator001, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    modifier_->SetIsHover(true);
    modifier_->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    modifier_->SetRealItemCount(ITEM_COUNT);
    paintMethod_->PaintNormalIndicator(paintWrapper_.GetRawPtr());
    EXPECT_TRUE(modifier_->GetIsHover());
}

/**
 * @tc.name: PaintNormalIndicator002
 * @tc.desc: Test PaintNormalIndicator while the modifier is pressed: the press to
 *           normal conversion runs.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, PaintNormalIndicator002, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    modifier_->SetIsPressed(true);
    modifier_->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    modifier_->SetRealItemCount(ITEM_COUNT);
    paintMethod_->PaintNormalIndicator(paintWrapper_.GetRawPtr());
    EXPECT_TRUE(modifier_->GetIsPressed());
}

/**
 * @tc.name: PaintNormalIndicator003
 * @tc.desc: Test PaintNormalIndicator from the plain state: the normal indicator is
 *           updated through the normal path.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, PaintNormalIndicator003, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    modifier_->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    modifier_->SetRealItemCount(ITEM_COUNT);
    paintMethod_->turnPageRate_ = 0.5f;
    paintMethod_->PaintNormalIndicator(paintWrapper_.GetRawPtr());
    EXPECT_FALSE(modifier_->GetIsHover());
    EXPECT_FALSE(modifier_->GetIsPressed());
}

/**
 * @tc.name: CalculatePointCenterX001
 * @tc.desc: Test CalculatePointCenterX with no items: a zero pair is returned.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, CalculatePointCenterX001, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    auto paintMethod = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier);
    paintMethod->SetItemCount(0);
    LinearVector<float> itemHalfSizes = { 2.0f, 2.0f, 4.0f, 4.0f };
    auto result = paintMethod->CalculatePointCenterX(itemHalfSizes, 0.0f, 12.0f, 8.0f, 0);
    EXPECT_FLOAT_EQ(result.first, 0.0f);
    EXPECT_FLOAT_EQ(result.second, 0.0f);
}

/**
 * @tc.name: CalculatePointCenterX002
 * @tc.desc: Test CalculatePointCenterX with a positive turn page rate: the backward
 *           calculation mirrors the layout.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, CalculatePointCenterX002, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    auto paintMethod = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier);
    paintMethod->SetItemCount(5);
    paintMethod->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    paintMethod->turnPageRate_ = 0.0f;
    LinearVector<float> itemHalfSizes = { 2.0f, 2.0f, 4.0f, 4.0f };
    auto forward = paintMethod->CalculatePointCenterX(itemHalfSizes, 0.0f, 12.0f, 8.0f, 0);
    paintMethod->turnPageRate_ = 1.0f;
    auto backward = paintMethod->CalculatePointCenterX(itemHalfSizes, 0.0f, 12.0f, 8.0f, 0);
    // the backward calculation positions the selected point from the right edge
    EXPECT_GT(backward.first, 0.0f);
    EXPECT_NE(forward.first, backward.first);
}

/**
 * @tc.name: CalculatePointCenterX003
 * @tc.desc: Test CalculatePointCenterX with a custom size value: the selected width
 *           is used for the diameter sum.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, CalculatePointCenterX003, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    auto paintMethod = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier);
    paintMethod->SetItemCount(5);
    paintMethod->IsCustomSizeValue_ = true;
    paintMethod->turnPageRate_ = 0.5f;
    LinearVector<float> itemHalfSizes = { 2.0f, 2.0f, 4.0f, 4.0f };
    auto result = paintMethod->CalculatePointCenterX(itemHalfSizes, 0.0f, 12.0f, 8.0f, 0);
    EXPECT_GT(result.second, result.first);
}

/**
 * @tc.name: CalculateLongPointCenterX001
 * @tc.desc: Test CalculateLongPointCenterX with a null paint wrapper: the default
 *           tuple is returned.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, CalculateLongPointCenterX001, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    auto paintMethod = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier);
    auto result = paintMethod->CalculateLongPointCenterX(nullptr);
    EXPECT_TRUE(std::get<1>(result).empty());
}

/**
 * @tc.name: CalculateLongPointCenterX002
 * @tc.desc: Test CalculateLongPointCenterX with a valid paint wrapper: the half sizes
 *           of the four indicator items are returned.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, CalculateLongPointCenterX002, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    auto result = paintMethod_->CalculateLongPointCenterX(paintWrapper_.GetRawPtr());
    auto& itemHalfSizes = std::get<1>(result);
    ASSERT_EQ(itemHalfSizes.size(), 4);
    for (const auto& halfSize : itemHalfSizes) {
        EXPECT_GT(halfSize, 0.0f);
    }
    auto& longPointCenterX = std::get<0>(result);
    EXPECT_GT(longPointCenterX.second, longPointCenterX.first);
}

/**
 * @tc.name: CalculateNormalMargin001
 * @tc.desc: Test CalculateNormalMargin with a display count limit: the margin is
 *           reset to zero.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, CalculateNormalMargin001, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    auto paintMethod = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier);
    paintMethod->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    LinearVector<float> itemHalfSizes = { 2.0f, 2.0f, 4.0f, 4.0f };
    paintMethod->CalculateNormalMargin(itemHalfSizes, SizeF(480.0f, 40.0f), MAX_DISPLAY_COUNT,
        Dimension(8.0f), false);
    EXPECT_FLOAT_EQ(paintMethod->normalMargin_.GetX(), 0.0f);
}

/**
 * @tc.name: UpdateNormalIndicator001
 * @tc.desc: Test UpdateNormalIndicator on a release gesture: the indicator animation
 *           is played.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateNormalIndicator001, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    paintMethod_->gestureState_ = GestureState::GESTURE_STATE_RELEASE_LEFT;
    LinearVector<float> itemHalfSizes = { 2.0f, 2.0f, 4.0f, 4.0f };
    paintMethod_->UpdateNormalIndicator(itemHalfSizes, paintWrapper_.GetRawPtr());
    EXPECT_EQ(paintMethod_->gestureState_, GestureState::GESTURE_STATE_RELEASE_LEFT);
}

/**
 * @tc.name: UpdateNormalIndicator002
 * @tc.desc: Test UpdateNormalIndicator on a follow gesture: the normal paint property
 *           is updated with the current move rates.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, UpdateNormalIndicator002, TestSize.Level1)
{
    CreateSwiperWithIndicator();
    modifier_->SetMaxDisplayCount(MAX_DISPLAY_COUNT);
    modifier_->SetRealItemCount(ITEM_COUNT);
    paintMethod_->gestureState_ = GestureState::GESTURE_STATE_FOLLOW_LEFT;
    paintMethod_->turnPageRate_ = 0.5f;
    LinearVector<float> itemHalfSizes = { 2.0f, 2.0f, 4.0f, 4.0f };
    paintMethod_->UpdateNormalIndicator(itemHalfSizes, paintWrapper_.GetRawPtr());
    // the modifier received the gesture state and turn page rate
    EXPECT_EQ(paintMethod_->gestureState_, GestureState::GESTURE_STATE_FOLLOW_LEFT);
}

/**
 * @tc.name: AnalysisIndexRange001
 * @tc.desc: Test AnalysisIndexRange for the first, middle and last page positions.
 * @tc.type: FUNC
 */
HWTEST_F(OverlengthDotIndicatorPaintMethodTestNg, AnalysisIndexRange001, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<OverlengthDotIndicatorModifier>();
    auto paintMethod = AceType::MakeRefPtr<OverlengthDotIndicatorPaintMethod>(modifier);
    paintMethod->realItemCount_ = ITEM_COUNT;
    int32_t nposStation = 0;
    paintMethod->currentIndex_ = 0;
    paintMethod->AnalysisIndexRange(nposStation);
    EXPECT_EQ(nposStation, 1);

    paintMethod->currentIndex_ = 4;
    paintMethod->AnalysisIndexRange(nposStation);
    EXPECT_EQ(nposStation, 2);

    paintMethod->currentIndex_ = ITEM_COUNT - 1;
    paintMethod->AnalysisIndexRange(nposStation);
    EXPECT_EQ(nposStation, 3);
}
} // namespace OHOS::Ace::NG
