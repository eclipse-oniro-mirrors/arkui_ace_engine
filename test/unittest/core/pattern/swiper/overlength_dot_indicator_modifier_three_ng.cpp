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

#include "core/components_ng/pattern/swiper_indicator/dot_indicator/overlength_dot_indicator_modifier.h"
#include "core/components_ng/pattern/swiper_indicator/indicator_common/indicator_pattern.h"
#include "core/components_ng/pattern/swiper_indicator/indicator_common/swiper_indicator_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t MAX_DISPLAY_COUNT = 7;
constexpr int32_t REAL_ITEM_COUNT = 10;
constexpr int32_t OUT_OF_RANGE_PAGE = 20;
constexpr float CENTER_Y = 20.0f;

LinearVector<float> MakeHalfSizes()
{
    // { itemHalfWidth, itemHalfHeight, selectedItemHalfWidth, selectedItemHalfHeight }
    return { 2.0f, 2.0f, 4.0f, 4.0f };
}

RefPtr<FrameNode> CreateIndicatorHost()
{
    auto host = FrameNode::CreateFrameNode(
        V2::SWIPER_INDICATOR_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<IndicatorPattern>());
    return host;
}
} // namespace

class SwiperIndicatorTestThreeNg : public SwiperTestNg {
public:
};

/**
 * @tc.name: GetSelectedSlot001
 * @tc.desc: Test GetSelectedSlot when maxDisplayCount is not positive.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSelectedSlot001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = 0;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentIndex_ = 2;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    EXPECT_EQ(modifier.GetSelectedSlot(), 0);
}

/**
 * @tc.name: GetSelectedSlot002
 * @tc.desc: Test GetSelectedSlot when realItemCount is not positive.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSelectedSlot002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = 0;
    modifier.currentIndex_ = 2;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    EXPECT_EQ(modifier.GetSelectedSlot(), 0);
}

/**
 * @tc.name: GetSelectedSlot003
 * @tc.desc: Test GetSelectedSlot for LEFT_NORMAL_RIGHT_FADEOUT: page is clamped to
 *           [0, maxDisplayCount - 4].
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSelectedSlot003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;

    modifier.currentIndex_ = 1;
    EXPECT_EQ(modifier.GetSelectedSlot(), 1);

    modifier.currentIndex_ = OUT_OF_RANGE_PAGE; // clamped to maxDisplayCount - 1 - THIRD(2)
    EXPECT_EQ(modifier.GetSelectedSlot(), MAX_DISPLAY_COUNT - 3);

    modifier.currentIndex_ = -1; // clamped to 0
    EXPECT_EQ(modifier.GetSelectedSlot(), 0);
}

/**
 * @tc.name: GetSelectedSlot004
 * @tc.desc: Test GetSelectedSlot for LEFT_FADEOUT_RIGHT_FADEOUT: always the stable
 *           middle slot maxDisplayCount - 3.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSelectedSlot004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentIndex_ = 3;
    modifier.currentOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    EXPECT_EQ(modifier.GetSelectedSlot(), MAX_DISPLAY_COUNT - 3);
}

/**
 * @tc.name: GetSelectedSlot005
 * @tc.desc: Test GetSelectedSlot for LEFT_FADEOUT_RIGHT_NORMAL: last page selects the
 *           last slot, second to last page the maxDisplayCount - 3 slot, other middle
 *           pages the stable slot.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSelectedSlot005, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_NORMAL;

    modifier.currentIndex_ = REAL_ITEM_COUNT - 1; // last page
    EXPECT_EQ(modifier.GetSelectedSlot(), MAX_DISPLAY_COUNT - 1);

    modifier.currentIndex_ = REAL_ITEM_COUNT - 1 - 1; // realItemCount - 1 - SECOND_POINT_INDEX
    EXPECT_EQ(modifier.GetSelectedSlot(), MAX_DISPLAY_COUNT - 2);

    modifier.currentIndex_ = REAL_ITEM_COUNT - 4; // any other middle page
    EXPECT_EQ(modifier.GetSelectedSlot(), MAX_DISPLAY_COUNT - 3);
}

/**
 * @tc.name: GetVisualSelectedSlot001
 * @tc.desc: Test GetVisualSelectedSlot when not dragging and the start pair is not
 *           in use: returns currentSelectedIndex.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetVisualSelectedSlot001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isDraggingIndicator_ = false;
    modifier.currentIndex_ = 2;
    modifier.animationStartIndex_ = 2;
    modifier.currentSelectedIndex_ = 3;
    modifier.animationStartSelectedIndex_ = 5;
    modifier.targetSelectedIndex_ = 4;
    EXPECT_EQ(modifier.GetVisualSelectedSlot(), 3);
}

/**
 * @tc.name: GetVisualSelectedSlot002
 * @tc.desc: Test GetVisualSelectedSlot when the start pair is in use: returns
 *           animationStartSelectedIndex.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetVisualSelectedSlot002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isDraggingIndicator_ = false;
    modifier.currentIndex_ = 5;
    modifier.animationStartIndex_ = 3;
    modifier.currentSelectedIndex_ = 4;
    modifier.animationStartSelectedIndex_ = 4; // same as currentSelectedIndex
    modifier.targetSelectedIndex_ = 4;
    EXPECT_EQ(modifier.GetVisualSelectedSlot(), 4);
}

/**
 * @tc.name: GetVisualSelectedSlot003
 * @tc.desc: Test GetVisualSelectedSlot when not dragging, start pair not in use and
 *           current/animation start indexes differ with a different selected index.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetVisualSelectedSlot003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isDraggingIndicator_ = false;
    modifier.currentIndex_ = 5;
    modifier.animationStartIndex_ = 3;
    modifier.currentSelectedIndex_ = 6;
    modifier.animationStartSelectedIndex_ = 4;
    modifier.targetSelectedIndex_ = 4;
    EXPECT_EQ(modifier.GetVisualSelectedSlot(), 6);
}

/**
 * @tc.name: GetVisualSelectedSlot004
 * @tc.desc: Test GetVisualSelectedSlot while dragging with target equal to current.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetVisualSelectedSlot004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isDraggingIndicator_ = true;
    modifier.currentSelectedIndex_ = 2;
    modifier.targetSelectedIndex_ = 2;
    EXPECT_EQ(modifier.GetVisualSelectedSlot(), 2);
}

/**
 * @tc.name: GetVisualSelectedSlot005
 * @tc.desc: Test GetVisualSelectedSlot while dragging with a different target index.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetVisualSelectedSlot005, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isDraggingIndicator_ = true;
    modifier.currentSelectedIndex_ = 2;
    modifier.targetSelectedIndex_ = 5;
    EXPECT_EQ(modifier.GetVisualSelectedSlot(), 5);
}

/**
 * @tc.name: GetVisibleAnimationStartCenterXOrCurrent001
 * @tc.desc: Test GetVisibleAnimationStartCenterXOrCurrent with an empty animation
 *           start vector: falls back to the black point centers.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetVisibleAnimationStartCenterXOrCurrent001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.vectorBlackPointCenterX_->Set(LinearVector<float>({ 1.0f, 2.0f, 3.0f }));
    auto result = modifier.GetVisibleAnimationStartCenterXOrCurrent();
    ASSERT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], 1.0f);
    EXPECT_EQ(result[1], 2.0f);
    EXPECT_EQ(result[2], 3.0f);
}

/**
 * @tc.name: GetVisibleAnimationStartCenterXOrCurrent002
 * @tc.desc: Test GetVisibleAnimationStartCenterXOrCurrent with a non-empty animation
 *           start vector: returns the animation start vector.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetVisibleAnimationStartCenterXOrCurrent002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.SetAnimationStartCenterX(LinearVector<float>({ 7.0f, 8.0f }));
    auto result = modifier.GetVisibleAnimationStartCenterXOrCurrent();
    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0], 7.0f);
    EXPECT_EQ(result[1], 8.0f);
}

/**
 * @tc.name: CalcSlotForPage001
 * @tc.desc: Test CalcSlotForPage with a non positive maxDisplayCount.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcSlotForPage001, TestSize.Level1)
{
    EXPECT_FALSE(OverlengthDotIndicatorModifier::CalcSlotForPage(1, 0, REAL_ITEM_COUNT, 0,
        OverlongType::LEFT_NORMAL_RIGHT_FADEOUT).has_value());
}

/**
 * @tc.name: CalcSlotForPage002
 * @tc.desc: Test CalcSlotForPage with NONE overlong type and a slot in range.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcSlotForPage002, TestSize.Level1)
{
    auto slot = OverlengthDotIndicatorModifier::CalcSlotForPage(5, 0, REAL_ITEM_COUNT, MAX_DISPLAY_COUNT,
        OverlongType::NONE);
    ASSERT_TRUE(slot.has_value());
    EXPECT_EQ(slot.value(), 5);
}

/**
 * @tc.name: CalcSlotForPage003
 * @tc.desc: Test CalcSlotForPage with NONE overlong type and a slot out of range.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcSlotForPage003, TestSize.Level1)
{
    EXPECT_FALSE(OverlengthDotIndicatorModifier::CalcSlotForPage(-1, 0, REAL_ITEM_COUNT, MAX_DISPLAY_COUNT,
        OverlongType::NONE).has_value());
    EXPECT_FALSE(OverlengthDotIndicatorModifier::CalcSlotForPage(MAX_DISPLAY_COUNT, 0, REAL_ITEM_COUNT,
        MAX_DISPLAY_COUNT, OverlongType::NONE).has_value());
}

/**
 * @tc.name: CalcSlotForPage004
 * @tc.desc: Test CalcSlotForPage with a page index out of the real item range.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcSlotForPage004, TestSize.Level1)
{
    EXPECT_FALSE(OverlengthDotIndicatorModifier::CalcSlotForPage(-1, 0, REAL_ITEM_COUNT, MAX_DISPLAY_COUNT,
        OverlongType::LEFT_NORMAL_RIGHT_FADEOUT).has_value());
    EXPECT_FALSE(OverlengthDotIndicatorModifier::CalcSlotForPage(REAL_ITEM_COUNT, 0, REAL_ITEM_COUNT,
        MAX_DISPLAY_COUNT, OverlongType::LEFT_NORMAL_RIGHT_FADEOUT).has_value());
}

/**
 * @tc.name: CalcSlotForPage005
 * @tc.desc: Test CalcSlotForPage for LEFT_NORMAL_RIGHT_FADEOUT: valid slot maps
 *           directly, fade slot returns nullopt.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcSlotForPage005, TestSize.Level1)
{
    auto slot = OverlengthDotIndicatorModifier::CalcSlotForPage(0, 0, REAL_ITEM_COUNT, MAX_DISPLAY_COUNT,
        OverlongType::LEFT_NORMAL_RIGHT_FADEOUT);
    ASSERT_TRUE(slot.has_value());
    EXPECT_EQ(slot.value(), 0);

    // current 0 -> stable slot 0; page 5 -> slot 5 -> right fade slot (>= max - 2)
    EXPECT_FALSE(OverlengthDotIndicatorModifier::CalcSlotForPage(5, 0, REAL_ITEM_COUNT, MAX_DISPLAY_COUNT,
        OverlongType::LEFT_NORMAL_RIGHT_FADEOUT).has_value());
}

/**
 * @tc.name: CalcSlotForPage006
 * @tc.desc: Test CalcSlotForPage for LEFT_FADEOUT_RIGHT_FADEOUT: valid middle slot
 *           and fade slots on both edges.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcSlotForPage006, TestSize.Level1)
{
    // current 5 -> stable slot 4; page 4 -> slot 3 (valid middle slot)
    auto slot = OverlengthDotIndicatorModifier::CalcSlotForPage(4, 5, REAL_ITEM_COUNT, MAX_DISPLAY_COUNT,
        OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT);
    ASSERT_TRUE(slot.has_value());
    EXPECT_EQ(slot.value(), 3);

    // page 1 -> slot 0 -> left fade slot (<= SECOND_POINT_INDEX)
    EXPECT_FALSE(OverlengthDotIndicatorModifier::CalcSlotForPage(1, 5, REAL_ITEM_COUNT, MAX_DISPLAY_COUNT,
        OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT).has_value());
    // page 6 -> slot 5 -> right fade slot (>= maxDisplayCount - SECOND_POINT_INDEX - 1)
    EXPECT_FALSE(OverlengthDotIndicatorModifier::CalcSlotForPage(6, 5, REAL_ITEM_COUNT, MAX_DISPLAY_COUNT,
        OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT).has_value());
}

/**
 * @tc.name: CalcSlotForPage007
 * @tc.desc: Test CalcSlotForPage for LEFT_FADEOUT_RIGHT_NORMAL: valid middle slot
 *           and left fade slot.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcSlotForPage007, TestSize.Level1)
{
    // current 5 -> stable slot 4; page 5 -> slot 4 (valid)
    auto slot = OverlengthDotIndicatorModifier::CalcSlotForPage(5, 5, REAL_ITEM_COUNT, MAX_DISPLAY_COUNT,
        OverlongType::LEFT_FADEOUT_RIGHT_NORMAL);
    ASSERT_TRUE(slot.has_value());
    EXPECT_EQ(slot.value(), 4);

    // page 2 -> slot 1 -> left fade slot (<= SECOND_POINT_INDEX)
    EXPECT_FALSE(OverlengthDotIndicatorModifier::CalcSlotForPage(2, 5, REAL_ITEM_COUNT, MAX_DISPLAY_COUNT,
        OverlongType::LEFT_FADEOUT_RIGHT_NORMAL).has_value());
}

/**
 * @tc.name: GetSlotForPage001
 * @tc.desc: Test GetSlotForPage with NONE overlong type delegating to CalcSlotForPage.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSlotForPage001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.currentOverlongType_ = OverlongType::NONE;
    modifier.currentIndex_ = 0;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    auto slot = modifier.GetSlotForPage(5);
    ASSERT_TRUE(slot.has_value());
    EXPECT_EQ(slot.value(), 5);
}

/**
 * @tc.name: GetSlotForPage002
 * @tc.desc: Test GetSlotForPage with a page index out of the real item range.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSlotForPage002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.currentIndex_ = 0;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    EXPECT_FALSE(modifier.GetSlotForPage(-1).has_value());
    EXPECT_FALSE(modifier.GetSlotForPage(REAL_ITEM_COUNT).has_value());
}

/**
 * @tc.name: GetSlotForPage003
 * @tc.desc: Test GetSlotForPage anchored on the animation start pair when the page
 *           is currently turning.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSlotForPage003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.currentIndex_ = 5;
    modifier.animationStartIndex_ = 3;
    modifier.currentSelectedIndex_ = 4;
    modifier.animationStartSelectedIndex_ = 4;
    modifier.targetSelectedIndex_ = 4;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    // slot = 3 - 3 (page - pageAnchor) + 4 (selectedSlotAnchor) = 4
    auto slot = modifier.GetSlotForPage(3);
    ASSERT_TRUE(slot.has_value());
    EXPECT_EQ(slot.value(), 4);
}

/**
 * @tc.name: GetSlotForPage004
 * @tc.desc: Test GetSlotForPage anchored on the target selected slot while the
 *           selected index is animating.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSlotForPage004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.currentIndex_ = 3;
    modifier.animationStartIndex_ = 3;
    modifier.currentSelectedIndex_ = 3;
    modifier.animationStartSelectedIndex_ = 3;
    modifier.targetSelectedIndex_ = 2;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    // slot = 1 - 3 + 2 = 0
    auto slot = modifier.GetSlotForPage(1);
    ASSERT_TRUE(slot.has_value());
    EXPECT_EQ(slot.value(), 0);
}

/**
 * @tc.name: GetSlotForPage005
 * @tc.desc: Test GetSlotForPage returning nullopt for a fade slot.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSlotForPage005, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.currentIndex_ = 2;
    modifier.animationStartIndex_ = 2;
    modifier.currentSelectedIndex_ = 2;
    modifier.animationStartSelectedIndex_ = 2;
    modifier.targetSelectedIndex_ = 2;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    // slot = 5 - 2 + 2 = 5 -> right fade slot for LEFT_NORMAL_RIGHT_FADEOUT
    EXPECT_FALSE(modifier.GetSlotForPage(5).has_value());
}

/**
 * @tc.name: GetSlotForPage006
 * @tc.desc: Test GetSlotForPage returning nullopt while the overlong type is
 *           switching to a type whose slots will fade.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSlotForPage006, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.targetOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_NORMAL;
    modifier.keepStatus_ = false;
    modifier.currentIndex_ = 2;
    modifier.animationStartIndex_ = 2;
    modifier.currentSelectedIndex_ = 2;
    modifier.animationStartSelectedIndex_ = 2;
    modifier.targetSelectedIndex_ = 2;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    // slot = 2 - 2 + 2 = 2 valid for the current type, but will fade after the switch
    EXPECT_FALSE(modifier.GetSlotForPage(2).has_value());
}

/**
 * @tc.name: GetSlotForPage007
 * @tc.desc: Test GetSlotForPage returning nullopt for a move fade slot while
 *           LEFT_FADEOUT_RIGHT_FADEOUT points move.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSlotForPage007, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.currentOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    modifier.targetOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    modifier.moveDirection_ = OverlongIndicatorMove::MOVE_BACKWARD;
    modifier.currentIndex_ = 2;
    modifier.animationStartIndex_ = 2;
    modifier.currentSelectedIndex_ = 3;
    modifier.animationStartSelectedIndex_ = 3;
    modifier.targetSelectedIndex_ = 3;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    // slot = 1 - 2 + 3 = 2 -> move fade slot (MOVE_BACKWARD fades slots <= 2)
    EXPECT_FALSE(modifier.GetSlotForPage(1).has_value());
}

/**
 * @tc.name: GetSlotForPage008
 * @tc.desc: Test GetSlotForPage returning the slot for a stable page.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetSlotForPage008, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.targetOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.currentIndex_ = 2;
    modifier.animationStartIndex_ = 2;
    modifier.currentSelectedIndex_ = 2;
    modifier.animationStartSelectedIndex_ = 2;
    modifier.targetSelectedIndex_ = 2;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    auto slot = modifier.GetSlotForPage(3);
    ASSERT_TRUE(slot.has_value());
    EXPECT_EQ(slot.value(), 3);
}

/**
 * @tc.name: GetActiveCustomIconWrappers001
 * @tc.desc: Test GetActiveCustomIconWrappers without a host.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetActiveCustomIconWrappers001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    EXPECT_TRUE(modifier.GetActiveCustomIconWrappers().empty());
}

/**
 * @tc.name: GetActiveCustomIconWrappers002
 * @tc.desc: Test GetActiveCustomIconWrappers with a host that has no indicator pattern.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetActiveCustomIconWrappers002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    auto host = FrameNode::CreateFrameNode("host", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    modifier.SetIndicatorHost(host);
    EXPECT_TRUE(modifier.GetActiveCustomIconWrappers().empty());
}

/**
 * @tc.name: GetActiveCustomIconWrappers003
 * @tc.desc: Test GetActiveCustomIconWrappers with no active custom icon infos.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetActiveCustomIconWrappers003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    auto host = CreateIndicatorHost();
    modifier.SetIndicatorHost(host);
    EXPECT_TRUE(modifier.GetActiveCustomIconWrappers().empty());
}

/**
 * @tc.name: GetActiveCustomIconWrappers004
 * @tc.desc: Test GetActiveCustomIconWrappers matching active infos to wrapper child
 *           nodes; unknown wrapper ids and non frame nodes are skipped.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetActiveCustomIconWrappers004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    auto host = CreateIndicatorHost();
    auto indicatorPattern = host->GetPattern<SwiperIndicatorPattern>();
    ASSERT_NE(indicatorPattern, nullptr);
    auto wrapper = FrameNode::CreateFrameNode("wrapper", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    host->AddChild(wrapper);
    modifier.SetIndicatorHost(host);

    indicatorPattern->activeCustomIconInfos_.push_back({ 1, 2, wrapper->GetId() });
    indicatorPattern->activeCustomIconInfos_.push_back({ 3, 4, -1 }); // unknown wrapper id
    auto result = modifier.GetActiveCustomIconWrappers();
    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0]->GetId(), wrapper->GetId());
}

/**
 * @tc.name: IsIndicatorIconFadeInSlot001
 * @tc.desc: Test IsIndicatorIconFadeInSlot for slots inside and outside the fade in list.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, IsIndicatorIconFadeInSlot001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.SetIndicatorIconFadeInSlots({ 1, 3 });
    EXPECT_TRUE(modifier.IsIndicatorIconFadeInSlot(1));
    EXPECT_TRUE(modifier.IsIndicatorIconFadeInSlot(3));
    EXPECT_FALSE(modifier.IsIndicatorIconFadeInSlot(0));
    EXPECT_FALSE(modifier.IsIndicatorIconFadeInSlot(2));
}

/**
 * @tc.name: GetLiveCustomIconSlots001
 * @tc.desc: Test GetLiveCustomIconSlots without custom icons.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetLiveCustomIconSlots001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = false;
    EXPECT_TRUE(modifier.GetLiveCustomIconSlots().empty());
}

/**
 * @tc.name: GetLiveCustomIconSlots002
 * @tc.desc: Test GetLiveCustomIconSlots without a host pattern.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetLiveCustomIconSlots002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    EXPECT_TRUE(modifier.GetLiveCustomIconSlots().empty());
}

/**
 * @tc.name: GetLiveCustomIconSlots003
 * @tc.desc: Test GetLiveCustomIconSlots falling back to the slot index stored in the
 *           active custom icon infos (no swiper pattern to resolve the visible index).
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetLiveCustomIconSlots003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    auto host = CreateIndicatorHost();
    auto indicatorPattern = host->GetPattern<SwiperIndicatorPattern>();
    ASSERT_NE(indicatorPattern, nullptr);
    indicatorPattern->activeCustomIconInfos_.push_back({ 1, 2, 100 });
    indicatorPattern->activeCustomIconInfos_.push_back({ 4, 5, 101 });
    modifier.SetIndicatorHost(host);
    auto slots = modifier.GetLiveCustomIconSlots();
    ASSERT_EQ(slots.size(), 2);
    EXPECT_EQ(slots[0], 2);
    EXPECT_EQ(slots[1], 5);
}

/**
 * @tc.name: UpdateCustomIconOffsets001
 * @tc.desc: Test UpdateCustomIconOffsets with no custom icon: no-op.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateCustomIconOffsets001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = false;
    DotIndicatorModifier::ContentProperty contentProperty;
    modifier.UpdateCustomIconOffsets(contentProperty); // no crash
}

/**
 * @tc.name: UpdateCustomIconOffsets002
 * @tc.desc: Test UpdateCustomIconOffsets without a host: no-op.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateCustomIconOffsets002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    DotIndicatorModifier::ContentProperty contentProperty;
    modifier.UpdateCustomIconOffsets(contentProperty); // no crash
}

/**
 * @tc.name: UpdateCustomIconOffsets003
 * @tc.desc: Test UpdateCustomIconOffsets with a host without an indicator pattern.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateCustomIconOffsets003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    auto host = FrameNode::CreateFrameNode("host", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    modifier.SetIndicatorHost(host);
    DotIndicatorModifier::ContentProperty contentProperty;
    modifier.UpdateCustomIconOffsets(contentProperty); // no crash
}

/**
 * @tc.name: UpdateCustomIconOffsets004
 * @tc.desc: Test UpdateCustomIconOffsets with no active wrappers: no-op.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateCustomIconOffsets004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    auto host = CreateIndicatorHost();
    modifier.SetIndicatorHost(host);
    DotIndicatorModifier::ContentProperty contentProperty;
    modifier.UpdateCustomIconOffsets(contentProperty); // no crash
}

/**
 * @tc.name: UpdateCustomIconOffsets005
 * @tc.desc: Test UpdateCustomIconOffsets skipping a slot index outside the black
 *           point vector.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateCustomIconOffsets005, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    auto host = CreateIndicatorHost();
    auto indicatorPattern = host->GetPattern<SwiperIndicatorPattern>();
    auto wrapper = FrameNode::CreateFrameNode("wrapper", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    host->AddChild(wrapper);
    indicatorPattern->activeCustomIconInfos_.push_back({ 1, 5, wrapper->GetId() }); // slot 5 out of range
    modifier.SetIndicatorHost(host);

    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f }; // size 2 only
    contentProperty.itemHalfSizes = MakeHalfSizes();
    modifier.UpdateCustomIconOffsets(contentProperty);
    EXPECT_FALSE(wrapper->GetRenderContext()->GetOffset().has_value());
}

/**
 * @tc.name: UpdateCustomIconOffsets006
 * @tc.desc: Test UpdateCustomIconOffsets on the horizontal axis with geometry based
 *           sizes: the wrapper offset is moved to the target point.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateCustomIconOffsets006, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.centerY_ = CENTER_Y;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentIndex_ = 0;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT; // selected slot 0
    auto host = CreateIndicatorHost();
    auto indicatorPattern = host->GetPattern<SwiperIndicatorPattern>();
    auto wrapper = FrameNode::CreateFrameNode("wrapper", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    host->AddChild(wrapper);
    indicatorPattern->activeCustomIconInfos_.push_back({ 1, 0, wrapper->GetId() });
    modifier.SetIndicatorHost(host);
    wrapper->GetGeometryNode()->SetFrameSize(SizeF(10.0f, 6.0f));
    wrapper->GetGeometryNode()->SetMarginFrameOffset(OffsetF(5.0f, 5.0f));

    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.vectorBlackPointCenterX = { 30.0f };
    contentProperty.itemHalfSizes = MakeHalfSizes();
    modifier.UpdateCustomIconOffsets(contentProperty);
    // iconHalfWidth = 10 * 0.5 = 5; iconHalfHeight = 6 * 0.5 = 3
    // target = (30 - 5, 20 - 3) = (25, 17); base = (5, 5) -> delta = (20, 12)
    auto offset = wrapper->GetRenderContext()->GetOffset();
    ASSERT_TRUE(offset.has_value());
    EXPECT_NEAR(offset.value().GetX().Value(), 20.0f, 0.001f);
    EXPECT_NEAR(offset.value().GetY().Value(), 12.0f, 0.001f);
}

/**
 * @tc.name: UpdateCustomIconOffsets007
 * @tc.desc: Test UpdateCustomIconOffsets on the vertical axis with swapped offsets.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateCustomIconOffsets007, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    modifier.axis_ = Axis::VERTICAL;
    modifier.centerY_ = CENTER_Y;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentIndex_ = 0;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    auto host = CreateIndicatorHost();
    auto indicatorPattern = host->GetPattern<SwiperIndicatorPattern>();
    auto wrapper = FrameNode::CreateFrameNode("wrapper", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    host->AddChild(wrapper);
    indicatorPattern->activeCustomIconInfos_.push_back({ 1, 0, wrapper->GetId() });
    modifier.SetIndicatorHost(host);
    wrapper->GetGeometryNode()->SetFrameSize(SizeF(10.0f, 6.0f));
    wrapper->GetGeometryNode()->SetMarginFrameOffset(OffsetF(5.0f, 5.0f));

    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.vectorBlackPointCenterX = { 30.0f };
    contentProperty.itemHalfSizes = MakeHalfSizes();
    modifier.UpdateCustomIconOffsets(contentProperty);
    // target = (centerY - iconHalfWidth, centerX - iconHalfHeight) = (20 - 5, 30 - 3) = (15, 27)
    // base = (5, 5) -> delta = (10, 22)
    auto offset = wrapper->GetRenderContext()->GetOffset();
    ASSERT_TRUE(offset.has_value());
    EXPECT_NEAR(offset.value().GetX().Value(), 10.0f, 0.001f);
    EXPECT_NEAR(offset.value().GetY().Value(), 22.0f, 0.001f);
}

/**
 * @tc.name: UpdateCustomIconOffsets008
 * @tc.desc: Test UpdateCustomIconOffsets skipping the initial layout: a zero base
 *           offset with a non-zero target is treated as the first layout.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateCustomIconOffsets008, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.centerY_ = CENTER_Y;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentIndex_ = 0;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    auto host = CreateIndicatorHost();
    auto indicatorPattern = host->GetPattern<SwiperIndicatorPattern>();
    auto wrapper = FrameNode::CreateFrameNode("wrapper", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    host->AddChild(wrapper);
    indicatorPattern->activeCustomIconInfos_.push_back({ 1, 0, wrapper->GetId() });
    modifier.SetIndicatorHost(host);
    // no geometry margin offset set: base offset stays (0, 0)

    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.vectorBlackPointCenterX = { 30.0f };
    contentProperty.itemHalfSizes = MakeHalfSizes();
    modifier.UpdateCustomIconOffsets(contentProperty);
    // target (25, 17) is non-zero and base is zero -> initial base offset -> skip
    EXPECT_FALSE(wrapper->GetRenderContext()->GetOffset().has_value());
}

/**
 * @tc.name: UpdateCustomIconOffsets009
 * @tc.desc: Test UpdateCustomIconOffsets using the item half sizes of the content
 *           property when the wrapper has no geometry node.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateCustomIconOffsets009, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.centerY_ = CENTER_Y;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentIndex_ = 0;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT; // selected slot 0
    auto host = CreateIndicatorHost();
    auto indicatorPattern = host->GetPattern<SwiperIndicatorPattern>();
    auto wrapper = FrameNode::CreateFrameNode("wrapper", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    host->AddChild(wrapper);
    indicatorPattern->activeCustomIconInfos_.push_back({ 1, 0, wrapper->GetId() });
    modifier.SetIndicatorHost(host);
    wrapper->geometryNode_ = nullptr; // no geometry node

    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.vectorBlackPointCenterX = { 2.0f }; // selected half width: iconHalfWidth = 2
    contentProperty.itemHalfSizes = MakeHalfSizes();
    modifier.UpdateCustomIconOffsets(contentProperty);
    // selected slot: iconHalfWidth = 4 (selected), iconHalfHeight = 4
    // target = (2 - 4, 20 - 4) = (-2, 16); base = (0, 0)
    // deltaX = -2, deltaY = 16 -> offset updated (base is zero but target non zero? both target
    // components non zero -> initial -> skipped). Use centerX so that target is zero:
    contentProperty.vectorBlackPointCenterX = { 4.0f };
    modifier.UpdateCustomIconOffsets(contentProperty);
    // target = (0, 16) -> still non-zero on Y -> skipped. centerY aligned instead:
    modifier.centerY_ = 4.0f;
    modifier.UpdateCustomIconOffsets(contentProperty);
    // target = (0, 0) -> not initial -> delta = (0, 0) -> offset set to zero
    auto offset = wrapper->GetRenderContext()->GetOffset();
    ASSERT_TRUE(offset.has_value());
    EXPECT_NEAR(offset.value().GetX().Value(), 0.0f, 0.001f);
    EXPECT_NEAR(offset.value().GetY().Value(), 0.0f, 0.001f);
    // restore the geometry node before teardown
    wrapper->geometryNode_ = AceType::MakeRefPtr<GeometryNode>();
}

/**
 * @tc.name: RequestCustomIconRefreshBeforeBlackAnimation001
 * @tc.desc: Test RequestCustomIconRefreshBeforeBlackAnimation without a custom icon.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, RequestCustomIconRefreshBeforeBlackAnimation001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = false;
    modifier.RequestCustomIconRefreshBeforeBlackAnimation(); // no crash
}

/**
 * @tc.name: RequestCustomIconRefreshBeforeBlackAnimation002
 * @tc.desc: Test RequestCustomIconRefreshBeforeBlackAnimation without a host.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, RequestCustomIconRefreshBeforeBlackAnimation002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    modifier.RequestCustomIconRefreshBeforeBlackAnimation(); // no crash
}

/**
 * @tc.name: RequestCustomIconRefreshBeforeBlackAnimation003
 * @tc.desc: Test RequestCustomIconRefreshBeforeBlackAnimation delegating to the
 *           indicator pattern refresh.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, RequestCustomIconRefreshBeforeBlackAnimation003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.hasCustomIcon_ = true;
    auto host = CreateIndicatorHost();
    modifier.SetIndicatorHost(host);
    // NeedCustomDotIndicatorLayout is false by default: refresh returns early.
    modifier.RequestCustomIconRefreshBeforeBlackAnimation(); // no crash
}

/**
 * @tc.name: PaintBackground001
 * @tc.desc: Test PaintBackground with system material: no background is drawn.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBackground001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.SetUseSystemMaterial(true);
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 100.0f, 100.0f };
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(0);
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.backgroundColor = Color::RED;
    contentProperty.itemHalfSizes = MakeHalfSizes();
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f };
    contentProperty.indicatorPadding = 12.0f;
    contentProperty.indicatorMargin = OffsetF(10.0f, 10.0f);
    modifier.PaintBackground(context, contentProperty, MAX_DISPLAY_COUNT, true);
    EXPECT_FALSE(modifier.isDrawbackground_);
}

/**
 * @tc.name: PaintBackground002
 * @tc.desc: Test PaintBackground with a transparent background color: nothing is drawn.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBackground002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 100.0f, 100.0f };
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(0);
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.backgroundColor = Color::TRANSPARENT;
    contentProperty.itemHalfSizes = MakeHalfSizes();
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f };
    contentProperty.indicatorPadding = 12.0f;
    contentProperty.indicatorMargin = OffsetF(10.0f, 10.0f);
    modifier.PaintBackground(context, contentProperty, MAX_DISPLAY_COUNT, false);
    EXPECT_FALSE(modifier.isDrawbackground_);
}

/**
 * @tc.name: PaintBackground003
 * @tc.desc: Test PaintBackground on the horizontal axis with a valid display count:
 *           the round rect background is drawn.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBackground003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 200.0f, 200.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(1);
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.backgroundColor = Color::RED;
    contentProperty.itemHalfSizes = MakeHalfSizes();
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f };
    contentProperty.indicatorPadding = 12.0f;
    contentProperty.indicatorMargin = OffsetF(10.0f, 10.0f);
    modifier.PaintBackground(context, contentProperty, MAX_DISPLAY_COUNT, false);
    EXPECT_TRUE(modifier.isDrawbackground_);
    EXPECT_EQ(modifier.backgroundStart_, modifier.rectLeft_);
    EXPECT_EQ(modifier.backgroundEnd_, modifier.rectRight_);
    EXPECT_GT(modifier.rectRight_, modifier.rectLeft_);
    EXPECT_GE(modifier.rectBottom_, modifier.rectTop_);
}

/**
 * @tc.name: PaintBackground004
 * @tc.desc: Test PaintBackground with a non positive display count and a custom size:
 *           sums are computed from the point count.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBackground004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.isCustomSize_ = true;
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 200.0f, 200.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(1);
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.backgroundColor = Color::RED;
    contentProperty.itemHalfSizes = MakeHalfSizes();
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f };
    contentProperty.indicatorPadding = 12.0f;
    contentProperty.indicatorMargin = OffsetF(10.0f, 10.0f);
    modifier.PaintBackground(context, contentProperty, 0, false);
    EXPECT_TRUE(modifier.isDrawbackground_);
    EXPECT_GT(modifier.rectRight_, modifier.rectLeft_);
}

/**
 * @tc.name: PaintBackground005
 * @tc.desc: Test PaintBackground on the vertical axis with a selected item larger than
 *           the unselected one: the rect height accounts for the selected item.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBackground005, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::VERTICAL;
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 200.0f, 200.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(1);
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.backgroundColor = Color::RED;
    contentProperty.itemHalfSizes = MakeHalfSizes(); // selected (8) larger than unselected (4)
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f };
    contentProperty.indicatorPadding = 12.0f;
    contentProperty.indicatorMargin = OffsetF(10.0f, 10.0f);
    modifier.PaintBackground(context, contentProperty, MAX_DISPLAY_COUNT, false);
    EXPECT_TRUE(modifier.isDrawbackground_);
    // vertical: background start/end follow the top/bottom of the rect
    EXPECT_EQ(modifier.backgroundStart_, modifier.rectTop_);
    EXPECT_EQ(modifier.backgroundEnd_, modifier.rectBottom_);
}

/**
 * @tc.name: GetTouchBottomCenterX001
 * @tc.desc: Test GetTouchBottomCenterX with a custom size: values pass through.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetTouchBottomCenterX001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isCustomSize_ = true;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.longPointLeftCenterX = 20.0f;
    contentProperty.longPointRightCenterX = 60.0f;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f };
    auto result = modifier.GetTouchBottomCenterX(contentProperty);
    EXPECT_EQ(result.first, 20.0f);
    EXPECT_EQ(result.second, 60.0f);
}

/**
 * @tc.name: GetTouchBottomCenterX002
 * @tc.desc: Test GetTouchBottomCenterX with an empty black point vector.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetTouchBottomCenterX002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.longPointLeftCenterX = 20.0f;
    contentProperty.longPointRightCenterX = 60.0f;
    auto result = modifier.GetTouchBottomCenterX(contentProperty);
    EXPECT_EQ(result.first, 20.0f);
    EXPECT_EQ(result.second, 60.0f);
}

/**
 * @tc.name: GetTouchBottomCenterX003
 * @tc.desc: Test GetTouchBottomCenterX when the black point vector is smaller than
 *           the display count.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetTouchBottomCenterX003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.longPointLeftCenterX = 20.0f;
    contentProperty.longPointRightCenterX = 60.0f;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f }; // size 3 < 7
    auto result = modifier.GetTouchBottomCenterX(contentProperty);
    EXPECT_EQ(result.first, 20.0f);
    EXPECT_EQ(result.second, 60.0f);
}

/**
 * @tc.name: GetTouchBottomCenterX004
 * @tc.desc: Test GetTouchBottomCenterX with the shrink animation stage on the left
 *           touch bottom: centers collapse to the first black point.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetTouchBottomCenterX004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.animationState_ = TouchBottomAnimationStage::STAGE_SHRINKT_TO_BLACK_POINT;
    modifier.currentIndex_ = REAL_ITEM_COUNT - 1; // left touch bottom
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.longPointLeftCenterX = 20.0f;
    contentProperty.longPointRightCenterX = 60.0f;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f };
    auto result = modifier.GetTouchBottomCenterX(contentProperty);
    // radius = (60 - 20) * 0.5 = 20; first point center 10
    EXPECT_EQ(result.first, 10.0f - 20.0f);
    EXPECT_EQ(result.second, 10.0f + 20.0f);
}

/**
 * @tc.name: GetTouchBottomCenterX005
 * @tc.desc: Test GetTouchBottomCenterX with the expand animation stage on the right
 *           touch bottom: centers collapse to the first black point.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetTouchBottomCenterX005, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.animationState_ = TouchBottomAnimationStage::STAGE_EXPAND_TO_LONG_POINT;
    modifier.currentIndex_ = 0; // right touch bottom
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.longPointLeftCenterX = 20.0f;
    contentProperty.longPointRightCenterX = 60.0f;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f };
    auto result = modifier.GetTouchBottomCenterX(contentProperty);
    EXPECT_EQ(result.first, 10.0f - 20.0f);
    EXPECT_EQ(result.second, 10.0f + 20.0f);
}

/**
 * @tc.name: GetTouchBottomCenterX006
 * @tc.desc: Test GetTouchBottomCenterX with the expand animation stage on the left
 *           touch bottom: centers collapse to the last black point.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetTouchBottomCenterX006, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.animationState_ = TouchBottomAnimationStage::STAGE_EXPAND_TO_LONG_POINT;
    modifier.currentIndex_ = REAL_ITEM_COUNT - 1; // left touch bottom
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.longPointLeftCenterX = 20.0f;
    contentProperty.longPointRightCenterX = 60.0f;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f };
    auto result = modifier.GetTouchBottomCenterX(contentProperty);
    // last point center 70
    EXPECT_EQ(result.first, 70.0f - 20.0f);
    EXPECT_EQ(result.second, 70.0f + 20.0f);
}

/**
 * @tc.name: GetTouchBottomCenterX007
 * @tc.desc: Test GetTouchBottomCenterX with the shrink animation stage on the right
 *           touch bottom: centers collapse to the last black point.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetTouchBottomCenterX007, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.animationState_ = TouchBottomAnimationStage::STAGE_SHRINKT_TO_BLACK_POINT;
    modifier.currentIndex_ = 0; // right touch bottom
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.longPointLeftCenterX = 20.0f;
    contentProperty.longPointRightCenterX = 60.0f;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f };
    auto result = modifier.GetTouchBottomCenterX(contentProperty);
    EXPECT_EQ(result.first, 70.0f - 20.0f);
    EXPECT_EQ(result.second, 70.0f + 20.0f);
}

/**
 * @tc.name: GetTouchBottomCenterX008
 * @tc.desc: Test GetTouchBottomCenterX in right-to-left mode: the current index is
 *           mirrored before the touch bottom check.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, GetTouchBottomCenterX008, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.isHorizontalAndRTL_ = true;
    modifier.animationState_ = TouchBottomAnimationStage::STAGE_SHRINKT_TO_BLACK_POINT;
    modifier.currentIndex_ = 0; // mirrored to realItemCount - 1 -> left touch bottom
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.longPointLeftCenterX = 20.0f;
    contentProperty.longPointRightCenterX = 60.0f;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f };
    auto result = modifier.GetTouchBottomCenterX(contentProperty);
    EXPECT_EQ(result.first, 10.0f - 20.0f);
    EXPECT_EQ(result.second, 10.0f + 20.0f);
}

/**
 * @tc.name: PaintContent001
 * @tc.desc: Test PaintContent with a custom icon at the selected slot: no selected
 *           indicator is drawn.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintContent001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.currentSelectedIndex_ = 2;
    modifier.targetSelectedIndex_ = 2;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.SetCustomIconIndexes({ 2 });
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 100.0f, 100.0f };
    DotIndicatorModifier::ContentProperty contentProperty; // no black points
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(0);
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(0);
    modifier.PaintContent(context, contentProperty); // early return on the custom icon
}

/**
 * @tc.name: PaintContent002
 * @tc.desc: Test PaintContent drawing the selected indicator with the long point
 *           clamped to the background region.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintContent002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.currentSelectedIndex_ = 2;
    modifier.targetSelectedIndex_ = 2;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.centerY_ = CENTER_Y;
    modifier.rectLeft_ = 0.0f;
    modifier.rectRight_ = 100.0f;
    modifier.rectTop_ = 0.0f;
    modifier.rectBottom_ = 50.0f;
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 100.0f, 100.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(AtLeast(1));
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.longPointLeftCenterX = 30.0f;
    contentProperty.longPointRightCenterX = 34.0f;
    contentProperty.longPointDilateRatio = 1.0f;
    contentProperty.itemHalfSizes = MakeHalfSizes();
    modifier.PaintContent(context, contentProperty);
}

/**
 * @tc.name: PaintContent003
 * @tc.desc: Test PaintContent mirroring the selected slot in right-to-left mode.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintContent003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.isHorizontalAndRTL_ = true;
    modifier.currentSelectedIndex_ = 2;
    modifier.targetSelectedIndex_ = 2;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.SetCustomIconIndexes({ MAX_DISPLAY_COUNT - 1 - 2 }); // mirrored slot 2
    modifier.centerY_ = CENTER_Y;
    modifier.rectLeft_ = 0.0f;
    modifier.rectRight_ = 100.0f;
    modifier.rectTop_ = 0.0f;
    modifier.rectBottom_ = 50.0f;
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 100.0f, 100.0f };
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(0);
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(0);
    DotIndicatorModifier::ContentProperty contentProperty; // no black points
    modifier.PaintContent(context, contentProperty); // early return on the mirrored custom icon
}

/**
 * @tc.name: PaintBlackPoint001
 * @tc.desc: Test PaintBlackPoint breaking the loop when the width vector is shorter
 *           than the black point vector.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBlackPoint001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.centerY_ = CENTER_Y;
    modifier.isDrawbackground_ = false;
    modifier.isCustomSize_ = true;
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 100.0f, 100.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(1);
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f };
    contentProperty.unselectedIndicatorWidth = { 4.0f }; // shorter than centers
    contentProperty.unselectedIndicatorHeight = { 4.0f };
    modifier.PaintBlackPoint(context, contentProperty);
}

/**
 * @tc.name: PaintBlackPoint002
 * @tc.desc: Test PaintBlackPoint skipping a slot occupied by a custom icon that is
 *           not fading in.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBlackPoint002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.centerY_ = CENTER_Y;
    modifier.isDrawbackground_ = false;
    modifier.isCustomSize_ = true;
    modifier.hasCustomIcon_ = true;
    auto host = CreateIndicatorHost();
    auto indicatorPattern = host->GetPattern<SwiperIndicatorPattern>();
    indicatorPattern->activeCustomIconInfos_.push_back({ 1, 0, 100 }); // live icon at slot 0
    modifier.SetIndicatorHost(host);
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 100.0f, 100.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(1); // only the second point is drawn
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f };
    contentProperty.unselectedIndicatorWidth = { 4.0f, 4.0f };
    contentProperty.unselectedIndicatorHeight = { 4.0f, 4.0f };
    modifier.PaintBlackPoint(context, contentProperty);
}

/**
 * @tc.name: PaintBlackPoint003
 * @tc.desc: Test PaintBlackPoint blending the first and new point opacity while the
 *           points move backward.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBlackPoint003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.centerY_ = CENTER_Y;
    modifier.isDrawbackground_ = false;
    modifier.isCustomSize_ = true;
    modifier.moveDirection_ = OverlongIndicatorMove::MOVE_BACKWARD;
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 100.0f, 100.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(3);
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f };
    contentProperty.unselectedIndicatorWidth = { 4.0f, 4.0f, 4.0f };
    contentProperty.unselectedIndicatorHeight = { 4.0f, 4.0f, 4.0f };
    contentProperty.firstPointOpacity = 255;
    contentProperty.newPointOpacity = 0;
    modifier.PaintBlackPoint(context, contentProperty);
}

/**
 * @tc.name: PaintBlackPoint004
 * @tc.desc: Test PaintBlackPoint blending the first point while moving forward and
 *           the new point on the last slot.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBlackPoint004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.centerY_ = CENTER_Y;
    modifier.isDrawbackground_ = false;
    modifier.isCustomSize_ = true;
    modifier.moveDirection_ = OverlongIndicatorMove::MOVE_FORWARD;
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 100.0f, 100.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(3);
    DotIndicatorModifier::ContentProperty contentProperty;
    // totalCount - 2 == 1 is the first point while moving forward
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f, 30.0f };
    contentProperty.unselectedIndicatorWidth = { 4.0f, 4.0f, 4.0f };
    contentProperty.unselectedIndicatorHeight = { 4.0f, 4.0f, 4.0f };
    contentProperty.firstPointOpacity = 255;
    contentProperty.newPointOpacity = 0;
    modifier.PaintBlackPoint(context, contentProperty);
}

/**
 * @tc.name: PaintBlackPoint005
 * @tc.desc: Test PaintBlackPoint skipping points that fall outside the drawn
 *           background region.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBlackPoint005, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.centerY_ = CENTER_Y;
    modifier.isDrawbackground_ = true;
    modifier.isCustomSize_ = true;
    modifier.backgroundStart_ = 100.0f;
    modifier.backgroundEnd_ = 110.0f;
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 200.0f, 200.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(0);
    DotIndicatorModifier::ContentProperty contentProperty;
    // both points fall outside the background region [100, 110]
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f };
    contentProperty.unselectedIndicatorWidth = { 4.0f, 4.0f };
    contentProperty.unselectedIndicatorHeight = { 4.0f, 4.0f };
    modifier.PaintBlackPoint(context, contentProperty);
}

/**
 * @tc.name: PaintBlackPoint006
 * @tc.desc: Test PaintBlackPoint blending the icon fade-in opacity on a fade slot
 *           occupied by a custom icon.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintBlackPoint006, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.centerY_ = CENTER_Y;
    modifier.isDrawbackground_ = false;
    modifier.isCustomSize_ = true;
    modifier.hasCustomIcon_ = true;
    modifier.SetIndicatorIconFadeInSlots({ 1 });
    modifier.SetIndicatorIconOpacity(0.5f);
    auto host = CreateIndicatorHost();
    auto indicatorPattern = host->GetPattern<SwiperIndicatorPattern>();
    indicatorPattern->activeCustomIconInfos_.push_back({ 1, 1, 100 }); // live icon at slot 1
    modifier.SetIndicatorHost(host);
    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 100.0f, 100.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(2); // fade slot is still drawn blended
    DotIndicatorModifier::ContentProperty contentProperty;
    contentProperty.vectorBlackPointCenterX = { 10.0f, 20.0f };
    contentProperty.unselectedIndicatorWidth = { 4.0f, 4.0f };
    contentProperty.unselectedIndicatorHeight = { 4.0f, 4.0f };
    modifier.PaintBlackPoint(context, contentProperty);
}

/**
 * @tc.name: PaintUnselectedIndicator001
 * @tc.desc: Test PaintUnselectedIndicator with a width larger than the height and a
 *           custom size: a round rect is drawn with the height as radius.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintUnselectedIndicator001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.isCustomSize_ = true;
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(1);
    modifier.PaintUnselectedIndicator(canvas, OffsetF(30.0f, 20.0f), 6.0f, 4.0f, LinearColor(Color::BLACK));
}

/**
 * @tc.name: PaintUnselectedIndicator002
 * @tc.desc: Test PaintUnselectedIndicator with a height larger than the width: a
 *           round rect is drawn with the width as radius.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintUnselectedIndicator002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.isCustomSize_ = true;
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(1);
    modifier.PaintUnselectedIndicator(canvas, OffsetF(30.0f, 20.0f), 4.0f, 6.0f, LinearColor(Color::BLACK));
}

/**
 * @tc.name: PaintUnselectedIndicator003
 * @tc.desc: Test PaintUnselectedIndicator with an equal width and height and a
 *           custom size: a circle is drawn.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintUnselectedIndicator003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.isCustomSize_ = true;
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(1);
    modifier.PaintUnselectedIndicator(canvas, OffsetF(30.0f, 20.0f), 4.0f, 4.0f, LinearColor(Color::BLACK));
}

/**
 * @tc.name: PaintUnselectedIndicator004
 * @tc.desc: Test PaintUnselectedIndicator without a custom size: the point is drawn
 *           as a round rect even for equal sizes.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, PaintUnselectedIndicator004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.isCustomSize_ = false;
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(1);
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(0);
    modifier.PaintUnselectedIndicator(canvas, OffsetF(30.0f, 20.0f), 4.0f, 4.0f, LinearColor(Color::BLACK));
}

/**
 * @tc.name: OnDraw001
 * @tc.desc: Test onDraw running the full pipeline with the modifier properties set:
 *           the background and the points are drawn and the background flag resets.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, OnDraw001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentIndex_ = 0;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.currentSelectedIndex_ = 0;
    modifier.targetSelectedIndex_ = 0;
    modifier.centerY_ = CENTER_Y;
    modifier.rectLeft_ = 0.0f;
    modifier.rectRight_ = 100.0f;
    modifier.rectTop_ = 0.0f;
    modifier.rectBottom_ = 50.0f;
    modifier.backgroundColor_->Set(LinearColor(Color::RED));
    modifier.unselectedIndicatorWidth_->Set(LinearVector<float>({ 4.0f, 4.0f, 4.0f }));
    modifier.unselectedIndicatorHeight_->Set(LinearVector<float>({ 4.0f, 4.0f, 4.0f }));
    modifier.vectorBlackPointCenterX_->Set(LinearVector<float>({ 10.0f, 20.0f, 30.0f }));
    modifier.longPointLeftCenterX_->Set(10.0f);
    modifier.longPointRightCenterX_->Set(14.0f);
    modifier.itemHalfSizes_->Set(MakeHalfSizes());
    modifier.indicatorPadding_->Set(12.0f);
    modifier.indicatorMargin_->Set(OffsetF(10.0f, 10.0f));

    Testing::MockCanvas canvas;
    DrawingContext context { canvas, 200.0f, 200.0f };
    EXPECT_CALL(canvas, AttachBrush(_)).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(ReturnRef(canvas));
    EXPECT_CALL(canvas, DrawRoundRect(_)).Times(AtLeast(1));
    EXPECT_CALL(canvas, DrawCircle(_, _)).Times(0);
    modifier.onDraw(context);
    EXPECT_FALSE(modifier.isDrawbackground_); // reset at the end of onDraw
}

/**
 * @tc.name: UpdateNormalPaintProperty001
 * @tc.desc: Test UpdateNormalPaintProperty with the indicator mask enabled: the
 *           pressed theme color is applied as the background.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateNormalPaintProperty001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentIndex_ = 0;
    modifier.animationStartIndex_ = 0;
    modifier.animationEndIndex_ = 0;
    modifier.currentSelectedIndex_ = 0;
    modifier.animationStartSelectedIndex_ = 0;
    modifier.targetSelectedIndex_ = 0;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.targetOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.indicatorMask_ = true;
    modifier.UpdateNormalPaintProperty(OffsetF(10.0f, 10.0f), MakeHalfSizes(), { 10.0f, 20.0f });
    auto theme = modifier.GetSwiperIndicatorTheme();
    ASSERT_NE(theme, nullptr);
    EXPECT_EQ(modifier.backgroundColor_->Get().GetAlpha(), theme->GetPressedColor().GetAlpha());
}

/**
 * @tc.name: UpdateNormalPaintProperty002
 * @tc.desc: Test UpdateNormalPaintProperty with the indicator mask disabled: the
 *           background color is fully transparent.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateNormalPaintProperty002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentIndex_ = 0;
    modifier.animationStartIndex_ = 0;
    modifier.animationEndIndex_ = 0;
    modifier.currentSelectedIndex_ = 0;
    modifier.animationStartSelectedIndex_ = 0;
    modifier.targetSelectedIndex_ = 0;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.targetOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.indicatorMask_ = false;
    modifier.UpdateNormalPaintProperty(OffsetF(10.0f, 10.0f), MakeHalfSizes(), { 10.0f, 20.0f });
    EXPECT_EQ(modifier.backgroundColor_->Get().GetAlpha(), 0); // hover color with opacity 0
}

/**
 * @tc.name: UpdatePressPaintProperty001
 * @tc.desc: Test UpdatePressPaintProperty: the pressed theme color is applied as the
 *           background.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdatePressPaintProperty001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.axis_ = Axis::HORIZONTAL;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentIndex_ = 0;
    modifier.animationStartIndex_ = 0;
    modifier.animationEndIndex_ = 0;
    modifier.currentSelectedIndex_ = 0;
    modifier.animationStartSelectedIndex_ = 0;
    modifier.targetSelectedIndex_ = 0;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.targetOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    auto itemHalfSizes = MakeHalfSizes();
    modifier.UpdatePressPaintProperty(itemHalfSizes, LinearVector<float>({ 10.0f, 20.0f }), { 10.0f, 20.0f });
    auto theme = modifier.GetSwiperIndicatorTheme();
    ASSERT_NE(theme, nullptr);
    EXPECT_EQ(modifier.backgroundColor_->Get().GetAlpha(), theme->GetPressedColor().GetAlpha());
}

/**
 * @tc.name: UpdateUnselectedCenterXOnDrag001
 * @tc.desc: Test UpdateUnselectedCenterXOnDrag with a non follow gesture state:
 *           vectors stay unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateUnselectedCenterXOnDrag001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.gestureState_ = GestureState::GESTURE_STATE_INIT;
    modifier.animationStartIndicatorWidth_ = { 1.0f, 1.0f };
    modifier.animationEndIndicatorWidth_ = { 2.0f, 4.0f };
    modifier.UpdateUnselectedCenterXOnDrag();
    EXPECT_EQ(modifier.animationEndIndicatorWidth_[0], 2.0f);
    EXPECT_EQ(modifier.animationEndIndicatorWidth_[1], 4.0f);
}

/**
 * @tc.name: UpdateUnselectedCenterXOnDrag002
 * @tc.desc: Test UpdateUnselectedCenterXOnDrag while the overlong type is switching:
 *           the move rate of the all move curve is applied.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateUnselectedCenterXOnDrag002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.gestureState_ = GestureState::GESTURE_STATE_FOLLOW_LEFT;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.targetOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    modifier.animationStartIndicatorWidth_ = { 1.0f, 1.0f };
    modifier.animationEndIndicatorWidth_ = { 2.0f, 4.0f };
    modifier.animationStartIndicatorHeight_ = { 1.0f, 1.0f };
    modifier.animationEndIndicatorHeight_ = { 2.0f, 4.0f };
    modifier.animationStartCenterX_ = { 10.0f, 20.0f };
    modifier.animationEndCenterX_ = { 12.0f, 24.0f };
    modifier.turnPageRate_ = 0.5f;
    modifier.blackPointCenterMoveRate_ = 0.25f;
    modifier.UpdateUnselectedCenterXOnDrag();
    // move rate resolves to the all move curve rate (not the stored 0.25f)
    EXPECT_NE(modifier.animationEndIndicatorWidth_[0], 2.0f);
    EXPECT_NE(modifier.animationEndCenterX_[0], 12.0f);
    EXPECT_EQ(modifier.animationEndIndicatorWidth_.size(), 2);
    EXPECT_EQ(modifier.animationEndCenterX_.size(), 2);
}

/**
 * @tc.name: UpdateUnselectedCenterXOnDrag003
 * @tc.desc: Test UpdateUnselectedCenterXOnDrag with the same target while following
 *           left without dragging: the stored move rate is inverted.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateUnselectedCenterXOnDrag003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.gestureState_ = GestureState::GESTURE_STATE_FOLLOW_LEFT;
    modifier.touchBottomTypeLoop_ = TouchBottomTypeLoop::TOUCH_BOTTOM_TYPE_LOOP_NONE;
    modifier.isDraggingIndicator_ = false;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.targetOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.currentSelectedIndex_ = 1;
    modifier.targetSelectedIndex_ = 2;
    modifier.blackPointCenterMoveRate_ = 0.0f; // inverted to 1.0f: ends stay unchanged
    modifier.animationStartIndicatorWidth_ = { 1.0f };
    modifier.animationEndIndicatorWidth_ = { 5.0f };
    modifier.UpdateUnselectedCenterXOnDrag();
    // start + (end - start) * 1.0f == end
    EXPECT_EQ(modifier.animationEndIndicatorWidth_[0], 5.0f);
}

/**
 * @tc.name: UpdateUnselectedCenterXOnDrag004
 * @tc.desc: Test UpdateUnselectedCenterXOnDrag following right with a stored move
 *           rate applied directly.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, UpdateUnselectedCenterXOnDrag004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.gestureState_ = GestureState::GESTURE_STATE_FOLLOW_RIGHT;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.targetOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.currentSelectedIndex_ = 1;
    modifier.targetSelectedIndex_ = 2;
    modifier.blackPointCenterMoveRate_ = 0.5f;
    modifier.animationStartIndicatorWidth_ = { 1.0f };
    modifier.animationEndIndicatorWidth_ = { 5.0f };
    modifier.UpdateUnselectedCenterXOnDrag();
    EXPECT_EQ(modifier.animationEndIndicatorWidth_[0], 3.0f); // 1 + (5 - 1) * 0.5
}

/**
 * @tc.name: CalcTargetSelectedIndex001
 * @tc.desc: Test CalcTargetSelectedIndex with equal page indexes: nothing changes.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndex001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 2;
    modifier.targetSelectedIndex_ = 5;
    modifier.CalcTargetSelectedIndex(3, 3);
    EXPECT_EQ(modifier.targetSelectedIndex_, 5);
}

/**
 * @tc.name: CalcTargetSelectedIndex002
 * @tc.desc: Test CalcTargetSelectedIndex with keepStatus enabled: nothing changes.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndex002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 2;
    modifier.targetSelectedIndex_ = 5;
    modifier.keepStatus_ = true;
    modifier.CalcTargetSelectedIndex(1, 4);
    EXPECT_EQ(modifier.targetSelectedIndex_, 5);
}

/**
 * @tc.name: CalcTargetSelectedIndexOnForward001
 * @tc.desc: Test CalcTargetSelectedIndexOnForward from a selected index below the
 *           stable slot with the target page below the second last page.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndexOnForward001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 1;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    // step = min(5 - 2, 4 - 1) = 3 -> target selected index 4
    modifier.CalcTargetSelectedIndexOnForward(2, 5);
    EXPECT_EQ(modifier.targetSelectedIndex_, 4);
}

/**
 * @tc.name: CalcTargetSelectedIndexOnForward002
 * @tc.desc: Test CalcTargetSelectedIndexOnForward with the target page equal to the
 *           second last page.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndexOnForward002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 1;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    // step = 4 - 1 + 1 = 4 -> target selected index 5 -> AdjustTargetStatus keeps 5 (page 8)
    modifier.CalcTargetSelectedIndexOnForward(2, 8);
    EXPECT_EQ(modifier.targetSelectedIndex_, MAX_DISPLAY_COUNT - 2);
    EXPECT_EQ(modifier.targetOverlongType_, OverlongType::LEFT_FADEOUT_RIGHT_NORMAL);
}

/**
 * @tc.name: CalcTargetSelectedIndexOnForward003
 * @tc.desc: Test CalcTargetSelectedIndexOnForward with the target page beyond the
 *           second last page.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndexOnForward003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 1;
    modifier.currentOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    // step = 3 - 1 + 3 = 5 -> target selected index 6 -> page 9 keeps 6 (last page)
    modifier.CalcTargetSelectedIndexOnForward(2, 9);
    EXPECT_EQ(modifier.targetSelectedIndex_, MAX_DISPLAY_COUNT - 1);
    EXPECT_EQ(modifier.targetOverlongType_, OverlongType::LEFT_FADEOUT_RIGHT_NORMAL);
}

/**
 * @tc.name: CalcTargetSelectedIndexOnForward004
 * @tc.desc: Test CalcTargetSelectedIndexOnForward from the stable slot: the step is
 *           zero while the target page stays below the second last page.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndexOnForward004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 4; // stable slot (max - 1 - THIRD)
    modifier.currentOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    modifier.CalcTargetSelectedIndexOnForward(3, 5);
    EXPECT_EQ(modifier.targetSelectedIndex_, 4);
}

/**
 * @tc.name: CalcTargetSelectedIndexOnBackward001
 * @tc.desc: Test CalcTargetSelectedIndexOnBackward from a selected index above the
 *           third slot with the target page above the second page.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndexOnBackward001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 5;
    modifier.currentOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    // step = min(7 - 5, 5 - 2) = 2 -> target selected index 3, page 5 keeps it
    modifier.CalcTargetSelectedIndexOnBackward(7, 5);
    EXPECT_EQ(modifier.targetSelectedIndex_, 3);
}

/**
 * @tc.name: CalcTargetSelectedIndexOnBackward002
 * @tc.desc: Test CalcTargetSelectedIndexOnBackward with the target page equal to the
 *           second page.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndexOnBackward002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 5;
    modifier.currentOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    // step = 5 - 2 = 3 -> target selected index 2 -> page 2 keeps 2
    modifier.CalcTargetSelectedIndexOnBackward(7, 2);
    EXPECT_EQ(modifier.targetSelectedIndex_, 2);
}

/**
 * @tc.name: CalcTargetSelectedIndexOnBackward003
 * @tc.desc: Test CalcTargetSelectedIndexOnBackward with the target page below the
 *           second page.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndexOnBackward003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 5;
    modifier.currentOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    // step = 5 - 0 = 5 -> target selected index 0 -> page 0 keeps 0
    modifier.CalcTargetSelectedIndexOnBackward(7, 0);
    EXPECT_EQ(modifier.targetSelectedIndex_, 0);
}

/**
 * @tc.name: CalcTargetSelectedIndexOnBackward004
 * @tc.desc: Test CalcTargetSelectedIndexOnBackward from the third slot while the
 *           type is LEFT_FADEOUT_RIGHT_FADEOUT and the target page is above the
 *           stable slot.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndexOnBackward004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 2; // third slot
    modifier.currentOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    modifier.CalcTargetSelectedIndexOnBackward(3, 5); // step = 0
    EXPECT_EQ(modifier.targetSelectedIndex_, 2);
}

/**
 * @tc.name: CalcTargetSelectedIndexOnBackward005
 * @tc.desc: Test CalcTargetSelectedIndexOnBackward from the third slot with the
 *           target page on the second page.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndexOnBackward005, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 2;
    modifier.currentOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    modifier.CalcTargetSelectedIndexOnBackward(3, 2); // step = 2 -> index 0 -> page 2 keeps 2
    EXPECT_EQ(modifier.targetSelectedIndex_, 2);
}

/**
 * @tc.name: CalcTargetSelectedIndexOnBackward006
 * @tc.desc: Test CalcTargetSelectedIndexOnBackward from the third slot with a target
 *           page below the second page.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcTargetSelectedIndexOnBackward006, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.currentSelectedIndex_ = 2;
    modifier.currentOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    modifier.CalcTargetSelectedIndexOnBackward(3, 1); // step = 3 -> index -1 -> page 1 keeps 1
    EXPECT_EQ(modifier.targetSelectedIndex_, 1);
}

/**
 * @tc.name: AdjustTargetStatus001
 * @tc.desc: Test AdjustTargetStatus for the first pages: the selected index follows
 *           the page and the type becomes LEFT_NORMAL_RIGHT_FADEOUT.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, AdjustTargetStatus001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.targetSelectedIndex_ = 5;
    modifier.targetOverlongType_ = OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT;
    modifier.AdjustTargetStatus(1);
    EXPECT_EQ(modifier.targetSelectedIndex_, 1);
    EXPECT_EQ(modifier.targetOverlongType_, OverlongType::LEFT_NORMAL_RIGHT_FADEOUT);
}

/**
 * @tc.name: AdjustTargetStatus002
 * @tc.desc: Test AdjustTargetStatus for the last page: the last slot is selected.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, AdjustTargetStatus002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.targetSelectedIndex_ = 2;
    modifier.AdjustTargetStatus(REAL_ITEM_COUNT - 1);
    EXPECT_EQ(modifier.targetSelectedIndex_, MAX_DISPLAY_COUNT - 1);
    EXPECT_EQ(modifier.targetOverlongType_, OverlongType::LEFT_FADEOUT_RIGHT_NORMAL);
}

/**
 * @tc.name: AdjustTargetStatus003
 * @tc.desc: Test AdjustTargetStatus for the second to last and third to last pages.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, AdjustTargetStatus003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.targetSelectedIndex_ = 2;
    modifier.AdjustTargetStatus(REAL_ITEM_COUNT - 1 - 1);
    EXPECT_EQ(modifier.targetSelectedIndex_, MAX_DISPLAY_COUNT - 2);

    modifier.targetSelectedIndex_ = 2;
    modifier.AdjustTargetStatus(REAL_ITEM_COUNT - 1 - 2);
    EXPECT_EQ(modifier.targetSelectedIndex_, MAX_DISPLAY_COUNT - 3);
    EXPECT_EQ(modifier.targetOverlongType_, OverlongType::LEFT_FADEOUT_RIGHT_NORMAL);
}

/**
 * @tc.name: AdjustTargetStatus004
 * @tc.desc: Test AdjustTargetStatus re-initializing the selected index when the page
 *           moves forward past the third slot from a low selected index.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, AdjustTargetStatus004, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.targetSelectedIndex_ = 1; // below the third slot
    modifier.targetOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.AdjustTargetStatus(5); // > third slot -> InitOverlongSelectedIndex(5)
    EXPECT_EQ(modifier.targetSelectedIndex_, MAX_DISPLAY_COUNT - 3);
    EXPECT_EQ(modifier.targetOverlongType_, OverlongType::LEFT_NORMAL_RIGHT_FADEOUT); // unchanged
}

/**
 * @tc.name: AdjustTargetStatus005
 * @tc.desc: Test AdjustTargetStatus re-initializing the selected index when the page
 *           moves backward below the right stable range from a high selected index.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, AdjustTargetStatus005, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    modifier.targetSelectedIndex_ = 5; // above the right stable slot
    modifier.targetOverlongType_ = OverlongType::LEFT_NORMAL_RIGHT_FADEOUT;
    modifier.AdjustTargetStatus(5); // < realItemCount - 3 -> InitOverlongSelectedIndex(5)
    EXPECT_EQ(modifier.targetSelectedIndex_, MAX_DISPLAY_COUNT - 3);
    EXPECT_EQ(modifier.targetOverlongType_, OverlongType::LEFT_NORMAL_RIGHT_FADEOUT); // unchanged
}

/**
 * @tc.name: CalcLongPointEndCenterXWithBlack001
 * @tc.desc: Test CalcLongPointEndCenterXWithBlack mirroring the index in
 *           right-to-left mode.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcLongPointEndCenterXWithBlack001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isHorizontalAndRTL_ = true;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    // index 1 mirrors to 7 - 1 - 1 = 5
    modifier.animationEndCenterX_ = { 10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f };
    modifier.isCustomSizeValue_ = true;
    auto result = modifier.CalcLongPointEndCenterXWithBlack(1, MakeHalfSizes());
    EXPECT_FLOAT_EQ(result.first, 60.0f - 4.0f * 0.5f);
    EXPECT_FLOAT_EQ(result.second, 60.0f + 4.0f * 0.5f);
}

/**
 * @tc.name: CalcLongPointEndCenterXWithBlack002
 * @tc.desc: Test CalcLongPointEndCenterXWithBlack with an index outside the animation
 *           end vector.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcLongPointEndCenterXWithBlack002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isHorizontalAndRTL_ = false;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.animationEndCenterX_ = { 10.0f, 20.0f };
    auto result = modifier.CalcLongPointEndCenterXWithBlack(5, MakeHalfSizes());
    EXPECT_FLOAT_EQ(result.first, 0.0f);
    EXPECT_FLOAT_EQ(result.second, 0.0f);
}

/**
 * @tc.name: CalcLongPointEndCenterXWithBlack003
 * @tc.desc: Test CalcLongPointEndCenterXWithBlack doubling the selected radius when
 *           the size is not custom.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcLongPointEndCenterXWithBlack003, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isHorizontalAndRTL_ = false;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.animationEndCenterX_ = { 10.0f, 20.0f, 30.0f };
    modifier.isCustomSizeValue_ = false;
    auto result = modifier.CalcLongPointEndCenterXWithBlack(1, MakeHalfSizes());
    // selected radius = 4 * 2 = 8 -> left = 20 - 4, right = 20 + 4
    EXPECT_FLOAT_EQ(result.first, 20.0f - 4.0f);
    EXPECT_FLOAT_EQ(result.second, 20.0f + 4.0f);
}

/**
 * @tc.name: CalcIndicatorCenterX001
 * @tc.desc: Test CalcIndicatorCenterX in right-to-left mode: the selected index and
 *           the overlong type are mirrored before the calculation.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcIndicatorCenterX001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isHorizontalAndRTL_ = true;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    auto result = modifier.CalcIndicatorCenterX(MakeHalfSizes(), 0,
        OverlongType::LEFT_NORMAL_RIGHT_FADEOUT);
    // index 0 mirrors to 6, type reverts to LEFT_FADEOUT_RIGHT_NORMAL
    ASSERT_EQ(result.first.size(), MAX_DISPLAY_COUNT + 1);
    EXPECT_GT(result.first[6], 0.0f);
    EXPECT_GT(result.second.second, result.second.first);
}

/**
 * @tc.name: CalcIndicatorCenterX002
 * @tc.desc: Test CalcIndicatorCenterX with the selected slot on the first point.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcIndicatorCenterX002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isHorizontalAndRTL_ = false;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    modifier.realItemCount_ = REAL_ITEM_COUNT;
    auto result = modifier.CalcIndicatorCenterX(MakeHalfSizes(), 0,
        OverlongType::LEFT_NORMAL_RIGHT_FADEOUT);
    ASSERT_EQ(result.first.size(), MAX_DISPLAY_COUNT + 1);
    EXPECT_GT(result.first[0], 0.0f);
    // the long point is centered on the first indicator (selected radius doubled)
    EXPECT_NEAR(result.second.first, result.first[0] - 4.0f, 0.001f);
    EXPECT_NEAR(result.second.second, result.first[0] + 4.0f, 0.001f);
}

/**
 * @tc.name: CalcIndicatorSize001
 * @tc.desc: Test CalcIndicatorSize for the height vector in right-to-left mode: the
 *           overlong type is reverted first.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcIndicatorSize001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isHorizontalAndRTL_ = true;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    auto result = modifier.CalcIndicatorSize(MakeHalfSizes(),
        OverlongType::LEFT_NORMAL_RIGHT_FADEOUT, false);
    ASSERT_EQ(result.size(), MAX_DISPLAY_COUNT + 1);
    // reverted type LEFT_FADEOUT_RIGHT_NORMAL: first points shrink
    EXPECT_FLOAT_EQ(result[0], 2.0f * 2.0f / 3.0f); // second smallest ratio for slot 0
}

/**
 * @tc.name: CalcIndicatorSize002
 * @tc.desc: Test CalcIndicatorSize for the width vector with LEFT_FADEOUT_RIGHT_FADEOUT.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcIndicatorSize002, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isHorizontalAndRTL_ = false;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    auto result = modifier.CalcIndicatorSize(MakeHalfSizes(),
        OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT, true);
    ASSERT_EQ(result.size(), MAX_DISPLAY_COUNT + 1);
    EXPECT_FLOAT_EQ(result[0], 2.0f * 2.0f / 3.0f); // smallest ratio on both edges
    EXPECT_FLOAT_EQ(result[1], 2.0f * 4.0f / 3.0f); // second smallest ratio
    EXPECT_FLOAT_EQ(result[3], 2.0f * 2.0f); // middle slots keep the full size
    EXPECT_FLOAT_EQ(result[MAX_DISPLAY_COUNT - 1], 2.0f * 2.0f / 3.0f);
}

/**
 * @tc.name: CalcRealPadding001
 * @tc.desc: Test CalcRealPadding for LEFT_FADEOUT_RIGHT_FADEOUT: both edges shrink so
 *           the real padding grows.
 * @tc.type: FUNC
 */
HWTEST_F(SwiperIndicatorTestThreeNg, CalcRealPadding001, TestSize.Level1)
{
    OverlengthDotIndicatorModifier modifier;
    modifier.isHorizontalAndRTL_ = false;
    modifier.maxDisplayCount_ = MAX_DISPLAY_COUNT;
    auto padding = modifier.CalcRealPadding(2.0f, 4.0f, OverlongType::LEFT_FADEOUT_RIGHT_FADEOUT);
    auto paddingNormal = modifier.CalcRealPadding(2.0f, 4.0f, OverlongType::LEFT_NORMAL_RIGHT_FADEOUT);
    EXPECT_GT(padding, paddingNormal);
    EXPECT_GT(padding, 0.0f);
}
} // namespace OHOS::Ace::NG
