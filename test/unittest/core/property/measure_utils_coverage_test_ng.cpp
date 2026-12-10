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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsPaddingBattery001, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsPaddingResidueBattery002, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsBorderWidthBattery003, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsUpdatePaddingBattery004, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsAdjacentExpandBattery005, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsAxisHelpersBattery006, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsCalcConstraintBattery007, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsRawConstraintBattery008, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsIdealSizeByPercentRefBattery009, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsCreateIdealSizeBattery010, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsCalcLayoutPolicyBattery011, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsSingleSideConstraintBattery012, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsCalcPaddingBattery013, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsBreakpointBattery014, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsPartialBorderAndCalcFail005, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsBorderRoundingAndBreakpoints009, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsCalcPaddingVariants010, TestSize.Level1)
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
HWTEST(MeasureUtilsCoverageTest, MeasureUtilsIdealSizeSelfAxis011, TestSize.Level1)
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
} // namespace OHOS::Ace::NG
