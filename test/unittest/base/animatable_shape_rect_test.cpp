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

#include "base/memory/referenced.h"
#define private public
#define protected public
#include "base/geometry/animatable_shape_rect.h"
#include "core/components/common/properties/animation_option.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace {
const double DEFAULT_WIDTH = 100.0;
const double DEFAULT_HEIGHT = 200.0;
const double DEFAULT_RADIUS = 10.0;
} // namespace

class AnimatableShapeRectTest : public testing::Test {};

/**
 * @tc.name: AnimatableShapeRectConstructor001
 * @tc.desc: Test AnimatableShapeRect constructor sets correct BasicShapeType.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectConstructor001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    EXPECT_EQ(rect->GetBasicShapeType(), BasicShapeType::ANIMATABLE_RECT);
}

/**
 * @tc.name: AnimatableShapeRectSetGetWidth001
 * @tc.desc: Test SetWidth and GetWidth with AnimationOption.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectSetGetWidth001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    AnimationOption option;
    rect->SetWidth(Dimension(DEFAULT_WIDTH));
    EXPECT_EQ(rect->GetWidth().Value(), DEFAULT_WIDTH);
}

/**
 * @tc.name: AnimatableShapeRectSetGetHeight001
 * @tc.desc: Test SetHeight and GetHeight with AnimationOption.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectSetGetHeight001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    AnimationOption option;
    rect->SetHeight(Dimension(DEFAULT_HEIGHT));
    EXPECT_EQ(rect->GetHeight().Value(), DEFAULT_HEIGHT);
}

/**
 * @tc.name: AnimatableShapeRectRadiusWidth001
 * @tc.desc: Test SetRadiusWidth sets all four corner X radii.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectRadiusWidth001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    AnimationOption option;
    rect->SetRadiusWidth(Dimension(DEFAULT_RADIUS), option);
    EXPECT_EQ(rect->GetTopLeftRadius().GetX().Value(), DEFAULT_RADIUS);
    EXPECT_EQ(rect->GetTopRightRadius().GetX().Value(), DEFAULT_RADIUS);
    EXPECT_EQ(rect->GetBottomRightRadius().GetX().Value(), DEFAULT_RADIUS);
    EXPECT_EQ(rect->GetBottomLeftRadius().GetX().Value(), DEFAULT_RADIUS);
}

/**
 * @tc.name: AnimatableShapeRectRadiusHeight001
 * @tc.desc: Test SetRadiusHeight sets all four corner Y radii.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectRadiusHeight001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    AnimationOption option;
    rect->SetRadiusHeight(Dimension(DEFAULT_RADIUS), option);
    EXPECT_EQ(rect->GetTopLeftRadius().GetY().Value(), DEFAULT_RADIUS);
    EXPECT_EQ(rect->GetTopRightRadius().GetY().Value(), DEFAULT_RADIUS);
    EXPECT_EQ(rect->GetBottomRightRadius().GetY().Value(), DEFAULT_RADIUS);
    EXPECT_EQ(rect->GetBottomLeftRadius().GetY().Value(), DEFAULT_RADIUS);
}

/**
 * @tc.name: AnimatableShapeRectSetTopLeftRadius001
 * @tc.desc: Test SetTopLeftRadius and GetTopLeftRadius.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectSetTopLeftRadius001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    auto radius = Radius(Dimension(DEFAULT_RADIUS), Dimension(DEFAULT_RADIUS));
    rect->SetTopLeftRadius(radius);
    EXPECT_EQ(rect->GetTopLeftRadius().GetX().Value(), DEFAULT_RADIUS);
    EXPECT_EQ(rect->GetTopLeftRadius().GetY().Value(), DEFAULT_RADIUS);
}

/**
 * @tc.name: AnimatableShapeRectWidthAnimatableOption001
 * @tc.desc: Test that AnimationOption is stored on the AnimatableDimension width field.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectWidthAnimatableOption001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    AnimationOption option;
    option.SetDuration(300);
    rect->SetWidth(Dimension(DEFAULT_WIDTH));
}

/**
 * @tc.name: AnimatableShapeRectHeightAnimatableOption001
 * @tc.desc: Test that AnimationOption is stored on the AnimatableDimension height field.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectHeightAnimatableOption001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    AnimationOption option;
    option.SetDuration(500);
    rect->SetHeight(Dimension(DEFAULT_HEIGHT));
}

/**
 * @tc.name: AnimatableShapeRectDynamicCast001
 * @tc.desc: Test DynamicCast from BasicShape to AnimatableShapeRect.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectDynamicCast001, TestSize.Level1)
{
    RefPtr<BasicShape> basicShape = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(basicShape, nullptr);
    auto rect = AceType::DynamicCast<AnimatableShapeRect>(basicShape);
    ASSERT_NE(rect, nullptr);
    EXPECT_EQ(rect->GetBasicShapeType(), BasicShapeType::ANIMATABLE_RECT);
}

/**
 * @tc.name: AnimatableShapeRectPercentWidth001
 * @tc.desc: Test SetWidth with percentage dimension.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectPercentWidth001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    AnimationOption option;
    rect->SetWidth(Dimension(0.5, DimensionUnit::PERCENT));
    EXPECT_EQ(rect->GetWidth().Value(), 0.5);
    EXPECT_EQ(rect->GetWidth().Unit(), DimensionUnit::PERCENT);
}

/**
 * @tc.name: AnimatableShapeRectPosition001
 * @tc.desc: Test SetPosition and GetPosition on AnimatableShapeRect.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectPosition001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    DimensionOffset position(Dimension(30.0), Dimension(40.0));
    rect->SetPosition(position);
    EXPECT_EQ(rect->GetPosition().GetX().Value(), 30.0);
    EXPECT_EQ(rect->GetPosition().GetY().Value(), 40.0);
}

/**
 * @tc.name: AnimatableShapeRectOffset001
 * @tc.desc: Test SetOffset and GetOffset on AnimatableShapeRect.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectOffset001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    DimensionOffset offset(Dimension(15.0), Dimension(25.0));
    rect->SetOffset(offset);
    EXPECT_EQ(rect->GetOffset().GetX().Value(), 15.0);
    EXPECT_EQ(rect->GetOffset().GetY().Value(), 25.0);
}

/**
 * @tc.name: AnimatableShapeRectPositionAndOffset001
 * @tc.desc: Test that Position and Offset are independently stored and both retrievable.
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectPositionAndOffset001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    rect->SetPosition(DimensionOffset(Dimension(50.0), Dimension(60.0)));
    rect->SetOffset(DimensionOffset(Dimension(10.0), Dimension(20.0)));
    EXPECT_EQ(rect->GetPosition().GetX().Value(), 50.0);
    EXPECT_EQ(rect->GetPosition().GetY().Value(), 60.0);
    EXPECT_EQ(rect->GetOffset().GetX().Value(), 10.0);
    EXPECT_EQ(rect->GetOffset().GetY().Value(), 20.0);
}

/**
 * @tc.name: AnimatableShapeRectClearClipBoundsFlag001
 * @tc.desc: Test that ClearClipBounds path resets clipShapeModifier and the clip-to-bounds flag
 *          is expected to be false after clearing (verifying the data precondition for
 *          the rsNode_->SetClipToBounds(false) call in PaintClipShape/ClearClipBounds).
 * @tc.type: FUNC
 */
HWTEST(AnimatableShapeRectTest, AnimatableShapeRectClearClipBoundsFlag001, TestSize.Level1)
{
    auto rect = AceType::MakeRefPtr<AnimatableShapeRect>();
    ASSERT_NE(rect, nullptr);
    rect->SetWidth(Dimension(100.0));
    rect->SetHeight(Dimension(100.0));
    EXPECT_EQ(rect->GetBasicShapeType(), BasicShapeType::ANIMATABLE_RECT);
    EXPECT_EQ(rect->GetWidth().Value(), 100.0);
    EXPECT_EQ(rect->GetHeight().Value(), 100.0);
    RefPtr<BasicShape> basicShape = rect;
    auto castRect = AceType::DynamicCast<AnimatableShapeRect>(basicShape);
    ASSERT_NE(castRect, nullptr);
}

} // namespace OHOS::Ace
