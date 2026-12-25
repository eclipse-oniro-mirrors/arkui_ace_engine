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

#include <limits>
#include <string>

#include "core/components_ng/render/snapshot_param.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
class SnapshotParamTestNg : public testing::Test {};

namespace {
SnapshotOptions MakeOptions(float scale, bool waitUntilRenderFinished, SnapshotRegionMode regionMode, double start,
    double top, double end, double bottom, ColorSpaceMode colorSpaceMode, bool colorSpaceAuto,
    DynamicRange dynamicRangeMode, bool dynamicRangeAuto)
{
    SnapshotOptions options(scale, waitUntilRenderFinished, regionMode);
    options.snapshotRegion = { start, top, end, bottom };
    options.colorSpaceModeOptions = { colorSpaceMode, colorSpaceAuto };
    options.dynamicRangeModeOptions = { dynamicRangeMode, dynamicRangeAuto };
    return options;
}
} // namespace

/**
 * @tc.name: SnapshotOptionsToString001
 * @tc.desc: Default options keep the original text, including the "{Localized, " label for NO_REGION.
 * @tc.type: FUNC
 */
HWTEST_F(SnapshotParamTestNg, SnapshotOptionsToString001, TestSize.Level1)
{
    SnapshotOptions options;
    EXPECT_EQ(options.ToString(),
        "{1.000000, false, {Localized, -1.000000, -1.000000, -1.000000, -1.000000}, {ColorSpace: 4}, "
        "{DynamicRangeMode: 2}}");
}

/**
 * @tc.name: SnapshotOptionsToString002
 * @tc.desc: Common region with integral values takes the integral fast path.
 * @tc.type: FUNC
 */
HWTEST_F(SnapshotParamTestNg, SnapshotOptionsToString002, TestSize.Level1)
{
    auto options = MakeOptions(2.f, true, SnapshotRegionMode::COMMON, 0.0, 0.0, 360.0, 640.0,
        DEFAULT_COLORSPACE_VALUE_SRGB - 1, false, DEFAULT_DYNAMICRANGE_VALUE_STANDARD - 1, false);
    EXPECT_EQ(options.ToString(),
        "{2.000000, true, {Common, 0.000000, 0.000000, 360.000000, 640.000000}, {ColorSpace: 3}, "
        "{DynamicRangeMode: 1}}");
}

/**
 * @tc.name: SnapshotOptionsToString003
 * @tc.desc: Auto color space and dynamic range modes print "AUTO" instead of the mode value.
 * @tc.type: FUNC
 */
HWTEST_F(SnapshotParamTestNg, SnapshotOptionsToString003, TestSize.Level1)
{
    auto options = MakeOptions(DEFAULT_SNAPSHOT_SCALE, false, SnapshotRegionMode::NO_REGION, -1.0, -1.0, -1.0, -1.0,
        DEFAULT_COLORSPACE_VALUE_SRGB, true, DEFAULT_DYNAMICRANGE_VALUE_STANDARD, true);
    EXPECT_EQ(options.ToString(),
        "{1.000000, false, {Localized, -1.000000, -1.000000, -1.000000, -1.000000}, {ColorSpace: AUTO}, "
        "{DynamicRangeMode: AUTO}}");
}

/**
 * @tc.name: SnapshotOptionsToString004
 * @tc.desc: Fractional values keep the six decimals of std::to_string.
 * @tc.type: FUNC
 */
HWTEST_F(SnapshotParamTestNg, SnapshotOptionsToString004, TestSize.Level1)
{
    auto options = MakeOptions(0.75f, false, SnapshotRegionMode::LOCALIZED, 12.5, 20.25, 360.75, 640.125,
        DEFAULT_COLORSPACE_VALUE_SRGB, false, DEFAULT_DYNAMICRANGE_VALUE_STANDARD, false);
    EXPECT_EQ(options.ToString(),
        "{0.750000, false, {Localized, 12.500000, 20.250000, 360.750000, 640.125000}, {ColorSpace: 4}, "
        "{DynamicRangeMode: 2}}");
}

/**
 * @tc.name: SnapshotOptionsToString005
 * @tc.desc: Negative zero keeps its sign, so zero must not take the integral fast path.
 * @tc.type: FUNC
 */
HWTEST_F(SnapshotParamTestNg, SnapshotOptionsToString005, TestSize.Level1)
{
    auto options = MakeOptions(DEFAULT_SNAPSHOT_SCALE, false, SnapshotRegionMode::NO_REGION, -0.0, 1.0, 1.0, 1.0,
        DEFAULT_COLORSPACE_VALUE_SRGB, false, DEFAULT_DYNAMICRANGE_VALUE_STANDARD, false);
    EXPECT_EQ(options.ToString(),
        "{1.000000, false, {Localized, -0.000000, 1.000000, 1.000000, 1.000000}, {ColorSpace: 4}, "
        "{DynamicRangeMode: 2}}");
}

/**
 * @tc.name: SnapshotOptionsToString006
 * @tc.desc: Integral values outside the int64 range fall back to std::to_string.
 * @tc.type: FUNC
 */
HWTEST_F(SnapshotParamTestNg, SnapshotOptionsToString006, TestSize.Level1)
{
    auto options = MakeOptions(DEFAULT_SNAPSHOT_SCALE, false, SnapshotRegionMode::NO_REGION, 1.0, 1.0, 1e20, 1.0,
        DEFAULT_COLORSPACE_VALUE_SRGB, false, DEFAULT_DYNAMICRANGE_VALUE_STANDARD, false);
    EXPECT_EQ(options.ToString(),
        "{1.000000, false, {Localized, 1.000000, 1.000000, 100000000000000000000.000000, 1.000000}, "
        "{ColorSpace: 4}, {DynamicRangeMode: 2}}");
}

/**
 * @tc.name: SnapshotOptionsToString007
 * @tc.desc: Mode values are printed as int, so values above INT32_MAX wrap to negative.
 * @tc.type: FUNC
 */
HWTEST_F(SnapshotParamTestNg, SnapshotOptionsToString007, TestSize.Level1)
{
    auto options = MakeOptions(DEFAULT_SNAPSHOT_SCALE, false, SnapshotRegionMode::NO_REGION, -1.0, -1.0, -1.0, -1.0,
        std::numeric_limits<ColorSpaceMode>::max(), false, 2147483648u, false);
    EXPECT_EQ(options.ToString(),
        "{1.000000, false, {Localized, -1.000000, -1.000000, -1.000000, -1.000000}, {ColorSpace: -1}, "
        "{DynamicRangeMode: -2147483648}}");
}

/**
 * @tc.name: SnapshotOptionsToString008
 * @tc.desc: Infinities and nan fall back to std::to_string, compared against it to stay libc agnostic.
 * @tc.type: FUNC
 */
HWTEST_F(SnapshotParamTestNg, SnapshotOptionsToString008, TestSize.Level1)
{
    const double infinity = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    auto options = MakeOptions(DEFAULT_SNAPSHOT_SCALE, false, SnapshotRegionMode::NO_REGION, infinity, -infinity, nan,
        0.0, DEFAULT_COLORSPACE_VALUE_SRGB, false, DEFAULT_DYNAMICRANGE_VALUE_STANDARD, false);
    const std::string expected = "{1.000000, false, {Localized, " + std::to_string(infinity) + ", " +
        std::to_string(-infinity) + ", " + std::to_string(nan) + ", 0.000000}, {ColorSpace: 4}, "
        "{DynamicRangeMode: 2}}";
    EXPECT_EQ(options.ToString(), expected);
}
} // namespace OHOS::Ace::NG
