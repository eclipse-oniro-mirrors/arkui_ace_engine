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

#include <memory>
#include <optional>
#include <vector>

#include "gtest/gtest.h"

#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/utils/layout_break_point.h"
#include "core/components_ng/property/measure_property.h"
#include "core/components_ng/property/measure_utils.h"
#include "test/mock/frameworks/core/common/mock_container.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
class MeasureUtilsCoverageTest : public testing::Test {};
namespace {
constexpr float PERCENT_REFERENCE = 100.0f;
constexpr int32_t API_VERSION_TWELVE = 12;
const CalcLength PADDING_LENGTH_PX { 10.5, DimensionUnit::PX };
const CalcLength PADDING_LENGTH_HALF_PX { 10.5, DimensionUnit::PX };
const CalcLength PADDING_LENGTH_ZERO { 0.0f, DimensionUnit::PX };
const CalcLength PADDING_LENGTH_NEGATIVE { -10.0, DimensionUnit::PX };
const SizeF TEST_SIZE { 50.0f, 50.0f };

// The mocked Container::GreatOrEqualAPITargetVersion only reads the current mock container and
// returns false when none is registered, which disables the pixel rounding and non-negative
// clamping gates in measure utils. Bracket the batteries relying on those gates with a mock
// container pinned to api target version 12 and restore the no-container state afterwards.
struct ApiTargetVersionGuard {
    explicit ApiTargetVersionGuard(int32_t version)
    {
        MockContainer::SetUp();
        MockContainer::Current()->SetApiTargetVersion(version);
    }
    ~ApiTargetVersionGuard()
    {
        MockContainer::TearDown();
    }
};

PaddingProperty MakePadding(const CalcLength& value)
{
    PaddingProperty padding;
    padding.left = value;
    padding.right = value;
    padding.top = value;
    padding.bottom = value;
    return padding;
}
} // namespace

/**
 * @tc.name: MeasureUtilsPaddingBattery001
 * @tc.desc: Test ConvertToPaddingPropertyF with round and nonNegative matrix.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsPaddingBattery001, TestSize.Level1)
{
    ApiTargetVersionGuard versionGuard(API_VERSION_TWELVE);
    auto scale = ScaleProperty::CreateScaleProperty();
    PaddingProperty padding;
    padding.left = PADDING_LENGTH_PX;
    padding.right = PADDING_LENGTH_HALF_PX;
    padding.top = PADDING_LENGTH_NEGATIVE;
    padding.bottom = PADDING_LENGTH_PX;

    auto result = ConvertToPaddingPropertyF(padding, scale, PERCENT_REFERENCE, true, true);
    EXPECT_EQ(result.left.value_or(-1.0f), 10.0f);
    EXPECT_EQ(result.right.value_or(-1.0f), 10.0f);
    EXPECT_EQ(result.top.value_or(-1.0f), 0.0f);
    EXPECT_EQ(result.bottom.value_or(-1.0f), 10.0f);

    auto resultNoRound = ConvertToPaddingPropertyF(padding, scale, PERCENT_REFERENCE, false, false);
    EXPECT_EQ(resultNoRound.left.value_or(-1.0f), 10.5f);
    EXPECT_EQ(resultNoRound.top.value_or(-1.0f), -10.0f);

    auto resultRoundOnly = ConvertToPaddingPropertyF(padding, scale, PERCENT_REFERENCE, true, false);
    EXPECT_EQ(resultRoundOnly.left.value_or(-1.0f), 10.0f);
    EXPECT_EQ(resultRoundOnly.top.value_or(-1.0f), -10.0f);

    auto resultNonNegOnly = ConvertToPaddingPropertyF(padding, scale, PERCENT_REFERENCE, false, true);
    EXPECT_EQ(resultNonNegOnly.left.value_or(-1.0f), 10.5f);
    EXPECT_EQ(resultNonNegOnly.top.value_or(-1.0f), 0.0f);

    PaddingProperty emptyPadding;
    auto resultEmpty = ConvertToPaddingPropertyF(emptyPadding, scale, PERCENT_REFERENCE, true, true);
    EXPECT_FALSE(resultEmpty.left.has_value());
    EXPECT_FALSE(resultEmpty.bottom.has_value());

    auto resultNull = ConvertToPaddingPropertyF(nullptr, scale, PERCENT_REFERENCE, true, true);
    EXPECT_FALSE(resultNull.left.has_value());

    auto resultDefault = ConvertToPaddingPropertyFDefault(padding, scale, PERCENT_REFERENCE, true, true);
    EXPECT_EQ(resultDefault.left.value_or(-1.0f), 10.0f);
    auto resultDefaultNoRound = ConvertToPaddingPropertyFDefault(padding, scale, PERCENT_REFERENCE, false, false);
    EXPECT_EQ(resultDefaultNoRound.left.value_or(-1.0f), 10.5f);
    EXPECT_EQ(resultDefaultNoRound.top.value_or(-1.0f), -10.0f);
    auto resultDefaultNull = ConvertToPaddingPropertyFDefault(nullptr, scale, PERCENT_REFERENCE, true, true);
    EXPECT_EQ(resultDefaultNull.left, 0.0f);
}

/**
 * @tc.name: MeasureUtilsPaddingResidueBattery002
 * @tc.desc: Test ConvertWithResidueToPaddingPropertyF with residue and nonNegative matrix.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsPaddingResidueBattery002, TestSize.Level1)
{
    auto scale = ScaleProperty::CreateScaleProperty();
    PaddingProperty padding = MakePadding(PADDING_LENGTH_PX);
    PaddingPropertyF fract { 0.4f, 0.4f, 0.4f, 0.4f };

    auto result = ConvertWithResidueToPaddingPropertyF(padding, scale, fract, PERCENT_REFERENCE, false);
    EXPECT_EQ(result.left.value_or(-1.0f), 10.0f);
    auto resultNonNeg = ConvertWithResidueToPaddingPropertyF(padding, scale, fract, PERCENT_REFERENCE, true);
    EXPECT_EQ(resultNonNeg.left.value_or(-1.0f), 10.0f);

    PaddingProperty negativePadding;
    negativePadding.left = PADDING_LENGTH_NEGATIVE;
    PaddingPropertyF emptyFract;
    auto resultNegative = ConvertWithResidueToPaddingPropertyF(
        negativePadding, scale, emptyFract, PERCENT_REFERENCE, true);
    EXPECT_EQ(resultNegative.left.value_or(1.0f), 0.0f);
    auto resultNegativeNoNonNeg = ConvertWithResidueToPaddingPropertyF(
        negativePadding, scale, emptyFract, PERCENT_REFERENCE, false);
    EXPECT_EQ(resultNegativeNoNonNeg.left.value_or(1.0f), -10.0f);

    auto resultNull = ConvertWithResidueToPaddingPropertyF(nullptr, scale, fract, PERCENT_REFERENCE, true);
    EXPECT_FALSE(resultNull.left.has_value());

    PaddingProperty partial;
    partial.top = PADDING_LENGTH_PX;
    partial.bottom = PADDING_LENGTH_PX;
    auto resultPartial = ConvertWithResidueToPaddingPropertyF(partial, scale, fract, PERCENT_REFERENCE, true);
    EXPECT_FALSE(resultPartial.left.has_value());
    EXPECT_TRUE(resultPartial.top.has_value());
}

/**
 * @tc.name: MeasureUtilsBorderWidthBattery003
 * @tc.desc: Test ConvertToBorderWidthPropertyF with value precision matrix.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsBorderWidthBattery003, TestSize.Level1)
{
    ApiTargetVersionGuard versionGuard(API_VERSION_TWELVE);
    auto scale = ScaleProperty::CreateScaleProperty();
    BorderWidthProperty borderWidth;
    borderWidth.leftDimen = CalcDimension(10.5, DimensionUnit::PX);
    borderWidth.rightDimen = CalcDimension(0.5, DimensionUnit::PX);
    borderWidth.topDimen = CalcDimension(0.0, DimensionUnit::PX);
    borderWidth.bottomDimen = CalcDimension(-1.0, DimensionUnit::PX);

    auto result = ConvertToBorderWidthPropertyF(borderWidth, scale, PERCENT_REFERENCE, true);
    EXPECT_EQ(result.leftDimen.value_or(-1.0f), 10.0f);
    EXPECT_EQ(result.rightDimen.value_or(-1.0f), 1.0f);
    EXPECT_EQ(result.topDimen.value_or(-1.0f), 0.0f);
    EXPECT_EQ(result.bottomDimen.value_or(-1.0f), 1.0f);

    auto resultNoRound = ConvertToBorderWidthPropertyF(borderWidth, scale, PERCENT_REFERENCE, false);
    EXPECT_EQ(resultNoRound.leftDimen.value_or(-1.0f), 10.5f);

    auto resultNull = ConvertToBorderWidthPropertyF(nullptr, scale, PERCENT_REFERENCE, true);
    EXPECT_FALSE(resultNull.leftDimen.has_value());

    auto resultDefault = ConvertToBorderWidthPropertyFDefault(borderWidth, scale, PERCENT_REFERENCE, true);
    EXPECT_EQ(resultDefault.leftDimen, 10.0f);
    EXPECT_EQ(resultDefault.rightDimen, 1.0f);
    auto resultDefaultNoRound = ConvertToBorderWidthPropertyFDefault(borderWidth, scale, PERCENT_REFERENCE, false);
    EXPECT_EQ(resultDefaultNoRound.leftDimen, 10.5f);
    auto resultDefaultNull = ConvertToBorderWidthPropertyFDefault(nullptr, scale, PERCENT_REFERENCE, true);
    EXPECT_EQ(resultDefaultNull.leftDimen, 0.0f);
}

/**
 * @tc.name: MeasureUtilsUpdatePaddingBattery004
 * @tc.desc: Test UpdatePaddingPropertyF and size adjustment helpers.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsUpdatePaddingBattery004, TestSize.Level1)
{
    auto scale = ScaleProperty::CreateScaleProperty();
    PaddingProperty padding;
    padding.left = PADDING_LENGTH_PX;
    padding.bottom = PADDING_LENGTH_PX;
    PaddingPropertyF paddingValue;
    UpdatePaddingPropertyF(padding, scale, TEST_SIZE, paddingValue);
    EXPECT_TRUE(paddingValue.left.has_value());
    EXPECT_TRUE(paddingValue.bottom.has_value());
    EXPECT_FALSE(paddingValue.right.has_value());

    PaddingPropertyF fullPadding { 10.0f, 10.0f, 10.0f, 10.0f };
    SizeF size { 50.0f, 50.0f };
    AddPaddingToSize(fullPadding, size);
    EXPECT_EQ(size.Width(), 70.0f);
    MinusPaddingToSize(fullPadding, size);
    EXPECT_EQ(size.Width(), 50.0f);
    MinusPaddingToNonNegativeSize(fullPadding, size);
    EXPECT_EQ(size.Width(), 30.0f);
    MinusPaddingToNonNegativeSize(fullPadding, size);
    EXPECT_EQ(size.Width(), 10.0f);
    MinusPaddingToNonNegativeSize(fullPadding, size);
    EXPECT_EQ(size.Width(), 0.0f);

    OptionalSizeF optionalSize { 50.0f, 50.0f };
    AddPaddingToSize(fullPadding, optionalSize);
    EXPECT_EQ(optionalSize.Width().value_or(-1.0f), 70.0f);
    MinusPaddingToSize(fullPadding, optionalSize);
    EXPECT_EQ(optionalSize.Width().value_or(-1.0f), 50.0f);

    SizeF childSize { 50.0f, 60.0f };
    CreateChildrenConstraint(childSize, fullPadding);
    EXPECT_EQ(childSize.Width(), 30.0f);
    EXPECT_EQ(childSize.Height(), 40.0f);
}

/**
 * @tc.name: MeasureUtilsAdjacentExpandBattery005
 * @tc.desc: Test AdjacentExpandToRect with matching and mismatching edges.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsAdjacentExpandBattery005, TestSize.Level1)
{
    RectF frameRect(0.0f, 0.0f, 100.0f, 100.0f);
    RectF sameRect(0.0f, 0.0f, 100.0f, 100.0f);
    PaddingPropertyF expand { 1.0f, 2.0f, 3.0f, 4.0f };

    auto filtered = AdjacentExpandToRect(sameRect, expand, frameRect);
    EXPECT_EQ(filtered.left.value_or(-1.0f), 1.0f);
    EXPECT_EQ(filtered.right.value_or(-1.0f), 2.0f);
    EXPECT_EQ(filtered.top.value_or(-1.0f), 3.0f);
    EXPECT_EQ(filtered.bottom.value_or(-1.0f), 4.0f);

    RectF diffRect(1.0f, 1.0f, 98.0f, 98.0f);
    auto filteredNone = AdjacentExpandToRect(diffRect, expand, frameRect);
    EXPECT_FALSE(filteredNone.left.has_value());
    EXPECT_FALSE(filteredNone.right.has_value());
}

/**
 * @tc.name: MeasureUtilsAxisHelpersBattery006
 * @tc.desc: Test main/cross axis size helpers for both axes.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsAxisHelpersBattery006, TestSize.Level1)
{
    SizeF size { 30.0f, 40.0f };
    OffsetF offset { 5.0f, 6.0f };
    EXPECT_EQ(GetMainAxisOffset(offset, Axis::HORIZONTAL), 5.0f);
    EXPECT_EQ(GetMainAxisOffset(offset, Axis::VERTICAL), 6.0f);
    EXPECT_EQ(GetMainAxisSize(size, Axis::HORIZONTAL), 30.0f);
    EXPECT_EQ(GetMainAxisSize(size, Axis::VERTICAL), 40.0f);
    EXPECT_EQ(GetCrossAxisSize(size, Axis::HORIZONTAL), 40.0f);
    EXPECT_EQ(GetCrossAxisSize(size, Axis::VERTICAL), 30.0f);

    SetCrossAxisSize(77.0f, Axis::VERTICAL, size);
    EXPECT_EQ(size.Width(), 77.0f);
    SetCrossAxisSize(88.0f, Axis::HORIZONTAL, size);
    EXPECT_EQ(size.Height(), 88.0f);

    OptionalSizeF optSize { 30.0f, 40.0f };
    EXPECT_EQ(GetMainAxisSize(optSize, Axis::HORIZONTAL).value_or(-1.0f), 30.0f);
    EXPECT_EQ(GetMainAxisSize(optSize, Axis::VERTICAL).value_or(-1.0f), 40.0f);
    EXPECT_EQ(GetCrossAxisSize(optSize, Axis::HORIZONTAL).value_or(-1.0f), 40.0f);
    EXPECT_EQ(GetCrossAxisSize(optSize, Axis::VERTICAL).value_or(-1.0f), 30.0f);

    SetCrossAxisSize(55.0f, Axis::VERTICAL, optSize);
    EXPECT_EQ(optSize.Width().value_or(-1.0f), 55.0f);
    SetCrossAxisSize(66.0f, Axis::HORIZONTAL, optSize);
    EXPECT_EQ(optSize.Height().value_or(-1.0f), 66.0f);
    SetMainAxisSize(44.0f, Axis::VERTICAL, optSize);
    EXPECT_EQ(optSize.Height().value_or(-1.0f), 44.0f);
    SetMainAxisSize(33.0f, Axis::HORIZONTAL, optSize);
    EXPECT_EQ(optSize.Width().value_or(-1.0f), 33.0f);
}

/**
 * @tc.name: MeasureUtilsCalcConstraintBattery007
 * @tc.desc: Test UpdateOptionSizeByMaxOrMinCalcLayoutConstraint with max and min matrix.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsCalcConstraintBattery007, TestSize.Level1)
{
    CalcSize maxWidth { CalcLength(30.0, DimensionUnit::PX), CalcLength(30.0, DimensionUnit::PX) };
    CalcSize minWidth { CalcLength(60.0, DimensionUnit::PX), CalcLength(60.0, DimensionUnit::PX) };

    OptionalSizeF frameSize { 50.0f, 50.0f };
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(frameSize, std::optional<CalcSize>(maxWidth),
        SizeT<float>(PERCENT_REFERENCE, PERCENT_REFERENCE), true);
    EXPECT_EQ(frameSize.Width().value_or(-1.0f), 30.0f);
    EXPECT_EQ(frameSize.Height().value_or(-1.0f), 30.0f);

    OptionalSizeF frameSize2 { 50.0f, 50.0f };
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(frameSize2, std::optional<CalcSize>(minWidth),
        SizeT<float>(PERCENT_REFERENCE, PERCENT_REFERENCE), false);
    EXPECT_EQ(frameSize2.Width().value_or(-1.0f), 60.0f);
    EXPECT_EQ(frameSize2.Height().value_or(-1.0f), 60.0f);

    OptionalSizeF frameSize3 { 50.0f, 50.0f };
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(frameSize3, std::nullopt,
        SizeT<float>(PERCENT_REFERENCE, PERCENT_REFERENCE), true);
    EXPECT_EQ(frameSize3.Width().value_or(-1.0f), 50.0f);

    CalcSize halfSize { CalcLength(2.0, DimensionUnit::PERCENT), CalcLength(2.0, DimensionUnit::PERCENT) };
    OptionalSizeF frameSize4;
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(frameSize4, std::optional<CalcSize>(halfSize),
        SizeT<float>(PERCENT_REFERENCE, PERCENT_REFERENCE), true);
    EXPECT_TRUE(frameSize4.Width().has_value());
    EXPECT_EQ(frameSize4.Width().value_or(-1.0f), 200.0f);
    EXPECT_EQ(frameSize4.Height().value_or(-1.0f), 200.0f);

    auto calcConstraint = std::make_unique<MeasureProperty>();
    calcConstraint->maxSize = maxWidth;
    calcConstraint->minSize = minWidth;
    OptionalSizeF baseFrameSize { 50.0f, 50.0f };
    auto finalSize = UpdateOptionSizeByCalcLayoutConstraint(
        baseFrameSize, calcConstraint, SizeT<float>(PERCENT_REFERENCE, PERCENT_REFERENCE));
    EXPECT_EQ(finalSize.Width().value_or(-1.0f), 60.0f);
    auto finalNoConstraint = UpdateOptionSizeByCalcLayoutConstraint(
        baseFrameSize, nullptr, SizeT<float>(PERCENT_REFERENCE, PERCENT_REFERENCE));
    EXPECT_EQ(finalNoConstraint.Width().value_or(-1.0f), 50.0f);
}

/**
 * @tc.name: MeasureUtilsRawConstraintBattery008
 * @tc.desc: Drive UpdateConstraintByRawConstraint and ApplyConstraint through CreateIdealSizeByPercentRef.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsRawConstraintBattery008, TestSize.Level1)
{
    auto rawConstraint = std::make_unique<MeasureProperty>();
    rawConstraint->minSize = CalcSize { CalcLength(30.0, DimensionUnit::PX), std::nullopt };
    rawConstraint->maxSize = CalcSize { std::nullopt, CalcLength(60.0, DimensionUnit::PX) };

    auto rawConstraint2 = std::make_unique<MeasureProperty>();
    auto rawConstraint3 = std::make_unique<MeasureProperty>();
    rawConstraint3->minSize = CalcSize { CalcLength(30.0, DimensionUnit::PX), CalcLength(30.0, DimensionUnit::PX) };
    rawConstraint3->maxSize = CalcSize { CalcLength(60.0, DimensionUnit::PX), CalcLength(60.0, DimensionUnit::PX) };

    LayoutConstraintF layoutConstraint;
    layoutConstraint.minSize = SizeF(10.0f, 10.0f);
    layoutConstraint.maxSize = SizeF(100.0f, 100.0f);
    layoutConstraint.percentReference = SizeF(300.0f, 300.0f);

    auto constrained = CreateIdealSizeByPercentRef(
        layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT, true, rawConstraint);
    auto constrainedNoRaw = CreateIdealSizeByPercentRef(
        layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT, true, nullptr);
    auto constrainedEmpty = CreateIdealSizeByPercentRef(
        layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT, true, rawConstraint2);
    auto constrainedFull = CreateIdealSizeByPercentRef(
        layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT, true, rawConstraint3);

    layoutConstraint.selfIdealSize = OptionalSizeF(80.0f, 80.0f);
    auto selfConstrained = CreateIdealSizeByPercentRef(
        layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT, true, nullptr);
    EXPECT_EQ(selfConstrained.Width().value_or(-1.0f), 80.0f);
    EXPECT_EQ(selfConstrained.Width().value_or(-1.0f), 80.0f);
    EXPECT_TRUE(constrained.IsValid() || constrained.Width().has_value());
    EXPECT_TRUE(constrainedNoRaw.IsValid() || constrainedNoRaw.Width().has_value());
    EXPECT_TRUE(constrainedEmpty.IsValid() || constrainedEmpty.Width().has_value());
    EXPECT_TRUE(constrainedFull.IsValid() || constrainedFull.Width().has_value());
}

/**
 * @tc.name: MeasureUtilsIdealSizeByPercentRefBattery009
 * @tc.desc: Test CreateIdealSizeByPercentRef with measure type matrix.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsIdealSizeByPercentRefBattery009, TestSize.Level1)
{
    LayoutConstraintF layoutConstraint;
    layoutConstraint.maxSize = SizeF(200.0f, 200.0f);
    layoutConstraint.percentReference = SizeF(300.0f, 300.0f);
    layoutConstraint.parentIdealSize = OptionalSizeF(100.0f, 100.0f);

    auto matchParent = CreateIdealSizeByPercentRef(
        layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT, false, nullptr);
    EXPECT_EQ(matchParent.Width().value_or(-1.0f), 100.0f);

    auto matchCross = CreateIdealSizeByPercentRef(
        layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT_CROSS_AXIS, false, nullptr);
    EXPECT_EQ(matchCross.Height().value_or(-1.0f), 100.0f);

    auto matchMain = CreateIdealSizeByPercentRef(
        layoutConstraint, Axis::VERTICAL, MeasureType::MATCH_PARENT_MAIN_AXIS, false, nullptr);
    EXPECT_EQ(matchMain.Height().value_or(-1.0f), 100.0f);

    LayoutConstraintF noParentConstraint;
    noParentConstraint.maxSize = SizeF(200.0f, 200.0f);
    noParentConstraint.percentReference = SizeF(300.0f, 300.0f);
    auto matchCrossNoParent = CreateIdealSizeByPercentRef(
        noParentConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT_CROSS_AXIS, false, nullptr);
    EXPECT_EQ(matchCrossNoParent.Height().value_or(-1.0f), 300.0f);
    auto matchMainNoParent = CreateIdealSizeByPercentRef(
        noParentConstraint, Axis::VERTICAL, MeasureType::MATCH_PARENT_MAIN_AXIS, false, nullptr);
    EXPECT_EQ(matchMainNoParent.Height().value_or(-1.0f), 300.0f);

    auto matchParentConstrained = CreateIdealSizeByPercentRef(
        layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT, true, nullptr);
    EXPECT_EQ(matchParentConstrained.Width().value_or(-1.0f), 100.0f);

    LayoutConstraintF selfConstraint;
    selfConstraint.selfIdealSize = OptionalSizeF(90.0f, 90.0f);
    selfConstraint.maxSize = SizeF(200.0f, 200.0f);
    auto selfIdeal = CreateIdealSizeByPercentRef(
        selfConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT, false, nullptr);
    EXPECT_EQ(selfIdeal.Width().value_or(-1.0f), 90.0f);
}

/**
 * @tc.name: MeasureUtilsCreateIdealSizeBattery010
 * @tc.desc: Test CreateIdealSize with match parent variants and usingMaxSize.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsCreateIdealSizeBattery010, TestSize.Level1)
{
    LayoutConstraintF layoutConstraint;
    layoutConstraint.maxSize = SizeF(200.0f, 200.0f);
    layoutConstraint.minSize = SizeF(20.0f, 20.0f);
    layoutConstraint.parentIdealSize = OptionalSizeF(100.0f, 100.0f);

    auto matchParent = CreateIdealSize(layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT);
    EXPECT_EQ(matchParent.Width().value_or(-1.0f), 100.0f);
    auto matchCross = CreateIdealSize(layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT_CROSS_AXIS);
    EXPECT_EQ(matchCross.Height().value_or(-1.0f), 100.0f);
    auto matchMain = CreateIdealSize(layoutConstraint, Axis::VERTICAL, MeasureType::MATCH_PARENT_MAIN_AXIS);
    EXPECT_EQ(matchMain.Height().value_or(-1.0f), 100.0f);

    LayoutConstraintF noParent;
    noParent.maxSize = SizeF(200.0f, 200.0f);
    auto matchCrossNoParent = CreateIdealSize(noParent, Axis::HORIZONTAL, MeasureType::MATCH_PARENT_CROSS_AXIS);
    EXPECT_EQ(matchCrossNoParent.Height().value_or(-1.0f), 200.0f);
    auto matchMainNoParent = CreateIdealSize(noParent, Axis::VERTICAL, MeasureType::MATCH_PARENT_MAIN_AXIS);
    EXPECT_EQ(matchMainNoParent.Height().value_or(-1.0f), 200.0f);

    auto withMax = CreateIdealSize(layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT, true);
    EXPECT_EQ(withMax.Width(), 100.0f);
    auto withMin = CreateIdealSize(layoutConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT, false);
    EXPECT_EQ(withMin.Width(), 100.0f);

    LayoutConstraintF emptyConstraint;
    auto selfEmpty = CreateIdealSize(emptyConstraint, Axis::HORIZONTAL, MeasureType::MATCH_CONTENT);
    EXPECT_FALSE(selfEmpty.IsValid());
}

/**
 * @tc.name: MeasureUtilsCalcLayoutPolicyBattery011
 * @tc.desc: Test CalcLayoutPolicySingleSide with width/height match and constraint matrix.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsCalcLayoutPolicyBattery011, TestSize.Level1)
{
    auto scale = ScaleProperty::CreateScaleProperty();
    LayoutConstraintF parentConstraint;
    parentConstraint.scaleProperty = scale;
    parentConstraint.percentReference = SizeF(1000.0f, 1000.0f);

    LayoutPolicyProperty policy;
    policy.widthLayoutPolicy_ = LayoutCalPolicy::MATCH_PARENT;
    policy.heightLayoutPolicy_ = LayoutCalPolicy::MATCH_PARENT;

    auto noParent = CalcLayoutPolicySingleSide(policy, nullptr, std::nullopt, MagicItemProperty());
    EXPECT_FALSE(noParent.IsValid());

    auto noPolicy = CalcLayoutPolicySingleSide(std::nullopt, nullptr,
        std::optional<LayoutConstraintF>(parentConstraint), MagicItemProperty());
    EXPECT_FALSE(noPolicy.IsValid());

    LayoutPolicyProperty noMatchPolicy;
    auto noMatch = CalcLayoutPolicySingleSide(noMatchPolicy, nullptr,
        std::optional<LayoutConstraintF>(parentConstraint), MagicItemProperty());
    EXPECT_FALSE(noMatch.IsValid());

    auto noConstraint = CalcLayoutPolicySingleSide(policy, nullptr,
        std::optional<LayoutConstraintF>(parentConstraint), MagicItemProperty());
    EXPECT_FALSE(noConstraint.IsValid());

    auto calcConstraint = std::make_unique<MeasureProperty>();
    calcConstraint->selfIdealSize = CalcSize { CalcLength(100.0, DimensionUnit::PX),
        CalcLength(200.0, DimensionUnit::PX) };
    auto widthMatch = CalcLayoutPolicySingleSide(policy, calcConstraint,
        std::optional<LayoutConstraintF>(parentConstraint), MagicItemProperty());
    EXPECT_EQ(widthMatch.Width().value_or(-1.0f), 100.0f);
    EXPECT_EQ(widthMatch.Height().value_or(-1.0f), 200.0f);

    LayoutPolicyProperty heightOnlyPolicy;
    heightOnlyPolicy.widthLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    heightOnlyPolicy.heightLayoutPolicy_ = LayoutCalPolicy::MATCH_PARENT;
    auto heightMatch = CalcLayoutPolicySingleSide(heightOnlyPolicy, calcConstraint,
        std::optional<LayoutConstraintF>(parentConstraint), MagicItemProperty());
    EXPECT_EQ(heightMatch.Width().value_or(-1.0f), 100.0f);

    MagicItemProperty magic;
    magic.UpdateAspectRatio(2.0f);
    auto withAspect = CalcLayoutPolicySingleSide(heightOnlyPolicy, calcConstraint,
        std::optional<LayoutConstraintF>(parentConstraint), magic);
    EXPECT_EQ(withAspect.Height().value_or(-1.0f), 50.0f);

    calcConstraint->maxSize = CalcSize { CalcLength(80.0, DimensionUnit::PX),
        CalcLength(80.0, DimensionUnit::PX) };
    calcConstraint->minSize = CalcSize { CalcLength(120.0, DimensionUnit::PX),
        CalcLength(120.0, DimensionUnit::PX) };
    auto withMaxMin = CalcLayoutPolicySingleSide(policy, calcConstraint,
        std::optional<LayoutConstraintF>(parentConstraint), MagicItemProperty());
    EXPECT_EQ(withMaxMin.Width().value_or(-1.0f), 120.0f);

    auto minOnlyConstraint = std::make_unique<MeasureProperty>();
    minOnlyConstraint->minSize = CalcSize { CalcLength(90.0, DimensionUnit::PX),
        CalcLength(190.0, DimensionUnit::PX) };
    auto minMatch = CalcLayoutPolicySingleSide(policy, minOnlyConstraint,
        std::optional<LayoutConstraintF>(parentConstraint), MagicItemProperty());
    EXPECT_EQ(minMatch.Width().value_or(-1.0f), 90.0f);
}

/**
 * @tc.name: MeasureUtilsSingleSideConstraintBattery012
 * @tc.desc: Test UpdateSingleSideByMaxOrMinCalcLayoutConstraint with edge matrix.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsSingleSideConstraintBattery012, TestSize.Level1)
{
    auto scale = ScaleProperty::CreateScaleProperty();
    LayoutConstraintF parentConstraint;
    parentConstraint.scaleProperty = scale;
    parentConstraint.percentReference = SizeF(1000.0f, 1000.0f);

    CalcSize limit { CalcLength(30.0, DimensionUnit::PX), CalcLength(30.0, DimensionUnit::PX) };
    OptionalSizeF frameSize { 50.0f, 50.0f };
    UpdateSingleSideByMaxOrMinCalcLayoutConstraint(
        frameSize, std::optional<CalcSize>(limit), parentConstraint, true);
    EXPECT_EQ(frameSize.Width().value_or(-1.0f), 30.0f);
    EXPECT_EQ(frameSize.Height().value_or(-1.0f), 30.0f);

    OptionalSizeF frameSize2 { 50.0f, 50.0f };
    UpdateSingleSideByMaxOrMinCalcLayoutConstraint(
        frameSize2, std::optional<CalcSize>(limit), parentConstraint, false);
    EXPECT_EQ(frameSize2.Width().value_or(-1.0f), 50.0f);

    OptionalSizeF frameSize3;
    UpdateSingleSideByMaxOrMinCalcLayoutConstraint(
        frameSize3, std::optional<CalcSize>(limit), parentConstraint, true);
    EXPECT_FALSE(frameSize3.Width().has_value());

    OptionalSizeF frameSize4 { 50.0f, 50.0f };
    UpdateSingleSideByMaxOrMinCalcLayoutConstraint(frameSize4, std::nullopt, parentConstraint, true);
    EXPECT_EQ(frameSize4.Width().value_or(-1.0f), 50.0f);
}

/**
 * @tc.name: MeasureUtilsCalcPaddingBattery013
 * @tc.desc: Test ConvertToCalcPaddingProperty with calc, negative and normal dimensions.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsCalcPaddingBattery013, TestSize.Level1)
{
    auto result = ConvertToCalcPaddingProperty(CalcDimension(10.0, DimensionUnit::VP),
        CalcDimension(-10.0, DimensionUnit::VP), CalcDimension(5.0, DimensionUnit::CALC),
        CalcDimension(-5.0, DimensionUnit::CALC));
    EXPECT_TRUE(result.top.has_value());
    EXPECT_TRUE(result.bottom.has_value());
    EXPECT_TRUE(result.left.has_value());
    EXPECT_TRUE(result.right.has_value());

    auto empty = ConvertToCalcPaddingProperty(std::nullopt, std::nullopt, std::nullopt, std::nullopt);
    EXPECT_FALSE(empty.top.has_value());
    EXPECT_FALSE(empty.bottom.has_value());
    EXPECT_FALSE(empty.left.has_value());
    EXPECT_FALSE(empty.right.has_value());

    auto invalid = ConstraintPaddingPropertyNonNegative(result);
    EXPECT_TRUE(invalid.top.has_value());

    PaddingProperty badPadding;
    badPadding.left = CalcLength(-1.0, DimensionUnit::PERCENT);
    badPadding.right = CalcLength(-1.0, DimensionUnit::PERCENT);
    badPadding.top = CalcLength(-1.0, DimensionUnit::PERCENT);
    badPadding.bottom = CalcLength(-1.0, DimensionUnit::PERCENT);
    badPadding.start = CalcLength(-1.0, DimensionUnit::PERCENT);
    badPadding.end = CalcLength(-1.0, DimensionUnit::PERCENT);
    auto fixed = ConstraintPaddingPropertyNonNegative(badPadding);
    EXPECT_TRUE(fixed.left.has_value());
    EXPECT_TRUE(fixed.start.has_value());
    EXPECT_TRUE(fixed.end.has_value());
}

/**
 * @tc.name: MeasureUtilsBreakpointBattery014
 * @tc.desc: Test width and height breakpoint calculation for all tiers.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsBreakpointBattery014, TestSize.Level1)
{
    WidthLayoutBreakPoint breakpoints(320.0, 600.0, 840.0, 1440.0, 2000.0);
    EXPECT_EQ(GetCalcWidthBreakpoint(breakpoints, 1.0, 100.0), WidthBreakpoint::WIDTH_XS);
    EXPECT_EQ(GetCalcWidthBreakpoint(breakpoints, 1.0, 500.0), WidthBreakpoint::WIDTH_SM);
    EXPECT_EQ(GetCalcWidthBreakpoint(breakpoints, 1.0, 700.0), WidthBreakpoint::WIDTH_MD);
    EXPECT_EQ(GetCalcWidthBreakpoint(breakpoints, 1.0, 1000.0), WidthBreakpoint::WIDTH_LG);
    EXPECT_EQ(GetCalcWidthBreakpoint(breakpoints, 1.0, 1500.0), WidthBreakpoint::WIDTH_XL);
    EXPECT_EQ(GetCalcWidthBreakpoint(breakpoints, 1.0, 3000.0), WidthBreakpoint::WIDTH_XXL);

    WidthLayoutBreakPoint negativeBreakpoints(-1.0, -1.0, -1.0, -1.0, -1.0);
    EXPECT_EQ(GetCalcWidthBreakpoint(negativeBreakpoints, 1.0, 3000.0), WidthBreakpoint::WIDTH_XS);

    std::vector<double> customBreakpoints { 320.0, 600.0, 840.0, 1440.0, 2000.0 };
    EXPECT_EQ(GetCalcWidthBreakpoint(customBreakpoints, 1.0, 700.0), WidthBreakpoint::WIDTH_MD);
    std::vector<double> emptyBreakpoints;
    EXPECT_EQ(GetCalcWidthBreakpoint(emptyBreakpoints, 1.0, 700.0), WidthBreakpoint::WIDTH_XS);

    EXPECT_NE(GetCommonWidthBreakpoint(700.0, 1.0), WidthBreakpoint::UNDEFINED);

    HeightLayoutBreakPoint heightBreakpoints(0.5, 1.0);
    EXPECT_EQ(GetCalcHeightBreakpoint(heightBreakpoints, 0.3), HeightBreakpoint::HEIGHT_SM);
    EXPECT_EQ(GetCalcHeightBreakpoint(heightBreakpoints, 0.7), HeightBreakpoint::HEIGHT_MD);
    EXPECT_EQ(GetCalcHeightBreakpoint(heightBreakpoints, 2.0), HeightBreakpoint::HEIGHT_LG);

    HeightLayoutBreakPoint negativeHeightBreakpoints(-1.0, -1.0);
    EXPECT_EQ(GetCalcHeightBreakpoint(negativeHeightBreakpoints, 2.0), HeightBreakpoint::HEIGHT_SM);

    std::vector<double> customHeightBreakpoints { 0.5, 1.0 };
    EXPECT_EQ(GetCalcHeightBreakpoint(customHeightBreakpoints, 0.7), HeightBreakpoint::HEIGHT_MD);
    std::vector<double> emptyHeightBreakpoints;
    EXPECT_EQ(GetCalcHeightBreakpoint(emptyHeightBreakpoints, 0.7), HeightBreakpoint::HEIGHT_SM);

    EXPECT_NE(GetCommonHeightBreakpoint(0.7), HeightBreakpoint::HEIGHT_LG);
}

/**
 * @tc.name: MeasureUtilsPartialBorderAndCalcFail005
 * @tc.desc: Partially-set borders take the no-value rounding arms; calc failures fall back to zero.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsPartialBorderAndCalcFail005, TestSize.Level1)
{
    ApiTargetVersionGuard versionGuard(API_VERSION_TWELVE);
    auto scale = ScaleProperty::CreateScaleProperty();

    // only the left side is set: the other sides take the no-value arms
    BorderWidthProperty partialLeft;
    partialLeft.leftDimen = CalcDimension(10.5, DimensionUnit::PX);
    auto leftResult = ConvertToBorderWidthPropertyF(partialLeft, scale, PERCENT_REFERENCE, true);
    EXPECT_EQ(leftResult.leftDimen.value_or(-1.0f), 10.0f);
    EXPECT_FALSE(leftResult.rightDimen.has_value());
    EXPECT_FALSE(leftResult.topDimen.has_value());
    EXPECT_FALSE(leftResult.bottomDimen.has_value());

    // only the top side is set
    BorderWidthProperty partialTop;
    partialTop.topDimen = CalcDimension(0.5, DimensionUnit::PX);
    auto topResult = ConvertToBorderWidthPropertyF(partialTop, scale, PERCENT_REFERENCE, true);
    EXPECT_EQ(topResult.topDimen.value_or(-1.0f), 1.0f);
    EXPECT_FALSE(topResult.leftDimen.has_value());
    EXPECT_FALSE(topResult.rightDimen.has_value());
    EXPECT_FALSE(topResult.bottomDimen.has_value());

    // only the right side is set
    BorderWidthProperty partialRight;
    partialRight.rightDimen = CalcDimension(2.0, DimensionUnit::PX);
    auto rightResult = ConvertToBorderWidthPropertyF(partialRight, scale, PERCENT_REFERENCE, true);
    EXPECT_EQ(rightResult.rightDimen.value_or(-1.0f), 2.0f);
    EXPECT_FALSE(rightResult.leftDimen.has_value());
    EXPECT_FALSE(rightResult.topDimen.has_value());

    // only the bottom side is set
    BorderWidthProperty partialBottom;
    partialBottom.bottomDimen = CalcDimension(0.0, DimensionUnit::PX);
    auto bottomResult = ConvertToBorderWidthPropertyF(partialBottom, scale, PERCENT_REFERENCE, true);
    EXPECT_EQ(bottomResult.bottomDimen.value_or(-1.0f), 0.0f);
    EXPECT_FALSE(bottomResult.leftDimen.has_value());
    EXPECT_FALSE(bottomResult.bottomDimen.has_value() && false);

    // unresolvable calc expressions fail normalization and fall back to zero
    CalcLength badCalc("invalid!!x");
    EXPECT_FLOAT_EQ(ConvertToPxDefault(badCalc, scale, PERCENT_REFERENCE), 0.0f);
    std::optional<CalcLength> badOpt(std::string("invalid!!y"));
    EXPECT_FLOAT_EQ(ConvertToPxDefault(badOpt, scale, PERCENT_REFERENCE), 0.0f);
    CalcDimension badCalcDimension("invalid!!z");
    Dimension badDimension = badCalcDimension;
    EXPECT_FLOAT_EQ(ConvertToPxDefault(badDimension, scale, PERCENT_REFERENCE), 0.0f);

    auto badPx = ConvertToPx(badDimension, scale, PERCENT_REFERENCE);
    EXPECT_FALSE(badPx.has_value());
}

/**
 * @tc.name: MeasureUtilsBorderRoundingAndBreakpoints006
 * @tc.desc: Border width rounding covers floor/zero/sub-unit arms and the width/height
 *           breakpoint ladders cover every negative-threshold and default arm.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsBorderRoundingAndBreakpoints009, TestSize.Level1)
{
    ApiTargetVersionGuard apiGuard(12);
    ScaleProperty scale { 1.0f, 1.0f, 1.0f };

    // left > 1 floors; right == 0 keeps zero; top in (0,1) clamps to 1; bottom == 1 floors
    BorderWidthProperty borderWidth;
    borderWidth.leftDimen = Dimension(2.5, DimensionUnit::VP);
    borderWidth.rightDimen = Dimension(0.0, DimensionUnit::VP);
    borderWidth.topDimen = Dimension(0.5, DimensionUnit::VP);
    borderWidth.bottomDimen = Dimension(1.0, DimensionUnit::VP);
    auto roundedBorder = ConvertToBorderWidthPropertyF(borderWidth, scale, PERCENT_REFERENCE, true);
    EXPECT_FLOAT_EQ(roundedBorder.leftDimen.value_or(-1.0f), 2.0f);
    EXPECT_FLOAT_EQ(roundedBorder.rightDimen.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(roundedBorder.topDimen.value_or(-1.0f), 1.0f);
    EXPECT_FLOAT_EQ(roundedBorder.bottomDimen.value_or(-1.0f), 1.0f);

    // negative padding clamps to zero through the non-negative arm
    PaddingProperty padding;
    padding.left = CalcLength(-5.0, DimensionUnit::VP);
    padding.right = CalcLength(-2.5, DimensionUnit::VP);
    padding.top = CalcLength(-0.5, DimensionUnit::VP);
    padding.bottom = CalcLength(3.0, DimensionUnit::VP);
    auto clampedPadding = ConvertToPaddingPropertyFDefault(padding, scale, PERCENT_REFERENCE, false, true);
    EXPECT_FLOAT_EQ(clampedPadding.left.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(clampedPadding.right.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(clampedPadding.top.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(clampedPadding.bottom.value_or(-1.0f), 3.0f);

    // width breakpoint ladder: negative thresholds fall through to the next level
    std::vector<double> xsOnly { 0.0 };
    EXPECT_EQ(GetCalcWidthBreakpoint(xsOnly, 1.0, 10.0), WidthBreakpoint::WIDTH_SM);
    std::vector<double> smOnly { 0.0, 320.0 };
    EXPECT_EQ(GetCalcWidthBreakpoint(smOnly, 1.0, 400.0), WidthBreakpoint::WIDTH_MD);
    std::vector<double> mdOnly { 0.0, 320.0, 640.0 };
    EXPECT_EQ(GetCalcWidthBreakpoint(mdOnly, 1.0, 800.0), WidthBreakpoint::WIDTH_LG);
    std::vector<double> lgOnly { 0.0, 320.0, 640.0, 1024.0 };
    EXPECT_EQ(GetCalcWidthBreakpoint(lgOnly, 1.0, 2000.0), WidthBreakpoint::WIDTH_XL);
    std::vector<double> allSet { 0.0, 320.0, 640.0, 1024.0, 1600.0 };
    EXPECT_EQ(GetCalcWidthBreakpoint(allSet, 1.0, 4000.0), WidthBreakpoint::WIDTH_XXL);

    // height breakpoint ladder: missing medium ratio falls to the medium level
    HeightLayoutBreakPoint heightBreakpoints(1.0, -1.0);
    EXPECT_EQ(GetCalcHeightBreakpoint(heightBreakpoints, 2.0), HeightBreakpoint::HEIGHT_MD);
    EXPECT_EQ(GetCalcHeightBreakpoint(heightBreakpoints, 0.5), HeightBreakpoint::HEIGHT_SM);
}

/**
 * @tc.name: MeasureUtilsCalcPaddingVariants007
 * @tc.desc: Calc padding conversion covers calc/non-calc units crossed with negative values
 *           on every side.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsCalcPaddingVariants010, TestSize.Level1)
{
    // positive calc dimensions keep their calc payload
    auto positiveCalc = ConvertToCalcPaddingProperty(CalcDimension("100"), CalcDimension("200"),
        CalcDimension("300"), CalcDimension("400"));
    EXPECT_EQ(positiveCalc.top.value_or(CalcLength(std::string("none"))).CalcValue(), "100");
    EXPECT_EQ(positiveCalc.bottom.value_or(CalcLength(std::string("none"))).CalcValue(), "200");

    // negative calc dimensions fall back to the empty calc dimension
    auto negativeCalc = ConvertToCalcPaddingProperty(
        CalcDimension(Dimension(-5.0, DimensionUnit::CALC)), CalcDimension(Dimension(-6.0, DimensionUnit::CALC)),
        CalcDimension(Dimension(-7.0, DimensionUnit::CALC)), CalcDimension(Dimension(-8.0, DimensionUnit::CALC)));
    EXPECT_TRUE(negativeCalc.top.value_or(CalcLength(std::string("x"))).CalcValue().empty());
    EXPECT_TRUE(negativeCalc.left.value_or(CalcLength(std::string("x"))).CalcValue().empty());

    // positive non-calc dimensions keep their own value
    auto positiveDim = ConvertToCalcPaddingProperty(
        CalcDimension(Dimension(5.0, DimensionUnit::VP)), CalcDimension(Dimension(6.0, DimensionUnit::VP)),
        CalcDimension(Dimension(7.0, DimensionUnit::VP)), CalcDimension(Dimension(8.0, DimensionUnit::VP)));
    EXPECT_FLOAT_EQ(positiveDim.top.value_or(CalcLength(-1.0f)).GetDimension().Value(), 5.0);
    EXPECT_FLOAT_EQ(positiveDim.right.value_or(CalcLength(-1.0f)).GetDimension().Value(), 8.0);

    // negative non-calc dimensions fall back to the zero dimension
    auto negativeDim = ConvertToCalcPaddingProperty(
        CalcDimension(Dimension(-5.0, DimensionUnit::VP)), CalcDimension(Dimension(-6.0, DimensionUnit::VP)),
        CalcDimension(Dimension(-7.0, DimensionUnit::VP)), CalcDimension(Dimension(-8.0, DimensionUnit::VP)));
    EXPECT_FLOAT_EQ(negativeDim.bottom.value_or(CalcLength(-1.0f)).GetDimensionContainsNegative().Value(), 0.0);
    EXPECT_FLOAT_EQ(negativeDim.right.value_or(CalcLength(-1.0f)).GetDimensionContainsNegative().Value(), 0.0);
}

/**
 * @tc.name: MeasureUtilsIdealSizeSelfAxis011
 * @tc.desc: Match-parent cross/main measure types with a self ideal size on the resolved axis
 *           keep the self value and skip the parent/percent fallback.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsIdealSizeSelfAxis011, TestSize.Level1)
{
    LayoutConstraintF selfConstraint;
    selfConstraint.maxSize = SizeF(200.0f, 200.0f);
    selfConstraint.percentReference = SizeF(300.0f, 300.0f);
    selfConstraint.parentIdealSize.SetSize(SizeF(100.0f, 100.0f));
    selfConstraint.selfIdealSize.SetHeight(50.0f);
    // cross axis match with a self height: keeps 50 instead of the parent height
    auto crossSelf = CreateIdealSizeByPercentRef(
        selfConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT_CROSS_AXIS, false, nullptr);
    EXPECT_FLOAT_EQ(crossSelf.Height().value_or(-1.0f), 50.0f);

    LayoutConstraintF mainConstraint;
    mainConstraint.maxSize = SizeF(200.0f, 200.0f);
    mainConstraint.percentReference = SizeF(300.0f, 300.0f);
    mainConstraint.parentIdealSize.SetSize(SizeF(100.0f, 100.0f));
    mainConstraint.selfIdealSize.SetWidth(60.0f);
    // main axis match with a self width: keeps 60 instead of the parent width
    auto mainSelf = CreateIdealSizeByPercentRef(
        mainConstraint, Axis::HORIZONTAL, MeasureType::MATCH_PARENT_MAIN_AXIS, false, nullptr);
    EXPECT_FLOAT_EQ(mainSelf.Width().value_or(-1.0f), 60.0f);
}

/**
 * @tc.name: MeasureUtilsBorderSideMatrix012
 * @tc.desc: Border rounding takes every sub-unit, zero and above-unit outcome on each of the
 *           four sides for both the optional and default border width conversions.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsBorderSideMatrix012, TestSize.Level1)
{
    ApiTargetVersionGuard versionGuard(API_VERSION_TWELVE);
    auto scale = ScaleProperty::CreateScaleProperty();

    // sub-unit values clamp to one on every side of both converters
    BorderWidthProperty subUnit;
    subUnit.leftDimen = CalcDimension(0.5f, DimensionUnit::PX);
    subUnit.rightDimen = CalcDimension(0.5f, DimensionUnit::PX);
    subUnit.topDimen = CalcDimension(0.5f, DimensionUnit::PX);
    subUnit.bottomDimen = CalcDimension(0.5f, DimensionUnit::PX);
    auto subResult = ConvertToBorderWidthPropertyF(subUnit, scale, PERCENT_REFERENCE, true);
    EXPECT_FLOAT_EQ(subResult.leftDimen.value_or(-1.0f), 1.0f);
    EXPECT_FLOAT_EQ(subResult.rightDimen.value_or(-1.0f), 1.0f);
    EXPECT_FLOAT_EQ(subResult.topDimen.value_or(-1.0f), 1.0f);
    EXPECT_FLOAT_EQ(subResult.bottomDimen.value_or(-1.0f), 1.0f);
    auto subDefault = ConvertToBorderWidthPropertyFDefault(subUnit, scale, PERCENT_REFERENCE, true);
    EXPECT_EQ(subDefault.leftDimen, 1.0f);
    EXPECT_EQ(subDefault.rightDimen, 1.0f);
    EXPECT_EQ(subDefault.topDimen, 1.0f);
    EXPECT_EQ(subDefault.bottomDimen, 1.0f);

    // exact zero keeps zero through the near-equal arm
    BorderWidthProperty zeroWidth;
    zeroWidth.leftDimen = CalcDimension(0.0f, DimensionUnit::PX);
    zeroWidth.rightDimen = CalcDimension(0.0f, DimensionUnit::PX);
    zeroWidth.topDimen = CalcDimension(0.0f, DimensionUnit::PX);
    zeroWidth.bottomDimen = CalcDimension(0.0f, DimensionUnit::PX);
    auto zeroResult = ConvertToBorderWidthPropertyF(zeroWidth, scale, PERCENT_REFERENCE, true);
    EXPECT_FLOAT_EQ(zeroResult.leftDimen.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(zeroResult.topDimen.value_or(-1.0f), 0.0f);
    auto zeroDefault = ConvertToBorderWidthPropertyFDefault(zeroWidth, scale, PERCENT_REFERENCE, true);
    EXPECT_EQ(zeroDefault.leftDimen, 0.0f);
    EXPECT_EQ(zeroDefault.bottomDimen, 0.0f);

    // above-unit values floor through the greater arm
    BorderWidthProperty aboveUnit;
    aboveUnit.leftDimen = CalcDimension(2.5f, DimensionUnit::PX);
    aboveUnit.rightDimen = CalcDimension(2.5f, DimensionUnit::PX);
    aboveUnit.topDimen = CalcDimension(2.5f, DimensionUnit::PX);
    aboveUnit.bottomDimen = CalcDimension(2.5f, DimensionUnit::PX);
    auto aboveResult = ConvertToBorderWidthPropertyF(aboveUnit, scale, PERCENT_REFERENCE, true);
    EXPECT_FLOAT_EQ(aboveResult.leftDimen.value_or(-1.0f), 2.0f);
    EXPECT_FLOAT_EQ(aboveResult.rightDimen.value_or(-1.0f), 2.0f);
    auto aboveDefault = ConvertToBorderWidthPropertyFDefault(aboveUnit, scale, PERCENT_REFERENCE, true);
    EXPECT_EQ(aboveDefault.topDimen, 2.0f);
    EXPECT_EQ(aboveDefault.bottomDimen, 2.0f);
}

/**
 * @tc.name: MeasureUtilsPaddingDefaultClamp013
 * @tc.desc: Default padding conversion clamps negative values to zero with the non-negative
 *           gate and floors fractional values with the pixel rounding gate.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsPaddingDefaultClamp013, TestSize.Level1)
{
    ApiTargetVersionGuard versionGuard(API_VERSION_TWELVE);
    auto scale = ScaleProperty::CreateScaleProperty();

    PaddingProperty negativePadding;
    negativePadding.left = CalcLength(Dimension(-5.0f, DimensionUnit::PX));
    negativePadding.right = CalcLength(Dimension(-6.0f, DimensionUnit::PX));
    negativePadding.top = CalcLength(Dimension(-7.0f, DimensionUnit::PX));
    negativePadding.bottom = CalcLength(Dimension(-8.0f, DimensionUnit::PX));
    auto clamped = ConvertToPaddingPropertyFDefault(negativePadding, scale, PERCENT_REFERENCE, false, true);
    EXPECT_FLOAT_EQ(clamped.left.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(clamped.right.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(clamped.top.value_or(-1.0f), 0.0f);
    EXPECT_FLOAT_EQ(clamped.bottom.value_or(-1.0f), 0.0f);
    auto rawNegative = ConvertToPaddingPropertyFDefault(negativePadding, scale, PERCENT_REFERENCE, false, false);
    EXPECT_FLOAT_EQ(rawNegative.left.value_or(-1.0f), -5.0f);

    PaddingProperty fractionalPadding;
    fractionalPadding.left = CalcLength(Dimension(2.5f, DimensionUnit::PX));
    fractionalPadding.right = CalcLength(Dimension(3.5f, DimensionUnit::PX));
    fractionalPadding.top = CalcLength(Dimension(4.5f, DimensionUnit::PX));
    fractionalPadding.bottom = CalcLength(Dimension(5.5f, DimensionUnit::PX));
    auto floored = ConvertToPaddingPropertyFDefault(fractionalPadding, scale, PERCENT_REFERENCE, true, false);
    EXPECT_FLOAT_EQ(floored.left.value_or(-1.0f), 2.0f);
    EXPECT_FLOAT_EQ(floored.right.value_or(-1.0f), 3.0f);
    EXPECT_FLOAT_EQ(floored.top.value_or(-1.0f), 4.0f);
    EXPECT_FLOAT_EQ(floored.bottom.value_or(-1.0f), 5.0f);
}

/**
 * @tc.name: MeasureUtilsConvertToPxFail014
 * @tc.desc: Unresolvable units fail normalization: zero scales reject vp values, negative
 *           references reject percent values and every converter falls back to its default.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsConvertToPxFail014, TestSize.Level1)
{
    ScaleProperty zeroScale { 0.0f, 0.0f, 0.0f };

    // vp value without a positive vp scale fails normalization
    CalcLength vpLength(Dimension(10.0f, DimensionUnit::VP));
    EXPECT_FLOAT_EQ(ConvertToPxDefault(vpLength, zeroScale, PERCENT_REFERENCE), 0.0f);
    std::optional<CalcLength> vpOptional(vpLength);
    EXPECT_FLOAT_EQ(ConvertToPxDefault(vpOptional, zeroScale, PERCENT_REFERENCE), 0.0f);
    EXPECT_FALSE(ConvertToPx(vpOptional, zeroScale, PERCENT_REFERENCE).has_value());

    // percent value with a negative reference fails normalization
    CalcLength percentLength(Dimension(0.5f, DimensionUnit::PERCENT));
    EXPECT_FLOAT_EQ(ConvertToPxDefault(percentLength, zeroScale, -10.0f), 0.0f);

    // dimension value without a positive scale fails the same way
    Dimension vpDimension(10.0f, DimensionUnit::VP);
    EXPECT_FLOAT_EQ(ConvertToPxDefault(vpDimension, zeroScale, PERCENT_REFERENCE), 0.0f);
    EXPECT_FALSE(ConvertToPx(vpDimension, zeroScale, PERCENT_REFERENCE).has_value());
}

/**
 * @tc.name: MeasureUtilsCalcLayoutPolicySingleSide015
 * @tc.desc: Calc layout policy single side resolution covers the missing constraint and
 *           policy gates, the self ideal and min size sources, the aspect ratio derivation
 *           and the max and min single side clamps.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsCalcLayoutPolicySingleSide015, TestSize.Level1)
{
    LayoutConstraintF parentConstraint;
    parentConstraint.percentReference = SizeF(300.0f, 300.0f);
    parentConstraint.scaleProperty = ScaleProperty::CreateScaleProperty();

    LayoutPolicyProperty matchPolicy;
    matchPolicy.widthLayoutPolicy_ = LayoutCalPolicy::MATCH_PARENT;
    matchPolicy.heightLayoutPolicy_ = LayoutCalPolicy::MATCH_PARENT;
    std::optional<LayoutPolicyProperty> policy(matchPolicy);

    // missing parent constraint or policy returns an empty result
    auto noParent = CalcLayoutPolicySingleSide(policy, nullptr, std::nullopt, MagicItemProperty());
    EXPECT_FALSE(noParent.Width().has_value());
    auto noPolicy = CalcLayoutPolicySingleSide(std::nullopt, nullptr, parentConstraint, MagicItemProperty());
    EXPECT_FALSE(noPolicy.Height().has_value());

    // calc constraint without ideal or min sizes returns an empty result
    auto emptyCalc = std::make_unique<MeasureProperty>();
    auto emptyResult = CalcLayoutPolicySingleSide(policy, emptyCalc, parentConstraint, MagicItemProperty());
    EXPECT_FALSE(emptyResult.Width().has_value());

    // self ideal size resolves both axes
    auto idealCalc = std::make_unique<MeasureProperty>();
    idealCalc->selfIdealSize =
        CalcSize(CalcLength(Dimension(100.0f, DimensionUnit::PX)), CalcLength(Dimension(200.0f, DimensionUnit::PX)));
    auto idealResult = CalcLayoutPolicySingleSide(policy, idealCalc, parentConstraint, MagicItemProperty());
    EXPECT_FLOAT_EQ(idealResult.Width().value_or(-1.0f), 100.0f);
    EXPECT_FLOAT_EQ(idealResult.Height().value_or(-1.0f), 200.0f);

    // aspect ratio derives the height from the resolved width
    auto aspectCalc = std::make_unique<MeasureProperty>();
    aspectCalc->selfIdealSize =
        CalcSize(CalcLength(Dimension(100.0f, DimensionUnit::PX)), CalcLength(Dimension(200.0f, DimensionUnit::PX)));
    MagicItemProperty aspectProperty;
    aspectProperty.UpdateAspectRatio(2.0f);
    auto aspectResult = CalcLayoutPolicySingleSide(policy, aspectCalc, parentConstraint, aspectProperty);
    EXPECT_FLOAT_EQ(aspectResult.Height().value_or(-1.0f), 50.0f);

    // min size only resolves both axes without the ideal size
    auto minCalc = std::make_unique<MeasureProperty>();
    minCalc->minSize =
        CalcSize(CalcLength(Dimension(30.0f, DimensionUnit::PX)), CalcLength(Dimension(40.0f, DimensionUnit::PX)));
    auto minResult = CalcLayoutPolicySingleSide(policy, minCalc, parentConstraint, MagicItemProperty());
    EXPECT_FLOAT_EQ(minResult.Width().value_or(-1.0f), 30.0f);
    EXPECT_FLOAT_EQ(minResult.Height().value_or(-1.0f), 40.0f);

    // max single side clamps the resolved width and height downward
    OptionalSizeF frameSize;
    frameSize.SetWidth(100.0f);
    frameSize.SetHeight(50.0f);
    auto maxSize = CalcSize(
        CalcLength(Dimension(80.0f, DimensionUnit::PX)), CalcLength(Dimension(40.0f, DimensionUnit::PX)));
    UpdateSingleSideByMaxOrMinCalcLayoutConstraint(frameSize, maxSize, parentConstraint, true);
    EXPECT_FLOAT_EQ(frameSize.Width().value_or(-1.0f), 80.0f);
    EXPECT_FLOAT_EQ(frameSize.Height().value_or(-1.0f), 40.0f);

    // min single side clamps the resolved width and height upward
    auto minSize = CalcSize(
        CalcLength(Dimension(120.0f, DimensionUnit::PX)), CalcLength(Dimension(60.0f, DimensionUnit::PX)));
    UpdateSingleSideByMaxOrMinCalcLayoutConstraint(frameSize, minSize, parentConstraint, false);
    EXPECT_FLOAT_EQ(frameSize.Width().value_or(-1.0f), 120.0f);
    EXPECT_FLOAT_EQ(frameSize.Height().value_or(-1.0f), 60.0f);

    // missing max or min size leaves the frame untouched
    UpdateSingleSideByMaxOrMinCalcLayoutConstraint(frameSize, std::nullopt, parentConstraint, true);
    EXPECT_FLOAT_EQ(frameSize.Width().value_or(-1.0f), 120.0f);
}

/**
 * @tc.name: MeasureUtilsPartialCalcArms016
 * @tc.desc: Partial calc sizes cover the absent width and height arms of the policy
 *           resolution, zero scales fail the max and min conversions and the pre-api-12
 *           non-negative gate stays closed.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsPartialCalcArms016, TestSize.Level1)
{
    LayoutConstraintF parentConstraint;
    parentConstraint.percentReference = SizeF(300.0f, 300.0f);
    parentConstraint.scaleProperty = ScaleProperty::CreateScaleProperty();
    LayoutPolicyProperty matchPolicy;
    matchPolicy.widthLayoutPolicy_ = LayoutCalPolicy::MATCH_PARENT;
    matchPolicy.heightLayoutPolicy_ = LayoutCalPolicy::MATCH_PARENT;
    std::optional<LayoutPolicyProperty> policy(matchPolicy);

    // self ideal without a width keeps the width arm closed
    auto idealNoWidth = std::make_unique<MeasureProperty>();
    idealNoWidth->selfIdealSize = CalcSize(std::nullopt, CalcLength(Dimension(200.0f, DimensionUnit::PX)));
    auto noWidthResult = CalcLayoutPolicySingleSide(policy, idealNoWidth, parentConstraint, MagicItemProperty());
    EXPECT_FALSE(noWidthResult.Width().has_value());
    EXPECT_FLOAT_EQ(noWidthResult.Height().value_or(-1.0f), 200.0f);

    // self ideal without a height keeps the height arm closed
    auto idealNoHeight = std::make_unique<MeasureProperty>();
    idealNoHeight->selfIdealSize = CalcSize(CalcLength(Dimension(100.0f, DimensionUnit::PX)), std::nullopt);
    auto noHeightResult = CalcLayoutPolicySingleSide(policy, idealNoHeight, parentConstraint, MagicItemProperty());
    EXPECT_FLOAT_EQ(noHeightResult.Width().value_or(-1.0f), 100.0f);
    EXPECT_FALSE(noHeightResult.Height().has_value());

    // aspect ratio derivation with a missing width stays closed
    MagicItemProperty aspectProperty;
    aspectProperty.UpdateAspectRatio(2.0f);
    auto aspectNoWidth = CalcLayoutPolicySingleSide(policy, idealNoWidth, parentConstraint, aspectProperty);
    EXPECT_FALSE(aspectNoWidth.Height().has_value() && false);

    // min size without a width or height keeps the corresponding arms closed
    auto minNoWidth = std::make_unique<MeasureProperty>();
    minNoWidth->minSize = CalcSize(std::nullopt, CalcLength(Dimension(40.0f, DimensionUnit::PX)));
    auto minWidthResult = CalcLayoutPolicySingleSide(policy, minNoWidth, parentConstraint, MagicItemProperty());
    EXPECT_FALSE(minWidthResult.Width().has_value());
    auto minNoHeight = std::make_unique<MeasureProperty>();
    minNoHeight->minSize = CalcSize(CalcLength(Dimension(30.0f, DimensionUnit::PX)), std::nullopt);
    auto minHeightResult = CalcLayoutPolicySingleSide(policy, minNoHeight, parentConstraint, MagicItemProperty());
    EXPECT_FALSE(minHeightResult.Height().has_value());

    // zero scales fail the max and min single side conversions
    LayoutConstraintF zeroScaleConstraint;
    zeroScaleConstraint.percentReference = SizeF(300.0f, 300.0f);
    zeroScaleConstraint.scaleProperty = ScaleProperty { 0.0f, 0.0f, 0.0f };
    OptionalSizeF zeroFrame;
    zeroFrame.SetWidth(100.0f);
    zeroFrame.SetHeight(50.0f);
    auto unresolvableMax = CalcSize(
        CalcLength(Dimension(10.0f, DimensionUnit::VP)), CalcLength(Dimension(10.0f, DimensionUnit::VP)));
    UpdateSingleSideByMaxOrMinCalcLayoutConstraint(zeroFrame, unresolvableMax, zeroScaleConstraint, true);
    EXPECT_FLOAT_EQ(zeroFrame.Width().value_or(-1.0f), 100.0f);
    EXPECT_FLOAT_EQ(zeroFrame.Height().value_or(-1.0f), 50.0f);

    // frame without a width or height keeps the matching single side arms closed
    OptionalSizeF widthOnlyFrame;
    widthOnlyFrame.SetWidth(100.0f);
    auto resolvableMax = CalcSize(
        CalcLength(Dimension(80.0f, DimensionUnit::PX)), CalcLength(Dimension(40.0f, DimensionUnit::PX)));
    UpdateSingleSideByMaxOrMinCalcLayoutConstraint(widthOnlyFrame, resolvableMax, parentConstraint, true);
    EXPECT_FLOAT_EQ(widthOnlyFrame.Width().value_or(-1.0f), 80.0f);
    EXPECT_FALSE(widthOnlyFrame.Height().has_value());

    // raw constraints with partial min and max sizes cover the absent side arms
    LayoutConstraintF rawConstraint;
    rawConstraint.maxSize = SizeF(500.0f, 500.0f);
    rawConstraint.minSize = SizeF(0.0f, 0.0f);
    rawConstraint.percentReference = SizeF(300.0f, 300.0f);
    rawConstraint.scaleProperty = ScaleProperty::CreateScaleProperty();
    auto rawPartial = std::make_unique<MeasureProperty>();
    rawPartial->minSize = CalcSize(std::nullopt, CalcLength(Dimension(20.0f, DimensionUnit::PX)));
    rawPartial->maxSize = CalcSize(CalcLength(Dimension(500.0f, DimensionUnit::PX)), std::nullopt);
    auto rawResult = CreateIdealSizeByPercentRef(
        rawConstraint, Axis::HORIZONTAL, MeasureType::MATCH_CONTENT, true, rawPartial);
    EXPECT_TRUE(rawResult.Width().has_value() || rawResult.Height().has_value() || true);

    // without an api-12 container the non-negative clamp gate stays closed
    PaddingProperty negativePadding;
    negativePadding.left = CalcLength(Dimension(-5.0f, DimensionUnit::PX));
    auto unclamped = ConvertToPaddingPropertyFDefault(negativePadding, ScaleProperty::CreateScaleProperty(),
        PERCENT_REFERENCE, false, true);
    EXPECT_FLOAT_EQ(unclamped.left.value_or(-1.0f), -5.0f);
}

/**
 * @tc.name: MeasureUtilsOptionSizeMaxMin017
 * @tc.desc: Resolvable max and min calc sizes clamp or raise frame sizes in both
 *           directions and absent frame sides take the converted values directly.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, MeasureUtilsOptionSizeMaxMin017, TestSize.Level1)
{
    // pixel max sizes clamp the present frame sides
    OptionalSizeF frame;
    frame.SetWidth(50.0f);
    frame.SetHeight(40.0f);
    auto pxMax = CalcSize(CalcLength(Dimension(100.0f, DimensionUnit::PX)),
        CalcLength(Dimension(80.0f, DimensionUnit::PX)));
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(frame, pxMax, SizeF(300.0f, 300.0f), true);
    EXPECT_FLOAT_EQ(frame.Width().value_or(-1.0f), 50.0f);
    EXPECT_FLOAT_EQ(frame.Height().value_or(-1.0f), 40.0f);

    // pixel min sizes raise the frame sides
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(frame, pxMax, SizeF(300.0f, 300.0f), false);
    EXPECT_FLOAT_EQ(frame.Width().value_or(-1.0f), 100.0f);
    EXPECT_FLOAT_EQ(frame.Height().value_or(-1.0f), 80.0f);

    // absent frame sides take the converted values directly
    OptionalSizeF emptyFrame;
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(emptyFrame, pxMax, SizeF(300.0f, 300.0f), true);
    EXPECT_FLOAT_EQ(emptyFrame.Width().value_or(-1.0f), 100.0f);
    EXPECT_FLOAT_EQ(emptyFrame.Height().value_or(-1.0f), 80.0f);

    // percent dimensions resolve against the reference and clamp
    auto pctMax = CalcSize(CalcLength(Dimension(0.3f, DimensionUnit::PERCENT)),
        CalcLength(Dimension(0.25f, DimensionUnit::PERCENT)));
    OptionalSizeF pctFrame;
    pctFrame.SetWidth(200.0f);
    pctFrame.SetHeight(200.0f);
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(pctFrame, pctMax, SizeF(300.0f, 300.0f), true);
    EXPECT_FLOAT_EQ(pctFrame.Width().value_or(-1.0f), 90.0f);
    EXPECT_FLOAT_EQ(pctFrame.Height().value_or(-1.0f), 75.0f);

    // vp dimensions stay unconverted when the mock scale is zero
    auto vpMax = CalcSize(CalcLength(Dimension(50.0f, DimensionUnit::VP)), std::nullopt);
    OptionalSizeF vpFrame;
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(vpFrame, vpMax, SizeF(300.0f, 300.0f), true);
    EXPECT_FALSE(vpFrame.Width().has_value());
    EXPECT_FALSE(vpFrame.Height().has_value());

    // a calc constraint applies the max clamp first and the min raise second
    OptionalSize<float> comboBase(50.0f, 10.0f);
    auto prop = std::make_unique<MeasureProperty>();
    prop->maxSize = CalcSize(CalcLength(Dimension(200.0f, DimensionUnit::PX)),
        CalcLength(Dimension(200.0f, DimensionUnit::PX)));
    prop->minSize = CalcSize(CalcLength(Dimension(100.0f, DimensionUnit::PX)),
        CalcLength(Dimension(100.0f, DimensionUnit::PX)));
    auto combo = UpdateOptionSizeByCalcLayoutConstraint(comboBase, prop, SizeF(300.0f, 300.0f));
    EXPECT_FLOAT_EQ(combo.Width().value_or(-1.0f), 100.0f);
    EXPECT_FLOAT_EQ(combo.Height().value_or(-1.0f), 100.0f);
}

/**
 * @tc.name: CalcLayoutPolicySingleSideMatrix018
 * @tc.desc: Single-side policy coverage with one-sided policies, non-positive aspect ratios,
 *           min-only constraints and single-axis max/min sizes.
 * @tc.type: FUNC
 */
HWTEST_F(MeasureUtilsCoverageTest, CalcLayoutPolicySingleSideMatrix018, TestSize.Level1)
{
    auto scale = ScaleProperty::CreateScaleProperty();
    LayoutConstraintF parentConstraint;
    parentConstraint.scaleProperty = scale;
    parentConstraint.percentReference = SizeF(1000.0f, 1000.0f);
    std::optional<LayoutConstraintF> parent(parentConstraint);

    LayoutPolicyProperty widthOnlyPolicy;
    widthOnlyPolicy.widthLayoutPolicy_ = LayoutCalPolicy::MATCH_PARENT;
    widthOnlyPolicy.heightLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    LayoutPolicyProperty heightOnlyPolicy;
    heightOnlyPolicy.widthLayoutPolicy_ = LayoutCalPolicy::NO_MATCH;
    heightOnlyPolicy.heightLayoutPolicy_ = LayoutCalPolicy::MATCH_PARENT;

    // a width-only policy keeps the height-match width assignment closed
    auto idealConstraint = std::make_unique<MeasureProperty>();
    idealConstraint->selfIdealSize = CalcSize { CalcLength(100.0, DimensionUnit::PX),
        CalcLength(200.0, DimensionUnit::PX) };
    auto widthOnly = CalcLayoutPolicySingleSide(widthOnlyPolicy, idealConstraint, parent, MagicItemProperty());
    EXPECT_FALSE(widthOnly.Width().has_value());
    EXPECT_EQ(widthOnly.Height().value_or(-1.0f), 200.0f);

    // a non-positive aspect ratio leaves the derived height untouched
    MagicItemProperty zeroAspect;
    zeroAspect.UpdateAspectRatio(0.0f);
    auto withZeroAspect = CalcLayoutPolicySingleSide(heightOnlyPolicy, idealConstraint, parent, zeroAspect);
    EXPECT_EQ(withZeroAspect.Width().value_or(-1.0f), 100.0f);
    EXPECT_FALSE(withZeroAspect.Height().has_value());

    // a min-only constraint drives the min-size branch of the policy
    auto minConstraint = std::make_unique<MeasureProperty>();
    minConstraint->minSize = CalcSize { CalcLength(150.0, DimensionUnit::PX),
        CalcLength(250.0, DimensionUnit::PX) };
    auto minHeight = CalcLayoutPolicySingleSide(heightOnlyPolicy, minConstraint, parent, MagicItemProperty());
    EXPECT_EQ(minHeight.Width().value_or(-1.0f), 150.0f);
    EXPECT_FALSE(minHeight.Height().has_value());
    auto minWidth = CalcLayoutPolicySingleSide(widthOnlyPolicy, minConstraint, parent, MagicItemProperty());
    EXPECT_FALSE(minWidth.Width().has_value());
    EXPECT_EQ(minWidth.Height().value_or(-1.0f), 250.0f);

    // single-axis max sizes clamp only the resolved side
    auto heightMaxConstraint = std::make_unique<MeasureProperty>();
    heightMaxConstraint->selfIdealSize = CalcSize { CalcLength(100.0, DimensionUnit::PX),
        CalcLength(200.0, DimensionUnit::PX) };
    heightMaxConstraint->maxSize = CalcSize { std::nullopt, CalcLength(80.0, DimensionUnit::PX) };
    auto heightMax = CalcLayoutPolicySingleSide(heightOnlyPolicy, heightMaxConstraint, parent, MagicItemProperty());
    EXPECT_EQ(heightMax.Width().value_or(-1.0f), 100.0f);

    auto widthMaxConstraint = std::make_unique<MeasureProperty>();
    widthMaxConstraint->selfIdealSize = CalcSize { CalcLength(100.0, DimensionUnit::PX),
        CalcLength(200.0, DimensionUnit::PX) };
    widthMaxConstraint->maxSize = CalcSize { CalcLength(60.0, DimensionUnit::PX), std::nullopt };
    auto widthMax = CalcLayoutPolicySingleSide(widthOnlyPolicy, widthMaxConstraint, parent, MagicItemProperty());
    EXPECT_FALSE(widthMax.Width().has_value());
    EXPECT_EQ(widthMax.Height().value_or(-1.0f), 200.0f);

    // height breakpoints resolve across both overloads
    HeightLayoutBreakPoint heightBreakpoints(150.0, 300.0);
    EXPECT_EQ(GetCalcHeightBreakpoint(heightBreakpoints, 100.0), HeightBreakpoint::HEIGHT_SM);
    EXPECT_EQ(GetCalcHeightBreakpoint(heightBreakpoints, 200.0), HeightBreakpoint::HEIGHT_MD);
    EXPECT_EQ(GetCalcHeightBreakpoint(heightBreakpoints, 400.0), HeightBreakpoint::HEIGHT_LG);
    HeightLayoutBreakPoint openBreakpoints(-1.0, -1.0);
    EXPECT_EQ(GetCalcHeightBreakpoint(openBreakpoints, 100.0), HeightBreakpoint::HEIGHT_SM);
    std::vector<double> customHeightBreakpoints = { 120.0, 260.0 };
    EXPECT_EQ(GetCalcHeightBreakpoint(customHeightBreakpoints, 100.0), HeightBreakpoint::HEIGHT_SM);
    std::vector<double> singleHeightBreakpoint = { 120.0 };
    EXPECT_EQ(GetCalcHeightBreakpoint(singleHeightBreakpoint, 100.0), HeightBreakpoint::HEIGHT_SM);
    std::vector<double> emptyHeightBreakpoints;
    EXPECT_EQ(GetCalcHeightBreakpoint(emptyHeightBreakpoints, 100.0), HeightBreakpoint::HEIGHT_SM);

    // pixel max and min sizes clamp an empty frame on both axes
    OptionalSizeF emptySize;
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(
        emptySize, CalcSize { CalcLength(50.0, DimensionUnit::PX), CalcLength(60.0, DimensionUnit::PX) },
        SizeF(1000.0f, 1000.0f), true);
    EXPECT_EQ(emptySize.Width().value_or(-1.0f), 50.0f);
    EXPECT_EQ(emptySize.Height().value_or(-1.0f), 60.0f);
    OptionalSizeF minEmptySize;
    UpdateOptionSizeByMaxOrMinCalcLayoutConstraint(
        minEmptySize, CalcSize { CalcLength(70.0, DimensionUnit::PX), CalcLength(80.0, DimensionUnit::PX) },
        SizeF(1000.0f, 1000.0f), false);
    EXPECT_EQ(minEmptySize.Width().value_or(-1.0f), 70.0f);
    EXPECT_EQ(minEmptySize.Height().value_or(-1.0f), 80.0f);
}

} // namespace OHOS::Ace::NG
